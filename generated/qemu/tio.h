/* generated from devices/tio/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 8f571d75120cb733ef6069fce7889a6e61a3df41a61cd04575b505aad281ae6f */
/* TIO (NUMAlink I/O node ASIC of the Altix generation), from SGI's Linux
 * platform code and IST register table */
/* Names are TIO_*; name source: imported-unchecked. */
#ifndef HW_TIO_REGS_H
#define HW_TIO_REGS_H

#include "hw/core/registerfields.h"

#define TIO_MMR_BASE 0x90000000ull

/* Offsets from here are relative to TIO_MMR_BASE. */

REG64(TIO_INT_NODE_ID_CONFIG, 0x300) /* established */
#define TIO_INT_NODE_ID_CONFIG_RSVD 0xffffff80ffffc000ull /* established */
FIELD(TIO_INT_NODE_ID_CONFIG, VECTOR, 32, 7) /* established */
FIELD(TIO_INT_NODE_ID_CONFIG, NODE_ID, 0, 14) /* established */

REG64(TIO_LOCAL_INT0_CONFIG, 0x480) /* established */
#define TIO_LOCAL_INT0_CONFIG_RSVD 0xf008000000100000ull /* established */
FIELD(TIO_LOCAL_INT0_CONFIG, IDX, 52, 8) /* established */
FIELD(TIO_LOCAL_INT0_CONFIG, BASE, 21, 30) /* established */
FIELD(TIO_LOCAL_INT0_CONFIG, PID, 4, 16) /* established */
FIELD(TIO_LOCAL_INT0_CONFIG, AGT, 3, 1) /* established */
FIELD(TIO_LOCAL_INT0_CONFIG, TYPE, 0, 3) /* established */

REG64(TIO_LOCAL_INT0_ENABLE, 0x500) /* established */
#define TIO_LOCAL_INT0_ENABLE_RSVD 0xfffffffffffe4b72ull /* established */
FIELD(TIO_LOCAL_INT0_ENABLE, ASIC_TO_L1, 16, 1) /* established */
FIELD(TIO_LOCAL_INT0_ENABLE, STOP_CLOCK, 15, 1) /* established */
FIELD(TIO_LOCAL_INT0_ENABLE, L1_TO_ASIC, 13, 1) /* established */
FIELD(TIO_LOCAL_INT0_ENABLE, SYSTEM_SHUTDOWN_INT, 12, 1) /* established */
FIELD(TIO_LOCAL_INT0_ENABLE, XN_UCE_INT, 10, 1) /* established */
FIELD(TIO_LOCAL_INT0_ENABLE, XN_CE_INT, 7, 1) /* established */
FIELD(TIO_LOCAL_INT0_ENABLE, LB_HW_INT, 3, 1) /* established */
FIELD(TIO_LOCAL_INT0_ENABLE, XN_HW_INT, 2, 1) /* established */
FIELD(TIO_LOCAL_INT0_ENABLE, ICE_HW_INT, 0, 1) /* established */

REG64(TIO_LOCAL_INT1_CONFIG, 0x580) /* established */
#define TIO_LOCAL_INT1_CONFIG_RSVD 0xf008000000100000ull /* established */
FIELD(TIO_LOCAL_INT1_CONFIG, IDX, 52, 8) /* established */
FIELD(TIO_LOCAL_INT1_CONFIG, BASE, 21, 30) /* established */
FIELD(TIO_LOCAL_INT1_CONFIG, PID, 4, 16) /* established */
FIELD(TIO_LOCAL_INT1_CONFIG, AGT, 3, 1) /* established */
FIELD(TIO_LOCAL_INT1_CONFIG, TYPE, 0, 3) /* established */

REG64(TIO_LOCAL_INT1_ENABLE, 0x600) /* established */
#define TIO_LOCAL_INT1_ENABLE_RSVD 0xfffffffffffe4b72ull /* established */
FIELD(TIO_LOCAL_INT1_ENABLE, ASIC_TO_L1, 16, 1) /* established */
FIELD(TIO_LOCAL_INT1_ENABLE, STOP_CLOCK, 15, 1) /* established */
FIELD(TIO_LOCAL_INT1_ENABLE, L1_TO_ASIC, 13, 1) /* established */
FIELD(TIO_LOCAL_INT1_ENABLE, SYSTEM_SHUTDOWN_INT, 12, 1) /* established */
FIELD(TIO_LOCAL_INT1_ENABLE, XN_UCE_INT, 10, 1) /* established */
FIELD(TIO_LOCAL_INT1_ENABLE, XN_CE_INT, 7, 1) /* established */
FIELD(TIO_LOCAL_INT1_ENABLE, LB_HW_INT, 3, 1) /* established */
FIELD(TIO_LOCAL_INT1_ENABLE, XN_HW_INT, 2, 1) /* established */
FIELD(TIO_LOCAL_INT1_ENABLE, ICE_HW_INT, 0, 1) /* established */

REG64(TIO_LOCAL_INT2_CONFIG, 0x680) /* established */
#define TIO_LOCAL_INT2_CONFIG_RSVD 0xf008000000100000ull /* established */
FIELD(TIO_LOCAL_INT2_CONFIG, IDX, 52, 8) /* established */
FIELD(TIO_LOCAL_INT2_CONFIG, BASE, 21, 30) /* established */
FIELD(TIO_LOCAL_INT2_CONFIG, PID, 4, 16) /* established */
FIELD(TIO_LOCAL_INT2_CONFIG, AGT, 3, 1) /* established */
FIELD(TIO_LOCAL_INT2_CONFIG, TYPE, 0, 3) /* established */

REG64(TIO_LOCAL_INT2_ENABLE, 0x700) /* established */
#define TIO_LOCAL_INT2_ENABLE_RSVD 0xfffffffffffe4b72ull /* established */
FIELD(TIO_LOCAL_INT2_ENABLE, ASIC_TO_L1, 16, 1) /* established */
FIELD(TIO_LOCAL_INT2_ENABLE, STOP_CLOCK, 15, 1) /* established */
FIELD(TIO_LOCAL_INT2_ENABLE, L1_TO_ASIC, 13, 1) /* established */
FIELD(TIO_LOCAL_INT2_ENABLE, SYSTEM_SHUTDOWN_INT, 12, 1) /* established */
FIELD(TIO_LOCAL_INT2_ENABLE, XN_UCE_INT, 10, 1) /* established */
FIELD(TIO_LOCAL_INT2_ENABLE, XN_CE_INT, 7, 1) /* established */
FIELD(TIO_LOCAL_INT2_ENABLE, LB_HW_INT, 3, 1) /* established */
FIELD(TIO_LOCAL_INT2_ENABLE, XN_HW_INT, 2, 1) /* established */
FIELD(TIO_LOCAL_INT2_ENABLE, ICE_HW_INT, 0, 1) /* established */

REG64(TIO_LOCAL_INT3_CONFIG, 0x780) /* established */
#define TIO_LOCAL_INT3_CONFIG_RSVD 0xf008000000100000ull /* established */
FIELD(TIO_LOCAL_INT3_CONFIG, IDX, 52, 8) /* established */
FIELD(TIO_LOCAL_INT3_CONFIG, BASE, 21, 30) /* established */
FIELD(TIO_LOCAL_INT3_CONFIG, PID, 4, 16) /* established */
FIELD(TIO_LOCAL_INT3_CONFIG, AGT, 3, 1) /* established */
FIELD(TIO_LOCAL_INT3_CONFIG, TYPE, 0, 3) /* established */

REG64(TIO_LOCAL_INT3_ENABLE, 0x800) /* established */
#define TIO_LOCAL_INT3_ENABLE_RSVD 0xfffffffffffe4b72ull /* established */
FIELD(TIO_LOCAL_INT3_ENABLE, ASIC_TO_L1, 16, 1) /* established */
FIELD(TIO_LOCAL_INT3_ENABLE, STOP_CLOCK, 15, 1) /* established */
FIELD(TIO_LOCAL_INT3_ENABLE, L1_TO_ASIC, 13, 1) /* established */
FIELD(TIO_LOCAL_INT3_ENABLE, SYSTEM_SHUTDOWN_INT, 12, 1) /* established */
FIELD(TIO_LOCAL_INT3_ENABLE, XN_UCE_INT, 10, 1) /* established */
FIELD(TIO_LOCAL_INT3_ENABLE, XN_CE_INT, 7, 1) /* established */
FIELD(TIO_LOCAL_INT3_ENABLE, LB_HW_INT, 3, 1) /* established */
FIELD(TIO_LOCAL_INT3_ENABLE, XN_HW_INT, 2, 1) /* established */
FIELD(TIO_LOCAL_INT3_ENABLE, ICE_HW_INT, 0, 1) /* established */

REG64(TIO_LOCAL_INT4_CONFIG, 0x880) /* established */
#define TIO_LOCAL_INT4_CONFIG_RSVD 0xf008000000100000ull /* established */
FIELD(TIO_LOCAL_INT4_CONFIG, IDX, 52, 8) /* established */
FIELD(TIO_LOCAL_INT4_CONFIG, BASE, 21, 30) /* established */
FIELD(TIO_LOCAL_INT4_CONFIG, PID, 4, 16) /* established */
FIELD(TIO_LOCAL_INT4_CONFIG, AGT, 3, 1) /* established */
FIELD(TIO_LOCAL_INT4_CONFIG, TYPE, 0, 3) /* established */

REG64(TIO_LOCAL_INT4_ENABLE, 0x900) /* established */
#define TIO_LOCAL_INT4_ENABLE_RSVD 0xfffffffffffe4b72ull /* established */
FIELD(TIO_LOCAL_INT4_ENABLE, ASIC_TO_L1, 16, 1) /* established */
FIELD(TIO_LOCAL_INT4_ENABLE, STOP_CLOCK, 15, 1) /* established */
FIELD(TIO_LOCAL_INT4_ENABLE, L1_TO_ASIC, 13, 1) /* established */
FIELD(TIO_LOCAL_INT4_ENABLE, SYSTEM_SHUTDOWN_INT, 12, 1) /* established */
FIELD(TIO_LOCAL_INT4_ENABLE, XN_UCE_INT, 10, 1) /* established */
FIELD(TIO_LOCAL_INT4_ENABLE, XN_CE_INT, 7, 1) /* established */
FIELD(TIO_LOCAL_INT4_ENABLE, LB_HW_INT, 3, 1) /* established */
FIELD(TIO_LOCAL_INT4_ENABLE, XN_HW_INT, 2, 1) /* established */
FIELD(TIO_LOCAL_INT4_ENABLE, ICE_HW_INT, 0, 1) /* established */

REG64(TIO_LOCAL_INT5_CONFIG, 0x980) /* established */
#define TIO_LOCAL_INT5_CONFIG_RSVD 0xf008000000100000ull /* established */
FIELD(TIO_LOCAL_INT5_CONFIG, IDX, 52, 8) /* established */
FIELD(TIO_LOCAL_INT5_CONFIG, BASE, 21, 30) /* established */
FIELD(TIO_LOCAL_INT5_CONFIG, PID, 4, 16) /* established */
FIELD(TIO_LOCAL_INT5_CONFIG, AGT, 3, 1) /* established */
FIELD(TIO_LOCAL_INT5_CONFIG, TYPE, 0, 3) /* established */

REG64(TIO_LOCAL_INT5_ENABLE, 0xa00) /* established */
#define TIO_LOCAL_INT5_ENABLE_RSVD 0xfffffffffffe4b72ull /* established */
FIELD(TIO_LOCAL_INT5_ENABLE, ASIC_TO_L1, 16, 1) /* established */
FIELD(TIO_LOCAL_INT5_ENABLE, STOP_CLOCK, 15, 1) /* established */
FIELD(TIO_LOCAL_INT5_ENABLE, L1_TO_ASIC, 13, 1) /* established */
FIELD(TIO_LOCAL_INT5_ENABLE, SYSTEM_SHUTDOWN_INT, 12, 1) /* established */
FIELD(TIO_LOCAL_INT5_ENABLE, XN_UCE_INT, 10, 1) /* established */
FIELD(TIO_LOCAL_INT5_ENABLE, XN_CE_INT, 7, 1) /* established */
FIELD(TIO_LOCAL_INT5_ENABLE, LB_HW_INT, 3, 1) /* established */
FIELD(TIO_LOCAL_INT5_ENABLE, XN_HW_INT, 2, 1) /* established */
FIELD(TIO_LOCAL_INT5_ENABLE, ICE_HW_INT, 0, 1) /* established */

REG64(TIO_INT0, 0x1000) /* established */
#define TIO_INT0_RSVD 0xfffffffffffffe00ull /* established */
FIELD(TIO_INT0, SEND, 8, 1) /* established */
FIELD(TIO_INT0, IDX, 0, 8) /* established */

REG64(TIO_INT0_CONFIG, 0x1080) /* established */
FIELD(TIO_INT0_CONFIG, NODE_ID, 50, 14) /* established */
FIELD(TIO_INT0_CONFIG, BASE, 20, 30) /* established */
FIELD(TIO_INT0_CONFIG, PID, 4, 16) /* established */
FIELD(TIO_INT0_CONFIG, AGT, 3, 1) /* established */
FIELD(TIO_INT0_CONFIG, TYPE, 0, 3) /* established */

REG64(TIO_INT1, 0x1100) /* established */
#define TIO_INT1_RSVD 0xfffffffffffffe00ull /* established */
FIELD(TIO_INT1, SEND, 8, 1) /* established */
FIELD(TIO_INT1, IDX, 0, 8) /* established */

REG64(TIO_INT1_CONFIG, 0x1180) /* established */
FIELD(TIO_INT1_CONFIG, NODE_ID, 50, 14) /* established */
FIELD(TIO_INT1_CONFIG, BASE, 20, 30) /* established */
FIELD(TIO_INT1_CONFIG, PID, 4, 16) /* established */
FIELD(TIO_INT1_CONFIG, AGT, 3, 1) /* established */
FIELD(TIO_INT1_CONFIG, TYPE, 0, 3) /* established */

REG64(TIO_INT2, 0x1200) /* established */
#define TIO_INT2_RSVD 0xfffffffffffffe00ull /* established */
FIELD(TIO_INT2, SEND, 8, 1) /* established */
FIELD(TIO_INT2, IDX, 0, 8) /* established */

REG64(TIO_INT2_CONFIG, 0x1280) /* established */
FIELD(TIO_INT2_CONFIG, NODE_ID, 50, 14) /* established */
FIELD(TIO_INT2_CONFIG, BASE, 20, 30) /* established */
FIELD(TIO_INT2_CONFIG, PID, 4, 16) /* established */
FIELD(TIO_INT2_CONFIG, AGT, 3, 1) /* established */
FIELD(TIO_INT2_CONFIG, TYPE, 0, 3) /* established */

REG64(TIO_INT3, 0x1300) /* established */
#define TIO_INT3_RSVD 0xfffffffffffffe00ull /* established */
FIELD(TIO_INT3, SEND, 8, 1) /* established */
FIELD(TIO_INT3, IDX, 0, 8) /* established */

REG64(TIO_INT3_CONFIG, 0x1380) /* established */
FIELD(TIO_INT3_CONFIG, NODE_ID, 50, 14) /* established */
FIELD(TIO_INT3_CONFIG, BASE, 20, 30) /* established */
FIELD(TIO_INT3_CONFIG, PID, 4, 16) /* established */
FIELD(TIO_INT3_CONFIG, AGT, 3, 1) /* established */
FIELD(TIO_INT3_CONFIG, TYPE, 0, 3) /* established */

REG64(TIO_INT4, 0x1400) /* established */
#define TIO_INT4_RSVD 0xfffffffffffffe00ull /* established */
FIELD(TIO_INT4, SEND, 8, 1) /* established */
FIELD(TIO_INT4, IDX, 0, 8) /* established */

REG64(TIO_INT4_CONFIG, 0x1480) /* established */
FIELD(TIO_INT4_CONFIG, NODE_ID, 50, 14) /* established */
FIELD(TIO_INT4_CONFIG, BASE, 20, 30) /* established */
FIELD(TIO_INT4_CONFIG, PID, 4, 16) /* established */
FIELD(TIO_INT4_CONFIG, AGT, 3, 1) /* established */
FIELD(TIO_INT4_CONFIG, TYPE, 0, 3) /* established */

REG64(TIO_INT5, 0x1500) /* established */
#define TIO_INT5_RSVD 0xfffffffffffffe00ull /* established */
FIELD(TIO_INT5, SEND, 8, 1) /* established */
FIELD(TIO_INT5, IDX, 0, 8) /* established */

REG64(TIO_INT5_CONFIG, 0x1580) /* established */
FIELD(TIO_INT5_CONFIG, NODE_ID, 50, 14) /* established */
FIELD(TIO_INT5_CONFIG, BASE, 20, 30) /* established */
FIELD(TIO_INT5_CONFIG, PID, 4, 16) /* established */
FIELD(TIO_INT5_CONFIG, AGT, 3, 1) /* established */
FIELD(TIO_INT5_CONFIG, TYPE, 0, 3) /* established */

REG64(TIO_INT6, 0x1600) /* established */
#define TIO_INT6_RSVD 0xfffffffffffffe00ull /* established */
FIELD(TIO_INT6, SEND, 8, 1) /* established */
FIELD(TIO_INT6, IDX, 0, 8) /* established */

REG64(TIO_INT6_CONFIG, 0x1680) /* established */
FIELD(TIO_INT6_CONFIG, NODE_ID, 50, 14) /* established */
FIELD(TIO_INT6_CONFIG, BASE, 20, 30) /* established */
FIELD(TIO_INT6_CONFIG, PID, 4, 16) /* established */
FIELD(TIO_INT6_CONFIG, AGT, 3, 1) /* established */
FIELD(TIO_INT6_CONFIG, TYPE, 0, 3) /* established */

REG64(TIO_INT7, 0x1700) /* established */
#define TIO_INT7_RSVD 0xfffffffffffffe00ull /* established */
FIELD(TIO_INT7, SEND, 8, 1) /* established */
FIELD(TIO_INT7, IDX, 0, 8) /* established */

REG64(TIO_INT7_CONFIG, 0x1780) /* established */
FIELD(TIO_INT7_CONFIG, NODE_ID, 50, 14) /* established */
FIELD(TIO_INT7_CONFIG, BASE, 20, 30) /* established */
FIELD(TIO_INT7_CONFIG, PID, 4, 16) /* established */
FIELD(TIO_INT7_CONFIG, AGT, 3, 1) /* established */
FIELD(TIO_INT7_CONFIG, TYPE, 0, 3) /* established */

REG64(TIO_INT0_ENABLE, 0x1800) /* established */
#define TIO_INT0_ENABLE_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_INT0_ENABLE, TIO_ENABLE, 0, 1) /* established */

REG64(TIO_INT1_ENABLE, 0x1880) /* established */
#define TIO_INT1_ENABLE_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_INT1_ENABLE, TIO_ENABLE, 0, 1) /* established */

REG64(TIO_INT2_ENABLE, 0x1900) /* established */
#define TIO_INT2_ENABLE_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_INT2_ENABLE, TIO_ENABLE, 0, 1) /* established */

REG64(TIO_INT3_ENABLE, 0x1980) /* established */
#define TIO_INT3_ENABLE_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_INT3_ENABLE, TIO_ENABLE, 0, 1) /* established */

REG64(TIO_INT4_ENABLE, 0x1a00) /* established */
#define TIO_INT4_ENABLE_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_INT4_ENABLE, TIO_ENABLE, 0, 1) /* established */

REG64(TIO_INT5_ENABLE, 0x1a80) /* established */
#define TIO_INT5_ENABLE_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_INT5_ENABLE, TIO_ENABLE, 0, 1) /* established */

REG64(TIO_INT6_ENABLE, 0x1b00) /* established */
#define TIO_INT6_ENABLE_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_INT6_ENABLE, TIO_ENABLE, 0, 1) /* established */

REG64(TIO_INT7_ENABLE, 0x1b80) /* established */
#define TIO_INT7_ENABLE_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_INT7_ENABLE, TIO_ENABLE, 0, 1) /* established */

REG64(TIO_EVENT_OCCURRED, 0x10000) /* established */
#define TIO_EVENT_OCCURRED_RSVD 0xffffffffff27fb72ull /* established */
FIELD(TIO_EVENT_OCCURRED, ASIC_TO_L1, 23, 1) /* established */
FIELD(TIO_EVENT_OCCURRED, STOP_CLOCK, 22, 1) /* established */
FIELD(TIO_EVENT_OCCURRED, L1_TO_ASIC, 20, 1) /* established */
FIELD(TIO_EVENT_OCCURRED, SYSTEM_SHUTDOWN_INT, 19, 1) /* established */
FIELD(TIO_EVENT_OCCURRED, XN_UCE_INT, 10, 1) /* established */
FIELD(TIO_EVENT_OCCURRED, XN_CE_INT, 7, 1) /* established */
FIELD(TIO_EVENT_OCCURRED, LB_HW_INT, 3, 1) /* established */
FIELD(TIO_EVENT_OCCURRED, XN_HW_INT, 2, 1) /* established */
FIELD(TIO_EVENT_OCCURRED, ICE_HW_INT, 0, 1) /* established */

REG64(TIO_EVENT_OCCURRED_ALIAS, 0x10008) /* established */
#define TIO_EVENT_OCCURRED_ALIAS_RSVD 0xffffffffff27fb72ull /* established */
FIELD(TIO_EVENT_OCCURRED_ALIAS, ASIC_TO_L1, 23, 1) /* established */
FIELD(TIO_EVENT_OCCURRED_ALIAS, STOP_CLOCK, 22, 1) /* established */
FIELD(TIO_EVENT_OCCURRED_ALIAS, L1_TO_ASIC, 20, 1) /* established */
FIELD(TIO_EVENT_OCCURRED_ALIAS, SYSTEM_SHUTDOWN_INT, 19, 1) /* established */
FIELD(TIO_EVENT_OCCURRED_ALIAS, XN_UCE_INT, 10, 1) /* established */
FIELD(TIO_EVENT_OCCURRED_ALIAS, XN_CE_INT, 7, 1) /* established */
FIELD(TIO_EVENT_OCCURRED_ALIAS, LB_HW_INT, 3, 1) /* established */
FIELD(TIO_EVENT_OCCURRED_ALIAS, XN_HW_INT, 2, 1) /* established */
FIELD(TIO_EVENT_OCCURRED_ALIAS, ICE_HW_INT, 0, 1) /* established */

REG64(TIO_EVENT_OVERFLOW, 0x10080) /* established */
#define TIO_EVENT_OVERFLOW_RSVD 0xffffffffff27fb72ull /* established */
FIELD(TIO_EVENT_OVERFLOW, ASIC_TO_L1, 23, 1) /* established */
FIELD(TIO_EVENT_OVERFLOW, STOP_CLOCK, 22, 1) /* established */
FIELD(TIO_EVENT_OVERFLOW, L1_TO_ASIC, 20, 1) /* established */
FIELD(TIO_EVENT_OVERFLOW, SYSTEM_SHUTDOWN_INT, 19, 1) /* established */
FIELD(TIO_EVENT_OVERFLOW, XN_UCE_INT, 10, 1) /* established */
FIELD(TIO_EVENT_OVERFLOW, XN_CE_INT, 7, 1) /* established */
FIELD(TIO_EVENT_OVERFLOW, LB_HW_INT, 3, 1) /* established */
FIELD(TIO_EVENT_OVERFLOW, XN_HW_INT, 2, 1) /* established */
FIELD(TIO_EVENT_OVERFLOW, ICE_HW_INT, 0, 1) /* established */

REG64(TIO_EVENT_OVERFLOW_ALIAS, 0x10088) /* established */
#define TIO_EVENT_OVERFLOW_ALIAS_RSVD 0xffffffffff27fb72ull /* established */
FIELD(TIO_EVENT_OVERFLOW_ALIAS, ASIC_TO_L1, 23, 1) /* established */
FIELD(TIO_EVENT_OVERFLOW_ALIAS, STOP_CLOCK, 22, 1) /* established */
FIELD(TIO_EVENT_OVERFLOW_ALIAS, L1_TO_ASIC, 20, 1) /* established */
FIELD(TIO_EVENT_OVERFLOW_ALIAS, SYSTEM_SHUTDOWN_INT, 19, 1) /* established */
FIELD(TIO_EVENT_OVERFLOW_ALIAS, XN_UCE_INT, 10, 1) /* established */
FIELD(TIO_EVENT_OVERFLOW_ALIAS, XN_CE_INT, 7, 1) /* established */
FIELD(TIO_EVENT_OVERFLOW_ALIAS, LB_HW_INT, 3, 1) /* established */
FIELD(TIO_EVENT_OVERFLOW_ALIAS, XN_HW_INT, 2, 1) /* established */
FIELD(TIO_EVENT_OVERFLOW_ALIAS, ICE_HW_INT, 0, 1) /* established */

REG64(TIO_ASIC_TO_L1_DATA, 0x38000) /* established */
FIELD(TIO_ASIC_TO_L1_DATA, DATA, 0, 64) /* established */

REG64(TIO_ASIC_TO_L1_STATUS, 0x38080) /* established */
#define TIO_ASIC_TO_L1_STATUS_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_ASIC_TO_L1_STATUS, STATUS, 0, 1) /* established */

REG64(TIO_L1_TO_ASIC_DATA, 0x38100) /* established */
FIELD(TIO_L1_TO_ASIC_DATA, DATA, 0, 64) /* established */

REG64(TIO_L1_TO_ASIC_STATUS, 0x38180) /* established */
#define TIO_L1_TO_ASIC_STATUS_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_L1_TO_ASIC_STATUS, STATUS, 0, 1) /* established */

REG64(TIO_LB_LIQ_CTL, 0x40000) /* established */
#define TIO_LB_LIQ_CTL_RSVD 0xfffffffffffcf0e0ull /* established */
FIELD(TIO_LB_LIQ_CTL, FORCE_RP_CREDIT, 17, 1) /* established */
FIELD(TIO_LB_LIQ_CTL, FORCE_RQ_CREDIT, 16, 1) /* established */
FIELD(TIO_LB_LIQ_CTL, LIQ_RPL_CTL, 8, 4) /* established */
FIELD(TIO_LB_LIQ_CTL, LIQ_REQ_CTL, 0, 5) /* established */

REG64(TIO_LB_LOQ_CTL, 0x40080) /* established */
#define TIO_LB_LOQ_CTL_RSVD 0xfffffffffffffffcull /* established */
FIELD(TIO_LB_LOQ_CTL, LOQ_RPL_CTL, 1, 1) /* established */
FIELD(TIO_LB_LOQ_CTL, LOQ_REQ_CTL, 0, 1) /* established */

REG64(TIO_LB_MAX_REP_CREDIT_CNT, 0x40100) /* established */
#define TIO_LB_MAX_REP_CREDIT_CNT_RSVD 0xffffffffffffffe0ull /* established */
FIELD(TIO_LB_MAX_REP_CREDIT_CNT, MAX_CNT, 0, 5) /* established */

REG64(TIO_LB_MAX_REQ_CREDIT_CNT, 0x40180) /* established */
#define TIO_LB_MAX_REQ_CREDIT_CNT_RSVD 0xffffffffffffffe0ull /* established */
FIELD(TIO_LB_MAX_REQ_CREDIT_CNT, MAX_CNT, 0, 5) /* established */

REG64(TIO_PIO_TIME_OUT, 0x40200) /* established */
#define TIO_PIO_TIME_OUT_RSVD 0xffffffffffff0000ull /* established */
FIELD(TIO_PIO_TIME_OUT, VALUE, 0, 16) /* established */

REG64(TIO_LB_CREDIT_STATUS, 0x50000) /* established */
#define TIO_LB_CREDIT_STATUS_RSVD 0xfffffffff003fc20ull /* established */
FIELD(TIO_LB_CREDIT_STATUS, LOQ_RP_CREDIT, 23, 5) /* established */
FIELD(TIO_LB_CREDIT_STATUS, LOQ_RQ_CREDIT, 18, 5) /* established */
FIELD(TIO_LB_CREDIT_STATUS, LIQ_RP_CREDIT, 6, 4) /* established */
FIELD(TIO_LB_CREDIT_STATUS, LIQ_RQ_CREDIT, 0, 5) /* established */

REG64(TIO_LB_DEBUG_LOCAL_SEL, 0x50080) /* established */
#define TIO_LB_DEBUG_LOCAL_SEL_RSVD 0x888888888888888ull /* established */
FIELD(TIO_LB_DEBUG_LOCAL_SEL, COMPARE_ENABLE, 63, 1) /* established */
FIELD(TIO_LB_DEBUG_LOCAL_SEL, FIELD_SELECT_7, 60, 3) /* established */
FIELD(TIO_LB_DEBUG_LOCAL_SEL, GROUP_SELECT_7, 56, 3) /* established */
FIELD(TIO_LB_DEBUG_LOCAL_SEL, FIELD_SELECT_6, 52, 3) /* established */
FIELD(TIO_LB_DEBUG_LOCAL_SEL, GROUP_SELECT_6, 48, 3) /* established */
FIELD(TIO_LB_DEBUG_LOCAL_SEL, FIELD_SELECT_5, 44, 3) /* established */
FIELD(TIO_LB_DEBUG_LOCAL_SEL, GROUP_SELECT_5, 40, 3) /* established */
FIELD(TIO_LB_DEBUG_LOCAL_SEL, FIELD_SELECT_4, 36, 3) /* established */
FIELD(TIO_LB_DEBUG_LOCAL_SEL, GROUP_SELECT_4, 32, 3) /* established */
FIELD(TIO_LB_DEBUG_LOCAL_SEL, FIELD_SELECT_3, 28, 3) /* established */
FIELD(TIO_LB_DEBUG_LOCAL_SEL, GROUP_SELECT_3, 24, 3) /* established */
FIELD(TIO_LB_DEBUG_LOCAL_SEL, FIELD_SELECT_2, 20, 3) /* established */
FIELD(TIO_LB_DEBUG_LOCAL_SEL, GROUP_SELECT_2, 16, 3) /* established */
FIELD(TIO_LB_DEBUG_LOCAL_SEL, FIELD_SELECT_1, 12, 3) /* established */
FIELD(TIO_LB_DEBUG_LOCAL_SEL, GROUP_SELECT_1, 8, 3) /* established */
FIELD(TIO_LB_DEBUG_LOCAL_SEL, FIELD_SELECT_0, 4, 3) /* established */
FIELD(TIO_LB_DEBUG_LOCAL_SEL, GROUP_SELECT_0, 0, 3) /* established */

REG64(TIO_LB_DEBUG_MUX0_SEL, 0x50100) /* established */
#define TIO_LB_DEBUG_MUX0_SEL_RSVD 0x8888888888888888ull /* established */
FIELD(TIO_LB_DEBUG_MUX0_SEL, FIELD_SELECT_7, 60, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX0_SEL, GROUP_SELECT_7, 56, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX0_SEL, FIELD_SELECT_6, 52, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX0_SEL, GROUP_SELECT_6, 48, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX0_SEL, FIELD_SELECT_5, 44, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX0_SEL, GROUP_SELECT_5, 40, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX0_SEL, FIELD_SELECT_4, 36, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX0_SEL, GROUP_SELECT_4, 32, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX0_SEL, FIELD_SELECT_3, 28, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX0_SEL, GROUP_SELECT_3, 24, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX0_SEL, FIELD_SELECT_2, 20, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX0_SEL, GROUP_SELECT_2, 16, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX0_SEL, FIELD_SELECT_1, 12, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX0_SEL, GROUP_SELECT_1, 8, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX0_SEL, FIELD_SELECT_0, 4, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX0_SEL, GROUP_SELECT_0, 0, 3) /* established */

REG64(TIO_LB_DEBUG_MUX1_SEL, 0x50180) /* established */
#define TIO_LB_DEBUG_MUX1_SEL_RSVD 0x8888888888888888ull /* established */
FIELD(TIO_LB_DEBUG_MUX1_SEL, FIELD_SELECT_7, 60, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX1_SEL, GROUP_SELECT_7, 56, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX1_SEL, FIELD_SELECT_6, 52, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX1_SEL, GROUP_SELECT_6, 48, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX1_SEL, FIELD_SELECT_5, 44, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX1_SEL, GROUP_SELECT_5, 40, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX1_SEL, FIELD_SELECT_4, 36, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX1_SEL, GROUP_SELECT_4, 32, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX1_SEL, FIELD_SELECT_3, 28, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX1_SEL, GROUP_SELECT_3, 24, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX1_SEL, FIELD_SELECT_2, 20, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX1_SEL, GROUP_SELECT_2, 16, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX1_SEL, FIELD_SELECT_1, 12, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX1_SEL, GROUP_SELECT_1, 8, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX1_SEL, FIELD_SELECT_0, 4, 3) /* established */
FIELD(TIO_LB_DEBUG_MUX1_SEL, GROUP_SELECT_0, 0, 3) /* established */

REG64(TIO_LB_DEBUG_COMPARE_SEL, 0x50200) /* established */
#define TIO_LB_DEBUG_COMPARE_SEL_RSVD 0x8888888888888888ull /* established */
FIELD(TIO_LB_DEBUG_COMPARE_SEL, FIELD_SELECT_7, 60, 3) /* established */
FIELD(TIO_LB_DEBUG_COMPARE_SEL, GROUP_SELECT_7, 56, 3) /* established */
FIELD(TIO_LB_DEBUG_COMPARE_SEL, FIELD_SELECT_6, 52, 3) /* established */
FIELD(TIO_LB_DEBUG_COMPARE_SEL, GROUP_SELECT_6, 48, 3) /* established */
FIELD(TIO_LB_DEBUG_COMPARE_SEL, FIELD_SELECT_5, 44, 3) /* established */
FIELD(TIO_LB_DEBUG_COMPARE_SEL, GROUP_SELECT_5, 40, 3) /* established */
FIELD(TIO_LB_DEBUG_COMPARE_SEL, FIELD_SELECT_4, 36, 3) /* established */
FIELD(TIO_LB_DEBUG_COMPARE_SEL, GROUP_SELECT_4, 32, 3) /* established */
FIELD(TIO_LB_DEBUG_COMPARE_SEL, FIELD_SELECT_3, 28, 3) /* established */
FIELD(TIO_LB_DEBUG_COMPARE_SEL, GROUP_SELECT_3, 24, 3) /* established */
FIELD(TIO_LB_DEBUG_COMPARE_SEL, FIELD_SELECT_2, 20, 3) /* established */
FIELD(TIO_LB_DEBUG_COMPARE_SEL, GROUP_SELECT_2, 16, 3) /* established */
FIELD(TIO_LB_DEBUG_COMPARE_SEL, FIELD_SELECT_1, 12, 3) /* established */
FIELD(TIO_LB_DEBUG_COMPARE_SEL, GROUP_SELECT_1, 8, 3) /* established */
FIELD(TIO_LB_DEBUG_COMPARE_SEL, FIELD_SELECT_0, 4, 3) /* established */
FIELD(TIO_LB_DEBUG_COMPARE_SEL, GROUP_SELECT_0, 0, 3) /* established */

REG64(TIO_LB_ERROR_DETAIL_1, 0x50280) /* established */
#define TIO_LB_ERROR_DETAIL_1_RSVD 0x600cfc0000000000ull /* established */
FIELD(TIO_LB_ERROR_DETAIL_1, VALID, 63, 1) /* established */
FIELD(TIO_LB_ERROR_DETAIL_1, ECHO, 52, 9) /* established */
FIELD(TIO_LB_ERROR_DETAIL_1, DATA_ERR, 49, 1) /* established */
FIELD(TIO_LB_ERROR_DETAIL_1, HDR_ERR, 48, 1) /* established */
FIELD(TIO_LB_ERROR_DETAIL_1, DEST, 40, 2) /* established */
FIELD(TIO_LB_ERROR_DETAIL_1, SOURCE_CHIPLET_ID, 38, 2) /* established */
FIELD(TIO_LB_ERROR_DETAIL_1, SOURCE_NODE_ID, 24, 14) /* established */
FIELD(TIO_LB_ERROR_DETAIL_1, SUPPL, 8, 16) /* established */
FIELD(TIO_LB_ERROR_DETAIL_1, COMMAND, 0, 8) /* established */

REG64(TIO_LB_ERROR_DETAIL_2, 0x50300) /* established */
#define TIO_LB_ERROR_DETAIL_2_RSVD 0xfffe000000000000ull /* established */
FIELD(TIO_LB_ERROR_DETAIL_2, ADDRESS, 0, 49) /* established */

REG64(TIO_LB_ERROR_DETAIL_3, 0x50380) /* established */
FIELD(TIO_LB_ERROR_DETAIL_3, DATA, 0, 64) /* established */

REG64(TIO_LB_ERROR_DETAIL_4, 0x50400) /* established */
FIELD(TIO_LB_ERROR_DETAIL_4, ROUTE, 0, 64) /* established */

REG64(TIO_LB_ERROR_MASK, 0x50480) /* established */
#define TIO_LB_ERROR_MASK_RSVD 0xfffffffffe807c00ull /* established */
FIELD(TIO_LB_ERROR_MASK, RP_BAD_REPLY, 24, 1) /* established */
FIELD(TIO_LB_ERROR_MASK, RP_CREDIT_OVERFLOW, 22, 1) /* established */
FIELD(TIO_LB_ERROR_MASK, RQ_CREDIT_OVERFLOW, 21, 1) /* established */
FIELD(TIO_LB_ERROR_MASK, UNEXP_VALID, 20, 1) /* established */
FIELD(TIO_LB_ERROR_MASK, RP_FIFO_ERROR, 19, 1) /* established */
FIELD(TIO_LB_ERROR_MASK, RQ_FIFO_ERROR, 18, 1) /* established */
FIELD(TIO_LB_ERROR_MASK, GCLK_DROP, 17, 1) /* established */
FIELD(TIO_LB_ERROR_MASK, VECTOR_RP_ROUTE_ERROR, 16, 1) /* established */
FIELD(TIO_LB_ERROR_MASK, VECTOR_RQ_ROUTE_ERROR, 15, 1) /* established */
FIELD(TIO_LB_ERROR_MASK, RQ_TIME_OUT, 9, 1) /* established */
FIELD(TIO_LB_ERROR_MASK, RQ_BAD_ADDR, 8, 1) /* established */
FIELD(TIO_LB_ERROR_MASK, RP_BAD_DATA, 7, 1) /* established */
FIELD(TIO_LB_ERROR_MASK, RQ_BAD_DATA, 6, 1) /* established */
FIELD(TIO_LB_ERROR_MASK, RP_LONG, 5, 1) /* established */
FIELD(TIO_LB_ERROR_MASK, RQ_LONG, 4, 1) /* established */
FIELD(TIO_LB_ERROR_MASK, RP_SHORT, 3, 1) /* established */
FIELD(TIO_LB_ERROR_MASK, RQ_SHORT, 2, 1) /* established */
FIELD(TIO_LB_ERROR_MASK, RP_BAD_CMD, 1, 1) /* established */
FIELD(TIO_LB_ERROR_MASK, RQ_BAD_CMD, 0, 1) /* established */

REG64(TIO_LB_ERROR_OVERFLOW, 0x50500) /* established */
#define TIO_LB_ERROR_OVERFLOW_RSVD 0xfffffffffe807c00ull /* established */
FIELD(TIO_LB_ERROR_OVERFLOW, RP_BAD_REPLY_OVRFL, 24, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW, RP_CREDIT_OVERFLOW_OVRFL, 22, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW, RQ_CREDIT_OVERFLOW_OVRFL, 21, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW, UNEXP_VALID_OVRFL, 20, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW, RP_FIFO_ERROR_OVRFL, 19, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW, RQ_FIFO_ERROR_OVRFL, 18, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW, GCLK_DROP_OVRFL, 17, 1) /* established */
/* established */
FIELD(TIO_LB_ERROR_OVERFLOW, VECTOR_RP_ROUTE_ERROR_OVRFL, 16, 1)
/* established */
FIELD(TIO_LB_ERROR_OVERFLOW, VECTOR_RQ_ROUTE_ERROR_OVRFL, 15, 1)
FIELD(TIO_LB_ERROR_OVERFLOW, RQ_TIME_OUT_OVRFL, 9, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW, RQ_BAD_ADDR_OVRFL, 8, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW, RP_BAD_DATA_OVRFL, 7, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW, RQ_BAD_DATA_OVRFL, 6, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW, RP_LONG_OVRFL, 5, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW, RQ_LONG_OVRFL, 4, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW, RP_SHORT_OVRFL, 3, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW, RQ_SHORT_OVRFL, 2, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW, RP_BAD_CMD_OVRFL, 1, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW, RQ_BAD_CMD_OVRFL, 0, 1) /* established */

REG64(TIO_LB_ERROR_OVERFLOW_ALIAS, 0x50508) /* established */
#define TIO_LB_ERROR_OVERFLOW_ALIAS_RSVD 0xfffffffffe807c00ull /* established */
FIELD(TIO_LB_ERROR_OVERFLOW_ALIAS, RP_BAD_REPLY_OVRFL, 24, 1) /* established */
/* established */
FIELD(TIO_LB_ERROR_OVERFLOW_ALIAS, RP_CREDIT_OVERFLOW_OVRFL, 22, 1)
/* established */
FIELD(TIO_LB_ERROR_OVERFLOW_ALIAS, RQ_CREDIT_OVERFLOW_OVRFL, 21, 1)
FIELD(TIO_LB_ERROR_OVERFLOW_ALIAS, UNEXP_VALID_OVRFL, 20, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW_ALIAS, RP_FIFO_ERROR_OVRFL, 19, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW_ALIAS, RQ_FIFO_ERROR_OVRFL, 18, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW_ALIAS, GCLK_DROP_OVRFL, 17, 1) /* established */
/* established */
FIELD(TIO_LB_ERROR_OVERFLOW_ALIAS, VECTOR_RP_ROUTE_ERROR_OVRFL, 16, 1)
/* established */
FIELD(TIO_LB_ERROR_OVERFLOW_ALIAS, VECTOR_RQ_ROUTE_ERROR_OVRFL, 15, 1)
FIELD(TIO_LB_ERROR_OVERFLOW_ALIAS, RQ_TIME_OUT_OVRFL, 9, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW_ALIAS, RQ_BAD_ADDR_OVRFL, 8, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW_ALIAS, RP_BAD_DATA_OVRFL, 7, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW_ALIAS, RQ_BAD_DATA_OVRFL, 6, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW_ALIAS, RP_LONG_OVRFL, 5, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW_ALIAS, RQ_LONG_OVRFL, 4, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW_ALIAS, RP_SHORT_OVRFL, 3, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW_ALIAS, RQ_SHORT_OVRFL, 2, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW_ALIAS, RP_BAD_CMD_OVRFL, 1, 1) /* established */
FIELD(TIO_LB_ERROR_OVERFLOW_ALIAS, RQ_BAD_CMD_OVRFL, 0, 1) /* established */

REG64(TIO_LB_ERROR_SUMMARY, 0x50580) /* established */
#define TIO_LB_ERROR_SUMMARY_RSVD 0xfffffffffe807c00ull /* established */
FIELD(TIO_LB_ERROR_SUMMARY, RP_BAD_REPLY, 24, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY, RP_CREDIT_OVERFLOW, 22, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY, RQ_CREDIT_OVERFLOW, 21, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY, UNEXP_VALID, 20, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY, RP_FIFO_ERROR, 19, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY, RQ_FIFO_ERROR, 18, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY, GCLK_DROP, 17, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY, VECTOR_RP_ROUTE_ERROR, 16, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY, VECTOR_RQ_ROUTE_ERROR, 15, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY, RQ_TIME_OUT, 9, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY, RQ_BAD_ADDR, 8, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY, RP_BAD_DATA, 7, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY, RQ_BAD_DATA, 6, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY, RP_LONG, 5, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY, RQ_LONG, 4, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY, RP_SHORT, 3, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY, RQ_SHORT, 2, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY, RP_BAD_CMD, 1, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY, RQ_BAD_CMD, 0, 1) /* established */

REG64(TIO_LB_ERROR_SUMMARY_ALIAS, 0x50588) /* established */
#define TIO_LB_ERROR_SUMMARY_ALIAS_RSVD 0xfffffffffe807c00ull /* established */
FIELD(TIO_LB_ERROR_SUMMARY_ALIAS, RP_BAD_REPLY, 24, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY_ALIAS, RP_CREDIT_OVERFLOW, 22, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY_ALIAS, RQ_CREDIT_OVERFLOW, 21, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY_ALIAS, UNEXP_VALID, 20, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY_ALIAS, RP_FIFO_ERROR, 19, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY_ALIAS, RQ_FIFO_ERROR, 18, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY_ALIAS, GCLK_DROP, 17, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY_ALIAS, VECTOR_RP_ROUTE_ERROR, 16, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY_ALIAS, VECTOR_RQ_ROUTE_ERROR, 15, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY_ALIAS, RQ_TIME_OUT, 9, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY_ALIAS, RQ_BAD_ADDR, 8, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY_ALIAS, RP_BAD_DATA, 7, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY_ALIAS, RQ_BAD_DATA, 6, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY_ALIAS, RP_LONG, 5, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY_ALIAS, RQ_LONG, 4, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY_ALIAS, RP_SHORT, 3, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY_ALIAS, RQ_SHORT, 2, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY_ALIAS, RP_BAD_CMD, 1, 1) /* established */
FIELD(TIO_LB_ERROR_SUMMARY_ALIAS, RQ_BAD_CMD, 0, 1) /* established */

REG64(TIO_LB_FIRST_ERROR, 0x50600) /* established */
#define TIO_LB_FIRST_ERROR_RSVD 0xfffffffffe807c00ull /* established */
FIELD(TIO_LB_FIRST_ERROR, RP_BAD_REPLY, 24, 1) /* established */
FIELD(TIO_LB_FIRST_ERROR, RP_CREDIT_OVERFLOW, 22, 1) /* established */
FIELD(TIO_LB_FIRST_ERROR, RQ_CREDIT_OVERFLOW, 21, 1) /* established */
FIELD(TIO_LB_FIRST_ERROR, UNEXP_VALID, 20, 1) /* established */
FIELD(TIO_LB_FIRST_ERROR, RP_FIFO_ERROR, 19, 1) /* established */
FIELD(TIO_LB_FIRST_ERROR, RQ_FIFO_ERROR, 18, 1) /* established */
FIELD(TIO_LB_FIRST_ERROR, GCLK_DROP, 17, 1) /* established */
FIELD(TIO_LB_FIRST_ERROR, VECTOR_RP_ROUTE_ERROR, 16, 1) /* established */
FIELD(TIO_LB_FIRST_ERROR, VECTOR_RQ_ROUTE_ERROR, 15, 1) /* established */
FIELD(TIO_LB_FIRST_ERROR, RQ_TIME_OUT, 9, 1) /* established */
FIELD(TIO_LB_FIRST_ERROR, RQ_BAD_ADDR, 8, 1) /* established */
FIELD(TIO_LB_FIRST_ERROR, RP_BAD_DATA, 7, 1) /* established */
FIELD(TIO_LB_FIRST_ERROR, RQ_BAD_DATA, 6, 1) /* established */
FIELD(TIO_LB_FIRST_ERROR, RP_LONG, 5, 1) /* established */
FIELD(TIO_LB_FIRST_ERROR, RQ_LONG, 4, 1) /* established */
FIELD(TIO_LB_FIRST_ERROR, RP_SHORT, 3, 1) /* established */
FIELD(TIO_LB_FIRST_ERROR, RQ_SHORT, 2, 1) /* established */
FIELD(TIO_LB_FIRST_ERROR, RP_BAD_CMD, 1, 1) /* established */
FIELD(TIO_LB_FIRST_ERROR, RQ_BAD_CMD, 0, 1) /* established */

REG64(TIO_LB_LAST_CREDIT, 0x50680) /* established */
#define TIO_LB_LAST_CREDIT_RSVD 0xfffffffff003fc20ull /* established */
FIELD(TIO_LB_LAST_CREDIT, LOQ_RP_CREDIT, 23, 5) /* established */
FIELD(TIO_LB_LAST_CREDIT, LOQ_RQ_CREDIT, 18, 5) /* established */
FIELD(TIO_LB_LAST_CREDIT, LIQ_RP_CREDIT, 6, 4) /* established */
FIELD(TIO_LB_LAST_CREDIT, LIQ_RQ_CREDIT, 0, 5) /* established */

REG64(TIO_LB_COMPARE_COMPARE, 0x50780) /* established */
#define TIO_LB_COMPARE_COMPARE_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_LB_COMPARE_COMPARE, MASK, 0, 32) /* established */

REG64(TIO_LB_TRIGGER_DATA, 0x50800) /* established */
#define TIO_LB_TRIGGER_DATA_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_LB_TRIGGER_DATA, COMPARE_PATTERN, 0, 32) /* established */

REG64(TIO_CPU_PERM0, 0x60000) /* established */
FIELD(TIO_CPU_PERM0, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_CPU_PERM1, 0x60080) /* established */
FIELD(TIO_CPU_PERM1, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_CPU_PERM2, 0x60100) /* established */
FIELD(TIO_CPU_PERM2, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_CPU_PERM3, 0x60180) /* established */
FIELD(TIO_CPU_PERM3, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_CPU_PERM_OVR, 0x60200) /* established */
FIELD(TIO_CPU_PERM_OVR, OVERRIDE, 0, 64) /* established */

REG64(TIO_EXT_IO_PERM0, 0x60280) /* established */
FIELD(TIO_EXT_IO_PERM0, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_EXT_IO_PERM1, 0x60300) /* established */
FIELD(TIO_EXT_IO_PERM1, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_EXT_IO_PERM2, 0x60380) /* established */
FIELD(TIO_EXT_IO_PERM2, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_EXT_IO_PERM3, 0x60400) /* established */
FIELD(TIO_EXT_IO_PERM3, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_CHIPLET_ID_CONFIG, 0x60480) /* established */
#define TIO_CHIPLET_ID_CONFIG_RSVD 0xfffffffffffff0f0ull /* established */
FIELD(TIO_CHIPLET_ID_CONFIG, EXT_IO_ID, 8, 4) /* established */
FIELD(TIO_CHIPLET_ID_CONFIG, CPU_ID, 0, 4) /* established */

REG64(TIO_GC_FIL_CTRL, 0x60680) /* established */
#define TIO_GC_FIL_CTRL_RSVD 0xfc00c00c00e000e0ull /* established */
FIELD(TIO_GC_FIL_CTRL, ERROR_COUNTER, 48, 10) /* established */
FIELD(TIO_GC_FIL_CTRL, DROPOUT_THRESH, 36, 10) /* established */
FIELD(TIO_GC_FIL_CTRL, DROPOUT_COUNTER, 24, 10) /* established */
FIELD(TIO_GC_FIL_CTRL, MASK_ENABLE, 20, 1) /* established */
FIELD(TIO_GC_FIL_CTRL, MASK_COUNTER, 8, 12) /* established */
FIELD(TIO_GC_FIL_CTRL, OFFSET, 0, 5) /* established */

REG64(TIO_GC_SRC_CTRL, 0x60700) /* established */
#define TIO_GC_SRC_CTRL_RSVD 0xfffffffcec00c00eull /* established */
FIELD(TIO_GC_SRC_CTRL, SOURCE_SEL, 32, 2) /* established */
FIELD(TIO_GC_SRC_CTRL, TOGGLE_BIT, 28, 1) /* established */
FIELD(TIO_GC_SRC_CTRL, COUNTER, 16, 10) /* established */
FIELD(TIO_GC_SRC_CTRL, MAX_COUNT, 4, 10) /* established */
FIELD(TIO_GC_SRC_CTRL, ENABLE_COUNTER, 0, 1) /* established */

REG64(TIO_HARD_RESET, 0x60780) /* established */
#define TIO_HARD_RESET_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_HARD_RESET, HARD_RESET, 0, 1) /* established */

REG64(TIO_CPU_ACCESS0, 0x60800) /* established */
FIELD(TIO_CPU_ACCESS0, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_CPU_ACCESS1, 0x60880) /* established */
FIELD(TIO_CPU_ACCESS1, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_CPU_ACCESS2, 0x60900) /* established */
FIELD(TIO_CPU_ACCESS2, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_CPU_ACCESS3, 0x60980) /* established */
FIELD(TIO_CPU_ACCESS3, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_EXT_IOI_ACCESS0, 0x60a00) /* established */
FIELD(TIO_EXT_IOI_ACCESS0, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_EXT_IOI_ACCESS1, 0x60a80) /* established */
FIELD(TIO_EXT_IOI_ACCESS1, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_EXT_IOI_ACCESS2, 0x60b00) /* established */
FIELD(TIO_EXT_IOI_ACCESS2, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_EXT_IOI_ACCESS3, 0x60b80) /* established */
FIELD(TIO_EXT_IOI_ACCESS3, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_JTAG_CONFIG, 0x60e00) /* established */
#define TIO_JTAG_CONFIG_RSVD 0xffffffffff800000ull /* established */
FIELD(TIO_JTAG_CONFIG, JTAG_CONFIG_AUX, 19, 4) /* established */
FIELD(TIO_JTAG_CONFIG, JSEL_TP5, 18, 1) /* established */
FIELD(TIO_JTAG_CONFIG, JSEL_TP4, 17, 1) /* established */
FIELD(TIO_JTAG_CONFIG, JSEL_B0, 16, 1) /* established */
FIELD(TIO_JTAG_CONFIG, WARM_FENCE_ENABLE, 15, 1) /* established */
FIELD(TIO_JTAG_CONFIG, SIM_RESET_N, 14, 1) /* established */
FIELD(TIO_JTAG_CONFIG, CP1_TT_IO_PULL_UP_CONTROL, 13, 1) /* established */
FIELD(TIO_JTAG_CONFIG, CP0_TT_IO_PULL_UP_CONTROL, 12, 1) /* established */
FIELD(TIO_JTAG_CONFIG, CP1_MCPP_IO_MODE_CONTROL, 11, 1) /* established */
FIELD(TIO_JTAG_CONFIG, CP0_MCPP_IO_MODE_CONTROL, 10, 1) /* established */
FIELD(TIO_JTAG_CONFIG, P_CP1_BUS_INT_ARB_EN, 9, 1) /* established */
FIELD(TIO_JTAG_CONFIG, P_CP1_BUS_PCIX_EN, 8, 1) /* established */
FIELD(TIO_JTAG_CONFIG, P_CP1_BUS_PCI_SPEED_SEL_I, 5, 3) /* established */
FIELD(TIO_JTAG_CONFIG, P_CP0_BUS_INT_ARB_EN, 4, 1) /* established */
FIELD(TIO_JTAG_CONFIG, P_CP0_BUS_PCIX_EN, 3, 1) /* established */
FIELD(TIO_JTAG_CONFIG, P_CP0_BUS_PCI_SPEED_SEL_I, 0, 3) /* established */

REG64(TIO_NODE_ID, 0x60e80) /* established */
#define TIO_NODE_ID_RESET 0x20000124422049ull /* inferred */
#define TIO_NODE_ID_RSVD 0xe2c0c00000000000ull /* established */
FIELD(TIO_NODE_ID, ICE_CHIPLET_ID, 59, 2) /* established */
FIELD(TIO_NODE_ID, SYSTEM_TYPE, 58, 1) /* established */
FIELD(TIO_NODE_ID, NI_PORT, 56, 1) /* established */
FIELD(TIO_NODE_ID, NODES_PER_BIT_POW2, 48, 6) /* inferred */
FIELD(TIO_NODE_ID, NODE, 32, 14) /* established */
FIELD(TIO_NODE_ID, REV, 28, 4) /* established */
FIELD(TIO_NODE_ID, PART, 12, 16) /* established */
FIELD(TIO_NODE_ID, MFG, 1, 11) /* established */
FIELD(TIO_NODE_ID, FORCE1, 0, 1) /* established */

REG64(TIO_SOFT_RESET, 0x61100) /* established */
#define TIO_SOFT_RESET_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_SOFT_RESET, SOFT_RESET, 0, 1) /* established */

REG64(TIO_AUTO_REPLY_ENABLE0, 0x62000) /* established */
FIELD(TIO_AUTO_REPLY_ENABLE0, ENABLE0, 0, 64) /* established */

REG64(TIO_AUTO_REPLY_ENABLE1, 0x62080) /* established */
FIELD(TIO_AUTO_REPLY_ENABLE1, ENABLE1, 0, 64) /* established */

REG64(TIO_AUTO_REPLY_HEADER0, 0x62100) /* established */
FIELD(TIO_AUTO_REPLY_HEADER0, HEADER0, 0, 64) /* established */

REG64(TIO_AUTO_REPLY_HEADER1, 0x62180) /* established */
FIELD(TIO_AUTO_REPLY_HEADER1, HEADER1, 0, 64) /* established */

REG64(TIO_ENABLE_RP_AUTO_REPLY, 0x62200) /* established */
#define TIO_ENABLE_RP_AUTO_REPLY_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_ENABLE_RP_AUTO_REPLY, ENABLE, 0, 1) /* established */

REG64(TIO_ENABLE_RQ_AUTO_REPLY, 0x62280) /* established */
#define TIO_ENABLE_RQ_AUTO_REPLY_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_ENABLE_RQ_AUTO_REPLY, ENABLE, 0, 1) /* established */

REG64(TIO_DIAG_MSG_CNTRL, 0x63000) /* established */
#define TIO_DIAG_MSG_CNTRL_RSVD 0x3fffffffffff0000ull /* established */
FIELD(TIO_DIAG_MSG_CNTRL, BUSY, 63, 1) /* established */
FIELD(TIO_DIAG_MSG_CNTRL, START, 62, 1) /* established */
FIELD(TIO_DIAG_MSG_CNTRL, SUPPRESS_HEADER_ENABLE, 15, 1) /* established */
FIELD(TIO_DIAG_MSG_CNTRL, EXTRA_HEADER_FLAG_ENABLE, 14, 1) /* established */
FIELD(TIO_DIAG_MSG_CNTRL, PORT, 13, 1) /* established */
FIELD(TIO_DIAG_MSG_CNTRL, ERROR_INJECT_ENABLE, 12, 1) /* established */
FIELD(TIO_DIAG_MSG_CNTRL, ERROR_INJECT_POINT, 6, 6) /* established */
FIELD(TIO_DIAG_MSG_CNTRL, MSG_LENGTH, 0, 6) /* established */

REG64(TIO_DIAG_MSG_DATA0L, 0x63080) /* established */
FIELD(TIO_DIAG_MSG_DATA0L, DATA_LOWER, 0, 64) /* established */

REG64(TIO_DIAG_MSG_DATA0U, 0x63100) /* established */
FIELD(TIO_DIAG_MSG_DATA0U, DATA_UPPER, 0, 64) /* established */

REG64(TIO_DIAG_MSG_DATA1L, 0x63180) /* established */
FIELD(TIO_DIAG_MSG_DATA1L, DATA_LOWER, 0, 64) /* established */

REG64(TIO_DIAG_MSG_DATA1U, 0x63200) /* established */
FIELD(TIO_DIAG_MSG_DATA1U, DATA_UPPER, 0, 64) /* established */

REG64(TIO_DIAG_MSG_DATA2L, 0x63280) /* established */
FIELD(TIO_DIAG_MSG_DATA2L, DATA_LOWER, 0, 64) /* established */

REG64(TIO_DIAG_MSG_DATA2U, 0x63300) /* established */
FIELD(TIO_DIAG_MSG_DATA2U, DATA_UPPER, 0, 64) /* established */

REG64(TIO_DIAG_MSG_DATA3L, 0x63380) /* established */
FIELD(TIO_DIAG_MSG_DATA3L, DATA_LOWER, 0, 64) /* established */

REG64(TIO_DIAG_MSG_DATA3U, 0x63400) /* established */
FIELD(TIO_DIAG_MSG_DATA3U, DATA_UPPER, 0, 64) /* established */

REG64(TIO_DIAG_MSG_DATA4L, 0x63480) /* established */
FIELD(TIO_DIAG_MSG_DATA4L, DATA_LOWER, 0, 64) /* established */

REG64(TIO_DIAG_MSG_DATA4U, 0x63500) /* established */
FIELD(TIO_DIAG_MSG_DATA4U, DATA_UPPER, 0, 64) /* established */

REG64(TIO_DIAG_MSG_DATA5L, 0x63580) /* established */
FIELD(TIO_DIAG_MSG_DATA5L, DATA_LOWER, 0, 64) /* established */

REG64(TIO_DIAG_MSG_DATA5U, 0x63600) /* established */
FIELD(TIO_DIAG_MSG_DATA5U, DATA_UPPER, 0, 64) /* established */

REG64(TIO_DIAG_MSG_DATA6L, 0x63680) /* established */
FIELD(TIO_DIAG_MSG_DATA6L, DATA_LOWER, 0, 64) /* established */

REG64(TIO_DIAG_MSG_DATA6U, 0x63700) /* established */
FIELD(TIO_DIAG_MSG_DATA6U, DATA_UPPER, 0, 64) /* established */

REG64(TIO_DIAG_MSG_DATA7L, 0x63780) /* established */
FIELD(TIO_DIAG_MSG_DATA7L, DATA_LOWER, 0, 64) /* established */

REG64(TIO_DIAG_MSG_DATA7U, 0x63800) /* established */
FIELD(TIO_DIAG_MSG_DATA7U, DATA_UPPER, 0, 64) /* established */

REG64(TIO_DIAG_MSG_DATA8L, 0x63880) /* established */
FIELD(TIO_DIAG_MSG_DATA8L, DATA_LOWER, 0, 64) /* established */

REG64(TIO_DIAG_MSG_DATA8U, 0x63900) /* established */
FIELD(TIO_DIAG_MSG_DATA8U, DATA_UPPER, 0, 64) /* established */

REG64(TIO_DIAG_MSG_HDR0, 0x63980) /* established */
FIELD(TIO_DIAG_MSG_HDR0, HEADER0, 0, 64) /* established */

REG64(TIO_DIAG_MSG_HDR1, 0x63a00) /* established */
FIELD(TIO_DIAG_MSG_HDR1, HEADER1, 0, 64) /* established */

REG64(TIO_DEBUG_SELECT, 0x64000) /* established */
#define TIO_DEBUG_SELECT_RSVD 0x7007000000000000ull /* established */
FIELD(TIO_DEBUG_SELECT, COMPARE_ENABLE, 63, 1) /* established */
FIELD(TIO_DEBUG_SELECT, SEL_AEGIS, 51, 9) /* established */
FIELD(TIO_DEBUG_SELECT, GROUP_SELECT_7, 45, 3) /* established */
FIELD(TIO_DEBUG_SELECT, FIELD_SELECT_7, 42, 3) /* established */
FIELD(TIO_DEBUG_SELECT, GROUP_SELECT_6, 39, 3) /* established */
FIELD(TIO_DEBUG_SELECT, FIELD_SELECT_6, 36, 3) /* established */
FIELD(TIO_DEBUG_SELECT, GROUP_SELECT_5, 33, 3) /* established */
FIELD(TIO_DEBUG_SELECT, FIELD_SELECT_5, 30, 3) /* established */
FIELD(TIO_DEBUG_SELECT, GROUP_SELECT_4, 27, 3) /* established */
FIELD(TIO_DEBUG_SELECT, FIELD_SELECT_4, 24, 3) /* established */
FIELD(TIO_DEBUG_SELECT, GROUP_SELECT_3, 21, 3) /* established */
FIELD(TIO_DEBUG_SELECT, FIELD_SELECT_3, 18, 3) /* established */
FIELD(TIO_DEBUG_SELECT, GROUP_SELECT_2, 15, 3) /* established */
FIELD(TIO_DEBUG_SELECT, FIELD_SELECT_2, 12, 3) /* established */
FIELD(TIO_DEBUG_SELECT, GROUP_SELECT_1, 9, 3) /* established */
FIELD(TIO_DEBUG_SELECT, FIELD_SELECT_1, 6, 3) /* established */
FIELD(TIO_DEBUG_SELECT, GROUP_SELECT_0, 3, 3) /* established */
FIELD(TIO_DEBUG_SELECT, FIELD_SELECT_0, 0, 3) /* established */

REG64(TIO_COMPARE_COMPARE_MASK, 0x64080) /* established */
#define TIO_COMPARE_COMPARE_MASK_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_COMPARE_COMPARE_MASK, MASK, 0, 32) /* established */

REG64(TIO_COMPARE_COMPARE_PATTERN, 0x64100) /* established */
#define TIO_COMPARE_COMPARE_PATTERN_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_COMPARE_COMPARE_PATTERN, DATA, 0, 32) /* established */

REG64(TIO_COMPARE_SEL, 0x64180) /* established */
#define TIO_COMPARE_SEL_RSVD 0x8888888888888888ull /* established */
FIELD(TIO_COMPARE_SEL, FIELD_SELECT_7, 60, 3) /* established */
FIELD(TIO_COMPARE_SEL, GROUP_SELECT_7, 56, 3) /* established */
FIELD(TIO_COMPARE_SEL, FIELD_SELECT_6, 52, 3) /* established */
FIELD(TIO_COMPARE_SEL, GROUP_SELECT_6, 48, 3) /* established */
FIELD(TIO_COMPARE_SEL, FIELD_SELECT_5, 44, 3) /* established */
FIELD(TIO_COMPARE_SEL, GROUP_SELECT_5, 40, 3) /* established */
FIELD(TIO_COMPARE_SEL, FIELD_SELECT_4, 36, 3) /* established */
FIELD(TIO_COMPARE_SEL, GROUP_SELECT_4, 32, 3) /* established */
FIELD(TIO_COMPARE_SEL, FIELD_SELECT_3, 28, 3) /* established */
FIELD(TIO_COMPARE_SEL, GROUP_SELECT_3, 24, 3) /* established */
FIELD(TIO_COMPARE_SEL, FIELD_SELECT_2, 20, 3) /* established */
FIELD(TIO_COMPARE_SEL, GROUP_SELECT_2, 16, 3) /* established */
FIELD(TIO_COMPARE_SEL, FIELD_SELECT_1, 12, 3) /* established */
FIELD(TIO_COMPARE_SEL, GROUP_SELECT_1, 8, 3) /* established */
FIELD(TIO_COMPARE_SEL, FIELD_SELECT_0, 4, 3) /* established */
FIELD(TIO_COMPARE_SEL, GROUP_SELECT_0, 0, 3) /* established */

REG64(TIO_OB_LA_CONTROL, 0x64200) /* established */
#define TIO_OB_LA_CONTROL_RSVD 0xfffffffec000fff0ull /* established */
FIELD(TIO_OB_LA_CONTROL, RESET, 32, 1) /* established */
FIELD(TIO_OB_LA_CONTROL, NODE_ID, 16, 14) /* established */
FIELD(TIO_OB_LA_CONTROL, WRAP_MEM, 3, 1) /* established */
FIELD(TIO_OB_LA_CONTROL, WRAP_BUFF, 2, 1) /* established */
FIELD(TIO_OB_LA_CONTROL, WRITE_MEM, 1, 1) /* established */
FIELD(TIO_OB_LA_CONTROL, WRITE_BUFF, 0, 1) /* established */

REG64(TIO_OB_LA_START_CONTROL, 0x64280) /* established */
#define TIO_OB_LA_START_CONTROL_RSVD 0xfffffffffffffc20ull /* established */
FIELD(TIO_OB_LA_START_CONTROL, WORD_MODE, 9, 1) /* established */
FIELD(TIO_OB_LA_START_CONTROL, TRIGGER, 8, 1) /* established */
FIELD(TIO_OB_LA_START_CONTROL, SOURCE, 7, 1) /* established */
FIELD(TIO_OB_LA_START_CONTROL, POLARITY, 6, 1) /* established */
FIELD(TIO_OB_LA_START_CONTROL, SELECT, 0, 5) /* established */

REG64(TIO_OB_LA_STOP_CONTROL, 0x64300) /* established */
#define TIO_OB_LA_STOP_CONTROL_RSVD 0xfffffffffffffe20ull /* established */
FIELD(TIO_OB_LA_STOP_CONTROL, TRIGGER, 8, 1) /* established */
FIELD(TIO_OB_LA_STOP_CONTROL, SOURCE, 7, 1) /* established */
FIELD(TIO_OB_LA_STOP_CONTROL, POLARITY, 6, 1) /* established */
FIELD(TIO_OB_LA_STOP_CONTROL, SELECT, 0, 5) /* established */

REG64(TIO_OB_LA_START_ADDRESS, 0x64380) /* established */
#define TIO_OB_LA_START_ADDRESS_RSVD 0xffffffc000000000ull /* established */
FIELD(TIO_OB_LA_START_ADDRESS, ADDRESS, 7, 31) /* established */

REG64(TIO_OB_LA_END_ADDRESS, 0x64400) /* established */
#define TIO_OB_LA_END_ADDRESS_RSVD 0xffffffc000000000ull /* established */
FIELD(TIO_OB_LA_END_ADDRESS, ADDRESS, 7, 31) /* established */

REG64(TIO_STOP_CLK_CONTROL, 0x65000) /* established */
#define TIO_STOP_CLK_CONTROL_RSVD 0xfffffffffffffe00ull /* established */
FIELD(TIO_STOP_CLK_CONTROL, ENABLE, 8, 1) /* established */
FIELD(TIO_STOP_CLK_CONTROL, MODE, 7, 1) /* established */
FIELD(TIO_STOP_CLK_CONTROL, POLARITY, 6, 1) /* established */
FIELD(TIO_STOP_CLK_CONTROL, EVENT, 5, 1) /* established */
FIELD(TIO_STOP_CLK_CONTROL, STIMULUS, 0, 5) /* established */

REG64(TIO_STOP_CLK_DELAY_PHASE, 0x65080) /* established */
#define TIO_STOP_CLK_DELAY_PHASE_RSVD 0xffffffffffffff00ull /* established */
FIELD(TIO_STOP_CLK_DELAY_PHASE, DELAY, 0, 8) /* established */

REG64(TIO_TSF_ARM_MASK, 0x66000) /* established */
FIELD(TIO_TSF_ARM_MASK, MASK, 0, 64) /* established */

REG64(TIO_TSF_COUNTER_PRESETS, 0x66080) /* established */
FIELD(TIO_TSF_COUNTER_PRESETS, COUNT_8A, 56, 8) /* established */
FIELD(TIO_TSF_COUNTER_PRESETS, COUNT_8B, 48, 8) /* established */
FIELD(TIO_TSF_COUNTER_PRESETS, COUNT_16, 32, 16) /* established */
FIELD(TIO_TSF_COUNTER_PRESETS, COUNT_32, 0, 32) /* established */

REG64(TIO_TSF_DECREMENT_CTL, 0x66100) /* established */
#define TIO_TSF_DECREMENT_CTL_RSVD 0xffffffffffff0000ull /* established */
FIELD(TIO_TSF_DECREMENT_CTL, CTL, 0, 16) /* established */

REG64(TIO_TSF_DIAG_MSG_CTL, 0x66180) /* established */
#define TIO_TSF_DIAG_MSG_CTL_RSVD 0xffffffffffffff00ull /* established */
FIELD(TIO_TSF_DIAG_MSG_CTL, ENABLE, 0, 8) /* established */

REG64(TIO_TSF_DISARM_MASK, 0x66200) /* established */
FIELD(TIO_TSF_DISARM_MASK, MASK, 0, 64) /* established */

REG64(TIO_TSF_ENABLE_CTL, 0x66280) /* established */
#define TIO_TSF_ENABLE_CTL_RSVD 0xffffffffffff0000ull /* established */
FIELD(TIO_TSF_ENABLE_CTL, CTL, 0, 16) /* established */

REG64(TIO_TSF_SOFTWARE_ARM, 0x66300) /* established */
#define TIO_TSF_SOFTWARE_ARM_RSVD 0xffffffffffffff00ull /* established */
FIELD(TIO_TSF_SOFTWARE_ARM, BIT7, 7, 1) /* established */
FIELD(TIO_TSF_SOFTWARE_ARM, BIT6, 6, 1) /* established */
FIELD(TIO_TSF_SOFTWARE_ARM, BIT5, 5, 1) /* established */
FIELD(TIO_TSF_SOFTWARE_ARM, BIT4, 4, 1) /* established */
FIELD(TIO_TSF_SOFTWARE_ARM, BIT3, 3, 1) /* established */
FIELD(TIO_TSF_SOFTWARE_ARM, BIT2, 2, 1) /* established */
FIELD(TIO_TSF_SOFTWARE_ARM, BIT1, 1, 1) /* established */
FIELD(TIO_TSF_SOFTWARE_ARM, BIT0, 0, 1) /* established */

REG64(TIO_TSF_SOFTWARE_DISARM, 0x66380) /* established */
#define TIO_TSF_SOFTWARE_DISARM_RSVD 0xffffffffffffff00ull /* established */
FIELD(TIO_TSF_SOFTWARE_DISARM, BIT7, 7, 1) /* established */
FIELD(TIO_TSF_SOFTWARE_DISARM, BIT6, 6, 1) /* established */
FIELD(TIO_TSF_SOFTWARE_DISARM, BIT5, 5, 1) /* established */
FIELD(TIO_TSF_SOFTWARE_DISARM, BIT4, 4, 1) /* established */
FIELD(TIO_TSF_SOFTWARE_DISARM, BIT3, 3, 1) /* established */
FIELD(TIO_TSF_SOFTWARE_DISARM, BIT2, 2, 1) /* established */
FIELD(TIO_TSF_SOFTWARE_DISARM, BIT1, 1, 1) /* established */
FIELD(TIO_TSF_SOFTWARE_DISARM, BIT0, 0, 1) /* established */

REG64(TIO_TSF_SOFTWARE_TRIGGERED, 0x66400) /* established */
#define TIO_TSF_SOFTWARE_TRIGGERED_RSVD 0xffffffffffffff00ull /* established */
FIELD(TIO_TSF_SOFTWARE_TRIGGERED, BIT7, 7, 1) /* established */
FIELD(TIO_TSF_SOFTWARE_TRIGGERED, BIT6, 6, 1) /* established */
FIELD(TIO_TSF_SOFTWARE_TRIGGERED, BIT5, 5, 1) /* established */
FIELD(TIO_TSF_SOFTWARE_TRIGGERED, BIT4, 4, 1) /* established */
FIELD(TIO_TSF_SOFTWARE_TRIGGERED, BIT3, 3, 1) /* established */
FIELD(TIO_TSF_SOFTWARE_TRIGGERED, BIT2, 2, 1) /* established */
FIELD(TIO_TSF_SOFTWARE_TRIGGERED, BIT1, 1, 1) /* established */
FIELD(TIO_TSF_SOFTWARE_TRIGGERED, BIT0, 0, 1) /* established */

REG64(TIO_TSF_TRIGGER_MASK, 0x66480) /* established */
FIELD(TIO_TSF_TRIGGER_MASK, MASK, 0, 64) /* established */

REG64(TIO_VEC_DATA, 0x67000) /* established */
FIELD(TIO_VEC_DATA, DATA, 0, 64) /* established */

REG64(TIO_VEC_PARMS, 0x67080) /* established */
#define TIO_VEC_PARMS_RSVD 0x3fffc00000000004ull /* established */
FIELD(TIO_VEC_PARMS, BUSY, 63, 1) /* established */
FIELD(TIO_VEC_PARMS, START, 62, 1) /* established */
FIELD(TIO_VEC_PARMS, PIO_ID, 35, 11) /* established */
FIELD(TIO_VEC_PARMS, ADDRESS, 3, 32) /* established */
FIELD(TIO_VEC_PARMS, NI_PORT, 1, 1) /* established */
FIELD(TIO_VEC_PARMS, TYPE, 0, 1) /* established */

REG64(TIO_VEC_ROUTE, 0x67100) /* established */
FIELD(TIO_VEC_ROUTE, ROUTE, 0, 64) /* established */

REG64(TIO_THROTTLE_INTERVAL, 0x68000) /* established */
#define TIO_THROTTLE_INTERVAL_RSVD 0x7fffffffc0000000ull /* established */
FIELD(TIO_THROTTLE_INTERVAL, RESET, 63, 1) /* established */
FIELD(TIO_THROTTLE_INTERVAL, COUNT, 0, 30) /* established */

REG64(TIO_THROTTLE_TIME, 0x68080) /* established */
#define TIO_THROTTLE_TIME_RSVD 0xffffffffc0000000ull /* established */
FIELD(TIO_THROTTLE_TIME, COUNT, 0, 30) /* established */

REG64(TIO_THROTTLE_ENABLE, 0x68100) /* established */
#define TIO_THROTTLE_ENABLE_RSVD 0xfffffffffffffff0ull /* established */
FIELD(TIO_THROTTLE_ENABLE, XN, 3, 1) /* established */
FIELD(TIO_THROTTLE_ENABLE, IILB, 2, 1) /* established */

REG64(TIO_FIRST_ERROR, 0x71000) /* established */
#define TIO_FIRST_ERROR_RSVD 0xfffffffffffffb72ull /* established */
FIELD(TIO_FIRST_ERROR, XN_UCE_INT, 10, 1) /* established */
FIELD(TIO_FIRST_ERROR, XN_CE_INT, 7, 1) /* established */
FIELD(TIO_FIRST_ERROR, LB_HW_INT, 3, 1) /* established */
FIELD(TIO_FIRST_ERROR, XN_HW_INT, 2, 1) /* established */
FIELD(TIO_FIRST_ERROR, ICE_HW_INT, 0, 1) /* established */

REG64(TIO_LB_HW_TIME_STAMP, 0x71100) /* established */
FIELD(TIO_LB_HW_TIME_STAMP, VALID, 63, 1) /* established */
FIELD(TIO_LB_HW_TIME_STAMP, TIME, 0, 63) /* established */

REG64(TIO_ICE_HW_TIME_STAMP, 0x71380) /* established */
FIELD(TIO_ICE_HW_TIME_STAMP, VALID, 63, 1) /* established */
FIELD(TIO_ICE_HW_TIME_STAMP, TIME, 0, 63) /* established */

REG64(TIO_XN_COR_TIME_STAMP, 0x71880) /* established */
FIELD(TIO_XN_COR_TIME_STAMP, VALID, 63, 1) /* established */
FIELD(TIO_XN_COR_TIME_STAMP, TIME, 0, 63) /* established */

REG64(TIO_XN_HW_TIME_STAMP, 0x71900) /* established */
FIELD(TIO_XN_HW_TIME_STAMP, VALID, 63, 1) /* established */
FIELD(TIO_XN_HW_TIME_STAMP, TIME, 0, 63) /* established */

REG64(TIO_XN_UNCOR_TIME_STAMP, 0x71980) /* established */
FIELD(TIO_XN_UNCOR_TIME_STAMP, VALID, 63, 1) /* established */
FIELD(TIO_XN_UNCOR_TIME_STAMP, TIME, 0, 63) /* established */

REG64(TIO_CA_HW_TIME_STAMP, 0x71a00) /* established */
FIELD(TIO_CA_HW_TIME_STAMP, VALID, 63, 1) /* established */
FIELD(TIO_CA_HW_TIME_STAMP, TIME, 0, 63) /* established */

REG64(TIO_DEBUG_PORT, 0x72000) /* established */
#define TIO_DEBUG_PORT_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_DEBUG_PORT, DEBUG_NIBBLE7, 28, 4) /* established */
FIELD(TIO_DEBUG_PORT, DEBUG_NIBBLE6, 24, 4) /* established */
FIELD(TIO_DEBUG_PORT, DEBUG_NIBBLE5, 20, 4) /* established */
FIELD(TIO_DEBUG_PORT, DEBUG_NIBBLE4, 16, 4) /* established */
FIELD(TIO_DEBUG_PORT, DEBUG_NIBBLE3, 12, 4) /* established */
FIELD(TIO_DEBUG_PORT, DEBUG_NIBBLE2, 8, 4) /* established */
FIELD(TIO_DEBUG_PORT, DEBUG_NIBBLE1, 4, 4) /* established */
FIELD(TIO_DEBUG_PORT, DEBUG_NIBBLE0, 0, 4) /* established */

REG64(TIO_AEGIS_DEBUG_DATA, 0x72080) /* established */
#define TIO_AEGIS_DEBUG_DATA_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_AEGIS_DEBUG_DATA, AEGIS_DATA, 0, 32) /* established */

REG64(TIO_LB_DEBUG_DATA, 0x72180) /* established */
#define TIO_LB_DEBUG_DATA_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_LB_DEBUG_DATA, LB_DATA, 0, 32) /* established */

REG64(TIO_ICE_DEBUG_DATA, 0x72280) /* established */
#define TIO_ICE_DEBUG_DATA_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_ICE_DEBUG_DATA, ICE_DATA, 0, 32) /* established */

REG64(TIO_XN_DEBUG_DATA, 0x72300) /* established */
#define TIO_XN_DEBUG_DATA_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_XN_DEBUG_DATA, XN_DATA, 0, 32) /* established */

REG64(TIO_OB_LA_STATUS, 0x72800) /* established */
#define TIO_OB_LA_STATUS_RSVD 0xffffff00fffe0000ull /* established */
FIELD(TIO_OB_LA_STATUS, BUFFER_ADDR, 32, 8) /* established */
FIELD(TIO_OB_LA_STATUS, RECORD, 16, 1) /* established */
FIELD(TIO_OB_LA_STATUS, NCWRF, 0, 16) /* established */

REG64(TIO_OB_LA_SEQUENCE, 0x72880) /* established */
FIELD(TIO_OB_LA_SEQUENCE, RTC, 9, 55) /* established */
FIELD(TIO_OB_LA_SEQUENCE, SEQUENCE, 0, 9) /* established */

REG64(TIO_OB_LA_CURRENT_ADDR, 0x72900) /* established */
#define TIO_OB_LA_CURRENT_ADDR_RSVD 0xffffffc000000000ull /* established */
FIELD(TIO_OB_LA_CURRENT_ADDR, ADDRESS, 7, 31) /* established */

REG64(TIO_TSF_ARMED_STATE, 0x73000) /* established */
#define TIO_TSF_ARMED_STATE_RSVD 0xffffffffffffff00ull /* established */
FIELD(TIO_TSF_ARMED_STATE, STATE, 0, 8) /* established */

REG64(TIO_TSF_COUNTER_VALUE, 0x73080) /* established */
FIELD(TIO_TSF_COUNTER_VALUE, COUNT_8A, 56, 8) /* established */
FIELD(TIO_TSF_COUNTER_VALUE, COUNT_8B, 48, 8) /* established */
FIELD(TIO_TSF_COUNTER_VALUE, COUNT_16, 32, 16) /* established */
FIELD(TIO_TSF_COUNTER_VALUE, COUNT_32, 0, 32) /* established */

REG64(TIO_TSF_TRIGGERED_STATE, 0x73100) /* established */
#define TIO_TSF_TRIGGERED_STATE_RSVD 0xffffffffffffff00ull /* established */
FIELD(TIO_TSF_TRIGGERED_STATE, STATE, 0, 8) /* established */

REG64(TIO_VEC_RDDATA, 0x74000) /* established */
FIELD(TIO_VEC_RDDATA, DATA, 0, 64) /* established */

REG64(TIO_VEC_RETURN, 0x74080) /* established */
FIELD(TIO_VEC_RETURN, ROUTE, 0, 64) /* established */

REG64(TIO_VEC_STATUS, 0x74100) /* established */
FIELD(TIO_VEC_STATUS, STATUS_VALID, 63, 1) /* established */
FIELD(TIO_VEC_STATUS, OVERRUN, 62, 1) /* established */
FIELD(TIO_VEC_STATUS, SOURCE, 46, 16) /* established */
FIELD(TIO_VEC_STATUS, PIO_ID, 35, 11) /* established */
FIELD(TIO_VEC_STATUS, ADDRESS, 3, 32) /* established */
FIELD(TIO_VEC_STATUS, TYPE, 0, 3) /* established */

REG64(TIO_VEC_STATUS_ALIAS, 0x74108) /* established */
FIELD(TIO_VEC_STATUS_ALIAS, STATUS_VALID, 63, 1) /* established */
FIELD(TIO_VEC_STATUS_ALIAS, OVERRUN, 62, 1) /* established */
FIELD(TIO_VEC_STATUS_ALIAS, SOURCE, 46, 16) /* established */
FIELD(TIO_VEC_STATUS_ALIAS, PIO_ID, 35, 11) /* established */
FIELD(TIO_VEC_STATUS_ALIAS, ADDRESS, 3, 32) /* established */
FIELD(TIO_VEC_STATUS_ALIAS, TYPE, 0, 3) /* established */

REG64(TIO_LOGIC_ANALYZER_BUFFER, 0x75000) /* established */
FIELD(TIO_LOGIC_ANALYZER_BUFFER, DATA, 0, 64) /* established */

REG64(TIO_THROTTLE_STATUS, 0x77000) /* established */
#define TIO_THROTTLE_STATUS_RSVD 0xc0000000c0000000ull /* established */
FIELD(TIO_THROTTLE_STATUS, TIME, 32, 30) /* established */
FIELD(TIO_THROTTLE_STATUS, INTERVAL, 0, 30) /* established */

REG64(TIO_PERFORMANCE_COUNT0_CONTROL, 0x80000) /* established */
/* established */
#define TIO_PERFORMANCE_COUNT0_CONTROL_RSVD 0xfffffffe00f80000ull
FIELD(TIO_PERFORMANCE_COUNT0_CONTROL, CLR_ENABLE, 32, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT0_CONTROL, CLR_MODE, 31, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT0_CONTROL, CLR_POLARITY, 30, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT0_CONTROL, CLR_EVENT, 29, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT0_CONTROL, CLR_STIMULUS, 24, 5) /* established */
FIELD(TIO_PERFORMANCE_COUNT0_CONTROL, PEAK_DET_ENABLE, 18, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT0_CONTROL, DEC_ENABLE, 17, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT0_CONTROL, INC_ENABLE, 16, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT0_CONTROL, DN_MODE, 15, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT0_CONTROL, DN_POLARITY, 14, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT0_CONTROL, DN_EVENT, 13, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT0_CONTROL, DN_STIMULUS, 8, 5) /* established */
FIELD(TIO_PERFORMANCE_COUNT0_CONTROL, UP_MODE, 7, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT0_CONTROL, UP_POLARITY, 6, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT0_CONTROL, UP_EVENT, 5, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT0_CONTROL, UP_STIMULUS, 0, 5) /* established */

REG64(TIO_PERFORMANCE_COUNT1_CONTROL, 0x90000) /* established */
/* established */
#define TIO_PERFORMANCE_COUNT1_CONTROL_RSVD 0xfffffffe00f80000ull
FIELD(TIO_PERFORMANCE_COUNT1_CONTROL, CLR_ENABLE, 32, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT1_CONTROL, CLR_MODE, 31, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT1_CONTROL, CLR_POLARITY, 30, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT1_CONTROL, CLR_EVENT, 29, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT1_CONTROL, CLR_STIMULUS, 24, 5) /* established */
FIELD(TIO_PERFORMANCE_COUNT1_CONTROL, PEAK_DET_ENABLE, 18, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT1_CONTROL, DEC_ENABLE, 17, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT1_CONTROL, INC_ENABLE, 16, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT1_CONTROL, DN_MODE, 15, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT1_CONTROL, DN_POLARITY, 14, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT1_CONTROL, DN_EVENT, 13, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT1_CONTROL, DN_STIMULUS, 8, 5) /* established */
FIELD(TIO_PERFORMANCE_COUNT1_CONTROL, UP_MODE, 7, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT1_CONTROL, UP_POLARITY, 6, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT1_CONTROL, UP_EVENT, 5, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT1_CONTROL, UP_STIMULUS, 0, 5) /* established */

REG64(TIO_PERFORMANCE_COUNT2_CONTROL, 0xa0000) /* established */
/* established */
#define TIO_PERFORMANCE_COUNT2_CONTROL_RSVD 0xfffffffe00f80000ull
FIELD(TIO_PERFORMANCE_COUNT2_CONTROL, CLR_ENABLE, 32, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT2_CONTROL, CLR_MODE, 31, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT2_CONTROL, CLR_POLARITY, 30, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT2_CONTROL, CLR_EVENT, 29, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT2_CONTROL, CLR_STIMULUS, 24, 5) /* established */
FIELD(TIO_PERFORMANCE_COUNT2_CONTROL, PEAK_DET_ENABLE, 18, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT2_CONTROL, DEC_ENABLE, 17, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT2_CONTROL, INC_ENABLE, 16, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT2_CONTROL, DN_MODE, 15, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT2_CONTROL, DN_POLARITY, 14, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT2_CONTROL, DN_EVENT, 13, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT2_CONTROL, DN_STIMULUS, 8, 5) /* established */
FIELD(TIO_PERFORMANCE_COUNT2_CONTROL, UP_MODE, 7, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT2_CONTROL, UP_POLARITY, 6, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT2_CONTROL, UP_EVENT, 5, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT2_CONTROL, UP_STIMULUS, 0, 5) /* established */

REG64(TIO_PERFORMANCE_COUNT3_CONTROL, 0xb0000) /* established */
/* established */
#define TIO_PERFORMANCE_COUNT3_CONTROL_RSVD 0xfffffffe00f80000ull
FIELD(TIO_PERFORMANCE_COUNT3_CONTROL, CLR_ENABLE, 32, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT3_CONTROL, CLR_MODE, 31, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT3_CONTROL, CLR_POLARITY, 30, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT3_CONTROL, CLR_EVENT, 29, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT3_CONTROL, CLR_STIMULUS, 24, 5) /* established */
FIELD(TIO_PERFORMANCE_COUNT3_CONTROL, PEAK_DET_ENABLE, 18, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT3_CONTROL, DEC_ENABLE, 17, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT3_CONTROL, INC_ENABLE, 16, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT3_CONTROL, DN_MODE, 15, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT3_CONTROL, DN_POLARITY, 14, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT3_CONTROL, DN_EVENT, 13, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT3_CONTROL, DN_STIMULUS, 8, 5) /* established */
FIELD(TIO_PERFORMANCE_COUNT3_CONTROL, UP_MODE, 7, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT3_CONTROL, UP_POLARITY, 6, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT3_CONTROL, UP_EVENT, 5, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT3_CONTROL, UP_STIMULUS, 0, 5) /* established */

REG64(TIO_PERFORMANCE_COUNT4_CONTROL, 0xc0000) /* established */
/* established */
#define TIO_PERFORMANCE_COUNT4_CONTROL_RSVD 0xfffffffe00f80000ull
FIELD(TIO_PERFORMANCE_COUNT4_CONTROL, CLR_ENABLE, 32, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT4_CONTROL, CLR_MODE, 31, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT4_CONTROL, CLR_POLARITY, 30, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT4_CONTROL, CLR_EVENT, 29, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT4_CONTROL, CLR_STIMULUS, 24, 5) /* established */
FIELD(TIO_PERFORMANCE_COUNT4_CONTROL, PEAK_DET_ENABLE, 18, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT4_CONTROL, DEC_ENABLE, 17, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT4_CONTROL, INC_ENABLE, 16, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT4_CONTROL, DN_MODE, 15, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT4_CONTROL, DN_POLARITY, 14, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT4_CONTROL, DN_EVENT, 13, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT4_CONTROL, DN_STIMULUS, 8, 5) /* established */
FIELD(TIO_PERFORMANCE_COUNT4_CONTROL, UP_MODE, 7, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT4_CONTROL, UP_POLARITY, 6, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT4_CONTROL, UP_EVENT, 5, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT4_CONTROL, UP_STIMULUS, 0, 5) /* established */

REG64(TIO_PERFORMANCE_COUNT5_CONTROL, 0xd0000) /* established */
/* established */
#define TIO_PERFORMANCE_COUNT5_CONTROL_RSVD 0xfffffffe00f80000ull
FIELD(TIO_PERFORMANCE_COUNT5_CONTROL, CLR_ENABLE, 32, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT5_CONTROL, CLR_MODE, 31, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT5_CONTROL, CLR_POLARITY, 30, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT5_CONTROL, CLR_EVENT, 29, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT5_CONTROL, CLR_STIMULUS, 24, 5) /* established */
FIELD(TIO_PERFORMANCE_COUNT5_CONTROL, PEAK_DET_ENABLE, 18, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT5_CONTROL, DEC_ENABLE, 17, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT5_CONTROL, INC_ENABLE, 16, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT5_CONTROL, DN_MODE, 15, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT5_CONTROL, DN_POLARITY, 14, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT5_CONTROL, DN_EVENT, 13, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT5_CONTROL, DN_STIMULUS, 8, 5) /* established */
FIELD(TIO_PERFORMANCE_COUNT5_CONTROL, UP_MODE, 7, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT5_CONTROL, UP_POLARITY, 6, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT5_CONTROL, UP_EVENT, 5, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT5_CONTROL, UP_STIMULUS, 0, 5) /* established */

REG64(TIO_PERFORMANCE_COUNT6_CONTROL, 0xe0000) /* established */
/* established */
#define TIO_PERFORMANCE_COUNT6_CONTROL_RSVD 0xfffffffe00f80000ull
FIELD(TIO_PERFORMANCE_COUNT6_CONTROL, CLR_ENABLE, 32, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT6_CONTROL, CLR_MODE, 31, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT6_CONTROL, CLR_POLARITY, 30, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT6_CONTROL, CLR_EVENT, 29, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT6_CONTROL, CLR_STIMULUS, 24, 5) /* established */
FIELD(TIO_PERFORMANCE_COUNT6_CONTROL, PEAK_DET_ENABLE, 18, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT6_CONTROL, DEC_ENABLE, 17, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT6_CONTROL, INC_ENABLE, 16, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT6_CONTROL, DN_MODE, 15, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT6_CONTROL, DN_POLARITY, 14, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT6_CONTROL, DN_EVENT, 13, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT6_CONTROL, DN_STIMULUS, 8, 5) /* established */
FIELD(TIO_PERFORMANCE_COUNT6_CONTROL, UP_MODE, 7, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT6_CONTROL, UP_POLARITY, 6, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT6_CONTROL, UP_EVENT, 5, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT6_CONTROL, UP_STIMULUS, 0, 5) /* established */

REG64(TIO_PERFORMANCE_COUNT7_CONTROL, 0xf0000) /* established */
/* established */
#define TIO_PERFORMANCE_COUNT7_CONTROL_RSVD 0xfffffffe00f80000ull
FIELD(TIO_PERFORMANCE_COUNT7_CONTROL, CLR_ENABLE, 32, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT7_CONTROL, CLR_MODE, 31, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT7_CONTROL, CLR_POLARITY, 30, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT7_CONTROL, CLR_EVENT, 29, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT7_CONTROL, CLR_STIMULUS, 24, 5) /* established */
FIELD(TIO_PERFORMANCE_COUNT7_CONTROL, PEAK_DET_ENABLE, 18, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT7_CONTROL, DEC_ENABLE, 17, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT7_CONTROL, INC_ENABLE, 16, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT7_CONTROL, DN_MODE, 15, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT7_CONTROL, DN_POLARITY, 14, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT7_CONTROL, DN_EVENT, 13, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT7_CONTROL, DN_STIMULUS, 8, 5) /* established */
FIELD(TIO_PERFORMANCE_COUNT7_CONTROL, UP_MODE, 7, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT7_CONTROL, UP_POLARITY, 6, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT7_CONTROL, UP_EVENT, 5, 1) /* established */
FIELD(TIO_PERFORMANCE_COUNT7_CONTROL, UP_STIMULUS, 0, 5) /* established */

REG64(TIO_PROFILE_DN_CONTROL, 0x100000) /* established */
#define TIO_PROFILE_DN_CONTROL_RSVD 0xffffffffffffff00ull /* established */
FIELD(TIO_PROFILE_DN_CONTROL, MODE, 7, 1) /* established */
FIELD(TIO_PROFILE_DN_CONTROL, POLARITY, 6, 1) /* established */
FIELD(TIO_PROFILE_DN_CONTROL, EVENT, 5, 1) /* established */
FIELD(TIO_PROFILE_DN_CONTROL, STIMULUS, 0, 5) /* established */

REG64(TIO_PROFILE_PEAK_CONTROL, 0x100080) /* established */
#define TIO_PROFILE_PEAK_CONTROL_RSVD 0xffffffffffffff90ull /* established */
FIELD(TIO_PROFILE_PEAK_CONTROL, POLARITY, 6, 1) /* established */
FIELD(TIO_PROFILE_PEAK_CONTROL, EVENT, 5, 1) /* established */
FIELD(TIO_PROFILE_PEAK_CONTROL, STIMULUS, 3, 1) /* established */

REG64(TIO_PROFILE_RANGE, 0x100100) /* established */
FIELD(TIO_PROFILE_RANGE, RANGE7, 56, 8) /* established */
FIELD(TIO_PROFILE_RANGE, RANGE6, 48, 8) /* established */
FIELD(TIO_PROFILE_RANGE, RANGE5, 40, 8) /* established */
FIELD(TIO_PROFILE_RANGE, RANGE4, 32, 8) /* established */
FIELD(TIO_PROFILE_RANGE, RANGE3, 24, 8) /* established */
FIELD(TIO_PROFILE_RANGE, RANGE2, 16, 8) /* established */
FIELD(TIO_PROFILE_RANGE, RANGE1, 8, 8) /* established */
FIELD(TIO_PROFILE_RANGE, RANGE0, 0, 8) /* established */

REG64(TIO_PROFILE_UP_CONTROL, 0x100180) /* established */
#define TIO_PROFILE_UP_CONTROL_RSVD 0xffffffffffffff00ull /* established */
FIELD(TIO_PROFILE_UP_CONTROL, MODE, 7, 1) /* established */
FIELD(TIO_PROFILE_UP_CONTROL, POLARITY, 6, 1) /* established */
FIELD(TIO_PROFILE_UP_CONTROL, EVENT, 5, 1) /* established */
FIELD(TIO_PROFILE_UP_CONTROL, STIMULUS, 0, 5) /* established */

REG64(TIO_PERFORMANCE_MONITOR_DESKEW, 0x101000) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_31_DELAY, 62, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_30_DELAY, 60, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_29_DELAY, 58, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_28_DELAY, 56, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_27_DELAY, 54, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_26_DELAY, 52, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_25_DELAY, 50, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_24_DELAY, 48, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_23_DELAY, 46, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_22_DELAY, 44, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_21_DELAY, 42, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_20_DELAY, 40, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_19_DELAY, 38, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_18_DELAY, 36, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_17_DELAY, 34, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_16_DELAY, 32, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_15_DELAY, 30, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_14_DELAY, 28, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_13_DELAY, 26, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_12_DELAY, 24, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_11_DELAY, 22, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_10_DELAY, 20, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_9_DELAY, 18, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_8_DELAY, 16, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_7_DELAY, 14, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_6_DELAY, 12, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_5_DELAY, 10, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_4_DELAY, 8, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_3_DELAY, 6, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_2_DELAY, 4, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_1_DELAY, 2, 2) /* established */
FIELD(TIO_PERFORMANCE_MONITOR_DESKEW, BIT_0_DELAY, 0, 2) /* established */

REG64(TIO_PERFORMANCE_COUNTER0, 0x110000) /* established */
#define TIO_PERFORMANCE_COUNTER0_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_PERFORMANCE_COUNTER0, COUNT, 0, 32) /* established */

REG64(TIO_PERFORMANCE_COUNTER1, 0x120000) /* established */
#define TIO_PERFORMANCE_COUNTER1_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_PERFORMANCE_COUNTER1, COUNT, 0, 32) /* established */

REG64(TIO_PERFORMANCE_COUNTER2, 0x130000) /* established */
#define TIO_PERFORMANCE_COUNTER2_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_PERFORMANCE_COUNTER2, COUNT, 0, 32) /* established */

REG64(TIO_PERFORMANCE_COUNTER3, 0x140000) /* established */
#define TIO_PERFORMANCE_COUNTER3_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_PERFORMANCE_COUNTER3, COUNT, 0, 32) /* established */

REG64(TIO_PERFORMANCE_COUNTER4, 0x150000) /* established */
#define TIO_PERFORMANCE_COUNTER4_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_PERFORMANCE_COUNTER4, COUNT, 0, 32) /* established */

REG64(TIO_PERFORMANCE_COUNTER5, 0x160000) /* established */
#define TIO_PERFORMANCE_COUNTER5_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_PERFORMANCE_COUNTER5, COUNT, 0, 32) /* established */

REG64(TIO_PERFORMANCE_COUNTER6, 0x170000) /* established */
#define TIO_PERFORMANCE_COUNTER6_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_PERFORMANCE_COUNTER6, COUNT, 0, 32) /* established */

REG64(TIO_PERFORMANCE_COUNTER7, 0x180000) /* established */
#define TIO_PERFORMANCE_COUNTER7_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_PERFORMANCE_COUNTER7, COUNT, 0, 32) /* established */

REG64(TIO_PROFILE_COUNTER, 0x190000) /* established */
#define TIO_PROFILE_COUNTER_RSVD 0xffffffffffffff00ull /* established */
FIELD(TIO_PROFILE_COUNTER, COUNTER, 0, 8) /* established */

REG64(TIO_PROFILE_PEAK, 0x190080) /* established */
#define TIO_PROFILE_PEAK_RSVD 0xffffffffffffff00ull /* established */
FIELD(TIO_PROFILE_PEAK, COUNTER, 0, 8) /* established */

REG64(TIO_RTC, 0x1c0000) /* established */
#define TIO_RTC_RSVD 0xff80000000000000ull /* established */
FIELD(TIO_RTC, REAL_TIME_CLOCK, 0, 55) /* established */

REG64(TIO_SCRATCH0, 0x1d0000) /* established */
FIELD(TIO_SCRATCH0, SCRATCH0, 0, 64) /* established */

REG64(TIO_SCRATCH0_ALIAS, 0x1d0008) /* established */
FIELD(TIO_SCRATCH0_ALIAS, SCRATCH0, 0, 64) /* established */

REG64(TIO_SCRATCH1, 0x1d0080) /* established */
FIELD(TIO_SCRATCH1, SCRATCH1, 0, 64) /* established */

REG64(TIO_SCRATCH1_ALIAS, 0x1d0088) /* established */
FIELD(TIO_SCRATCH1_ALIAS, SCRATCH1, 0, 64) /* established */

REG64(TIO_SCRATCH2, 0x1d0100) /* established */
FIELD(TIO_SCRATCH2, SCRATCH2, 0, 64) /* established */

REG64(TIO_SCRATCH2_ALIAS, 0x1d0108) /* established */
FIELD(TIO_SCRATCH2_ALIAS, SCRATCH2, 0, 64) /* established */

REG64(TIO_SCRATCH3, 0x1d0180) /* established */
#define TIO_SCRATCH3_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_SCRATCH3, SCRATCH3, 0, 1) /* established */

REG64(TIO_SCRATCH3_ALIAS, 0x1d0188) /* established */
#define TIO_SCRATCH3_ALIAS_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_SCRATCH3_ALIAS, SCRATCH3, 0, 1) /* established */

REG64(TIO_SCRATCH4, 0x1d0200) /* established */
#define TIO_SCRATCH4_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_SCRATCH4, SCRATCH4, 0, 1) /* established */

REG64(TIO_SCRATCH4_ALIAS, 0x1d0208) /* established */
#define TIO_SCRATCH4_ALIAS_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_SCRATCH4_ALIAS, SCRATCH4, 0, 1) /* established */

REG64(TIO_ICE_GMS_ERROR_SUMMARY, 0x20000000) /* established */
#define TIO_ICE_GMS_ERROR_SUMMARY_RSVD 0x2080e00080200080ull /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, ICE_MMR_ACC_ERR, 63, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, ICE_MMR_ADDR_ERR, 62, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, CMA_CT_TAIL_TO_ERR, 60, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, CMA_CT_UBE_ERR, 59, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, CMA_CT_SBE_ERR, 58, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, CMA_CT_PROT_ERR, 57, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, CMA_CT_BFR_OF_ERR, 56, 1) /* established */
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, PMI_TX_CT_REQ_CRED_OF_ERR, 54, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, PMI_TX_PIO_HD_RETRY_TO_ERR, 53, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, PMI_TX_PIO_NACK_CNT_OF_ERR, 52, 1)
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, PMI_RX_CT_RSP_HEAD_ERR, 51, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, PMI_RX_CT_REQ_HEAD_ERR, 50, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, PMI_RX_CT_RSP_INV_ERR, 49, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, PMI_RX_CT_REQ_INV_ERR, 48, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, FRZ_TT_INVAL_ERR, 44, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, FRZ_CT_RSP_UNEXP_ERR, 43, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, FRZ_CT_RSP_DSB_ERR, 42, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, FRZ_CT_RSP_LG_ERR, 41, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, FRZ_CT_RSP_SH_ERR, 40, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, FRZ_PRB_OF_ERR, 39, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, FRZ_PRB_TO_ERR, 38, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, FRZ_XN_GFX_RSP_LG_ERR, 37, 1) /* established */
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, FRZ_XN_GFX_REQ_ADDR_ERR, 36, 1)
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, FRZ_XN_REQ_PERM_ERR, 35, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, FRZ_XN_REQ_DSB_ERR, 34, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, FRZ_XN_REQ_LG_ERR, 33, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, FRZ_XN_REQ_SH_ERR, 32, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, RRC_CT_RD_REQ_LG_ERR, 30, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, RRC_CRB_OF_ERR, 29, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, RRC_RD_CRB_NACK_ERR, 28, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, RRC_RD_CRB_TO_ERR, 27, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, RRC_XN_RD_RSP_ACC_ERR, 26, 1) /* established */
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, RRC_XN_RD_RSP_UNEXP_ERR, 25, 1)
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, RRC_XN_RD_RSP_DSB_ERR, 24, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, RRC_XN_RD_RSP_LG_ERR, 23, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, RRC_XN_RD_RSP_SH_ERR, 22, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, SCRATCH0, 20, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, WRC_CT_WR_REQ_BAD_BE, 19, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, WRC_CT_WR_REQ_DSB_ERR, 18, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, WRC_CT_WR_REQ_LG_ERR, 17, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, WRC_CT_WR_REQ_SH_ERR, 16, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, WRC_WR_CRB_OF_ERR, 15, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, WRC_WR_CRB_NACK_ERR, 14, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, WRC_WR_CRB_TO_ERR, 13, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, WRC_XN_WR_RSP_ACC_ERR, 12, 1) /* established */
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, WRC_XN_WR_RSP_UNEXP_ERR, 11, 1)
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, WRC_XN_WR_RSP_DSB_ERR, 10, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, WRC_XN_WR_RSP_LG_ERR, 9, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, WRC_XN_WR_RSP_SH_ERR, 8, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, NPA_XN_RSP_CRED_OF_ERR, 6, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, NPA_XN_REQ_CRED_OF_ERR, 5, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, NPA_XN_REQ_BFR_OF_ERR, 4, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, NPA_XN_RSP_HEAD_ERR, 3, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, NPA_XN_REQ_HEAD_ERR, 2, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, NPA_XN_RSP_INV_ERR, 1, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY, NPA_XN_REQ_INV_ERR, 0, 1) /* established */

REG64(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, 0x20000008) /* established */
/* established */
#define TIO_ICE_GMS_ERROR_SUMMARY_ALIAS_RSVD 0x2080e00080200080ull
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, ICE_MMR_ACC_ERR, 63, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, ICE_MMR_ADDR_ERR, 62, 1) /* established */
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, CMA_CT_TAIL_TO_ERR, 60, 1)
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, CMA_CT_UBE_ERR, 59, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, CMA_CT_SBE_ERR, 58, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, CMA_CT_PROT_ERR, 57, 1) /* established */
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, CMA_CT_BFR_OF_ERR, 56, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, PMI_TX_CT_REQ_CRED_OF_ERR, 54, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, PMI_TX_PIO_HD_RETRY_TO_ERR, 53, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, PMI_TX_PIO_NACK_CNT_OF_ERR, 52, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, PMI_RX_CT_RSP_HEAD_ERR, 51, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, PMI_RX_CT_REQ_HEAD_ERR, 50, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, PMI_RX_CT_RSP_INV_ERR, 49, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, PMI_RX_CT_REQ_INV_ERR, 48, 1)
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, FRZ_TT_INVAL_ERR, 44, 1) /* established */
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, FRZ_CT_RSP_UNEXP_ERR, 43, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, FRZ_CT_RSP_DSB_ERR, 42, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, FRZ_CT_RSP_LG_ERR, 41, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, FRZ_CT_RSP_SH_ERR, 40, 1)
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, FRZ_PRB_OF_ERR, 39, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, FRZ_PRB_TO_ERR, 38, 1) /* established */
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, FRZ_XN_GFX_RSP_LG_ERR, 37, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, FRZ_XN_GFX_REQ_ADDR_ERR, 36, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, FRZ_XN_REQ_PERM_ERR, 35, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, FRZ_XN_REQ_DSB_ERR, 34, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, FRZ_XN_REQ_LG_ERR, 33, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, FRZ_XN_REQ_SH_ERR, 32, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, RRC_CT_RD_REQ_LG_ERR, 30, 1)
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, RRC_CRB_OF_ERR, 29, 1) /* established */
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, RRC_RD_CRB_NACK_ERR, 28, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, RRC_RD_CRB_TO_ERR, 27, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, RRC_XN_RD_RSP_ACC_ERR, 26, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, RRC_XN_RD_RSP_UNEXP_ERR, 25, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, RRC_XN_RD_RSP_DSB_ERR, 24, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, RRC_XN_RD_RSP_LG_ERR, 23, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, RRC_XN_RD_RSP_SH_ERR, 22, 1)
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, SCRATCH0, 20, 1) /* established */
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, WRC_CT_WR_REQ_BAD_BE, 19, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, WRC_CT_WR_REQ_DSB_ERR, 18, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, WRC_CT_WR_REQ_LG_ERR, 17, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, WRC_CT_WR_REQ_SH_ERR, 16, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, WRC_WR_CRB_OF_ERR, 15, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, WRC_WR_CRB_NACK_ERR, 14, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, WRC_WR_CRB_TO_ERR, 13, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, WRC_XN_WR_RSP_ACC_ERR, 12, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, WRC_XN_WR_RSP_UNEXP_ERR, 11, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, WRC_XN_WR_RSP_DSB_ERR, 10, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, WRC_XN_WR_RSP_LG_ERR, 9, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, WRC_XN_WR_RSP_SH_ERR, 8, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, NPA_XN_RSP_CRED_OF_ERR, 6, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, NPA_XN_REQ_CRED_OF_ERR, 5, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, NPA_XN_REQ_BFR_OF_ERR, 4, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, NPA_XN_RSP_HEAD_ERR, 3, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, NPA_XN_REQ_HEAD_ERR, 2, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, NPA_XN_RSP_INV_ERR, 1, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_SUMMARY_ALIAS, NPA_XN_REQ_INV_ERR, 0, 1)

REG64(TIO_ICE_GMS_ERROR_OVERFLOW, 0x20000010) /* established */
#define TIO_ICE_GMS_ERROR_OVERFLOW_RSVD 0x2080e00080200080ull /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, ICE_MMR_ACC_ERR, 63, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, ICE_MMR_ADDR_ERR, 62, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, CMA_CT_TAIL_TO_ERR, 60, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, CMA_CT_UBE_ERR, 59, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, CMA_CT_SBE_ERR, 58, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, CMA_CT_PROT_ERR, 57, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, CMA_CT_BFR_OF_ERR, 56, 1) /* established */
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, PMI_TX_CT_REQ_CRED_OF_ERR, 54, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, PMI_TX_PIO_HD_RETRY_TO_ERR, 53, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, PMI_TX_PIO_NACK_CNT_OF_ERR, 52, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, PMI_RX_CT_RSP_HEAD_ERR, 51, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, PMI_RX_CT_REQ_HEAD_ERR, 50, 1)
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, PMI_RX_CT_RSP_INV_ERR, 49, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, PMI_RX_CT_REQ_INV_ERR, 48, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, FRZ_TT_INVAL_ERR, 44, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, FRZ_CT_RSP_UNEXP_ERR, 43, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, FRZ_CT_RSP_DSB_ERR, 42, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, FRZ_CT_RSP_LG_ERR, 41, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, FRZ_CT_RSP_SH_ERR, 40, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, FRZ_PRB_OF_ERR, 39, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, FRZ_PRB_TO_ERR, 38, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, FRZ_XN_GFX_RSP_LG_ERR, 37, 1) /* established */
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, FRZ_XN_GFX_REQ_ADDR_ERR, 36, 1)
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, FRZ_XN_REQ_PERM_ERR, 35, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, FRZ_XN_REQ_DSB_ERR, 34, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, FRZ_XN_REQ_LG_ERR, 33, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, FRZ_XN_REQ_SH_ERR, 32, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, RRC_CT_RD_REQ_LG_ERR, 30, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, RRC_CRB_OF_ERR, 29, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, RRC_RD_CRB_NACK_ERR, 28, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, RRC_RD_CRB_TO_ERR, 27, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, RRC_XN_RD_RSP_ACC_ERR, 26, 1) /* established */
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, RRC_XN_RD_RSP_UNEXP_ERR, 25, 1)
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, RRC_XN_RD_RSP_DSB_ERR, 24, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, RRC_XN_RD_RSP_LG_ERR, 23, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, RRC_XN_RD_RSP_SH_ERR, 22, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, SCRATCH1, 20, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, WRC_CT_WR_REQ_BAD_BE, 19, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, WRC_CT_WR_REQ_DSB_ERR, 18, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, WRC_CT_WR_REQ_LG_ERR, 17, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, WRC_CT_WR_REQ_SH_ERR, 16, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, WRC_WR_CRB_OF_ERR, 15, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, WRC_WR_CRB_NACK_ERR, 14, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, WRC_WR_CRB_TO_ERR, 13, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, WRC_XN_WR_RSP_ACC_ERR, 12, 1) /* established */
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, WRC_XN_WR_RSP_UNEXP_ERR, 11, 1)
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, WRC_XN_WR_RSP_DSB_ERR, 10, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, WRC_XN_WR_RSP_LG_ERR, 9, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, WRC_XN_WR_RSP_SH_ERR, 8, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, NPA_XN_RSP_CRED_OF_ERR, 6, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, NPA_XN_REQ_CRED_OF_ERR, 5, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, NPA_XN_REQ_BFR_OF_ERR, 4, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, NPA_XN_RSP_HEAD_ERR, 3, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, NPA_XN_REQ_HEAD_ERR, 2, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, NPA_XN_RSP_INV_ERR, 1, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW, NPA_XN_REQ_INV_ERR, 0, 1) /* established */

REG64(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, 0x20000018) /* established */
/* established */
#define TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS_RSVD 0x2080e00080200080ull
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, ICE_MMR_ACC_ERR, 63, 1) /* established */
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, ICE_MMR_ADDR_ERR, 62, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, CMA_CT_TAIL_TO_ERR, 60, 1)
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, CMA_CT_UBE_ERR, 59, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, CMA_CT_SBE_ERR, 58, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, CMA_CT_PROT_ERR, 57, 1) /* established */
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, CMA_CT_BFR_OF_ERR, 56, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, PMI_TX_CT_REQ_CRED_OF_ERR, 54, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, PMI_TX_PIO_HD_RETRY_TO_ERR, 53, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, PMI_TX_PIO_NACK_CNT_OF_ERR, 52, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, PMI_RX_CT_RSP_HEAD_ERR, 51, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, PMI_RX_CT_REQ_HEAD_ERR, 50, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, PMI_RX_CT_RSP_INV_ERR, 49, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, PMI_RX_CT_REQ_INV_ERR, 48, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, FRZ_TT_INVAL_ERR, 44, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, FRZ_CT_RSP_UNEXP_ERR, 43, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, FRZ_CT_RSP_DSB_ERR, 42, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, FRZ_CT_RSP_LG_ERR, 41, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, FRZ_CT_RSP_SH_ERR, 40, 1)
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, FRZ_PRB_OF_ERR, 39, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, FRZ_PRB_TO_ERR, 38, 1) /* established */
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, FRZ_XN_GFX_RSP_LG_ERR, 37, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, FRZ_XN_GFX_REQ_ADDR_ERR, 36, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, FRZ_XN_REQ_PERM_ERR, 35, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, FRZ_XN_REQ_DSB_ERR, 34, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, FRZ_XN_REQ_LG_ERR, 33, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, FRZ_XN_REQ_SH_ERR, 32, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, RRC_CT_RD_REQ_LG_ERR, 30, 1)
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, RRC_CRB_OF_ERR, 29, 1) /* established */
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, RRC_RD_CRB_NACK_ERR, 28, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, RRC_RD_CRB_TO_ERR, 27, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, RRC_XN_RD_RSP_ACC_ERR, 26, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, RRC_XN_RD_RSP_UNEXP_ERR, 25, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, RRC_XN_RD_RSP_DSB_ERR, 24, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, RRC_XN_RD_RSP_LG_ERR, 23, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, RRC_XN_RD_RSP_SH_ERR, 22, 1)
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, SCRATCH1, 20, 1) /* established */
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, WRC_CT_WR_REQ_BAD_BE, 19, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, WRC_CT_WR_REQ_DSB_ERR, 18, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, WRC_CT_WR_REQ_LG_ERR, 17, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, WRC_CT_WR_REQ_SH_ERR, 16, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, WRC_WR_CRB_OF_ERR, 15, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, WRC_WR_CRB_NACK_ERR, 14, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, WRC_WR_CRB_TO_ERR, 13, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, WRC_XN_WR_RSP_ACC_ERR, 12, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, WRC_XN_WR_RSP_UNEXP_ERR, 11, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, WRC_XN_WR_RSP_DSB_ERR, 10, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, WRC_XN_WR_RSP_LG_ERR, 9, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, WRC_XN_WR_RSP_SH_ERR, 8, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, NPA_XN_RSP_CRED_OF_ERR, 6, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, NPA_XN_REQ_CRED_OF_ERR, 5, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, NPA_XN_REQ_BFR_OF_ERR, 4, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, NPA_XN_RSP_HEAD_ERR, 3, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, NPA_XN_REQ_HEAD_ERR, 2, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, NPA_XN_RSP_INV_ERR, 1, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_OVERFLOW_ALIAS, NPA_XN_REQ_INV_ERR, 0, 1)

REG64(TIO_ICE_GMS_FIRST_ERROR, 0x20000020) /* established */
#define TIO_ICE_GMS_FIRST_ERROR_RSVD 0x2080e00080200080ull /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, ICE_MMR_ACC_ERR, 63, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, ICE_MMR_ADDR_ERR, 62, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, CMA_CT_TAIL_TO_ERR, 60, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, CMA_CT_UBE_ERR, 59, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, CMA_CT_SBE_ERR, 58, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, CMA_CT_PROT_ERR, 57, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, CMA_CT_BFR_OF_ERR, 56, 1) /* established */
/* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, PMI_TX_CT_REQ_CRED_OF_ERR, 54, 1)
/* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, PMI_TX_PIO_HD_RETRY_TO_ERR, 53, 1)
/* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, PMI_TX_PIO_NACK_CNT_OF_ERR, 52, 1)
FIELD(TIO_ICE_GMS_FIRST_ERROR, PMI_RX_CT_RSP_HEAD_ERR, 51, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, PMI_RX_CT_REQ_HEAD_ERR, 50, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, PMI_RX_CT_RSP_INV_ERR, 49, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, PMI_RX_CT_REQ_INV_ERR, 48, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, FRZ_TT_INVAL_ERR, 44, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, FRZ_CT_RSP_UNEXP_ERR, 43, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, FRZ_CT_RSP_DSB_ERR, 42, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, FRZ_CT_RSP_LG_ERR, 41, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, FRZ_CT_RSP_SH_ERR, 40, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, FRZ_PRB_OF_ERR, 39, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, FRZ_PRB_TO_ERR, 38, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, FRZ_XN_GFX_RSP_LG_ERR, 37, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, FRZ_XN_GFX_REQ_ADDR_ERR, 36, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, FRZ_XN_REQ_PERM_ERR, 35, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, FRZ_XN_REQ_DSB_ERR, 34, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, FRZ_XN_REQ_LG_ERR, 33, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, FRZ_XN_REQ_SH_ERR, 32, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, RRC_CT_RD_REQ_LG_ERR, 30, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, RRC_CRB_OF_ERR, 29, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, RRC_RD_CRB_NACK_ERR, 28, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, RRC_RD_CRB_TO_ERR, 27, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, RRC_XN_RD_RSP_ACC_ERR, 26, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, RRC_XN_RD_RSP_UNEXP_ERR, 25, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, RRC_XN_RD_RSP_DSB_ERR, 24, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, RRC_XN_RD_RSP_LG_ERR, 23, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, RRC_XN_RD_RSP_SH_ERR, 22, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, SCRATCH2, 20, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, WRC_CT_WR_REQ_BAD_BE, 19, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, WRC_CT_WR_REQ_DSB_ERR, 18, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, WRC_CT_WR_REQ_LG_ERR, 17, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, WRC_CT_WR_REQ_SH_ERR, 16, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, WRC_WR_CRB_OF_ERR, 15, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, WRC_WR_CRB_NACK_ERR, 14, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, WRC_WR_CRB_TO_ERR, 13, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, WRC_XN_WR_RSP_ACC_ERR, 12, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, WRC_XN_WR_RSP_UNEXP_ERR, 11, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, WRC_XN_WR_RSP_DSB_ERR, 10, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, WRC_XN_WR_RSP_LG_ERR, 9, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, WRC_XN_WR_RSP_SH_ERR, 8, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, NPA_XN_RSP_CRED_OF_ERR, 6, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, NPA_XN_REQ_CRED_OF_ERR, 5, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, NPA_XN_REQ_BFR_OF_ERR, 4, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, NPA_XN_RSP_HEAD_ERR, 3, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, NPA_XN_REQ_HEAD_ERR, 2, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, NPA_XN_RSP_INV_ERR, 1, 1) /* established */
FIELD(TIO_ICE_GMS_FIRST_ERROR, NPA_XN_REQ_INV_ERR, 0, 1) /* established */

REG64(TIO_ICE_GMS_ERROR_MASK, 0x20000028) /* established */
#define TIO_ICE_GMS_ERROR_MASK_RSVD 0x2080e00080200080ull /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, ICE_MMR_ACC_ERR, 63, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, ICE_MMR_ADDR_ERR, 62, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, CMA_CT_TAIL_TO_ERR, 60, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, CMA_CT_UBE_ERR, 59, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, CMA_CT_SBE_ERR, 58, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, CMA_CT_PROT_ERR, 57, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, CMA_CT_BFR_OF_ERR, 56, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, PMI_TX_CT_REQ_CRED_OF_ERR, 54, 1) /* established */
/* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, PMI_TX_PIO_HD_RETRY_TO_ERR, 53, 1)
/* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, PMI_TX_PIO_NACK_CNT_OF_ERR, 52, 1)
FIELD(TIO_ICE_GMS_ERROR_MASK, PMI_RX_CT_RSP_INV_ERR, 51, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, PMI_RX_CT_RSP_HEAD_ERR, 50, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, PMI_RX_CT_REQ_INV_ERR, 49, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, PMI_RX_CT_REQ_HEAD_ERR, 48, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, FRZ_TT_INVAL_ERR, 44, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, FRZ_CT_RSP_UNEXP_ERR, 43, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, FRZ_CT_RSP_DSB_ERR, 42, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, FRZ_CT_RSP_LG_ERR, 41, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, FRZ_CT_RSP_SH_ERR, 40, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, FRZ_PRB_OF_ERR, 39, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, FRZ_PRB_TO_ERR, 38, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, FRZ_XN_GFX_RSP_LG_ERR, 37, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, FRZ_XN_GFX_REQ_ADDR_ERR, 36, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, FRZ_XN_REQ_PERM_ERR, 35, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, FRZ_XN_REQ_DSB_ERR, 34, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, FRZ_XN_REQ_LG_ERR, 33, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, FRZ_XN_REQ_SH_ERR, 32, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, RRC_CT_RD_REQ_LG_ERR, 30, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, RRC_CRB_OF_ERR, 29, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, RRC_RD_CRB_NACK_ERR, 28, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, RRC_RD_CRB_TO_ERR, 27, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, RRC_XN_RD_RSP_ACC_ERR, 26, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, RRC_XN_RD_RSP_UNEXP_ERR, 25, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, RRC_XN_RD_RSP_DSB_ERR, 24, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, RRC_XN_RD_RSP_LG_ERR, 23, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, RRC_XN_RD_RSP_SH_ERR, 22, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, SCRATCH3, 20, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, WRC_CT_WR_REQ_BAD_BE, 19, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, WRC_CT_WR_REQ_LG_ERR, 18, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, WRC_CT_WR_REQ_SH_ERR, 17, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, WRC_CT_WR_REQ_DSB_ERR, 16, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, WRC_WR_CRB_OF_ERR, 15, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, WRC_WR_CRB_NACK_ERR, 14, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, WRC_WR_CRB_TO_ERR, 13, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, WRC_XN_WR_RSP_ACC_ERR, 12, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, WRC_XN_WR_RSP_UNEXP_ERR, 11, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, WRC_XN_WR_RSP_DSB_ERR, 10, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, WRC_XN_WR_RSP_LG_ERR, 9, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, WRC_XN_WR_RSP_SH_ERR, 8, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, NPA_XN_RSP_CRED_OF_ERR, 6, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, NPA_XN_REQ_CRED_OF_ERR, 5, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, NPA_XN_REQ_BFR_OF_ERR, 4, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, NPA_XN_RSP_HEAD_ERR, 3, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, NPA_XN_REQ_HEAD_ERR, 2, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, NPA_XN_RSP_INV_ERR, 1, 1) /* established */
FIELD(TIO_ICE_GMS_ERROR_MASK, NPA_XN_REQ_INV_ERR, 0, 1) /* established */

REG64(TIO_ICE_GMS_DBG_TRIG_COMPARE, 0x200000e0) /* established */
#define TIO_ICE_GMS_DBG_TRIG_COMPARE_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_ICE_GMS_DBG_TRIG_COMPARE, DEBUG_TRIG_CMP, 0, 32) /* established */

REG64(TIO_ICE_GMS_DBG_TRIG_SELECT, 0x200000e8) /* established */
#define TIO_ICE_GMS_DBG_TRIG_SELECT_RSVD 0x8888888888888888ull /* established */
FIELD(TIO_ICE_GMS_DBG_TRIG_SELECT, DEBUG_TRIG_NIB7_SEL, 60, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_TRIG_SELECT, DEBUG_TRIG_DATA7_SEL, 56, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_TRIG_SELECT, DEBUG_TRIG_NIB6_SEL, 52, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_TRIG_SELECT, DEBUG_TRIG_DATA6_SEL, 48, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_TRIG_SELECT, DEBUG_TRIG_NIB5_SEL, 44, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_TRIG_SELECT, DEBUG_TRIG_DATA5_SEL, 40, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_TRIG_SELECT, DEBUG_TRIG_NIB4_SEL, 36, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_TRIG_SELECT, DEBUG_TRIG_DATA4_SEL, 32, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_TRIG_SELECT, DEBUG_TRIG_NIB3_SEL, 28, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_TRIG_SELECT, DEBUG_TRIG_DATA3_SEL, 24, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_TRIG_SELECT, DEBUG_TRIG_NIB2_SEL, 20, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_TRIG_SELECT, DEBUG_TRIG_DATA2_SEL, 16, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_TRIG_SELECT, DEBUG_TRIG_NIB1_SEL, 12, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_TRIG_SELECT, DEBUG_TRIG_DATA1_SEL, 8, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_TRIG_SELECT, DEBUG_TRIG_NIB0_SEL, 4, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_TRIG_SELECT, DEBUG_TRIG_DATA0_SEL, 0, 3) /* established */

REG64(TIO_ICE_GMS_DBG_TRIG_ENABLE, 0x200000f0) /* established */
#define TIO_ICE_GMS_DBG_TRIG_ENABLE_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_ICE_GMS_DBG_TRIG_ENABLE, DEBUG_TRIG_CMP_EN, 0, 32) /* established */

REG64(TIO_ICE_GMS_DBG_MUX_SELECT, 0x200000f8) /* established */
#define TIO_ICE_GMS_DBG_MUX_SELECT_RSVD 0x888888888888888ull /* established */
FIELD(TIO_ICE_GMS_DBG_MUX_SELECT, DEBUG_TRIG_EN, 63, 1) /* established */
FIELD(TIO_ICE_GMS_DBG_MUX_SELECT, DEBUG_NIB7_SEL, 60, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_MUX_SELECT, DEBUG_DATA7_SEL, 56, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_MUX_SELECT, DEBUG_NIB6_SEL, 52, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_MUX_SELECT, DEBUG_DATA6_SEL, 48, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_MUX_SELECT, DEBUG_NIB5_SEL, 44, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_MUX_SELECT, DEBUG_DATA5_SEL, 40, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_MUX_SELECT, DEBUG_NIB4_SEL, 36, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_MUX_SELECT, DEBUG_DATA4_SEL, 32, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_MUX_SELECT, DEBUG_NIB3_SEL, 28, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_MUX_SELECT, DEBUG_DATA3_SEL, 24, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_MUX_SELECT, DEBUG_NIB2_SEL, 20, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_MUX_SELECT, DEBUG_DATA2_SEL, 16, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_MUX_SELECT, DEBUG_NIB1_SEL, 12, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_MUX_SELECT, DEBUG_DATA1_SEL, 8, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_MUX_SELECT, DEBUG_NIB0_SEL, 4, 3) /* established */
FIELD(TIO_ICE_GMS_DBG_MUX_SELECT, DEBUG_DATA0_SEL, 0, 3) /* established */

REG64(TIO_ICE_GMS_TIMEOUT_PULSE, 0x20000100) /* established */
#define TIO_ICE_GMS_TIMEOUT_PULSE_RSVD 0xffffffffffffe000ull /* established */
FIELD(TIO_ICE_GMS_TIMEOUT_PULSE, GMS_TIMEOUT_PULSE, 0, 13) /* established */

REG64(TIO_ICE_GMS_TIMEOUT_PRESCALE, 0x20000108) /* established */
#define TIO_ICE_GMS_TIMEOUT_PRESCALE_RSVD 0xfffffffffff00000ull /* established */
/* established */
FIELD(TIO_ICE_GMS_TIMEOUT_PRESCALE, GMS_TIMEOUT_PRESCALE, 0, 20)

REG64(TIO_ICE_GMS_REQ_NACK_LIMIT, 0x20000110) /* established */
#define TIO_ICE_GMS_REQ_NACK_LIMIT_RSVD 0xfffffffffffff000ull /* established */
FIELD(TIO_ICE_GMS_REQ_NACK_LIMIT, REQ_NACK_LIMIT, 0, 12) /* established */

REG64(TIO_ICE_GMS_REQ_PRIORITY, 0x20000118) /* established */
#define TIO_ICE_GMS_REQ_PRIORITY_RSVD 0xfffffffffffffff0ull /* established */
FIELD(TIO_ICE_GMS_REQ_PRIORITY, REQ_PRIORITY, 0, 4) /* established */

REG64(TIO_ICE_NPA_ERROR_SUMMARY, 0x20002000) /* established */
#define TIO_ICE_NPA_ERROR_SUMMARY_RSVD 0xffffffffffffff80ull /* established */
FIELD(TIO_ICE_NPA_ERROR_SUMMARY, XN_RSP_CRED_OF_ERR, 6, 1) /* established */
FIELD(TIO_ICE_NPA_ERROR_SUMMARY, XN_REQ_CRED_OF_ERR, 5, 1) /* established */
FIELD(TIO_ICE_NPA_ERROR_SUMMARY, XN_REQ_BFR_OF_ERR, 4, 1) /* established */
FIELD(TIO_ICE_NPA_ERROR_SUMMARY, XN_RSP_HEAD_ERR, 3, 1) /* established */
FIELD(TIO_ICE_NPA_ERROR_SUMMARY, XN_REQ_HEAD_ERR, 2, 1) /* established */
FIELD(TIO_ICE_NPA_ERROR_SUMMARY, XN_RSP_INV_ERR, 1, 1) /* established */
FIELD(TIO_ICE_NPA_ERROR_SUMMARY, XN_REQ_INV_ERR, 0, 1) /* established */

REG64(TIO_ICE_NPA_ERROR_SUMMARY_ALIAS, 0x20002008) /* established */
/* established */
#define TIO_ICE_NPA_ERROR_SUMMARY_ALIAS_RSVD 0xffffffffffffff80ull
/* established */
FIELD(TIO_ICE_NPA_ERROR_SUMMARY_ALIAS, XN_RSP_CRED_OF_ERR, 6, 1)
/* established */
FIELD(TIO_ICE_NPA_ERROR_SUMMARY_ALIAS, XN_REQ_CRED_OF_ERR, 5, 1)
FIELD(TIO_ICE_NPA_ERROR_SUMMARY_ALIAS, XN_REQ_BFR_OF_ERR, 4, 1) /* established */
FIELD(TIO_ICE_NPA_ERROR_SUMMARY_ALIAS, XN_RSP_HEAD_ERR, 3, 1) /* established */
FIELD(TIO_ICE_NPA_ERROR_SUMMARY_ALIAS, XN_REQ_HEAD_ERR, 2, 1) /* established */
FIELD(TIO_ICE_NPA_ERROR_SUMMARY_ALIAS, XN_RSP_INV_ERR, 1, 1) /* established */
FIELD(TIO_ICE_NPA_ERROR_SUMMARY_ALIAS, XN_REQ_INV_ERR, 0, 1) /* established */

REG64(TIO_ICE_NPA_FIRST_ERROR, 0x20002020) /* established */
#define TIO_ICE_NPA_FIRST_ERROR_RSVD 0xffffffffffffff80ull /* established */
FIELD(TIO_ICE_NPA_FIRST_ERROR, XN_RSP_CRED_OF_ERR, 6, 1) /* established */
FIELD(TIO_ICE_NPA_FIRST_ERROR, XN_REQ_CRED_OF_ERR, 5, 1) /* established */
FIELD(TIO_ICE_NPA_FIRST_ERROR, XN_REQ_BFR_OF_ERR, 4, 1) /* established */
FIELD(TIO_ICE_NPA_FIRST_ERROR, XN_RSP_HEAD_ERR, 3, 1) /* established */
FIELD(TIO_ICE_NPA_FIRST_ERROR, XN_REQ_HEAD_ERR, 2, 1) /* established */
FIELD(TIO_ICE_NPA_FIRST_ERROR, XN_RSP_INV_ERR, 1, 1) /* established */
FIELD(TIO_ICE_NPA_FIRST_ERROR, XN_REQ_INV_ERR, 0, 1) /* established */

REG64(TIO_ICE_NPA_XN_ERROR_DETAIL_1, 0x20002040) /* established */
/* established */
#define TIO_ICE_NPA_XN_ERROR_DETAIL_1_RSVD 0x600efc0000000000ull
FIELD(TIO_ICE_NPA_XN_ERROR_DETAIL_1, VALID, 63, 1) /* established */
FIELD(TIO_ICE_NPA_XN_ERROR_DETAIL_1, ECHO, 52, 9) /* established */
FIELD(TIO_ICE_NPA_XN_ERROR_DETAIL_1, HEADER_ERROR, 48, 1) /* established */
/* established */
FIELD(TIO_ICE_NPA_XN_ERROR_DETAIL_1, DESTINATION_CHIPLET_ID, 40, 2)
FIELD(TIO_ICE_NPA_XN_ERROR_DETAIL_1, SOURCE_CHIPLET_ID, 38, 2) /* established */
FIELD(TIO_ICE_NPA_XN_ERROR_DETAIL_1, SOURCE_NODE_ID, 24, 14) /* established */
FIELD(TIO_ICE_NPA_XN_ERROR_DETAIL_1, SUPPLEMENTAL, 8, 16) /* established */
FIELD(TIO_ICE_NPA_XN_ERROR_DETAIL_1, COMMAND, 0, 8) /* established */

REG64(TIO_ICE_NPA_XN_ERROR_DETAIL_2, 0x20002048) /* established */
/* established */
#define TIO_ICE_NPA_XN_ERROR_DETAIL_2_RSVD 0xfff0000000000000ull
FIELD(TIO_ICE_NPA_XN_ERROR_DETAIL_2, ADDRESS, 3, 49) /* established */

REG64(TIO_ICE_NPA_XN_DATA0_CMP, 0x200020c0) /* established */
FIELD(TIO_ICE_NPA_XN_DATA0_CMP, XN_DATA0_CMP, 0, 64) /* established */

REG64(TIO_ICE_NPA_XN_DATA1_CMP, 0x200020c8) /* established */
FIELD(TIO_ICE_NPA_XN_DATA1_CMP, XN_DATA1_CMP, 0, 64) /* established */

REG64(TIO_ICE_NPA_XN_DATA0_EN, 0x200020d0) /* established */
FIELD(TIO_ICE_NPA_XN_DATA0_EN, XN_DATA0_EN, 0, 64) /* established */

REG64(TIO_ICE_NPA_XN_DATA1_EN, 0x200020d8) /* established */
FIELD(TIO_ICE_NPA_XN_DATA1_EN, XN_DATA1_EN, 0, 64) /* established */

REG64(TIO_ICE_NPA_DBG_MUX_SELECT, 0x200020f8) /* established */
#define TIO_ICE_NPA_DBG_MUX_SELECT_RSVD 0x8888888888888888ull /* established */
FIELD(TIO_ICE_NPA_DBG_MUX_SELECT, NIBBLE7_NIBBLE_SEL, 60, 3) /* established */
FIELD(TIO_ICE_NPA_DBG_MUX_SELECT, NIBBLE7_PORT_SEL, 56, 3) /* established */
FIELD(TIO_ICE_NPA_DBG_MUX_SELECT, NIBBLE6_NIBBLE_SEL, 52, 3) /* established */
FIELD(TIO_ICE_NPA_DBG_MUX_SELECT, NIBBLE6_PORT_SEL, 48, 3) /* established */
FIELD(TIO_ICE_NPA_DBG_MUX_SELECT, NIBBLE5_NIBBLE_SEL, 44, 3) /* established */
FIELD(TIO_ICE_NPA_DBG_MUX_SELECT, NIBBLE5_PORT_SEL, 40, 3) /* established */
FIELD(TIO_ICE_NPA_DBG_MUX_SELECT, NIBBLE4_NIBBLE_SEL, 36, 3) /* established */
FIELD(TIO_ICE_NPA_DBG_MUX_SELECT, NIBBLE4_PORT_SEL, 32, 3) /* established */
FIELD(TIO_ICE_NPA_DBG_MUX_SELECT, NIBBLE3_NIBBLE_SEL, 28, 3) /* established */
FIELD(TIO_ICE_NPA_DBG_MUX_SELECT, NIBBLE3_PORT_SEL, 24, 3) /* established */
FIELD(TIO_ICE_NPA_DBG_MUX_SELECT, NIBBLE2_NIBBLE_SEL, 20, 3) /* established */
FIELD(TIO_ICE_NPA_DBG_MUX_SELECT, NIBBLE2_PORT_SEL, 16, 3) /* established */
FIELD(TIO_ICE_NPA_DBG_MUX_SELECT, NIBBLE1_NIBBLE_SEL, 12, 3) /* established */
FIELD(TIO_ICE_NPA_DBG_MUX_SELECT, NIBBLE1_PORT_SEL, 8, 3) /* established */
FIELD(TIO_ICE_NPA_DBG_MUX_SELECT, NIBBLE0_NIBBLE_SEL, 4, 3) /* established */
FIELD(TIO_ICE_NPA_DBG_MUX_SELECT, NIBBLE0_PORT_SEL, 0, 3) /* established */

REG64(TIO_ICE_NPA_WR_ACC_CFG, 0x20002100) /* established */
#define TIO_ICE_NPA_WR_ACC_CFG_RSVD 0xffffffffffffffe0ull /* established */
FIELD(TIO_ICE_NPA_WR_ACC_CFG, WAB_BYPASS_DIS, 4, 1) /* established */
FIELD(TIO_ICE_NPA_WR_ACC_CFG, WAB_CRED_LIMIT, 0, 4) /* established */

REG64(TIO_ICE_NPA_WR_REQ_CFG, 0x20002108) /* established */
#define TIO_ICE_NPA_WR_REQ_CFG_RSVD 0xffffffffffffffe0ull /* established */
FIELD(TIO_ICE_NPA_WR_REQ_CFG, WRB_BYPASS_DIS, 4, 1) /* established */
FIELD(TIO_ICE_NPA_WR_REQ_CFG, WRB_CRED_LIMIT, 0, 4) /* established */

REG64(TIO_ICE_NPA_RD_ACC_CFG, 0x20002110) /* established */
#define TIO_ICE_NPA_RD_ACC_CFG_RSVD 0xffffffffffffffe8ull /* established */
FIELD(TIO_ICE_NPA_RD_ACC_CFG, RAB_BYPASS_DIS, 4, 1) /* established */
FIELD(TIO_ICE_NPA_RD_ACC_CFG, RAB_CRED_LIMIT, 0, 3) /* established */

REG64(TIO_ICE_NPA_RD_REQ_CFG, 0x20002118) /* established */
#define TIO_ICE_NPA_RD_REQ_CFG_RSVD 0xffffffffffffffe8ull /* established */
FIELD(TIO_ICE_NPA_RD_REQ_CFG, RRB_BYPASS_DIS, 4, 1) /* established */
FIELD(TIO_ICE_NPA_RD_REQ_CFG, RRB_CRED_LIMIT, 0, 3) /* established */

REG64(TIO_ICE_NPA_NOQ_REQ_CFG, 0x20002120) /* established */
#define TIO_ICE_NPA_NOQ_REQ_CFG_RSVD 0xffffffffffffe000ull /* established */
FIELD(TIO_ICE_NPA_NOQ_REQ_CFG, NOQ_REQ_THROTTLE_EN, 12, 1) /* established */
FIELD(TIO_ICE_NPA_NOQ_REQ_CFG, MAX_REQ_CRED_CNT, 8, 4) /* established */

REG64(TIO_ICE_NPA_NOQ_RSP_CFG, 0x20002128) /* established */
#define TIO_ICE_NPA_NOQ_RSP_CFG_RSVD 0xffffffffffffe0e8ull /* established */
FIELD(TIO_ICE_NPA_NOQ_RSP_CFG, NOQ_RSP_THROTTLE_EN, 12, 1) /* established */
FIELD(TIO_ICE_NPA_NOQ_RSP_CFG, MAX_RSP_CRED_CNT, 8, 4) /* established */
FIELD(TIO_ICE_NPA_NOQ_RSP_CFG, FRZ_RSP_BYPASS_DIS, 4, 1) /* established */
FIELD(TIO_ICE_NPA_NOQ_RSP_CFG, FRZ_RSP_CRED_LIMIT, 0, 3) /* established */

REG64(TIO_ICE_NPA_RIQ_CFG, 0x20002130) /* established */
#define TIO_ICE_NPA_RIQ_CFG_RSVD 0xfffffffffffffe0ull /* established */
FIELD(TIO_ICE_NPA_RIQ_CFG, SCRATCH, 60, 4) /* established */
FIELD(TIO_ICE_NPA_RIQ_CFG, RIQ_BYPASS_DIS, 4, 1) /* established */

REG64(TIO_ICE_NPA_RD_WR_DYN_CREDIT_STAT, 0x20002140) /* established */
/* established */
#define TIO_ICE_NPA_RD_WR_DYN_CREDIT_STAT_RSVD 0xfffffffff8f8f0f0ull
/* established */
FIELD(TIO_ICE_NPA_RD_WR_DYN_CREDIT_STAT, RRC_REQ_CRED_CNT, 24, 3)
/* established */
FIELD(TIO_ICE_NPA_RD_WR_DYN_CREDIT_STAT, RRC_ACC_CRED_CNT, 16, 3)
/* established */
FIELD(TIO_ICE_NPA_RD_WR_DYN_CREDIT_STAT, WRC_REQ_CRED_CNT, 8, 4)
/* established */
FIELD(TIO_ICE_NPA_RD_WR_DYN_CREDIT_STAT, WRC_ACC_CRED_CNT, 0, 4)

REG64(TIO_ICE_NPA_RD_WR_LAST_CREDIT_STAT, 0x20002148) /* established */
/* established */
#define TIO_ICE_NPA_RD_WR_LAST_CREDIT_STAT_RSVD 0xfffffffff8f8f0f0ull
/* established */
FIELD(TIO_ICE_NPA_RD_WR_LAST_CREDIT_STAT, RRC_REQ_CRED_CNT, 24, 3)
/* established */
FIELD(TIO_ICE_NPA_RD_WR_LAST_CREDIT_STAT, RRC_ACC_CRED_CNT, 16, 3)
/* established */
FIELD(TIO_ICE_NPA_RD_WR_LAST_CREDIT_STAT, WRC_REQ_CRED_CNT, 8, 4)
/* established */
FIELD(TIO_ICE_NPA_RD_WR_LAST_CREDIT_STAT, WRC_ACC_CRED_CNT, 0, 4)

REG64(TIO_ICE_NPA_NOQ_DYN_CREDIT_STAT, 0x20002150) /* established */
/* established */
#define TIO_ICE_NPA_NOQ_DYN_CREDIT_STAT_RSVD 0xfffffffff0f0f800ull
FIELD(TIO_ICE_NPA_NOQ_DYN_CREDIT_STAT, XN_RSP_CRED_CNT, 24, 4) /* established */
FIELD(TIO_ICE_NPA_NOQ_DYN_CREDIT_STAT, XN_REQ_CRED_CNT, 16, 4) /* established */
FIELD(TIO_ICE_NPA_NOQ_DYN_CREDIT_STAT, FRZ_RSP_CRED_CNT, 8, 3) /* established */

REG64(TIO_ICE_NPA_NOQ_LAST_CREDIT_STAT, 0x20002158) /* established */
/* established */
#define TIO_ICE_NPA_NOQ_LAST_CREDIT_STAT_RSVD 0xfffffffff0f0f800ull
FIELD(TIO_ICE_NPA_NOQ_LAST_CREDIT_STAT, XN_RSP_CRED_CNT, 24, 4) /* established */
FIELD(TIO_ICE_NPA_NOQ_LAST_CREDIT_STAT, XN_REQ_CRED_CNT, 16, 4) /* established */
FIELD(TIO_ICE_NPA_NOQ_LAST_CREDIT_STAT, FRZ_RSP_CRED_CNT, 8, 3) /* established */

REG64(TIO_ICE_NPA_RIQ_DYN_STAT, 0x20002160) /* established */
#define TIO_ICE_NPA_RIQ_DYN_STAT_RSVD 0xfffffffffff08080ull /* established */
FIELD(TIO_ICE_NPA_RIQ_DYN_STAT, RIQ_WR_RTY_VALID, 19, 1) /* established */
FIELD(TIO_ICE_NPA_RIQ_DYN_STAT, RIQ_WR_NEW_VALID, 18, 1) /* established */
FIELD(TIO_ICE_NPA_RIQ_DYN_STAT, RIQ_RD_RTY_VALID, 17, 1) /* established */
FIELD(TIO_ICE_NPA_RIQ_DYN_STAT, RIQ_RD_NEW_VALID, 16, 1) /* established */
FIELD(TIO_ICE_NPA_RIQ_DYN_STAT, RIQ_WR_ADDR, 8, 7) /* established */
FIELD(TIO_ICE_NPA_RIQ_DYN_STAT, RIQ_RD_ADDR, 0, 7) /* established */

REG64(TIO_ICE_NPA_RIQ_LAST_STAT, 0x20002168) /* established */
#define TIO_ICE_NPA_RIQ_LAST_STAT_RSVD 0xfffffffffff08080ull /* established */
FIELD(TIO_ICE_NPA_RIQ_LAST_STAT, RIQ_WR_RTY_VALID, 19, 1) /* established */
FIELD(TIO_ICE_NPA_RIQ_LAST_STAT, RIQ_WR_NEW_VALID, 18, 1) /* established */
FIELD(TIO_ICE_NPA_RIQ_LAST_STAT, RIQ_RD_RTY_VALID, 17, 1) /* established */
FIELD(TIO_ICE_NPA_RIQ_LAST_STAT, RIQ_RD_NEW_VALID, 16, 1) /* established */
FIELD(TIO_ICE_NPA_RIQ_LAST_STAT, RIQ_WR_ADDR, 8, 7) /* established */
FIELD(TIO_ICE_NPA_RIQ_LAST_STAT, RIQ_RD_ADDR, 0, 7) /* established */

REG64(TIO_ICE_NPA_NIQ_REQ_CFG, 0x20002180) /* established */
#define TIO_ICE_NPA_NIQ_REQ_CFG_RSVD 0xffffffffffffc0c0ull /* established */
FIELD(TIO_ICE_NPA_NIQ_REQ_CFG, NIQ_PRB_CRED_THRES, 8, 6) /* established */
FIELD(TIO_ICE_NPA_NIQ_REQ_CFG, FORCE_REQ_CRED, 5, 1) /* established */
FIELD(TIO_ICE_NPA_NIQ_REQ_CFG, NIQ_REQ_BYPASS_DIS, 4, 1) /* established */
FIELD(TIO_ICE_NPA_NIQ_REQ_CFG, NIQ_REQ_CRED_LIMIT, 0, 4) /* established */

REG64(TIO_ICE_NPA_NIQ_RSP_CFG, 0x20002188) /* established */
#define TIO_ICE_NPA_NIQ_RSP_CFG_RSVD 0xfffffffffffffff0ull /* established */
FIELD(TIO_ICE_NPA_NIQ_RSP_CFG, NIQ_RSP_CRED_LIMIT, 0, 4) /* established */

REG64(TIO_ICE_NPA_NIQ_DYN_CREDIT_STAT, 0x20002190) /* established */
/* established */
#define TIO_ICE_NPA_NIQ_DYN_CREDIT_STAT_RSVD 0xffffffffffc0f0f0ull
FIELD(TIO_ICE_NPA_NIQ_DYN_CREDIT_STAT, NIQ_PRB_CRED_CNT, 16, 6) /* established */
FIELD(TIO_ICE_NPA_NIQ_DYN_CREDIT_STAT, NIQ_RSP_CRED_CNT, 8, 4) /* established */
FIELD(TIO_ICE_NPA_NIQ_DYN_CREDIT_STAT, NIQ_REQ_CRED_CNT, 0, 4) /* established */

REG64(TIO_ICE_NPA_NIQ_LAST_CREDIT_STAT, 0x20002198) /* established */
/* established */
#define TIO_ICE_NPA_NIQ_LAST_CREDIT_STAT_RSVD 0xffffffffffc0f0f0ull
/* established */
FIELD(TIO_ICE_NPA_NIQ_LAST_CREDIT_STAT, NIQ_PRB_CRED_CNT, 16, 6)
FIELD(TIO_ICE_NPA_NIQ_LAST_CREDIT_STAT, NIQ_RSP_CRED_CNT, 8, 4) /* established */
FIELD(TIO_ICE_NPA_NIQ_LAST_CREDIT_STAT, NIQ_REQ_CRED_CNT, 0, 4) /* established */

REG64(TIO_ICE_NPA_HQ_VAL_DETAIL0, 0x20002200) /* established */
FIELD(TIO_ICE_NPA_HQ_VAL_DETAIL0, HQ_VALID_63_0, 0, 64) /* established */

REG64(TIO_ICE_NPA_HQ_VAL_DETAIL1, 0x20002208) /* established */
#define TIO_ICE_NPA_HQ_VAL_DETAIL1_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_ICE_NPA_HQ_VAL_DETAIL1, HQ_VALID_95_64, 0, 32) /* established */

REG64(TIO_ICE_NPA_HQ_ENTRY0, 0x20002210) /* established */
#define TIO_ICE_NPA_HQ_ENTRY0_RSVD 0xfffffffffffffe00ull /* established */
FIELD(TIO_ICE_NPA_HQ_ENTRY0, HQ_VAL, 8, 1) /* established */
FIELD(TIO_ICE_NPA_HQ_ENTRY0, HQ_NACK_REC, 7, 1) /* established */
FIELD(TIO_ICE_NPA_HQ_ENTRY0, HQ_RW, 6, 1) /* established */
FIELD(TIO_ICE_NPA_HQ_ENTRY0, HQ_CRB_NUM, 0, 6) /* established */

REG64(TIO_ICE_NPA_HQ_EJECT_HEAD, 0x20002218) /* established */
#define TIO_ICE_NPA_HQ_EJECT_HEAD_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_ICE_NPA_HQ_EJECT_HEAD, EJECT_HEAD, 0, 1) /* established */

REG64(TIO_ICE_WRC_ERROR_SUMMARY, 0x20004000) /* established */
#define TIO_ICE_WRC_ERROR_SUMMARY_RSVD 0xfffffffffffff000ull /* established */
FIELD(TIO_ICE_WRC_ERROR_SUMMARY, CT_WR_REQ_BAD_BE, 11, 1) /* established */
FIELD(TIO_ICE_WRC_ERROR_SUMMARY, CT_WR_REQ_DSB_ERR, 10, 1) /* established */
FIELD(TIO_ICE_WRC_ERROR_SUMMARY, CT_WR_REQ_LG_ERR, 9, 1) /* established */
FIELD(TIO_ICE_WRC_ERROR_SUMMARY, CT_WR_REQ_SH_ER, 8, 1) /* established */
FIELD(TIO_ICE_WRC_ERROR_SUMMARY, WR_CRB_OF_ERR, 7, 1) /* established */
FIELD(TIO_ICE_WRC_ERROR_SUMMARY, WR_CRB_NACK_ERR, 6, 1) /* established */
FIELD(TIO_ICE_WRC_ERROR_SUMMARY, WR_CRB_TO_ERR, 5, 1) /* established */
FIELD(TIO_ICE_WRC_ERROR_SUMMARY, XN_WR_RSP_ACC_ERR, 4, 1) /* established */
FIELD(TIO_ICE_WRC_ERROR_SUMMARY, XN_WR_RSP_UNEXP_ERR, 3, 1) /* established */
FIELD(TIO_ICE_WRC_ERROR_SUMMARY, XN_WR_RSP_DSB_ERR, 2, 1) /* established */
FIELD(TIO_ICE_WRC_ERROR_SUMMARY, XN_WR_RSP_LG_ERR, 1, 1) /* established */
FIELD(TIO_ICE_WRC_ERROR_SUMMARY, XN_WR_RSP_SH_ERR, 0, 1) /* established */

REG64(TIO_ICE_WRC_ERROR_SUMMARY_ALIAS, 0x20004008) /* established */
/* established */
#define TIO_ICE_WRC_ERROR_SUMMARY_ALIAS_RSVD 0xfffffffffffff000ull
FIELD(TIO_ICE_WRC_ERROR_SUMMARY_ALIAS, CT_WR_REQ_BAD_BE, 11, 1) /* established */
/* established */
FIELD(TIO_ICE_WRC_ERROR_SUMMARY_ALIAS, CT_WR_REQ_DSB_ERR, 10, 1)
FIELD(TIO_ICE_WRC_ERROR_SUMMARY_ALIAS, CT_WR_REQ_LG_ERR, 9, 1) /* established */
FIELD(TIO_ICE_WRC_ERROR_SUMMARY_ALIAS, CT_WR_REQ_SH_ER, 8, 1) /* established */
FIELD(TIO_ICE_WRC_ERROR_SUMMARY_ALIAS, WR_CRB_OF_ERR, 7, 1) /* established */
FIELD(TIO_ICE_WRC_ERROR_SUMMARY_ALIAS, WR_CRB_NACK_ERR, 6, 1) /* established */
FIELD(TIO_ICE_WRC_ERROR_SUMMARY_ALIAS, WR_CRB_TO_ERR, 5, 1) /* established */
FIELD(TIO_ICE_WRC_ERROR_SUMMARY_ALIAS, XN_WR_RSP_ACC_ERR, 4, 1) /* established */
/* established */
FIELD(TIO_ICE_WRC_ERROR_SUMMARY_ALIAS, XN_WR_RSP_UNEXP_ERR, 3, 1)
FIELD(TIO_ICE_WRC_ERROR_SUMMARY_ALIAS, XN_WR_RSP_DSB_ERR, 2, 1) /* established */
FIELD(TIO_ICE_WRC_ERROR_SUMMARY_ALIAS, XN_WR_RSP_LG_ERR, 1, 1) /* established */
FIELD(TIO_ICE_WRC_ERROR_SUMMARY_ALIAS, XN_WR_RSP_SH_ERR, 0, 1) /* established */

REG64(TIO_ICE_WRC_FIRST_ERROR, 0x20004020) /* established */
#define TIO_ICE_WRC_FIRST_ERROR_RSVD 0xfffffffffffff000ull /* established */
FIELD(TIO_ICE_WRC_FIRST_ERROR, CT_WR_REQ_BAD_BE, 11, 1) /* established */
FIELD(TIO_ICE_WRC_FIRST_ERROR, CT_WR_REQ_DSB_ERR, 10, 1) /* established */
FIELD(TIO_ICE_WRC_FIRST_ERROR, CT_WR_REQ_LG_ERR, 9, 1) /* established */
FIELD(TIO_ICE_WRC_FIRST_ERROR, CT_WR_REQ_SH_ER, 8, 1) /* established */
FIELD(TIO_ICE_WRC_FIRST_ERROR, WR_CRB_OF_ERR, 7, 1) /* established */
FIELD(TIO_ICE_WRC_FIRST_ERROR, WR_CRB_NACK_ERR, 6, 1) /* established */
FIELD(TIO_ICE_WRC_FIRST_ERROR, WR_CRB_TO_ERR, 5, 1) /* established */
FIELD(TIO_ICE_WRC_FIRST_ERROR, XN_WR_RSP_ACC_ERR, 4, 1) /* established */
FIELD(TIO_ICE_WRC_FIRST_ERROR, XN_WR_RSP_UNEXP_ERR, 3, 1) /* established */
FIELD(TIO_ICE_WRC_FIRST_ERROR, XN_WR_RSP_DSB_ERR, 2, 1) /* established */
FIELD(TIO_ICE_WRC_FIRST_ERROR, XN_WR_RSP_LG_ERR, 1, 1) /* established */
FIELD(TIO_ICE_WRC_FIRST_ERROR, XN_WR_RSP_SH_ERR, 0, 1) /* established */

REG64(TIO_ICE_WRC_XN_ERROR_DETAIL_1, 0x20004040) /* established */
/* established */
#define TIO_ICE_WRC_XN_ERROR_DETAIL_1_RSVD 0x600dfc0000000000ull
FIELD(TIO_ICE_WRC_XN_ERROR_DETAIL_1, VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_XN_ERROR_DETAIL_1, ECHO, 52, 9) /* established */
FIELD(TIO_ICE_WRC_XN_ERROR_DETAIL_1, DATA_ERROR, 49, 1) /* established */
FIELD(TIO_ICE_WRC_XN_ERROR_DETAIL_1, DESTINATION_ID, 40, 2) /* established */
FIELD(TIO_ICE_WRC_XN_ERROR_DETAIL_1, SOURCE_CHIPLET_ID, 38, 2) /* established */
FIELD(TIO_ICE_WRC_XN_ERROR_DETAIL_1, SOURCE_NODE_ID, 24, 14) /* established */
FIELD(TIO_ICE_WRC_XN_ERROR_DETAIL_1, SUPPLEMENTAL, 8, 16) /* established */
FIELD(TIO_ICE_WRC_XN_ERROR_DETAIL_1, COMMAND, 0, 8) /* established */

REG64(TIO_ICE_WRC_XN_ERROR_DETAIL_2, 0x20004048) /* established */
/* established */
#define TIO_ICE_WRC_XN_ERROR_DETAIL_2_RSVD 0xfff0000000000000ull
FIELD(TIO_ICE_WRC_XN_ERROR_DETAIL_2, ADDRESS, 3, 49) /* established */

REG64(TIO_ICE_WRC_CT_ERROR_DETAIL_1, 0x20004060) /* established */
/* established */
#define TIO_ICE_WRC_CT_ERROR_DETAIL_1_RSVD 0x7ffdfff3ff000000ull
FIELD(TIO_ICE_WRC_CT_ERROR_DETAIL_1, VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CT_ERROR_DETAIL_1, DATA_ERROR, 49, 1) /* established */
FIELD(TIO_ICE_WRC_CT_ERROR_DETAIL_1, COMMAND_ERROR_BIT, 35, 1) /* established */
FIELD(TIO_ICE_WRC_CT_ERROR_DETAIL_1, PIO_NOT_MEMORY, 34, 1) /* established */
/* established */
FIELD(TIO_ICE_WRC_CT_ERROR_DETAIL_1, DBL_WRD_DATA_ENABLE, 16, 8)
FIELD(TIO_ICE_WRC_CT_ERROR_DETAIL_1, TNUM, 8, 8) /* established */
FIELD(TIO_ICE_WRC_CT_ERROR_DETAIL_1, DATA_SIZE, 6, 2) /* established */
FIELD(TIO_ICE_WRC_CT_ERROR_DETAIL_1, SOURCE_ID, 4, 2) /* established */
FIELD(TIO_ICE_WRC_CT_ERROR_DETAIL_1, PACKET_TYPE, 0, 4) /* established */

REG64(TIO_ICE_WRC_CT_ERROR_DETAIL_2, 0x20004068) /* established */
/* established */
#define TIO_ICE_WRC_CT_ERROR_DETAIL_2_RSVD 0xff00000000000000ull
FIELD(TIO_ICE_WRC_CT_ERROR_DETAIL_2, ADDRESS, 3, 53) /* established */

REG64(TIO_ICE_WRC_DBG_MUX_SELECT, 0x200040f8) /* established */
#define TIO_ICE_WRC_DBG_MUX_SELECT_RSVD 0x8888888888888888ull /* established */
FIELD(TIO_ICE_WRC_DBG_MUX_SELECT, NIBBLE7_NIBBLE_SEL, 60, 3) /* established */
FIELD(TIO_ICE_WRC_DBG_MUX_SELECT, NIBBLE7_PORT_SEL, 56, 3) /* established */
FIELD(TIO_ICE_WRC_DBG_MUX_SELECT, NIBBLE6_NIBBLE_SEL, 52, 3) /* established */
FIELD(TIO_ICE_WRC_DBG_MUX_SELECT, NIBBLE6_PORT_SEL, 48, 3) /* established */
FIELD(TIO_ICE_WRC_DBG_MUX_SELECT, NIBBLE5_NIBBLE_SEL, 44, 3) /* established */
FIELD(TIO_ICE_WRC_DBG_MUX_SELECT, NIBBLE5_PORT_SEL, 40, 3) /* established */
FIELD(TIO_ICE_WRC_DBG_MUX_SELECT, NIBBLE4_NIBBLE_SEL, 36, 3) /* established */
FIELD(TIO_ICE_WRC_DBG_MUX_SELECT, NIBBLE4_PORT_SEL, 32, 3) /* established */
FIELD(TIO_ICE_WRC_DBG_MUX_SELECT, NIBBLE3_NIBBLE_SEL, 28, 3) /* established */
FIELD(TIO_ICE_WRC_DBG_MUX_SELECT, NIBBLE3_PORT_SEL, 24, 3) /* established */
FIELD(TIO_ICE_WRC_DBG_MUX_SELECT, NIBBLE2_NIBBLE_SEL, 20, 3) /* established */
FIELD(TIO_ICE_WRC_DBG_MUX_SELECT, NIBBLE2_PORT_SEL, 16, 3) /* established */
FIELD(TIO_ICE_WRC_DBG_MUX_SELECT, NIBBLE1_NIBBLE_SEL, 12, 3) /* established */
FIELD(TIO_ICE_WRC_DBG_MUX_SELECT, NIBBLE1_PORT_SEL, 8, 3) /* established */
FIELD(TIO_ICE_WRC_DBG_MUX_SELECT, NIBBLE0_NIBBLE_SEL, 4, 3) /* established */
FIELD(TIO_ICE_WRC_DBG_MUX_SELECT, NIBBLE0_PORT_SEL, 0, 3) /* established */

REG64(TIO_ICE_WRC_CFG, 0x20004100) /* established */
#define TIO_ICE_WRC_CFG_RSVD 0xffffffffffffcc0ull /* established */
FIELD(TIO_ICE_WRC_CFG, SCRATCH, 60, 4) /* established */
FIELD(TIO_ICE_WRC_CFG, DATA_BYPASS_DISABLE, 9, 1) /* established */
FIELD(TIO_ICE_WRC_CFG, RIQ_BYPASS_DISABLE, 8, 1) /* established */
FIELD(TIO_ICE_WRC_CFG, CREDIT_LIMIT, 0, 6) /* established */

REG64(TIO_ICE_WRC_TIMEOUT_DETAIL, 0x20004108) /* established */
#define TIO_ICE_WRC_TIMEOUT_DETAIL_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_ICE_WRC_TIMEOUT_DETAIL, TIMEOUT, 0, 32) /* established */

REG64(TIO_ICE_WRC_DYN_CREDIT_STAT, 0x20004110) /* established */
#define TIO_ICE_WRC_DYN_CREDIT_STAT_RSVD 0xfff0fff0ffc0ffc0ull /* established */
FIELD(TIO_ICE_WRC_DYN_CREDIT_STAT, ACC_CREDIT, 48, 4) /* established */
FIELD(TIO_ICE_WRC_DYN_CREDIT_STAT, REQ_CREDIT, 32, 4) /* established */
FIELD(TIO_ICE_WRC_DYN_CREDIT_STAT, PMI_CREDIT, 16, 6) /* established */
FIELD(TIO_ICE_WRC_DYN_CREDIT_STAT, CRB_USED, 0, 6) /* established */

REG64(TIO_ICE_WRC_LAST_CREDIT_STAT, 0x20004118) /* established */
#define TIO_ICE_WRC_LAST_CREDIT_STAT_RSVD 0xfff0fff0ffc0ffc0ull /* established */
FIELD(TIO_ICE_WRC_LAST_CREDIT_STAT, LAST_ACC_CREDIT, 48, 4) /* established */
FIELD(TIO_ICE_WRC_LAST_CREDIT_STAT, LAST_REQ_CREDIT, 32, 4) /* established */
FIELD(TIO_ICE_WRC_LAST_CREDIT_STAT, LAST_PMI_CREDIT, 16, 6) /* established */
FIELD(TIO_ICE_WRC_LAST_CREDIT_STAT, LAST_CRB_USED, 0, 6) /* established */

REG64(TIO_ICE_WRC_IQ_STAT, 0x20004120) /* established */
#define TIO_ICE_WRC_IQ_STAT_RSVD 0xfffee0e0fffee0e0ull /* established */
FIELD(TIO_ICE_WRC_IQ_STAT, AIQ_OUTPUT_VALID, 48, 1) /* established */
FIELD(TIO_ICE_WRC_IQ_STAT, AIQ_WRITE_ADDR, 40, 5) /* established */
FIELD(TIO_ICE_WRC_IQ_STAT, AIQ_READ_ADDR, 32, 5) /* established */
FIELD(TIO_ICE_WRC_IQ_STAT, RIQ_OUTPUT_VALID, 16, 1) /* established */
FIELD(TIO_ICE_WRC_IQ_STAT, RIQ_WRITE_ADDR, 8, 5) /* established */
FIELD(TIO_ICE_WRC_IQ_STAT, RIQ_READ_ADDR, 0, 5) /* established */

REG64(TIO_ICE_WRC_CRB_0, 0x20004800) /* established */
#define TIO_ICE_WRC_CRB_0_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_0, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_0, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_0, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_0, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_0, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_0, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_0, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_0, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_0, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_0, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_0, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_0, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_0, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_0, 0x20004808) /* established */
#define TIO_ICE_WRC_CRB_ADDR_0_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_0, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_0, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_1, 0x20004810) /* established */
#define TIO_ICE_WRC_CRB_1_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_1, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_1, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_1, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_1, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_1, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_1, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_1, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_1, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_1, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_1, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_1, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_1, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_1, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_1, 0x20004818) /* established */
#define TIO_ICE_WRC_CRB_ADDR_1_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_1, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_1, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_2, 0x20004820) /* established */
#define TIO_ICE_WRC_CRB_2_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_2, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_2, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_2, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_2, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_2, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_2, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_2, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_2, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_2, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_2, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_2, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_2, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_2, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_2, 0x20004828) /* established */
#define TIO_ICE_WRC_CRB_ADDR_2_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_2, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_2, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_3, 0x20004830) /* established */
#define TIO_ICE_WRC_CRB_3_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_3, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_3, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_3, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_3, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_3, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_3, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_3, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_3, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_3, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_3, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_3, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_3, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_3, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_3, 0x20004838) /* established */
#define TIO_ICE_WRC_CRB_ADDR_3_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_3, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_3, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_4, 0x20004840) /* established */
#define TIO_ICE_WRC_CRB_4_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_4, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_4, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_4, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_4, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_4, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_4, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_4, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_4, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_4, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_4, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_4, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_4, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_4, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_4, 0x20004848) /* established */
#define TIO_ICE_WRC_CRB_ADDR_4_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_4, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_4, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_5, 0x20004850) /* established */
#define TIO_ICE_WRC_CRB_5_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_5, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_5, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_5, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_5, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_5, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_5, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_5, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_5, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_5, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_5, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_5, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_5, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_5, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_5, 0x20004858) /* established */
#define TIO_ICE_WRC_CRB_ADDR_5_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_5, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_5, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_6, 0x20004860) /* established */
#define TIO_ICE_WRC_CRB_6_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_6, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_6, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_6, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_6, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_6, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_6, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_6, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_6, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_6, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_6, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_6, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_6, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_6, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_6, 0x20004868) /* established */
#define TIO_ICE_WRC_CRB_ADDR_6_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_6, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_6, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_7, 0x20004870) /* established */
#define TIO_ICE_WRC_CRB_7_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_7, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_7, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_7, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_7, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_7, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_7, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_7, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_7, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_7, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_7, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_7, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_7, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_7, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_7, 0x20004878) /* established */
#define TIO_ICE_WRC_CRB_ADDR_7_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_7, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_7, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_8, 0x20004880) /* established */
#define TIO_ICE_WRC_CRB_8_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_8, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_8, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_8, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_8, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_8, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_8, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_8, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_8, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_8, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_8, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_8, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_8, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_8, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_8, 0x20004888) /* established */
#define TIO_ICE_WRC_CRB_ADDR_8_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_8, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_8, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_9, 0x20004890) /* established */
#define TIO_ICE_WRC_CRB_9_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_9, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_9, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_9, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_9, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_9, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_9, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_9, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_9, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_9, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_9, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_9, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_9, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_9, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_9, 0x20004898) /* established */
#define TIO_ICE_WRC_CRB_ADDR_9_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_9, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_9, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_10, 0x200048a0) /* established */
#define TIO_ICE_WRC_CRB_10_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_10, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_10, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_10, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_10, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_10, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_10, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_10, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_10, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_10, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_10, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_10, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_10, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_10, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_10, 0x200048a8) /* established */
#define TIO_ICE_WRC_CRB_ADDR_10_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_10, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_10, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_11, 0x200048b0) /* established */
#define TIO_ICE_WRC_CRB_11_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_11, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_11, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_11, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_11, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_11, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_11, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_11, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_11, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_11, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_11, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_11, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_11, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_11, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_11, 0x200048b8) /* established */
#define TIO_ICE_WRC_CRB_ADDR_11_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_11, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_11, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_12, 0x200048c0) /* established */
#define TIO_ICE_WRC_CRB_12_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_12, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_12, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_12, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_12, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_12, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_12, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_12, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_12, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_12, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_12, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_12, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_12, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_12, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_12, 0x200048c8) /* established */
#define TIO_ICE_WRC_CRB_ADDR_12_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_12, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_12, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_13, 0x200048d0) /* established */
#define TIO_ICE_WRC_CRB_13_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_13, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_13, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_13, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_13, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_13, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_13, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_13, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_13, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_13, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_13, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_13, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_13, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_13, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_13, 0x200048d8) /* established */
#define TIO_ICE_WRC_CRB_ADDR_13_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_13, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_13, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_14, 0x200048e0) /* established */
#define TIO_ICE_WRC_CRB_14_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_14, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_14, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_14, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_14, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_14, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_14, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_14, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_14, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_14, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_14, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_14, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_14, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_14, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_14, 0x200048e8) /* established */
#define TIO_ICE_WRC_CRB_ADDR_14_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_14, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_14, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_15, 0x200048f0) /* established */
#define TIO_ICE_WRC_CRB_15_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_15, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_15, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_15, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_15, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_15, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_15, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_15, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_15, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_15, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_15, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_15, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_15, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_15, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_15, 0x200048f8) /* established */
#define TIO_ICE_WRC_CRB_ADDR_15_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_15, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_15, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_16, 0x20004900) /* established */
#define TIO_ICE_WRC_CRB_16_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_16, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_16, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_16, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_16, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_16, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_16, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_16, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_16, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_16, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_16, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_16, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_16, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_16, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_16, 0x20004908) /* established */
#define TIO_ICE_WRC_CRB_ADDR_16_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_16, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_16, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_17, 0x20004910) /* established */
#define TIO_ICE_WRC_CRB_17_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_17, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_17, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_17, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_17, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_17, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_17, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_17, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_17, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_17, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_17, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_17, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_17, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_17, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_17, 0x20004918) /* established */
#define TIO_ICE_WRC_CRB_ADDR_17_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_17, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_17, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_18, 0x20004920) /* established */
#define TIO_ICE_WRC_CRB_18_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_18, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_18, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_18, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_18, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_18, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_18, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_18, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_18, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_18, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_18, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_18, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_18, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_18, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_18, 0x20004928) /* established */
#define TIO_ICE_WRC_CRB_ADDR_18_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_18, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_18, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_19, 0x20004930) /* established */
#define TIO_ICE_WRC_CRB_19_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_19, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_19, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_19, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_19, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_19, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_19, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_19, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_19, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_19, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_19, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_19, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_19, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_19, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_19, 0x20004938) /* established */
#define TIO_ICE_WRC_CRB_ADDR_19_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_19, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_19, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_20, 0x20004940) /* established */
#define TIO_ICE_WRC_CRB_20_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_20, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_20, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_20, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_20, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_20, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_20, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_20, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_20, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_20, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_20, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_20, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_20, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_20, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_20, 0x20004948) /* established */
#define TIO_ICE_WRC_CRB_ADDR_20_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_20, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_20, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_21, 0x20004950) /* established */
#define TIO_ICE_WRC_CRB_21_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_21, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_21, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_21, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_21, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_21, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_21, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_21, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_21, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_21, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_21, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_21, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_21, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_21, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_21, 0x20004958) /* established */
#define TIO_ICE_WRC_CRB_ADDR_21_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_21, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_21, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_22, 0x20004960) /* established */
#define TIO_ICE_WRC_CRB_22_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_22, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_22, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_22, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_22, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_22, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_22, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_22, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_22, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_22, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_22, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_22, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_22, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_22, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_22, 0x20004968) /* established */
#define TIO_ICE_WRC_CRB_ADDR_22_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_22, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_22, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_23, 0x20004970) /* established */
#define TIO_ICE_WRC_CRB_23_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_23, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_23, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_23, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_23, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_23, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_23, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_23, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_23, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_23, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_23, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_23, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_23, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_23, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_23, 0x20004978) /* established */
#define TIO_ICE_WRC_CRB_ADDR_23_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_23, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_23, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_24, 0x20004980) /* established */
#define TIO_ICE_WRC_CRB_24_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_24, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_24, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_24, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_24, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_24, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_24, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_24, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_24, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_24, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_24, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_24, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_24, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_24, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_24, 0x20004988) /* established */
#define TIO_ICE_WRC_CRB_ADDR_24_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_24, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_24, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_25, 0x20004990) /* established */
#define TIO_ICE_WRC_CRB_25_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_25, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_25, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_25, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_25, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_25, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_25, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_25, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_25, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_25, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_25, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_25, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_25, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_25, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_25, 0x20004998) /* established */
#define TIO_ICE_WRC_CRB_ADDR_25_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_25, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_25, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_26, 0x200049a0) /* established */
#define TIO_ICE_WRC_CRB_26_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_26, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_26, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_26, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_26, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_26, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_26, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_26, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_26, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_26, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_26, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_26, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_26, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_26, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_26, 0x200049a8) /* established */
#define TIO_ICE_WRC_CRB_ADDR_26_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_26, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_26, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_27, 0x200049b0) /* established */
#define TIO_ICE_WRC_CRB_27_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_27, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_27, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_27, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_27, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_27, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_27, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_27, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_27, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_27, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_27, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_27, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_27, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_27, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_27, 0x200049b8) /* established */
#define TIO_ICE_WRC_CRB_ADDR_27_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_27, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_27, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_28, 0x200049c0) /* established */
#define TIO_ICE_WRC_CRB_28_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_28, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_28, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_28, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_28, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_28, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_28, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_28, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_28, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_28, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_28, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_28, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_28, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_28, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_28, 0x200049c8) /* established */
#define TIO_ICE_WRC_CRB_ADDR_28_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_28, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_28, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_29, 0x200049d0) /* established */
#define TIO_ICE_WRC_CRB_29_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_29, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_29, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_29, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_29, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_29, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_29, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_29, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_29, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_29, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_29, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_29, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_29, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_29, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_29, 0x200049d8) /* established */
#define TIO_ICE_WRC_CRB_ADDR_29_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_29, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_29, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_30, 0x200049e0) /* established */
#define TIO_ICE_WRC_CRB_30_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_30, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_30, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_30, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_30, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_30, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_30, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_30, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_30, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_30, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_30, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_30, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_30, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_30, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_30, 0x200049e8) /* established */
#define TIO_ICE_WRC_CRB_ADDR_30_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_30, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_30, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_WRC_CRB_31, 0x200049f0) /* established */
#define TIO_ICE_WRC_CRB_31_RSVD 0x4000ull /* established */
FIELD(TIO_ICE_WRC_CRB_31, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_31, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_31, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_31, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_31, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_WRC_CRB_31, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_31, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_31, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_31, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_WRC_CRB_31, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_WRC_CRB_31, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_WRC_CRB_31, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_31, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_WRC_CRB_ADDR_31, 0x200049f8) /* established */
#define TIO_ICE_WRC_CRB_ADDR_31_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_31, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_WRC_CRB_ADDR_31, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_ERROR_SUMMARY, 0x20006000) /* established */
#define TIO_ICE_RRC_ERROR_SUMMARY_RSVD 0xfffffffffffffe00ull /* established */
FIELD(TIO_ICE_RRC_ERROR_SUMMARY, CT_RD_REQ_LG_ERR, 8, 1) /* established */
FIELD(TIO_ICE_RRC_ERROR_SUMMARY, RD_CRB_OF_ERR, 7, 1) /* established */
FIELD(TIO_ICE_RRC_ERROR_SUMMARY, RD_CRB_NACK_ERR, 6, 1) /* established */
FIELD(TIO_ICE_RRC_ERROR_SUMMARY, RD_CRB_TO_ERR, 5, 1) /* established */
FIELD(TIO_ICE_RRC_ERROR_SUMMARY, XN_RD_RSP_ACC_ERR, 4, 1) /* established */
FIELD(TIO_ICE_RRC_ERROR_SUMMARY, XN_RD_RSP_UNEXP_ERR, 3, 1) /* established */
FIELD(TIO_ICE_RRC_ERROR_SUMMARY, XN_RD_RSP_DSB_ERR, 2, 1) /* established */
FIELD(TIO_ICE_RRC_ERROR_SUMMARY, XN_RD_RSP_LG_ERR, 1, 1) /* established */
FIELD(TIO_ICE_RRC_ERROR_SUMMARY, XN_RD_RSP_SH_ERR, 0, 1) /* established */

REG64(TIO_ICE_RRC_ERROR_SUMMARY_ALIAS, 0x20006008) /* established */
/* established */
#define TIO_ICE_RRC_ERROR_SUMMARY_ALIAS_RSVD 0xfffffffffffffe00ull
FIELD(TIO_ICE_RRC_ERROR_SUMMARY_ALIAS, CT_RD_REQ_LG_ERR, 8, 1) /* established */
FIELD(TIO_ICE_RRC_ERROR_SUMMARY_ALIAS, RD_CRB_OF_ERR, 7, 1) /* established */
FIELD(TIO_ICE_RRC_ERROR_SUMMARY_ALIAS, RD_CRB_NACK_ERR, 6, 1) /* established */
FIELD(TIO_ICE_RRC_ERROR_SUMMARY_ALIAS, RD_CRB_TO_ERR, 5, 1) /* established */
FIELD(TIO_ICE_RRC_ERROR_SUMMARY_ALIAS, XN_RD_RSP_ACC_ERR, 4, 1) /* established */
/* established */
FIELD(TIO_ICE_RRC_ERROR_SUMMARY_ALIAS, XN_RD_RSP_UNEXP_ERR, 3, 1)
FIELD(TIO_ICE_RRC_ERROR_SUMMARY_ALIAS, XN_RD_RSP_DSB_ERR, 2, 1) /* established */
FIELD(TIO_ICE_RRC_ERROR_SUMMARY_ALIAS, XN_RD_RSP_LG_ERR, 1, 1) /* established */
FIELD(TIO_ICE_RRC_ERROR_SUMMARY_ALIAS, XN_RD_RSP_SH_ERR, 0, 1) /* established */

REG64(TIO_ICE_RRC_FIRST_ERROR, 0x20006020) /* established */
#define TIO_ICE_RRC_FIRST_ERROR_RSVD 0xfffffffffffffe00ull /* established */
FIELD(TIO_ICE_RRC_FIRST_ERROR, CT_RD_REQ_LG_ERR, 8, 1) /* established */
FIELD(TIO_ICE_RRC_FIRST_ERROR, RD_CRB_OF_ERR, 7, 1) /* established */
FIELD(TIO_ICE_RRC_FIRST_ERROR, RD_CRB_NACK_ERR, 6, 1) /* established */
FIELD(TIO_ICE_RRC_FIRST_ERROR, RD_CRB_TO_ERR, 5, 1) /* established */
FIELD(TIO_ICE_RRC_FIRST_ERROR, XN_RD_RSP_ACC_ERR, 4, 1) /* established */
FIELD(TIO_ICE_RRC_FIRST_ERROR, XN_RD_RSP_UNEXP_ERR, 3, 1) /* established */
FIELD(TIO_ICE_RRC_FIRST_ERROR, XN_RD_RSP_DSB_ERR, 2, 1) /* established */
FIELD(TIO_ICE_RRC_FIRST_ERROR, XN_RD_RSP_LG_ERR, 1, 1) /* established */
FIELD(TIO_ICE_RRC_FIRST_ERROR, XN_RD_RSP_SH_ERR, 0, 1) /* established */

REG64(TIO_ICE_RRC_XN_ERROR_DETAIL_1, 0x20006040) /* established */
/* established */
#define TIO_ICE_RRC_XN_ERROR_DETAIL_1_RSVD 0x600dfc0000000000ull
FIELD(TIO_ICE_RRC_XN_ERROR_DETAIL_1, VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_XN_ERROR_DETAIL_1, ECHO, 52, 9) /* established */
FIELD(TIO_ICE_RRC_XN_ERROR_DETAIL_1, DATA_ERROR, 49, 1) /* established */
FIELD(TIO_ICE_RRC_XN_ERROR_DETAIL_1, DESTINATION_ID, 40, 2) /* established */
FIELD(TIO_ICE_RRC_XN_ERROR_DETAIL_1, SOURCE_CHIPLET_ID, 38, 2) /* established */
FIELD(TIO_ICE_RRC_XN_ERROR_DETAIL_1, SOURCE_NODE_ID, 24, 14) /* established */
FIELD(TIO_ICE_RRC_XN_ERROR_DETAIL_1, SUPPLEMENTAL, 8, 16) /* established */
FIELD(TIO_ICE_RRC_XN_ERROR_DETAIL_1, COMMAND, 0, 8) /* established */

REG64(TIO_ICE_RRC_XN_ERROR_DETAIL_2, 0x20006048) /* established */
/* established */
#define TIO_ICE_RRC_XN_ERROR_DETAIL_2_RSVD 0xfff0000000000000ull
FIELD(TIO_ICE_RRC_XN_ERROR_DETAIL_2, ADDRESS, 3, 49) /* established */

REG64(TIO_ICE_RRC_CT_ERROR_DETAIL_1, 0x20006060) /* established */
/* established */
#define TIO_ICE_RRC_CT_ERROR_DETAIL_1_RSVD 0x7ffffff0ffff0000ull
FIELD(TIO_ICE_RRC_CT_ERROR_DETAIL_1, VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CT_ERROR_DETAIL_1, COMMAND_ERROR_BIT, 35, 1) /* established */
FIELD(TIO_ICE_RRC_CT_ERROR_DETAIL_1, PIO_NOT_MEMORY, 34, 1) /* established */
FIELD(TIO_ICE_RRC_CT_ERROR_DETAIL_1, MEMORY_READ_PARAM, 32, 2) /* established */
FIELD(TIO_ICE_RRC_CT_ERROR_DETAIL_1, TNUM, 8, 8) /* established */
FIELD(TIO_ICE_RRC_CT_ERROR_DETAIL_1, DATA_SIZE, 6, 2) /* established */
FIELD(TIO_ICE_RRC_CT_ERROR_DETAIL_1, SOURCE_ID, 4, 2) /* established */
FIELD(TIO_ICE_RRC_CT_ERROR_DETAIL_1, PACKET_TYPE, 0, 4) /* established */

REG64(TIO_ICE_RRC_CT_ERROR_DETAIL_2, 0x20006068) /* established */
/* established */
#define TIO_ICE_RRC_CT_ERROR_DETAIL_2_RSVD 0xff00000000000000ull
FIELD(TIO_ICE_RRC_CT_ERROR_DETAIL_2, ADDRESS, 3, 53) /* established */

REG64(TIO_ICE_RRC_DBG_MUX_SELECT, 0x200060f8) /* established */
#define TIO_ICE_RRC_DBG_MUX_SELECT_RSVD 0x8888888888888888ull /* established */
FIELD(TIO_ICE_RRC_DBG_MUX_SELECT, NIBBLE7_NIBBLE_SEL, 60, 3) /* established */
FIELD(TIO_ICE_RRC_DBG_MUX_SELECT, NIBBLE7_PORT_SEL, 56, 3) /* established */
FIELD(TIO_ICE_RRC_DBG_MUX_SELECT, NIBBLE6_NIBBLE_SEL, 52, 3) /* established */
FIELD(TIO_ICE_RRC_DBG_MUX_SELECT, NIBBLE6_PORT_SEL, 48, 3) /* established */
FIELD(TIO_ICE_RRC_DBG_MUX_SELECT, NIBBLE5_NIBBLE_SEL, 44, 3) /* established */
FIELD(TIO_ICE_RRC_DBG_MUX_SELECT, NIBBLE5_PORT_SEL, 40, 3) /* established */
FIELD(TIO_ICE_RRC_DBG_MUX_SELECT, NIBBLE4_NIBBLE_SEL, 36, 3) /* established */
FIELD(TIO_ICE_RRC_DBG_MUX_SELECT, NIBBLE4_PORT_SEL, 32, 3) /* established */
FIELD(TIO_ICE_RRC_DBG_MUX_SELECT, NIBBLE3_NIBBLE_SEL, 28, 3) /* established */
FIELD(TIO_ICE_RRC_DBG_MUX_SELECT, NIBBLE3_PORT_SEL, 24, 3) /* established */
FIELD(TIO_ICE_RRC_DBG_MUX_SELECT, NIBBLE2_NIBBLE_SEL, 20, 3) /* established */
FIELD(TIO_ICE_RRC_DBG_MUX_SELECT, NIBBLE2_PORT_SEL, 16, 3) /* established */
FIELD(TIO_ICE_RRC_DBG_MUX_SELECT, NIBBLE1_NIBBLE_SEL, 12, 3) /* established */
FIELD(TIO_ICE_RRC_DBG_MUX_SELECT, NIBBLE1_PORT_SEL, 8, 3) /* established */
FIELD(TIO_ICE_RRC_DBG_MUX_SELECT, NIBBLE0_NIBBLE_SEL, 4, 3) /* established */
FIELD(TIO_ICE_RRC_DBG_MUX_SELECT, NIBBLE0_PORT_SEL, 0, 3) /* established */

REG64(TIO_ICE_RRC_CFG, 0x20006100) /* established */
#define TIO_ICE_RRC_CFG_RSVD 0xfffffffffffee80ull /* established */
FIELD(TIO_ICE_RRC_CFG, SCRATCH, 60, 4) /* established */
FIELD(TIO_ICE_RRC_CFG, GET_MSG_DISABLE, 12, 1) /* established */
FIELD(TIO_ICE_RRC_CFG, RIQ_BYPASS_DISABLE, 8, 1) /* established */
FIELD(TIO_ICE_RRC_CFG, CREDIT_LIMIT, 0, 7) /* established */

REG64(TIO_ICE_RRC_TIMEOUT_DETAIL, 0x20006108) /* established */
FIELD(TIO_ICE_RRC_TIMEOUT_DETAIL, TIMEOUT, 0, 64) /* established */

REG64(TIO_ICE_RRC_DYN_CREDIT_STAT, 0x20006118) /* established */
#define TIO_ICE_RRC_DYN_CREDIT_STAT_RSVD 0xfff0fff0ff80ff80ull /* established */
FIELD(TIO_ICE_RRC_DYN_CREDIT_STAT, ACC_CREDIT, 48, 4) /* established */
FIELD(TIO_ICE_RRC_DYN_CREDIT_STAT, REQ_CREDIT, 32, 4) /* established */
FIELD(TIO_ICE_RRC_DYN_CREDIT_STAT, PMI_CREDIT, 16, 7) /* established */
FIELD(TIO_ICE_RRC_DYN_CREDIT_STAT, CRB_USED, 0, 7) /* established */

REG64(TIO_ICE_RRC_LAST_CREDIT_STAT, 0x20006120) /* established */
#define TIO_ICE_RRC_LAST_CREDIT_STAT_RSVD 0xfff0fff0ff80ff80ull /* established */
FIELD(TIO_ICE_RRC_LAST_CREDIT_STAT, LAST_ACC_CREDIT, 48, 4) /* established */
FIELD(TIO_ICE_RRC_LAST_CREDIT_STAT, LAST_REQ_CREDIT, 32, 4) /* established */
FIELD(TIO_ICE_RRC_LAST_CREDIT_STAT, LAST_PMI_CREDIT, 16, 7) /* established */
FIELD(TIO_ICE_RRC_LAST_CREDIT_STAT, LAST_CRB_USED, 0, 7) /* established */

REG64(TIO_ICE_RRC_IQ_STAT, 0x20006128) /* established */
#define TIO_ICE_RRC_IQ_STAT_RSVD 0xfffec0c0fffec0c0ull /* established */
FIELD(TIO_ICE_RRC_IQ_STAT, AIQ_OUTPUT_VALID, 48, 1) /* established */
FIELD(TIO_ICE_RRC_IQ_STAT, AIQ_WRITE_ADDR, 40, 6) /* established */
FIELD(TIO_ICE_RRC_IQ_STAT, AIQ_READ_ADDR, 32, 6) /* established */
FIELD(TIO_ICE_RRC_IQ_STAT, RIQ_OUTPUT_VALID, 16, 1) /* established */
FIELD(TIO_ICE_RRC_IQ_STAT, RIQ_WRITE_ADDR, 8, 6) /* established */
FIELD(TIO_ICE_RRC_IQ_STAT, RIQ_READ_ADDR, 0, 6) /* established */

REG64(TIO_ICE_RRC_CRB_0, 0x20006800) /* established */
FIELD(TIO_ICE_RRC_CRB_0, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_0, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_0, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_0, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_0, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_0, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_0, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_0, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_0, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_0, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_0, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_0, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_0, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_0, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_0, 0x20006808) /* established */
#define TIO_ICE_RRC_CRB_ADDR_0_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_0, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_0, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_1, 0x20006810) /* established */
FIELD(TIO_ICE_RRC_CRB_1, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_1, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_1, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_1, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_1, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_1, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_1, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_1, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_1, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_1, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_1, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_1, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_1, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_1, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_1, 0x20006818) /* established */
#define TIO_ICE_RRC_CRB_ADDR_1_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_1, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_1, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_2, 0x20006820) /* established */
FIELD(TIO_ICE_RRC_CRB_2, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_2, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_2, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_2, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_2, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_2, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_2, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_2, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_2, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_2, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_2, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_2, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_2, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_2, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_2, 0x20006828) /* established */
#define TIO_ICE_RRC_CRB_ADDR_2_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_2, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_2, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_3, 0x20006830) /* established */
FIELD(TIO_ICE_RRC_CRB_3, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_3, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_3, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_3, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_3, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_3, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_3, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_3, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_3, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_3, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_3, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_3, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_3, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_3, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_3, 0x20006838) /* established */
#define TIO_ICE_RRC_CRB_ADDR_3_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_3, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_3, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_4, 0x20006840) /* established */
FIELD(TIO_ICE_RRC_CRB_4, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_4, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_4, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_4, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_4, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_4, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_4, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_4, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_4, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_4, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_4, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_4, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_4, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_4, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_4, 0x20006848) /* established */
#define TIO_ICE_RRC_CRB_ADDR_4_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_4, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_4, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_5, 0x20006850) /* established */
FIELD(TIO_ICE_RRC_CRB_5, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_5, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_5, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_5, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_5, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_5, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_5, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_5, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_5, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_5, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_5, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_5, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_5, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_5, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_5, 0x20006858) /* established */
#define TIO_ICE_RRC_CRB_ADDR_5_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_5, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_5, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_6, 0x20006860) /* established */
FIELD(TIO_ICE_RRC_CRB_6, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_6, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_6, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_6, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_6, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_6, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_6, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_6, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_6, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_6, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_6, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_6, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_6, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_6, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_6, 0x20006868) /* established */
#define TIO_ICE_RRC_CRB_ADDR_6_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_6, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_6, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_7, 0x20006870) /* established */
FIELD(TIO_ICE_RRC_CRB_7, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_7, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_7, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_7, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_7, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_7, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_7, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_7, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_7, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_7, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_7, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_7, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_7, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_7, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_7, 0x20006878) /* established */
#define TIO_ICE_RRC_CRB_ADDR_7_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_7, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_7, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_8, 0x20006880) /* established */
FIELD(TIO_ICE_RRC_CRB_8, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_8, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_8, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_8, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_8, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_8, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_8, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_8, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_8, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_8, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_8, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_8, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_8, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_8, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_8, 0x20006888) /* established */
#define TIO_ICE_RRC_CRB_ADDR_8_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_8, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_8, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_9, 0x20006890) /* established */
FIELD(TIO_ICE_RRC_CRB_9, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_9, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_9, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_9, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_9, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_9, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_9, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_9, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_9, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_9, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_9, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_9, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_9, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_9, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_9, 0x20006898) /* established */
#define TIO_ICE_RRC_CRB_ADDR_9_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_9, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_9, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_10, 0x200068a0) /* established */
FIELD(TIO_ICE_RRC_CRB_10, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_10, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_10, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_10, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_10, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_10, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_10, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_10, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_10, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_10, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_10, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_10, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_10, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_10, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_10, 0x200068a8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_10_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_10, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_10, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_11, 0x200068b0) /* established */
FIELD(TIO_ICE_RRC_CRB_11, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_11, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_11, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_11, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_11, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_11, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_11, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_11, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_11, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_11, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_11, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_11, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_11, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_11, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_11, 0x200068b8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_11_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_11, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_11, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_12, 0x200068c0) /* established */
FIELD(TIO_ICE_RRC_CRB_12, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_12, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_12, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_12, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_12, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_12, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_12, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_12, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_12, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_12, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_12, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_12, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_12, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_12, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_12, 0x200068c8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_12_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_12, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_12, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_13, 0x200068d0) /* established */
FIELD(TIO_ICE_RRC_CRB_13, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_13, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_13, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_13, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_13, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_13, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_13, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_13, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_13, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_13, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_13, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_13, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_13, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_13, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_13, 0x200068d8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_13_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_13, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_13, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_14, 0x200068e0) /* established */
FIELD(TIO_ICE_RRC_CRB_14, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_14, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_14, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_14, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_14, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_14, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_14, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_14, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_14, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_14, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_14, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_14, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_14, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_14, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_14, 0x200068e8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_14_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_14, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_14, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_15, 0x200068f0) /* established */
FIELD(TIO_ICE_RRC_CRB_15, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_15, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_15, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_15, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_15, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_15, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_15, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_15, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_15, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_15, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_15, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_15, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_15, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_15, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_15, 0x200068f8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_15_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_15, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_15, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_16, 0x20006900) /* established */
FIELD(TIO_ICE_RRC_CRB_16, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_16, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_16, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_16, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_16, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_16, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_16, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_16, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_16, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_16, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_16, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_16, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_16, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_16, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_16, 0x20006908) /* established */
#define TIO_ICE_RRC_CRB_ADDR_16_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_16, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_16, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_17, 0x20006910) /* established */
FIELD(TIO_ICE_RRC_CRB_17, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_17, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_17, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_17, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_17, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_17, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_17, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_17, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_17, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_17, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_17, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_17, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_17, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_17, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_17, 0x20006918) /* established */
#define TIO_ICE_RRC_CRB_ADDR_17_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_17, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_17, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_18, 0x20006920) /* established */
FIELD(TIO_ICE_RRC_CRB_18, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_18, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_18, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_18, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_18, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_18, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_18, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_18, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_18, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_18, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_18, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_18, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_18, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_18, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_18, 0x20006928) /* established */
#define TIO_ICE_RRC_CRB_ADDR_18_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_18, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_18, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_19, 0x20006930) /* established */
FIELD(TIO_ICE_RRC_CRB_19, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_19, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_19, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_19, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_19, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_19, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_19, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_19, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_19, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_19, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_19, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_19, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_19, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_19, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_19, 0x20006938) /* established */
#define TIO_ICE_RRC_CRB_ADDR_19_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_19, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_19, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_20, 0x20006940) /* established */
FIELD(TIO_ICE_RRC_CRB_20, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_20, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_20, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_20, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_20, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_20, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_20, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_20, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_20, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_20, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_20, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_20, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_20, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_20, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_20, 0x20006948) /* established */
#define TIO_ICE_RRC_CRB_ADDR_20_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_20, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_20, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_21, 0x20006950) /* established */
FIELD(TIO_ICE_RRC_CRB_21, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_21, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_21, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_21, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_21, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_21, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_21, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_21, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_21, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_21, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_21, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_21, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_21, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_21, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_21, 0x20006958) /* established */
#define TIO_ICE_RRC_CRB_ADDR_21_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_21, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_21, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_22, 0x20006960) /* established */
FIELD(TIO_ICE_RRC_CRB_22, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_22, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_22, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_22, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_22, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_22, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_22, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_22, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_22, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_22, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_22, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_22, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_22, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_22, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_22, 0x20006968) /* established */
#define TIO_ICE_RRC_CRB_ADDR_22_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_22, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_22, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_23, 0x20006970) /* established */
FIELD(TIO_ICE_RRC_CRB_23, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_23, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_23, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_23, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_23, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_23, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_23, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_23, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_23, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_23, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_23, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_23, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_23, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_23, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_23, 0x20006978) /* established */
#define TIO_ICE_RRC_CRB_ADDR_23_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_23, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_23, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_24, 0x20006980) /* established */
FIELD(TIO_ICE_RRC_CRB_24, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_24, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_24, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_24, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_24, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_24, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_24, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_24, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_24, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_24, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_24, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_24, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_24, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_24, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_24, 0x20006988) /* established */
#define TIO_ICE_RRC_CRB_ADDR_24_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_24, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_24, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_25, 0x20006990) /* established */
FIELD(TIO_ICE_RRC_CRB_25, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_25, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_25, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_25, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_25, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_25, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_25, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_25, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_25, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_25, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_25, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_25, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_25, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_25, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_25, 0x20006998) /* established */
#define TIO_ICE_RRC_CRB_ADDR_25_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_25, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_25, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_26, 0x200069a0) /* established */
FIELD(TIO_ICE_RRC_CRB_26, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_26, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_26, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_26, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_26, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_26, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_26, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_26, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_26, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_26, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_26, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_26, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_26, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_26, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_26, 0x200069a8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_26_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_26, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_26, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_27, 0x200069b0) /* established */
FIELD(TIO_ICE_RRC_CRB_27, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_27, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_27, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_27, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_27, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_27, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_27, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_27, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_27, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_27, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_27, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_27, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_27, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_27, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_27, 0x200069b8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_27_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_27, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_27, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_28, 0x200069c0) /* established */
FIELD(TIO_ICE_RRC_CRB_28, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_28, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_28, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_28, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_28, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_28, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_28, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_28, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_28, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_28, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_28, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_28, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_28, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_28, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_28, 0x200069c8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_28_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_28, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_28, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_29, 0x200069d0) /* established */
FIELD(TIO_ICE_RRC_CRB_29, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_29, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_29, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_29, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_29, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_29, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_29, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_29, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_29, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_29, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_29, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_29, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_29, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_29, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_29, 0x200069d8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_29_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_29, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_29, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_30, 0x200069e0) /* established */
FIELD(TIO_ICE_RRC_CRB_30, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_30, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_30, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_30, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_30, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_30, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_30, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_30, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_30, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_30, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_30, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_30, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_30, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_30, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_30, 0x200069e8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_30_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_30, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_30, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_31, 0x200069f0) /* established */
FIELD(TIO_ICE_RRC_CRB_31, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_31, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_31, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_31, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_31, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_31, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_31, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_31, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_31, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_31, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_31, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_31, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_31, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_31, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_31, 0x200069f8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_31_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_31, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_31, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_32, 0x20006a00) /* established */
FIELD(TIO_ICE_RRC_CRB_32, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_32, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_32, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_32, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_32, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_32, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_32, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_32, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_32, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_32, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_32, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_32, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_32, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_32, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_32, 0x20006a08) /* established */
#define TIO_ICE_RRC_CRB_ADDR_32_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_32, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_32, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_33, 0x20006a10) /* established */
FIELD(TIO_ICE_RRC_CRB_33, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_33, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_33, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_33, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_33, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_33, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_33, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_33, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_33, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_33, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_33, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_33, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_33, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_33, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_33, 0x20006a18) /* established */
#define TIO_ICE_RRC_CRB_ADDR_33_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_33, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_33, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_34, 0x20006a20) /* established */
FIELD(TIO_ICE_RRC_CRB_34, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_34, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_34, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_34, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_34, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_34, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_34, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_34, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_34, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_34, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_34, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_34, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_34, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_34, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_34, 0x20006a28) /* established */
#define TIO_ICE_RRC_CRB_ADDR_34_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_34, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_34, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_35, 0x20006a30) /* established */
FIELD(TIO_ICE_RRC_CRB_35, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_35, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_35, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_35, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_35, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_35, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_35, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_35, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_35, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_35, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_35, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_35, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_35, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_35, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_35, 0x20006a38) /* established */
#define TIO_ICE_RRC_CRB_ADDR_35_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_35, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_35, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_36, 0x20006a40) /* established */
FIELD(TIO_ICE_RRC_CRB_36, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_36, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_36, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_36, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_36, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_36, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_36, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_36, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_36, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_36, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_36, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_36, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_36, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_36, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_36, 0x20006a48) /* established */
#define TIO_ICE_RRC_CRB_ADDR_36_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_36, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_36, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_37, 0x20006a50) /* established */
FIELD(TIO_ICE_RRC_CRB_37, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_37, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_37, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_37, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_37, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_37, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_37, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_37, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_37, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_37, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_37, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_37, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_37, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_37, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_37, 0x20006a58) /* established */
#define TIO_ICE_RRC_CRB_ADDR_37_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_37, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_37, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_38, 0x20006a60) /* established */
FIELD(TIO_ICE_RRC_CRB_38, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_38, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_38, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_38, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_38, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_38, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_38, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_38, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_38, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_38, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_38, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_38, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_38, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_38, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_38, 0x20006a68) /* established */
#define TIO_ICE_RRC_CRB_ADDR_38_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_38, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_38, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_39, 0x20006a70) /* established */
FIELD(TIO_ICE_RRC_CRB_39, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_39, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_39, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_39, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_39, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_39, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_39, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_39, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_39, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_39, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_39, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_39, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_39, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_39, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_39, 0x20006a78) /* established */
#define TIO_ICE_RRC_CRB_ADDR_39_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_39, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_39, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_40, 0x20006a80) /* established */
FIELD(TIO_ICE_RRC_CRB_40, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_40, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_40, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_40, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_40, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_40, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_40, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_40, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_40, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_40, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_40, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_40, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_40, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_40, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_40, 0x20006a88) /* established */
#define TIO_ICE_RRC_CRB_ADDR_40_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_40, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_40, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_41, 0x20006a90) /* established */
FIELD(TIO_ICE_RRC_CRB_41, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_41, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_41, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_41, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_41, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_41, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_41, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_41, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_41, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_41, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_41, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_41, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_41, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_41, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_41, 0x20006a98) /* established */
#define TIO_ICE_RRC_CRB_ADDR_41_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_41, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_41, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_42, 0x20006aa0) /* established */
FIELD(TIO_ICE_RRC_CRB_42, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_42, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_42, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_42, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_42, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_42, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_42, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_42, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_42, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_42, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_42, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_42, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_42, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_42, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_42, 0x20006aa8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_42_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_42, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_42, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_43, 0x20006ab0) /* established */
FIELD(TIO_ICE_RRC_CRB_43, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_43, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_43, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_43, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_43, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_43, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_43, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_43, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_43, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_43, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_43, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_43, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_43, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_43, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_43, 0x20006ab8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_43_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_43, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_43, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_44, 0x20006ac0) /* established */
FIELD(TIO_ICE_RRC_CRB_44, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_44, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_44, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_44, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_44, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_44, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_44, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_44, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_44, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_44, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_44, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_44, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_44, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_44, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_44, 0x20006ac8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_44_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_44, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_44, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_45, 0x20006ad0) /* established */
FIELD(TIO_ICE_RRC_CRB_45, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_45, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_45, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_45, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_45, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_45, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_45, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_45, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_45, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_45, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_45, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_45, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_45, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_45, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_45, 0x20006ad8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_45_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_45, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_45, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_46, 0x20006ae0) /* established */
FIELD(TIO_ICE_RRC_CRB_46, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_46, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_46, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_46, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_46, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_46, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_46, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_46, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_46, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_46, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_46, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_46, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_46, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_46, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_46, 0x20006ae8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_46_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_46, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_46, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_47, 0x20006af0) /* established */
FIELD(TIO_ICE_RRC_CRB_47, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_47, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_47, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_47, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_47, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_47, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_47, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_47, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_47, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_47, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_47, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_47, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_47, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_47, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_47, 0x20006af8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_47_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_47, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_47, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_48, 0x20006b00) /* established */
FIELD(TIO_ICE_RRC_CRB_48, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_48, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_48, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_48, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_48, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_48, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_48, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_48, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_48, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_48, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_48, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_48, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_48, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_48, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_48, 0x20006b08) /* established */
#define TIO_ICE_RRC_CRB_ADDR_48_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_48, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_48, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_49, 0x20006b10) /* established */
FIELD(TIO_ICE_RRC_CRB_49, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_49, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_49, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_49, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_49, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_49, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_49, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_49, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_49, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_49, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_49, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_49, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_49, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_49, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_49, 0x20006b18) /* established */
#define TIO_ICE_RRC_CRB_ADDR_49_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_49, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_49, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_50, 0x20006b20) /* established */
FIELD(TIO_ICE_RRC_CRB_50, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_50, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_50, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_50, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_50, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_50, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_50, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_50, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_50, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_50, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_50, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_50, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_50, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_50, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_50, 0x20006b28) /* established */
#define TIO_ICE_RRC_CRB_ADDR_50_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_50, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_50, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_51, 0x20006b30) /* established */
FIELD(TIO_ICE_RRC_CRB_51, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_51, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_51, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_51, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_51, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_51, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_51, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_51, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_51, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_51, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_51, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_51, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_51, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_51, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_51, 0x20006b38) /* established */
#define TIO_ICE_RRC_CRB_ADDR_51_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_51, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_51, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_52, 0x20006b40) /* established */
FIELD(TIO_ICE_RRC_CRB_52, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_52, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_52, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_52, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_52, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_52, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_52, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_52, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_52, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_52, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_52, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_52, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_52, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_52, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_52, 0x20006b48) /* established */
#define TIO_ICE_RRC_CRB_ADDR_52_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_52, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_52, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_53, 0x20006b50) /* established */
FIELD(TIO_ICE_RRC_CRB_53, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_53, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_53, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_53, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_53, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_53, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_53, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_53, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_53, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_53, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_53, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_53, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_53, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_53, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_53, 0x20006b58) /* established */
#define TIO_ICE_RRC_CRB_ADDR_53_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_53, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_53, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_54, 0x20006b60) /* established */
FIELD(TIO_ICE_RRC_CRB_54, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_54, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_54, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_54, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_54, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_54, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_54, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_54, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_54, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_54, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_54, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_54, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_54, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_54, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_54, 0x20006b68) /* established */
#define TIO_ICE_RRC_CRB_ADDR_54_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_54, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_54, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_55, 0x20006b70) /* established */
FIELD(TIO_ICE_RRC_CRB_55, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_55, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_55, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_55, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_55, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_55, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_55, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_55, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_55, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_55, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_55, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_55, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_55, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_55, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_55, 0x20006b78) /* established */
#define TIO_ICE_RRC_CRB_ADDR_55_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_55, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_55, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_56, 0x20006b80) /* established */
FIELD(TIO_ICE_RRC_CRB_56, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_56, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_56, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_56, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_56, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_56, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_56, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_56, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_56, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_56, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_56, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_56, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_56, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_56, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_56, 0x20006b88) /* established */
#define TIO_ICE_RRC_CRB_ADDR_56_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_56, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_56, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_57, 0x20006b90) /* established */
FIELD(TIO_ICE_RRC_CRB_57, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_57, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_57, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_57, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_57, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_57, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_57, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_57, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_57, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_57, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_57, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_57, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_57, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_57, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_57, 0x20006b98) /* established */
#define TIO_ICE_RRC_CRB_ADDR_57_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_57, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_57, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_58, 0x20006ba0) /* established */
FIELD(TIO_ICE_RRC_CRB_58, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_58, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_58, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_58, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_58, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_58, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_58, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_58, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_58, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_58, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_58, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_58, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_58, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_58, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_58, 0x20006ba8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_58_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_58, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_58, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_59, 0x20006bb0) /* established */
FIELD(TIO_ICE_RRC_CRB_59, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_59, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_59, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_59, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_59, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_59, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_59, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_59, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_59, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_59, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_59, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_59, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_59, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_59, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_59, 0x20006bb8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_59_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_59, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_59, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_60, 0x20006bc0) /* established */
FIELD(TIO_ICE_RRC_CRB_60, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_60, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_60, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_60, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_60, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_60, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_60, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_60, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_60, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_60, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_60, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_60, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_60, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_60, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_60, 0x20006bc8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_60_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_60, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_60, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_61, 0x20006bd0) /* established */
FIELD(TIO_ICE_RRC_CRB_61, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_61, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_61, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_61, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_61, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_61, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_61, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_61, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_61, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_61, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_61, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_61, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_61, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_61, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_61, 0x20006bd8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_61_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_61, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_61, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_62, 0x20006be0) /* established */
FIELD(TIO_ICE_RRC_CRB_62, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_62, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_62, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_62, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_62, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_62, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_62, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_62, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_62, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_62, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_62, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_62, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_62, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_62, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_62, 0x20006be8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_62_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_62, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_62, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_RRC_CRB_63, 0x20006bf0) /* established */
FIELD(TIO_ICE_RRC_CRB_63, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_63, CRB_TCNT, 62, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_63, CRB_BKOFF, 60, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_63, CRB_PMID, 58, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_63, CRB_DS, 56, 2) /* established */
FIELD(TIO_ICE_RRC_CRB_63, CRB_DWDE, 48, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_63, CRB_TNUM, 40, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_63, CRB_ERROR, 39, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_63, CRB_STATE, 36, 3) /* established */
FIELD(TIO_ICE_RRC_CRB_63, CRB_TYPE, 28, 8) /* established */
FIELD(TIO_ICE_RRC_CRB_63, CRB_NCNT, 16, 12) /* established */
FIELD(TIO_ICE_RRC_CRB_63, CRB_BLK, 15, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_63, CRB_DOOMED, 14, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_63, CRB_ICNT, 0, 14) /* established */

REG64(TIO_ICE_RRC_CRB_ADDR_63, 0x20006bf8) /* established */
#define TIO_ICE_RRC_CRB_ADDR_63_RSVD 0x7fc0000000000000ull /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_63, CRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_RRC_CRB_ADDR_63, CRB_ADDR, 0, 54) /* established */

REG64(TIO_ICE_FRZ_ERROR_SUMMARY, 0x20008000) /* established */
#define TIO_ICE_FRZ_ERROR_SUMMARY_RSVD 0xffffffffffffe000ull /* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY, TT_INVAL_ERR, 12, 1) /* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY, CT_RSP_UNEXP_ERR, 11, 1) /* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY, CT_RSP_DATA_ERROR, 10, 1) /* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY, CT_LONG_PACKET, 9, 1) /* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY, CT_SHORT_PACKET, 8, 1) /* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY, PRB_OFLOW_ERROR, 7, 1) /* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY, PRB_TIMEOUT_ERROR, 6, 1) /* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY, XN_GFX_RSP_LONG_MSG, 5, 1) /* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY, XN_GFX_ADDR_ERROR, 4, 1) /* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY, XN_REQ_PERM_ERR, 3, 1) /* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY, XN_REQDATAERROR, 2, 1) /* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY, XN_REQ_LONG_MSG, 1, 1) /* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY, XN_REQ_SHORT_MSG, 0, 1) /* established */

REG64(TIO_ICE_FRZ_ERROR_SUMMARY_ALIAS, 0x20008008) /* established */
/* established */
#define TIO_ICE_FRZ_ERROR_SUMMARY_ALIAS_RSVD 0xffffffffffffe000ull
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY_ALIAS, TT_INVAL_ERR, 12, 1) /* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY_ALIAS, CT_RSP_UNEXP_ERR, 11, 1) /* established */
/* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY_ALIAS, CT_RSP_DATA_ERROR, 10, 1)
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY_ALIAS, CT_LONG_PACKET, 9, 1) /* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY_ALIAS, CT_SHORT_PACKET, 8, 1) /* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY_ALIAS, PRB_OFLOW_ERROR, 7, 1) /* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY_ALIAS, PRB_TIMEOUT_ERROR, 6, 1) /* established */
/* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY_ALIAS, XN_GFX_RSP_LONG_MSG, 5, 1)
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY_ALIAS, XN_GFX_ADDR_ERROR, 4, 1) /* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY_ALIAS, XN_REQ_PERM_ERR, 3, 1) /* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY_ALIAS, XN_REQDATAERROR, 2, 1) /* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY_ALIAS, XN_REQ_LONG_MSG, 1, 1) /* established */
FIELD(TIO_ICE_FRZ_ERROR_SUMMARY_ALIAS, XN_REQ_SHORT_MSG, 0, 1) /* established */

REG64(TIO_ICE_FRZ_FIRST_ERROR, 0x20008020) /* established */
#define TIO_ICE_FRZ_FIRST_ERROR_RSVD 0xffffffffffffe000ull /* established */
FIELD(TIO_ICE_FRZ_FIRST_ERROR, TT_INVAL_ERR, 12, 1) /* established */
FIELD(TIO_ICE_FRZ_FIRST_ERROR, CT_RSP_UNEXP_ERR, 11, 1) /* established */
FIELD(TIO_ICE_FRZ_FIRST_ERROR, CT_RSP_DATA_ERROR, 10, 1) /* established */
FIELD(TIO_ICE_FRZ_FIRST_ERROR, CT_LONG_PACKET, 9, 1) /* established */
FIELD(TIO_ICE_FRZ_FIRST_ERROR, CT_SHORT_PACKET, 8, 1) /* established */
FIELD(TIO_ICE_FRZ_FIRST_ERROR, PRB_OFLOW_ERROR, 7, 1) /* established */
FIELD(TIO_ICE_FRZ_FIRST_ERROR, PRB_TIMEOUT_ERROR, 6, 1) /* established */
FIELD(TIO_ICE_FRZ_FIRST_ERROR, XN_GFX_RSP_LONG_MSG, 5, 1) /* established */
FIELD(TIO_ICE_FRZ_FIRST_ERROR, XN_GFX_ADDR_ERROR, 4, 1) /* established */
FIELD(TIO_ICE_FRZ_FIRST_ERROR, XN_REQ_PERM_ERR, 3, 1) /* established */
FIELD(TIO_ICE_FRZ_FIRST_ERROR, XN_REQDATAERROR, 2, 1) /* established */
FIELD(TIO_ICE_FRZ_FIRST_ERROR, XN_REQ_LONG_MSG, 1, 1) /* established */
FIELD(TIO_ICE_FRZ_FIRST_ERROR, XN_REQ_SHORT_MSG, 0, 1) /* established */

REG64(TIO_ICE_FRZ_XN_ERROR_DETAIL_1A, 0x20008040) /* established */
/* established */
#define TIO_ICE_FRZ_XN_ERROR_DETAIL_1A_RSVD 0x600dfc0000000000ull
FIELD(TIO_ICE_FRZ_XN_ERROR_DETAIL_1A, VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_XN_ERROR_DETAIL_1A, ECHO, 52, 9) /* established */
FIELD(TIO_ICE_FRZ_XN_ERROR_DETAIL_1A, DATA_ERROR, 49, 1) /* established */
FIELD(TIO_ICE_FRZ_XN_ERROR_DETAIL_1A, DEST_CHIP_ID, 40, 2) /* established */
FIELD(TIO_ICE_FRZ_XN_ERROR_DETAIL_1A, SRC_CHIP_ID, 38, 2) /* established */
FIELD(TIO_ICE_FRZ_XN_ERROR_DETAIL_1A, SRC_NODE_ID, 24, 14) /* established */
FIELD(TIO_ICE_FRZ_XN_ERROR_DETAIL_1A, SUPPLEMENTAL, 8, 16) /* established */
FIELD(TIO_ICE_FRZ_XN_ERROR_DETAIL_1A, CW_WORD, 0, 8) /* established */

REG64(TIO_ICE_FRZ_XN_ERROR_DETAIL_2A, 0x20008048) /* established */
/* established */
#define TIO_ICE_FRZ_XN_ERROR_DETAIL_2A_RSVD 0xfff0000000000000ull
FIELD(TIO_ICE_FRZ_XN_ERROR_DETAIL_2A, ADDRESS, 3, 49) /* established */

REG64(TIO_ICE_FRZ_XN_ERROR_DETAIL_1B, 0x20008050) /* established */
/* established */
#define TIO_ICE_FRZ_XN_ERROR_DETAIL_1B_RSVD 0x600ffc0000000000ull
FIELD(TIO_ICE_FRZ_XN_ERROR_DETAIL_1B, VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_XN_ERROR_DETAIL_1B, ECHO, 52, 9) /* established */
FIELD(TIO_ICE_FRZ_XN_ERROR_DETAIL_1B, DEST_CHIP_ID, 40, 2) /* established */
FIELD(TIO_ICE_FRZ_XN_ERROR_DETAIL_1B, SRC_CHIP_ID, 38, 2) /* established */
FIELD(TIO_ICE_FRZ_XN_ERROR_DETAIL_1B, SRC_NODE_ID, 24, 14) /* established */
FIELD(TIO_ICE_FRZ_XN_ERROR_DETAIL_1B, SUPPLEMENTAL, 8, 16) /* established */
FIELD(TIO_ICE_FRZ_XN_ERROR_DETAIL_1B, CW_WORD, 0, 8) /* established */

REG64(TIO_ICE_FRZ_XN_ERROR_DETAIL_2B, 0x20008058) /* established */
/* established */
#define TIO_ICE_FRZ_XN_ERROR_DETAIL_2B_RSVD 0xfff0000000000000ull
FIELD(TIO_ICE_FRZ_XN_ERROR_DETAIL_2B, ADDRESS, 3, 49) /* established */

REG64(TIO_ICE_FRZ_CT_ERROR_DETAIL_1, 0x20008060) /* established */
/* established */
#define TIO_ICE_FRZ_CT_ERROR_DETAIL_1_RSVD 0x7ffcfff000000000ull
FIELD(TIO_ICE_FRZ_CT_ERROR_DETAIL_1, VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_CT_ERROR_DETAIL_1, DATA_ERROR, 49, 1) /* established */
FIELD(TIO_ICE_FRZ_CT_ERROR_DETAIL_1, HEADER_ERROR, 48, 1) /* established */
FIELD(TIO_ICE_FRZ_CT_ERROR_DETAIL_1, COMMAND_ERROR_BIT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_CT_ERROR_DETAIL_1, PIO_NOT_MEMORY, 34, 1) /* established */
/* established */
FIELD(TIO_ICE_FRZ_CT_ERROR_DETAIL_1, MEM_READ_PARAMETERS, 32, 2)
FIELD(TIO_ICE_FRZ_CT_ERROR_DETAIL_1, GRAPHICS_CREDITS, 24, 8) /* established */
/* established */
FIELD(TIO_ICE_FRZ_CT_ERROR_DETAIL_1, DBL_WRD_DATA_ENABLE, 16, 8)
FIELD(TIO_ICE_FRZ_CT_ERROR_DETAIL_1, TNUM, 8, 8) /* established */
FIELD(TIO_ICE_FRZ_CT_ERROR_DETAIL_1, DATA_SIZE, 6, 2) /* established */
FIELD(TIO_ICE_FRZ_CT_ERROR_DETAIL_1, SOURCE_ID, 4, 2) /* established */
FIELD(TIO_ICE_FRZ_CT_ERROR_DETAIL_1, PACKET_TYPE, 0, 4) /* established */

REG64(TIO_ICE_FRZ_DBG_MUX_SELECT, 0x200080f8) /* established */
#define TIO_ICE_FRZ_DBG_MUX_SELECT_RSVD 0x8888888888888888ull /* established */
FIELD(TIO_ICE_FRZ_DBG_MUX_SELECT, NIBBLE7_NIBBLE_SEL, 60, 3) /* established */
FIELD(TIO_ICE_FRZ_DBG_MUX_SELECT, NIBBLE7_PORT_SEL, 56, 3) /* established */
FIELD(TIO_ICE_FRZ_DBG_MUX_SELECT, NIBBLE6_NIBBLE_SEL, 52, 3) /* established */
FIELD(TIO_ICE_FRZ_DBG_MUX_SELECT, NIBBLE6_PORT_SEL, 48, 3) /* established */
FIELD(TIO_ICE_FRZ_DBG_MUX_SELECT, NIBBLE5_NIBBLE_SEL, 44, 3) /* established */
FIELD(TIO_ICE_FRZ_DBG_MUX_SELECT, NIBBLE5_PORT_SEL, 40, 3) /* established */
FIELD(TIO_ICE_FRZ_DBG_MUX_SELECT, NIBBLE4_NIBBLE_SEL, 36, 3) /* established */
FIELD(TIO_ICE_FRZ_DBG_MUX_SELECT, NIBBLE4_PORT_SEL, 32, 3) /* established */
FIELD(TIO_ICE_FRZ_DBG_MUX_SELECT, NIBBLE3_NIBBLE_SEL, 28, 3) /* established */
FIELD(TIO_ICE_FRZ_DBG_MUX_SELECT, NIBBLE3_PORT_SEL, 24, 3) /* established */
FIELD(TIO_ICE_FRZ_DBG_MUX_SELECT, NIBBLE2_NIBBLE_SEL, 20, 3) /* established */
FIELD(TIO_ICE_FRZ_DBG_MUX_SELECT, NIBBLE2_PORT_SEL, 16, 3) /* established */
FIELD(TIO_ICE_FRZ_DBG_MUX_SELECT, NIBBLE1_NIBBLE_SEL, 12, 3) /* established */
FIELD(TIO_ICE_FRZ_DBG_MUX_SELECT, NIBBLE1_PORT_SEL, 8, 3) /* established */
FIELD(TIO_ICE_FRZ_DBG_MUX_SELECT, NIBBLE0_NIBBLE_SEL, 4, 3) /* established */
FIELD(TIO_ICE_FRZ_DBG_MUX_SELECT, NIBBLE0_PORT_SEL, 0, 3) /* established */

REG64(TIO_ICE_FRZ_CFG, 0x20008100) /* established */
#define TIO_ICE_FRZ_CFG_RSVD 0xffffffffffc0c0eull /* established */
FIELD(TIO_ICE_FRZ_CFG, DISABLE_CONVEYOR, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_CFG, RSP_DATA_CREDIT_LIMIT, 12, 6) /* established */
FIELD(TIO_ICE_FRZ_CFG, REQ_CREDIT_LIMIT, 4, 6) /* established */
FIELD(TIO_ICE_FRZ_CFG, RIQ_BYPASS_DISABLE, 0, 1) /* established */

REG64(TIO_ICE_FRZ_RIQ_LAST_STAT, 0x20008108) /* established */
#define TIO_ICE_FRZ_RIQ_LAST_STAT_RSVD 0xffffc0fec0c0c0c0ull /* established */
FIELD(TIO_ICE_FRZ_RIQ_LAST_STAT, PIO_PRB_VAL2, 45, 1) /* established */
FIELD(TIO_ICE_FRZ_RIQ_LAST_STAT, IVACK_PRB, 40, 5) /* established */
FIELD(TIO_ICE_FRZ_RIQ_LAST_STAT, GFX_VAL, 32, 1) /* established */
FIELD(TIO_ICE_FRZ_RIQ_LAST_STAT, PIO_PRB_VAL1, 29, 1) /* established */
FIELD(TIO_ICE_FRZ_RIQ_LAST_STAT, PIO_PRB, 24, 5) /* established */
FIELD(TIO_ICE_FRZ_RIQ_LAST_STAT, PIO_NACK_PRB_VAL, 21, 1) /* established */
FIELD(TIO_ICE_FRZ_RIQ_LAST_STAT, PIO_NACK_PRB, 16, 5) /* established */
FIELD(TIO_ICE_FRZ_RIQ_LAST_STAT, RIQ_LPRA_WR_ADDRESS, 8, 6) /* established */
FIELD(TIO_ICE_FRZ_RIQ_LAST_STAT, RIQ_LPRA_RD_ADDRESS, 0, 6) /* established */

REG64(TIO_ICE_FRZ_LAST_CREDIT_STAT, 0x20008110) /* established */
#define TIO_ICE_FRZ_LAST_CREDIT_STAT_RSVD 0xffff0fc0ffc0fff8ull /* established */
FIELD(TIO_ICE_FRZ_LAST_CREDIT_STAT, GFX_CREDITS, 44, 4) /* established */
FIELD(TIO_ICE_FRZ_LAST_CREDIT_STAT, DATA_UCREDITS, 32, 6) /* established */
FIELD(TIO_ICE_FRZ_LAST_CREDIT_STAT, REQ_CREDITS, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_LAST_CREDIT_STAT, RESP_CREDITS, 0, 3) /* established */

REG64(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, 0x20008118) /* established */
/* established */
#define TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL_RSVD 0xffffffff00000000ull
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB31_TO, 31, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB30_TO, 30, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB29_TO, 29, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB28_TO, 28, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB27_TO, 27, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB26_TO, 26, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB25_TO, 25, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB24_TO, 24, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB23_TO, 23, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB22_TO, 22, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB21_TO, 21, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB20_TO, 20, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB19_TO, 19, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB18_TO, 18, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB17_TO, 17, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB16_TO, 16, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB15_TO, 15, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB14_TO, 14, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB13_TO, 13, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB12_TO, 12, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB11_TO, 11, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB10_TO, 10, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB9_TO, 9, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB8_TO, 8, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB7_TO, 7, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB6_TO, 6, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB5_TO, 5, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB4_TO, 4, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB3_TO, 3, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB2_TO, 2, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB1_TO, 1, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_TIMEOUT_DETAIL, PRB0_TO, 0, 1) /* established */

REG64(TIO_ICE_FRZ_DYN_CREDIT_STAT, 0x20008120) /* established */
#define TIO_ICE_FRZ_DYN_CREDIT_STAT_RSVD 0xffff0fc0ffc0fff8ull /* established */
FIELD(TIO_ICE_FRZ_DYN_CREDIT_STAT, GFX_CREDITS, 44, 4) /* established */
FIELD(TIO_ICE_FRZ_DYN_CREDIT_STAT, DATA_UCREDITS, 32, 6) /* established */
FIELD(TIO_ICE_FRZ_DYN_CREDIT_STAT, REQ_CREDITS, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_DYN_CREDIT_STAT, RESP_CREDITS, 0, 3) /* established */

REG64(TIO_ICE_FRZ_RIQ_STAT, 0x20008128) /* established */
#define TIO_ICE_FRZ_RIQ_STAT_RSVD 0xffffc0fec0c0c0c0ull /* established */
FIELD(TIO_ICE_FRZ_RIQ_STAT, PIO_PRB_VAL2, 45, 1) /* established */
FIELD(TIO_ICE_FRZ_RIQ_STAT, IVACK_PRB, 40, 5) /* established */
FIELD(TIO_ICE_FRZ_RIQ_STAT, GFX_VAL, 32, 1) /* established */
FIELD(TIO_ICE_FRZ_RIQ_STAT, PIO_PRB_VAL1, 29, 1) /* established */
FIELD(TIO_ICE_FRZ_RIQ_STAT, PIO_PRB, 24, 5) /* established */
FIELD(TIO_ICE_FRZ_RIQ_STAT, PIO_NACK_PRB_VAL, 21, 1) /* established */
FIELD(TIO_ICE_FRZ_RIQ_STAT, PIO_NACK_PRB, 16, 5) /* established */
FIELD(TIO_ICE_FRZ_RIQ_STAT, RIQ_LPRA_WR_ADDRESS, 8, 6) /* established */
FIELD(TIO_ICE_FRZ_RIQ_STAT, RIQ_LPRA_RD_ADDRESS, 0, 6) /* established */

REG64(TIO_ICE_FRZ_PRB_0, 0x20008200) /* established */
#define TIO_ICE_FRZ_PRB_0_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_0, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_0, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_0, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_0, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_0, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_0, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_0, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_0, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_0, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_0, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_1, 0x20008210) /* established */
#define TIO_ICE_FRZ_PRB_1_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_1, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_1, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_1, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_1, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_1, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_1, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_1, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_1, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_1, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_1, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_2, 0x20008220) /* established */
#define TIO_ICE_FRZ_PRB_2_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_2, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_2, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_2, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_2, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_2, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_2, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_2, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_2, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_2, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_2, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_3, 0x20008230) /* established */
#define TIO_ICE_FRZ_PRB_3_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_3, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_3, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_3, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_3, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_3, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_3, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_3, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_3, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_3, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_3, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_4, 0x20008240) /* established */
#define TIO_ICE_FRZ_PRB_4_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_4, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_4, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_4, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_4, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_4, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_4, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_4, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_4, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_4, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_4, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_5, 0x20008250) /* established */
#define TIO_ICE_FRZ_PRB_5_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_5, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_5, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_5, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_5, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_5, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_5, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_5, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_5, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_5, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_5, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_6, 0x20008260) /* established */
#define TIO_ICE_FRZ_PRB_6_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_6, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_6, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_6, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_6, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_6, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_6, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_6, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_6, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_6, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_6, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_7, 0x20008270) /* established */
#define TIO_ICE_FRZ_PRB_7_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_7, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_7, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_7, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_7, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_7, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_7, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_7, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_7, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_7, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_7, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_8, 0x20008280) /* established */
#define TIO_ICE_FRZ_PRB_8_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_8, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_8, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_8, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_8, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_8, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_8, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_8, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_8, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_8, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_8, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_9, 0x20008290) /* established */
#define TIO_ICE_FRZ_PRB_9_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_9, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_9, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_9, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_9, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_9, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_9, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_9, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_9, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_9, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_9, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_10, 0x200082a0) /* established */
#define TIO_ICE_FRZ_PRB_10_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_10, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_10, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_10, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_10, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_10, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_10, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_10, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_10, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_10, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_10, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_11, 0x200082b0) /* established */
#define TIO_ICE_FRZ_PRB_11_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_11, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_11, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_11, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_11, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_11, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_11, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_11, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_11, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_11, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_11, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_12, 0x200082c0) /* established */
#define TIO_ICE_FRZ_PRB_12_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_12, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_12, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_12, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_12, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_12, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_12, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_12, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_12, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_12, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_12, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_13, 0x200082d0) /* established */
#define TIO_ICE_FRZ_PRB_13_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_13, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_13, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_13, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_13, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_13, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_13, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_13, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_13, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_13, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_13, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_14, 0x200082e0) /* established */
#define TIO_ICE_FRZ_PRB_14_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_14, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_14, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_14, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_14, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_14, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_14, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_14, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_14, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_14, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_14, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_15, 0x200082f0) /* established */
#define TIO_ICE_FRZ_PRB_15_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_15, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_15, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_15, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_15, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_15, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_15, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_15, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_15, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_15, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_15, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_16, 0x20008300) /* established */
#define TIO_ICE_FRZ_PRB_16_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_16, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_16, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_16, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_16, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_16, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_16, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_16, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_16, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_16, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_16, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_17, 0x20008310) /* established */
#define TIO_ICE_FRZ_PRB_17_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_17, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_17, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_17, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_17, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_17, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_17, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_17, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_17, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_17, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_17, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_18, 0x20008320) /* established */
#define TIO_ICE_FRZ_PRB_18_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_18, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_18, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_18, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_18, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_18, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_18, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_18, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_18, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_18, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_18, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_19, 0x20008330) /* established */
#define TIO_ICE_FRZ_PRB_19_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_19, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_19, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_19, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_19, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_19, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_19, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_19, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_19, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_19, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_19, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_20, 0x20008340) /* established */
#define TIO_ICE_FRZ_PRB_20_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_20, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_20, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_20, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_20, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_20, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_20, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_20, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_20, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_20, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_20, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_21, 0x20008350) /* established */
#define TIO_ICE_FRZ_PRB_21_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_21, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_21, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_21, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_21, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_21, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_21, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_21, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_21, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_21, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_21, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_22, 0x20008360) /* established */
#define TIO_ICE_FRZ_PRB_22_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_22, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_22, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_22, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_22, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_22, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_22, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_22, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_22, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_22, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_22, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_23, 0x20008370) /* established */
#define TIO_ICE_FRZ_PRB_23_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_23, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_23, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_23, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_23, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_23, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_23, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_23, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_23, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_23, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_23, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_24, 0x20008380) /* established */
#define TIO_ICE_FRZ_PRB_24_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_24, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_24, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_24, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_24, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_24, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_24, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_24, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_24, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_24, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_24, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_25, 0x20008390) /* established */
#define TIO_ICE_FRZ_PRB_25_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_25, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_25, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_25, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_25, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_25, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_25, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_25, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_25, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_25, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_25, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_26, 0x200083a0) /* established */
#define TIO_ICE_FRZ_PRB_26_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_26, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_26, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_26, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_26, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_26, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_26, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_26, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_26, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_26, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_26, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_27, 0x200083b0) /* established */
#define TIO_ICE_FRZ_PRB_27_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_27, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_27, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_27, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_27, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_27, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_27, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_27, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_27, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_27, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_27, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_28, 0x200083c0) /* established */
#define TIO_ICE_FRZ_PRB_28_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_28, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_28, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_28, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_28, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_28, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_28, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_28, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_28, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_28, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_28, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_29, 0x200083d0) /* established */
#define TIO_ICE_FRZ_PRB_29_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_29, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_29, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_29, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_29, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_29, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_29, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_29, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_29, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_29, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_29, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_30, 0x200083e0) /* established */
#define TIO_ICE_FRZ_PRB_30_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_30, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_30, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_30, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_30, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_30, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_30, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_30, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_30, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_30, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_30, PRB_SID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_PRB_31, 0x200083f0) /* established */
#define TIO_ICE_FRZ_PRB_31_RSVD 0xfffffe000c00000ull /* established */
FIELD(TIO_ICE_FRZ_PRB_31, PRB_VALID, 63, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_31, PRB_DISABLE, 62, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_31, PRB_TO, 61, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_31, PRB_TO_CNT, 60, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_31, PRB_ERROR, 36, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_31, PRB_NACK_BELT, 35, 1) /* established */
FIELD(TIO_ICE_FRZ_PRB_31, PRB_SIZE, 33, 2) /* established */
FIELD(TIO_ICE_FRZ_PRB_31, PRB_ECHO, 24, 9) /* established */
FIELD(TIO_ICE_FRZ_PRB_31, PRB_TYPE, 16, 6) /* established */
FIELD(TIO_ICE_FRZ_PRB_31, PRB_SID, 0, 16) /* established */

REG64(TIO_ITTE, 0x20008800) /* established */
#define TIO_ITTE_COUNT 8
#define TIO_ITTE_STRIDE 0x8
#define TIO_ITTE_RESET 0x0ull /* inferred */
#define TIO_ITTE_RSVD 0xfffffffffffec000ull /* established */
FIELD(TIO_ITTE, VALID, 16, 1) /* established */
FIELD(TIO_ITTE, WIDGET, 12, 2) /* established */
FIELD(TIO_ITTE, OFFSET, 0, 8) /* established */

REG64(TIO_ICE_FRZ_GFX_BIG_WINDOW_0, 0x20008840) /* established */
#define TIO_ICE_FRZ_GFX_BIG_WINDOW_0_RSVD 0xfffffffffffecf00ull /* established */
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_0, GFX_BIG_WINDOW_EVAL_0, 16, 1)
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_0, GFX_BIG_WINDOW_INDEX_0, 12, 2)
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_0, GFX_BIG_WINDOW_OFFSET_0, 0, 8)

REG64(TIO_ICE_FRZ_GFX_BIG_WINDOW_1, 0x20008848) /* established */
#define TIO_ICE_FRZ_GFX_BIG_WINDOW_1_RSVD 0xfffffffffffecf00ull /* established */
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_1, GFX_BIG_WINDOW_EVAL_1, 16, 1)
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_1, GFX_BIG_WINDOW_INDEX_1, 12, 2)
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_1, GFX_BIG_WINDOW_OFFSET_1, 0, 8)

REG64(TIO_ICE_FRZ_GFX_BIG_WINDOW_2, 0x20008850) /* established */
#define TIO_ICE_FRZ_GFX_BIG_WINDOW_2_RSVD 0xfffffffffffecf00ull /* established */
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_2, GFX_BIG_WINDOW_EVAL_2, 16, 1)
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_2, GFX_BIG_WINDOW_INDEX_2, 12, 2)
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_2, GFX_BIG_WINDOW_OFFSET_2, 0, 8)

REG64(TIO_ICE_FRZ_GFX_BIG_WINDOW_3, 0x20008858) /* established */
#define TIO_ICE_FRZ_GFX_BIG_WINDOW_3_RSVD 0xfffffffffffecf00ull /* established */
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_3, GFX_BIG_WINDOW_EVAL_3, 16, 1)
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_3, GFX_BIG_WINDOW_INDEX_3, 12, 2)
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_3, GFX_BIG_WINDOW_OFFSET_3, 0, 8)

REG64(TIO_ICE_FRZ_GFX_BIG_WINDOW_4, 0x20008860) /* established */
#define TIO_ICE_FRZ_GFX_BIG_WINDOW_4_RSVD 0xfffffffffffecf00ull /* established */
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_4, GFX_BIG_WINDOW_EVAL_4, 16, 1)
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_4, GFX_BIG_WINDOW_INDEX_4, 12, 2)
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_4, GFX_BIG_WINDOW_OFFSET_4, 0, 8)

REG64(TIO_ICE_FRZ_GFX_BIG_WINDOW_5, 0x20008868) /* established */
#define TIO_ICE_FRZ_GFX_BIG_WINDOW_5_RSVD 0xfffffffffffecf00ull /* established */
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_5, GFX_BIG_WINDOW_EVAL_5, 16, 1)
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_5, GFX_BIG_WINDOW_INDEX_5, 12, 2)
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_5, GFX_BIG_WINDOW_OFFSET_5, 0, 8)

REG64(TIO_ICE_FRZ_GFX_BIG_WINDOW_6, 0x20008870) /* established */
#define TIO_ICE_FRZ_GFX_BIG_WINDOW_6_RSVD 0xfffffffffffecf00ull /* established */
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_6, GFX_BIG_WINDOW_EVAL_6, 16, 1)
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_6, GFX_BIG_WINDOW_INDEX_6, 12, 2)
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_6, GFX_BIG_WINDOW_OFFSET_6, 0, 8)

REG64(TIO_ICE_FRZ_GFX_BIG_WINDOW_7, 0x20008878) /* established */
#define TIO_ICE_FRZ_GFX_BIG_WINDOW_7_RSVD 0xfffffffffffecf00ull /* established */
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_7, GFX_BIG_WINDOW_EVAL_7, 16, 1)
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_7, GFX_BIG_WINDOW_INDEX_7, 12, 2)
/* established */
FIELD(TIO_ICE_FRZ_GFX_BIG_WINDOW_7, GFX_BIG_WINDOW_OFFSET_7, 0, 8)

REG64(TIO_ICE_FRZ_CPU_PERM0, 0x20008880) /* established */
FIELD(TIO_ICE_FRZ_CPU_PERM0, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_ICE_FRZ_CPU_PERM1, 0x20008888) /* established */
FIELD(TIO_ICE_FRZ_CPU_PERM1, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_ICE_FRZ_CPU_PERM2, 0x20008890) /* established */
FIELD(TIO_ICE_FRZ_CPU_PERM2, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_ICE_FRZ_CPU_PERM3, 0x20008898) /* established */
FIELD(TIO_ICE_FRZ_CPU_PERM3, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_ICE_FRZ_EXT_IO_PERM0, 0x200088a0) /* established */
FIELD(TIO_ICE_FRZ_EXT_IO_PERM0, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_ICE_FRZ_EXT_IO_PERM1, 0x200088a8) /* established */
FIELD(TIO_ICE_FRZ_EXT_IO_PERM1, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_ICE_FRZ_EXT_IO_PERM2, 0x200088b0) /* established */
FIELD(TIO_ICE_FRZ_EXT_IO_PERM2, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_ICE_FRZ_EXT_IO_PERM3, 0x200088b8) /* established */
FIELD(TIO_ICE_FRZ_EXT_IO_PERM3, ACCESS_BITS, 0, 64) /* established */

REG64(TIO_ICE_FRZ_CHIPLET_ID_CONFIG, 0x200088c0) /* established */
/* established */
#define TIO_ICE_FRZ_CHIPLET_ID_CONFIG_RSVD 0xfffffffffffff0f0ull
FIELD(TIO_ICE_FRZ_CHIPLET_ID_CONFIG, EXT_IO_ID, 8, 4) /* established */
FIELD(TIO_ICE_FRZ_CHIPLET_ID_CONFIG, CPU_ID, 0, 4) /* established */

REG64(TIO_ICE_FRZ_GRC_SIR_0, 0x20009000) /* established */
#define TIO_ICE_FRZ_GRC_SIR_0_RSVD 0xfffffffffc000000ull /* established */
FIELD(TIO_ICE_FRZ_GRC_SIR_0, VALID, 25, 1) /* established */
FIELD(TIO_ICE_FRZ_GRC_SIR_0, ECHO, 16, 9) /* established */
FIELD(TIO_ICE_FRZ_GRC_SIR_0, SOURCE_ID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_GRC_SIR_1, 0x20009008) /* established */
#define TIO_ICE_FRZ_GRC_SIR_1_RSVD 0xfffffffffc000000ull /* established */
FIELD(TIO_ICE_FRZ_GRC_SIR_1, VALID, 25, 1) /* established */
FIELD(TIO_ICE_FRZ_GRC_SIR_1, ECHO, 16, 9) /* established */
FIELD(TIO_ICE_FRZ_GRC_SIR_1, SOURCE_ID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_GRC_SIR_2, 0x20009010) /* established */
#define TIO_ICE_FRZ_GRC_SIR_2_RSVD 0xfffffffffc000000ull /* established */
FIELD(TIO_ICE_FRZ_GRC_SIR_2, VALID, 25, 1) /* established */
FIELD(TIO_ICE_FRZ_GRC_SIR_2, ECHO, 16, 9) /* established */
FIELD(TIO_ICE_FRZ_GRC_SIR_2, SOURCE_ID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_GRC_SIR_3, 0x20009018) /* established */
#define TIO_ICE_FRZ_GRC_SIR_3_RSVD 0xfffffffffc000000ull /* established */
FIELD(TIO_ICE_FRZ_GRC_SIR_3, VALID, 25, 1) /* established */
FIELD(TIO_ICE_FRZ_GRC_SIR_3, ECHO, 16, 9) /* established */
FIELD(TIO_ICE_FRZ_GRC_SIR_3, SOURCE_ID, 0, 16) /* established */

REG64(TIO_ICE_FRZ_GRC_GFX_RSP_0, 0x20009020) /* established */
#define TIO_ICE_FRZ_GRC_GFX_RSP_0_RSVD 0xfffffffffffff800ull /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_0, RSP_ERROR, 10, 1) /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_0, CREDITS, 2, 8) /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_0, WID, 0, 2) /* established */

REG64(TIO_ICE_FRZ_GRC_GFX_RSP_1, 0x20009028) /* established */
#define TIO_ICE_FRZ_GRC_GFX_RSP_1_RSVD 0xfffffffffffff800ull /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_1, RSP_ERROR, 10, 1) /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_1, CREDITS, 2, 8) /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_1, WID, 0, 2) /* established */

REG64(TIO_ICE_FRZ_GRC_GFX_RSP_2, 0x20009030) /* established */
#define TIO_ICE_FRZ_GRC_GFX_RSP_2_RSVD 0xfffffffffffff800ull /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_2, RSP_ERROR, 10, 1) /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_2, CREDITS, 2, 8) /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_2, WID, 0, 2) /* established */

REG64(TIO_ICE_FRZ_GRC_GFX_RSP_3, 0x20009038) /* established */
#define TIO_ICE_FRZ_GRC_GFX_RSP_3_RSVD 0xfffffffffffff800ull /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_3, RSP_ERROR, 10, 1) /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_3, CREDITS, 2, 8) /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_3, WID, 0, 2) /* established */

REG64(TIO_ICE_FRZ_GRC_GFX_RSP_4, 0x20009040) /* established */
#define TIO_ICE_FRZ_GRC_GFX_RSP_4_RSVD 0xfffffffffffff800ull /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_4, RSP_ERROR, 10, 1) /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_4, CREDITS, 2, 8) /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_4, WID, 0, 2) /* established */

REG64(TIO_ICE_FRZ_GRC_GFX_RSP_5, 0x20009048) /* established */
#define TIO_ICE_FRZ_GRC_GFX_RSP_5_RSVD 0xfffffffffffff800ull /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_5, RSP_ERROR, 10, 1) /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_5, CREDITS, 2, 8) /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_5, WID, 0, 2) /* established */

REG64(TIO_ICE_FRZ_GRC_GFX_RSP_6, 0x20009050) /* established */
#define TIO_ICE_FRZ_GRC_GFX_RSP_6_RSVD 0xfffffffffffff800ull /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_6, RSP_ERROR, 10, 1) /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_6, CREDITS, 2, 8) /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_6, WID, 0, 2) /* established */

REG64(TIO_ICE_FRZ_GRC_GFX_RSP_7, 0x20009058) /* established */
#define TIO_ICE_FRZ_GRC_GFX_RSP_7_RSVD 0xfffffffffffff800ull /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_7, RSP_ERROR, 10, 1) /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_7, CREDITS, 2, 8) /* established */
FIELD(TIO_ICE_FRZ_GRC_GFX_RSP_7, WID, 0, 2) /* established */

REG64(TIO_ICE_FRZ_GRC_CREDIT, 0x20009060) /* established */
#define TIO_ICE_FRZ_GRC_CREDIT_RSVD 0xfffffffffffff000ull /* established */
FIELD(TIO_ICE_FRZ_GRC_CREDIT, LIMIT_CNTR, 8, 4) /* established */
FIELD(TIO_ICE_FRZ_GRC_CREDIT, PMI_CREDIT_CNTR, 4, 4) /* established */
FIELD(TIO_ICE_FRZ_GRC_CREDIT, PMI_IN_USE_CNTR, 0, 4) /* established */

REG64(TIO_ICE_PMI_RX_ERROR_SUMMARY, 0x2000a000) /* established */
#define TIO_ICE_PMI_RX_ERROR_SUMMARY_RSVD 0xfffffffffffffff0ull /* established */
FIELD(TIO_ICE_PMI_RX_ERROR_SUMMARY, RSP_HDR_ERR, 3, 1) /* established */
FIELD(TIO_ICE_PMI_RX_ERROR_SUMMARY, REQ_HDR_ERR, 2, 1) /* established */
FIELD(TIO_ICE_PMI_RX_ERROR_SUMMARY, RSP_INVAL_TYPE, 1, 1) /* established */
FIELD(TIO_ICE_PMI_RX_ERROR_SUMMARY, REQ_INVAL_TYPE, 0, 1) /* established */

REG64(TIO_ICE_PMI_RX_ERROR_SUMMARY_ALIAS, 0x2000a008) /* established */
/* established */
#define TIO_ICE_PMI_RX_ERROR_SUMMARY_ALIAS_RSVD 0xfffffffffffffff0ull
FIELD(TIO_ICE_PMI_RX_ERROR_SUMMARY_ALIAS, RSP_HDR_ERR, 3, 1) /* established */
FIELD(TIO_ICE_PMI_RX_ERROR_SUMMARY_ALIAS, REQ_HDR_ERR, 2, 1) /* established */
FIELD(TIO_ICE_PMI_RX_ERROR_SUMMARY_ALIAS, RSP_INVAL_TYPE, 1, 1) /* established */
FIELD(TIO_ICE_PMI_RX_ERROR_SUMMARY_ALIAS, REQ_INVAL_TYPE, 0, 1) /* established */

REG64(TIO_ICE_PMI_RX_FIRST_ERROR, 0x2000a020) /* established */
#define TIO_ICE_PMI_RX_FIRST_ERROR_RSVD 0xfffffffffffffff0ull /* established */
FIELD(TIO_ICE_PMI_RX_FIRST_ERROR, RSP_INVAL_TYPE, 3, 1) /* established */
FIELD(TIO_ICE_PMI_RX_FIRST_ERROR, RSP_HDR_ERR, 2, 1) /* established */
FIELD(TIO_ICE_PMI_RX_FIRST_ERROR, REQ_INVAL_TYPE, 1, 1) /* established */
FIELD(TIO_ICE_PMI_RX_FIRST_ERROR, REQ_HDR_ERR, 0, 1) /* established */

REG64(TIO_ICE_PMI_RX_CT_ERROR_DETAIL_1, 0x2000a060) /* established */
/* established */
#define TIO_ICE_PMI_RX_CT_ERROR_DETAIL_1_RSVD 0x7ffefff000000000ull
FIELD(TIO_ICE_PMI_RX_CT_ERROR_DETAIL_1, ERR_VALID, 63, 1) /* established */
FIELD(TIO_ICE_PMI_RX_CT_ERROR_DETAIL_1, HDR_ERR, 48, 1) /* established */
FIELD(TIO_ICE_PMI_RX_CT_ERROR_DETAIL_1, CW_ERR, 35, 1) /* established */
FIELD(TIO_ICE_PMI_RX_CT_ERROR_DETAIL_1, PIO_OP, 34, 1) /* established */
FIELD(TIO_ICE_PMI_RX_CT_ERROR_DETAIL_1, MEM_RD_PARAM, 32, 2) /* established */
FIELD(TIO_ICE_PMI_RX_CT_ERROR_DETAIL_1, GFX_CRED, 24, 8) /* established */
FIELD(TIO_ICE_PMI_RX_CT_ERROR_DETAIL_1, DW_DATA_EN, 16, 8) /* established */
FIELD(TIO_ICE_PMI_RX_CT_ERROR_DETAIL_1, TNUM, 8, 8) /* established */
FIELD(TIO_ICE_PMI_RX_CT_ERROR_DETAIL_1, DATA_SZ, 6, 2) /* established */
FIELD(TIO_ICE_PMI_RX_CT_ERROR_DETAIL_1, SRC_ID, 4, 2) /* established */
FIELD(TIO_ICE_PMI_RX_CT_ERROR_DETAIL_1, PKT_TYPE, 0, 4) /* established */

REG64(TIO_ICE_PMI_RX_CT_ERROR_DETAIL_2, 0x2000a068) /* established */
/* established */
#define TIO_ICE_PMI_RX_CT_ERROR_DETAIL_2_RSVD 0xff00000000000000ull
FIELD(TIO_ICE_PMI_RX_CT_ERROR_DETAIL_2, PKT_ADDR, 3, 53) /* established */

REG64(TIO_ICE_PMI_RX_CT_DATA0_CMP, 0x2000a0c0) /* established */
FIELD(TIO_ICE_PMI_RX_CT_DATA0_CMP, CT_DATA0_CMP, 0, 64) /* established */

REG64(TIO_ICE_PMI_RX_CT_DATA1_CMP, 0x2000a0c8) /* established */
FIELD(TIO_ICE_PMI_RX_CT_DATA1_CMP, CT_DATA1_CMP, 0, 64) /* established */

REG64(TIO_ICE_PMI_RX_CT_DATA0_EN, 0x2000a0d0) /* established */
FIELD(TIO_ICE_PMI_RX_CT_DATA0_EN, CT_DATA0_EN, 0, 64) /* established */

REG64(TIO_ICE_PMI_RX_CT_DATA1_EN, 0x2000a0d8) /* established */
FIELD(TIO_ICE_PMI_RX_CT_DATA1_EN, CT_DATA1_EN, 0, 64) /* established */

REG64(TIO_ICE_PMI_RX_DBG_MUX_SELECT, 0x2000a0f8) /* established */
/* established */
#define TIO_ICE_PMI_RX_DBG_MUX_SELECT_RSVD 0x8888888888888888ull
FIELD(TIO_ICE_PMI_RX_DBG_MUX_SELECT, DEBUG_NIB_SEL_7, 60, 3) /* established */
FIELD(TIO_ICE_PMI_RX_DBG_MUX_SELECT, DEBUG_DATA7_SEL, 56, 3) /* established */
FIELD(TIO_ICE_PMI_RX_DBG_MUX_SELECT, DEBUG_NIB_SEL_6, 52, 3) /* established */
FIELD(TIO_ICE_PMI_RX_DBG_MUX_SELECT, DEBUG_DATA6_SEL, 48, 3) /* established */
FIELD(TIO_ICE_PMI_RX_DBG_MUX_SELECT, DEBUG_NIB_SEL_5, 44, 3) /* established */
FIELD(TIO_ICE_PMI_RX_DBG_MUX_SELECT, DEBUG_DATA5_SEL, 40, 3) /* established */
FIELD(TIO_ICE_PMI_RX_DBG_MUX_SELECT, DEBUG_NIB_SEL_4, 36, 3) /* established */
FIELD(TIO_ICE_PMI_RX_DBG_MUX_SELECT, DEBUG_DATA4_SEL, 32, 3) /* established */
FIELD(TIO_ICE_PMI_RX_DBG_MUX_SELECT, DEBUG_NIB_SEL_3, 28, 3) /* established */
FIELD(TIO_ICE_PMI_RX_DBG_MUX_SELECT, DEBUG_DATA3_SEL, 24, 3) /* established */
FIELD(TIO_ICE_PMI_RX_DBG_MUX_SELECT, DEBUG_NIB_SEL_2, 20, 3) /* established */
FIELD(TIO_ICE_PMI_RX_DBG_MUX_SELECT, DEBUG_DATA2_SEL, 16, 3) /* established */
FIELD(TIO_ICE_PMI_RX_DBG_MUX_SELECT, DEBUG_NIB_SEL_1, 12, 3) /* established */
FIELD(TIO_ICE_PMI_RX_DBG_MUX_SELECT, DEBUG_DATA1_SEL, 8, 3) /* established */
FIELD(TIO_ICE_PMI_RX_DBG_MUX_SELECT, DEBUG_NIB_SEL_0, 4, 3) /* established */
FIELD(TIO_ICE_PMI_RX_DBG_MUX_SELECT, DEBUG_DATA0_SEL, 0, 3) /* established */

REG64(TIO_ICE_PMI_RX_REQ_BUF_CFG, 0x2000a100) /* established */
#define TIO_ICE_PMI_RX_REQ_BUF_CFG_RSVD 0xfffffffffffff0eull /* established */
FIELD(TIO_ICE_PMI_RX_REQ_BUF_CFG, SCRATCH, 60, 4) /* established */
FIELD(TIO_ICE_PMI_RX_REQ_BUF_CFG, REQ_CREDIT_LIM, 4, 4) /* established */
FIELD(TIO_ICE_PMI_RX_REQ_BUF_CFG, REQ_BYPASS_DISABLE, 0, 1) /* established */

REG64(TIO_ICE_PMI_RX_REQ_DYN_CREDIT_STAT, 0x2000a108) /* established */
/* established */
#define TIO_ICE_PMI_RX_REQ_DYN_CREDIT_STAT_RSVD 0xffffffffc0808800ull
FIELD(TIO_ICE_PMI_RX_REQ_DYN_CREDIT_STAT, WRC_CREDITS, 24, 6) /* established */
FIELD(TIO_ICE_PMI_RX_REQ_DYN_CREDIT_STAT, RRC_CREDITS, 16, 7) /* established */
FIELD(TIO_ICE_PMI_RX_REQ_DYN_CREDIT_STAT, REQ_RD_ADDR, 12, 3) /* established */
FIELD(TIO_ICE_PMI_RX_REQ_DYN_CREDIT_STAT, REQ_WR_ADDR, 8, 3) /* established */
FIELD(TIO_ICE_PMI_RX_REQ_DYN_CREDIT_STAT, REQ_BUF_SPACE, 4, 4) /* established */
FIELD(TIO_ICE_PMI_RX_REQ_DYN_CREDIT_STAT, REQ_CREDITS, 0, 4) /* established */

REG64(TIO_ICE_PMI_RX_REQ_LAST_CREDIT_STAT, 0x2000a110) /* established */
/* established */
#define TIO_ICE_PMI_RX_REQ_LAST_CREDIT_STAT_RSVD 0xffffffffc0808800ull
FIELD(TIO_ICE_PMI_RX_REQ_LAST_CREDIT_STAT, WRC_CREDITS, 24, 6) /* established */
FIELD(TIO_ICE_PMI_RX_REQ_LAST_CREDIT_STAT, RRC_CREDITS, 16, 7) /* established */
FIELD(TIO_ICE_PMI_RX_REQ_LAST_CREDIT_STAT, REQ_RD_ADDR, 12, 3) /* established */
FIELD(TIO_ICE_PMI_RX_REQ_LAST_CREDIT_STAT, REQ_WR_ADDR, 8, 3) /* established */
FIELD(TIO_ICE_PMI_RX_REQ_LAST_CREDIT_STAT, REQ_BUF_SPACE, 4, 4) /* established */
FIELD(TIO_ICE_PMI_RX_REQ_LAST_CREDIT_STAT, REQ_CREDITS, 0, 4) /* established */

REG64(TIO_ICE_PMI_RX_RSP_BUF_CFG, 0x2000a118) /* established */
#define TIO_ICE_PMI_RX_RSP_BUF_CFG_RSVD 0xffffffffffffff0eull /* established */
FIELD(TIO_ICE_PMI_RX_RSP_BUF_CFG, RSP_CREDIT_LIM, 4, 4) /* established */
FIELD(TIO_ICE_PMI_RX_RSP_BUF_CFG, RSP_BYPASS_DISABLE, 0, 1) /* established */

REG64(TIO_ICE_PMI_RX_RSP_DYN_CREDIT_STAT, 0x2000a120) /* established */
/* established */
#define TIO_ICE_PMI_RX_RSP_DYN_CREDIT_STAT_RSVD 0xffffffffe0c08800ull
FIELD(TIO_ICE_PMI_RX_RSP_DYN_CREDIT_STAT, GFX_CREDITS, 24, 5) /* established */
FIELD(TIO_ICE_PMI_RX_RSP_DYN_CREDIT_STAT, PIO_CREDITS, 16, 6) /* established */
FIELD(TIO_ICE_PMI_RX_RSP_DYN_CREDIT_STAT, RSP_RD_ADDR, 12, 3) /* established */
FIELD(TIO_ICE_PMI_RX_RSP_DYN_CREDIT_STAT, RSP_WR_ADDR, 8, 3) /* established */
FIELD(TIO_ICE_PMI_RX_RSP_DYN_CREDIT_STAT, RSP_BUF_SPACE, 4, 4) /* established */
FIELD(TIO_ICE_PMI_RX_RSP_DYN_CREDIT_STAT, RSP_CREDITS, 0, 4) /* established */

REG64(TIO_ICE_PMI_RX_RSP_LAST_CREDIT_STAT, 0x2000a128) /* established */
/* established */
#define TIO_ICE_PMI_RX_RSP_LAST_CREDIT_STAT_RSVD 0xffffffffe0c08800ull
FIELD(TIO_ICE_PMI_RX_RSP_LAST_CREDIT_STAT, GFX_CREDITS, 24, 5) /* established */
FIELD(TIO_ICE_PMI_RX_RSP_LAST_CREDIT_STAT, PIO_CREDITS, 16, 6) /* established */
FIELD(TIO_ICE_PMI_RX_RSP_LAST_CREDIT_STAT, RSP_RD_ADDR, 12, 3) /* established */
FIELD(TIO_ICE_PMI_RX_RSP_LAST_CREDIT_STAT, RSP_WR_ADDR, 8, 3) /* established */
FIELD(TIO_ICE_PMI_RX_RSP_LAST_CREDIT_STAT, RSP_BUF_SPACE, 4, 4) /* established */
FIELD(TIO_ICE_PMI_RX_RSP_LAST_CREDIT_STAT, RSP_CREDITS, 0, 4) /* established */

REG64(TIO_ICE_PMI_TX_ERROR_SUMMARY, 0x2000b000) /* established */
#define TIO_ICE_PMI_TX_ERROR_SUMMARY_RSVD 0xfffffffffff00000ull /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY, CB3_B_TO, 19, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY, CB3_A_TO, 18, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY, CB2_B_TO, 17, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY, CB2_A_TO, 16, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY, CB1_B_TO, 15, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY, CB1_A_TO, 14, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY, CB0_B_TO, 13, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY, CB0_A_TO, 12, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY, CB3_CO, 11, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY, CB3_NBO, 10, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY, CB3_NAO, 9, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY, CB2_CO, 8, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY, CB2_NBO, 7, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY, CB2_NAO, 6, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY, CB1_CO, 5, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY, CB1_NBO, 4, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY, CB1_NAO, 3, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY, CB0_CO, 2, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY, CB0_NBO, 1, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY, CB0_NAO, 0, 1) /* established */

REG64(TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS, 0x2000b008) /* established */
/* established */
#define TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS_RSVD 0xfffffffffff00000ull
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS, CB3_B_TO, 19, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS, CB3_A_TO, 18, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS, CB2_B_TO, 17, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS, CB2_A_TO, 16, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS, CB1_B_TO, 15, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS, CB1_A_TO, 14, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS, CB0_B_TO, 13, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS, CB0_A_TO, 12, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS, CB3_CO, 11, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS, CB3_NBO, 10, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS, CB3_NAO, 9, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS, CB2_CO, 8, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS, CB2_NBO, 7, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS, CB2_NAO, 6, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS, CB1_CO, 5, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS, CB1_NBO, 4, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS, CB1_NAO, 3, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS, CB0_CO, 2, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS, CB0_NBO, 1, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_SUMMARY_ALIAS, CB0_NAO, 0, 1) /* established */

REG64(TIO_ICE_PMI_TX_ERROR_OVERFLOW, 0x2000b010) /* established */
/* established */
#define TIO_ICE_PMI_TX_ERROR_OVERFLOW_RSVD 0xfffffffffff00000ull
FIELD(TIO_ICE_PMI_TX_ERROR_OVERFLOW, CB3_B_TO, 19, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OVERFLOW, CB3_A_TO, 18, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OVERFLOW, CB2_B_TO, 17, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OVERFLOW, CB2_A_TO, 16, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OVERFLOW, CB1_B_TO, 15, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OVERFLOW, CB1_A_TO, 14, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OVERFLOW, CB0_B_TO, 13, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OVERFLOW, CB0_A_TO, 12, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OVERFLOW, CB3_CO, 11, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OVERFLOW, CB3_NBO, 10, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OVERFLOW, CB3_NAO, 9, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OVERFLOW, CB2_CO, 8, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OVERFLOW, CB2_NBO, 7, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OVERFLOW, CB2_NAO, 6, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OVERFLOW, CB1_CO, 5, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OVERFLOW, CB1_NBO, 4, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OVERFLOW, CB1_NAO, 3, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OVERFLOW, CB0_CO, 2, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OVERFLOW, CB0_NBO, 1, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OVERFLOW, CB0_NAO, 0, 1) /* established */

REG64(TIO_ICE_PMI_TX_ERROR_OF_ALIAS, 0x2000b018) /* established */
/* established */
#define TIO_ICE_PMI_TX_ERROR_OF_ALIAS_RSVD 0xfffffffffff00000ull
FIELD(TIO_ICE_PMI_TX_ERROR_OF_ALIAS, CB3_B_TO, 19, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OF_ALIAS, CB3_A_TO, 18, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OF_ALIAS, CB2_B_TO, 17, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OF_ALIAS, CB2_A_TO, 16, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OF_ALIAS, CB1_B_TO, 15, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OF_ALIAS, CB1_A_TO, 14, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OF_ALIAS, CB0_B_TO, 13, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OF_ALIAS, CB0_A_TO, 12, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OF_ALIAS, CB3_CO, 11, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OF_ALIAS, CB3_NBO, 10, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OF_ALIAS, CB3_NAO, 9, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OF_ALIAS, CB2_CO, 8, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OF_ALIAS, CB2_NBO, 7, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OF_ALIAS, CB2_NAO, 6, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OF_ALIAS, CB1_CO, 5, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OF_ALIAS, CB1_NBO, 4, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OF_ALIAS, CB1_NAO, 3, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OF_ALIAS, CB0_CO, 2, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OF_ALIAS, CB0_NBO, 1, 1) /* established */
FIELD(TIO_ICE_PMI_TX_ERROR_OF_ALIAS, CB0_NAO, 0, 1) /* established */

REG64(TIO_ICE_PMI_TX_FIRST_ERROR, 0x2000b020) /* established */
#define TIO_ICE_PMI_TX_FIRST_ERROR_RSVD 0xfffffffffff00000ull /* established */
FIELD(TIO_ICE_PMI_TX_FIRST_ERROR, CB3_B_TO, 19, 1) /* established */
FIELD(TIO_ICE_PMI_TX_FIRST_ERROR, CB3_A_TO, 18, 1) /* established */
FIELD(TIO_ICE_PMI_TX_FIRST_ERROR, CB2_B_TO, 17, 1) /* established */
FIELD(TIO_ICE_PMI_TX_FIRST_ERROR, CB2_A_TO, 16, 1) /* established */
FIELD(TIO_ICE_PMI_TX_FIRST_ERROR, CB1_B_TO, 15, 1) /* established */
FIELD(TIO_ICE_PMI_TX_FIRST_ERROR, CB1_A_TO, 14, 1) /* established */
FIELD(TIO_ICE_PMI_TX_FIRST_ERROR, CB0_B_TO, 13, 1) /* established */
FIELD(TIO_ICE_PMI_TX_FIRST_ERROR, CB0_A_TO, 12, 1) /* established */
FIELD(TIO_ICE_PMI_TX_FIRST_ERROR, CB3_CO, 11, 1) /* established */
FIELD(TIO_ICE_PMI_TX_FIRST_ERROR, CB3_NBO, 10, 1) /* established */
FIELD(TIO_ICE_PMI_TX_FIRST_ERROR, CB3_NAO, 9, 1) /* established */
FIELD(TIO_ICE_PMI_TX_FIRST_ERROR, CB2_CO, 8, 1) /* established */
FIELD(TIO_ICE_PMI_TX_FIRST_ERROR, CB2_NBO, 7, 1) /* established */
FIELD(TIO_ICE_PMI_TX_FIRST_ERROR, CB2_NAO, 6, 1) /* established */
FIELD(TIO_ICE_PMI_TX_FIRST_ERROR, CB1_CO, 5, 1) /* established */
FIELD(TIO_ICE_PMI_TX_FIRST_ERROR, CB1_NBO, 4, 1) /* established */
FIELD(TIO_ICE_PMI_TX_FIRST_ERROR, CB1_NAO, 3, 1) /* established */
FIELD(TIO_ICE_PMI_TX_FIRST_ERROR, CB0_CO, 2, 1) /* established */
FIELD(TIO_ICE_PMI_TX_FIRST_ERROR, CB0_NBO, 1, 1) /* established */
FIELD(TIO_ICE_PMI_TX_FIRST_ERROR, CB0_NAO, 0, 1) /* established */

REG64(TIO_ICE_PMI_TX_CFG, 0x2000b100) /* established */
#define TIO_ICE_PMI_TX_CFG_RSVD 0xffffffffffffff0ull /* established */
FIELD(TIO_ICE_PMI_TX_CFG, SCRATCH, 60, 4) /* established */
FIELD(TIO_ICE_PMI_TX_CFG, CORELET3_RESET, 3, 1) /* established */
FIELD(TIO_ICE_PMI_TX_CFG, CORELET2_RESET, 2, 1) /* established */
FIELD(TIO_ICE_PMI_TX_CFG, CORELET1_RESET, 1, 1) /* established */
FIELD(TIO_ICE_PMI_TX_CFG, CORELET0_RESET, 0, 1) /* established */

REG64(TIO_ICE_PMI_TX_LAST_CRED_STAT, 0x2000b108) /* established */
/* established */
#define TIO_ICE_PMI_TX_LAST_CRED_STAT_RSVD 0xffffffffffff0000ull
FIELD(TIO_ICE_PMI_TX_LAST_CRED_STAT, CB3_CREDITS, 12, 4) /* established */
FIELD(TIO_ICE_PMI_TX_LAST_CRED_STAT, CB2_CREDITS, 8, 4) /* established */
FIELD(TIO_ICE_PMI_TX_LAST_CRED_STAT, CB1_CREDITS, 4, 4) /* established */
FIELD(TIO_ICE_PMI_TX_LAST_CRED_STAT, CB0_CREDITS, 0, 4) /* established */

REG64(TIO_ICE_PMI_TX_FORCE_ECC_ERR, 0x2000b110) /* established */
#define TIO_ICE_PMI_TX_FORCE_ECC_ERR_RSVD 0xf000000000000000ull /* established */
FIELD(TIO_ICE_PMI_TX_FORCE_ECC_ERR, ERR2_OFFSET, 44, 16) /* established */
FIELD(TIO_ICE_PMI_TX_FORCE_ECC_ERR, ERR2_GRP, 40, 4) /* established */
FIELD(TIO_ICE_PMI_TX_FORCE_ECC_ERR, ERR1_OFFSET, 24, 16) /* established */
FIELD(TIO_ICE_PMI_TX_FORCE_ECC_ERR, ERR1_GRP, 20, 4) /* established */
FIELD(TIO_ICE_PMI_TX_FORCE_ECC_ERR, ERR0_OFFSET, 4, 16) /* established */
FIELD(TIO_ICE_PMI_TX_FORCE_ECC_ERR, ERR0_GRP, 0, 4) /* established */

REG64(TIO_ICE_PMI_TX_NACK_CFG_CB0, 0x2000b800) /* established */
#define TIO_ICE_PMI_TX_NACK_CFG_CB0_RSVD 0xf8000000f8000000ull /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB0, NACKA_DECR, 58, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB0, NACKA_INCR, 57, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB0, NACKA_LD, 56, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB0, NACKA_CNT, 32, 24) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB0, NACKB_DECR, 26, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB0, NACKB_INCR, 25, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB0, NACKB_LD, 24, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB0, NACKB_CNT, 0, 24) /* established */

REG64(TIO_ICE_PMI_TX_NACK_STAT_CB0, 0x2000b808) /* established */
#define TIO_ICE_PMI_TX_NACK_STAT_CB0_RSVD 0xff000000ff000000ull /* established */
FIELD(TIO_ICE_PMI_TX_NACK_STAT_CB0, NACKA_CNT, 32, 24) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_STAT_CB0, NACKB_CNT, 0, 24) /* established */

REG64(TIO_ICE_PMI_TX_CREDIT_CFG_CB0, 0x2000b810) /* established */
/* established */
#define TIO_ICE_PMI_TX_CREDIT_CFG_CB0_RSVD 0xfffffff8fffe0fe0ull
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB0, STATE_LD, 34, 1) /* established */
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB0, STATE, 32, 2) /* established */
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB0, MAX_CREDIT_CNT_LD, 16, 1) /* established */
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB0, MAX_CREDIT_CNT, 12, 4) /* established */
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB0, CREDIT_LD, 4, 1) /* established */
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB0, CREDIT_CNT, 0, 4) /* established */

REG64(TIO_ICE_PMI_TX_DYN_CREDIT_STAT_CB0, 0x2000b818) /* established */
/* established */
#define TIO_ICE_PMI_TX_DYN_CREDIT_STAT_CB0_RSVD 0xfffffffcfffffff0ull
FIELD(TIO_ICE_PMI_TX_DYN_CREDIT_STAT_CB0, STATE, 32, 2) /* established */
FIELD(TIO_ICE_PMI_TX_DYN_CREDIT_STAT_CB0, CREDIT_CNT, 0, 4) /* established */

REG64(TIO_ICE_PMI_TX_NACK_CFG_CB1, 0x2000ba00) /* established */
#define TIO_ICE_PMI_TX_NACK_CFG_CB1_RSVD 0xf8000000f8000000ull /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB1, NACKA_DECR, 58, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB1, NACKA_INCR, 57, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB1, NACKA_LD, 56, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB1, NACKA_CNT, 32, 24) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB1, NACKB_DECR, 26, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB1, NACKB_INCR, 25, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB1, NACKB_LD, 24, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB1, NACKB_CNT, 0, 24) /* established */

REG64(TIO_ICE_PMI_TX_NACK_STAT_CB1, 0x2000ba08) /* established */
#define TIO_ICE_PMI_TX_NACK_STAT_CB1_RSVD 0xff000000ff000000ull /* established */
FIELD(TIO_ICE_PMI_TX_NACK_STAT_CB1, NACKA_CNT, 32, 24) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_STAT_CB1, NACKB_CNT, 0, 24) /* established */

REG64(TIO_ICE_PMI_TX_CREDIT_CFG_CB1, 0x2000ba10) /* established */
/* established */
#define TIO_ICE_PMI_TX_CREDIT_CFG_CB1_RSVD 0xfffffff8fffe0fe0ull
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB1, STATE_LD, 34, 1) /* established */
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB1, STATE, 32, 2) /* established */
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB1, MAX_CREDIT_CNT_LD, 16, 1) /* established */
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB1, MAX_CREDIT_CNT, 12, 4) /* established */
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB1, CREDIT_LD, 4, 1) /* established */
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB1, CREDIT_CNT, 0, 4) /* established */

REG64(TIO_ICE_PMI_TX_DYN_CREDIT_STAT_CB1, 0x2000ba18) /* established */
/* established */
#define TIO_ICE_PMI_TX_DYN_CREDIT_STAT_CB1_RSVD 0xfffffffcfffffff0ull
FIELD(TIO_ICE_PMI_TX_DYN_CREDIT_STAT_CB1, STATE, 32, 2) /* established */
FIELD(TIO_ICE_PMI_TX_DYN_CREDIT_STAT_CB1, CREDIT_CNT, 0, 4) /* established */

REG64(TIO_ICE_PMI_TX_NACK_CFG_CB2, 0x2000bc00) /* established */
#define TIO_ICE_PMI_TX_NACK_CFG_CB2_RSVD 0xf8000000f8000000ull /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB2, NACKA_DECR, 58, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB2, NACKA_INCR, 57, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB2, NACKA_LD, 56, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB2, NACKA_CNT, 32, 24) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB2, NACKB_DECR, 26, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB2, NACKB_INCR, 25, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB2, NACKB_LD, 24, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB2, NACKB_CNT, 0, 24) /* established */

REG64(TIO_ICE_PMI_TX_NACK_STAT_CB2, 0x2000bc08) /* established */
#define TIO_ICE_PMI_TX_NACK_STAT_CB2_RSVD 0xff000000ff000000ull /* established */
FIELD(TIO_ICE_PMI_TX_NACK_STAT_CB2, NACKA_CNT, 32, 24) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_STAT_CB2, NACKB_CNT, 0, 24) /* established */

REG64(TIO_ICE_PMI_TX_CREDIT_CFG_CB2, 0x2000bc10) /* established */
/* established */
#define TIO_ICE_PMI_TX_CREDIT_CFG_CB2_RSVD 0xfffffff8fffe0fe0ull
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB2, STATE_LD, 34, 1) /* established */
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB2, STATE, 32, 2) /* established */
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB2, MAX_CREDIT_CNT_LD, 16, 1) /* established */
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB2, MAX_CREDIT_CNT, 12, 4) /* established */
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB2, CREDIT_LD, 4, 1) /* established */
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB2, CREDIT_CNT, 0, 4) /* established */

REG64(TIO_ICE_PMI_TX_DYN_CREDIT_STAT_CB2, 0x2000bc18) /* established */
/* established */
#define TIO_ICE_PMI_TX_DYN_CREDIT_STAT_CB2_RSVD 0xfffffffcfffffff0ull
FIELD(TIO_ICE_PMI_TX_DYN_CREDIT_STAT_CB2, STATE, 32, 2) /* established */
FIELD(TIO_ICE_PMI_TX_DYN_CREDIT_STAT_CB2, CREDIT_CNT, 0, 4) /* established */

REG64(TIO_ICE_PMI_TX_NACK_CFG_CB3, 0x2000be00) /* established */
#define TIO_ICE_PMI_TX_NACK_CFG_CB3_RSVD 0xf8000000f8000000ull /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB3, NACKA_DECR, 58, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB3, NACKA_INCR, 57, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB3, NACKA_LD, 56, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB3, NACKA_CNT, 32, 24) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB3, NACKB_DECR, 26, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB3, NACKB_INCR, 25, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB3, NACKB_LD, 24, 1) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_CFG_CB3, NACKB_CNT, 0, 24) /* established */

REG64(TIO_ICE_PMI_TX_NACK_STAT_CB3, 0x2000be08) /* established */
#define TIO_ICE_PMI_TX_NACK_STAT_CB3_RSVD 0xff000000ff000000ull /* established */
FIELD(TIO_ICE_PMI_TX_NACK_STAT_CB3, NACKA_CNT, 32, 24) /* established */
FIELD(TIO_ICE_PMI_TX_NACK_STAT_CB3, NACKB_CNT, 0, 24) /* established */

REG64(TIO_ICE_PMI_TX_CREDIT_CFG_CB3, 0x2000be10) /* established */
/* established */
#define TIO_ICE_PMI_TX_CREDIT_CFG_CB3_RSVD 0xfffffff8fffe0fe0ull
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB3, STATE_LD, 34, 1) /* established */
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB3, STATE, 32, 2) /* established */
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB3, MAX_CREDIT_CNT_LD, 16, 1) /* established */
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB3, MAX_CREDIT_CNT, 12, 4) /* established */
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB3, CREDIT_LD, 4, 1) /* established */
FIELD(TIO_ICE_PMI_TX_CREDIT_CFG_CB3, CREDIT_CNT, 0, 4) /* established */

REG64(TIO_ICE_PMI_TX_DYN_CREDIT_STAT_CB3, 0x2000be18) /* established */
/* established */
#define TIO_ICE_PMI_TX_DYN_CREDIT_STAT_CB3_RSVD 0xfffffffcfffffff0ull
FIELD(TIO_ICE_PMI_TX_DYN_CREDIT_STAT_CB3, STATE, 32, 2) /* established */
FIELD(TIO_ICE_PMI_TX_DYN_CREDIT_STAT_CB3, CREDIT_COUNT, 0, 4) /* established */

REG64(TIO_ICE_CMA_ERROR_SUMMARY, 0x2000e000) /* established */
#define TIO_ICE_CMA_ERROR_SUMMARY_RSVD 0xffffffff00fff000ull /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY, TAIL_TO3, 31, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY, TAIL_TO2, 30, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY, TAIL_TO1, 29, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY, TAIL_TO0, 28, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY, RSP_MBE3, 27, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY, REQ_MBE3, 26, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY, RSP_SBE3, 25, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY, REQ_SBE3, 24, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY, CONCURRENT_DV3, 11, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY, CONCURRENT_DV2, 10, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY, CONCURRENT_DV1, 9, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY, CONCURRENT_DV0, 8, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY, RSP_BUF_OFLOW3, 7, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY, REQ_BUF_OFLOW3, 6, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY, RSP_BUF_OFLOW2, 5, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY, REQ_BUF_OFLOW2, 4, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY, RSP_BUF_OFLOW1, 3, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY, REQ_BUF_OFLOW1, 2, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY, RSP_BUF_OFLOW0, 1, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY, REQ_BUF_OFLOW0, 0, 1) /* established */

REG64(TIO_ICE_CMA_ERROR_SUMMARY_ALIAS, 0x2000e008) /* established */
/* established */
#define TIO_ICE_CMA_ERROR_SUMMARY_ALIAS_RSVD 0xffffffff00fff000ull
FIELD(TIO_ICE_CMA_ERROR_SUMMARY_ALIAS, TAIL_TO3, 31, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY_ALIAS, TAIL_TO2, 30, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY_ALIAS, TAIL_TO1, 29, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY_ALIAS, TAIL_TO0, 28, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY_ALIAS, RSP_MBE3, 27, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY_ALIAS, REQ_MBE3, 26, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY_ALIAS, RSP_SBE3, 25, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY_ALIAS, REQ_SBE3, 24, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY_ALIAS, CONCURRENT_DV3, 11, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY_ALIAS, CONCURRENT_DV2, 10, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY_ALIAS, CONCURRENT_DV1, 9, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY_ALIAS, CONCURRENT_DV0, 8, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY_ALIAS, RSP_BUF_OFLOW3, 7, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY_ALIAS, REQ_BUF_OFLOW3, 6, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY_ALIAS, RSP_BUF_OFLOW2, 5, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY_ALIAS, REQ_BUF_OFLOW2, 4, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY_ALIAS, RSP_BUF_OFLOW1, 3, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY_ALIAS, REQ_BUF_OFLOW1, 2, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY_ALIAS, RSP_BUF_OFLOW0, 1, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_SUMMARY_ALIAS, REQ_BUF_OFLOW0, 0, 1) /* established */

REG64(TIO_ICE_CMA_ERROR_OVERFLOW, 0x2000e010) /* established */
#define TIO_ICE_CMA_ERROR_OVERFLOW_RSVD 0xffffffff00fff000ull /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW, TAIL_TO3, 31, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW, TAIL_TO2, 30, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW, TAIL_TO1, 29, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW, TAIL_TO0, 28, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW, RSP_MBE3, 27, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW, REQ_MBE3, 26, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW, RSP_SBE3, 25, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW, REQ_SBE3, 24, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW, CONCURRENT_DV3, 11, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW, CONCURRENT_DV2, 10, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW, CONCURRENT_DV1, 9, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW, CONCURRENT_DV0, 8, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW, RSP_BUF_OFLOW3, 7, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW, REQ_BUF_OFLOW3, 6, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW, RSP_BUF_OFLOW2, 5, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW, REQ_BUF_OFLOW2, 4, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW, RSP_BUF_OFLOW1, 3, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW, REQ_BUF_OFLOW1, 2, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW, RSP_BUF_OFLOW0, 1, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW, REQ_BUF_OFLOW0, 0, 1) /* established */

REG64(TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS, 0x2000e018) /* established */
/* established */
#define TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS_RSVD 0xffffffff00fff000ull
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS, TAIL_TO3, 31, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS, TAIL_TO2, 30, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS, TAIL_TO1, 29, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS, TAIL_TO0, 28, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS, RSP_MBE3, 27, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS, REQ_MBE3, 26, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS, RSP_SBE3, 25, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS, REQ_SBE3, 24, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS, CONCURRENT_DV3, 11, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS, CONCURRENT_DV2, 10, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS, CONCURRENT_DV1, 9, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS, CONCURRENT_DV0, 8, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS, RSP_BUF_OFLOW3, 7, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS, REQ_BUF_OFLOW3, 6, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS, RSP_BUF_OFLOW2, 5, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS, REQ_BUF_OFLOW2, 4, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS, RSP_BUF_OFLOW1, 3, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS, REQ_BUF_OFLOW1, 2, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS, RSP_BUF_OFLOW0, 1, 1) /* established */
FIELD(TIO_ICE_CMA_ERROR_OVERFLOW_ALIAS, REQ_BUF_OFLOW0, 0, 1) /* established */

REG64(TIO_ICE_CMA_FIRST_ERROR, 0x2000e020) /* established */
#define TIO_ICE_CMA_FIRST_ERROR_RSVD 0xffffffff00fff000ull /* established */
FIELD(TIO_ICE_CMA_FIRST_ERROR, TAIL_TO3, 31, 1) /* established */
FIELD(TIO_ICE_CMA_FIRST_ERROR, TAIL_TO2, 30, 1) /* established */
FIELD(TIO_ICE_CMA_FIRST_ERROR, TAIL_TO1, 29, 1) /* established */
FIELD(TIO_ICE_CMA_FIRST_ERROR, TAIL_TO0, 28, 1) /* established */
FIELD(TIO_ICE_CMA_FIRST_ERROR, RSP_MBE3, 27, 1) /* established */
FIELD(TIO_ICE_CMA_FIRST_ERROR, REQ_MBE3, 26, 1) /* established */
FIELD(TIO_ICE_CMA_FIRST_ERROR, RSP_SBE3, 25, 1) /* established */
FIELD(TIO_ICE_CMA_FIRST_ERROR, REQ_SBE3, 24, 1) /* established */
FIELD(TIO_ICE_CMA_FIRST_ERROR, CONCURRENT_DV3, 11, 1) /* established */
FIELD(TIO_ICE_CMA_FIRST_ERROR, CONCURRENT_DV2, 10, 1) /* established */
FIELD(TIO_ICE_CMA_FIRST_ERROR, CONCURRENT_DV1, 9, 1) /* established */
FIELD(TIO_ICE_CMA_FIRST_ERROR, CONCURRENT_DV0, 8, 1) /* established */
FIELD(TIO_ICE_CMA_FIRST_ERROR, RSP_BUF_OFLOW3, 7, 1) /* established */
FIELD(TIO_ICE_CMA_FIRST_ERROR, REQ_BUF_OFLOW3, 6, 1) /* established */
FIELD(TIO_ICE_CMA_FIRST_ERROR, RSP_BUF_OFLOW2, 5, 1) /* established */
FIELD(TIO_ICE_CMA_FIRST_ERROR, REQ_BUF_OFLOW2, 4, 1) /* established */
FIELD(TIO_ICE_CMA_FIRST_ERROR, RSP_BUF_OFLOW1, 3, 1) /* established */
FIELD(TIO_ICE_CMA_FIRST_ERROR, REQ_BUF_OFLOW1, 2, 1) /* established */
FIELD(TIO_ICE_CMA_FIRST_ERROR, RSP_BUF_OFLOW0, 1, 1) /* established */
FIELD(TIO_ICE_CMA_FIRST_ERROR, REQ_BUF_OFLOW0, 0, 1) /* established */

REG64(TIO_ICE_CMA_DBG_MUX_SELECT, 0x2000e0f8) /* established */
#define TIO_ICE_CMA_DBG_MUX_SELECT_RSVD 0x8888888888888888ull /* established */
FIELD(TIO_ICE_CMA_DBG_MUX_SELECT, NIBBLE7_NIBBLE_SEL, 60, 3) /* established */
FIELD(TIO_ICE_CMA_DBG_MUX_SELECT, NIBBLE7_PORT_SEL, 56, 3) /* established */
FIELD(TIO_ICE_CMA_DBG_MUX_SELECT, NIBBLE6_NIBBLE_SEL, 52, 3) /* established */
FIELD(TIO_ICE_CMA_DBG_MUX_SELECT, NIBBLE6_PORT_SEL, 48, 3) /* established */
FIELD(TIO_ICE_CMA_DBG_MUX_SELECT, NIBBLE5_NIBBLE_SEL, 44, 3) /* established */
FIELD(TIO_ICE_CMA_DBG_MUX_SELECT, NIBBLE5_PORT_SEL, 40, 3) /* established */
FIELD(TIO_ICE_CMA_DBG_MUX_SELECT, NIBBLE4_NIBBLE_SEL, 36, 3) /* established */
FIELD(TIO_ICE_CMA_DBG_MUX_SELECT, NIBBLE4_PORT_SEL, 32, 3) /* established */
FIELD(TIO_ICE_CMA_DBG_MUX_SELECT, NIBBLE3_NIBBLE_SEL, 28, 3) /* established */
FIELD(TIO_ICE_CMA_DBG_MUX_SELECT, NIBBLE3_PORT_SEL, 24, 3) /* established */
FIELD(TIO_ICE_CMA_DBG_MUX_SELECT, NIBBLE2_NIBBLE_SEL, 20, 3) /* established */
FIELD(TIO_ICE_CMA_DBG_MUX_SELECT, NIBBLE2_PORT_SEL, 16, 3) /* established */
FIELD(TIO_ICE_CMA_DBG_MUX_SELECT, NIBBLE1_NIBBLE_SEL, 12, 3) /* established */
FIELD(TIO_ICE_CMA_DBG_MUX_SELECT, NIBBLE1_PORT_SEL, 8, 3) /* established */
FIELD(TIO_ICE_CMA_DBG_MUX_SELECT, NIBBLE0_NIBBLE_SEL, 4, 3) /* established */
FIELD(TIO_ICE_CMA_DBG_MUX_SELECT, NIBBLE0_PORT_SEL, 0, 3) /* established */

REG64(TIO_ICE_CMA_CFG, 0x2000e100) /* established */
#define TIO_ICE_CMA_CFG_RSVD 0xffffffffff00cc00ull /* established */
FIELD(TIO_ICE_CMA_CFG, FORCE_CREDIT, 16, 8) /* established */
FIELD(TIO_ICE_CMA_CFG, ECC_DISABLE, 13, 1) /* established */
FIELD(TIO_ICE_CMA_CFG, BYPASS_DISABLE, 12, 1) /* established */
FIELD(TIO_ICE_CMA_CFG, EXT_CREDIT_LIMIT, 4, 6) /* established */
FIELD(TIO_ICE_CMA_CFG, INT_CREDIT_LIMIT, 0, 4) /* established */

REG64(TIO_ICE_CMA_TIMEOUT_CFG, 0x2000e108) /* established */
#define TIO_ICE_CMA_TIMEOUT_CFG_RSVD 0xffffffffffffff00ull /* established */
FIELD(TIO_ICE_CMA_TIMEOUT_CFG, TIMEOUT_LIMIT, 0, 8) /* established */

REG64(TIO_ICE_CMA_READ_CFG, 0x2000e110) /* established */
#define TIO_ICE_CMA_READ_CFG_RSVD 0xffff0000fff0fc00ull /* established */
FIELD(TIO_ICE_CMA_READ_CFG, SENSITIVITY_PERIOD, 32, 16) /* established */
FIELD(TIO_ICE_CMA_READ_CFG, READ_SENSITIVITY, 16, 4) /* established */
FIELD(TIO_ICE_CMA_READ_CFG, READ_PERIOD, 0, 10) /* established */

REG64(TIO_ICE_CMA_WRITE_CFG, 0x2000e118) /* established */
#define TIO_ICE_CMA_WRITE_CFG_RSVD 0xfffffffffffffc00ull /* established */
FIELD(TIO_ICE_CMA_WRITE_CFG, WRITE_PERIOD, 0, 10) /* established */

REG64(TIO_ICE_CMA_PORT_CFG_0, 0x2000e120) /* established */
#define TIO_ICE_CMA_PORT_CFG_0_RSVD 0xffffffffffffc0c0ull /* established */
FIELD(TIO_ICE_CMA_PORT_CFG_0, WRITE_LIMIT, 8, 6) /* established */
FIELD(TIO_ICE_CMA_PORT_CFG_0, READ_LIMIT, 0, 6) /* established */

REG64(TIO_ICE_CMA_PORT_CFG_1, 0x2000e128) /* established */
#define TIO_ICE_CMA_PORT_CFG_1_RSVD 0xffffffffffffc0c0ull /* established */
FIELD(TIO_ICE_CMA_PORT_CFG_1, WRITE_LIMIT, 8, 6) /* established */
FIELD(TIO_ICE_CMA_PORT_CFG_1, READ_LIMIT, 0, 6) /* established */

REG64(TIO_ICE_CMA_PORT_CFG_2, 0x2000e130) /* established */
#define TIO_ICE_CMA_PORT_CFG_2_RSVD 0xffffffffffffc0c0ull /* established */
FIELD(TIO_ICE_CMA_PORT_CFG_2, WRITE_LIMIT, 8, 6) /* established */
FIELD(TIO_ICE_CMA_PORT_CFG_2, READ_LIMIT, 0, 6) /* established */

REG64(TIO_ICE_CMA_PORT_CFG_3, 0x2000e138) /* established */
#define TIO_ICE_CMA_PORT_CFG_3_RSVD 0xffffffffffffc0c0ull /* established */
FIELD(TIO_ICE_CMA_PORT_CFG_3, WRITE_LIMIT, 8, 6) /* established */
FIELD(TIO_ICE_CMA_PORT_CFG_3, READ_LIMIT, 0, 6) /* established */

REG64(TIO_ICE_CMA_CORELET_DBG_MUX_SELECT, 0x2000e140) /* established */
/* established */
#define TIO_ICE_CMA_CORELET_DBG_MUX_SELECT_RSVD 0xfffffffc88888888ull
FIELD(TIO_ICE_CMA_CORELET_DBG_MUX_SELECT, CLOCK_SEL, 32, 2) /* established */
/* established */
FIELD(TIO_ICE_CMA_CORELET_DBG_MUX_SELECT, NIBBLE7_PORT_SEL, 28, 3)
/* established */
FIELD(TIO_ICE_CMA_CORELET_DBG_MUX_SELECT, NIBBLE6_PORT_SEL, 24, 3)
/* established */
FIELD(TIO_ICE_CMA_CORELET_DBG_MUX_SELECT, NIBBLE5_PORT_SEL, 20, 3)
/* established */
FIELD(TIO_ICE_CMA_CORELET_DBG_MUX_SELECT, NIBBLE4_PORT_SEL, 16, 3)
/* established */
FIELD(TIO_ICE_CMA_CORELET_DBG_MUX_SELECT, NIBBLE3_PORT_SEL, 12, 3)
/* established */
FIELD(TIO_ICE_CMA_CORELET_DBG_MUX_SELECT, NIBBLE2_PORT_SEL, 8, 3)
/* established */
FIELD(TIO_ICE_CMA_CORELET_DBG_MUX_SELECT, NIBBLE1_PORT_SEL, 4, 3)
/* established */
FIELD(TIO_ICE_CMA_CORELET_DBG_MUX_SELECT, NIBBLE0_PORT_SEL, 0, 3)

REG64(TIO_ICE_CMA_SYNDROME, 0x2000e148) /* established */
#define TIO_ICE_CMA_SYNDROME_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_ICE_CMA_SYNDROME, RSP_SYN_UPPER, 24, 8) /* established */
FIELD(TIO_ICE_CMA_SYNDROME, RSP_SYN_LOWER, 16, 8) /* established */
FIELD(TIO_ICE_CMA_SYNDROME, REQ_SYN_UPPER, 8, 8) /* established */
FIELD(TIO_ICE_CMA_SYNDROME, REQ_SYN_LOWER, 0, 8) /* established */

REG64(TIO_ICE_CMA_CL0_DYN_CREDIT_STAT, 0x2000e150) /* established */
/* established */
#define TIO_ICE_CMA_CL0_DYN_CREDIT_STAT_RSVD 0xfffffffff0f0f0f0ull
FIELD(TIO_ICE_CMA_CL0_DYN_CREDIT_STAT, RSP_SENT, 24, 4) /* established */
FIELD(TIO_ICE_CMA_CL0_DYN_CREDIT_STAT, RSP_USED, 16, 4) /* established */
FIELD(TIO_ICE_CMA_CL0_DYN_CREDIT_STAT, REQ_SENT, 8, 4) /* established */
FIELD(TIO_ICE_CMA_CL0_DYN_CREDIT_STAT, REQ_USED, 0, 4) /* established */

REG64(TIO_ICE_CMA_CL1_DYN_CREDIT_STAT, 0x2000e158) /* established */
/* established */
#define TIO_ICE_CMA_CL1_DYN_CREDIT_STAT_RSVD 0xfffffffff0f0f0f0ull
FIELD(TIO_ICE_CMA_CL1_DYN_CREDIT_STAT, RSP_SENT, 24, 4) /* established */
FIELD(TIO_ICE_CMA_CL1_DYN_CREDIT_STAT, RSP_USED, 16, 4) /* established */
FIELD(TIO_ICE_CMA_CL1_DYN_CREDIT_STAT, REQ_SENT, 8, 4) /* established */
FIELD(TIO_ICE_CMA_CL1_DYN_CREDIT_STAT, REQ_USED, 0, 4) /* established */

REG64(TIO_ICE_CMA_CL2_DYN_CREDIT_STAT, 0x2000e160) /* established */
/* established */
#define TIO_ICE_CMA_CL2_DYN_CREDIT_STAT_RSVD 0xfffffffff0f0f0f0ull
FIELD(TIO_ICE_CMA_CL2_DYN_CREDIT_STAT, RSP_SENT, 24, 4) /* established */
FIELD(TIO_ICE_CMA_CL2_DYN_CREDIT_STAT, RSP_USED, 16, 4) /* established */
FIELD(TIO_ICE_CMA_CL2_DYN_CREDIT_STAT, REQ_SENT, 8, 4) /* established */
FIELD(TIO_ICE_CMA_CL2_DYN_CREDIT_STAT, REQ_USED, 0, 4) /* established */

REG64(TIO_ICE_CMA_CL3_DYN_CREDIT_STAT, 0x2000e168) /* established */
/* established */
#define TIO_ICE_CMA_CL3_DYN_CREDIT_STAT_RSVD 0xffffffffc0c0c0c0ull
FIELD(TIO_ICE_CMA_CL3_DYN_CREDIT_STAT, RSP_SENT, 24, 6) /* established */
FIELD(TIO_ICE_CMA_CL3_DYN_CREDIT_STAT, RSP_USED, 16, 6) /* established */
FIELD(TIO_ICE_CMA_CL3_DYN_CREDIT_STAT, REQ_SENT, 8, 6) /* established */
FIELD(TIO_ICE_CMA_CL3_DYN_CREDIT_STAT, REQ_USED, 0, 6) /* established */

REG64(TIO_ICE_CMA_CL0_LAST_CREDIT_STAT, 0x2000e170) /* established */
/* established */
#define TIO_ICE_CMA_CL0_LAST_CREDIT_STAT_RSVD 0xfffffffff0f0f0f0ull
FIELD(TIO_ICE_CMA_CL0_LAST_CREDIT_STAT, RSP_SENT, 24, 4) /* established */
FIELD(TIO_ICE_CMA_CL0_LAST_CREDIT_STAT, RSP_USED, 16, 4) /* established */
FIELD(TIO_ICE_CMA_CL0_LAST_CREDIT_STAT, REQ_SENT, 8, 4) /* established */
FIELD(TIO_ICE_CMA_CL0_LAST_CREDIT_STAT, REQ_USED, 0, 4) /* established */

REG64(TIO_ICE_CMA_CL1_LAST_CREDIT_STAT, 0x2000e178) /* established */
/* established */
#define TIO_ICE_CMA_CL1_LAST_CREDIT_STAT_RSVD 0xfffffffff0f0f0f0ull
FIELD(TIO_ICE_CMA_CL1_LAST_CREDIT_STAT, RSP_SENT, 24, 4) /* established */
FIELD(TIO_ICE_CMA_CL1_LAST_CREDIT_STAT, RSP_USED, 16, 4) /* established */
FIELD(TIO_ICE_CMA_CL1_LAST_CREDIT_STAT, REQ_SENT, 8, 4) /* established */
FIELD(TIO_ICE_CMA_CL1_LAST_CREDIT_STAT, REQ_USED, 0, 4) /* established */

REG64(TIO_ICE_CMA_CL2_LAST_CREDIT_STAT, 0x2000e180) /* established */
/* established */
#define TIO_ICE_CMA_CL2_LAST_CREDIT_STAT_RSVD 0xfffffffff0f0f0f0ull
FIELD(TIO_ICE_CMA_CL2_LAST_CREDIT_STAT, RSP_SENT, 24, 4) /* established */
FIELD(TIO_ICE_CMA_CL2_LAST_CREDIT_STAT, RSP_USED, 16, 4) /* established */
FIELD(TIO_ICE_CMA_CL2_LAST_CREDIT_STAT, REQ_SENT, 8, 4) /* established */
FIELD(TIO_ICE_CMA_CL2_LAST_CREDIT_STAT, REQ_USED, 0, 4) /* established */

REG64(TIO_ICE_CMA_CL3_LAST_CREDIT_STAT, 0x2000e188) /* established */
/* established */
#define TIO_ICE_CMA_CL3_LAST_CREDIT_STAT_RSVD 0xffffffffc0c0c0c0ull
FIELD(TIO_ICE_CMA_CL3_LAST_CREDIT_STAT, RSP_SENT, 24, 6) /* established */
FIELD(TIO_ICE_CMA_CL3_LAST_CREDIT_STAT, RSP_USED, 16, 6) /* established */
FIELD(TIO_ICE_CMA_CL3_LAST_CREDIT_STAT, REQ_SENT, 8, 6) /* established */
FIELD(TIO_ICE_CMA_CL3_LAST_CREDIT_STAT, REQ_USED, 0, 6) /* established */

REG64(TIO_ICE_CMA_PMI_DYN_CREDIT_STAT, 0x2000e190) /* established */
/* established */
#define TIO_ICE_CMA_PMI_DYN_CREDIT_STAT_RSVD 0xffffffffffffff00ull
FIELD(TIO_ICE_CMA_PMI_DYN_CREDIT_STAT, RSP_CREDIT, 4, 4) /* established */
FIELD(TIO_ICE_CMA_PMI_DYN_CREDIT_STAT, REQ_CREDIT, 0, 4) /* established */

REG64(TIO_ICE_CMA_PMI_LAST_CREDIT_STAT, 0x2000e198) /* established */
/* established */
#define TIO_ICE_CMA_PMI_LAST_CREDIT_STAT_RSVD 0xffffffffffffff00ull
FIELD(TIO_ICE_CMA_PMI_LAST_CREDIT_STAT, RSP_CREDIT, 4, 4) /* established */
FIELD(TIO_ICE_CMA_PMI_LAST_CREDIT_STAT, REQ_CREDIT, 0, 4) /* established */

REG64(TIO_NI0_LLP_STAT, 0x40000000) /* established */
#define TIO_NI0_LLP_STAT_RSVD 0xfffffffffffffff0ull /* established */
FIELD(TIO_NI0_LLP_STAT, LINK_RESET_STATE, 0, 4) /* established */

REG64(TIO_NI0_LLP_RESET, 0x40000008) /* established */
#define TIO_NI0_LLP_RESET_RSVD 0xfffffffffffffffcull /* established */
FIELD(TIO_NI0_LLP_RESET, WARM, 1, 1) /* established */
FIELD(TIO_NI0_LLP_RESET, LINK, 0, 1) /* established */

REG64(TIO_NI_LLP_RESET_EN, 0x40000010) /* established */
#define TIO_NI_LLP_RESET_EN_COUNT 2
#define TIO_NI_LLP_RESET_EN_STRIDE 0x2000
#define TIO_NI_LLP_RESET_EN_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_NI_LLP_RESET_EN, OK, 0, 1) /* established */

REG64(TIO_NI0_LLP_CHAN_MODE, 0x40000018) /* established */
#define TIO_NI0_LLP_CHAN_MODE_RSVD 0xffffffffffffffe0ull /* established */
FIELD(TIO_NI0_LLP_CHAN_MODE, ENABLE_CLKQUAD, 4, 1) /* established */
FIELD(TIO_NI0_LLP_CHAN_MODE, ENABLE_RMT_FT_UPD, 3, 1) /* established */
FIELD(TIO_NI0_LLP_CHAN_MODE, ENABLE_TUNING, 2, 1) /* established */
FIELD(TIO_NI0_LLP_CHAN_MODE, AC_ENCODE, 1, 1) /* established */
FIELD(TIO_NI0_LLP_CHAN_MODE, BITMODE32, 0, 1) /* established */

REG64(TIO_NI0_LLP_CONFIG, 0x40000020) /* established */
#define TIO_NI0_LLP_CONFIG_RSVD 0xffffffc000000000ull /* established */
FIELD(TIO_NI0_LLP_CONFIG, FTU_TIME, 26, 12) /* established */
FIELD(TIO_NI0_LLP_CONFIG, NULLTIMEOUT, 20, 6) /* established */
FIELD(TIO_NI0_LLP_CONFIG, MAXRETRY, 10, 10) /* established */
FIELD(TIO_NI0_LLP_CONFIG, MAXBURST, 0, 10) /* established */

REG64(TIO_NI0_LLP_TEST_CTL, 0x40000028) /* established */
#define TIO_NI0_LLP_TEST_CTL_RSVD 0x800c0c0000000000ull /* established */
FIELD(TIO_NI0_LLP_TEST_CTL, CBERROR, 62, 1) /* established */
FIELD(TIO_NI0_LLP_TEST_CTL, CAPTURED, 61, 1) /* established */
FIELD(TIO_NI0_LLP_TEST_CTL, FAKESNERROR, 60, 1) /* established */
FIELD(TIO_NI0_LLP_TEST_CTL, SENDSNERROR, 59, 1) /* established */
FIELD(TIO_NI0_LLP_TEST_CTL, SENDCBERROR, 58, 1) /* established */
FIELD(TIO_NI0_LLP_TEST_CTL, CAPTURECBONLY, 57, 1) /* established */
FIELD(TIO_NI0_LLP_TEST_CTL, ARMCAPTURE, 56, 1) /* established */
FIELD(TIO_NI0_LLP_TEST_CTL, NOISE_MODE, 54, 2) /* established */
FIELD(TIO_NI0_LLP_TEST_CTL, LFSR_MODE, 52, 2) /* established */
FIELD(TIO_NI0_LLP_TEST_CTL, WIRE_SEL, 44, 6) /* established */
FIELD(TIO_NI0_LLP_TEST_CTL, SEND_TEST_MODE, 40, 2) /* established */
FIELD(TIO_NI0_LLP_TEST_CTL, PATTERN, 0, 40) /* established */

REG64(TIO_NI0_LLP_CAPT_WD1, 0x40000030) /* established */
FIELD(TIO_NI0_LLP_CAPT_WD1, DATA, 0, 64) /* established */

REG64(TIO_NI0_LLP_CAPT_WD2, 0x40000038) /* established */
FIELD(TIO_NI0_LLP_CAPT_WD2, DATA, 0, 64) /* established */

REG64(TIO_NI0_LLP_CAPT_SBCB, 0x40000040) /* established */
#define TIO_NI0_LLP_CAPT_SBCB_RSVD 0xffffffe000000000ull /* established */
FIELD(TIO_NI0_LLP_CAPT_SBCB, CHARGEUNDERFLOW, 36, 1) /* established */
FIELD(TIO_NI0_LLP_CAPT_SBCB, CHARGEOVERFLOW, 35, 1) /* established */
FIELD(TIO_NI0_LLP_CAPT_SBCB, FAKEDALLSNERRORS, 34, 1) /* established */
FIELD(TIO_NI0_LLP_CAPT_SBCB, SENTALLSNERRORS, 33, 1) /* established */
FIELD(TIO_NI0_LLP_CAPT_SBCB, SENTALLCBERRORS, 32, 1) /* established */
FIELD(TIO_NI0_LLP_CAPT_SBCB, CAPTUREDRCVCRC, 16, 16) /* established */
FIELD(TIO_NI0_LLP_CAPT_SBCB, CAPTUREDRCVSBSN, 0, 16) /* established */

REG64(TIO_NI0_LLP_ERR, 0x40000048) /* established */
#define TIO_NI0_LLP_ERR_RSVD 0xe000000000000000ull /* established */
FIELD(TIO_NI0_LLP_ERR, WIRE_OVERFLOW, 60, 1) /* established */
FIELD(TIO_NI0_LLP_ERR, WIRE_CNT, 36, 24) /* established */
FIELD(TIO_NI0_LLP_ERR, POWER_NOT_OK, 35, 1) /* established */
FIELD(TIO_NI0_LLP_ERR, SQUASH, 34, 1) /* established */
FIELD(TIO_NI0_LLP_ERR, RCV_LINK_RESET, 33, 1) /* established */
FIELD(TIO_NI0_LLP_ERR, RETRY_TIMEOUT, 32, 1) /* established */
FIELD(TIO_NI0_LLP_ERR, RETRY_COUNT, 24, 8) /* established */
FIELD(TIO_NI0_LLP_ERR, RX_CB_ERR_COUNT, 8, 16) /* established */
FIELD(TIO_NI0_LLP_ERR, RX_SN_ERR_COUNT, 0, 8) /* established */

REG64(TIO_XNNI0_LLP_DEBIT_FLOW, 0x40001030) /* established */
#define TIO_XNNI0_LLP_DEBIT_FLOW_RSVD 0xe0e0e0e0e0e0e0e0ull /* established */
FIELD(TIO_XNNI0_LLP_DEBIT_FLOW, DEBIT_VC3_CAP, 56, 5) /* established */
FIELD(TIO_XNNI0_LLP_DEBIT_FLOW, DEBIT_VC3_DYN, 48, 5) /* established */
FIELD(TIO_XNNI0_LLP_DEBIT_FLOW, DEBIT_VC2_CAP, 40, 5) /* established */
FIELD(TIO_XNNI0_LLP_DEBIT_FLOW, DEBIT_VC2_DYN, 32, 5) /* established */
FIELD(TIO_XNNI0_LLP_DEBIT_FLOW, DEBIT_VC1_CAP, 24, 5) /* established */
FIELD(TIO_XNNI0_LLP_DEBIT_FLOW, DEBIT_VC1_DYN, 16, 5) /* established */
FIELD(TIO_XNNI0_LLP_DEBIT_FLOW, DEBIT_VC0_CAP, 8, 5) /* established */
FIELD(TIO_XNNI0_LLP_DEBIT_FLOW, DEBIT_VC0_DYN, 0, 5) /* established */

REG64(TIO_XNNI0_LINK_0_FLOW, 0x40001040) /* established */
#define TIO_XNNI0_LINK_0_FLOW_RSVD 0xffffffff80808040ull /* established */
FIELD(TIO_XNNI0_LINK_0_FLOW, CREDIT_VC0_CAP, 24, 7) /* established */
FIELD(TIO_XNNI0_LINK_0_FLOW, CREDIT_VC0_DYN, 16, 7) /* established */
FIELD(TIO_XNNI0_LINK_0_FLOW, CREDIT_VC0_TEST, 8, 7) /* established */
FIELD(TIO_XNNI0_LINK_0_FLOW, DEBIT_VC0_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNNI0_LINK_0_FLOW, DEBIT_VC0_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNNI0_LINK_1_FLOW, 0x40001050) /* established */
#define TIO_XNNI0_LINK_1_FLOW_RSVD 0xffffffff80808040ull /* established */
FIELD(TIO_XNNI0_LINK_1_FLOW, CREDIT_VC1_CAP, 24, 7) /* established */
FIELD(TIO_XNNI0_LINK_1_FLOW, CREDIT_VC1_DYN, 16, 7) /* established */
FIELD(TIO_XNNI0_LINK_1_FLOW, CREDIT_VC1_TEST, 8, 7) /* established */
FIELD(TIO_XNNI0_LINK_1_FLOW, DEBIT_VC1_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNNI0_LINK_1_FLOW, DEBIT_VC1_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNNI0_LINK_2_FLOW, 0x40001060) /* established */
#define TIO_XNNI0_LINK_2_FLOW_RSVD 0xffffffff80808040ull /* established */
FIELD(TIO_XNNI0_LINK_2_FLOW, CREDIT_VC2_CAP, 24, 7) /* established */
FIELD(TIO_XNNI0_LINK_2_FLOW, CREDIT_VC2_DYN, 16, 7) /* established */
FIELD(TIO_XNNI0_LINK_2_FLOW, CREDIT_VC2_TEST, 8, 7) /* established */
FIELD(TIO_XNNI0_LINK_2_FLOW, DEBIT_VC2_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNNI0_LINK_2_FLOW, DEBIT_VC2_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNNI0_LINK_3_FLOW, 0x40001070) /* established */
#define TIO_XNNI0_LINK_3_FLOW_RSVD 0xffffffff80808040ull /* established */
FIELD(TIO_XNNI0_LINK_3_FLOW, CREDIT_VC3_CAP, 24, 7) /* established */
FIELD(TIO_XNNI0_LINK_3_FLOW, CREDIT_VC3_DYN, 16, 7) /* established */
FIELD(TIO_XNNI0_LINK_3_FLOW, CREDIT_VC3_TEST, 8, 7) /* established */
FIELD(TIO_XNNI0_LINK_3_FLOW, DEBIT_VC3_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNNI0_LINK_3_FLOW, DEBIT_VC3_WITHHOLD, 0, 6) /* established */

REG64(TIO_NI1_LLP_STAT, 0x40002000) /* established */
#define TIO_NI1_LLP_STAT_RSVD 0xfffffffffffffff0ull /* established */
FIELD(TIO_NI1_LLP_STAT, LINK_RESET_STATE, 0, 4) /* established */

REG64(TIO_NI1_LLP_RESET, 0x40002008) /* established */
#define TIO_NI1_LLP_RESET_RSVD 0xfffffffffffffffcull /* established */
FIELD(TIO_NI1_LLP_RESET, WARM, 1, 1) /* established */
FIELD(TIO_NI1_LLP_RESET, LINK, 0, 1) /* established */

REG64(TIO_NI1_LLP_CHAN_MODE, 0x40002018) /* established */
#define TIO_NI1_LLP_CHAN_MODE_RSVD 0xffffffffffffffe0ull /* established */
FIELD(TIO_NI1_LLP_CHAN_MODE, ENABLE_CLKQUAD, 4, 1) /* established */
FIELD(TIO_NI1_LLP_CHAN_MODE, ENABLE_RMT_FT_UPD, 3, 1) /* established */
FIELD(TIO_NI1_LLP_CHAN_MODE, ENABLE_TUNING, 2, 1) /* established */
FIELD(TIO_NI1_LLP_CHAN_MODE, AC_ENCODE, 1, 1) /* established */
FIELD(TIO_NI1_LLP_CHAN_MODE, BITMODE32, 0, 1) /* established */

REG64(TIO_NI1_LLP_CONFIG, 0x40002020) /* established */
#define TIO_NI1_LLP_CONFIG_RSVD 0xffffffc000000000ull /* established */
FIELD(TIO_NI1_LLP_CONFIG, FTU_TIME, 26, 12) /* established */
FIELD(TIO_NI1_LLP_CONFIG, NULLTIMEOUT, 20, 6) /* established */
FIELD(TIO_NI1_LLP_CONFIG, MAXRETRY, 10, 10) /* established */
FIELD(TIO_NI1_LLP_CONFIG, MAXBURST, 0, 10) /* established */

REG64(TIO_NI1_LLP_TEST_CTL, 0x40002028) /* established */
#define TIO_NI1_LLP_TEST_CTL_RSVD 0x800c0c0000000000ull /* established */
FIELD(TIO_NI1_LLP_TEST_CTL, CBERROR, 62, 1) /* established */
FIELD(TIO_NI1_LLP_TEST_CTL, CAPTURED, 61, 1) /* established */
FIELD(TIO_NI1_LLP_TEST_CTL, FAKESNERROR, 60, 1) /* established */
FIELD(TIO_NI1_LLP_TEST_CTL, SENDSNERROR, 59, 1) /* established */
FIELD(TIO_NI1_LLP_TEST_CTL, SENDCBERROR, 58, 1) /* established */
FIELD(TIO_NI1_LLP_TEST_CTL, CAPTURECBONLY, 57, 1) /* established */
FIELD(TIO_NI1_LLP_TEST_CTL, ARMCAPTURE, 56, 1) /* established */
FIELD(TIO_NI1_LLP_TEST_CTL, NOISE_MODE, 54, 2) /* established */
FIELD(TIO_NI1_LLP_TEST_CTL, LFSR_MODE, 52, 2) /* established */
FIELD(TIO_NI1_LLP_TEST_CTL, WIRE_SEL, 44, 6) /* established */
FIELD(TIO_NI1_LLP_TEST_CTL, SEND_TEST_MODE, 40, 2) /* established */
FIELD(TIO_NI1_LLP_TEST_CTL, PATTERN, 0, 40) /* established */

REG64(TIO_NI1_LLP_CAPT_WD1, 0x40002030) /* established */
FIELD(TIO_NI1_LLP_CAPT_WD1, DATA, 0, 64) /* established */

REG64(TIO_NI1_LLP_CAPT_WD2, 0x40002038) /* established */
FIELD(TIO_NI1_LLP_CAPT_WD2, DATA, 0, 64) /* established */

REG64(TIO_NI1_LLP_CAPT_SBCB, 0x40002040) /* established */
#define TIO_NI1_LLP_CAPT_SBCB_RSVD 0xffffffe000000000ull /* established */
FIELD(TIO_NI1_LLP_CAPT_SBCB, CHARGEUNDERFLOW, 36, 1) /* established */
FIELD(TIO_NI1_LLP_CAPT_SBCB, CHARGEOVERFLOW, 35, 1) /* established */
FIELD(TIO_NI1_LLP_CAPT_SBCB, FAKEDALLSNERRORS, 34, 1) /* established */
FIELD(TIO_NI1_LLP_CAPT_SBCB, SENTALLSNERRORS, 33, 1) /* established */
FIELD(TIO_NI1_LLP_CAPT_SBCB, SENTALLCBERRORS, 32, 1) /* established */
FIELD(TIO_NI1_LLP_CAPT_SBCB, CAPTUREDRCVCRC, 16, 16) /* established */
FIELD(TIO_NI1_LLP_CAPT_SBCB, CAPTUREDRCVSBSN, 0, 16) /* established */

REG64(TIO_NI1_LLP_ERR, 0x40002048) /* established */
#define TIO_NI1_LLP_ERR_RSVD 0xe000000000000000ull /* established */
FIELD(TIO_NI1_LLP_ERR, WIRE_OVERFLOW, 60, 1) /* established */
FIELD(TIO_NI1_LLP_ERR, WIRE_CNT, 36, 24) /* established */
FIELD(TIO_NI1_LLP_ERR, POWER_NOT_OK, 35, 1) /* established */
FIELD(TIO_NI1_LLP_ERR, SQUASH, 34, 1) /* established */
FIELD(TIO_NI1_LLP_ERR, RCV_LINK_RESET, 33, 1) /* established */
FIELD(TIO_NI1_LLP_ERR, RETRY_TIMEOUT, 32, 1) /* established */
FIELD(TIO_NI1_LLP_ERR, RETRY_COUNT, 24, 8) /* established */
FIELD(TIO_NI1_LLP_ERR, RX_CB_ERR_COUNT, 8, 16) /* established */
FIELD(TIO_NI1_LLP_ERR, RX_SN_ERR_COUNT, 0, 8) /* established */

REG64(TIO_XNNI1_LLP_DEBIT_FLOW, 0x40003030) /* established */
#define TIO_XNNI1_LLP_DEBIT_FLOW_RSVD 0xe0e0e0e0e0e0e0e0ull /* established */
FIELD(TIO_XNNI1_LLP_DEBIT_FLOW, DEBIT_VC3_CAP, 56, 5) /* established */
FIELD(TIO_XNNI1_LLP_DEBIT_FLOW, DEBIT_VC3_DYN, 48, 5) /* established */
FIELD(TIO_XNNI1_LLP_DEBIT_FLOW, DEBIT_VC2_CAP, 40, 5) /* established */
FIELD(TIO_XNNI1_LLP_DEBIT_FLOW, DEBIT_VC2_DYN, 32, 5) /* established */
FIELD(TIO_XNNI1_LLP_DEBIT_FLOW, DEBIT_VC1_CAP, 24, 5) /* established */
FIELD(TIO_XNNI1_LLP_DEBIT_FLOW, DEBIT_VC1_DYN, 16, 5) /* established */
FIELD(TIO_XNNI1_LLP_DEBIT_FLOW, DEBIT_VC0_CAP, 8, 5) /* established */
FIELD(TIO_XNNI1_LLP_DEBIT_FLOW, DEBIT_VC0_DYN, 0, 5) /* established */

REG64(TIO_XNNI1_LINK_0_FLOW, 0x40003040) /* established */
#define TIO_XNNI1_LINK_0_FLOW_RSVD 0xffffffff80808040ull /* established */
FIELD(TIO_XNNI1_LINK_0_FLOW, CREDIT_VC0_CAP, 24, 7) /* established */
FIELD(TIO_XNNI1_LINK_0_FLOW, CREDIT_VC0_DYN, 16, 7) /* established */
FIELD(TIO_XNNI1_LINK_0_FLOW, CREDIT_VC0_TEST, 8, 7) /* established */
FIELD(TIO_XNNI1_LINK_0_FLOW, DEBIT_VC0_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNNI1_LINK_0_FLOW, DEBIT_VC0_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNNI1_LINK_1_FLOW, 0x40003050) /* established */
#define TIO_XNNI1_LINK_1_FLOW_RSVD 0xffffffff80808040ull /* established */
FIELD(TIO_XNNI1_LINK_1_FLOW, CREDIT_VC1_CAP, 24, 7) /* established */
FIELD(TIO_XNNI1_LINK_1_FLOW, CREDIT_VC1_DYN, 16, 7) /* established */
FIELD(TIO_XNNI1_LINK_1_FLOW, CREDIT_VC1_TEST, 8, 7) /* established */
FIELD(TIO_XNNI1_LINK_1_FLOW, DEBIT_VC1_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNNI1_LINK_1_FLOW, DEBIT_VC1_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNNI1_LINK_2_FLOW, 0x40003060) /* established */
#define TIO_XNNI1_LINK_2_FLOW_RSVD 0xffffffff80808040ull /* established */
FIELD(TIO_XNNI1_LINK_2_FLOW, CREDIT_VC2_CAP, 24, 7) /* established */
FIELD(TIO_XNNI1_LINK_2_FLOW, CREDIT_VC2_DYN, 16, 7) /* established */
FIELD(TIO_XNNI1_LINK_2_FLOW, CREDIT_VC2_TEST, 8, 7) /* established */
FIELD(TIO_XNNI1_LINK_2_FLOW, DEBIT_VC2_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNNI1_LINK_2_FLOW, DEBIT_VC2_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNNI1_LINK_3_FLOW, 0x40003070) /* established */
#define TIO_XNNI1_LINK_3_FLOW_RSVD 0xffffffff80808040ull /* established */
FIELD(TIO_XNNI1_LINK_3_FLOW, CREDIT_VC3_CAP, 24, 7) /* established */
FIELD(TIO_XNNI1_LINK_3_FLOW, CREDIT_VC3_DYN, 16, 7) /* established */
FIELD(TIO_XNNI1_LINK_3_FLOW, CREDIT_VC3_TEST, 8, 7) /* established */
FIELD(TIO_XNNI1_LINK_3_FLOW, DEBIT_VC3_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNNI1_LINK_3_FLOW, DEBIT_VC3_WITHHOLD, 0, 6) /* established */

REG64(TIO_IILB_LOCAL_TABLE, 0x40020000) /* established */
#define TIO_IILB_LOCAL_TABLE_RSVD 0x7fffffffffffffc0ull /* established */
FIELD(TIO_IILB_LOCAL_TABLE, VALID, 63, 1) /* established */
FIELD(TIO_IILB_LOCAL_TABLE, NI_SEL0, 5, 1) /* established */
FIELD(TIO_IILB_LOCAL_TABLE, V0, 4, 1) /* established */
FIELD(TIO_IILB_LOCAL_TABLE, DIR0, 0, 4) /* established */

REG64(TIO_IILB_GLOBAL_TABLE, 0x40020800) /* established */
#define TIO_IILB_GLOBAL_TABLE_RSVD 0x7fffffffffffffc0ull /* established */
FIELD(TIO_IILB_GLOBAL_TABLE, VALID, 63, 1) /* established */
FIELD(TIO_IILB_GLOBAL_TABLE, NI_SEL0, 5, 1) /* established */
FIELD(TIO_IILB_GLOBAL_TABLE, V0, 4, 1) /* established */
FIELD(TIO_IILB_GLOBAL_TABLE, DIR0, 0, 4) /* established */

REG64(TIO_IILB_OVER_RIDE_TABLE, 0x40021000) /* established */
#define TIO_IILB_OVER_RIDE_TABLE_RSVD 0x7fffffffffffffc0ull /* established */
FIELD(TIO_IILB_OVER_RIDE_TABLE, ENABLE, 63, 1) /* established */
FIELD(TIO_IILB_OVER_RIDE_TABLE, NI_SEL0, 5, 1) /* established */
FIELD(TIO_IILB_OVER_RIDE_TABLE, V0, 4, 1) /* established */
FIELD(TIO_IILB_OVER_RIDE_TABLE, DIR0, 0, 4) /* established */

REG64(TIO_NI0_LOCAL_TABLE, 0x40024000) /* established */
#define TIO_NI0_LOCAL_TABLE_RSVD 0x7fffffffffffffe0ull /* established */
FIELD(TIO_NI0_LOCAL_TABLE, VALID, 63, 1) /* established */
FIELD(TIO_NI0_LOCAL_TABLE, V0, 4, 1) /* established */
FIELD(TIO_NI0_LOCAL_TABLE, DIR0, 0, 4) /* established */

REG64(TIO_NI0_GLOBAL_TABLE, 0x40024800) /* established */
#define TIO_NI0_GLOBAL_TABLE_RSVD 0x7fffffffffffffe0ull /* established */
FIELD(TIO_NI0_GLOBAL_TABLE, VALID, 63, 1) /* established */
FIELD(TIO_NI0_GLOBAL_TABLE, V0, 4, 1) /* established */
FIELD(TIO_NI0_GLOBAL_TABLE, DIR0, 0, 4) /* established */

REG64(TIO_NI0_OVER_RIDE_TABLE, 0x40025000) /* established */
#define TIO_NI0_OVER_RIDE_TABLE_RSVD 0x7fffffffffffffe0ull /* established */
FIELD(TIO_NI0_OVER_RIDE_TABLE, ENABLE, 63, 1) /* established */
FIELD(TIO_NI0_OVER_RIDE_TABLE, V0, 4, 1) /* established */
FIELD(TIO_NI0_OVER_RIDE_TABLE, DIR0, 0, 4) /* established */

REG64(TIO_NI1_LOCAL_TABLE, 0x40026000) /* established */
#define TIO_NI1_LOCAL_TABLE_RSVD 0x7fffffffffffffe0ull /* established */
FIELD(TIO_NI1_LOCAL_TABLE, VALID, 63, 1) /* established */
FIELD(TIO_NI1_LOCAL_TABLE, V0, 4, 1) /* established */
FIELD(TIO_NI1_LOCAL_TABLE, DIR0, 0, 4) /* established */

REG64(TIO_NI1_GLOBAL_TABLE, 0x40026800) /* established */
#define TIO_NI1_GLOBAL_TABLE_RSVD 0x7fffffffffffffe0ull /* established */
FIELD(TIO_NI1_GLOBAL_TABLE, VALID, 63, 1) /* established */
FIELD(TIO_NI1_GLOBAL_TABLE, V0, 4, 1) /* established */
FIELD(TIO_NI1_GLOBAL_TABLE, DIR0, 0, 4) /* established */

REG64(TIO_NI1_OVER_RIDE_TABLE, 0x40027000) /* established */
#define TIO_NI1_OVER_RIDE_TABLE_RSVD 0x7fffffffffffffe0ull /* established */
FIELD(TIO_NI1_OVER_RIDE_TABLE, ENABLE, 63, 1) /* established */
FIELD(TIO_NI1_OVER_RIDE_TABLE, V0, 4, 1) /* established */
FIELD(TIO_NI1_OVER_RIDE_TABLE, DIR0, 0, 4) /* established */

REG64(TIO_XNII_INTRA_FLOW, 0x40030200) /* established */
#define TIO_XNII_INTRA_FLOW_RSVD 0x8080808080804040ull /* established */
FIELD(TIO_XNII_INTRA_FLOW, CREDIT_VC2_CAP, 56, 7) /* established */
FIELD(TIO_XNII_INTRA_FLOW, CREDIT_VC2_DYN, 48, 7) /* established */
FIELD(TIO_XNII_INTRA_FLOW, CREDIT_VC2_TEST, 40, 7) /* established */
FIELD(TIO_XNII_INTRA_FLOW, CREDIT_VC0_CAP, 32, 7) /* established */
FIELD(TIO_XNII_INTRA_FLOW, CREDIT_VC0_DYN, 24, 7) /* established */
FIELD(TIO_XNII_INTRA_FLOW, CREDIT_VC0_TEST, 16, 7) /* established */
FIELD(TIO_XNII_INTRA_FLOW, DEBIT_VC2_FORCE_CRED, 15, 1) /* established */
FIELD(TIO_XNII_INTRA_FLOW, DEBIT_VC2_WITHHOLD, 8, 6) /* established */
FIELD(TIO_XNII_INTRA_FLOW, DEBIT_VC0_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNII_INTRA_FLOW, DEBIT_VC0_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNLB_INTRA_FLOW, 0x40030210) /* established */
#define TIO_XNLB_INTRA_FLOW_RSVD 0x8080808080804040ull /* established */
FIELD(TIO_XNLB_INTRA_FLOW, CREDIT_VC2_CAP, 56, 7) /* established */
FIELD(TIO_XNLB_INTRA_FLOW, CREDIT_VC2_DYN, 48, 7) /* established */
FIELD(TIO_XNLB_INTRA_FLOW, CREDIT_VC2_TEST, 40, 7) /* established */
FIELD(TIO_XNLB_INTRA_FLOW, CREDIT_VC0_CAP, 32, 7) /* established */
FIELD(TIO_XNLB_INTRA_FLOW, CREDIT_VC0_DYN, 24, 7) /* established */
FIELD(TIO_XNLB_INTRA_FLOW, CREDIT_VC0_TEST, 16, 7) /* established */
FIELD(TIO_XNLB_INTRA_FLOW, DEBIT_VC2_FORCE_CRED, 15, 1) /* established */
FIELD(TIO_XNLB_INTRA_FLOW, DEBIT_VC2_WITHHOLD, 8, 6) /* established */
FIELD(TIO_XNLB_INTRA_FLOW, DEBIT_VC0_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNLB_INTRA_FLOW, DEBIT_VC0_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNIILB_TO_NI0_INTRA_FLOW_DEBIT, 0x40030220) /* established */
/* established */
#define TIO_XNIILB_TO_NI0_INTRA_FLOW_DEBIT_RSVD 0xc0c0ffc0c0ff4040ull
FIELD(TIO_XNIILB_TO_NI0_INTRA_FLOW_DEBIT, VC2_CAP, 56, 6) /* established */
FIELD(TIO_XNIILB_TO_NI0_INTRA_FLOW_DEBIT, VC2_DYN, 48, 6) /* established */
FIELD(TIO_XNIILB_TO_NI0_INTRA_FLOW_DEBIT, VC0_CAP, 32, 6) /* established */
FIELD(TIO_XNIILB_TO_NI0_INTRA_FLOW_DEBIT, VC0_DYN, 24, 6) /* established */
/* established */
FIELD(TIO_XNIILB_TO_NI0_INTRA_FLOW_DEBIT, VC2_FORCE_CRED, 15, 1)
FIELD(TIO_XNIILB_TO_NI0_INTRA_FLOW_DEBIT, VC2_WITHHOLD, 8, 6) /* established */
FIELD(TIO_XNIILB_TO_NI0_INTRA_FLOW_DEBIT, VC0_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNIILB_TO_NI0_INTRA_FLOW_DEBIT, VC0_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNIILB_TO_NI0_INTRA_FLOW_DEBIT13, 0x40030230) /* established */
/* established */
#define TIO_XNIILB_TO_NI0_INTRA_FLOW_DEBIT13_RSVD 0xc0c0ffc0c0ff4040ull
FIELD(TIO_XNIILB_TO_NI0_INTRA_FLOW_DEBIT13, VC3_CAP, 56, 6) /* established */
FIELD(TIO_XNIILB_TO_NI0_INTRA_FLOW_DEBIT13, VC3_DYN, 48, 6) /* established */
FIELD(TIO_XNIILB_TO_NI0_INTRA_FLOW_DEBIT13, VC1_CAP, 32, 6) /* established */
FIELD(TIO_XNIILB_TO_NI0_INTRA_FLOW_DEBIT13, VC1_DYN, 24, 6) /* established */
/* established */
FIELD(TIO_XNIILB_TO_NI0_INTRA_FLOW_DEBIT13, VC3_FORCE_CRED, 15, 1)
FIELD(TIO_XNIILB_TO_NI0_INTRA_FLOW_DEBIT13, VC3_WITHHOLD, 8, 6) /* established */
/* established */
FIELD(TIO_XNIILB_TO_NI0_INTRA_FLOW_DEBIT13, VC1_FORCE_CRED, 7, 1)
FIELD(TIO_XNIILB_TO_NI0_INTRA_FLOW_DEBIT13, VC1_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNIILB_TO_NI1_INTRA_FLOW_DEBIT, 0x40030240) /* established */
/* established */
#define TIO_XNIILB_TO_NI1_INTRA_FLOW_DEBIT_RSVD 0xc0c0ffc0c0ff4040ull
FIELD(TIO_XNIILB_TO_NI1_INTRA_FLOW_DEBIT, VC2_CAP, 56, 6) /* established */
FIELD(TIO_XNIILB_TO_NI1_INTRA_FLOW_DEBIT, VC2_DYN, 48, 6) /* established */
FIELD(TIO_XNIILB_TO_NI1_INTRA_FLOW_DEBIT, VC0_CAP, 32, 6) /* established */
FIELD(TIO_XNIILB_TO_NI1_INTRA_FLOW_DEBIT, VC0_DYN, 24, 6) /* established */
/* established */
FIELD(TIO_XNIILB_TO_NI1_INTRA_FLOW_DEBIT, VC2_FORCE_CRED, 15, 1)
FIELD(TIO_XNIILB_TO_NI1_INTRA_FLOW_DEBIT, VC2_WITHHOLD, 8, 6) /* established */
FIELD(TIO_XNIILB_TO_NI1_INTRA_FLOW_DEBIT, VC0_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNIILB_TO_NI1_INTRA_FLOW_DEBIT, VC0_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNIILB_TO_NI1_INTRA_FLOW_DEBIT13, 0x40030250) /* established */
/* established */
#define TIO_XNIILB_TO_NI1_INTRA_FLOW_DEBIT13_RSVD 0xc0c0ffc0c0ff4040ull
FIELD(TIO_XNIILB_TO_NI1_INTRA_FLOW_DEBIT13, VC3_CAP, 56, 6) /* established */
FIELD(TIO_XNIILB_TO_NI1_INTRA_FLOW_DEBIT13, VC3_DYN, 48, 6) /* established */
FIELD(TIO_XNIILB_TO_NI1_INTRA_FLOW_DEBIT13, VC1_CAP, 32, 6) /* established */
FIELD(TIO_XNIILB_TO_NI1_INTRA_FLOW_DEBIT13, VC1_DYN, 24, 6) /* established */
/* established */
FIELD(TIO_XNIILB_TO_NI1_INTRA_FLOW_DEBIT13, VC3_FORCE_CRED, 15, 1)
FIELD(TIO_XNIILB_TO_NI1_INTRA_FLOW_DEBIT13, VC3_WITHHOLD, 8, 6) /* established */
/* established */
FIELD(TIO_XNIILB_TO_NI1_INTRA_FLOW_DEBIT13, VC1_FORCE_CRED, 7, 1)
FIELD(TIO_XNIILB_TO_NI1_INTRA_FLOW_DEBIT13, VC1_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNIILB_TO_IILB_INTRA_FLOW_DEBIT, 0x40030260) /* established */
/* established */
#define TIO_XNIILB_TO_IILB_INTRA_FLOW_DEBIT_RSVD 0xc0c0ffc0c0ff4040ull
FIELD(TIO_XNIILB_TO_IILB_INTRA_FLOW_DEBIT, VC2_CAP, 56, 6) /* established */
FIELD(TIO_XNIILB_TO_IILB_INTRA_FLOW_DEBIT, VC2_DYN, 48, 6) /* established */
FIELD(TIO_XNIILB_TO_IILB_INTRA_FLOW_DEBIT, VC0_CAP, 32, 6) /* established */
FIELD(TIO_XNIILB_TO_IILB_INTRA_FLOW_DEBIT, VC0_DYN, 24, 6) /* established */
/* established */
FIELD(TIO_XNIILB_TO_IILB_INTRA_FLOW_DEBIT, VC2_FORCE_CRED, 15, 1)
FIELD(TIO_XNIILB_TO_IILB_INTRA_FLOW_DEBIT, VC2_WITHHOLD, 8, 6) /* established */
/* established */
FIELD(TIO_XNIILB_TO_IILB_INTRA_FLOW_DEBIT, VC0_FORCE_CRED, 7, 1)
FIELD(TIO_XNIILB_TO_IILB_INTRA_FLOW_DEBIT, VC0_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNIILB_FR_NI0_INTRA_FLOW_CREDIT, 0x400302b0) /* established */
/* established */
#define TIO_XNIILB_FR_NI0_INTRA_FLOW_CREDIT_RSVD 0xffff808080808080ull
FIELD(TIO_XNIILB_FR_NI0_INTRA_FLOW_CREDIT, VC2_CAP, 40, 7) /* established */
FIELD(TIO_XNIILB_FR_NI0_INTRA_FLOW_CREDIT, VC2_DYN, 32, 7) /* established */
FIELD(TIO_XNIILB_FR_NI0_INTRA_FLOW_CREDIT, VC2_TEST, 24, 7) /* established */
FIELD(TIO_XNIILB_FR_NI0_INTRA_FLOW_CREDIT, VC0_CAP, 16, 7) /* established */
FIELD(TIO_XNIILB_FR_NI0_INTRA_FLOW_CREDIT, VC0_DYN, 8, 7) /* established */
FIELD(TIO_XNIILB_FR_NI0_INTRA_FLOW_CREDIT, VC0_TEST, 0, 7) /* established */

REG64(TIO_XNIILB_FR_NI1_INTRA_FLOW_CREDIT, 0x400302c0) /* established */
/* established */
#define TIO_XNIILB_FR_NI1_INTRA_FLOW_CREDIT_RSVD 0xffff808080808080ull
FIELD(TIO_XNIILB_FR_NI1_INTRA_FLOW_CREDIT, VC2_CAP, 40, 7) /* established */
FIELD(TIO_XNIILB_FR_NI1_INTRA_FLOW_CREDIT, VC2_DYN, 32, 7) /* established */
FIELD(TIO_XNIILB_FR_NI1_INTRA_FLOW_CREDIT, VC2_TEST, 24, 7) /* established */
FIELD(TIO_XNIILB_FR_NI1_INTRA_FLOW_CREDIT, VC0_CAP, 16, 7) /* established */
FIELD(TIO_XNIILB_FR_NI1_INTRA_FLOW_CREDIT, VC0_DYN, 8, 7) /* established */
FIELD(TIO_XNIILB_FR_NI1_INTRA_FLOW_CREDIT, VC0_TEST, 0, 7) /* established */

REG64(TIO_XNIILB_FR_IILB_INTRA_FLOW_CREDIT, 0x400302d0) /* established */
/* established */
#define TIO_XNIILB_FR_IILB_INTRA_FLOW_CREDIT_RSVD 0xffff808080808080ull
FIELD(TIO_XNIILB_FR_IILB_INTRA_FLOW_CREDIT, VC2_CAP, 40, 7) /* established */
FIELD(TIO_XNIILB_FR_IILB_INTRA_FLOW_CREDIT, VC2_DYN, 32, 7) /* established */
FIELD(TIO_XNIILB_FR_IILB_INTRA_FLOW_CREDIT, VC2_TEST, 24, 7) /* established */
FIELD(TIO_XNIILB_FR_IILB_INTRA_FLOW_CREDIT, VC0_CAP, 16, 7) /* established */
FIELD(TIO_XNIILB_FR_IILB_INTRA_FLOW_CREDIT, VC0_DYN, 8, 7) /* established */
FIELD(TIO_XNIILB_FR_IILB_INTRA_FLOW_CREDIT, VC0_TEST, 0, 7) /* established */

REG64(TIO_XNIILB_II_FIFO_CREDIT_CNT, 0x40030300) /* established */
/* established */
#define TIO_XNIILB_II_FIFO_CREDIT_CNT_RSVD 0xffffc0c0ffc0c000ull
FIELD(TIO_XNIILB_II_FIFO_CREDIT_CNT, VC2_CAP, 40, 6) /* established */
FIELD(TIO_XNIILB_II_FIFO_CREDIT_CNT, VC2_DYN, 32, 6) /* established */
FIELD(TIO_XNIILB_II_FIFO_CREDIT_CNT, VC0_CAP, 16, 6) /* established */
FIELD(TIO_XNIILB_II_FIFO_CREDIT_CNT, VC0_DYN, 8, 6) /* established */

REG64(TIO_XNIILB_LB_FIFO_CREDIT_CNT, 0x40030310) /* established */
/* established */
#define TIO_XNIILB_LB_FIFO_CREDIT_CNT_RSVD 0xffffc0c0ffc0c000ull
FIELD(TIO_XNIILB_LB_FIFO_CREDIT_CNT, VC2_CAP, 40, 6) /* established */
FIELD(TIO_XNIILB_LB_FIFO_CREDIT_CNT, VC2_DYN, 32, 6) /* established */
FIELD(TIO_XNIILB_LB_FIFO_CREDIT_CNT, VC0_CAP, 16, 6) /* established */
FIELD(TIO_XNIILB_LB_FIFO_CREDIT_CNT, VC0_DYN, 8, 6) /* established */

REG64(TIO_XNIILB_ARB_CONFIG_SI, 0x40030320) /* established */
#define TIO_XNIILB_ARB_CONFIG_SI_RSVD 0xffffffffffffffe0ull /* established */
FIELD(TIO_XNIILB_ARB_CONFIG_SI, ENABLE_FULL_BYP_SI, 4, 1) /* established */

REG64(TIO_XNIILB_ARB_CONFIG_SO, 0x40030330) /* established */
#define TIO_XNIILB_ARB_CONFIG_SO_RSVD 0xffffffffffffffe0ull /* established */
FIELD(TIO_XNIILB_ARB_CONFIG_SO, ENABLE_FULL_BYP_SO, 4, 1) /* established */

REG64(TIO_XNIILB_AGE_WRAP0, 0x40030340) /* established */
#define TIO_XNIILB_AGE_WRAP0_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_XNIILB_AGE_WRAP0, SRC1_VC1_SI, 24, 8) /* established */
FIELD(TIO_XNIILB_AGE_WRAP0, SRC1_VC0_SI, 16, 8) /* established */
FIELD(TIO_XNIILB_AGE_WRAP0, SRC0_VC1_SI, 8, 8) /* established */
FIELD(TIO_XNIILB_AGE_WRAP0, SRC0_VC0_SI, 0, 8) /* established */

REG64(TIO_XNIILB_AGE_WRAP1, 0x40030350) /* established */
#define TIO_XNIILB_AGE_WRAP1_RSVD 0xffff000000000000ull /* established */
FIELD(TIO_XNIILB_AGE_WRAP1, SRC2_VC1_SO, 40, 8) /* established */
FIELD(TIO_XNIILB_AGE_WRAP1, SRC2_VC0_SO, 32, 8) /* established */
FIELD(TIO_XNIILB_AGE_WRAP1, SRC1_VC1_SO, 24, 8) /* established */
FIELD(TIO_XNIILB_AGE_WRAP1, SRC1_VC0_SO, 16, 8) /* established */
FIELD(TIO_XNIILB_AGE_WRAP1, SRC0_VC1_SO, 8, 8) /* established */
FIELD(TIO_XNIILB_AGE_WRAP1, SRC0_VC0_SO, 0, 8) /* established */

REG64(TIO_XNIILB_AGE_WRAP2, 0x40030360) /* established */
#define TIO_XNIILB_AGE_WRAP2_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_XNIILB_AGE_WRAP2, SRC4_VC1_SO, 24, 8) /* established */
FIELD(TIO_XNIILB_AGE_WRAP2, SRC4_VC0_SO, 16, 8) /* established */
FIELD(TIO_XNIILB_AGE_WRAP2, SRC3_VC1_SO, 8, 8) /* established */
FIELD(TIO_XNIILB_AGE_WRAP2, SRC3_VC0_SO, 0, 8) /* established */

REG64(TIO_XNNI0_TO_IILB_INTRA_FLOW_DEBIT, 0x40030400) /* established */
/* established */
#define TIO_XNNI0_TO_IILB_INTRA_FLOW_DEBIT_RSVD 0xc0c0ffc0c0ff4040ull
FIELD(TIO_XNNI0_TO_IILB_INTRA_FLOW_DEBIT, VC2_CAP, 56, 6) /* established */
FIELD(TIO_XNNI0_TO_IILB_INTRA_FLOW_DEBIT, VC2_DYN, 48, 6) /* established */
FIELD(TIO_XNNI0_TO_IILB_INTRA_FLOW_DEBIT, VC0_CAP, 32, 6) /* established */
FIELD(TIO_XNNI0_TO_IILB_INTRA_FLOW_DEBIT, VC0_DYN, 24, 6) /* established */
/* established */
FIELD(TIO_XNNI0_TO_IILB_INTRA_FLOW_DEBIT, VC2_FORCE_CRED, 15, 1)
FIELD(TIO_XNNI0_TO_IILB_INTRA_FLOW_DEBIT, VC2_WITHHOLD, 8, 6) /* established */
FIELD(TIO_XNNI0_TO_IILB_INTRA_FLOW_DEBIT, VC0_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNNI0_TO_IILB_INTRA_FLOW_DEBIT, VC0_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNNI0_0_INTRANI_FLOW, 0x40030450) /* established */
#define TIO_XNNI0_0_INTRANI_FLOW_RSVD 0xffffffc0c0ffff40ull /* established */
FIELD(TIO_XNNI0_0_INTRANI_FLOW, VC0_CAP, 32, 6) /* established */
FIELD(TIO_XNNI0_0_INTRANI_FLOW, VC0_DYN, 24, 6) /* established */
FIELD(TIO_XNNI0_0_INTRANI_FLOW, DEBIT_VC0_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNNI0_0_INTRANI_FLOW, DEBIT_VC0_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNNI0_1_INTRANI_FLOW, 0x40030460) /* established */
#define TIO_XNNI0_1_INTRANI_FLOW_RSVD 0xffffffc0c0ffff40ull /* established */
FIELD(TIO_XNNI0_1_INTRANI_FLOW, VC1_CAP, 32, 6) /* established */
FIELD(TIO_XNNI0_1_INTRANI_FLOW, VC1_DYN, 24, 6) /* established */
FIELD(TIO_XNNI0_1_INTRANI_FLOW, DEBIT_VC1_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNNI0_1_INTRANI_FLOW, DEBIT_VC1_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNNI0_2_INTRANI_FLOW, 0x40030470) /* established */
#define TIO_XNNI0_2_INTRANI_FLOW_RSVD 0xffffffc0c0ffff40ull /* established */
FIELD(TIO_XNNI0_2_INTRANI_FLOW, VC2_CAP, 32, 6) /* established */
FIELD(TIO_XNNI0_2_INTRANI_FLOW, VC2_DYN, 24, 6) /* established */
FIELD(TIO_XNNI0_2_INTRANI_FLOW, DEBIT_VC2_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNNI0_2_INTRANI_FLOW, DEBIT_VC2_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNNI0_3_INTRANI_FLOW, 0x40030480) /* established */
#define TIO_XNNI0_3_INTRANI_FLOW_RSVD 0xffffffc0c0ffff40ull /* established */
FIELD(TIO_XNNI0_3_INTRANI_FLOW, VC3_CAP, 32, 6) /* established */
FIELD(TIO_XNNI0_3_INTRANI_FLOW, VC3_DYN, 24, 6) /* established */
FIELD(TIO_XNNI0_3_INTRANI_FLOW, DEBIT_VC3_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNNI0_3_INTRANI_FLOW, DEBIT_VC3_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNNI0_VCSWITCH_FLOW, 0x40030490) /* established */
#define TIO_XNNI0_VCSWITCH_FLOW_RSVD 0xfffffffffefffffeull /* established */
FIELD(TIO_XNNI0_VCSWITCH_FLOW, IILB_VCFIFO_SWITCH, 24, 1) /* established */
FIELD(TIO_XNNI0_VCSWITCH_FLOW, NI_VCFIFO_DATELINE_SWITCH, 0, 1) /* established */

REG64(TIO_XNNI0_TIMER_REG, 0x400304a0) /* established */
#define TIO_XNNI0_TIMER_REG_RSVD 0xfffffff8ff000000ull /* established */
FIELD(TIO_XNNI0_TIMER_REG, QUEUECNTENABLE_REG, 34, 1) /* established */
FIELD(TIO_XNNI0_TIMER_REG, LINKRESETENABLE_REG, 33, 1) /* established */
FIELD(TIO_XNNI0_TIMER_REG, LINKCLEANUP_REG, 32, 1) /* established */
FIELD(TIO_XNNI0_TIMER_REG, TIMEOUT_REG, 0, 24) /* established */

REG64(TIO_XNNI0_IILB_TAILTO, 0x400304b0) /* established */
#define TIO_XNNI0_IILB_TAILTO_RSVD 0xf000f000f000f0ull /* established */
FIELD(TIO_XNNI0_IILB_TAILTO, VC3_CAP, 60, 4) /* established */
FIELD(TIO_XNNI0_IILB_TAILTO, VC3_DYN, 56, 4) /* established */
FIELD(TIO_XNNI0_IILB_TAILTO, VC3_LIMIT, 48, 4) /* established */
FIELD(TIO_XNNI0_IILB_TAILTO, VC2_CAP, 44, 4) /* established */
FIELD(TIO_XNNI0_IILB_TAILTO, VC2_DYN, 40, 4) /* established */
FIELD(TIO_XNNI0_IILB_TAILTO, VC2_LIMIT, 32, 4) /* established */
FIELD(TIO_XNNI0_IILB_TAILTO, VC1_CAP, 28, 4) /* established */
FIELD(TIO_XNNI0_IILB_TAILTO, VC1_DYN, 24, 4) /* established */
FIELD(TIO_XNNI0_IILB_TAILTO, VC1_LIMIT, 16, 4) /* established */
FIELD(TIO_XNNI0_IILB_TAILTO, VC0_CAP, 12, 4) /* established */
FIELD(TIO_XNNI0_IILB_TAILTO, VC0_DYN, 8, 4) /* established */
FIELD(TIO_XNNI0_IILB_TAILTO, VC0_LIMIT, 0, 4) /* established */

REG64(TIO_XNNI0_NI_TAILTO, 0x400304c0) /* established */
#define TIO_XNNI0_NI_TAILTO_RSVD 0xf000f000f000f0ull /* established */
FIELD(TIO_XNNI0_NI_TAILTO, VC3_CAP, 60, 4) /* established */
FIELD(TIO_XNNI0_NI_TAILTO, VC3_DYN, 56, 4) /* established */
FIELD(TIO_XNNI0_NI_TAILTO, VC3_LIMIT, 48, 4) /* established */
FIELD(TIO_XNNI0_NI_TAILTO, VC2_CAP, 44, 4) /* established */
FIELD(TIO_XNNI0_NI_TAILTO, VC2_DYN, 40, 4) /* established */
FIELD(TIO_XNNI0_NI_TAILTO, VC2_LIMIT, 32, 4) /* established */
FIELD(TIO_XNNI0_NI_TAILTO, VC1_CAP, 28, 4) /* established */
FIELD(TIO_XNNI0_NI_TAILTO, VC1_DYN, 24, 4) /* established */
FIELD(TIO_XNNI0_NI_TAILTO, VC1_LIMIT, 16, 4) /* established */
FIELD(TIO_XNNI0_NI_TAILTO, VC0_CAP, 12, 4) /* established */
FIELD(TIO_XNNI0_NI_TAILTO, VC0_DYN, 8, 4) /* established */
FIELD(TIO_XNNI0_NI_TAILTO, VC0_LIMIT, 0, 4) /* established */

REG64(TIO_XNNI0_NI_TAILTO_SUPPORT, 0x400304f0) /* established */
#define TIO_XNNI0_NI_TAILTO_SUPPORT_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_XNNI0_NI_TAILTO_SUPPORT, INJECT_TAIL_ENABLE, 0, 1) /* established */

REG64(TIO_XNNI0_DEADLCK_FLOW, 0x40030500) /* established */
#define TIO_XNNI0_DEADLCK_FLOW_RSVD 0xf000f000f000f0ull /* established */
FIELD(TIO_XNNI0_DEADLCK_FLOW, VC3_CAP, 60, 4) /* established */
FIELD(TIO_XNNI0_DEADLCK_FLOW, VC3_DYN, 56, 4) /* established */
FIELD(TIO_XNNI0_DEADLCK_FLOW, VC3_LIMIT, 48, 4) /* established */
FIELD(TIO_XNNI0_DEADLCK_FLOW, VC2_CAP, 44, 4) /* established */
FIELD(TIO_XNNI0_DEADLCK_FLOW, VC2_DYN, 40, 4) /* established */
FIELD(TIO_XNNI0_DEADLCK_FLOW, VC2_LIMIT, 32, 4) /* established */
FIELD(TIO_XNNI0_DEADLCK_FLOW, VC1_CAP, 28, 4) /* established */
FIELD(TIO_XNNI0_DEADLCK_FLOW, VC1_DYN, 24, 4) /* established */
FIELD(TIO_XNNI0_DEADLCK_FLOW, VC1_LIMIT, 16, 4) /* established */
FIELD(TIO_XNNI0_DEADLCK_FLOW, VC0_CAP, 12, 4) /* established */
FIELD(TIO_XNNI0_DEADLCK_FLOW, VC0_DYN, 8, 4) /* established */
FIELD(TIO_XNNI0_DEADLCK_FLOW, VC0_LIMIT, 0, 4) /* established */

REG64(TIO_XNNI0_DEADLCK_FLOW_SUPPORT, 0x40030510) /* established */
/* established */
#define TIO_XNNI0_DEADLCK_FLOW_SUPPORT_RSVD 0xfffffffffffffffeull
FIELD(TIO_XNNI0_DEADLCK_FLOW_SUPPORT, FLUSH_ENABLE, 0, 1) /* established */

REG64(TIO_XNNI0_INJECT_AGE, 0x40030520) /* established */
#define TIO_XNNI0_INJECT_AGE_RSVD 0xffffffffffff0000ull /* established */
FIELD(TIO_XNNI0_INJECT_AGE, REPLY_INJECT, 8, 8) /* established */
FIELD(TIO_XNNI0_INJECT_AGE, REQUEST_INJECT, 0, 8) /* established */

REG64(TIO_XNNI0_NETWORK_AGE, 0x40030530) /* established */
#define TIO_XNNI0_NETWORK_AGE_RSVD 0xfffe00fee0e0e0e0ull /* established */
/* established */
FIELD(TIO_XNNI0_NETWORK_AGE, FR_MMR_AGE_THRESHOLD_ENABLE, 48, 1)
FIELD(TIO_XNNI0_NETWORK_AGE, FR_MMR_AGE_THRESHOLD, 40, 8) /* established */
FIELD(TIO_XNNI0_NETWORK_AGE, FR_MMR_FREERUN_ENABLE, 32, 1) /* established */
FIELD(TIO_XNNI0_NETWORK_AGE, FR_MMR_MUX_SEL3, 24, 5) /* established */
FIELD(TIO_XNNI0_NETWORK_AGE, FR_MMR_MUX_SEL2, 16, 5) /* established */
FIELD(TIO_XNNI0_NETWORK_AGE, FR_MMR_MUX_SEL1, 8, 5) /* established */
FIELD(TIO_XNNI0_NETWORK_AGE, FR_MMR_MUX_SEL0, 0, 5) /* established */

REG64(TIO_XNNI0_ARB_CONFIG, 0x40030540) /* established */
#define TIO_XNNI0_ARB_CONFIG_RSVD 0xffffffffffffffecull /* established */
FIELD(TIO_XNNI0_ARB_CONFIG, ENABLE_SYNC_BYPASS_IN, 4, 1) /* established */
FIELD(TIO_XNNI0_ARB_CONFIG, EN_THROT_SRC1, 1, 1) /* established */
FIELD(TIO_XNNI0_ARB_CONFIG, EN_THROT_SRC0, 0, 1) /* established */

REG64(TIO_XNNI0_LOCAL_AGE0, 0x40030550) /* established */
FIELD(TIO_XNNI0_LOCAL_AGE0, AGE_WRAP_SRC1_VC3, 56, 8) /* established */
FIELD(TIO_XNNI0_LOCAL_AGE0, AGE_WRAP_SRC1_VC2, 48, 8) /* established */
FIELD(TIO_XNNI0_LOCAL_AGE0, AGE_WRAP_SRC1_VC1, 40, 8) /* established */
FIELD(TIO_XNNI0_LOCAL_AGE0, AGE_WRAP_SRC1_VC0, 32, 8) /* established */
FIELD(TIO_XNNI0_LOCAL_AGE0, AGE_WRAP_SRC0_VC3, 24, 8) /* established */
FIELD(TIO_XNNI0_LOCAL_AGE0, AGE_WRAP_SRC0_VC2, 16, 8) /* established */
FIELD(TIO_XNNI0_LOCAL_AGE0, AGE_WRAP_SRC0_VC1, 8, 8) /* established */
FIELD(TIO_XNNI0_LOCAL_AGE0, AGE_WRAP_SRC0_VC0, 0, 8) /* established */

REG64(TIO_XNNI0_QUEUE_CNTR, 0x40030570) /* established */
#define TIO_XNNI0_QUEUE_CNTR_RSVD 0xc0c0c0c0c0c0c0c0ull /* established */
FIELD(TIO_XNNI0_QUEUE_CNTR, LAST_USED_VC3, 56, 6) /* established */
FIELD(TIO_XNNI0_QUEUE_CNTR, DYNAMIC_VC3, 48, 6) /* established */
FIELD(TIO_XNNI0_QUEUE_CNTR, LAST_USED_VC2, 40, 6) /* established */
FIELD(TIO_XNNI0_QUEUE_CNTR, DYNAMIC_VC2, 32, 6) /* established */
FIELD(TIO_XNNI0_QUEUE_CNTR, LAST_USED_VC1, 24, 6) /* established */
FIELD(TIO_XNNI0_QUEUE_CNTR, DYNAMIC_VC1, 16, 6) /* established */
FIELD(TIO_XNNI0_QUEUE_CNTR, LAST_USED_VC0, 8, 6) /* established */
FIELD(TIO_XNNI0_QUEUE_CNTR, DYNAMIC_VC0, 0, 6) /* established */

REG64(TIO_XNNI1_TO_IILB_INTRA_FLOW_DEBIT, 0x40030600) /* established */
/* established */
#define TIO_XNNI1_TO_IILB_INTRA_FLOW_DEBIT_RSVD 0xc0c0ffc0c0ff4040ull
FIELD(TIO_XNNI1_TO_IILB_INTRA_FLOW_DEBIT, VC2_CAP, 56, 6) /* established */
FIELD(TIO_XNNI1_TO_IILB_INTRA_FLOW_DEBIT, VC2_DYN, 48, 6) /* established */
FIELD(TIO_XNNI1_TO_IILB_INTRA_FLOW_DEBIT, VC0_CAP, 32, 6) /* established */
FIELD(TIO_XNNI1_TO_IILB_INTRA_FLOW_DEBIT, VC0_DYN, 24, 6) /* established */
/* established */
FIELD(TIO_XNNI1_TO_IILB_INTRA_FLOW_DEBIT, VC2_FORCE_CRED, 15, 1)
FIELD(TIO_XNNI1_TO_IILB_INTRA_FLOW_DEBIT, VC2_WITHHOLD, 8, 6) /* established */
FIELD(TIO_XNNI1_TO_IILB_INTRA_FLOW_DEBIT, VC0_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNNI1_TO_IILB_INTRA_FLOW_DEBIT, VC0_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNNI1_0_INTRANI_FLOW, 0x40030650) /* established */
#define TIO_XNNI1_0_INTRANI_FLOW_RSVD 0xffffffc0c0ffff40ull /* established */
FIELD(TIO_XNNI1_0_INTRANI_FLOW, VC0_CAP, 32, 6) /* established */
FIELD(TIO_XNNI1_0_INTRANI_FLOW, VC0_DYN, 24, 6) /* established */
FIELD(TIO_XNNI1_0_INTRANI_FLOW, DEBIT_VC0_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNNI1_0_INTRANI_FLOW, DEBIT_VC0_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNNI1_1_INTRANI_FLOW, 0x40030660) /* established */
#define TIO_XNNI1_1_INTRANI_FLOW_RSVD 0xffffffc0c0ffff40ull /* established */
FIELD(TIO_XNNI1_1_INTRANI_FLOW, VC1_CAP, 32, 6) /* established */
FIELD(TIO_XNNI1_1_INTRANI_FLOW, VC1_DYN, 24, 6) /* established */
FIELD(TIO_XNNI1_1_INTRANI_FLOW, DEBIT_VC1_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNNI1_1_INTRANI_FLOW, DEBIT_VC1_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNNI1_2_INTRANI_FLOW, 0x40030670) /* established */
#define TIO_XNNI1_2_INTRANI_FLOW_RSVD 0xffffffc0c0ffff40ull /* established */
FIELD(TIO_XNNI1_2_INTRANI_FLOW, VC2_CAP, 32, 6) /* established */
FIELD(TIO_XNNI1_2_INTRANI_FLOW, VC2_DYN, 24, 6) /* established */
FIELD(TIO_XNNI1_2_INTRANI_FLOW, DEBIT_VC2_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNNI1_2_INTRANI_FLOW, DEBIT_VC2_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNNI1_3_INTRANI_FLOW, 0x40030680) /* established */
#define TIO_XNNI1_3_INTRANI_FLOW_RSVD 0xffffffc0c0ffff40ull /* established */
FIELD(TIO_XNNI1_3_INTRANI_FLOW, VC3_CAP, 32, 6) /* established */
FIELD(TIO_XNNI1_3_INTRANI_FLOW, VC3_DYN, 24, 6) /* established */
FIELD(TIO_XNNI1_3_INTRANI_FLOW, DEBIT_VC3_FORCE_CRED, 7, 1) /* established */
FIELD(TIO_XNNI1_3_INTRANI_FLOW, DEBIT_VC3_WITHHOLD, 0, 6) /* established */

REG64(TIO_XNNI1_VCSWITCH_FLOW, 0x40030690) /* established */
#define TIO_XNNI1_VCSWITCH_FLOW_RSVD 0xfffffffffefffffeull /* established */
FIELD(TIO_XNNI1_VCSWITCH_FLOW, IILB_VCFIFO_SWITCH, 24, 1) /* established */
FIELD(TIO_XNNI1_VCSWITCH_FLOW, NI_VCFIFO_DATELINE_SWITCH, 0, 1) /* established */

REG64(TIO_XNNI1_TIMER_REG, 0x400306a0) /* established */
#define TIO_XNNI1_TIMER_REG_RSVD 0xfffffff8ff000000ull /* established */
FIELD(TIO_XNNI1_TIMER_REG, QUEUECNTENABLE_REG, 34, 1) /* established */
FIELD(TIO_XNNI1_TIMER_REG, LINKRESETENABLE_REG, 33, 1) /* established */
FIELD(TIO_XNNI1_TIMER_REG, LINKCLEANUP_REG, 32, 1) /* established */
FIELD(TIO_XNNI1_TIMER_REG, TIMEOUT_REG, 0, 24) /* established */

REG64(TIO_XNNI1_IILB_TAILTO, 0x400306b0) /* established */
#define TIO_XNNI1_IILB_TAILTO_RSVD 0xf000f000f000f0ull /* established */
FIELD(TIO_XNNI1_IILB_TAILTO, VC3_CAP, 60, 4) /* established */
FIELD(TIO_XNNI1_IILB_TAILTO, VC3_DYN, 56, 4) /* established */
FIELD(TIO_XNNI1_IILB_TAILTO, VC3_LIMIT, 48, 4) /* established */
FIELD(TIO_XNNI1_IILB_TAILTO, VC2_CAP, 44, 4) /* established */
FIELD(TIO_XNNI1_IILB_TAILTO, VC2_DYN, 40, 4) /* established */
FIELD(TIO_XNNI1_IILB_TAILTO, VC2_LIMIT, 32, 4) /* established */
FIELD(TIO_XNNI1_IILB_TAILTO, VC1_CAP, 28, 4) /* established */
FIELD(TIO_XNNI1_IILB_TAILTO, VC1_DYN, 24, 4) /* established */
FIELD(TIO_XNNI1_IILB_TAILTO, VC1_LIMIT, 16, 4) /* established */
FIELD(TIO_XNNI1_IILB_TAILTO, VC0_CAP, 12, 4) /* established */
FIELD(TIO_XNNI1_IILB_TAILTO, VC0_DYN, 8, 4) /* established */
FIELD(TIO_XNNI1_IILB_TAILTO, VC0_LIMIT, 0, 4) /* established */

REG64(TIO_XNNI1_NI_TAILTO, 0x400306c0) /* established */
#define TIO_XNNI1_NI_TAILTO_RSVD 0xf000f000f000f0ull /* established */
FIELD(TIO_XNNI1_NI_TAILTO, VC3_CAP, 60, 4) /* established */
FIELD(TIO_XNNI1_NI_TAILTO, VC3_DYN, 56, 4) /* established */
FIELD(TIO_XNNI1_NI_TAILTO, VC3_LIMIT, 48, 4) /* established */
FIELD(TIO_XNNI1_NI_TAILTO, VC2_CAP, 44, 4) /* established */
FIELD(TIO_XNNI1_NI_TAILTO, VC2_DYN, 40, 4) /* established */
FIELD(TIO_XNNI1_NI_TAILTO, VC2_LIMIT, 32, 4) /* established */
FIELD(TIO_XNNI1_NI_TAILTO, VC1_CAP, 28, 4) /* established */
FIELD(TIO_XNNI1_NI_TAILTO, VC1_DYN, 24, 4) /* established */
FIELD(TIO_XNNI1_NI_TAILTO, VC1_LIMIT, 16, 4) /* established */
FIELD(TIO_XNNI1_NI_TAILTO, VC0_CAP, 12, 4) /* established */
FIELD(TIO_XNNI1_NI_TAILTO, VC0_DYN, 8, 4) /* established */
FIELD(TIO_XNNI1_NI_TAILTO, VC0_LIMIT, 0, 4) /* established */

REG64(TIO_XNNI1_NI_TAILTO_SUPPORT, 0x400306f0) /* established */
#define TIO_XNNI1_NI_TAILTO_SUPPORT_RSVD 0xfffffffffffffffeull /* established */
FIELD(TIO_XNNI1_NI_TAILTO_SUPPORT, INJECT_TAIL_ENABLE, 0, 1) /* established */

REG64(TIO_XNNI1_DEADLCK_FLOW, 0x40030700) /* established */
#define TIO_XNNI1_DEADLCK_FLOW_RSVD 0xf000f000f000f0ull /* established */
FIELD(TIO_XNNI1_DEADLCK_FLOW, VC3_CAP, 60, 4) /* established */
FIELD(TIO_XNNI1_DEADLCK_FLOW, VC3_DYN, 56, 4) /* established */
FIELD(TIO_XNNI1_DEADLCK_FLOW, VC3_LIMIT, 48, 4) /* established */
FIELD(TIO_XNNI1_DEADLCK_FLOW, VC2_CAP, 44, 4) /* established */
FIELD(TIO_XNNI1_DEADLCK_FLOW, VC2_DYN, 40, 4) /* established */
FIELD(TIO_XNNI1_DEADLCK_FLOW, VC2_LIMIT, 32, 4) /* established */
FIELD(TIO_XNNI1_DEADLCK_FLOW, VC1_CAP, 28, 4) /* established */
FIELD(TIO_XNNI1_DEADLCK_FLOW, VC1_DYN, 24, 4) /* established */
FIELD(TIO_XNNI1_DEADLCK_FLOW, VC1_LIMIT, 16, 4) /* established */
FIELD(TIO_XNNI1_DEADLCK_FLOW, VC0_CAP, 12, 4) /* established */
FIELD(TIO_XNNI1_DEADLCK_FLOW, VC0_DYN, 8, 4) /* established */
FIELD(TIO_XNNI1_DEADLCK_FLOW, VC0_LIMIT, 0, 4) /* established */

REG64(TIO_XNNI1_DEADLCK_FLOW_SUPPORT, 0x40030710) /* established */
/* established */
#define TIO_XNNI1_DEADLCK_FLOW_SUPPORT_RSVD 0xfffffffffffffffeull
FIELD(TIO_XNNI1_DEADLCK_FLOW_SUPPORT, FLUSH_ENABLE, 0, 1) /* established */

REG64(TIO_XNNI1_INJECT_AGE, 0x40030720) /* established */
#define TIO_XNNI1_INJECT_AGE_RSVD 0xffffffffffff0000ull /* established */
FIELD(TIO_XNNI1_INJECT_AGE, REPLY_INJECT, 8, 8) /* established */
FIELD(TIO_XNNI1_INJECT_AGE, REQUEST_INJECT, 0, 8) /* established */

REG64(TIO_XNNI1_NETWORK_AGE, 0x40030730) /* established */
#define TIO_XNNI1_NETWORK_AGE_RSVD 0xfffe00fee0e0e0e0ull /* established */
/* established */
FIELD(TIO_XNNI1_NETWORK_AGE, FR_MMR_AGE_THRESHOLD_ENABLE, 48, 1)
FIELD(TIO_XNNI1_NETWORK_AGE, FR_MMR_AGE_THRESHOLD, 40, 8) /* established */
FIELD(TIO_XNNI1_NETWORK_AGE, FR_MMR_FREERUN_ENABLE, 32, 1) /* established */
FIELD(TIO_XNNI1_NETWORK_AGE, FR_MMR_MUX_SEL3, 24, 5) /* established */
FIELD(TIO_XNNI1_NETWORK_AGE, FR_MMR_MUX_SEL2, 16, 5) /* established */
FIELD(TIO_XNNI1_NETWORK_AGE, FR_MMR_MUX_SEL1, 8, 5) /* established */
FIELD(TIO_XNNI1_NETWORK_AGE, FR_MMR_MUX_SEL0, 0, 5) /* established */

REG64(TIO_XNNI1_ARB_CONFIG, 0x40030740) /* established */
#define TIO_XNNI1_ARB_CONFIG_RSVD 0xffffffffffffffecull /* established */
FIELD(TIO_XNNI1_ARB_CONFIG, ENABLE_SYNC_BYPASS_IN, 4, 1) /* established */
FIELD(TIO_XNNI1_ARB_CONFIG, EN_THROT_SRC1, 1, 1) /* established */
FIELD(TIO_XNNI1_ARB_CONFIG, EN_THROT_SRC0, 0, 1) /* established */

REG64(TIO_XNNI1_LOCAL_AGE0, 0x40030750) /* established */
FIELD(TIO_XNNI1_LOCAL_AGE0, AGE_WRAP_SRC1_VC3, 56, 8) /* established */
FIELD(TIO_XNNI1_LOCAL_AGE0, AGE_WRAP_SRC1_VC2, 48, 8) /* established */
FIELD(TIO_XNNI1_LOCAL_AGE0, AGE_WRAP_SRC1_VC1, 40, 8) /* established */
FIELD(TIO_XNNI1_LOCAL_AGE0, AGE_WRAP_SRC1_VC0, 32, 8) /* established */
FIELD(TIO_XNNI1_LOCAL_AGE0, AGE_WRAP_SRC0_VC3, 24, 8) /* established */
FIELD(TIO_XNNI1_LOCAL_AGE0, AGE_WRAP_SRC0_VC2, 16, 8) /* established */
FIELD(TIO_XNNI1_LOCAL_AGE0, AGE_WRAP_SRC0_VC1, 8, 8) /* established */
FIELD(TIO_XNNI1_LOCAL_AGE0, AGE_WRAP_SRC0_VC0, 0, 8) /* established */

REG64(TIO_XNNI1_QUEUE_CNTR, 0x40030770) /* established */
#define TIO_XNNI1_QUEUE_CNTR_RSVD 0xc0c0c0c0c0c0c0c0ull /* established */
FIELD(TIO_XNNI1_QUEUE_CNTR, LAST_USED_VC3, 56, 6) /* established */
FIELD(TIO_XNNI1_QUEUE_CNTR, DYNAMIC_VC3, 48, 6) /* established */
FIELD(TIO_XNNI1_QUEUE_CNTR, LAST_USED_VC2, 40, 6) /* established */
FIELD(TIO_XNNI1_QUEUE_CNTR, DYNAMIC_VC2, 32, 6) /* established */
FIELD(TIO_XNNI1_QUEUE_CNTR, LAST_USED_VC1, 24, 6) /* established */
FIELD(TIO_XNNI1_QUEUE_CNTR, DYNAMIC_VC1, 16, 6) /* established */
FIELD(TIO_XNNI1_QUEUE_CNTR, LAST_USED_VC0, 8, 6) /* established */
FIELD(TIO_XNNI1_QUEUE_CNTR, DYNAMIC_VC0, 0, 6) /* established */

REG64(TIO_XN_DEBUG_SEL, 0x40031000) /* established */
#define TIO_XN_DEBUG_SEL_RSVD 0x888888888888888ull /* established */
FIELD(TIO_XN_DEBUG_SEL, TRIGGER_ENABLE, 63, 1) /* established */
FIELD(TIO_XN_DEBUG_SEL, NIBBLE7_NIBBLE_SEL, 60, 3) /* established */
FIELD(TIO_XN_DEBUG_SEL, NIBBLE7_RLM_SEL, 56, 3) /* established */
FIELD(TIO_XN_DEBUG_SEL, NIBBLE6_NIBBLE_SEL, 52, 3) /* established */
FIELD(TIO_XN_DEBUG_SEL, NIBBLE6_RLM_SEL, 48, 3) /* established */
FIELD(TIO_XN_DEBUG_SEL, NIBBLE5_NIBBLE_SEL, 44, 3) /* established */
FIELD(TIO_XN_DEBUG_SEL, NIBBLE5_RLM_SEL, 40, 3) /* established */
FIELD(TIO_XN_DEBUG_SEL, NIBBLE4_NIBBLE_SEL, 36, 3) /* established */
FIELD(TIO_XN_DEBUG_SEL, NIBBLE4_RLM_SEL, 32, 3) /* established */
FIELD(TIO_XN_DEBUG_SEL, NIBBLE3_NIBBLE_SEL, 28, 3) /* established */
FIELD(TIO_XN_DEBUG_SEL, NIBBLE3_RLM_SEL, 24, 3) /* established */
FIELD(TIO_XN_DEBUG_SEL, NIBBLE2_NIBBLE_SEL, 20, 3) /* established */
FIELD(TIO_XN_DEBUG_SEL, NIBBLE2_RLM_SEL, 16, 3) /* established */
FIELD(TIO_XN_DEBUG_SEL, NIBBLE1_NIBBLE_SEL, 12, 3) /* established */
FIELD(TIO_XN_DEBUG_SEL, NIBBLE1_RLM_SEL, 8, 3) /* established */
FIELD(TIO_XN_DEBUG_SEL, NIBBLE0_NIBBLE_SEL, 4, 3) /* established */
FIELD(TIO_XN_DEBUG_SEL, NIBBLE0_RLM_SEL, 0, 3) /* established */

REG64(TIO_XN_DEBUG_TRIG_SEL, 0x40031020) /* established */
#define TIO_XN_DEBUG_TRIG_SEL_RSVD 0x8888888888888888ull /* established */
FIELD(TIO_XN_DEBUG_TRIG_SEL, TRIGGER7_NIBBLE_SEL, 60, 3) /* established */
FIELD(TIO_XN_DEBUG_TRIG_SEL, TRIGGER7_RLM_SEL, 56, 3) /* established */
FIELD(TIO_XN_DEBUG_TRIG_SEL, TRIGGER6_NIBBLE_SEL, 52, 3) /* established */
FIELD(TIO_XN_DEBUG_TRIG_SEL, TRIGGER6_RLM_SEL, 48, 3) /* established */
FIELD(TIO_XN_DEBUG_TRIG_SEL, TRIGGER5_NIBBLE_SEL, 44, 3) /* established */
FIELD(TIO_XN_DEBUG_TRIG_SEL, TRIGGER5_RLM_SEL, 40, 3) /* established */
FIELD(TIO_XN_DEBUG_TRIG_SEL, TRIGGER4_NIBBLE_SEL, 36, 3) /* established */
FIELD(TIO_XN_DEBUG_TRIG_SEL, TRIGGER4_RLM_SEL, 32, 3) /* established */
FIELD(TIO_XN_DEBUG_TRIG_SEL, TRIGGER3_NIBBLE_SEL, 28, 3) /* established */
FIELD(TIO_XN_DEBUG_TRIG_SEL, TRIGGER3_RLM_SEL, 24, 3) /* established */
FIELD(TIO_XN_DEBUG_TRIG_SEL, TRIGGER2_NIBBLE_SEL, 20, 3) /* established */
FIELD(TIO_XN_DEBUG_TRIG_SEL, TRIGGER2_RLM_SEL, 16, 3) /* established */
FIELD(TIO_XN_DEBUG_TRIG_SEL, TRIGGER1_NIBBLE_SEL, 12, 3) /* established */
FIELD(TIO_XN_DEBUG_TRIG_SEL, TRIGGER1_RLM_SEL, 8, 3) /* established */
FIELD(TIO_XN_DEBUG_TRIG_SEL, TRIGGER0_NIBBLE_SEL, 4, 3) /* established */
FIELD(TIO_XN_DEBUG_TRIG_SEL, TRIGGER0_RLM_SEL, 0, 3) /* established */

REG64(TIO_XN_TRIGGER_COMPARE, 0x40031040) /* established */
#define TIO_XN_TRIGGER_COMPARE_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_XN_TRIGGER_COMPARE, MASK, 0, 32) /* established */

REG64(TIO_XN_TRIGGER_DATA, 0x40031050) /* established */
#define TIO_XN_TRIGGER_DATA_RSVD 0xffffffff00000000ull /* established */
FIELD(TIO_XN_TRIGGER_DATA, COMPARE_PATTERN, 0, 32) /* established */

REG64(TIO_XN_IILB_DEBUG_SEL, 0x40031060) /* established */
#define TIO_XN_IILB_DEBUG_SEL_RSVD 0x8888888888888888ull /* established */
FIELD(TIO_XN_IILB_DEBUG_SEL, NIBBLE7_NIBBLE_SEL, 60, 3) /* established */
FIELD(TIO_XN_IILB_DEBUG_SEL, NIBBLE7_INPUT_SEL, 56, 3) /* established */
FIELD(TIO_XN_IILB_DEBUG_SEL, NIBBLE6_NIBBLE_SEL, 52, 3) /* established */
FIELD(TIO_XN_IILB_DEBUG_SEL, NIBBLE6_INPUT_SEL, 48, 3) /* established */
FIELD(TIO_XN_IILB_DEBUG_SEL, NIBBLE5_NIBBLE_SEL, 44, 3) /* established */
FIELD(TIO_XN_IILB_DEBUG_SEL, NIBBLE5_INPUT_SEL, 40, 3) /* established */
FIELD(TIO_XN_IILB_DEBUG_SEL, NIBBLE4_NIBBLE_SEL, 36, 3) /* established */
FIELD(TIO_XN_IILB_DEBUG_SEL, NIBBLE4_INPUT_SEL, 32, 3) /* established */
FIELD(TIO_XN_IILB_DEBUG_SEL, NIBBLE3_NIBBLE_SEL, 28, 3) /* established */
FIELD(TIO_XN_IILB_DEBUG_SEL, NIBBLE3_INPUT_SEL, 24, 3) /* established */
FIELD(TIO_XN_IILB_DEBUG_SEL, NIBBLE2_NIBBLE_SEL, 20, 3) /* established */
FIELD(TIO_XN_IILB_DEBUG_SEL, NIBBLE2_INPUT_SEL, 16, 3) /* established */
FIELD(TIO_XN_IILB_DEBUG_SEL, NIBBLE1_NIBBLE_SEL, 12, 3) /* established */
FIELD(TIO_XN_IILB_DEBUG_SEL, NIBBLE1_INPUT_SEL, 8, 3) /* established */
FIELD(TIO_XN_IILB_DEBUG_SEL, NIBBLE0_NIBBLE_SEL, 4, 3) /* established */
FIELD(TIO_XN_IILB_DEBUG_SEL, NIBBLE0_INPUT_SEL, 0, 3) /* established */

REG64(TIO_XN_NI0_DEBUG_SEL, 0x400310c0) /* established */
#define TIO_XN_NI0_DEBUG_SEL_RSVD 0x8888888888888888ull /* established */
FIELD(TIO_XN_NI0_DEBUG_SEL, NIBBLE7_NIBBLE_SEL, 60, 3) /* established */
FIELD(TIO_XN_NI0_DEBUG_SEL, NIBBLE7_INPUT_SEL, 56, 3) /* established */
FIELD(TIO_XN_NI0_DEBUG_SEL, NIBBLE6_NIBBLE_SEL, 52, 3) /* established */
FIELD(TIO_XN_NI0_DEBUG_SEL, NIBBLE6_INPUT_SEL, 48, 3) /* established */
FIELD(TIO_XN_NI0_DEBUG_SEL, NIBBLE5_NIBBLE_SEL, 44, 3) /* established */
FIELD(TIO_XN_NI0_DEBUG_SEL, NIBBLE5_INPUT_SEL, 40, 3) /* established */
FIELD(TIO_XN_NI0_DEBUG_SEL, NIBBLE4_NIBBLE_SEL, 36, 3) /* established */
FIELD(TIO_XN_NI0_DEBUG_SEL, NIBBLE4_INPUT_SEL, 32, 3) /* established */
FIELD(TIO_XN_NI0_DEBUG_SEL, NIBBLE3_NIBBLE_SEL, 28, 3) /* established */
FIELD(TIO_XN_NI0_DEBUG_SEL, NIBBLE3_INPUT_SEL, 24, 3) /* established */
FIELD(TIO_XN_NI0_DEBUG_SEL, NIBBLE2_NIBBLE_SEL, 20, 3) /* established */
FIELD(TIO_XN_NI0_DEBUG_SEL, NIBBLE2_INPUT_SEL, 16, 3) /* established */
FIELD(TIO_XN_NI0_DEBUG_SEL, NIBBLE1_NIBBLE_SEL, 12, 3) /* established */
FIELD(TIO_XN_NI0_DEBUG_SEL, NIBBLE1_INPUT_SEL, 8, 3) /* established */
FIELD(TIO_XN_NI0_DEBUG_SEL, NIBBLE0_NIBBLE_SEL, 4, 3) /* established */
FIELD(TIO_XN_NI0_DEBUG_SEL, NIBBLE0_INPUT_SEL, 0, 3) /* established */

REG64(TIO_XN_NI1_DEBUG_SEL, 0x400310e0) /* established */
#define TIO_XN_NI1_DEBUG_SEL_RSVD 0x8888888888888888ull /* established */
FIELD(TIO_XN_NI1_DEBUG_SEL, NIBBLE7_NIBBLE_SEL, 60, 3) /* established */
FIELD(TIO_XN_NI1_DEBUG_SEL, NIBBLE7_INPUT_SEL, 56, 3) /* established */
FIELD(TIO_XN_NI1_DEBUG_SEL, NIBBLE6_NIBBLE_SEL, 52, 3) /* established */
FIELD(TIO_XN_NI1_DEBUG_SEL, NIBBLE6_INPUT_SEL, 48, 3) /* established */
FIELD(TIO_XN_NI1_DEBUG_SEL, NIBBLE5_NIBBLE_SEL, 44, 3) /* established */
FIELD(TIO_XN_NI1_DEBUG_SEL, NIBBLE5_INPUT_SEL, 40, 3) /* established */
FIELD(TIO_XN_NI1_DEBUG_SEL, NIBBLE4_NIBBLE_SEL, 36, 3) /* established */
FIELD(TIO_XN_NI1_DEBUG_SEL, NIBBLE4_INPUT_SEL, 32, 3) /* established */
FIELD(TIO_XN_NI1_DEBUG_SEL, NIBBLE3_NIBBLE_SEL, 28, 3) /* established */
FIELD(TIO_XN_NI1_DEBUG_SEL, NIBBLE3_INPUT_SEL, 24, 3) /* established */
FIELD(TIO_XN_NI1_DEBUG_SEL, NIBBLE2_NIBBLE_SEL, 20, 3) /* established */
FIELD(TIO_XN_NI1_DEBUG_SEL, NIBBLE2_INPUT_SEL, 16, 3) /* established */
FIELD(TIO_XN_NI1_DEBUG_SEL, NIBBLE1_NIBBLE_SEL, 12, 3) /* established */
FIELD(TIO_XN_NI1_DEBUG_SEL, NIBBLE1_INPUT_SEL, 8, 3) /* established */
FIELD(TIO_XN_NI1_DEBUG_SEL, NIBBLE0_NIBBLE_SEL, 4, 3) /* established */
FIELD(TIO_XN_NI1_DEBUG_SEL, NIBBLE0_INPUT_SEL, 0, 3) /* established */

REG64(TIO_XN_IILB_LB_CMP_EXP_DATA0, 0x40031100) /* established */
FIELD(TIO_XN_IILB_LB_CMP_EXP_DATA0, DATA, 0, 64) /* established */

REG64(TIO_XN_IILB_LB_CMP_EXP_DATA1, 0x40031110) /* established */
FIELD(TIO_XN_IILB_LB_CMP_EXP_DATA1, DATA, 0, 64) /* established */

REG64(TIO_XN_IILB_LB_CMP_ENABLE0, 0x40031120) /* established */
FIELD(TIO_XN_IILB_LB_CMP_ENABLE0, ENABLE, 0, 64) /* established */

REG64(TIO_XN_IILB_LB_CMP_ENABLE1, 0x40031130) /* established */
FIELD(TIO_XN_IILB_LB_CMP_ENABLE1, ENABLE, 0, 64) /* established */

REG64(TIO_XN_IILB_II_CMP_EXP_DATA0, 0x40031140) /* established */
FIELD(TIO_XN_IILB_II_CMP_EXP_DATA0, DATA, 0, 64) /* established */

REG64(TIO_XN_IILB_II_CMP_EXP_DATA1, 0x40031150) /* established */
FIELD(TIO_XN_IILB_II_CMP_EXP_DATA1, DATA, 0, 64) /* established */

REG64(TIO_XN_IILB_II_CMP_ENABLE0, 0x40031160) /* established */
FIELD(TIO_XN_IILB_II_CMP_ENABLE0, ENABLE, 0, 64) /* established */

REG64(TIO_XN_IILB_II_CMP_ENABLE1, 0x40031170) /* established */
FIELD(TIO_XN_IILB_II_CMP_ENABLE1, ENABLE, 0, 64) /* established */

REG64(TIO_XN_IILB_NI0_CMP_EXP_DATA0, 0x40031280) /* established */
FIELD(TIO_XN_IILB_NI0_CMP_EXP_DATA0, DATA, 0, 64) /* established */

REG64(TIO_XN_IILB_NI0_CMP_EXP_DATA1, 0x40031290) /* established */
FIELD(TIO_XN_IILB_NI0_CMP_EXP_DATA1, DATA, 0, 64) /* established */

REG64(TIO_XN_IILB_NI0_CMP_ENABLE0, 0x400312a0) /* established */
FIELD(TIO_XN_IILB_NI0_CMP_ENABLE0, ENABLE, 0, 64) /* established */

REG64(TIO_XN_IILB_NI0_CMP_ENABLE1, 0x400312b0) /* established */
FIELD(TIO_XN_IILB_NI0_CMP_ENABLE1, ENABLE, 0, 64) /* established */

REG64(TIO_XN_IILB_NI1_CMP_EXP_DATA0, 0x400312c0) /* established */
FIELD(TIO_XN_IILB_NI1_CMP_EXP_DATA0, DATA, 0, 64) /* established */

REG64(TIO_XN_IILB_NI1_CMP_EXP_DATA1, 0x400312d0) /* established */
FIELD(TIO_XN_IILB_NI1_CMP_EXP_DATA1, DATA, 0, 64) /* established */

REG64(TIO_XN_IILB_NI1_CMP_ENABLE0, 0x400312e0) /* established */
FIELD(TIO_XN_IILB_NI1_CMP_ENABLE0, ENABLE, 0, 64) /* established */

REG64(TIO_XN_IILB_NI1_CMP_ENABLE1, 0x400312f0) /* established */
FIELD(TIO_XN_IILB_NI1_CMP_ENABLE1, ENABLE, 0, 64) /* established */

REG64(TIO_XN_NI0_IILB_CMP_EXP_DATA0, 0x40031700) /* established */
FIELD(TIO_XN_NI0_IILB_CMP_EXP_DATA0, DATA, 0, 64) /* established */

REG64(TIO_XN_NI0_IILB_CMP_EXP_DATA1, 0x40031710) /* established */
FIELD(TIO_XN_NI0_IILB_CMP_EXP_DATA1, DATA, 0, 64) /* established */

REG64(TIO_XN_NI0_IILB_CMP_ENABLE0, 0x40031720) /* established */
FIELD(TIO_XN_NI0_IILB_CMP_ENABLE0, ENABLE, 0, 64) /* established */

REG64(TIO_XN_NI0_IILB_CMP_ENABLE1, 0x40031730) /* established */
FIELD(TIO_XN_NI0_IILB_CMP_ENABLE1, ENABLE, 0, 64) /* established */

REG64(TIO_XN_NI0_NI_CMP_EXP_DATA0, 0x400317c0) /* established */
FIELD(TIO_XN_NI0_NI_CMP_EXP_DATA0, DATA, 0, 64) /* established */

REG64(TIO_XN_NI0_NI_CMP_EXP_DATA1, 0x400317d0) /* established */
FIELD(TIO_XN_NI0_NI_CMP_EXP_DATA1, DATA, 0, 64) /* established */

REG64(TIO_XN_NI0_NI_CMP_ENABLE0, 0x400317e0) /* established */
FIELD(TIO_XN_NI0_NI_CMP_ENABLE0, ENABLE, 0, 64) /* established */

REG64(TIO_XN_NI0_NI_CMP_ENABLE1, 0x400317f0) /* established */
FIELD(TIO_XN_NI0_NI_CMP_ENABLE1, ENABLE, 0, 64) /* established */

REG64(TIO_XN_NI0_LLP_CMP_EXP_DATA0, 0x40031800) /* established */
FIELD(TIO_XN_NI0_LLP_CMP_EXP_DATA0, DATA, 0, 64) /* established */

REG64(TIO_XN_NI0_LLP_CMP_EXP_DATA1, 0x40031810) /* established */
FIELD(TIO_XN_NI0_LLP_CMP_EXP_DATA1, DATA, 0, 64) /* established */

REG64(TIO_XN_NI0_LLP_CMP_ENABLE0, 0x40031820) /* established */
FIELD(TIO_XN_NI0_LLP_CMP_ENABLE0, ENABLE, 0, 64) /* established */

REG64(TIO_XN_NI0_LLP_CMP_ENABLE1, 0x40031830) /* established */
FIELD(TIO_XN_NI0_LLP_CMP_ENABLE1, ENABLE, 0, 64) /* established */

REG64(TIO_XN_NI1_IILB_CMP_EXP_DATA0, 0x40031900) /* established */
FIELD(TIO_XN_NI1_IILB_CMP_EXP_DATA0, DATA, 0, 64) /* established */

REG64(TIO_XN_NI1_IILB_CMP_EXP_DATA1, 0x40031910) /* established */
FIELD(TIO_XN_NI1_IILB_CMP_EXP_DATA1, DATA, 0, 64) /* established */

REG64(TIO_XN_NI1_IILB_CMP_ENABLE0, 0x40031920) /* established */
FIELD(TIO_XN_NI1_IILB_CMP_ENABLE0, ENABLE, 0, 64) /* established */

REG64(TIO_XN_NI1_IILB_CMP_ENABLE1, 0x40031930) /* established */
FIELD(TIO_XN_NI1_IILB_CMP_ENABLE1, ENABLE, 0, 64) /* established */

REG64(TIO_XN_NI1_NI_CMP_EXP_DATA0, 0x400319c0) /* established */
FIELD(TIO_XN_NI1_NI_CMP_EXP_DATA0, DATA, 0, 64) /* established */

REG64(TIO_XN_NI1_NI_CMP_EXP_DATA1, 0x400319d0) /* established */
FIELD(TIO_XN_NI1_NI_CMP_EXP_DATA1, DATA, 0, 64) /* established */

REG64(TIO_XN_NI1_NI_CMP_ENABLE0, 0x400319e0) /* established */
FIELD(TIO_XN_NI1_NI_CMP_ENABLE0, ENABLE, 0, 64) /* established */

REG64(TIO_XN_NI1_NI_CMP_ENABLE1, 0x400319f0) /* established */
FIELD(TIO_XN_NI1_NI_CMP_ENABLE1, ENABLE, 0, 64) /* established */

REG64(TIO_XN_NI1_LLP_CMP_EXP_DATA0, 0x40031a00) /* established */
FIELD(TIO_XN_NI1_LLP_CMP_EXP_DATA0, DATA, 0, 64) /* established */

REG64(TIO_XN_NI1_LLP_CMP_EXP_DATA1, 0x40031a10) /* established */
FIELD(TIO_XN_NI1_LLP_CMP_EXP_DATA1, DATA, 0, 64) /* established */

REG64(TIO_XN_NI1_LLP_CMP_ENABLE0, 0x40031a20) /* established */
FIELD(TIO_XN_NI1_LLP_CMP_ENABLE0, ENABLE, 0, 64) /* established */

REG64(TIO_XN_NI1_LLP_CMP_ENABLE1, 0x40031a30) /* established */
FIELD(TIO_XN_NI1_LLP_CMP_ENABLE1, ENABLE, 0, 64) /* established */

REG64(TIO_XN_ERROR_SUMMARY, 0x40040000) /* established */
#define TIO_XN_ERROR_SUMMARY_RSVD 0xffffffffff820202ull /* established */
FIELD(TIO_XN_ERROR_SUMMARY, IILB_CHIPLET_OR_LUT, 22, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY, IILB_FIFO_UNDERFLOW, 21, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY, IILB_FIFO_OVERFLOW, 20, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY, IILB_CREDIT_UNDERFLOW, 19, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY, IILB_CREDIT_OVERFLOW, 18, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY, IILB_DEBIT_OVERFLOW, 16, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY, NI1_LLP_ERROR, 15, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY, NI1_PIPE_ERROR, 14, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY, NI1_FIFO_UNDERFLOW, 13, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY, NI1_FIFO_OVERFLOW, 12, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY, NI1_CREDIT_UNDERFLOW, 11, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY, NI1_CREDIT_OVERFLOW, 10, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY, NI1_DEBIT_OVERFLOW, 8, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY, NI0_LLP_ERROR, 7, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY, NI0_PIPE_ERROR, 6, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY, NI0_FIFO_UNDERFLOW, 5, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY, NI0_FIFO_OVERFLOW, 4, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY, NI0_CREDIT_UNDERFLOW, 3, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY, NI0_CREDIT_OVERFLOW, 2, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY, NI0_DEBIT_OVERFLOW, 0, 1) /* established */

REG64(TIO_XN_ERROR_SUMMARY_ALIAS, 0x40040008) /* established */
#define TIO_XN_ERROR_SUMMARY_ALIAS_RSVD 0xffffffffff820202ull /* established */
FIELD(TIO_XN_ERROR_SUMMARY_ALIAS, IILB_CHIPLET_OR_LUT, 22, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY_ALIAS, IILB_FIFO_UNDERFLOW, 21, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY_ALIAS, IILB_FIFO_OVERFLOW, 20, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY_ALIAS, IILB_CREDIT_UNDERFLOW, 19, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY_ALIAS, IILB_CREDIT_OVERFLOW, 18, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY_ALIAS, IILB_DEBIT_OVERFLOW, 16, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY_ALIAS, NI1_LLP_ERROR, 15, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY_ALIAS, NI1_PIPE_ERROR, 14, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY_ALIAS, NI1_FIFO_UNDERFLOW, 13, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY_ALIAS, NI1_FIFO_OVERFLOW, 12, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY_ALIAS, NI1_CREDIT_UNDERFLOW, 11, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY_ALIAS, NI1_CREDIT_OVERFLOW, 10, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY_ALIAS, NI1_DEBIT_OVERFLOW, 8, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY_ALIAS, NI0_LLP_ERROR, 7, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY_ALIAS, NI0_PIPE_ERROR, 6, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY_ALIAS, NI0_FIFO_UNDERFLOW, 5, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY_ALIAS, NI0_FIFO_OVERFLOW, 4, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY_ALIAS, NI0_CREDIT_UNDERFLOW, 3, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY_ALIAS, NI0_CREDIT_OVERFLOW, 2, 1) /* established */
FIELD(TIO_XN_ERROR_SUMMARY_ALIAS, NI0_DEBIT_OVERFLOW, 0, 1) /* established */

REG64(TIO_XN_ERROR_OVERFLOW, 0x40040020) /* established */
#define TIO_XN_ERROR_OVERFLOW_RSVD 0xffffffffff820202ull /* established */
FIELD(TIO_XN_ERROR_OVERFLOW, IILB_CHIPLET_OR_LUT, 22, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW, IILB_FIFO_UNDERFLOW, 21, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW, IILB_FIFO_OVERFLOW, 20, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW, IILB_CREDIT_UNDERFLOW, 19, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW, IILB_CREDIT_OVERFLOW, 18, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW, IILB_DEBIT_OVERFLOW, 16, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW, NI1_LLP_ERROR, 15, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW, NI1_PIPE_ERROR, 14, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW, NI1_FIFO_UNDERFLOW, 13, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW, NI1_FIFO_OVERFLOW, 12, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW, NI1_CREDIT_UNDERFLOW, 11, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW, NI1_CREDIT_OVERFLOW, 10, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW, NI1_DEBIT_OVERFLOW, 8, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW, NI0_LLP_ERROR, 7, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW, NI0_PIPE_ERROR, 6, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW, NI0_FIFO_UNDERFLOW, 5, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW, NI0_FIFO_OVERFLOW, 4, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW, NI0_CREDIT_UNDERFLOW, 3, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW, NI0_CREDIT_OVERFLOW, 2, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW, NI0_DEBIT_OVERFLOW, 0, 1) /* established */

REG64(TIO_XN_ERROR_OVERFLOW_ALIAS, 0x40040028) /* established */
#define TIO_XN_ERROR_OVERFLOW_ALIAS_RSVD 0xffffffffff820202ull /* established */
FIELD(TIO_XN_ERROR_OVERFLOW_ALIAS, IILB_CHIPLET_OR_LUT, 22, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW_ALIAS, IILB_FIFO_UNDERFLOW, 21, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW_ALIAS, IILB_FIFO_OVERFLOW, 20, 1) /* established */
/* established */
FIELD(TIO_XN_ERROR_OVERFLOW_ALIAS, IILB_CREDIT_UNDERFLOW, 19, 1)
FIELD(TIO_XN_ERROR_OVERFLOW_ALIAS, IILB_CREDIT_OVERFLOW, 18, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW_ALIAS, IILB_DEBIT_OVERFLOW, 16, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW_ALIAS, NI1_LLP_ERROR, 15, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW_ALIAS, NI1_PIPE_ERROR, 14, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW_ALIAS, NI1_FIFO_UNDERFLOW, 13, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW_ALIAS, NI1_FIFO_OVERFLOW, 12, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW_ALIAS, NI1_CREDIT_UNDERFLOW, 11, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW_ALIAS, NI1_CREDIT_OVERFLOW, 10, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW_ALIAS, NI1_DEBIT_OVERFLOW, 8, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW_ALIAS, NI0_LLP_ERROR, 7, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW_ALIAS, NI0_PIPE_ERROR, 6, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW_ALIAS, NI0_FIFO_UNDERFLOW, 5, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW_ALIAS, NI0_FIFO_OVERFLOW, 4, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW_ALIAS, NI0_CREDIT_UNDERFLOW, 3, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW_ALIAS, NI0_CREDIT_OVERFLOW, 2, 1) /* established */
FIELD(TIO_XN_ERROR_OVERFLOW_ALIAS, NI0_DEBIT_OVERFLOW, 0, 1) /* established */

REG64(TIO_XN_ERROR_MASK, 0x40040040) /* established */
#define TIO_XN_ERROR_MASK_RSVD 0xffffffffff820202ull /* established */
FIELD(TIO_XN_ERROR_MASK, IILB_CHIPLET_OR_LUT, 22, 1) /* established */
FIELD(TIO_XN_ERROR_MASK, IILB_FIFO_UNDERFLOW, 21, 1) /* established */
FIELD(TIO_XN_ERROR_MASK, IILB_FIFO_OVERFLOW, 20, 1) /* established */
FIELD(TIO_XN_ERROR_MASK, IILB_CREDIT_UNDERFLOW, 19, 1) /* established */
FIELD(TIO_XN_ERROR_MASK, IILB_CREDIT_OVERFLOW, 18, 1) /* established */
FIELD(TIO_XN_ERROR_MASK, IILB_DEBIT_OVERFLOW, 16, 1) /* established */
FIELD(TIO_XN_ERROR_MASK, NI1_LLP_ERROR, 15, 1) /* established */
FIELD(TIO_XN_ERROR_MASK, NI1_PIPE_ERROR, 14, 1) /* established */
FIELD(TIO_XN_ERROR_MASK, NI1_FIFO_UNDERFLOW, 13, 1) /* established */
FIELD(TIO_XN_ERROR_MASK, NI1_FIFO_OVERFLOW, 12, 1) /* established */
FIELD(TIO_XN_ERROR_MASK, NI1_CREDIT_UNDERFLOW, 11, 1) /* established */
FIELD(TIO_XN_ERROR_MASK, NI1_CREDIT_OVERFLOW, 10, 1) /* established */
FIELD(TIO_XN_ERROR_MASK, NI1_DEBIT_OVERFLOW, 8, 1) /* established */
FIELD(TIO_XN_ERROR_MASK, NI0_LLP_ERROR, 7, 1) /* established */
FIELD(TIO_XN_ERROR_MASK, NI0_PIPE_ERROR, 6, 1) /* established */
FIELD(TIO_XN_ERROR_MASK, NI0_FIFO_UNDERFLOW, 5, 1) /* established */
FIELD(TIO_XN_ERROR_MASK, NI0_FIFO_OVERFLOW, 4, 1) /* established */
FIELD(TIO_XN_ERROR_MASK, NI0_CREDIT_UNDERFLOW, 3, 1) /* established */
FIELD(TIO_XN_ERROR_MASK, NI0_CREDIT_OVERFLOW, 2, 1) /* established */
FIELD(TIO_XN_ERROR_MASK, NI0_DEBIT_OVERFLOW, 0, 1) /* established */

REG64(TIO_XN_FIRST_ERROR, 0x40040060) /* established */
#define TIO_XN_FIRST_ERROR_RSVD 0xffffffffff820202ull /* established */
FIELD(TIO_XN_FIRST_ERROR, IILB_CHIPLET_OR_LUT, 22, 1) /* established */
FIELD(TIO_XN_FIRST_ERROR, IILB_FIFO_UNDERFLOW, 21, 1) /* established */
FIELD(TIO_XN_FIRST_ERROR, IILB_FIFO_OVERFLOW, 20, 1) /* established */
FIELD(TIO_XN_FIRST_ERROR, IILB_CREDIT_UNDERFLOW, 19, 1) /* established */
FIELD(TIO_XN_FIRST_ERROR, IILB_CREDIT_OVERFLOW, 18, 1) /* established */
FIELD(TIO_XN_FIRST_ERROR, IILB_DEBIT_OVERFLOW, 16, 1) /* established */
FIELD(TIO_XN_FIRST_ERROR, NI1_LLP_ERROR, 15, 1) /* established */
FIELD(TIO_XN_FIRST_ERROR, NI1_PIPE_ERROR, 14, 1) /* established */
FIELD(TIO_XN_FIRST_ERROR, NI1_FIFO_UNDERFLOW, 13, 1) /* established */
FIELD(TIO_XN_FIRST_ERROR, NI1_FIFO_OVERFLOW, 12, 1) /* established */
FIELD(TIO_XN_FIRST_ERROR, NI1_CREDIT_UNDERFLOW, 11, 1) /* established */
FIELD(TIO_XN_FIRST_ERROR, NI1_CREDIT_OVERFLOW, 10, 1) /* established */
FIELD(TIO_XN_FIRST_ERROR, NI1_DEBIT_OVERFLOW, 8, 1) /* established */
FIELD(TIO_XN_FIRST_ERROR, NI0_LLP_ERROR, 7, 1) /* established */
FIELD(TIO_XN_FIRST_ERROR, NI0_PIPE_ERROR, 6, 1) /* established */
FIELD(TIO_XN_FIRST_ERROR, NI0_FIFO_UNDERFLOW, 5, 1) /* established */
FIELD(TIO_XN_FIRST_ERROR, NI0_FIFO_OVERFLOW, 4, 1) /* established */
FIELD(TIO_XN_FIRST_ERROR, NI0_CREDIT_UNDERFLOW, 3, 1) /* established */
FIELD(TIO_XN_FIRST_ERROR, NI0_CREDIT_OVERFLOW, 2, 1) /* established */
FIELD(TIO_XN_FIRST_ERROR, NI0_DEBIT_OVERFLOW, 0, 1) /* established */

REG64(TIO_XNIILB_ERROR_DETAIL_1, 0x40040130) /* established */
FIELD(TIO_XNIILB_ERROR_DETAIL_1, HEADER, 0, 64) /* established */

REG64(TIO_XNIILB_ERROR_DETAIL_2, 0x40040140) /* established */
FIELD(TIO_XNIILB_ERROR_DETAIL_2, HEADER, 0, 64) /* established */

REG64(TIO_XNIILB_ERROR_DETAIL_3, 0x40040150) /* established */
#define TIO_XNIILB_ERROR_DETAIL_3_RSVD 0xffffffffffff0000ull /* established */
FIELD(TIO_XNIILB_ERROR_DETAIL_3, LUT_ADDR, 0, 16) /* established */

REG64(TIO_NI0_ERROR_DETAIL_3, 0x40040160) /* established */
#define TIO_NI0_ERROR_DETAIL_3_RSVD 0xffffffffffff0000ull /* established */
FIELD(TIO_NI0_ERROR_DETAIL_3, LUT_ADDR, 0, 16) /* established */

REG64(TIO_NI1_ERROR_DETAIL_3, 0x40040170) /* established */
#define TIO_NI1_ERROR_DETAIL_3_RSVD 0xffffffffffff0000ull /* established */
FIELD(TIO_NI1_ERROR_DETAIL_3, LUT_ADDR, 0, 16) /* established */

REG64(TIO_XNIILB_ERROR_SUMMARY, 0x40040200) /* established */
#define TIO_XNIILB_ERROR_SUMMARY_RSVD 0x9e03c000f003fc00ull /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_LB_FAST_TAIL, 62, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_II_FAST_TAIL, 61, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI1_FAST_TAIL, 56, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI0_FAST_TAIL, 55, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_IILB_FAST_TAIL, 54, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_LB_DEBIT2, 53, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_LB_DEBIT0, 52, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_II_DEBIT2, 51, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_II_DEBIT0, 50, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI1_DEBIT3, 45, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI1_DEBIT2, 44, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI1_DEBIT1, 43, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI1_DEBIT0, 42, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI0_DEBIT3, 41, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI0_DEBIT2, 40, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI0_DEBIT1, 39, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI0_DEBIT0, 38, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_IILB_DEBIT2, 37, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_IILB_DEBIT0, 36, 1) /* established */
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_LB_VC2_CREDIT_OUT, 35, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_LB_VC0_CREDIT_OUT, 34, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_II_VC2_CREDIT_OUT, 33, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_II_VC0_CREDIT_OUT, 32, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI1_VC2_CREDIT_IN, 27, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI1_VC0_CREDIT_IN, 26, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI0_VC2_CREDIT_IN, 25, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI0_VC0_CREDIT_IN, 24, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_IILB_VC2_CREDIT_IN, 23, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_IILB_VC0_CREDIT_IN, 22, 1)
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_LB_VC2, 21, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_LB_VC0, 20, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_II_VC2, 19, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_II_VC0, 18, 1) /* established */
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI1_VC3_CREDIT_OUT, 9, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI1_VC2_CREDIT_OUT, 8, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI1_VC1_CREDIT_OUT, 7, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI1_VC0_CREDIT_OUT, 6, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI0_VC3_CREDIT_OUT, 5, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI0_VC2_CREDIT_OUT, 4, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI0_VC1_CREDIT_OUT, 3, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_NI0_VC0_CREDIT_OUT, 2, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_IILB_VC2_CREDIT_OUT, 1, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY, OVERFLOW_IILB_VC0_CREDIT_OUT, 0, 1)

REG64(TIO_XNIILB_ERROR_SUMMARY_ALIAS, 0x40040208) /* established */
/* established */
#define TIO_XNIILB_ERROR_SUMMARY_ALIAS_RSVD 0x9e03c000f003fc00ull
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_LB_FAST_TAIL, 62, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_II_FAST_TAIL, 61, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI1_FAST_TAIL, 56, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI0_FAST_TAIL, 55, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_IILB_FAST_TAIL, 54, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_LB_DEBIT2, 53, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_LB_DEBIT0, 52, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_II_DEBIT2, 51, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_II_DEBIT0, 50, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI1_DEBIT3, 45, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI1_DEBIT2, 44, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI1_DEBIT1, 43, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI1_DEBIT0, 42, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI0_DEBIT3, 41, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI0_DEBIT2, 40, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI0_DEBIT1, 39, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI0_DEBIT0, 38, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_IILB_DEBIT2, 37, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_IILB_DEBIT0, 36, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_LB_VC2_CREDIT_OUT, 35, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_LB_VC0_CREDIT_OUT, 34, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_II_VC2_CREDIT_OUT, 33, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_II_VC0_CREDIT_OUT, 32, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI1_VC2_CREDIT_IN, 27, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI1_VC0_CREDIT_IN, 26, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI0_VC2_CREDIT_IN, 25, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI0_VC0_CREDIT_IN, 24, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_IILB_VC2_CREDIT_IN, 23, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_IILB_VC0_CREDIT_IN, 22, 1)
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_LB_VC2, 21, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_LB_VC0, 20, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_II_VC2, 19, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_II_VC0, 18, 1) /* established */
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI1_VC3_CREDIT_OUT, 9, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI1_VC2_CREDIT_OUT, 8, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI1_VC1_CREDIT_OUT, 7, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI1_VC0_CREDIT_OUT, 6, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI0_VC3_CREDIT_OUT, 5, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI0_VC2_CREDIT_OUT, 4, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI0_VC1_CREDIT_OUT, 3, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_NI0_VC0_CREDIT_OUT, 2, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_IILB_VC2_CREDIT_OUT, 1, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS, OVERFLOW_IILB_VC0_CREDIT_OUT, 0, 1)

REG64(TIO_XNIILB_ERROR_SUMMARY_1, 0x40040210) /* established */
#define TIO_XNIILB_ERROR_SUMMARY_1_RSVD 0xf33078f0f003fc00ull /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, LUT_READ_ERROR, 59, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, CHIPLET_NOMATCH, 58, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, ERROR_LB_FAST_TAIL, 55, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, ERROR_II_FAST_TAIL, 54, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, ERROR_NI1_FAST_TAIL, 51, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, ERROR_NI0_FAST_TAIL, 50, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, ERROR_IILB_FAST_TAIL, 49, 1) /* established */
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_LB_FAST_TAIL, 48, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_II_FAST_TAIL, 47, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_NI1_FAST_TAIL, 42, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_NI0_FAST_TAIL, 41, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_IILB_FAST_TAIL, 40, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_LB_VC2_CREDIT_OUT, 35, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_LB_VC0_CREDIT_OUT, 34, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_II_VC2_CREDIT_OUT, 33, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_II_VC0_CREDIT_OUT, 32, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_NI1_VC2_CREDIT_IN, 27, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_NI1_VC0_CREDIT_IN, 26, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_NI0_VC2_CREDIT_IN, 25, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_NI0_VC0_CREDIT_IN, 24, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_IILB_VC2_CREDIT_IN, 23, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_IILB_VC0_CREDIT_IN, 22, 1)
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_LB_VC2, 21, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_LB_VC0, 20, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_II_VC2, 19, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_II_VC0, 18, 1) /* established */
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_NI1_VC3_CREDIT_OUT, 9, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_NI1_VC2_CREDIT_OUT, 8, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_NI1_VC1_CREDIT_OUT, 7, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_NI1_VC0_CREDIT_OUT, 6, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_NI0_VC3_CREDIT_OUT, 5, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_NI0_VC2_CREDIT_OUT, 4, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_NI0_VC1_CREDIT_OUT, 3, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_NI0_VC0_CREDIT_OUT, 2, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_IILB_VC2_CREDIT_OUT, 1, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_1, UNDERFLOW_IILB_VC0_CREDIT_OUT, 0, 1)

REG64(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, 0x40040218) /* established */
/* established */
#define TIO_XNIILB_ERROR_SUMMARY_ALIAS_1_RSVD 0xf33078f0f003fc00ull
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, LUT_READ_ERROR, 59, 1) /* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, CHIPLET_NOMATCH, 58, 1) /* established */
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, ERROR_LB_FAST_TAIL, 55, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, ERROR_II_FAST_TAIL, 54, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, ERROR_NI1_FAST_TAIL, 51, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, ERROR_NI0_FAST_TAIL, 50, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, ERROR_IILB_FAST_TAIL, 49, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_LB_FAST_TAIL, 48, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_II_FAST_TAIL, 47, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_NI1_FAST_TAIL, 42, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_NI0_FAST_TAIL, 41, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_IILB_FAST_TAIL, 40, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_LB_VC2_CREDIT_OUT, 35, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_LB_VC0_CREDIT_OUT, 34, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_II_VC2_CREDIT_OUT, 33, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_II_VC0_CREDIT_OUT, 32, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_NI1_VC2_CREDIT_IN, 27, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_NI1_VC0_CREDIT_IN, 26, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_NI0_VC2_CREDIT_IN, 25, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_NI0_VC0_CREDIT_IN, 24, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_IILB_VC2_CREDIT_IN, 23, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_IILB_VC0_CREDIT_IN, 22, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_LB_VC2, 21, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_LB_VC0, 20, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_II_VC2, 19, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_II_VC0, 18, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_NI1_VC3_CREDIT_OUT, 9, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_NI1_VC2_CREDIT_OUT, 8, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_NI1_VC1_CREDIT_OUT, 7, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_NI1_VC0_CREDIT_OUT, 6, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_NI0_VC3_CREDIT_OUT, 5, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_NI0_VC2_CREDIT_OUT, 4, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_NI0_VC1_CREDIT_OUT, 3, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_NI0_VC0_CREDIT_OUT, 2, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_IILB_VC2_CREDIT_OUT, 1, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_SUMMARY_ALIAS_1, UNDERFLOW_IILB_VC0_CREDIT_OUT, 0, 1)

REG64(TIO_XNIILB_ERROR_OVERFLOW, 0x40040220) /* established */
#define TIO_XNIILB_ERROR_OVERFLOW_RSVD 0x9e03c000f003fc00ull /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_LB_FAST_TAIL, 62, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_II_FAST_TAIL, 61, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI1_FAST_TAIL, 56, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI0_FAST_TAIL, 55, 1) /* established */
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_IILB_FAST_TAIL, 54, 1)
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_LB_DEBIT2, 53, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_LB_DEBIT0, 52, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_II_DEBIT2, 51, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_II_DEBIT0, 50, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI1_DEBIT3, 45, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI1_DEBIT2, 44, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI1_DEBIT1, 43, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI1_DEBIT0, 42, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI0_DEBIT3, 41, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI0_DEBIT2, 40, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI0_DEBIT1, 39, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI0_DEBIT0, 38, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_IILB_DEBIT2, 37, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_IILB_DEBIT0, 36, 1) /* established */
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_LB_VC2_CREDIT_OUT, 35, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_LB_VC0_CREDIT_OUT, 34, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_II_VC2_CREDIT_OUT, 33, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_II_VC0_CREDIT_OUT, 32, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI1_VC2_CREDIT_IN, 27, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI1_VC0_CREDIT_IN, 26, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI0_VC2_CREDIT_IN, 25, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI0_VC0_CREDIT_IN, 24, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_IILB_VC2_CREDIT_IN, 23, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_IILB_VC0_CREDIT_IN, 22, 1)
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_LB_VC2, 21, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_LB_VC0, 20, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_II_VC2, 19, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_II_VC0, 18, 1) /* established */
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI1_VC3_CREDIT_OUT, 9, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI1_VC2_CREDIT_OUT, 8, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI1_VC1_CREDIT_OUT, 7, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI1_VC0_CREDIT_OUT, 6, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI0_VC3_CREDIT_OUT, 5, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI0_VC2_CREDIT_OUT, 4, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI0_VC1_CREDIT_OUT, 3, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_NI0_VC0_CREDIT_OUT, 2, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_IILB_VC2_CREDIT_OUT, 1, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW, OVERFLOW_IILB_VC0_CREDIT_OUT, 0, 1)

REG64(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, 0x40040228) /* established */
/* established */
#define TIO_XNIILB_ERROR_OVERFLOW_ALIAS_RSVD 0x9e03c000f003fc00ull
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_LB_FAST_TAIL, 62, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_II_FAST_TAIL, 61, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI1_FAST_TAIL, 56, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI0_FAST_TAIL, 55, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_IILB_FAST_TAIL, 54, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_LB_DEBIT2, 53, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_LB_DEBIT0, 52, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_II_DEBIT2, 51, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_II_DEBIT0, 50, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI1_DEBIT3, 45, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI1_DEBIT2, 44, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI1_DEBIT1, 43, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI1_DEBIT0, 42, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI0_DEBIT3, 41, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI0_DEBIT2, 40, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI0_DEBIT1, 39, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI0_DEBIT0, 38, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_IILB_DEBIT2, 37, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_IILB_DEBIT0, 36, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_LB_VC2_CREDIT_OUT, 35, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_LB_VC0_CREDIT_OUT, 34, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_II_VC2_CREDIT_OUT, 33, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_II_VC0_CREDIT_OUT, 32, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI1_VC2_CREDIT_IN, 27, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI1_VC0_CREDIT_IN, 26, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI0_VC2_CREDIT_IN, 25, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI0_VC0_CREDIT_IN, 24, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_IILB_VC2_CREDIT_IN, 23, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_IILB_VC0_CREDIT_IN, 22, 1)
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_LB_VC2, 21, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_LB_VC0, 20, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_II_VC2, 19, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_II_VC0, 18, 1) /* established */
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI1_VC3_CREDIT_OUT, 9, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI1_VC2_CREDIT_OUT, 8, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI1_VC1_CREDIT_OUT, 7, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI1_VC0_CREDIT_OUT, 6, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI0_VC3_CREDIT_OUT, 5, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI0_VC2_CREDIT_OUT, 4, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI0_VC1_CREDIT_OUT, 3, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_NI0_VC0_CREDIT_OUT, 2, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_IILB_VC2_CREDIT_OUT, 1, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS, OVERFLOW_IILB_VC0_CREDIT_OUT, 0, 1)

REG64(TIO_XNIILB_ERROR_OVERFLOW_1, 0x40040230) /* established */
#define TIO_XNIILB_ERROR_OVERFLOW_1_RSVD 0xf33078f0f003fc00ull /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, LUT_READ_ERROR, 59, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, CHIPLET_NOMATCH, 58, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, ERROR_LB_FAST_TAIL, 55, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, ERROR_II_FAST_TAIL, 54, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, ERROR_NI1_FAST_TAIL, 51, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, ERROR_NI0_FAST_TAIL, 50, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, ERROR_IILB_FAST_TAIL, 49, 1) /* established */
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_LB_FAST_TAIL, 48, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_II_FAST_TAIL, 47, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_NI1_FAST_TAIL, 42, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_NI0_FAST_TAIL, 41, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_IILB_FAST_TAIL, 40, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_LB_VC2_CREDIT_OUT, 35, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_LB_VC0_CREDIT_OUT, 34, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_II_VC2_CREDIT_OUT, 33, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_II_VC0_CREDIT_OUT, 32, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_NI1_VC2_CREDIT_IN, 27, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_NI1_VC0_CREDIT_IN, 26, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_NI0_VC2_CREDIT_IN, 25, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_NI0_VC0_CREDIT_IN, 24, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_IILB_VC2_CREDIT_IN, 23, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_IILB_VC0_CREDIT_IN, 22, 1)
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_LB_VC2, 21, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_LB_VC0, 20, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_II_VC2, 19, 1) /* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_II_VC0, 18, 1) /* established */
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_NI1_VC3_CREDIT_OUT, 9, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_NI1_VC2_CREDIT_OUT, 8, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_NI1_VC1_CREDIT_OUT, 7, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_NI1_VC0_CREDIT_OUT, 6, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_NI0_VC3_CREDIT_OUT, 5, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_NI0_VC2_CREDIT_OUT, 4, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_NI0_VC1_CREDIT_OUT, 3, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_NI0_VC0_CREDIT_OUT, 2, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_IILB_VC2_CREDIT_OUT, 1, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_1, UNDERFLOW_IILB_VC0_CREDIT_OUT, 0, 1)

REG64(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, 0x40040238) /* established */
/* established */
#define TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1_RSVD 0xf33078f0f003fc00ull
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, LUT_READ_ERROR, 59, 1) /* established */
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, CHIPLET_NOMATCH, 58, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, ERROR_LB_FAST_TAIL, 55, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, ERROR_II_FAST_TAIL, 54, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, ERROR_NI1_FAST_TAIL, 51, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, ERROR_NI0_FAST_TAIL, 50, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, ERROR_IILB_FAST_TAIL, 49, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_LB_FAST_TAIL, 48, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_II_FAST_TAIL, 47, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_NI1_FAST_TAIL, 42, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_NI0_FAST_TAIL, 41, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_IILB_FAST_TAIL, 40, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_LB_VC2_CREDIT_OUT, 35, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_LB_VC0_CREDIT_OUT, 34, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_II_VC2_CREDIT_OUT, 33, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_II_VC0_CREDIT_OUT, 32, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_NI1_VC2_CREDIT_IN, 27, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_NI1_VC0_CREDIT_IN, 26, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_NI0_VC2_CREDIT_IN, 25, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_NI0_VC0_CREDIT_IN, 24, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_IILB_VC2_CREDIT_IN, 23, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_IILB_VC0_CREDIT_IN, 22, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_LB_VC2, 21, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_LB_VC0, 20, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_II_VC2, 19, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_II_VC0, 18, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_NI1_VC3_CREDIT_OUT, 9, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_NI1_VC2_CREDIT_OUT, 8, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_NI1_VC1_CREDIT_OUT, 7, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_NI1_VC0_CREDIT_OUT, 6, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_NI0_VC3_CREDIT_OUT, 5, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_NI0_VC2_CREDIT_OUT, 4, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_NI0_VC1_CREDIT_OUT, 3, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_NI0_VC0_CREDIT_OUT, 2, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_IILB_VC2_CREDIT_OUT, 1, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_OVERFLOW_ALIAS_1, UNDERFLOW_IILB_VC0_CREDIT_OUT, 0, 1)

REG64(TIO_XNIILB_ERROR_MASK, 0x40040240) /* established */
#define TIO_XNIILB_ERROR_MASK_RSVD 0x9e03c000f003fc00ull /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_LB_FAST_TAIL, 62, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_II_FAST_TAIL, 61, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI1_FAST_TAIL, 56, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI0_FAST_TAIL, 55, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_IILB_FAST_TAIL, 54, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_LB_DEBIT2, 53, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_LB_DEBIT0, 52, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_II_DEBIT2, 51, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_II_DEBIT0, 50, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI1_DEBIT3, 45, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI1_DEBIT2, 44, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI1_DEBIT1, 43, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI1_DEBIT0, 42, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI0_DEBIT3, 41, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI0_DEBIT2, 40, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI0_DEBIT1, 39, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI0_DEBIT0, 38, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_IILB_DEBIT2, 37, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_IILB_DEBIT0, 36, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_LB_VC2_CREDIT_OUT, 35, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_LB_VC0_CREDIT_OUT, 34, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_II_VC2_CREDIT_OUT, 33, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_II_VC0_CREDIT_OUT, 32, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI1_VC2_CREDIT_IN, 27, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI1_VC0_CREDIT_IN, 26, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI0_VC2_CREDIT_IN, 25, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI0_VC0_CREDIT_IN, 24, 1) /* established */
/* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_IILB_VC2_CREDIT_IN, 23, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_IILB_VC0_CREDIT_IN, 22, 1)
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_LB_VC2, 21, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_LB_VC0, 20, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_II_VC2, 19, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_II_VC0, 18, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI1_VC3_CREDIT_OUT, 9, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI1_VC2_CREDIT_OUT, 8, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI1_VC1_CREDIT_OUT, 7, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI1_VC0_CREDIT_OUT, 6, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI0_VC3_CREDIT_OUT, 5, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI0_VC2_CREDIT_OUT, 4, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI0_VC1_CREDIT_OUT, 3, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_NI0_VC0_CREDIT_OUT, 2, 1) /* established */
/* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_IILB_VC2_CREDIT_OUT, 1, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_MASK, OVERFLOW_IILB_VC0_CREDIT_OUT, 0, 1)

REG64(TIO_XNIILB_ERROR_MASK_1, 0x40040250) /* established */
#define TIO_XNIILB_ERROR_MASK_1_RSVD 0xf33078f0f003fc00ull /* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, LUT_READ_ERROR, 59, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, CHIPLET_NOMATCH, 58, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, ERROR_LB_FAST_TAIL, 55, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, ERROR_II_FAST_TAIL, 54, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, ERROR_NI1_FAST_TAIL, 51, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, ERROR_NI0_FAST_TAIL, 50, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, ERROR_IILB_FAST_TAIL, 49, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_LB_FAST_TAIL, 48, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_II_FAST_TAIL, 47, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_NI1_FAST_TAIL, 42, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_NI0_FAST_TAIL, 41, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_IILB_FAST_TAIL, 40, 1) /* established */
/* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_LB_VC2_CREDIT_OUT, 35, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_LB_VC0_CREDIT_OUT, 34, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_II_VC2_CREDIT_OUT, 33, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_II_VC0_CREDIT_OUT, 32, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_NI1_VC2_CREDIT_IN, 27, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_NI1_VC0_CREDIT_IN, 26, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_NI0_VC2_CREDIT_IN, 25, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_NI0_VC0_CREDIT_IN, 24, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_IILB_VC2_CREDIT_IN, 23, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_IILB_VC0_CREDIT_IN, 22, 1)
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_LB_VC2, 21, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_LB_VC0, 20, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_II_VC2, 19, 1) /* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_II_VC0, 18, 1) /* established */
/* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_NI1_VC3_CREDIT_OUT, 9, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_NI1_VC2_CREDIT_OUT, 8, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_NI1_VC1_CREDIT_OUT, 7, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_NI1_VC0_CREDIT_OUT, 6, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_NI0_VC3_CREDIT_OUT, 5, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_NI0_VC2_CREDIT_OUT, 4, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_NI0_VC1_CREDIT_OUT, 3, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_NI0_VC0_CREDIT_OUT, 2, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_IILB_VC2_CREDIT_OUT, 1, 1)
/* established */
FIELD(TIO_XNIILB_ERROR_MASK_1, UNDERFLOW_IILB_VC0_CREDIT_OUT, 0, 1)

REG64(TIO_XNIILB_FIRST_ERROR, 0x40040260) /* established */
#define TIO_XNIILB_FIRST_ERROR_RSVD 0x9e03c000f003fc00ull /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_LB_FAST_TAIL, 62, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_II_FAST_TAIL, 61, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI1_FAST_TAIL, 56, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI0_FAST_TAIL, 55, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_IILB_FAST_TAIL, 54, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_LB_DEBIT2, 53, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_LB_DEBIT0, 52, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_II_DEBIT2, 51, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_II_DEBIT0, 50, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI1_DEBIT3, 45, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI1_DEBIT2, 44, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI1_DEBIT1, 43, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI1_DEBIT0, 42, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI0_DEBIT3, 41, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI0_DEBIT2, 40, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI0_DEBIT1, 39, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI0_DEBIT0, 38, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_IILB_DEBIT2, 37, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_IILB_DEBIT0, 36, 1) /* established */
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_LB_VC2_CREDIT_OUT, 35, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_LB_VC0_CREDIT_OUT, 34, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_II_VC2_CREDIT_OUT, 33, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_II_VC0_CREDIT_OUT, 32, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI1_VC2_CREDIT_IN, 27, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI1_VC0_CREDIT_IN, 26, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI0_VC2_CREDIT_IN, 25, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI0_VC0_CREDIT_IN, 24, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_IILB_VC2_CREDIT_IN, 23, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_IILB_VC0_CREDIT_IN, 22, 1)
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_LB_VC2, 21, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_LB_VC0, 20, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_II_VC2, 19, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_II_VC0, 18, 1) /* established */
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI1_VC3_CREDIT_OUT, 9, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI1_VC2_CREDIT_OUT, 8, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI1_VC1_CREDIT_OUT, 7, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI1_VC0_CREDIT_OUT, 6, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI0_VC3_CREDIT_OUT, 5, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI0_VC2_CREDIT_OUT, 4, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI0_VC1_CREDIT_OUT, 3, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_NI0_VC0_CREDIT_OUT, 2, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_IILB_VC2_CREDIT_OUT, 1, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR, OVERFLOW_IILB_VC0_CREDIT_OUT, 0, 1)

REG64(TIO_XNIILB_FIRST_ERROR_1, 0x40040270) /* established */
#define TIO_XNIILB_FIRST_ERROR_1_RSVD 0xf33078f0f003fc00ull /* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, LUT_READ_ERROR, 59, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, CHIPLET_NOMATCH, 58, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, ERROR_LB_FAST_TAIL, 55, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, ERROR_II_FAST_TAIL, 54, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, ERROR_NI1_FAST_TAIL, 51, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, ERROR_NI0_FAST_TAIL, 50, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, ERROR_IILB_FAST_TAIL, 49, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_LB_FAST_TAIL, 48, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_II_FAST_TAIL, 47, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_NI1_FAST_TAIL, 42, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_NI0_FAST_TAIL, 41, 1) /* established */
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_IILB_FAST_TAIL, 40, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_LB_VC2_CREDIT_OUT, 35, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_LB_VC0_CREDIT_OUT, 34, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_II_VC2_CREDIT_OUT, 33, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_II_VC0_CREDIT_OUT, 32, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_NI1_VC2_CREDIT_IN, 27, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_NI1_VC0_CREDIT_IN, 26, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_NI0_VC2_CREDIT_IN, 25, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_NI0_VC0_CREDIT_IN, 24, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_IILB_VC2_CREDIT_IN, 23, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_IILB_VC0_CREDIT_IN, 22, 1)
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_LB_VC2, 21, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_LB_VC0, 20, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_II_VC2, 19, 1) /* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_II_VC0, 18, 1) /* established */
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_NI1_VC3_CREDIT_OUT, 9, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_NI1_VC2_CREDIT_OUT, 8, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_NI1_VC1_CREDIT_OUT, 7, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_NI1_VC0_CREDIT_OUT, 6, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_NI0_VC3_CREDIT_OUT, 5, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_NI0_VC2_CREDIT_OUT, 4, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_NI0_VC1_CREDIT_OUT, 3, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_NI0_VC0_CREDIT_OUT, 2, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_IILB_VC2_CREDIT_OUT, 1, 1)
/* established */
FIELD(TIO_XNIILB_FIRST_ERROR_1, UNDERFLOW_IILB_VC0_CREDIT_OUT, 0, 1)

REG64(TIO_NI0_ERROR_SUMMARY_1, 0x40040500) /* established */
#define TIO_NI0_ERROR_SUMMARY_1_RSVD 0xc3fc001e0ff03c00ull /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, NI_TAIL_TIMEOUT_VC3, 61, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, NI_TAIL_TIMEOUT_VC2, 60, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, NI_TAIL_TIMEOUT_VC1, 59, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, NI_TAIL_TIMEOUT_VC0, 58, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, IILB_TAIL_TIMEOUT_VC3, 49, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, IILB_TAIL_TIMEOUT_VC2, 48, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, IILB_TAIL_TIMEOUT_VC1, 47, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, IILB_TAIL_TIMEOUT_VC0, 46, 1) /* established */
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, NI_DEBITSAVER_OVERFLOW_VC3, 45, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, NI_DEBITSAVER_OVERFLOW_VC2, 44, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, NI_DEBITSAVER_OVERFLOW_VC1, 43, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, NI_DEBITSAVER_OVERFLOW_VC0, 42, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, NI_QUEUE_CNTR_OVERFLOW_VC3, 41, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, NI_QUEUE_CNTR_OVERFLOW_VC2, 40, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, NI_QUEUE_CNTR_OVERFLOW_VC1, 39, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, NI_QUEUE_CNTR_OVERFLOW_VC0, 38, 1)
FIELD(TIO_NI0_ERROR_SUMMARY_1, NI_FAST_TAIL_OVERFLOW, 37, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, IILB_FAST_TAIL_OVERFLOW, 32, 1) /* established */
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, NI_FIFO_CREDIT_OVERFLOW_VC3, 31, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, NI_FIFO_CREDIT_OVERFLOW_VC2, 30, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, NI_FIFO_CREDIT_OVERFLOW_VC1, 29, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, NI_FIFO_CREDIT_OVERFLOW_VC0, 28, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, IILB_FIFO_CREDIT_OVERFLOW_VC2, 19, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, IILB_FIFO_CREDIT_OVERFLOW_VC0, 18, 1)
FIELD(TIO_NI0_ERROR_SUMMARY_1, NI_DEBIT_OVERFLOW_VC3, 17, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, NI_DEBIT_OVERFLOW_VC2, 16, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, NI_DEBIT_OVERFLOW_VC1, 15, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, NI_DEBIT_OVERFLOW_VC0, 14, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, IILB_DEBIT_OVERFLOW_VC2, 9, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, IILB_DEBIT_OVERFLOW_VC0, 8, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, OVERFLOW_NI_VC3_CREDIT, 7, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, OVERFLOW_NI_VC2_CREDIT, 6, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, OVERFLOW_NI_VC1_CREDIT, 5, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, OVERFLOW_NI_VC0_CREDIT, 4, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, OVERFLOW_LLP_DEBIT3, 3, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, OVERFLOW_LLP_DEBIT2, 2, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, OVERFLOW_LLP_DEBIT1, 1, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1, OVERFLOW_LLP_DEBIT0, 0, 1) /* established */

REG64(TIO_NI0_ERROR_SUMMARY_1_ALIAS, 0x40040508) /* established */
/* established */
#define TIO_NI0_ERROR_SUMMARY_1_ALIAS_RSVD 0xc3fc001e0ff03c00ull
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, NI_TAIL_TIMEOUT_VC3, 61, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, NI_TAIL_TIMEOUT_VC2, 60, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, NI_TAIL_TIMEOUT_VC1, 59, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, NI_TAIL_TIMEOUT_VC0, 58, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, IILB_TAIL_TIMEOUT_VC3, 49, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, IILB_TAIL_TIMEOUT_VC2, 48, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, IILB_TAIL_TIMEOUT_VC1, 47, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, IILB_TAIL_TIMEOUT_VC0, 46, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, NI_DEBITSAVER_OVERFLOW_VC3, 45, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, NI_DEBITSAVER_OVERFLOW_VC2, 44, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, NI_DEBITSAVER_OVERFLOW_VC1, 43, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, NI_DEBITSAVER_OVERFLOW_VC0, 42, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, NI_QUEUE_CNTR_OVERFLOW_VC3, 41, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, NI_QUEUE_CNTR_OVERFLOW_VC2, 40, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, NI_QUEUE_CNTR_OVERFLOW_VC1, 39, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, NI_QUEUE_CNTR_OVERFLOW_VC0, 38, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, NI_FAST_TAIL_OVERFLOW, 37, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, IILB_FAST_TAIL_OVERFLOW, 32, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, NI_FIFO_CREDIT_OVERFLOW_VC3, 31, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, NI_FIFO_CREDIT_OVERFLOW_VC2, 30, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, NI_FIFO_CREDIT_OVERFLOW_VC1, 29, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, NI_FIFO_CREDIT_OVERFLOW_VC0, 28, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, IILB_FIFO_CREDIT_OVERFLOW_VC2, 19, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, IILB_FIFO_CREDIT_OVERFLOW_VC0, 18, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, NI_DEBIT_OVERFLOW_VC3, 17, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, NI_DEBIT_OVERFLOW_VC2, 16, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, NI_DEBIT_OVERFLOW_VC1, 15, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, NI_DEBIT_OVERFLOW_VC0, 14, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, IILB_DEBIT_OVERFLOW_VC2, 9, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, IILB_DEBIT_OVERFLOW_VC0, 8, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, OVERFLOW_NI_VC3_CREDIT, 7, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, OVERFLOW_NI_VC2_CREDIT, 6, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, OVERFLOW_NI_VC1_CREDIT, 5, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, OVERFLOW_NI_VC0_CREDIT, 4, 1)
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, OVERFLOW_LLP_DEBIT3, 3, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, OVERFLOW_LLP_DEBIT2, 2, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, OVERFLOW_LLP_DEBIT1, 1, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_1_ALIAS, OVERFLOW_LLP_DEBIT0, 0, 1) /* established */

REG64(TIO_NI0_ERROR_SUMMARY_2, 0x40040510) /* established */
#define TIO_NI0_ERROR_SUMMARY_2_RSVD 0xffe00366783fcf00ull /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, DAM_NI_XMIT_MSG_VC3, 52, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, DAM_NI_XMIT_MSG_VC2, 51, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, DAM_NI_XMIT_MSG_VC1, 50, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, DAM_NI_XMIT_MSG_VC0, 49, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, DAM_IILB_XMIT_MSG_VC3, 48, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, DAM_IILB_XMIT_MSG_VC2, 47, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, DAM_IILB_XMIT_MSG_VC1, 46, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, DAM_IILB_XMIT_MSG_VC0, 45, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, RETRY_TIMEOUT_ERROR, 44, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, LUT_READ_ERROR, 43, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, CHIPLET_NOMATCH, 42, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, NI_ILLEGAL_VC, 39, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, IILB_ILLEGAL_VC, 36, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, NI_FAST_TAIL_ERROR, 35, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, IILB_FAST_TAIL_ERROR, 32, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, NI_FAST_TAIL_UNDERFLOW, 31, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, IILB_FAST_TAIL_UNDERFLOW, 26, 1) /* established */
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, NI_FIFO_CREDIT_UNDERFLOW_VC3, 25, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, NI_FIFO_CREDIT_UNDERFLOW_VC2, 24, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, NI_FIFO_CREDIT_UNDERFLOW_VC1, 23, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, NI_FIFO_CREDIT_UNDERFLOW_VC0, 22, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, IILB_FIFO_CREDIT_UNDERFLOW_VC2, 13, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, IILB_FIFO_CREDIT_UNDERFLOW_VC0, 12, 1)
FIELD(TIO_NI0_ERROR_SUMMARY_2, UNDERFLOW_NI_VC3_CREDIT, 7, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, UNDERFLOW_NI_VC2_CREDIT, 6, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, UNDERFLOW_NI_VC1_CREDIT, 5, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, UNDERFLOW_NI_VC0_CREDIT, 4, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, LLP_DEADLOCK_VC3, 3, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, LLP_DEADLOCK_VC2, 2, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, LLP_DEADLOCK_VC1, 1, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2, LLP_DEADLOCK_VC0, 0, 1) /* established */

REG64(TIO_NI0_ERROR_SUMMARY_2_ALIAS, 0x40040518) /* established */
/* established */
#define TIO_NI0_ERROR_SUMMARY_2_ALIAS_RSVD 0xffe00366783fcf00ull
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, DAM_NI_XMIT_MSG_VC3, 52, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, DAM_NI_XMIT_MSG_VC2, 51, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, DAM_NI_XMIT_MSG_VC1, 50, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, DAM_NI_XMIT_MSG_VC0, 49, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, DAM_IILB_XMIT_MSG_VC3, 48, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, DAM_IILB_XMIT_MSG_VC2, 47, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, DAM_IILB_XMIT_MSG_VC1, 46, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, DAM_IILB_XMIT_MSG_VC0, 45, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, RETRY_TIMEOUT_ERROR, 44, 1)
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, LUT_READ_ERROR, 43, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, CHIPLET_NOMATCH, 42, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, NI_ILLEGAL_VC, 39, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, IILB_ILLEGAL_VC, 36, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, NI_FAST_TAIL_ERROR, 35, 1) /* established */
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, IILB_FAST_TAIL_ERROR, 32, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, NI_FAST_TAIL_UNDERFLOW, 31, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, IILB_FAST_TAIL_UNDERFLOW, 26, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, NI_FIFO_CREDIT_UNDERFLOW_VC3, 25, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, NI_FIFO_CREDIT_UNDERFLOW_VC2, 24, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, NI_FIFO_CREDIT_UNDERFLOW_VC1, 23, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, NI_FIFO_CREDIT_UNDERFLOW_VC0, 22, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, IILB_FIFO_CREDIT_UNDERFLOW_VC2, 13, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, IILB_FIFO_CREDIT_UNDERFLOW_VC0, 12, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, UNDERFLOW_NI_VC3_CREDIT, 7, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, UNDERFLOW_NI_VC2_CREDIT, 6, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, UNDERFLOW_NI_VC1_CREDIT, 5, 1)
/* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, UNDERFLOW_NI_VC0_CREDIT, 4, 1)
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, LLP_DEADLOCK_VC3, 3, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, LLP_DEADLOCK_VC2, 2, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, LLP_DEADLOCK_VC1, 1, 1) /* established */
FIELD(TIO_NI0_ERROR_SUMMARY_2_ALIAS, LLP_DEADLOCK_VC0, 0, 1) /* established */

REG64(TIO_NI0_ERROR_OVERFLOW_1, 0x40040520) /* established */
#define TIO_NI0_ERROR_OVERFLOW_1_RSVD 0xc3fc001e0ff03c00ull /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, NI_TAIL_TIMEOUT_VC3, 61, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, NI_TAIL_TIMEOUT_VC2, 60, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, NI_TAIL_TIMEOUT_VC1, 59, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, NI_TAIL_TIMEOUT_VC0, 58, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, IILB_TAIL_TIMEOUT_VC3, 49, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, IILB_TAIL_TIMEOUT_VC2, 48, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, IILB_TAIL_TIMEOUT_VC1, 47, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, IILB_TAIL_TIMEOUT_VC0, 46, 1) /* established */
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, NI_DEBITSAVER_OVERFLOW_VC3, 45, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, NI_DEBITSAVER_OVERFLOW_VC2, 44, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, NI_DEBITSAVER_OVERFLOW_VC1, 43, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, NI_DEBITSAVER_OVERFLOW_VC0, 42, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, NI_QUEUE_CNTR_OVERFLOW_VC3, 41, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, NI_QUEUE_CNTR_OVERFLOW_VC2, 40, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, NI_QUEUE_CNTR_OVERFLOW_VC1, 39, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, NI_QUEUE_CNTR_OVERFLOW_VC0, 38, 1)
FIELD(TIO_NI0_ERROR_OVERFLOW_1, NI_FAST_TAIL_OVERFLOW, 37, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, IILB_FAST_TAIL_OVERFLOW, 32, 1) /* established */
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, NI_FIFO_CREDIT_OVERFLOW_VC3, 31, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, NI_FIFO_CREDIT_OVERFLOW_VC2, 30, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, NI_FIFO_CREDIT_OVERFLOW_VC1, 29, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, NI_FIFO_CREDIT_OVERFLOW_VC0, 28, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, IILB_FIFO_CREDIT_OVERFLOW_VC2, 19, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, IILB_FIFO_CREDIT_OVERFLOW_VC0, 18, 1)
FIELD(TIO_NI0_ERROR_OVERFLOW_1, NI_DEBIT_OVERFLOW_VC3, 17, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, NI_DEBIT_OVERFLOW_VC2, 16, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, NI_DEBIT_OVERFLOW_VC1, 15, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, NI_DEBIT_OVERFLOW_VC0, 14, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, IILB_DEBIT_OVERFLOW_VC2, 9, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, IILB_DEBIT_OVERFLOW_VC0, 8, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, OVERFLOW_NI_VC3_CREDIT, 7, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, OVERFLOW_NI_VC2_CREDIT, 6, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, OVERFLOW_NI_VC1_CREDIT, 5, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, OVERFLOW_NI_VC0_CREDIT, 4, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, OVERFLOW_LLP_DEBIT3, 3, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, OVERFLOW_LLP_DEBIT2, 2, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, OVERFLOW_LLP_DEBIT1, 1, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1, OVERFLOW_LLP_DEBIT0, 0, 1) /* established */

REG64(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, 0x40040528) /* established */
/* established */
#define TIO_NI0_ERROR_OVERFLOW_1_ALIAS_RSVD 0xc3fc001e0ff03c00ull
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, NI_TAIL_TIMEOUT_VC3, 61, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, NI_TAIL_TIMEOUT_VC2, 60, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, NI_TAIL_TIMEOUT_VC1, 59, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, NI_TAIL_TIMEOUT_VC0, 58, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, IILB_TAIL_TIMEOUT_VC3, 49, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, IILB_TAIL_TIMEOUT_VC2, 48, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, IILB_TAIL_TIMEOUT_VC1, 47, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, IILB_TAIL_TIMEOUT_VC0, 46, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, NI_DEBITSAVER_OVERFLOW_VC3, 45, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, NI_DEBITSAVER_OVERFLOW_VC2, 44, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, NI_DEBITSAVER_OVERFLOW_VC1, 43, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, NI_DEBITSAVER_OVERFLOW_VC0, 42, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, NI_QUEUE_CNTR_OVERFLOW_VC3, 41, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, NI_QUEUE_CNTR_OVERFLOW_VC2, 40, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, NI_QUEUE_CNTR_OVERFLOW_VC1, 39, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, NI_QUEUE_CNTR_OVERFLOW_VC0, 38, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, NI_FAST_TAIL_OVERFLOW, 37, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, IILB_FAST_TAIL_OVERFLOW, 32, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, NI_FIFO_CREDIT_OVERFLOW_VC3, 31, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, NI_FIFO_CREDIT_OVERFLOW_VC2, 30, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, NI_FIFO_CREDIT_OVERFLOW_VC1, 29, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, NI_FIFO_CREDIT_OVERFLOW_VC0, 28, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, IILB_FIFO_CREDIT_OVERFLOW_VC2, 19, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, IILB_FIFO_CREDIT_OVERFLOW_VC0, 18, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, NI_DEBIT_OVERFLOW_VC3, 17, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, NI_DEBIT_OVERFLOW_VC2, 16, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, NI_DEBIT_OVERFLOW_VC1, 15, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, NI_DEBIT_OVERFLOW_VC0, 14, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, IILB_DEBIT_OVERFLOW_VC2, 9, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, IILB_DEBIT_OVERFLOW_VC0, 8, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, OVERFLOW_NI_VC3_CREDIT, 7, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, OVERFLOW_NI_VC2_CREDIT, 6, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, OVERFLOW_NI_VC1_CREDIT, 5, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, OVERFLOW_NI_VC0_CREDIT, 4, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, OVERFLOW_LLP_DEBIT3, 3, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, OVERFLOW_LLP_DEBIT2, 2, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, OVERFLOW_LLP_DEBIT1, 1, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_1_ALIAS, OVERFLOW_LLP_DEBIT0, 0, 1)

REG64(TIO_NI0_ERROR_OVERFLOW_2, 0x40040530) /* established */
#define TIO_NI0_ERROR_OVERFLOW_2_RSVD 0xffe00366783fcf00ull /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, DAM_NI_XMIT_MSG_VC3, 52, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, DAM_NI_XMIT_MSG_VC2, 51, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, DAM_NI_XMIT_MSG_VC1, 50, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, DAM_NI_XMIT_MSG_VC0, 49, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, DAM_IILB_XMIT_MSG_VC3, 48, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, DAM_IILB_XMIT_MSG_VC2, 47, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, DAM_IILB_XMIT_MSG_VC1, 46, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, DAM_IILB_XMIT_MSG_VC0, 45, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, RETRY_TIMEOUT_ERROR, 44, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, LUT_READ_ERROR, 43, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, CHIPLET_NOMATCH, 42, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, NI_ILLEGAL_VC, 39, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, IILB_ILLEGAL_VC, 36, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, NI_FAST_TAIL_ERROR, 35, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, IILB_FAST_TAIL_ERROR, 32, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, NI_FAST_TAIL_UNDERFLOW, 31, 1) /* established */
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, IILB_FAST_TAIL_UNDERFLOW, 26, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, NI_FIFO_CREDIT_UNDERFLOW_VC3, 25, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, NI_FIFO_CREDIT_UNDERFLOW_VC2, 24, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, NI_FIFO_CREDIT_UNDERFLOW_VC1, 23, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, NI_FIFO_CREDIT_UNDERFLOW_VC0, 22, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, IILB_FIFO_CREDIT_UNDERFLOW_VC2, 13, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, IILB_FIFO_CREDIT_UNDERFLOW_VC0, 12, 1)
FIELD(TIO_NI0_ERROR_OVERFLOW_2, UNDERFLOW_NI_VC3_CREDIT, 7, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, UNDERFLOW_NI_VC2_CREDIT, 6, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, UNDERFLOW_NI_VC1_CREDIT, 5, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, UNDERFLOW_NI_VC0_CREDIT, 4, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, LLP_DEADLOCK_VC3, 3, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, LLP_DEADLOCK_VC2, 2, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, LLP_DEADLOCK_VC1, 1, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2, LLP_DEADLOCK_VC0, 0, 1) /* established */

REG64(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, 0x40040538) /* established */
/* established */
#define TIO_NI0_ERROR_OVERFLOW_2_ALIAS_RSVD 0xffe00366783fcf00ull
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, DAM_NI_XMIT_MSG_VC3, 52, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, DAM_NI_XMIT_MSG_VC2, 51, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, DAM_NI_XMIT_MSG_VC1, 50, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, DAM_NI_XMIT_MSG_VC0, 49, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, DAM_IILB_XMIT_MSG_VC3, 48, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, DAM_IILB_XMIT_MSG_VC2, 47, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, DAM_IILB_XMIT_MSG_VC1, 46, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, DAM_IILB_XMIT_MSG_VC0, 45, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, RETRY_TIMEOUT_ERROR, 44, 1)
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, LUT_READ_ERROR, 43, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, CHIPLET_NOMATCH, 42, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, NI_ILLEGAL_VC, 39, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, IILB_ILLEGAL_VC, 36, 1) /* established */
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, NI_FAST_TAIL_ERROR, 35, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, IILB_FAST_TAIL_ERROR, 32, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, NI_FAST_TAIL_UNDERFLOW, 31, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, IILB_FAST_TAIL_UNDERFLOW, 26, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, NI_FIFO_CREDIT_UNDERFLOW_VC3, 25, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, NI_FIFO_CREDIT_UNDERFLOW_VC2, 24, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, NI_FIFO_CREDIT_UNDERFLOW_VC1, 23, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, NI_FIFO_CREDIT_UNDERFLOW_VC0, 22, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, IILB_FIFO_CREDIT_UNDERFLOW_VC2, 13, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, IILB_FIFO_CREDIT_UNDERFLOW_VC0, 12, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, UNDERFLOW_NI_VC3_CREDIT, 7, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, UNDERFLOW_NI_VC2_CREDIT, 6, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, UNDERFLOW_NI_VC1_CREDIT, 5, 1)
/* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, UNDERFLOW_NI_VC0_CREDIT, 4, 1)
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, LLP_DEADLOCK_VC3, 3, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, LLP_DEADLOCK_VC2, 2, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, LLP_DEADLOCK_VC1, 1, 1) /* established */
FIELD(TIO_NI0_ERROR_OVERFLOW_2_ALIAS, LLP_DEADLOCK_VC0, 0, 1) /* established */

REG64(TIO_NI0_ERROR_MASK_1, 0x40040540) /* established */
#define TIO_NI0_ERROR_MASK_1_RSVD 0xc3fc001e0ff03c00ull /* established */
FIELD(TIO_NI0_ERROR_MASK_1, NI_TAIL_TIMEOUT_VC3, 61, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, NI_TAIL_TIMEOUT_VC2, 60, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, NI_TAIL_TIMEOUT_VC1, 59, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, NI_TAIL_TIMEOUT_VC0, 58, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, IILB_TAIL_TIMEOUT_VC3, 49, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, IILB_TAIL_TIMEOUT_VC2, 48, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, IILB_TAIL_TIMEOUT_VC1, 47, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, IILB_TAIL_TIMEOUT_VC0, 46, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, NI_DEBITSAVER_OVERFLOW_VC3, 45, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, NI_DEBITSAVER_OVERFLOW_VC2, 44, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, NI_DEBITSAVER_OVERFLOW_VC1, 43, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, NI_DEBITSAVER_OVERFLOW_VC0, 42, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, NI_QUEUE_CNTR_OVERFLOW_VC3, 41, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, NI_QUEUE_CNTR_OVERFLOW_VC2, 40, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, NI_QUEUE_CNTR_OVERFLOW_VC1, 39, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, NI_QUEUE_CNTR_OVERFLOW_VC0, 38, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, NI_FAST_TAIL_OVERFLOW, 37, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, IILB_FAST_TAIL_OVERFLOW, 32, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, NI_FIFO_CREDIT_OVERFLOW_VC3, 31, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, NI_FIFO_CREDIT_OVERFLOW_VC2, 30, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, NI_FIFO_CREDIT_OVERFLOW_VC1, 29, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, NI_FIFO_CREDIT_OVERFLOW_VC0, 28, 1) /* established */
/* established */
FIELD(TIO_NI0_ERROR_MASK_1, IILB_FIFO_CREDIT_OVERFLOW_VC2, 19, 1)
/* established */
FIELD(TIO_NI0_ERROR_MASK_1, IILB_FIFO_CREDIT_OVERFLOW_VC0, 18, 1)
FIELD(TIO_NI0_ERROR_MASK_1, NI_DEBIT_OVERFLOW_VC3, 17, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, NI_DEBIT_OVERFLOW_VC2, 16, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, NI_DEBIT_OVERFLOW_VC1, 15, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, NI_DEBIT_OVERFLOW_VC0, 14, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, IILB_DEBIT_OVERFLOW_VC2, 9, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, IILB_DEBIT_OVERFLOW_VC0, 8, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, OVERFLOW_NI_VC3_CREDIT, 7, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, OVERFLOW_NI_VC2_CREDIT, 6, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, OVERFLOW_NI_VC1_CREDIT, 5, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, OVERFLOW_NI_VC0_CREDIT, 4, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, OVERFLOW_LLP_DEBIT3, 3, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, OVERFLOW_LLP_DEBIT2, 2, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, OVERFLOW_LLP_DEBIT1, 1, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_1, OVERFLOW_LLP_DEBIT0, 0, 1) /* established */

REG64(TIO_NI0_ERROR_MASK_2, 0x40040550) /* established */
#define TIO_NI0_ERROR_MASK_2_RSVD 0xffe00366783fcf00ull /* established */
FIELD(TIO_NI0_ERROR_MASK_2, DAM_NI_XMIT_MSG_VC3, 52, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, DAM_NI_XMIT_MSG_VC2, 51, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, DAM_NI_XMIT_MSG_VC1, 50, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, DAM_NI_XMIT_MSG_VC0, 49, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, DAM_IILB_XMIT_MSG_VC3, 48, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, DAM_IILB_XMIT_MSG_VC2, 47, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, DAM_IILB_XMIT_MSG_VC1, 46, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, DAM_IILB_XMIT_MSG_VC0, 45, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, RETRY_TIMEOUT_ERROR, 44, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, LUT_READ_ERROR, 43, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, CHIPLET_NOMATCH, 42, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, NI_ILLEGAL_VC, 39, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, IILB_ILLEGAL_VC, 36, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, NI_FAST_TAIL_ERROR, 35, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, IILB_FAST_TAIL_ERROR, 32, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, NI_FAST_TAIL_UNDERFLOW, 31, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, IILB_FAST_TAIL_UNDERFLOW, 26, 1) /* established */
/* established */
FIELD(TIO_NI0_ERROR_MASK_2, NI_FIFO_CREDIT_UNDERFLOW_VC3, 25, 1)
/* established */
FIELD(TIO_NI0_ERROR_MASK_2, NI_FIFO_CREDIT_UNDERFLOW_VC2, 24, 1)
/* established */
FIELD(TIO_NI0_ERROR_MASK_2, NI_FIFO_CREDIT_UNDERFLOW_VC1, 23, 1)
/* established */
FIELD(TIO_NI0_ERROR_MASK_2, NI_FIFO_CREDIT_UNDERFLOW_VC0, 22, 1)
/* established */
FIELD(TIO_NI0_ERROR_MASK_2, IILB_FIFO_CREDIT_UNDERFLOW_VC2, 13, 1)
/* established */
FIELD(TIO_NI0_ERROR_MASK_2, IILB_FIFO_CREDIT_UNDERFLOW_VC0, 12, 1)
FIELD(TIO_NI0_ERROR_MASK_2, UNDERFLOW_NI_VC3_CREDIT, 7, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, UNDERFLOW_NI_VC2_CREDIT, 6, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, UNDERFLOW_NI_VC1_CREDIT, 5, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, UNDERFLOW_NI_VC0_CREDIT, 4, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, LLP_DEADLOCK_VC3, 3, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, LLP_DEADLOCK_VC2, 2, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, LLP_DEADLOCK_VC1, 1, 1) /* established */
FIELD(TIO_NI0_ERROR_MASK_2, LLP_DEADLOCK_VC0, 0, 1) /* established */

REG64(TIO_NI0_FIRST_ERROR_1, 0x40040560) /* established */
#define TIO_NI0_FIRST_ERROR_1_RSVD 0xc3fc001e0ff03c00ull /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, NI_TAIL_TIMEOUT_VC3, 61, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, NI_TAIL_TIMEOUT_VC2, 60, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, NI_TAIL_TIMEOUT_VC1, 59, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, NI_TAIL_TIMEOUT_VC0, 58, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, IILB_TAIL_TIMEOUT_VC3, 49, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, IILB_TAIL_TIMEOUT_VC2, 48, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, IILB_TAIL_TIMEOUT_VC1, 47, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, IILB_TAIL_TIMEOUT_VC0, 46, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, NI_DEBITSAVER_OVERFLOW_VC3, 45, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, NI_DEBITSAVER_OVERFLOW_VC2, 44, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, NI_DEBITSAVER_OVERFLOW_VC1, 43, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, NI_DEBITSAVER_OVERFLOW_VC0, 42, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, NI_QUEUE_CNTR_OVERFLOW_VC3, 41, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, NI_QUEUE_CNTR_OVERFLOW_VC2, 40, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, NI_QUEUE_CNTR_OVERFLOW_VC1, 39, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, NI_QUEUE_CNTR_OVERFLOW_VC0, 38, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, NI_FAST_TAIL_OVERFLOW, 37, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, IILB_FAST_TAIL_OVERFLOW, 32, 1) /* established */
/* established */
FIELD(TIO_NI0_FIRST_ERROR_1, NI_FIFO_CREDIT_OVERFLOW_VC3, 31, 1)
/* established */
FIELD(TIO_NI0_FIRST_ERROR_1, NI_FIFO_CREDIT_OVERFLOW_VC2, 30, 1)
/* established */
FIELD(TIO_NI0_FIRST_ERROR_1, NI_FIFO_CREDIT_OVERFLOW_VC1, 29, 1)
/* established */
FIELD(TIO_NI0_FIRST_ERROR_1, NI_FIFO_CREDIT_OVERFLOW_VC0, 28, 1)
/* established */
FIELD(TIO_NI0_FIRST_ERROR_1, IILB_FIFO_CREDIT_OVERFLOW_VC2, 19, 1)
/* established */
FIELD(TIO_NI0_FIRST_ERROR_1, IILB_FIFO_CREDIT_OVERFLOW_VC0, 18, 1)
FIELD(TIO_NI0_FIRST_ERROR_1, NI_DEBIT_OVERFLOW_VC3, 17, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, NI_DEBIT_OVERFLOW_VC2, 16, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, NI_DEBIT_OVERFLOW_VC1, 15, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, NI_DEBIT_OVERFLOW_VC0, 14, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, IILB_DEBIT_OVERFLOW_VC2, 9, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, IILB_DEBIT_OVERFLOW_VC0, 8, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, OVERFLOW_NI_VC3_CREDIT, 7, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, OVERFLOW_NI_VC2_CREDIT, 6, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, OVERFLOW_NI_VC1_CREDIT, 5, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, OVERFLOW_NI_VC0_CREDIT, 4, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, OVERFLOW_LLP_DEBIT3, 3, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, OVERFLOW_LLP_DEBIT2, 2, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, OVERFLOW_LLP_DEBIT1, 1, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_1, OVERFLOW_LLP_DEBIT0, 0, 1) /* established */

REG64(TIO_NI0_FIRST_ERROR_2, 0x40040570) /* established */
#define TIO_NI0_FIRST_ERROR_2_RSVD 0xffe00366783fcf00ull /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, DAM_NI_XMIT_MSG_VC3, 52, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, DAM_NI_XMIT_MSG_VC2, 51, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, DAM_NI_XMIT_MSG_VC1, 50, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, DAM_NI_XMIT_MSG_VC0, 49, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, DAM_IILB_XMIT_MSG_VC3, 48, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, DAM_IILB_XMIT_MSG_VC2, 47, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, DAM_IILB_XMIT_MSG_VC1, 46, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, DAM_IILB_XMIT_MSG_VC0, 45, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, RETRY_TIMEOUT_ERROR, 44, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, LUT_READ_ERROR, 43, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, CHIPLET_NOMATCH, 42, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, NI_ILLEGAL_VC, 39, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, IILB_ILLEGAL_VC, 36, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, NI_FAST_TAIL_ERROR, 35, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, IILB_FAST_TAIL_ERROR, 32, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, NI_FAST_TAIL_UNDERFLOW, 31, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, IILB_FAST_TAIL_UNDERFLOW, 26, 1) /* established */
/* established */
FIELD(TIO_NI0_FIRST_ERROR_2, NI_FIFO_CREDIT_UNDERFLOW_VC3, 25, 1)
/* established */
FIELD(TIO_NI0_FIRST_ERROR_2, NI_FIFO_CREDIT_UNDERFLOW_VC2, 24, 1)
/* established */
FIELD(TIO_NI0_FIRST_ERROR_2, NI_FIFO_CREDIT_UNDERFLOW_VC1, 23, 1)
/* established */
FIELD(TIO_NI0_FIRST_ERROR_2, NI_FIFO_CREDIT_UNDERFLOW_VC0, 22, 1)
/* established */
FIELD(TIO_NI0_FIRST_ERROR_2, IILB_FIFO_CREDIT_UNDERFLOW_VC2, 13, 1)
/* established */
FIELD(TIO_NI0_FIRST_ERROR_2, IILB_FIFO_CREDIT_UNDERFLOW_VC0, 12, 1)
FIELD(TIO_NI0_FIRST_ERROR_2, UNDERFLOW_NI_VC3_CREDIT, 7, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, UNDERFLOW_NI_VC2_CREDIT, 6, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, UNDERFLOW_NI_VC1_CREDIT, 5, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, UNDERFLOW_NI_VC0_CREDIT, 4, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, LLP_DEADLOCK_VC3, 3, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, LLP_DEADLOCK_VC2, 2, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, LLP_DEADLOCK_VC1, 1, 1) /* established */
FIELD(TIO_NI0_FIRST_ERROR_2, LLP_DEADLOCK_VC0, 0, 1) /* established */

REG64(TIO_NI0_ERROR_DETAIL_1, 0x40040580) /* established */
FIELD(TIO_NI0_ERROR_DETAIL_1, HEADER, 0, 64) /* established */

REG64(TIO_NI0_ERROR_DETAIL_2, 0x40040590) /* established */
FIELD(TIO_NI0_ERROR_DETAIL_2, HEADER, 0, 64) /* established */

REG64(TIO_NI1_ERROR_SUMMARY_1, 0x40040600) /* established */
#define TIO_NI1_ERROR_SUMMARY_1_RSVD 0xc3fc001e0ff03c00ull /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, NI_TAIL_TIMEOUT_VC3, 61, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, NI_TAIL_TIMEOUT_VC2, 60, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, NI_TAIL_TIMEOUT_VC1, 59, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, NI_TAIL_TIMEOUT_VC0, 58, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, IILB_TAIL_TIMEOUT_VC3, 49, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, IILB_TAIL_TIMEOUT_VC2, 48, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, IILB_TAIL_TIMEOUT_VC1, 47, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, IILB_TAIL_TIMEOUT_VC0, 46, 1) /* established */
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, NI_DEBITSAVER_OVERFLOW_VC3, 45, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, NI_DEBITSAVER_OVERFLOW_VC2, 44, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, NI_DEBITSAVER_OVERFLOW_VC1, 43, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, NI_DEBITSAVER_OVERFLOW_VC0, 42, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, NI_QUEUE_CNTR_OVERFLOW_VC3, 41, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, NI_QUEUE_CNTR_OVERFLOW_VC2, 40, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, NI_QUEUE_CNTR_OVERFLOW_VC1, 39, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, NI_QUEUE_CNTR_OVERFLOW_VC0, 38, 1)
FIELD(TIO_NI1_ERROR_SUMMARY_1, NI_FAST_TAIL_OVERFLOW, 37, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, IILB_FAST_TAIL_OVERFLOW, 32, 1) /* established */
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, NI_FIFO_CREDIT_OVERFLOW_VC3, 31, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, NI_FIFO_CREDIT_OVERFLOW_VC2, 30, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, NI_FIFO_CREDIT_OVERFLOW_VC1, 29, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, NI_FIFO_CREDIT_OVERFLOW_VC0, 28, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, IILB_FIFO_CREDIT_OVERFLOW_VC2, 19, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, IILB_FIFO_CREDIT_OVERFLOW_VC0, 18, 1)
FIELD(TIO_NI1_ERROR_SUMMARY_1, NI_DEBIT_OVERFLOW_VC3, 17, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, NI_DEBIT_OVERFLOW_VC2, 16, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, NI_DEBIT_OVERFLOW_VC1, 15, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, NI_DEBIT_OVERFLOW_VC0, 14, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, IILB_DEBIT_OVERFLOW_VC2, 9, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, IILB_DEBIT_OVERFLOW_VC0, 8, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, OVERFLOW_NI_VC3_CREDIT, 7, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, OVERFLOW_NI_VC2_CREDIT, 6, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, OVERFLOW_NI_VC1_CREDIT, 5, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, OVERFLOW_NI_VC0_CREDIT, 4, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, OVERFLOW_LLP_DEBIT3, 3, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, OVERFLOW_LLP_DEBIT2, 2, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, OVERFLOW_LLP_DEBIT1, 1, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1, OVERFLOW_LLP_DEBIT0, 0, 1) /* established */

REG64(TIO_NI1_ERROR_SUMMARY_1_ALIAS, 0x40040608) /* established */
/* established */
#define TIO_NI1_ERROR_SUMMARY_1_ALIAS_RSVD 0xc3fc001e0ff03c00ull
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, NI_TAIL_TIMEOUT_VC3, 61, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, NI_TAIL_TIMEOUT_VC2, 60, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, NI_TAIL_TIMEOUT_VC1, 59, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, NI_TAIL_TIMEOUT_VC0, 58, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, IILB_TAIL_TIMEOUT_VC3, 49, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, IILB_TAIL_TIMEOUT_VC2, 48, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, IILB_TAIL_TIMEOUT_VC1, 47, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, IILB_TAIL_TIMEOUT_VC0, 46, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, NI_DEBITSAVER_OVERFLOW_VC3, 45, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, NI_DEBITSAVER_OVERFLOW_VC2, 44, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, NI_DEBITSAVER_OVERFLOW_VC1, 43, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, NI_DEBITSAVER_OVERFLOW_VC0, 42, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, NI_QUEUE_CNTR_OVERFLOW_VC3, 41, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, NI_QUEUE_CNTR_OVERFLOW_VC2, 40, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, NI_QUEUE_CNTR_OVERFLOW_VC1, 39, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, NI_QUEUE_CNTR_OVERFLOW_VC0, 38, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, NI_FAST_TAIL_OVERFLOW, 37, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, IILB_FAST_TAIL_OVERFLOW, 32, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, NI_FIFO_CREDIT_OVERFLOW_VC3, 31, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, NI_FIFO_CREDIT_OVERFLOW_VC2, 30, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, NI_FIFO_CREDIT_OVERFLOW_VC1, 29, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, NI_FIFO_CREDIT_OVERFLOW_VC0, 28, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, IILB_FIFO_CREDIT_OVERFLOW_VC2, 19, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, IILB_FIFO_CREDIT_OVERFLOW_VC0, 18, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, NI_DEBIT_OVERFLOW_VC3, 17, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, NI_DEBIT_OVERFLOW_VC2, 16, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, NI_DEBIT_OVERFLOW_VC1, 15, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, NI_DEBIT_OVERFLOW_VC0, 14, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, IILB_DEBIT_OVERFLOW_VC2, 9, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, IILB_DEBIT_OVERFLOW_VC0, 8, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, OVERFLOW_NI_VC3_CREDIT, 7, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, OVERFLOW_NI_VC2_CREDIT, 6, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, OVERFLOW_NI_VC1_CREDIT, 5, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, OVERFLOW_NI_VC0_CREDIT, 4, 1)
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, OVERFLOW_LLP_DEBIT3, 3, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, OVERFLOW_LLP_DEBIT2, 2, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, OVERFLOW_LLP_DEBIT1, 1, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_1_ALIAS, OVERFLOW_LLP_DEBIT0, 0, 1) /* established */

REG64(TIO_NI1_ERROR_SUMMARY_2, 0x40040610) /* established */
#define TIO_NI1_ERROR_SUMMARY_2_RSVD 0xffe00366783fcf00ull /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, DAM_NI_XMIT_MSG_VC3, 52, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, DAM_NI_XMIT_MSG_VC2, 51, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, DAM_NI_XMIT_MSG_VC1, 50, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, DAM_NI_XMIT_MSG_VC0, 49, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, DAM_IILB_XMIT_MSG_VC3, 48, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, DAM_IILB_XMIT_MSG_VC2, 47, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, DAM_IILB_XMIT_MSG_VC1, 46, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, DAM_IILB_XMIT_MSG_VC0, 45, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, RETRY_TIMEOUT_ERROR, 44, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, LUT_READ_ERROR, 43, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, CHIPLET_NOMATCH, 42, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, NI_ILLEGAL_VC, 39, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, IILB_ILLEGAL_VC, 36, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, NI_FAST_TAIL_ERROR, 35, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, IILB_FAST_TAIL_ERROR, 32, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, NI_FAST_TAIL_UNDERFLOW, 31, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, IILB_FAST_TAIL_UNDERFLOW, 26, 1) /* established */
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, NI_FIFO_CREDIT_UNDERFLOW_VC3, 25, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, NI_FIFO_CREDIT_UNDERFLOW_VC2, 24, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, NI_FIFO_CREDIT_UNDERFLOW_VC1, 23, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, NI_FIFO_CREDIT_UNDERFLOW_VC0, 22, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, IILB_FIFO_CREDIT_UNDERFLOW_VC2, 13, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, IILB_FIFO_CREDIT_UNDERFLOW_VC0, 12, 1)
FIELD(TIO_NI1_ERROR_SUMMARY_2, UNDERFLOW_NI_VC3_CREDIT, 7, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, UNDERFLOW_NI_VC2_CREDIT, 6, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, UNDERFLOW_NI_VC1_CREDIT, 5, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, UNDERFLOW_NI_VC0_CREDIT, 4, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, LLP_DEADLOCK_VC3, 3, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, LLP_DEADLOCK_VC2, 2, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, LLP_DEADLOCK_VC1, 1, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2, LLP_DEADLOCK_VC0, 0, 1) /* established */

REG64(TIO_NI1_ERROR_SUMMARY_2_ALIAS, 0x40040618) /* established */
/* established */
#define TIO_NI1_ERROR_SUMMARY_2_ALIAS_RSVD 0xffe00366783fcf00ull
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, DAM_NI_XMIT_MSG_VC3, 52, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, DAM_NI_XMIT_MSG_VC2, 51, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, DAM_NI_XMIT_MSG_VC1, 50, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, DAM_NI_XMIT_MSG_VC0, 49, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, DAM_IILB_XMIT_MSG_VC3, 48, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, DAM_IILB_XMIT_MSG_VC2, 47, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, DAM_IILB_XMIT_MSG_VC1, 46, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, DAM_IILB_XMIT_MSG_VC0, 45, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, RETRY_TIMEOUT_ERROR, 44, 1)
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, LUT_READ_ERROR, 43, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, CHIPLET_NOMATCH, 42, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, NI_ILLEGAL_VC, 39, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, IILB_ILLEGAL_VC, 36, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, NI_FAST_TAIL_ERROR, 35, 1) /* established */
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, IILB_FAST_TAIL_ERROR, 32, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, NI_FAST_TAIL_UNDERFLOW, 31, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, IILB_FAST_TAIL_UNDERFLOW, 26, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, NI_FIFO_CREDIT_UNDERFLOW_VC3, 25, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, NI_FIFO_CREDIT_UNDERFLOW_VC2, 24, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, NI_FIFO_CREDIT_UNDERFLOW_VC1, 23, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, NI_FIFO_CREDIT_UNDERFLOW_VC0, 22, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, IILB_FIFO_CREDIT_UNDERFLOW_VC2, 13, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, IILB_FIFO_CREDIT_UNDERFLOW_VC0, 12, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, UNDERFLOW_NI_VC3_CREDIT, 7, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, UNDERFLOW_NI_VC2_CREDIT, 6, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, UNDERFLOW_NI_VC1_CREDIT, 5, 1)
/* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, UNDERFLOW_NI_VC0_CREDIT, 4, 1)
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, LLP_DEADLOCK_VC3, 3, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, LLP_DEADLOCK_VC2, 2, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, LLP_DEADLOCK_VC1, 1, 1) /* established */
FIELD(TIO_NI1_ERROR_SUMMARY_2_ALIAS, LLP_DEADLOCK_VC0, 0, 1) /* established */

REG64(TIO_NI1_ERROR_OVERFLOW_1, 0x40040620) /* established */
#define TIO_NI1_ERROR_OVERFLOW_1_RSVD 0xc3fc001e0ff03c00ull /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, NI_TAIL_TIMEOUT_VC3, 61, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, NI_TAIL_TIMEOUT_VC2, 60, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, NI_TAIL_TIMEOUT_VC1, 59, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, NI_TAIL_TIMEOUT_VC0, 58, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, IILB_TAIL_TIMEOUT_VC3, 49, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, IILB_TAIL_TIMEOUT_VC2, 48, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, IILB_TAIL_TIMEOUT_VC1, 47, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, IILB_TAIL_TIMEOUT_VC0, 46, 1) /* established */
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, NI_DEBITSAVER_OVERFLOW_VC3, 45, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, NI_DEBITSAVER_OVERFLOW_VC2, 44, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, NI_DEBITSAVER_OVERFLOW_VC1, 43, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, NI_DEBITSAVER_OVERFLOW_VC0, 42, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, NI_QUEUE_CNTR_OVERFLOW_VC3, 41, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, NI_QUEUE_CNTR_OVERFLOW_VC2, 40, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, NI_QUEUE_CNTR_OVERFLOW_VC1, 39, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, NI_QUEUE_CNTR_OVERFLOW_VC0, 38, 1)
FIELD(TIO_NI1_ERROR_OVERFLOW_1, NI_FAST_TAIL_OVERFLOW, 37, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, IILB_FAST_TAIL_OVERFLOW, 32, 1) /* established */
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, NI_FIFO_CREDIT_OVERFLOW_VC3, 31, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, NI_FIFO_CREDIT_OVERFLOW_VC2, 30, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, NI_FIFO_CREDIT_OVERFLOW_VC1, 29, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, NI_FIFO_CREDIT_OVERFLOW_VC0, 28, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, IILB_FIFO_CREDIT_OVERFLOW_VC2, 19, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, IILB_FIFO_CREDIT_OVERFLOW_VC0, 18, 1)
FIELD(TIO_NI1_ERROR_OVERFLOW_1, NI_DEBIT_OVERFLOW_VC3, 17, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, NI_DEBIT_OVERFLOW_VC2, 16, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, NI_DEBIT_OVERFLOW_VC1, 15, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, NI_DEBIT_OVERFLOW_VC0, 14, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, IILB_DEBIT_OVERFLOW_VC2, 9, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, IILB_DEBIT_OVERFLOW_VC0, 8, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, OVERFLOW_NI_VC3_CREDIT, 7, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, OVERFLOW_NI_VC2_CREDIT, 6, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, OVERFLOW_NI_VC1_CREDIT, 5, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, OVERFLOW_NI_VC0_CREDIT, 4, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, OVERFLOW_LLP_DEBIT3, 3, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, OVERFLOW_LLP_DEBIT2, 2, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, OVERFLOW_LLP_DEBIT1, 1, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1, OVERFLOW_LLP_DEBIT0, 0, 1) /* established */

REG64(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, 0x40040628) /* established */
/* established */
#define TIO_NI1_ERROR_OVERFLOW_1_ALIAS_RSVD 0xc3fc001e0ff03c00ull
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, NI_TAIL_TIMEOUT_VC3, 61, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, NI_TAIL_TIMEOUT_VC2, 60, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, NI_TAIL_TIMEOUT_VC1, 59, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, NI_TAIL_TIMEOUT_VC0, 58, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, IILB_TAIL_TIMEOUT_VC3, 49, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, IILB_TAIL_TIMEOUT_VC2, 48, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, IILB_TAIL_TIMEOUT_VC1, 47, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, IILB_TAIL_TIMEOUT_VC0, 46, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, NI_DEBITSAVER_OVERFLOW_VC3, 45, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, NI_DEBITSAVER_OVERFLOW_VC2, 44, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, NI_DEBITSAVER_OVERFLOW_VC1, 43, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, NI_DEBITSAVER_OVERFLOW_VC0, 42, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, NI_QUEUE_CNTR_OVERFLOW_VC3, 41, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, NI_QUEUE_CNTR_OVERFLOW_VC2, 40, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, NI_QUEUE_CNTR_OVERFLOW_VC1, 39, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, NI_QUEUE_CNTR_OVERFLOW_VC0, 38, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, NI_FAST_TAIL_OVERFLOW, 37, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, IILB_FAST_TAIL_OVERFLOW, 32, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, NI_FIFO_CREDIT_OVERFLOW_VC3, 31, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, NI_FIFO_CREDIT_OVERFLOW_VC2, 30, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, NI_FIFO_CREDIT_OVERFLOW_VC1, 29, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, NI_FIFO_CREDIT_OVERFLOW_VC0, 28, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, IILB_FIFO_CREDIT_OVERFLOW_VC2, 19, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, IILB_FIFO_CREDIT_OVERFLOW_VC0, 18, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, NI_DEBIT_OVERFLOW_VC3, 17, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, NI_DEBIT_OVERFLOW_VC2, 16, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, NI_DEBIT_OVERFLOW_VC1, 15, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, NI_DEBIT_OVERFLOW_VC0, 14, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, IILB_DEBIT_OVERFLOW_VC2, 9, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, IILB_DEBIT_OVERFLOW_VC0, 8, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, OVERFLOW_NI_VC3_CREDIT, 7, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, OVERFLOW_NI_VC2_CREDIT, 6, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, OVERFLOW_NI_VC1_CREDIT, 5, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, OVERFLOW_NI_VC0_CREDIT, 4, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, OVERFLOW_LLP_DEBIT3, 3, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, OVERFLOW_LLP_DEBIT2, 2, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, OVERFLOW_LLP_DEBIT1, 1, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_1_ALIAS, OVERFLOW_LLP_DEBIT0, 0, 1)

REG64(TIO_NI1_ERROR_OVERFLOW_2, 0x40040630) /* established */
#define TIO_NI1_ERROR_OVERFLOW_2_RSVD 0xffe00366783fcf00ull /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, DAM_NI_XMIT_MSG_VC3, 52, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, DAM_NI_XMIT_MSG_VC2, 51, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, DAM_NI_XMIT_MSG_VC1, 50, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, DAM_NI_XMIT_MSG_VC0, 49, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, DAM_IILB_XMIT_MSG_VC3, 48, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, DAM_IILB_XMIT_MSG_VC2, 47, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, DAM_IILB_XMIT_MSG_VC1, 46, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, DAM_IILB_XMIT_MSG_VC0, 45, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, RETRY_TIMEOUT_ERROR, 44, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, LUT_READ_ERROR, 43, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, CHIPLET_NOMATCH, 42, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, NI_ILLEGAL_VC, 39, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, IILB_ILLEGAL_VC, 36, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, NI_FAST_TAIL_ERROR, 35, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, IILB_FAST_TAIL_ERROR, 32, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, NI_FAST_TAIL_UNDERFLOW, 31, 1) /* established */
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, IILB_FAST_TAIL_UNDERFLOW, 26, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, NI_FIFO_CREDIT_UNDERFLOW_VC3, 25, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, NI_FIFO_CREDIT_UNDERFLOW_VC2, 24, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, NI_FIFO_CREDIT_UNDERFLOW_VC1, 23, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, NI_FIFO_CREDIT_UNDERFLOW_VC0, 22, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, IILB_FIFO_CREDIT_UNDERFLOW_VC2, 13, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, IILB_FIFO_CREDIT_UNDERFLOW_VC0, 12, 1)
FIELD(TIO_NI1_ERROR_OVERFLOW_2, UNDERFLOW_NI_VC3_CREDIT, 7, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, UNDERFLOW_NI_VC2_CREDIT, 6, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, UNDERFLOW_NI_VC1_CREDIT, 5, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, UNDERFLOW_NI_VC0_CREDIT, 4, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, LLP_DEADLOCK_VC3, 3, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, LLP_DEADLOCK_VC2, 2, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, LLP_DEADLOCK_VC1, 1, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2, LLP_DEADLOCK_VC0, 0, 1) /* established */

REG64(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, 0x40040638) /* established */
/* established */
#define TIO_NI1_ERROR_OVERFLOW_2_ALIAS_RSVD 0xffe00366783fcf00ull
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, DAM_NI_XMIT_MSG_VC3, 52, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, DAM_NI_XMIT_MSG_VC2, 51, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, DAM_NI_XMIT_MSG_VC1, 50, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, DAM_NI_XMIT_MSG_VC0, 49, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, DAM_IILB_XMIT_MSG_VC3, 48, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, DAM_IILB_XMIT_MSG_VC2, 47, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, DAM_IILB_XMIT_MSG_VC1, 46, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, DAM_IILB_XMIT_MSG_VC0, 45, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, RETRY_TIMEOUT_ERROR, 44, 1)
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, LUT_READ_ERROR, 43, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, CHIPLET_NOMATCH, 42, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, NI_ILLEGAL_VC, 39, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, IILB_ILLEGAL_VC, 36, 1) /* established */
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, NI_FAST_TAIL_ERROR, 35, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, IILB_FAST_TAIL_ERROR, 32, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, NI_FAST_TAIL_UNDERFLOW, 31, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, IILB_FAST_TAIL_UNDERFLOW, 26, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, NI_FIFO_CREDIT_UNDERFLOW_VC3, 25, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, NI_FIFO_CREDIT_UNDERFLOW_VC2, 24, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, NI_FIFO_CREDIT_UNDERFLOW_VC1, 23, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, NI_FIFO_CREDIT_UNDERFLOW_VC0, 22, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, IILB_FIFO_CREDIT_UNDERFLOW_VC2, 13, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, IILB_FIFO_CREDIT_UNDERFLOW_VC0, 12, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, UNDERFLOW_NI_VC3_CREDIT, 7, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, UNDERFLOW_NI_VC2_CREDIT, 6, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, UNDERFLOW_NI_VC1_CREDIT, 5, 1)
/* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, UNDERFLOW_NI_VC0_CREDIT, 4, 1)
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, LLP_DEADLOCK_VC3, 3, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, LLP_DEADLOCK_VC2, 2, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, LLP_DEADLOCK_VC1, 1, 1) /* established */
FIELD(TIO_NI1_ERROR_OVERFLOW_2_ALIAS, LLP_DEADLOCK_VC0, 0, 1) /* established */

REG64(TIO_NI1_ERROR_MASK_1, 0x40040640) /* established */
#define TIO_NI1_ERROR_MASK_1_RSVD 0xc3fc001e0ff03c00ull /* established */
FIELD(TIO_NI1_ERROR_MASK_1, NI_TAIL_TIMEOUT_VC3, 61, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, NI_TAIL_TIMEOUT_VC2, 60, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, NI_TAIL_TIMEOUT_VC1, 59, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, NI_TAIL_TIMEOUT_VC0, 58, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, IILB_TAIL_TIMEOUT_VC3, 49, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, IILB_TAIL_TIMEOUT_VC2, 48, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, IILB_TAIL_TIMEOUT_VC1, 47, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, IILB_TAIL_TIMEOUT_VC0, 46, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, NI_DEBITSAVER_OVERFLOW_VC3, 45, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, NI_DEBITSAVER_OVERFLOW_VC2, 44, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, NI_DEBITSAVER_OVERFLOW_VC1, 43, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, NI_DEBITSAVER_OVERFLOW_VC0, 42, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, NI_QUEUE_CNTR_OVERFLOW_VC3, 41, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, NI_QUEUE_CNTR_OVERFLOW_VC2, 40, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, NI_QUEUE_CNTR_OVERFLOW_VC1, 39, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, NI_QUEUE_CNTR_OVERFLOW_VC0, 38, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, NI_FAST_TAIL_OVERFLOW, 37, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, IILB_FAST_TAIL_OVERFLOW, 32, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, NI_FIFO_CREDIT_OVERFLOW_VC3, 31, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, NI_FIFO_CREDIT_OVERFLOW_VC2, 30, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, NI_FIFO_CREDIT_OVERFLOW_VC1, 29, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, NI_FIFO_CREDIT_OVERFLOW_VC0, 28, 1) /* established */
/* established */
FIELD(TIO_NI1_ERROR_MASK_1, IILB_FIFO_CREDIT_OVERFLOW_VC2, 19, 1)
/* established */
FIELD(TIO_NI1_ERROR_MASK_1, IILB_FIFO_CREDIT_OVERFLOW_VC0, 18, 1)
FIELD(TIO_NI1_ERROR_MASK_1, NI_DEBIT_OVERFLOW_VC3, 17, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, NI_DEBIT_OVERFLOW_VC2, 16, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, NI_DEBIT_OVERFLOW_VC1, 15, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, NI_DEBIT_OVERFLOW_VC0, 14, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, IILB_DEBIT_OVERFLOW_VC2, 9, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, IILB_DEBIT_OVERFLOW_VC0, 8, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, OVERFLOW_NI_VC3_CREDIT, 7, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, OVERFLOW_NI_VC2_CREDIT, 6, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, OVERFLOW_NI_VC1_CREDIT, 5, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, OVERFLOW_NI_VC0_CREDIT, 4, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, OVERFLOW_LLP_DEBIT3, 3, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, OVERFLOW_LLP_DEBIT2, 2, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, OVERFLOW_LLP_DEBIT1, 1, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_1, OVERFLOW_LLP_DEBIT0, 0, 1) /* established */

REG64(TIO_NI1_ERROR_MASK_2, 0x40040650) /* established */
#define TIO_NI1_ERROR_MASK_2_RSVD 0xffe00366783fcf00ull /* established */
FIELD(TIO_NI1_ERROR_MASK_2, DAM_NI_XMIT_MSG_VC3, 52, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, DAM_NI_XMIT_MSG_VC2, 51, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, DAM_NI_XMIT_MSG_VC1, 50, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, DAM_NI_XMIT_MSG_VC0, 49, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, DAM_IILB_XMIT_MSG_VC3, 48, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, DAM_IILB_XMIT_MSG_VC2, 47, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, DAM_IILB_XMIT_MSG_VC1, 46, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, DAM_IILB_XMIT_MSG_VC0, 45, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, RETRY_TIMEOUT_ERROR, 44, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, LUT_READ_ERROR, 43, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, CHIPLET_NOMATCH, 42, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, NI_ILLEGAL_VC, 39, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, IILB_ILLEGAL_VC, 36, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, NI_FAST_TAIL_ERROR, 35, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, IILB_FAST_TAIL_ERROR, 32, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, NI_FAST_TAIL_UNDERFLOW, 31, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, IILB_FAST_TAIL_UNDERFLOW, 26, 1) /* established */
/* established */
FIELD(TIO_NI1_ERROR_MASK_2, NI_FIFO_CREDIT_UNDERFLOW_VC3, 25, 1)
/* established */
FIELD(TIO_NI1_ERROR_MASK_2, NI_FIFO_CREDIT_UNDERFLOW_VC2, 24, 1)
/* established */
FIELD(TIO_NI1_ERROR_MASK_2, NI_FIFO_CREDIT_UNDERFLOW_VC1, 23, 1)
/* established */
FIELD(TIO_NI1_ERROR_MASK_2, NI_FIFO_CREDIT_UNDERFLOW_VC0, 22, 1)
/* established */
FIELD(TIO_NI1_ERROR_MASK_2, IILB_FIFO_CREDIT_UNDERFLOW_VC2, 13, 1)
/* established */
FIELD(TIO_NI1_ERROR_MASK_2, IILB_FIFO_CREDIT_UNDERFLOW_VC0, 12, 1)
FIELD(TIO_NI1_ERROR_MASK_2, UNDERFLOW_NI_VC3_CREDIT, 7, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, UNDERFLOW_NI_VC2_CREDIT, 6, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, UNDERFLOW_NI_VC1_CREDIT, 5, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, UNDERFLOW_NI_VC0_CREDIT, 4, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, LLP_DEADLOCK_VC3, 3, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, LLP_DEADLOCK_VC2, 2, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, LLP_DEADLOCK_VC1, 1, 1) /* established */
FIELD(TIO_NI1_ERROR_MASK_2, LLP_DEADLOCK_VC0, 0, 1) /* established */

REG64(TIO_NI1_FIRST_ERROR_1, 0x40040660) /* established */
#define TIO_NI1_FIRST_ERROR_1_RSVD 0xc3fc001e0ff03c00ull /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, NI_TAIL_TIMEOUT_VC3, 61, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, NI_TAIL_TIMEOUT_VC2, 60, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, NI_TAIL_TIMEOUT_VC1, 59, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, NI_TAIL_TIMEOUT_VC0, 58, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, IILB_TAIL_TIMEOUT_VC3, 49, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, IILB_TAIL_TIMEOUT_VC2, 48, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, IILB_TAIL_TIMEOUT_VC1, 47, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, IILB_TAIL_TIMEOUT_VC0, 46, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, NI_DEBITSAVER_OVERFLOW_VC3, 45, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, NI_DEBITSAVER_OVERFLOW_VC2, 44, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, NI_DEBITSAVER_OVERFLOW_VC1, 43, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, NI_DEBITSAVER_OVERFLOW_VC0, 42, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, NI_QUEUE_CNTR_OVERFLOW_VC3, 41, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, NI_QUEUE_CNTR_OVERFLOW_VC2, 40, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, NI_QUEUE_CNTR_OVERFLOW_VC1, 39, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, NI_QUEUE_CNTR_OVERFLOW_VC0, 38, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, NI_FAST_TAIL_OVERFLOW, 37, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, IILB_FAST_TAIL_OVERFLOW, 32, 1) /* established */
/* established */
FIELD(TIO_NI1_FIRST_ERROR_1, NI_FIFO_CREDIT_OVERFLOW_VC3, 31, 1)
/* established */
FIELD(TIO_NI1_FIRST_ERROR_1, NI_FIFO_CREDIT_OVERFLOW_VC2, 30, 1)
/* established */
FIELD(TIO_NI1_FIRST_ERROR_1, NI_FIFO_CREDIT_OVERFLOW_VC1, 29, 1)
/* established */
FIELD(TIO_NI1_FIRST_ERROR_1, NI_FIFO_CREDIT_OVERFLOW_VC0, 28, 1)
/* established */
FIELD(TIO_NI1_FIRST_ERROR_1, IILB_FIFO_CREDIT_OVERFLOW_VC2, 19, 1)
/* established */
FIELD(TIO_NI1_FIRST_ERROR_1, IILB_FIFO_CREDIT_OVERFLOW_VC0, 18, 1)
FIELD(TIO_NI1_FIRST_ERROR_1, NI_DEBIT_OVERFLOW_VC3, 17, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, NI_DEBIT_OVERFLOW_VC2, 16, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, NI_DEBIT_OVERFLOW_VC1, 15, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, NI_DEBIT_OVERFLOW_VC0, 14, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, IILB_DEBIT_OVERFLOW_VC2, 9, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, IILB_DEBIT_OVERFLOW_VC0, 8, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, OVERFLOW_NI_VC3_CREDIT, 7, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, OVERFLOW_NI_VC2_CREDIT, 6, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, OVERFLOW_NI_VC1_CREDIT, 5, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, OVERFLOW_NI_VC0_CREDIT, 4, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, OVERFLOW_LLP_DEBIT3, 3, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, OVERFLOW_LLP_DEBIT2, 2, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, OVERFLOW_LLP_DEBIT1, 1, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_1, OVERFLOW_LLP_DEBIT0, 0, 1) /* established */

REG64(TIO_NI1_FIRST_ERROR_2, 0x40040670) /* established */
#define TIO_NI1_FIRST_ERROR_2_RSVD 0xffe00366783fcf00ull /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, DAM_NI_XMIT_MSG_VC3, 52, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, DAM_NI_XMIT_MSG_VC2, 51, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, DAM_NI_XMIT_MSG_VC1, 50, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, DAM_NI_XMIT_MSG_VC0, 49, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, DAM_IILB_XMIT_MSG_VC3, 48, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, DAM_IILB_XMIT_MSG_VC2, 47, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, DAM_IILB_XMIT_MSG_VC1, 46, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, DAM_IILB_XMIT_MSG_VC0, 45, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, RETRY_TIMEOUT_ERROR, 44, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, LUT_READ_ERROR, 43, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, CHIPLET_NOMATCH, 42, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, NI_ILLEGAL_VC, 39, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, IILB_ILLEGAL_VC, 36, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, NI_FAST_TAIL_ERROR, 35, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, IILB_FAST_TAIL_ERROR, 32, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, NI_FAST_TAIL_UNDERFLOW, 31, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, IILB_FAST_TAIL_UNDERFLOW, 26, 1) /* established */
/* established */
FIELD(TIO_NI1_FIRST_ERROR_2, NI_FIFO_CREDIT_UNDERFLOW_VC3, 25, 1)
/* established */
FIELD(TIO_NI1_FIRST_ERROR_2, NI_FIFO_CREDIT_UNDERFLOW_VC2, 24, 1)
/* established */
FIELD(TIO_NI1_FIRST_ERROR_2, NI_FIFO_CREDIT_UNDERFLOW_VC1, 23, 1)
/* established */
FIELD(TIO_NI1_FIRST_ERROR_2, NI_FIFO_CREDIT_UNDERFLOW_VC0, 22, 1)
/* established */
FIELD(TIO_NI1_FIRST_ERROR_2, IILB_FIFO_CREDIT_UNDERFLOW_VC2, 13, 1)
/* established */
FIELD(TIO_NI1_FIRST_ERROR_2, IILB_FIFO_CREDIT_UNDERFLOW_VC0, 12, 1)
FIELD(TIO_NI1_FIRST_ERROR_2, UNDERFLOW_NI_VC3_CREDIT, 7, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, UNDERFLOW_NI_VC2_CREDIT, 6, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, UNDERFLOW_NI_VC1_CREDIT, 5, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, UNDERFLOW_NI_VC0_CREDIT, 4, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, LLP_DEADLOCK_VC3, 3, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, LLP_DEADLOCK_VC2, 2, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, LLP_DEADLOCK_VC1, 1, 1) /* established */
FIELD(TIO_NI1_FIRST_ERROR_2, LLP_DEADLOCK_VC0, 0, 1) /* established */

REG64(TIO_NI1_ERROR_DETAIL_1, 0x40040680) /* established */
FIELD(TIO_NI1_ERROR_DETAIL_1, HEADER, 0, 64) /* established */

REG64(TIO_NI1_ERROR_DETAIL_2, 0x40040690) /* established */
FIELD(TIO_NI1_ERROR_DETAIL_2, HEADER, 0, 64) /* established */

#define TIO_BIG_WINDOW_SIZE_BITS 0x1eu /* established */
#define TIO_CE_PART_NUMBER 0xce00u /* established */
#define TIO_CTALK_CHIPLET_SHIFT 0x26u /* established */
#define TIO_CTALK_NASID_SHIFT 0x28u /* established */
#define TIO_ERROR_VECTOR 0x36u /* established */
#define TIO_ERROR_VECTOR_TIOCA 0x35u /* established */
#define TIO_ERROR_VECTOR_TIOCX 0x37u /* established */
#define TIO_FPGA_CORELET 0x3u /* established */
#define TIO_INTR_VECTOR_SHIFT 0x38u /* established */
#define TIO_KLTYPE_TIO 0x12u /* established */
#define TIO_SAL_HUB_ERROR_INTERRUPT 0x2000060u /* established */
#define TIO_SAL_IOIF_INTERRUPT 0x200004au /* established */
#define TIO_SMALL_WINDOW_SIZE_BITS 0x1cu /* established */
#define TIO_WIDGET_ID_OFFSET 0x0u /* established */

#endif /* HW_TIO_REGS_H */
