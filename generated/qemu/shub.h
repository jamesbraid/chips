/* generated from devices/shub/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 d1cb3f625998537c13fa2fd68b34b1b90780c512f8ab90d8fcb7f33b3fbc692f */
/* SHub 1 registers outside the I/O interface: interrupts, local block,
 * real-time clock, PIO write status, TLB purge, junk bus LEDs */
/* Names are SHUB_*; name source: imported-unchecked. */
#ifndef HW_SHUB_REGS_H
#define HW_SHUB_REGS_H

#include "hw/core/registerfields.h"

#define SHUB_MMR_BASE 0x100000000ull
#define SHUB_JUNK_BASE 0x7fed00000ull

/* Offsets from here are relative to SHUB_MMR_BASE. */

REG64(SHUB_CHIP_ID, 0x0) /* established */
FIELD(SHUB_CHIP_ID, REVISION, 28, 4) /* inferred */
FIELD(SHUB_CHIP_ID, PART_NUMBER, 12, 16) /* established */

REG64(SHUB_MD_MBIST_STATUS, 0x80) /* established */
#define SHUB_MD_MBIST_STATUS_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_MBIST_STATUS, CANCELLED, 38, 1) /* established */
FIELD(SHUB_MD_MBIST_STATUS, MULTIPLE_DETECTED, 37, 1) /* established */
FIELD(SHUB_MD_MBIST_STATUS, CMP_ERR, 36, 1) /* inferred */
FIELD(SHUB_MD_MBIST_STATUS, FAIL_ADDR, 0, 33) /* inferred */

REG64(SHUB_MD_MBIST_ERR, 0xb8) /* established */
#define SHUB_MD_MBIST_ERR_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_MBIST_ERR, XN_PKT_SIZE, 34, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, PI_PKT_SIZE, 33, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, RED_BLACK_ERR_TIMEOUT, 32, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, XN_REQUEST_OVERFLOW, 31, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, PI_REQUEST_OVERFLOW, 30, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, XN_REPLY_OVERFLOW, 29, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, PI_REPLY_OVERFLOW, 28, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, DQRS_INT_HW, 26, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, DQRS_INT_COR, 25, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, DQRS_INT_UC, 24, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, DQRP_INT_HW, 22, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, DQRP_INT_COR, 21, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, DQRP_INT_UC, 20, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, DQLS_INT_HW, 18, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, DQLS_INT_COR, 17, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, DQLS_INT_UC, 16, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, DQLP_INT_HW, 14, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, DQLP_INT_COR, 13, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, DQLP_INT_UC, 12, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, DIR_ACC, 10, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, ACY_INT_HW, 9, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, ACX_INT_HW, 8, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, DQRP_DIR_COR, 7, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, DQRP_DIR_UC, 6, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, DQLP_DIR_COR, 5, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, DQLP_DIR_UC, 4, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, DQRP_DIR_PERR, 3, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, DQLP_DIR_PERR, 2, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, NONEXIST_ADDR, 1, 1) /* established */
FIELD(SHUB_MD_MBIST_ERR, ILLEGAL_CMD, 0, 1) /* established */

REG64(SHUB_MD_MBIST_MASK, 0xc0) /* established */
FIELD(SHUB_MD_MBIST_MASK, XN_PKT_SIZE, 34, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, PI_PKT_SIZE, 33, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, RED_BLACK_ERR_TIMEOUT, 32, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, XN_REQUEST_OVERFLOW, 31, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, PI_REQUEST_OVERFLOW, 30, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, XN_REPLY_OVERFLOW, 29, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, PI_REPLY_OVERFLOW, 28, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, DQRS_INT_HW, 26, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, DQRS_INT_COR, 25, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, DQRS_INT_UC, 24, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, DQRP_INT_HW, 22, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, DQRP_INT_COR, 21, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, DQRP_INT_UC, 20, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, DQLS_INT_HW, 18, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, DQLS_INT_COR, 17, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, DQLS_INT_UC, 16, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, DQLP_INT_HW, 14, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, DQLP_INT_COR, 13, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, DQLP_INT_UC, 12, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, DIR_ACC, 10, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, ACY_INT_HW, 9, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, ACX_INT_HW, 8, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, DQRP_DIR_COR, 7, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, DQRP_DIR_UC, 6, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, DQLP_DIR_COR, 5, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, DQLP_DIR_UC, 4, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, DQRP_DIR_PERR, 3, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, DQLP_DIR_PERR, 2, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, NONEXIST_ADDR, 1, 1) /* established */
FIELD(SHUB_MD_MBIST_MASK, ILLEGAL_CMD, 0, 1) /* established */

REG64(SHUB_MD_BANK_CFG0, 0x10000) /* established */
#define SHUB_MD_BANK_CFG0_RESET 0x26f4f2f0full /* inferred */
FIELD(SHUB_MD_BANK_CFG0, TIMING_IDX, 32, 4) /* inferred */
FIELD(SHUB_MD_BANK_CFG0, B3_FIELD, 29, 2) /* established */
FIELD(SHUB_MD_BANK_CFG0, DIMM3_REV, 28, 1) /* established */
FIELD(SHUB_MD_BANK_CFG0, B3_RANK, 27, 1) /* inferred */
FIELD(SHUB_MD_BANK_CFG0, B3_DENSITY, 24, 3) /* inferred */
FIELD(SHUB_MD_BANK_CFG0, B2_FIELD, 21, 2) /* established */
FIELD(SHUB_MD_BANK_CFG0, DIMM2_REV, 20, 1) /* established */
FIELD(SHUB_MD_BANK_CFG0, B2_RANK, 19, 1) /* inferred */
FIELD(SHUB_MD_BANK_CFG0, B2_DENSITY, 16, 3) /* inferred */
FIELD(SHUB_MD_BANK_CFG0, B1_FIELD, 13, 2) /* established */
FIELD(SHUB_MD_BANK_CFG0, DIMM1_REV, 12, 1) /* established */
FIELD(SHUB_MD_BANK_CFG0, B1_RANK, 11, 1) /* inferred */
FIELD(SHUB_MD_BANK_CFG0, B1_DENSITY, 8, 3) /* inferred */
FIELD(SHUB_MD_BANK_CFG0, B0_FIELD, 5, 2) /* established */
FIELD(SHUB_MD_BANK_CFG0, DIMM0_REV, 4, 1) /* established */
FIELD(SHUB_MD_BANK_CFG0, B0_RANK, 3, 1) /* inferred */
FIELD(SHUB_MD_BANK_CFG0, B0_DENSITY, 0, 3) /* inferred */

REG64(SHUB_MD_BANK_CFG1, 0x10008) /* established */
#define SHUB_MD_BANK_CFG1_RESET 0x26f4f2f0full /* inferred */
FIELD(SHUB_MD_BANK_CFG1, TIMING_IDX, 32, 4) /* inferred */
FIELD(SHUB_MD_BANK_CFG1, B3_FIELD, 29, 2) /* established */
FIELD(SHUB_MD_BANK_CFG1, DIMM3_REV, 28, 1) /* established */
FIELD(SHUB_MD_BANK_CFG1, B3_RANK, 27, 1) /* inferred */
FIELD(SHUB_MD_BANK_CFG1, B3_DENSITY, 24, 3) /* inferred */
FIELD(SHUB_MD_BANK_CFG1, B2_FIELD, 21, 2) /* established */
FIELD(SHUB_MD_BANK_CFG1, DIMM2_REV, 20, 1) /* established */
FIELD(SHUB_MD_BANK_CFG1, B2_RANK, 19, 1) /* inferred */
FIELD(SHUB_MD_BANK_CFG1, B2_DENSITY, 16, 3) /* inferred */
FIELD(SHUB_MD_BANK_CFG1, B1_FIELD, 13, 2) /* established */
FIELD(SHUB_MD_BANK_CFG1, DIMM1_REV, 12, 1) /* established */
FIELD(SHUB_MD_BANK_CFG1, B1_RANK, 11, 1) /* inferred */
FIELD(SHUB_MD_BANK_CFG1, B1_DENSITY, 8, 3) /* inferred */
FIELD(SHUB_MD_BANK_CFG1, B0_FIELD, 5, 2) /* established */
FIELD(SHUB_MD_BANK_CFG1, DIMM0_REV, 4, 1) /* established */
FIELD(SHUB_MD_BANK_CFG1, B0_RANK, 3, 1) /* inferred */
FIELD(SHUB_MD_BANK_CFG1, B0_DENSITY, 0, 3) /* inferred */

REG64(SHUB_MD_BANK_CFG2, 0x10010) /* established */
#define SHUB_MD_BANK_CFG2_RESET 0x26f4f2f0full /* inferred */
FIELD(SHUB_MD_BANK_CFG2, TIMING_IDX, 32, 4) /* inferred */
FIELD(SHUB_MD_BANK_CFG2, B3_FIELD, 29, 2) /* established */
FIELD(SHUB_MD_BANK_CFG2, DIMM3_REV, 28, 1) /* established */
FIELD(SHUB_MD_BANK_CFG2, B3_RANK, 27, 1) /* inferred */
FIELD(SHUB_MD_BANK_CFG2, B3_DENSITY, 24, 3) /* inferred */
FIELD(SHUB_MD_BANK_CFG2, B2_FIELD, 21, 2) /* established */
FIELD(SHUB_MD_BANK_CFG2, DIMM2_REV, 20, 1) /* established */
FIELD(SHUB_MD_BANK_CFG2, B2_RANK, 19, 1) /* inferred */
FIELD(SHUB_MD_BANK_CFG2, B2_DENSITY, 16, 3) /* inferred */
FIELD(SHUB_MD_BANK_CFG2, B1_FIELD, 13, 2) /* established */
FIELD(SHUB_MD_BANK_CFG2, DIMM1_REV, 12, 1) /* established */
FIELD(SHUB_MD_BANK_CFG2, B1_RANK, 11, 1) /* inferred */
FIELD(SHUB_MD_BANK_CFG2, B1_DENSITY, 8, 3) /* inferred */
FIELD(SHUB_MD_BANK_CFG2, B0_FIELD, 5, 2) /* established */
FIELD(SHUB_MD_BANK_CFG2, DIMM0_REV, 4, 1) /* established */
FIELD(SHUB_MD_BANK_CFG2, B0_RANK, 3, 1) /* inferred */
FIELD(SHUB_MD_BANK_CFG2, B0_DENSITY, 0, 3) /* inferred */

REG64(SHUB_MD_TIMING_0, 0x10020) /* established */
#define SHUB_MD_TIMING_0_RESET 0x108443103322100cull /* inferred */
FIELD(SHUB_MD_TIMING_0, CLR_DIR_CACHE, 63, 1) /* established */
FIELD(SHUB_MD_TIMING_0, INV_CAS_ADDR, 62, 1) /* established */
FIELD(SHUB_MD_TIMING_0, REQ_CNTR_VAL, 56, 6) /* established */
FIELD(SHUB_MD_TIMING_0, REQ_CNTR_DIS, 55, 1) /* established */
FIELD(SHUB_MD_TIMING_0, TRCD4, 54, 1) /* inferred */
FIELD(SHUB_MD_TIMING_0, TRCD2, 53, 1) /* inferred */
FIELD(SHUB_MD_TIMING_0, TRCD3, 52, 1) /* inferred */
FIELD(SHUB_MD_TIMING_0, ROW_C, 48, 4) /* established */
FIELD(SHUB_MD_TIMING_0, ROW_B, 44, 4) /* established */
FIELD(SHUB_MD_TIMING_0, ROW_A, 40, 4) /* established */
FIELD(SHUB_MD_TIMING_0, ROW_LO, 8, 32) /* established */
FIELD(SHUB_MD_TIMING_0, DIR_COUNTER_INIT, 2, 6) /* established */
FIELD(SHUB_MD_TIMING_0, DIRC_RANDOM_REPLACEMENT, 1, 1) /* established */
FIELD(SHUB_MD_TIMING_0, MODE_SERIAL, 0, 1) /* established */

REG64(SHUB_MD_TIMING_1, 0x10028) /* established */
#define SHUB_MD_TIMING_1_RESET 0x585418ull /* inferred */
FIELD(SHUB_MD_TIMING_1, U5, 20, 4) /* established */
FIELD(SHUB_MD_TIMING_1, U4, 16, 4) /* established */
FIELD(SHUB_MD_TIMING_1, U3, 12, 4) /* established */
FIELD(SHUB_MD_TIMING_1, U2, 8, 4) /* established */
FIELD(SHUB_MD_TIMING_1, U1, 4, 4) /* established */
FIELD(SHUB_MD_TIMING_1, U0, 0, 4) /* established */

REG64(SHUB_MD_REFRESH_0, 0x10030) /* established */
#define SHUB_MD_REFRESH_0_RESET 0x9cc300ull /* inferred */
FIELD(SHUB_MD_REFRESH_0, BANK_SMALL, 24, 4) /* established */
FIELD(SHUB_MD_REFRESH_0, INTERLEAVE, 23, 1) /* established */
FIELD(SHUB_MD_REFRESH_0, TRFC, 17, 6) /* inferred */
FIELD(SHUB_MD_REFRESH_0, INTERVAL, 8, 9) /* inferred */
FIELD(SHUB_MD_REFRESH_0, CS_ENABLE, 0, 8) /* inferred */

REG64(SHUB_MD_TIMING_2, 0x10040) /* established */
#define SHUB_MD_TIMING_2_RESET 0x108443103322100cull /* inferred */
FIELD(SHUB_MD_TIMING_2, CLR_DIR_CACHE, 63, 1) /* established */
FIELD(SHUB_MD_TIMING_2, INV_CAS_ADDR, 62, 1) /* established */
FIELD(SHUB_MD_TIMING_2, REQ_CNTR_VAL, 56, 6) /* established */
FIELD(SHUB_MD_TIMING_2, REQ_CNTR_DIS, 55, 1) /* established */
FIELD(SHUB_MD_TIMING_2, TRCD4, 54, 1) /* inferred */
FIELD(SHUB_MD_TIMING_2, TRCD2, 53, 1) /* inferred */
FIELD(SHUB_MD_TIMING_2, TRCD3, 52, 1) /* inferred */
FIELD(SHUB_MD_TIMING_2, ROW_C, 48, 4) /* established */
FIELD(SHUB_MD_TIMING_2, ROW_B, 44, 4) /* established */
FIELD(SHUB_MD_TIMING_2, ROW_A, 40, 4) /* established */
FIELD(SHUB_MD_TIMING_2, ROW_LO, 8, 32) /* established */
FIELD(SHUB_MD_TIMING_2, DIR_COUNTER_INIT, 2, 6) /* established */
FIELD(SHUB_MD_TIMING_2, DIRC_RANDOM_REPLACEMENT, 1, 1) /* established */
FIELD(SHUB_MD_TIMING_2, MODE_SERIAL, 0, 1) /* established */

REG64(SHUB_MD_TIMING_3, 0x10048) /* established */
#define SHUB_MD_TIMING_3_RESET 0x585418ull /* inferred */
FIELD(SHUB_MD_TIMING_3, U5, 20, 4) /* established */
FIELD(SHUB_MD_TIMING_3, U4, 16, 4) /* established */
FIELD(SHUB_MD_TIMING_3, U3, 12, 4) /* established */
FIELD(SHUB_MD_TIMING_3, U2, 8, 4) /* established */
FIELD(SHUB_MD_TIMING_3, U1, 4, 4) /* established */
FIELD(SHUB_MD_TIMING_3, U0, 0, 4) /* established */

REG64(SHUB_MD_REFRESH_1, 0x10050) /* established */
#define SHUB_MD_REFRESH_1_RESET 0x9cc300ull /* inferred */
FIELD(SHUB_MD_REFRESH_1, BANK_SMALL, 24, 4) /* established */
FIELD(SHUB_MD_REFRESH_1, INTERLEAVE, 23, 1) /* established */
FIELD(SHUB_MD_REFRESH_1, TRFC, 17, 6) /* inferred */
FIELD(SHUB_MD_REFRESH_1, INTERVAL, 8, 9) /* inferred */
FIELD(SHUB_MD_REFRESH_1, CS_ENABLE, 0, 8) /* inferred */

REG64(SHUB_MD_CONST_58, 0x10058) /* established */
#define SHUB_MD_CONST_58_RESET 0x40000400ull /* inferred */
FIELD(SHUB_MD_CONST_58, ERR_TIME, 16, 36) /* established */
FIELD(SHUB_MD_CONST_58, TIME, 0, 16) /* established */

REG64(SHUB_MD_CTL_60, 0x10060) /* established */
#define SHUB_MD_CTL_60_RESET 0x10107ull /* inferred */
FIELD(SHUB_MD_CTL_60, ALTERNATE_XN_RP_PLANE, 52, 1) /* established */
FIELD(SHUB_MD_CTL_60, DISABLED_VICTIMS, 44, 6) /* established */
FIELD(SHUB_MD_CTL_60, DISABLED_WRITE_TNUMS, 36, 5) /* established */
FIELD(SHUB_MD_CTL_60, DISABLED_READ_TNUMS, 28, 5) /* established */
FIELD(SHUB_MD_CTL_60, THROTTLE_CNT, 20, 8) /* established */
FIELD(SHUB_MD_CTL_60, LOW_VICTIM_BUFFER_THRESHOLD, 12, 6) /* established */
FIELD(SHUB_MD_CTL_60, LOW_WRITE_BUFFER_THRESHOLD, 4, 6) /* established */
FIELD(SHUB_MD_CTL_60, XN_RD_SAME_AS_PI, 3, 1) /* established */
FIELD(SHUB_MD_CTL_60, JNR_BYPASS_ENABLE, 2, 1) /* established */
FIELD(SHUB_MD_CTL_60, SPEC_HEADER_ENABLE, 1, 1) /* established */
FIELD(SHUB_MD_CTL_60, EXPRESS_HEADER_ENABLE, 0, 1) /* established */

REG64(SHUB_MD_REG_0001_0068, 0x10068) /* established */
#define SHUB_MD_REG_0001_0068_RESET 0x2ull /* inferred */
FIELD(SHUB_MD_REG_0001_0068, DEPTH, 0, 6) /* established */

REG64(SHUB_MD_CONST_78, 0x10078) /* established */
#define SHUB_MD_CONST_78_RESET 0x4ull /* inferred */
FIELD(SHUB_MD_CONST_78, DEPTH, 0, 6) /* established */

REG64(SHUB_MD_MBIST_CMD, 0x20080) /* established */
#define SHUB_MD_MBIST_CMD_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_MBIST_CMD, DWORD_ADDR, 3, 47) /* established */

REG64(SHUB_MD_MBIST_CTL, 0x20088) /* established */
#define SHUB_MD_MBIST_CTL_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_MBIST_CTL, RESET_STATE, 44, 1) /* established */
FIELD(SHUB_MD_MBIST_CTL, MEM_IDLE, 42, 1) /* established */
FIELD(SHUB_MD_MBIST_CTL, FAIL, 41, 1) /* established */
FIELD(SHUB_MD_MBIST_CTL, GO, 40, 1) /* established */
FIELD(SHUB_MD_MBIST_CTL, OP, 32, 7) /* established */
FIELD(SHUB_MD_MBIST_CTL, VALUE, 0, 31) /* established */

REG64(SHUB_MD_REG_0003_0000, 0x30000) /* established */
#define SHUB_MD_REG_0003_0000_RESET 0x10ull /* inferred */
FIELD(SHUB_MD_REG_0003_0000, EN_DIRPOIS, 4, 1) /* established */
FIELD(SHUB_MD_REG_0003_0000, EN_DIRECC, 3, 1) /* established */
FIELD(SHUB_MD_REG_0003_0000, SYS_SIZE, 0, 3) /* established */

REG64(SHUB_MD_DQLP_DIR_PRESVEC, 0x30100) /* established */
#define SHUB_MD_DQLP_DIR_PRESVEC_COUNT 4
#define SHUB_MD_DQLP_DIR_PRESVEC_STRIDE 0x10
#define SHUB_MD_DQLP_DIR_PRESVEC_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_DQLP_DIR_PRESVEC, VEC, 0, 64) /* established */

REG64(SHUB_MD_REG_0003_0200, 0x30200) /* established */
#define SHUB_MD_REG_0003_0200_COUNT 8
#define SHUB_MD_REG_0003_0200_STRIDE 0x10
#define SHUB_MD_REG_0003_0200_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_REG_0003_0200, VEC, 0, 64) /* established */

REG64(SHUB_MD_DQLP_DIR_PRIVILEGE_VECTOR, 0x30300) /* established */
#define SHUB_MD_DQLP_DIR_PRIVILEGE_VECTOR_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_DQLP_DIR_PRIVILEGE_VECTOR, OUT, 14, 14) /* established */
FIELD(SHUB_MD_DQLP_DIR_PRIVILEGE_VECTOR, IN, 0, 14) /* established */

REG64(SHUB_MD_DQLP_DIR_PRIVEC, 0x30310) /* established */
#define SHUB_MD_DQLP_DIR_PRIVEC_COUNT 7
#define SHUB_MD_DQLP_DIR_PRIVEC_STRIDE 0x10
#define SHUB_MD_DQLP_DIR_PRIVEC_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_DQLP_DIR_PRIVEC, OUT, 14, 14) /* established */
FIELD(SHUB_MD_DQLP_DIR_PRIVEC, IN, 0, 14) /* established */

REG64(SHUB_MD_REG_0003_0400, 0x30400) /* established */
#define SHUB_MD_REG_0003_0400_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_REG_0003_0400, TIMER_CUR, 13, 9) /* established */
FIELD(SHUB_MD_REG_0003_0400, TIMER_EN, 12, 1) /* established */
FIELD(SHUB_MD_REG_0003_0400, TIMER_DIV, 0, 12) /* established */

REG64(SHUB_MD_DIR_ACCESS_LP, 0x31000) /* established */
#define SHUB_MD_DIR_ACCESS_LP_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_DIR_ACCESS_LP, ACC, 55, 3) /* established */
FIELD(SHUB_MD_DIR_ACCESS_LP, PRI, 52, 3) /* established */
FIELD(SHUB_MD_DIR_ACCESS_LP, DIRB, 26, 26) /* established */
FIELD(SHUB_MD_DIR_ACCESS_LP, DIRA, 0, 26) /* established */

REG64(SHUB_MD_BIST_DATA_A0, 0x38000) /* established */
#define SHUB_MD_BIST_DATA_A0_COUNT 4
#define SHUB_MD_BIST_DATA_A0_STRIDE 0x10000
#define SHUB_MD_BIST_DATA_A0_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_BIST_DATA_A0, ARM, 42, 1) /* established */
FIELD(SHUB_MD_BIST_DATA_A0, ROT, 41, 1) /* established */
FIELD(SHUB_MD_BIST_DATA_A0, INV, 40, 1) /* established */
FIELD(SHUB_MD_BIST_DATA_A0, PAT, 0, 32) /* established */

REG64(SHUB_MD_BIST_DATA_B0, 0x38010) /* established */
#define SHUB_MD_BIST_DATA_B0_COUNT 4
#define SHUB_MD_BIST_DATA_B0_STRIDE 0x10000
#define SHUB_MD_BIST_DATA_B0_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_BIST_DATA_B0, ROT, 41, 1) /* established */
FIELD(SHUB_MD_BIST_DATA_B0, INV, 40, 1) /* established */
FIELD(SHUB_MD_BIST_DATA_B0, PAT, 0, 32) /* established */

REG64(SHUB_MD_BIST_DATA_A1, 0x38800) /* established */
#define SHUB_MD_BIST_DATA_A1_COUNT 4
#define SHUB_MD_BIST_DATA_A1_STRIDE 0x10000
#define SHUB_MD_BIST_DATA_A1_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_BIST_DATA_A1, ARM, 42, 1) /* established */
FIELD(SHUB_MD_BIST_DATA_A1, ROT, 41, 1) /* established */
FIELD(SHUB_MD_BIST_DATA_A1, INV, 40, 1) /* established */
FIELD(SHUB_MD_BIST_DATA_A1, PAT, 0, 32) /* established */

REG64(SHUB_MD_BIST_DATA_B1, 0x38810) /* established */
#define SHUB_MD_BIST_DATA_B1_COUNT 4
#define SHUB_MD_BIST_DATA_B1_STRIDE 0x10000
#define SHUB_MD_BIST_DATA_B1_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_BIST_DATA_B1, ROT, 41, 1) /* established */
FIELD(SHUB_MD_BIST_DATA_B1, INV, 40, 1) /* established */
FIELD(SHUB_MD_BIST_DATA_B1, PAT, 0, 32) /* established */

REG64(SHUB_MD_REG_0005_0000, 0x50000) /* established */
#define SHUB_MD_REG_0005_0000_RESET 0x10ull /* inferred */
FIELD(SHUB_MD_REG_0005_0000, EN_DIRPOIS, 4, 1) /* established */
FIELD(SHUB_MD_REG_0005_0000, EN_DIRECC, 3, 1) /* established */
FIELD(SHUB_MD_REG_0005_0000, SYS_SIZE, 0, 3) /* established */

REG64(SHUB_MD_DQRP_DIR_PRESVEC, 0x50100) /* established */
#define SHUB_MD_DQRP_DIR_PRESVEC_COUNT 4
#define SHUB_MD_DQRP_DIR_PRESVEC_STRIDE 0x10
#define SHUB_MD_DQRP_DIR_PRESVEC_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_DQRP_DIR_PRESVEC, VEC, 0, 64) /* established */

REG64(SHUB_MD_REG_0005_0200, 0x50200) /* established */
#define SHUB_MD_REG_0005_0200_COUNT 8
#define SHUB_MD_REG_0005_0200_STRIDE 0x10
#define SHUB_MD_REG_0005_0200_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_REG_0005_0200, VEC, 0, 64) /* established */

REG64(SHUB_MD_DQRP_DIR_PRIVILEGE_VECTOR, 0x50300) /* established */
#define SHUB_MD_DQRP_DIR_PRIVILEGE_VECTOR_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_DQRP_DIR_PRIVILEGE_VECTOR, OUT, 14, 14) /* established */
FIELD(SHUB_MD_DQRP_DIR_PRIVILEGE_VECTOR, IN, 0, 14) /* established */

REG64(SHUB_MD_DQRP_DIR_PRIVEC, 0x50310) /* established */
#define SHUB_MD_DQRP_DIR_PRIVEC_COUNT 7
#define SHUB_MD_DQRP_DIR_PRIVEC_STRIDE 0x10
#define SHUB_MD_DQRP_DIR_PRIVEC_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_DQRP_DIR_PRIVEC, OUT, 14, 14) /* established */
FIELD(SHUB_MD_DQRP_DIR_PRIVEC, IN, 0, 14) /* established */

REG64(SHUB_MD_REG_0005_0400, 0x50400) /* established */
#define SHUB_MD_REG_0005_0400_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_REG_0005_0400, TIMER_CUR, 13, 9) /* established */
FIELD(SHUB_MD_REG_0005_0400, TIMER_EN, 12, 1) /* established */
FIELD(SHUB_MD_REG_0005_0400, TIMER_DIV, 0, 12) /* established */

REG64(SHUB_MD_DIR_ACCESS_RP, 0x51000) /* established */
#define SHUB_MD_DIR_ACCESS_RP_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_DIR_ACCESS_RP, ACC, 55, 3) /* established */
FIELD(SHUB_MD_DIR_ACCESS_RP, PRI, 52, 3) /* established */
FIELD(SHUB_MD_DIR_ACCESS_RP, DIRB, 26, 26) /* established */
FIELD(SHUB_MD_DIR_ACCESS_RP, DIRA, 0, 26) /* established */

REG64(SHUB_II_INT, 0x10000000) /* established */
#define SHUB_II_INT_COUNT 2
#define SHUB_II_INT_STRIDE 0x100
#define SHUB_II_INT_RESET 0x0ull /* inferred */
FIELD(SHUB_II_INT, SEND, 8, 1) /* established */
FIELD(SHUB_II_INT, IDX, 0, 8) /* established */

REG64(SHUB_II_INT_CONFIG, 0x10000080) /* established */
#define SHUB_II_INT_CONFIG_COUNT 2
#define SHUB_II_INT_CONFIG_STRIDE 0x100
#define SHUB_II_INT_CONFIG_RESET 0x0ull /* inferred */
FIELD(SHUB_II_INT_CONFIG, BASE, 21, 29) /* established */
FIELD(SHUB_II_INT_CONFIG, PID, 4, 16) /* established */
FIELD(SHUB_II_INT_CONFIG, AGENT, 3, 1) /* established */
FIELD(SHUB_II_INT_CONFIG, TYPE, 0, 3) /* established */

REG64(SHUB_II_INT_ENABLE, 0x10000200) /* established */
#define SHUB_II_INT_ENABLE_COUNT 2
#define SHUB_II_INT_ENABLE_STRIDE 0x80
#define SHUB_II_INT_ENABLE_RESET 0x0ull /* inferred */
FIELD(SHUB_II_INT_ENABLE, ENABLE, 0, 1) /* established */

REG64(SHUB_INT_NODE_ID_CONFIG, 0x10000300) /* established */
#define SHUB_INT_NODE_ID_CONFIG_RESET 0x0ull /* inferred */
FIELD(SHUB_INT_NODE_ID_CONFIG, ID_SEL, 11, 1) /* established */
FIELD(SHUB_INT_NODE_ID_CONFIG, NODE_ID, 0, 11) /* established */

REG64(SHUB_IPI_INT, 0x10000380) /* established */
FIELD(SHUB_IPI_INT, SEND, 63, 1) /* established */
FIELD(SHUB_IPI_INT, IDX, 52, 8) /* established */
FIELD(SHUB_IPI_INT, BASE, 21, 29) /* established */
FIELD(SHUB_IPI_INT, PID, 4, 16) /* established */
FIELD(SHUB_IPI_INT, AGENT, 3, 1) /* established */
FIELD(SHUB_IPI_INT, TYPE, 0, 3) /* established */

REG64(SHUB_IPI_INT_ENABLE, 0x10000400) /* established */
#define SHUB_IPI_INT_ENABLE_RESET 0x0ull /* inferred */
FIELD(SHUB_IPI_INT_ENABLE, PIO_ENABLE, 0, 1) /* established */

REG64(SHUB_LOCAL_INT_CONFIG, 0x10000480) /* established */
#define SHUB_LOCAL_INT_CONFIG_COUNT 6
#define SHUB_LOCAL_INT_CONFIG_STRIDE 0x100
#define SHUB_LOCAL_INT_CONFIG_RESET 0x0ull /* inferred */
FIELD(SHUB_LOCAL_INT_CONFIG, IDX, 52, 8) /* established */
FIELD(SHUB_LOCAL_INT_CONFIG, BASE, 21, 29) /* established */
FIELD(SHUB_LOCAL_INT_CONFIG, PID, 4, 16) /* established */
FIELD(SHUB_LOCAL_INT_CONFIG, AGENT, 3, 1) /* established */
FIELD(SHUB_LOCAL_INT_CONFIG, TYPE, 0, 3) /* established */

REG64(SHUB_LOCAL_INT_ENABLE, 0x10000500) /* established */
#define SHUB_LOCAL_INT_ENABLE_COUNT 6
#define SHUB_LOCAL_INT_ENABLE_STRIDE 0x100
#define SHUB_LOCAL_INT_ENABLE_RESET 0x0ull /* inferred */
FIELD(SHUB_LOCAL_INT_ENABLE, STOP_CLOCK, 15, 1) /* established */
FIELD(SHUB_LOCAL_INT_ENABLE, L1_NMI_INT, 14, 1) /* established */
FIELD(SHUB_LOCAL_INT_ENABLE, UART_INT, 13, 1) /* established */
FIELD(SHUB_LOCAL_INT_ENABLE, SYSTEM_SHUTDOWN_INT, 12, 1) /* established */
FIELD(SHUB_LOCAL_INT_ENABLE, XN_UCE_INT, 10, 1) /* established */
FIELD(SHUB_LOCAL_INT_ENABLE, MD_UCE_INT, 9, 1) /* established */
FIELD(SHUB_LOCAL_INT_ENABLE, PI_UCE_INT, 8, 1) /* established */
FIELD(SHUB_LOCAL_INT_ENABLE, XN_CE_INT, 7, 1) /* established */
FIELD(SHUB_LOCAL_INT_ENABLE, MD_CE_INT, 6, 1) /* established */
FIELD(SHUB_LOCAL_INT_ENABLE, PI_CE_INT, 5, 1) /* established */
FIELD(SHUB_LOCAL_INT_ENABLE, II_HW_INT, 4, 1) /* established */
FIELD(SHUB_LOCAL_INT_ENABLE, LB_HW_INT, 3, 1) /* established */
FIELD(SHUB_LOCAL_INT_ENABLE, XN_HW_INT, 2, 1) /* established */
FIELD(SHUB_LOCAL_INT_ENABLE, MD_HW_INT, 1, 1) /* established */
FIELD(SHUB_LOCAL_INT_ENABLE, PI_HW_INT, 0, 1) /* established */

REG64(SHUB_PROC_ERR_INT_CONFIG, 0x10000a80) /* established */
#define SHUB_PROC_ERR_INT_CONFIG_COUNT 4
#define SHUB_PROC_ERR_INT_CONFIG_STRIDE 0x80
#define SHUB_PROC_ERR_INT_CONFIG_RESET 0x0ull /* inferred */
FIELD(SHUB_PROC_ERR_INT_CONFIG, IDX, 52, 8) /* established */
FIELD(SHUB_PROC_ERR_INT_CONFIG, BASE, 21, 29) /* established */
FIELD(SHUB_PROC_ERR_INT_CONFIG, PID, 4, 16) /* established */
FIELD(SHUB_PROC_ERR_INT_CONFIG, AGT, 3, 1) /* established */
FIELD(SHUB_PROC_ERR_INT_CONFIG, TYPE, 0, 3) /* established */

REG64(SHUB_PROC_ADV_INT_CONFIG, 0x10000c80) /* established */
#define SHUB_PROC_ADV_INT_CONFIG_COUNT 4
#define SHUB_PROC_ADV_INT_CONFIG_STRIDE 0x80
#define SHUB_PROC_ADV_INT_CONFIG_RESET 0x0ull /* inferred */
FIELD(SHUB_PROC_ADV_INT_CONFIG, IDX, 52, 8) /* established */
FIELD(SHUB_PROC_ADV_INT_CONFIG, BASE, 21, 29) /* established */
FIELD(SHUB_PROC_ADV_INT_CONFIG, PID, 4, 16) /* established */
FIELD(SHUB_PROC_ADV_INT_CONFIG, AGT, 3, 1) /* established */
FIELD(SHUB_PROC_ADV_INT_CONFIG, TYPE, 0, 3) /* established */

REG64(SHUB_PROC_ERR_INT_ENABLE, 0x10000e80) /* established */
#define SHUB_PROC_ERR_INT_ENABLE_COUNT 4
#define SHUB_PROC_ERR_INT_ENABLE_STRIDE 0x80
#define SHUB_PROC_ERR_INT_ENABLE_RESET 0x0ull /* inferred */
FIELD(SHUB_PROC_ERR_INT_ENABLE, PROC0_ERR_ENABLE, 0, 1) /* established */

REG64(SHUB_PROC_ADV_INT_ENABLE, 0x10001080) /* established */
#define SHUB_PROC_ADV_INT_ENABLE_COUNT 4
#define SHUB_PROC_ADV_INT_ENABLE_STRIDE 0x80
#define SHUB_PROC_ADV_INT_ENABLE_RESET 0x0ull /* inferred */
FIELD(SHUB_PROC_ADV_INT_ENABLE, PROC0_ADV_ENABLE, 0, 1) /* established */

REG64(SHUB_PROFILE_INT_CONFIG, 0x10001280) /* established */
#define SHUB_PROFILE_INT_CONFIG_RESET 0x0ull /* inferred */
FIELD(SHUB_PROFILE_INT_CONFIG, IDX, 52, 8) /* established */
FIELD(SHUB_PROFILE_INT_CONFIG, BASE, 21, 29) /* established */
FIELD(SHUB_PROFILE_INT_CONFIG, PID, 4, 16) /* established */
FIELD(SHUB_PROFILE_INT_CONFIG, AGT, 3, 1) /* established */
FIELD(SHUB_PROFILE_INT_CONFIG, TYPE, 0, 3) /* established */

REG64(SHUB_PROFILE_INT_ENABLE, 0x10001300) /* established */
#define SHUB_PROFILE_INT_ENABLE_RESET 0x0ull /* inferred */
FIELD(SHUB_PROFILE_INT_ENABLE, PROFILE_ENABLE, 0, 1) /* established */

REG64(SHUB_RTC0_INT_CONFIG, 0x10001380) /* established */
#define SHUB_RTC0_INT_CONFIG_RESET 0x0ull /* inferred */
FIELD(SHUB_RTC0_INT_CONFIG, IDX, 52, 8) /* established */
FIELD(SHUB_RTC0_INT_CONFIG, BASE, 21, 29) /* established */
FIELD(SHUB_RTC0_INT_CONFIG, PID, 4, 16) /* established */
FIELD(SHUB_RTC0_INT_CONFIG, AGT, 3, 1) /* established */
FIELD(SHUB_RTC0_INT_CONFIG, TYPE, 0, 3) /* established */

REG64(SHUB_RTC0_INT_ENABLE, 0x10001400) /* established */
#define SHUB_RTC0_INT_ENABLE_RESET 0x0ull /* inferred */
FIELD(SHUB_RTC0_INT_ENABLE, RTC0_ENABLE, 0, 1) /* established */

REG64(SHUB_RTC_INT_CONFIG, 0x10001480) /* established */
#define SHUB_RTC_INT_CONFIG_COUNT 3
#define SHUB_RTC_INT_CONFIG_STRIDE 0x100
#define SHUB_RTC_INT_CONFIG_RESET 0x0ull /* inferred */
FIELD(SHUB_RTC_INT_CONFIG, IDX, 52, 8) /* established */
FIELD(SHUB_RTC_INT_CONFIG, BASE, 21, 29) /* established */
FIELD(SHUB_RTC_INT_CONFIG, PID, 4, 16) /* established */
FIELD(SHUB_RTC_INT_CONFIG, AGENT, 3, 1) /* established */
FIELD(SHUB_RTC_INT_CONFIG, TYPE, 0, 3) /* established */

REG64(SHUB_RTC_INT_ENABLE, 0x10001500) /* established */
#define SHUB_RTC_INT_ENABLE_COUNT 3
#define SHUB_RTC_INT_ENABLE_STRIDE 0x100
#define SHUB_RTC_INT_ENABLE_RESET 0x0ull /* inferred */
FIELD(SHUB_RTC_INT_ENABLE, ENABLE, 0, 1) /* established */

REG64(SHUB_EVENT_OCCURRED, 0x10010000) /* established */
FIELD(SHUB_EVENT_OCCURRED, II_INT1, 30, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, II_INT0, 29, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, IPI_INT, 28, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, PROFILE_INT, 27, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, RTC3_INT, 26, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, RTC2_INT, 25, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, RTC1_INT, 24, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, RTC0_INT, 23, 1) /* inferred */
FIELD(SHUB_EVENT_OCCURRED, STOP_CLOCK, 22, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, BIT21, 21, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, UART_INT, 20, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, SYSTEM_SHUTDOWN_INT, 19, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, PROC3_ERR_INT, 18, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, PROC2_ERR_INT, 17, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, PROC1_ERR_INT, 16, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, PROC0_ERR_INT, 15, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, PROC3_ADV_INT, 14, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, PROC2_ADV_INT, 13, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, PROC1_ADV_INT, 12, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, PROC0_ADV_INT, 11, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, XN_UCE_INT, 10, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, MD_UCE_INT, 9, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, BIT8, 8, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, XN_CE_INT, 7, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, MD_CE_INT, 6, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, BIT5, 5, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, II_HW_INT, 4, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, BIT3, 3, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, XN_HW_INT, 2, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, MD_HW_INT, 1, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED, PI_HW_INT, 0, 1) /* established */

REG64(SHUB_EVENT_OCCURRED_ALIAS, 0x10010008) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, II_INT1, 30, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, II_INT0, 29, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, IPI_INT, 28, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, PROFILE_INT, 27, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, RTC3_INT, 26, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, RTC2_INT, 25, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, RTC1_INT, 24, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, RTC0_INT, 23, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, STOP_CLOCK, 22, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, L1_NMI_INT, 21, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, UART_INT, 20, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, SYSTEM_SHUTDOWN_INT, 19, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, PROC3_ERR_INT, 18, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, PROC2_ERR_INT, 17, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, PROC1_ERR_INT, 16, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, PROC0_ERR_INT, 15, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, PROC3_ADV_INT, 14, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, PROC2_ADV_INT, 13, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, PROC1_ADV_INT, 12, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, PROC0_ADV_INT, 11, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, XN_UCE_INT, 10, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, MD_UCE_INT, 9, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, PI_UCE_INT, 8, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, XN_CE_INT, 7, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, MD_CE_INT, 6, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, PI_CE_INT, 5, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, II_HW_INT, 4, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, LB_HW_INT, 3, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, XN_HW_INT, 2, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, MD_HW_INT, 1, 1) /* established */
FIELD(SHUB_EVENT_OCCURRED_ALIAS, PI_HW_INT, 0, 1) /* established */

REG64(SHUB_EVENT_OVERFLOW, 0x10010080) /* inferred */
#define SHUB_EVENT_OVERFLOW_RESET 0x0ull /* inferred */
FIELD(SHUB_EVENT_OVERFLOW, PROFILE_INT, 27, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, RTC3_INT, 26, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, RTC2_INT, 25, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, RTC1_INT, 24, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, RTC0_INT, 23, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, STOP_CLOCK, 22, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, L1_NMI_INT, 21, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, UART_INT, 20, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, SYSTEM_SHUTDOWN_INT, 19, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, PROC3_ERR_INT, 18, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, PROC2_ERR_INT, 17, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, PROC1_ERR_INT, 16, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, PROC0_ERR_INT, 15, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, PROC3_ADV_INT, 14, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, PROC2_ADV_INT, 13, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, PROC1_ADV_INT, 12, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, PROC0_ADV_INT, 11, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, XN_UCE_INT, 10, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, MD_UCE_INT, 9, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, PI_UCE_INT, 8, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, XN_CE_INT, 7, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, MD_CE_INT, 6, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, PI_CE_INT, 5, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, II_HW_INT, 4, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, LB_HW_INT, 3, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, XN_HW_INT, 2, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, MD_HW_INT, 1, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW, PI_HW_INT, 0, 1) /* established */

REG64(SHUB_EVENT_OVERFLOW_ALIAS, 0x10010088) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, PROFILE_INT, 27, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, RTC3_INT, 26, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, RTC2_INT, 25, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, RTC1_INT, 24, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, RTC0_INT, 23, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, STOP_CLOCK, 22, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, L1_NMI_INT, 21, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, UART_INT, 20, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, SYSTEM_SHUTDOWN_INT, 19, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, PROC3_ERR_INT, 18, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, PROC2_ERR_INT, 17, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, PROC1_ERR_INT, 16, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, PROC0_ERR_INT, 15, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, PROC3_ADV_INT, 14, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, PROC2_ADV_INT, 13, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, PROC1_ADV_INT, 12, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, PROC0_ADV_INT, 11, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, XN_UCE_INT, 10, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, MD_UCE_INT, 9, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, PI_UCE_INT, 8, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, XN_CE_INT, 7, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, MD_CE_INT, 6, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, PI_CE_INT, 5, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, II_HW_INT, 4, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, LB_HW_INT, 3, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, XN_HW_INT, 2, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, MD_HW_INT, 1, 1) /* established */
FIELD(SHUB_EVENT_OVERFLOW_ALIAS, PI_HW_INT, 0, 1) /* established */

REG64(SHUB_LB_REG_1002_0000, 0x10020000) /* established */
#define SHUB_LB_REG_1002_0000_RESET 0x40404040ull /* inferred */
FIELD(SHUB_LB_REG_1002_0000, UART_ENABLE, 24, 8) /* established */
FIELD(SHUB_LB_REG_1002_0000, UART_SETUP_HOLD, 16, 8) /* established */
FIELD(SHUB_LB_REG_1002_0000, FPROM_ENABLE, 8, 8) /* established */
FIELD(SHUB_LB_REG_1002_0000, FPROM_SETUP_HOLD, 0, 8) /* established */

REG64(SHUB_LB_SLICE_REC, 0x10030000) /* established */
#define SHUB_LB_SLICE_REC_COUNT 4
#define SHUB_LB_SLICE_REC_STRIDE 0x80
#define SHUB_LB_SLICE_REC_RESET 0x0ull /* inferred */
FIELD(SHUB_LB_SLICE_REC, DATA, 0, 8) /* established */

REG64(SHUB_LB_LIQ_CTL, 0x10040000) /* established */
#define SHUB_LB_LIQ_CTL_RESET 0x0ull /* inferred */
FIELD(SHUB_LB_LIQ_CTL, FORCE_LINVV_CREDIT, 18, 1) /* established */
FIELD(SHUB_LB_LIQ_CTL, FORCE_RP_CREDIT, 17, 1) /* established */
FIELD(SHUB_LB_LIQ_CTL, FORCE_RQ_CREDIT, 16, 1) /* established */
FIELD(SHUB_LB_LIQ_CTL, LIQ_RPL_CTL, 8, 4) /* established */
FIELD(SHUB_LB_LIQ_CTL, LIQ_REQ_CTL, 0, 5) /* established */

REG64(SHUB_LB_MAX_REP_CREDIT_CNT, 0x10040100) /* established */
#define SHUB_LB_MAX_REP_CREDIT_CNT_RESET 0x1full /* inferred */
FIELD(SHUB_LB_MAX_REP_CREDIT_CNT, MAX_CNT, 0, 5) /* established */

REG64(SHUB_LB_MAX_REQ_CREDIT_CNT, 0x10040180) /* established */
#define SHUB_LB_MAX_REQ_CREDIT_CNT_RESET 0x1full /* inferred */
FIELD(SHUB_LB_MAX_REQ_CREDIT_CNT, MAX_CNT, 0, 5) /* established */

REG64(SHUB_CONVEYOR_BELT_TIME_OUT, 0x10040300) /* established */
#define SHUB_CONVEYOR_BELT_TIME_OUT_RESET 0x0ull /* inferred */
FIELD(SHUB_CONVEYOR_BELT_TIME_OUT, VALUE, 0, 12) /* established */

REG64(SHUB_LB_ERROR_DETAIL, 0x10050200) /* established */
#define SHUB_LB_ERROR_DETAIL_COUNT 5
#define SHUB_LB_ERROR_DETAIL_STRIDE 0x80
#define SHUB_LB_ERROR_DETAIL_RESET 0x0ull /* inferred */

REG64(SHUB_LB_ERROR_SUMMARY, 0x10050580) /* established */
#define SHUB_LB_ERROR_SUMMARY_RESET 0x0ull /* inferred */
FIELD(SHUB_LB_ERROR_SUMMARY, RP_CREDIT_OVERFLOW, 22, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, RQ_CREDIT_OVERFLOW, 21, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, UNEXP_VALID, 20, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, RP_FIFO_ERROR, 19, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, RQ_FIFO_ERROR, 18, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, GCLK_DROP, 17, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, VECTOR_RP_ROUTE_ERROR, 16, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, VECTOR_RQ_ROUTE_ERROR, 15, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, PIO_CB_ERR, 14, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, JUNK_BUS_ERR, 13, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, PTC_1_TIMEOUT, 12, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, UNEXPECTED_LINV, 11, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, LINVV_OVERFLOW, 10, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, RQ_TIME_OUT, 9, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, RQ_BAD_ADDR, 8, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, RP_BAD_DATA, 7, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, RQ_BAD_DATA, 6, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, RP_LONG, 5, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, RQ_LONG, 4, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, RP_SHORT, 3, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, RQ_SHORT, 2, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, RP_BAD_CMD, 1, 1) /* established */
FIELD(SHUB_LB_ERROR_SUMMARY, RQ_BAD_CMD, 0, 1) /* established */

REG64(SHUB_LB_REG_1005_0608, 0x10050608) /* inferred */

REG64(SHUB_CPU_PERM, 0x10060000) /* established */
#define SHUB_CPU_PERM_RESET 0xffffffffffffffffull /* inferred */
FIELD(SHUB_CPU_PERM, ACCESS_BITS, 0, 64) /* established */

REG64(SHUB_EXT_IO_PERM, 0x10060100) /* established */
#define SHUB_EXT_IO_PERM_RESET 0x0ull /* inferred */
FIELD(SHUB_EXT_IO_PERM, ACCESS_BITS, 0, 64) /* established */

REG64(SHUB_EXT_IOI_ACCESS, 0x10060180) /* established */
#define SHUB_EXT_IOI_ACCESS_RESET 0xffffffffffffffffull /* inferred */
FIELD(SHUB_EXT_IOI_ACCESS, ACCESS_BITS, 0, 64) /* established */

REG64(SHUB_RTC_CTL, 0x10060280) /* established */
#define SHUB_RTC_CTL_RESET 0x100000000ull /* inferred */
FIELD(SHUB_RTC_CTL, MODE, 32, 2) /* inferred */
FIELD(SHUB_RTC_CTL, TOGGLE_BIT, 28, 1) /* inferred */
FIELD(SHUB_RTC_CTL, COUNTER, 16, 10) /* inferred */
FIELD(SHUB_RTC_CTL, PERIOD, 4, 10) /* inferred */
FIELD(SHUB_RTC_CTL, RUN, 0, 1) /* inferred */

REG64(SHUB_IO_PERM, 0x10060380) /* established */
#define SHUB_IO_PERM_RESET 0x0ull /* inferred */
FIELD(SHUB_IO_PERM, ACCESS_BITS, 0, 64) /* established */

REG64(SHUB_IOI_ACCESS, 0x10060400) /* established */
#define SHUB_IOI_ACCESS_RESET 0xffffffffffffffffull /* inferred */
FIELD(SHUB_IOI_ACCESS, ACCESS_BITS, 0, 64) /* established */

REG64(SHUB_IPI_ACCESS, 0x10060480) /* established */
FIELD(SHUB_IPI_ACCESS, ACCESS_BITS, 0, 64) /* established */

REG64(SHUB_MD_CLK_SEL, 0x10060500) /* inferred */
#define SHUB_MD_CLK_SEL_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_CLK_SEL, GTL_CONFIG_RE, 55, 1) /* established */
FIELD(SHUB_MD_CLK_SEL, FSB_CONFIG_AUX, 53, 2) /* established */
FIELD(SHUB_MD_CLK_SEL, FSB_CONFIG_ENABLE_BIST, 52, 1) /* established */
FIELD(SHUB_MD_CLK_SEL, FSB_CONFIG_OUTPUT_TRISTATE, 48, 4) /* established */
FIELD(SHUB_MD_CLK_SEL, FSB_CONFIG_CLOCK_RATIO, 43, 5) /* established */
FIELD(SHUB_MD_CLK_SEL, FSB_CONFIG_ENABLE_BUS_PARKING, 42, 1) /* established */
FIELD(SHUB_MD_CLK_SEL, FSB_CONFIG_SAMPLE_BINIT, 41, 1) /* established */
FIELD(SHUB_MD_CLK_SEL, FSB_CONFIG_IOQ_DEPTH, 40, 1) /* established */
FIELD(SHUB_MD_CLK_SEL, JTAG_MCI_OVERRIDE, 39, 1) /* established */
FIELD(SHUB_MD_CLK_SEL, JTAG_MCI_TARGET, 25, 14) /* established */
FIELD(SHUB_MD_CLK_SEL, JTAG_MCI_RESET_DELAY, 21, 4) /* established */
FIELD(SHUB_MD_CLK_SEL, WRT90_OVERRIDE, 20, 1) /* established */
FIELD(SHUB_MD_CLK_SEL, WRT90_OVERRIDER, 19, 1) /* established */
FIELD(SHUB_MD_CLK_SEL, WRT90_TARGET, 5, 14) /* established */
FIELD(SHUB_MD_CLK_SEL, II_CLK_SEL, 3, 2) /* established */
FIELD(SHUB_MD_CLK_SEL, NI_CLK_SEL, 2, 1) /* established */
FIELD(SHUB_MD_CLK_SEL, SEL, 0, 2) /* inferred */

REG64(SHUB_SHUB_ID, 0x10060580) /* established */
#define SHUB_SHUB_ID_RESET 0x10300000000000ull /* inferred */
FIELD(SHUB_SHUB_ID, NI_PORT, 56, 1) /* established */
FIELD(SHUB_SHUB_ID, NODES_PER_BIT, 48, 5) /* established */
FIELD(SHUB_SHUB_ID, SIZE_CODE, 44, 2) /* inferred */
FIELD(SHUB_SHUB_ID, NASID, 32, 11) /* inferred */
FIELD(SHUB_SHUB_ID, REVISION, 28, 4) /* established */
FIELD(SHUB_SHUB_ID, PART_NUMBER, 12, 16) /* established */
FIELD(SHUB_SHUB_ID, MANUFACTURER, 1, 11) /* established */
FIELD(SHUB_SHUB_ID, FORCE1, 0, 1) /* established */

REG64(SHUB_SHUBS_PRESENT, 0x10060600) /* established */
#define SHUB_SHUBS_PRESENT_COUNT 4
#define SHUB_SHUBS_PRESENT_STRIDE 0x80
#define SHUB_SHUBS_PRESENT_RESET 0xffffffffffffffffull /* inferred */
FIELD(SHUB_SHUBS_PRESENT, PRESENT, 0, 64) /* established */

REG64(SHUB_VEC_DATA, 0x10066000) /* established */
#define SHUB_VEC_DATA_RESET 0x0ull /* inferred */
FIELD(SHUB_VEC_DATA, DATA, 0, 64) /* established */

REG64(SHUB_VEC_PARMS, 0x10066080) /* established */
#define SHUB_VEC_PARMS_RESET 0x0ull /* inferred */
FIELD(SHUB_VEC_PARMS, BUSY, 63, 1) /* established */
FIELD(SHUB_VEC_PARMS, START, 62, 1) /* established */
FIELD(SHUB_VEC_PARMS, PIO_ID, 35, 11) /* established */
FIELD(SHUB_VEC_PARMS, ADDRESS, 3, 32) /* established */
FIELD(SHUB_VEC_PARMS, NI_PORT, 1, 1) /* established */
FIELD(SHUB_VEC_PARMS, TYPE, 0, 1) /* established */

REG64(SHUB_VEC_ROUTE, 0x10066100) /* established */
#define SHUB_VEC_ROUTE_RESET 0x0ull /* inferred */
FIELD(SHUB_VEC_ROUTE, ROUTE, 0, 64) /* established */

REG64(SHUB_VEC_RDDATA, 0x10074000) /* established */
#define SHUB_VEC_RDDATA_RESET 0x0ull /* inferred */
FIELD(SHUB_VEC_RDDATA, DATA, 0, 64) /* established */

REG64(SHUB_VEC_STATUS, 0x10074100) /* established */
#define SHUB_VEC_STATUS_RESET 0x0ull /* inferred */
FIELD(SHUB_VEC_STATUS, STATUS_VALID, 63, 1) /* established */
FIELD(SHUB_VEC_STATUS, OVERRUN, 62, 1) /* established */
FIELD(SHUB_VEC_STATUS, SOURCE, 46, 14) /* established */
FIELD(SHUB_VEC_STATUS, PIO_ID, 35, 11) /* established */
FIELD(SHUB_VEC_STATUS, ADDRESS, 3, 32) /* established */
FIELD(SHUB_VEC_STATUS, TYPE, 0, 3) /* established */

REG64(SHUB_PTC, 0x101a0000) /* established */
#define SHUB_PTC_COUNT 2
#define SHUB_PTC_STRIDE 0x80
FIELD(SHUB_PTC, START, 63, 1) /* established */
FIELD(SHUB_PTC, RID, 8, 24) /* established */
FIELD(SHUB_PTC, PS, 2, 6) /* inferred */
FIELD(SHUB_PTC, TYPE_BIT, 0, 1) /* inferred */

REG64(SHUB_PTC_PARMS, 0x101a0100) /* inferred */
#define SHUB_PTC_PARMS_RESET 0x7ffffffffull /* inferred */
FIELD(SHUB_PTC_PARMS, PTC_TO_VAL, 24, 12) /* inferred */
FIELD(SHUB_PTC_PARMS, PTC_TO_WRAP, 0, 24) /* inferred */

REG64(SHUB_INT_CMPA, 0x101b0000) /* established */
#define SHUB_INT_CMPA_RESET 0x0ull /* inferred */
FIELD(SHUB_INT_CMPA, REAL_TIME_CMPA, 0, 55) /* established */

REG64(SHUB_INT_CMP, 0x101b0080) /* established */
#define SHUB_INT_CMP_COUNT 3
#define SHUB_INT_CMP_STRIDE 0x80
#define SHUB_INT_CMP_RESET 0x0ull /* inferred */
FIELD(SHUB_INT_CMP, COMPARE, 0, 55) /* established */

REG64(SHUB_RTC, 0x101c0000) /* established */
FIELD(SHUB_RTC, COUNTER, 0, 55) /* established */

REG64(SHUB_SCRATCH1, 0x101d0080) /* established */
#define SHUB_SCRATCH1_RESET 0x0ull /* inferred */
FIELD(SHUB_SCRATCH1, BIT57, 57, 1) /* inferred */
FIELD(SHUB_SCRATCH1, BIT56, 56, 1) /* inferred */
FIELD(SHUB_SCRATCH1, PORT_PROBE, 54, 2) /* inferred */
FIELD(SHUB_SCRATCH1, BIT41, 41, 1) /* inferred */
FIELD(SHUB_SCRATCH1, BIT40, 40, 1) /* inferred */
FIELD(SHUB_SCRATCH1, NODE_CLAIMED, 39, 1) /* inferred */

REG64(SHUB_SCRATCH1_ALIAS, 0x101d0088) /* established */
FIELD(SHUB_SCRATCH1_ALIAS, SCRATCH1, 0, 64) /* established */

REG64(SHUB_LB_L1_STATE, 0x101d0100) /* established */
#define SHUB_LB_L1_STATE_RESET 0x0ull /* inferred */
FIELD(SHUB_LB_L1_STATE, LINK, 39, 3) /* inferred */

REG64(SHUB_LB_LOCK2, 0x101d0180) /* inferred */
#define SHUB_LB_LOCK2_RESET 0x0ull /* inferred */
FIELD(SHUB_LB_LOCK2, SCRATCH3, 0, 1) /* established */

REG64(SHUB_LB_LOCK2_STATUS, 0x101d0188) /* inferred */
FIELD(SHUB_LB_LOCK2_STATUS, SCRATCH3, 0, 1) /* established */

REG64(SHUB_LB_LOCK, 0x101d0200) /* inferred */
#define SHUB_LB_LOCK_RESET 0x0ull /* inferred */
FIELD(SHUB_LB_LOCK, SCRATCH4, 0, 1) /* established */

REG64(SHUB_LB_LOCK_STATUS, 0x101d0208) /* inferred */
FIELD(SHUB_LB_LOCK_STATUS, SCRATCH4, 0, 1) /* established */

REG64(SHUB_CRB_MESSAGE_CONTROL, 0x20000000) /* established */
#define SHUB_CRB_MESSAGE_CONTROL_RESET 0x6ull /* inferred */
FIELD(SHUB_CRB_MESSAGE_CONTROL, IVACK_THROTTLE_CONTROL, 48, 16) /* established */
FIELD(SHUB_CRB_MESSAGE_CONTROL, IVACK_STALL_COUNT, 32, 16) /* established */
FIELD(SHUB_CRB_MESSAGE_CONTROL, FUN, 16, 8) /* established */
FIELD(SHUB_CRB_MESSAGE_CONTROL, REVISION, 13, 3) /* established */
/* established */
FIELD(SHUB_CRB_MESSAGE_CONTROL, ENABLE_PIPE_SNOOP_ERRORS, 12, 1)
/* established */
FIELD(SHUB_CRB_MESSAGE_CONTROL, ENABLE_IVACK_CONSOLIDATION, 11, 1)
FIELD(SHUB_CRB_MESSAGE_CONTROL, SUPPRESS_BOGUS_WRITES, 10, 1) /* established */
/* established */
FIELD(SHUB_CRB_MESSAGE_CONTROL, WRB_ATTRIBUTE_MISMATCH_XB_ENABLE, 9, 1)
/* established */
FIELD(SHUB_CRB_MESSAGE_CONTROL, RRB_ATTRIBUTE_MISMATCH_XB_ENABLE, 8, 1)
/* established */
FIELD(SHUB_CRB_MESSAGE_CONTROL, IRB_ATTRIBUTE_MISMATCH_FSB_ENABLE, 7, 1)
/* established */
FIELD(SHUB_CRB_MESSAGE_CONTROL, WRB_ATTRIBUTE_MISMATCH_FSB_ENABLE, 6, 1)
/* established */
FIELD(SHUB_CRB_MESSAGE_CONTROL, RRB_ATTRIBUTE_MISMATCH_FSB_ENABLE, 5, 1)
FIELD(SHUB_CRB_MESSAGE_CONTROL, MESSAGE_COLOR_ENABLE, 4, 1) /* established */
FIELD(SHUB_CRB_MESSAGE_CONTROL, MESSAGE_COLOR, 3, 1) /* established */
/* established */
FIELD(SHUB_CRB_MESSAGE_CONTROL, REMOTE_SPECULATIVE_MESSAGE_ENABLE, 2, 1)
/* established */
FIELD(SHUB_CRB_MESSAGE_CONTROL, LOCAL_SPECULATIVE_MESSAGE_ENABLE, 1, 1)
FIELD(SHUB_CRB_MESSAGE_CONTROL, SYSTEM_COHERENCE_ENABLE, 0, 1) /* established */

REG64(SHUB_CRB_NACK_LIMIT, 0x20000080) /* established */
#define SHUB_CRB_NACK_LIMIT_RESET 0x0ull /* inferred */
FIELD(SHUB_CRB_NACK_LIMIT, ENABLE, 63, 1) /* established */
FIELD(SHUB_CRB_NACK_LIMIT, PRI_FREQ, 12, 4) /* established */
FIELD(SHUB_CRB_NACK_LIMIT, LIMIT, 0, 12) /* established */

REG64(SHUB_CRB_TIMEOUT_PRESCALE, 0x20000100) /* established */
#define SHUB_CRB_TIMEOUT_PRESCALE_RESET 0x0ull /* inferred */
FIELD(SHUB_CRB_TIMEOUT_PRESCALE, SCALING_FACTOR, 0, 32) /* established */

REG64(SHUB_CRB_TIMEOUT_SKID, 0x20000180) /* established */
#define SHUB_CRB_TIMEOUT_SKID_RESET 0x7ull /* inferred */
FIELD(SHUB_CRB_TIMEOUT_SKID, RESET_SKID_COUNT, 63, 1) /* established */
FIELD(SHUB_CRB_TIMEOUT_SKID, INCREMENT_ICC, 62, 1) /* established */
FIELD(SHUB_CRB_TIMEOUT_SKID, PRB_TIMEOUT_ENABLE, 11, 1) /* established */
FIELD(SHUB_CRB_TIMEOUT_SKID, IRB_TIMEOUT_ENABLE, 10, 1) /* established */
FIELD(SHUB_CRB_TIMEOUT_SKID, WRB_TIMEOUT_ENABLE, 9, 1) /* established */
FIELD(SHUB_CRB_TIMEOUT_SKID, RRB_TIMEOUT_ENABLE, 8, 1) /* established */
FIELD(SHUB_CRB_TIMEOUT_SKID, SKID, 0, 6) /* established */

REG64(SHUB_PI_REG_2001_0100, 0x20010100) /* established */
#define SHUB_PI_REG_2001_0100_RESET 0x0ull /* inferred */
FIELD(SHUB_PI_REG_2001_0100, BINIT_EVENT_ENABLES, 32, 14) /* established */
FIELD(SHUB_PI_REG_2001_0100, BIT24, 24, 1) /* established */
FIELD(SHUB_PI_REG_2001_0100, TDOT, 23, 1) /* established */
/* established */
FIELD(SHUB_PI_REG_2001_0100, ENABLE_SPLIT_FIRMWARE_REMAP, 18, 1)
FIELD(SHUB_PI_REG_2001_0100, BIT17, 17, 1) /* established */
FIELD(SHUB_PI_REG_2001_0100, IO_TRANS_RSP, 16, 1) /* established */
FIELD(SHUB_PI_REG_2001_0100, INTA_RSP_DATA, 8, 8) /* established */
FIELD(SHUB_PI_REG_2001_0100, SHORT_HANG_EN, 7, 1) /* established */
FIELD(SHUB_PI_REG_2001_0100, BNR_THROTTLING_EN, 6, 1) /* established */
FIELD(SHUB_PI_REG_2001_0100, BINIT_ASSERT_EN, 5, 1) /* established */
FIELD(SHUB_PI_REG_2001_0100, BERR_SAMPLING_EN, 4, 1) /* established */
FIELD(SHUB_PI_REG_2001_0100, BIT3, 3, 1) /* established */
FIELD(SHUB_PI_REG_2001_0100, RCNT_SCNT_EN, 0, 1) /* established */

REG64(SHUB_FSB_VGA_REMAP, 0x20010180) /* established */
#define SHUB_FSB_VGA_REMAP_RESET 0x0ull /* inferred */
FIELD(SHUB_FSB_VGA_REMAP, VGA_REMAPPING_ENABLED, 62, 1) /* established */
FIELD(SHUB_FSB_VGA_REMAP, FIRMWARE_REMAP_OFFSET, 49, 12) /* established */
FIELD(SHUB_FSB_VGA_REMAP, NID, 38, 11) /* established */
FIELD(SHUB_FSB_VGA_REMAP, ASID, 36, 2) /* established */
FIELD(SHUB_FSB_VGA_REMAP, OFFSET, 17, 19) /* established */

REG64(SHUB_PI_SLICE_PRESENT, 0x20020080) /* established */
FIELD(SHUB_PI_SLICE_PRESENT, PRESENT2, 4, 2) /* inferred */
FIELD(SHUB_PI_SLICE_PRESENT, CPUS_READY, 2, 1) /* established */
FIELD(SHUB_PI_SLICE_PRESENT, PRESENT, 0, 2) /* inferred */

REG64(SHUB_PI_AFI_ERROR_MASK, 0x20050080) /* established */
#define SHUB_PI_AFI_ERROR_MASK_RESET 0x7ffe00000ull /* inferred */
FIELD(SHUB_PI_AFI_ERROR_MASK, MSG_LEN, 34, 1) /* established */
FIELD(SHUB_PI_AFI_ERROR_MASK, FSB_TBL_MISS, 33, 1) /* established */
FIELD(SHUB_PI_AFI_ERROR_MASK, BAD_SNOOP, 32, 1) /* established */
FIELD(SHUB_PI_AFI_ERROR_MASK, LIVELOCK, 31, 1) /* established */
FIELD(SHUB_PI_AFI_ERROR_MASK, SHUB_FSB_CE, 30, 1) /* established */
FIELD(SHUB_PI_AFI_ERROR_MASK, SHUB_FSB_UCE, 29, 1) /* established */
FIELD(SHUB_PI_AFI_ERROR_MASK, SHUB_FSB_DQE, 28, 1) /* established */
FIELD(SHUB_PI_AFI_ERROR_MASK, ADDR_PARITY, 27, 1) /* established */
FIELD(SHUB_PI_AFI_ERROR_MASK, REQ_PARITY, 26, 1) /* established */
FIELD(SHUB_PI_AFI_ERROR_MASK, ADDR_ACCESS, 25, 1) /* established */
FIELD(SHUB_PI_AFI_ERROR_MASK, REQ_FORMAT, 24, 1) /* established */
FIELD(SHUB_PI_AFI_ERROR_MASK, IOQ_OVERRUN, 23, 1) /* established */
FIELD(SHUB_PI_AFI_ERROR_MASK, RSP_PARITY, 22, 1) /* established */
FIELD(SHUB_PI_AFI_ERROR_MASK, HUNG_BUS, 21, 1) /* established */
FIELD(SHUB_PI_AFI_ERROR_MASK, FSB_SHUB_CE, 8, 1) /* established */

REG64(SHUB_PI_CAM_CONTROL, 0x20050300) /* established */
FIELD(SHUB_PI_CAM_CONTROL, START, 63, 1) /* established */
FIELD(SHUB_PI_CAM_CONTROL, RRB_RD_XFER_CLEAR, 9, 1) /* established */
FIELD(SHUB_PI_CAM_CONTROL, CAM_WRITE, 8, 1) /* established */
FIELD(SHUB_PI_CAM_CONTROL, CAM_INDX, 0, 7) /* established */

REG64(SHUB_PI_CRBP_ERROR_MASK, 0x20050500) /* established */
#define SHUB_PI_CRBP_ERROR_MASK_RESET 0x1fffffull /* inferred */
FIELD(SHUB_PI_CRBP_ERROR_MASK, XN_RP_CRD_OFLOW, 20, 1) /* established */
FIELD(SHUB_PI_CRBP_ERROR_MASK, XN_RQ_CRD_OFLOW, 19, 1) /* established */
FIELD(SHUB_PI_CRBP_ERROR_MASK, MD_RP_CRD_OFLOW, 18, 1) /* established */
FIELD(SHUB_PI_CRBP_ERROR_MASK, MD_RQ_CRD_OFLOW, 17, 1) /* established */
FIELD(SHUB_PI_CRBP_ERROR_MASK, GFX_INT_1, 16, 1) /* established */
FIELD(SHUB_PI_CRBP_ERROR_MASK, GFX_INT_0, 15, 1) /* established */
FIELD(SHUB_PI_CRBP_ERROR_MASK, NACK_OFLOW, 14, 1) /* established */
FIELD(SHUB_PI_CRBP_ERROR_MASK, XN_RP_Q_OFLOW, 13, 1) /* established */
FIELD(SHUB_PI_CRBP_ERROR_MASK, XN_RQ_Q_OFLOW, 12, 1) /* established */
FIELD(SHUB_PI_CRBP_ERROR_MASK, MD_RP_Q_OFLOW, 11, 1) /* established */
FIELD(SHUB_PI_CRBP_ERROR_MASK, MD_RQ_Q_OFLOW, 10, 1) /* established */
FIELD(SHUB_PI_CRBP_ERROR_MASK, MSG_COLOR_ERR, 9, 1) /* established */
FIELD(SHUB_PI_CRBP_ERROR_MASK, FSB_SHUB_CE, 8, 1) /* established */
FIELD(SHUB_PI_CRBP_ERROR_MASK, FSB_SHUB_UCE, 7, 1) /* established */
FIELD(SHUB_PI_CRBP_ERROR_MASK, PIO_TO_ERR, 6, 1) /* established */
FIELD(SHUB_PI_CRBP_ERROR_MASK, MEM_TO_ERR, 5, 1) /* established */
FIELD(SHUB_PI_CRBP_ERROR_MASK, PIO_RP_ERR, 4, 1) /* established */
FIELD(SHUB_PI_CRBP_ERROR_MASK, MEM_RP_ERR, 3, 1) /* established */
FIELD(SHUB_PI_CRBP_ERROR_MASK, XB_PROTO_ERR, 2, 1) /* established */
FIELD(SHUB_PI_CRBP_ERROR_MASK, GFX_RP_ERR, 1, 1) /* established */
FIELD(SHUB_PI_CRBP_ERROR_MASK, FSB_PROTO_ERR, 0, 1) /* established */

REG64(SHUB_PI_ERROR_MASK, 0x20050a80) /* established */
#define SHUB_PI_ERROR_MASK_RESET 0x7ffffffffull /* inferred */
FIELD(SHUB_PI_ERROR_MASK, MSG_LENGTH, 34, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, FSB_TBL_MISS, 33, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, BAD_SNOOP, 32, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, LIVELOCK, 31, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, SHUB_FSB_CE, 30, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, SHUB_FSB_UCE, 29, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, SHUB_FSB_DQE, 28, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, ADDR_PARITY, 27, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, REQ_PARITY, 26, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, ADDR_ACCESS, 25, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, REQ_FORMAT, 24, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, IOQ_OVERRUN, 23, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, RSP_PARITY, 22, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, HUNG_BUS, 21, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, XN_RP_CRD_OFLOW, 20, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, XN_RQ_CRD_OFLOW, 19, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, MD_RP_CRD_OFLOW, 18, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, MD_RQ_CRD_OFLOW, 17, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, GFX_INT_1, 16, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, GFX_INT_0, 15, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, NACK_OFLOW, 14, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, XN_RP_Q_OFLOW, 13, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, XN_RQ_Q_OFLOW, 12, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, MD_RP_Q_OFLOW, 11, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, MD_RQ_Q_OFLOW, 10, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, MSG_COLOR_ERR, 9, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, FSB_SHUB_CE, 8, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, FSB_SHUB_UCE, 7, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, PIO_TO_ERR, 6, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, MEM_TO_ERR, 5, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, PIO_RP_ERR, 4, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, MEM_RP_ERR, 3, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, XB_PROTO_ERR, 2, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, GFX_RP_ERR, 1, 1) /* established */
FIELD(SHUB_PI_ERROR_MASK, FSB_PROTO_ERR, 0, 1) /* established */

REG64(SHUB_PI_AFI_FIRST_ERROR, 0x20060080) /* inferred */
#define SHUB_PI_AFI_FIRST_ERROR_RESET 0x0ull /* inferred */
FIELD(SHUB_PI_AFI_FIRST_ERROR, MSG_LEN, 34, 1) /* established */
FIELD(SHUB_PI_AFI_FIRST_ERROR, FSB_TBL_MISS, 33, 1) /* established */
FIELD(SHUB_PI_AFI_FIRST_ERROR, BAD_SNOOP, 32, 1) /* established */
FIELD(SHUB_PI_AFI_FIRST_ERROR, LIVELOCK, 31, 1) /* established */
FIELD(SHUB_PI_AFI_FIRST_ERROR, SHUB_FSB_CE, 30, 1) /* established */
FIELD(SHUB_PI_AFI_FIRST_ERROR, SHUB_FSB_UCE, 29, 1) /* established */
FIELD(SHUB_PI_AFI_FIRST_ERROR, SHUB_FSB_DQE, 28, 1) /* established */
FIELD(SHUB_PI_AFI_FIRST_ERROR, ADDR_PARITY, 27, 1) /* established */
FIELD(SHUB_PI_AFI_FIRST_ERROR, REQ_PARITY, 26, 1) /* established */
FIELD(SHUB_PI_AFI_FIRST_ERROR, ADDR_ACCESS, 25, 1) /* established */
FIELD(SHUB_PI_AFI_FIRST_ERROR, REQ_FORMAT, 24, 1) /* established */
FIELD(SHUB_PI_AFI_FIRST_ERROR, IOQ_OVERRUN, 23, 1) /* established */
FIELD(SHUB_PI_AFI_FIRST_ERROR, RSP_PARITY, 22, 1) /* established */
FIELD(SHUB_PI_AFI_FIRST_ERROR, HUNG_BUS, 21, 1) /* established */
FIELD(SHUB_PI_AFI_FIRST_ERROR, FSB_SHUB_CE, 8, 1) /* established */
FIELD(SHUB_PI_AFI_FIRST_ERROR, FSB_SHUB_UCE, 7, 1) /* established */

REG64(SHUB_PI_REG_2006_0100, 0x20060100) /* inferred */
#define SHUB_PI_REG_2006_0100_RESET 0x0ull /* inferred */
FIELD(SHUB_PI_REG_2006_0100, CAM_ADDR_VAL, 63, 1) /* established */
FIELD(SHUB_PI_REG_2006_0100, CAM_ADDR, 0, 48) /* established */

REG64(SHUB_PI_REG_2006_0180, 0x20060180) /* inferred */
#define SHUB_PI_REG_2006_0180_RESET 0x0ull /* inferred */
FIELD(SHUB_PI_REG_2006_0180, CAM_LPRA, 0, 64) /* established */

REG64(SHUB_PI_REG_2006_0200, 0x20060200) /* inferred */
#define SHUB_PI_REG_2006_0200_RESET 0x0ull /* inferred */
FIELD(SHUB_PI_REG_2006_0200, CAM_RD_DATA_VAL, 63, 1) /* established */
FIELD(SHUB_PI_REG_2006_0200, CAM_LPRA, 32, 18) /* established */
FIELD(SHUB_PI_REG_2006_0200, CAM_STATE_RD_PEND, 5, 1) /* established */
FIELD(SHUB_PI_REG_2006_0200, CAM_TO, 4, 1) /* established */
FIELD(SHUB_PI_REG_2006_0200, CAM_STATE, 0, 4) /* established */

REG64(SHUB_PI_CRBP_FIRST_ERROR, 0x20060480) /* inferred */
#define SHUB_PI_CRBP_FIRST_ERROR_RESET 0x0ull /* inferred */
FIELD(SHUB_PI_CRBP_FIRST_ERROR, XN_RP_CRD_OFLOW, 20, 1) /* established */
FIELD(SHUB_PI_CRBP_FIRST_ERROR, XN_RQ_CRD_OFLOW, 19, 1) /* established */
FIELD(SHUB_PI_CRBP_FIRST_ERROR, MD_RP_CRD_OFLOW, 18, 1) /* established */
FIELD(SHUB_PI_CRBP_FIRST_ERROR, MD_RQ_CRD_OFLOW, 17, 1) /* established */
FIELD(SHUB_PI_CRBP_FIRST_ERROR, GFX_INT_1, 16, 1) /* established */
FIELD(SHUB_PI_CRBP_FIRST_ERROR, GFX_INT_0, 15, 1) /* established */
FIELD(SHUB_PI_CRBP_FIRST_ERROR, NACK_OFLOW, 14, 1) /* established */
FIELD(SHUB_PI_CRBP_FIRST_ERROR, XN_RP_Q_OFLOW, 13, 1) /* established */
FIELD(SHUB_PI_CRBP_FIRST_ERROR, XN_RQ_Q_OFLOW, 12, 1) /* established */
FIELD(SHUB_PI_CRBP_FIRST_ERROR, MD_RP_Q_OFLOW, 11, 1) /* established */
FIELD(SHUB_PI_CRBP_FIRST_ERROR, MD_RQ_Q_OFLOW, 10, 1) /* established */
FIELD(SHUB_PI_CRBP_FIRST_ERROR, MSG_COLOR_ERR, 9, 1) /* established */
FIELD(SHUB_PI_CRBP_FIRST_ERROR, FSB_SHUB_CE, 8, 1) /* established */
FIELD(SHUB_PI_CRBP_FIRST_ERROR, FSB_SHUB_UCE, 7, 1) /* established */
FIELD(SHUB_PI_CRBP_FIRST_ERROR, PIO_TO_ERR, 6, 1) /* established */
FIELD(SHUB_PI_CRBP_FIRST_ERROR, MEM_TO_ERR, 5, 1) /* established */
FIELD(SHUB_PI_CRBP_FIRST_ERROR, PIO_RP_ERR, 4, 1) /* established */
FIELD(SHUB_PI_CRBP_FIRST_ERROR, MEM_RP_ERR, 3, 1) /* established */
FIELD(SHUB_PI_CRBP_FIRST_ERROR, XB_PROTO_ERR, 2, 1) /* established */
FIELD(SHUB_PI_CRBP_FIRST_ERROR, GFX_RP_ERR, 1, 1) /* established */
FIELD(SHUB_PI_CRBP_FIRST_ERROR, FSB_PROTO_ERR, 0, 1) /* established */

REG64(SHUB_PI_ERROR_DETAIL_1, 0x20060500) /* established */
#define SHUB_PI_ERROR_DETAIL_1_RESET 0x0ull /* inferred */
FIELD(SHUB_PI_ERROR_DETAIL_1, STATUS, 0, 64) /* established */

REG64(SHUB_PIO_WRITE_STATUS, 0x20070200) /* established */
#define SHUB_PIO_WRITE_STATUS_COUNT 2
#define SHUB_PIO_WRITE_STATUS_STRIDE 0x80
FIELD(SHUB_PIO_WRITE_STATUS, WRITES_OK, 63, 1) /* established */
FIELD(SHUB_PIO_WRITE_STATUS, PENDING_WRITE_COUNT, 56, 6) /* established */
FIELD(SHUB_PIO_WRITE_STATUS, WRITE_ERROR_ADDRESS, 3, 47) /* established */
FIELD(SHUB_PIO_WRITE_STATUS, WRITE_ERROR, 2, 1) /* established */
FIELD(SHUB_PIO_WRITE_STATUS, WRITE_DEADLOCK, 1, 1) /* established */
FIELD(SHUB_PIO_WRITE_STATUS, MULTI_WRITE_ERROR, 0, 1) /* established */

REG64(SHUB_PIO_WRITE_STATUS_ALIAS, 0x20070208) /* inferred */
#define SHUB_PIO_WRITE_STATUS_ALIAS_COUNT 2
#define SHUB_PIO_WRITE_STATUS_ALIAS_STRIDE 0x80
FIELD(SHUB_PIO_WRITE_STATUS_ALIAS, WRITES_OK, 63, 1) /* established */
FIELD(SHUB_PIO_WRITE_STATUS_ALIAS, PENDING_WRITE_COUNT, 56, 6) /* established */
FIELD(SHUB_PIO_WRITE_STATUS_ALIAS, WRITE_ERROR_ADDRESS, 3, 47) /* established */
FIELD(SHUB_PIO_WRITE_STATUS_ALIAS, WRITE_ERROR, 2, 1) /* established */
FIELD(SHUB_PIO_WRITE_STATUS_ALIAS, WRITE_DEADLOCK, 1, 1) /* established */
FIELD(SHUB_PIO_WRITE_STATUS_ALIAS, MULTI_WRITE_ERROR, 0, 1) /* established */

REG64(SHUB_NI_LLP_STAT, 0x50000000) /* established */
#define SHUB_NI_LLP_STAT_COUNT 2
#define SHUB_NI_LLP_STAT_STRIDE 0x2000
#define SHUB_NI_LLP_STAT_RESET 0x0ull /* inferred */
FIELD(SHUB_NI_LLP_STAT, LINK_RESET_STATE, 0, 4) /* established */

REG64(SHUB_NI_LLP_RESET, 0x50000008) /* established */
#define SHUB_NI_LLP_RESET_COUNT 2
#define SHUB_NI_LLP_RESET_STRIDE 0x2000
#define SHUB_NI_LLP_RESET_RESET 0x0ull /* inferred */
FIELD(SHUB_NI_LLP_RESET, WARM, 1, 1) /* established */
FIELD(SHUB_NI_LLP_RESET, LINK, 0, 1) /* established */

REG64(SHUB_NI_LLP_RESET_EN, 0x50000010) /* established */
#define SHUB_NI_LLP_RESET_EN_COUNT 2
#define SHUB_NI_LLP_RESET_EN_STRIDE 0x2000
#define SHUB_NI_LLP_RESET_EN_RESET 0x1ull /* inferred */
FIELD(SHUB_NI_LLP_RESET_EN, OK, 0, 1) /* established */

REG64(SHUB_NI_LLP_CHAN_MODE, 0x50000018) /* established */
#define SHUB_NI_LLP_CHAN_MODE_COUNT 2
#define SHUB_NI_LLP_CHAN_MODE_STRIDE 0x2000
#define SHUB_NI_LLP_CHAN_MODE_RESET 0x0ull /* inferred */
FIELD(SHUB_NI_LLP_CHAN_MODE, ENABLE_CLKQUAD, 4, 1) /* established */
FIELD(SHUB_NI_LLP_CHAN_MODE, ENABLE_RMT_FT_UPD, 3, 1) /* established */
FIELD(SHUB_NI_LLP_CHAN_MODE, ENABLE_TUNING, 2, 1) /* established */
FIELD(SHUB_NI_LLP_CHAN_MODE, AC_ENCODE, 1, 1) /* established */
FIELD(SHUB_NI_LLP_CHAN_MODE, BITMODE32, 0, 1) /* established */

REG64(SHUB_NI_LLP_CONFIG, 0x50000020) /* established */
#define SHUB_NI_LLP_CONFIG_COUNT 2
#define SHUB_NI_LLP_CONFIG_STRIDE 0x2000
#define SHUB_NI_LLP_CONFIG_RESET 0x7fc6ffd00ull /* inferred */
FIELD(SHUB_NI_LLP_CONFIG, FTU_TIME, 26, 12) /* established */
FIELD(SHUB_NI_LLP_CONFIG, NULLTIMEOUT, 20, 6) /* established */
FIELD(SHUB_NI_LLP_CONFIG, MAXRETRY, 10, 10) /* established */
FIELD(SHUB_NI_LLP_CONFIG, MAXBURST, 0, 10) /* established */

REG64(SHUB_NI_LLP_TEST_CTL, 0x50000028) /* established */
#define SHUB_NI_LLP_TEST_CTL_COUNT 2
#define SHUB_NI_LLP_TEST_CTL_STRIDE 0x2000
#define SHUB_NI_LLP_TEST_CTL_RESET 0xa5fffffull /* inferred */
FIELD(SHUB_NI_LLP_TEST_CTL, CBERROR, 62, 1) /* established */
FIELD(SHUB_NI_LLP_TEST_CTL, CAPTURED, 61, 1) /* established */
FIELD(SHUB_NI_LLP_TEST_CTL, FAKESNERROR, 60, 1) /* established */
FIELD(SHUB_NI_LLP_TEST_CTL, SENDSNERROR, 59, 1) /* established */
FIELD(SHUB_NI_LLP_TEST_CTL, SENDCBERROR, 58, 1) /* established */
FIELD(SHUB_NI_LLP_TEST_CTL, CAPTURECBONLY, 57, 1) /* established */
FIELD(SHUB_NI_LLP_TEST_CTL, ARMCAPTURE, 56, 1) /* established */
FIELD(SHUB_NI_LLP_TEST_CTL, NOISE_MODE, 54, 2) /* established */
FIELD(SHUB_NI_LLP_TEST_CTL, LFSR_MODE, 52, 2) /* established */
FIELD(SHUB_NI_LLP_TEST_CTL, WIRE_SEL, 44, 6) /* established */
FIELD(SHUB_NI_LLP_TEST_CTL, SEND_TEST_MODE, 40, 2) /* established */
FIELD(SHUB_NI_LLP_TEST_CTL, PATTERN, 0, 40) /* established */

REG64(SHUB_NI_LLP_ERR, 0x50000048) /* established */
#define SHUB_NI_LLP_ERR_COUNT 2
#define SHUB_NI_LLP_ERR_STRIDE 0x2000
#define SHUB_NI_LLP_ERR_RESET 0x0ull /* inferred */
FIELD(SHUB_NI_LLP_ERR, WIRE_OVERFLOW, 52, 1) /* established */
FIELD(SHUB_NI_LLP_ERR, WIRE_CNT, 28, 24) /* established */
FIELD(SHUB_NI_LLP_ERR, POWER_NOT_OK, 27, 1) /* established */
FIELD(SHUB_NI_LLP_ERR, SQUASH, 26, 1) /* established */
FIELD(SHUB_NI_LLP_ERR, RCV_LINK_RESET, 25, 1) /* established */
FIELD(SHUB_NI_LLP_ERR, RETRY_TIMEOUT, 24, 1) /* established */
FIELD(SHUB_NI_LLP_ERR, RETRY_COUNT, 16, 8) /* established */
FIELD(SHUB_NI_LLP_ERR, RX_CB_ERR_COUNT, 8, 8) /* established */
FIELD(SHUB_NI_LLP_ERR, RX_SN_ERR_COUNT, 0, 8) /* established */

REG64(SHUB_XNNI0_LINK_FLOW, 0x50001040) /* established */
#define SHUB_XNNI0_LINK_FLOW_COUNT 4
#define SHUB_XNNI0_LINK_FLOW_STRIDE 0x10
#define SHUB_XNNI0_LINK_FLOW_RESET 0x1800ull /* inferred */
FIELD(SHUB_XNNI0_LINK_FLOW, CREDIT_CAP, 24, 7) /* established */
FIELD(SHUB_XNNI0_LINK_FLOW, CREDIT_DYN, 16, 7) /* established */
FIELD(SHUB_XNNI0_LINK_FLOW, CREDIT_TEST, 8, 7) /* established */
FIELD(SHUB_XNNI0_LINK_FLOW, DEBIT_FORCE_CRED, 7, 1) /* established */
FIELD(SHUB_XNNI0_LINK_FLOW, DEBIT_WITHHOLD, 0, 6) /* established */

REG64(SHUB_XNNI1_LINK_FLOW, 0x50003040) /* established */
#define SHUB_XNNI1_LINK_FLOW_COUNT 4
#define SHUB_XNNI1_LINK_FLOW_STRIDE 0x10
#define SHUB_XNNI1_LINK_FLOW_RESET 0x1800ull /* inferred */
FIELD(SHUB_XNNI1_LINK_FLOW, CREDIT_CAP, 24, 7) /* established */
FIELD(SHUB_XNNI1_LINK_FLOW, CREDIT_DYN, 16, 7) /* established */
FIELD(SHUB_XNNI1_LINK_FLOW, CREDIT_TEST, 8, 7) /* established */
FIELD(SHUB_XNNI1_LINK_FLOW, DEBIT_FORCE_CRED, 7, 1) /* established */
FIELD(SHUB_XNNI1_LINK_FLOW, DEBIT_WITHHOLD, 0, 6) /* established */

REG64(SHUB_IILB_LOCAL_TABLE, 0x50020000) /* established */
#define SHUB_IILB_LOCAL_TABLE_COUNT 128
#define SHUB_IILB_LOCAL_TABLE_STRIDE 0x8
#define SHUB_IILB_LOCAL_TABLE_RESET 0x0ull /* inferred */
FIELD(SHUB_IILB_LOCAL_TABLE, VALID, 63, 1) /* established */
FIELD(SHUB_IILB_LOCAL_TABLE, NI_SEL0, 5, 1) /* established */
FIELD(SHUB_IILB_LOCAL_TABLE, V0, 4, 1) /* established */
FIELD(SHUB_IILB_LOCAL_TABLE, DIR0, 0, 4) /* established */

REG64(SHUB_IILB_GLOBAL_TABLE, 0x50020400) /* established */
#define SHUB_IILB_GLOBAL_TABLE_COUNT 16
#define SHUB_IILB_GLOBAL_TABLE_STRIDE 0x8
#define SHUB_IILB_GLOBAL_TABLE_RESET 0x0ull /* inferred */
FIELD(SHUB_IILB_GLOBAL_TABLE, VALID, 63, 1) /* established */
FIELD(SHUB_IILB_GLOBAL_TABLE, NI_SEL0, 5, 1) /* established */
FIELD(SHUB_IILB_GLOBAL_TABLE, V0, 4, 1) /* established */
FIELD(SHUB_IILB_GLOBAL_TABLE, DIR0, 0, 4) /* established */

REG64(SHUB_IILB_OVER_RIDE_TABLE, 0x50020480) /* established */
#define SHUB_IILB_OVER_RIDE_TABLE_RESET 0x8000000000000000ull /* inferred */
FIELD(SHUB_IILB_OVER_RIDE_TABLE, ENABLE, 63, 1) /* established */
FIELD(SHUB_IILB_OVER_RIDE_TABLE, NI_SEL0, 5, 1) /* established */
FIELD(SHUB_IILB_OVER_RIDE_TABLE, V0, 4, 1) /* established */
FIELD(SHUB_IILB_OVER_RIDE_TABLE, DIR0, 0, 4) /* established */

REG64(SHUB_PI_LOCAL_TABLE, 0x50021000) /* established */
#define SHUB_PI_LOCAL_TABLE_COUNT 128
#define SHUB_PI_LOCAL_TABLE_STRIDE 0x8
#define SHUB_PI_LOCAL_TABLE_RESET 0x0ull /* inferred */
FIELD(SHUB_PI_LOCAL_TABLE, VALID, 63, 1) /* established */
FIELD(SHUB_PI_LOCAL_TABLE, NI_SEL1, 13, 1) /* established */
FIELD(SHUB_PI_LOCAL_TABLE, V1, 12, 1) /* established */
FIELD(SHUB_PI_LOCAL_TABLE, DIR1, 8, 4) /* established */
FIELD(SHUB_PI_LOCAL_TABLE, NI_SEL0, 5, 1) /* established */
FIELD(SHUB_PI_LOCAL_TABLE, V0, 4, 1) /* established */
FIELD(SHUB_PI_LOCAL_TABLE, DIR0, 0, 4) /* established */

REG64(SHUB_PI_GLOBAL_TABLE, 0x50021400) /* established */
#define SHUB_PI_GLOBAL_TABLE_COUNT 16
#define SHUB_PI_GLOBAL_TABLE_STRIDE 0x8
#define SHUB_PI_GLOBAL_TABLE_RESET 0x0ull /* inferred */
FIELD(SHUB_PI_GLOBAL_TABLE, VALID, 63, 1) /* established */
FIELD(SHUB_PI_GLOBAL_TABLE, NI_SEL1, 13, 1) /* established */
FIELD(SHUB_PI_GLOBAL_TABLE, V1, 12, 1) /* established */
FIELD(SHUB_PI_GLOBAL_TABLE, DIR1, 8, 4) /* established */
FIELD(SHUB_PI_GLOBAL_TABLE, NI_SEL0, 5, 1) /* established */
FIELD(SHUB_PI_GLOBAL_TABLE, V0, 4, 1) /* established */
FIELD(SHUB_PI_GLOBAL_TABLE, DIR0, 0, 4) /* established */

REG64(SHUB_PI_OVER_RIDE_TABLE, 0x50021480) /* established */
#define SHUB_PI_OVER_RIDE_TABLE_RESET 0x8000000000002000ull /* inferred */
FIELD(SHUB_PI_OVER_RIDE_TABLE, ENABLE, 63, 1) /* established */
FIELD(SHUB_PI_OVER_RIDE_TABLE, NI_SEL1, 13, 1) /* established */
FIELD(SHUB_PI_OVER_RIDE_TABLE, V1, 12, 1) /* established */
FIELD(SHUB_PI_OVER_RIDE_TABLE, DIR1, 8, 4) /* established */
FIELD(SHUB_PI_OVER_RIDE_TABLE, NI_SEL0, 5, 1) /* established */
FIELD(SHUB_PI_OVER_RIDE_TABLE, V0, 4, 1) /* established */
FIELD(SHUB_PI_OVER_RIDE_TABLE, DIR0, 0, 4) /* established */

REG64(SHUB_NI0_LOCAL_TABLE, 0x50022000) /* established */
#define SHUB_NI0_LOCAL_TABLE_COUNT 128
#define SHUB_NI0_LOCAL_TABLE_STRIDE 0x8
#define SHUB_NI0_LOCAL_TABLE_RESET 0x0ull /* inferred */
FIELD(SHUB_NI0_LOCAL_TABLE, VALID, 63, 1) /* established */
FIELD(SHUB_NI0_LOCAL_TABLE, V0, 4, 1) /* established */
FIELD(SHUB_NI0_LOCAL_TABLE, DIR0, 0, 4) /* established */

REG64(SHUB_NI0_GLOBAL_TABLE, 0x50022400) /* established */
#define SHUB_NI0_GLOBAL_TABLE_COUNT 16
#define SHUB_NI0_GLOBAL_TABLE_STRIDE 0x8
#define SHUB_NI0_GLOBAL_TABLE_RESET 0x0ull /* inferred */
FIELD(SHUB_NI0_GLOBAL_TABLE, VALID, 63, 1) /* established */
FIELD(SHUB_NI0_GLOBAL_TABLE, V0, 4, 1) /* established */
FIELD(SHUB_NI0_GLOBAL_TABLE, DIR0, 0, 4) /* established */

REG64(SHUB_NI0_OVER_RIDE_TABLE, 0x50022480) /* established */
#define SHUB_NI0_OVER_RIDE_TABLE_RESET 0x8000000000000000ull /* inferred */
FIELD(SHUB_NI0_OVER_RIDE_TABLE, ENABLE, 63, 1) /* established */
FIELD(SHUB_NI0_OVER_RIDE_TABLE, V0, 4, 1) /* established */
FIELD(SHUB_NI0_OVER_RIDE_TABLE, DIR0, 0, 4) /* established */

REG64(SHUB_NI1_LOCAL_TABLE, 0x50023000) /* established */
#define SHUB_NI1_LOCAL_TABLE_COUNT 128
#define SHUB_NI1_LOCAL_TABLE_STRIDE 0x8
#define SHUB_NI1_LOCAL_TABLE_RESET 0x0ull /* inferred */
FIELD(SHUB_NI1_LOCAL_TABLE, VALID, 63, 1) /* established */
FIELD(SHUB_NI1_LOCAL_TABLE, V0, 4, 1) /* established */
FIELD(SHUB_NI1_LOCAL_TABLE, DIR0, 0, 4) /* established */

REG64(SHUB_NI1_GLOBAL_TABLE, 0x50023400) /* established */
#define SHUB_NI1_GLOBAL_TABLE_COUNT 16
#define SHUB_NI1_GLOBAL_TABLE_STRIDE 0x8
#define SHUB_NI1_GLOBAL_TABLE_RESET 0x0ull /* inferred */
FIELD(SHUB_NI1_GLOBAL_TABLE, VALID, 63, 1) /* established */
FIELD(SHUB_NI1_GLOBAL_TABLE, V0, 4, 1) /* established */
FIELD(SHUB_NI1_GLOBAL_TABLE, DIR0, 0, 4) /* established */

REG64(SHUB_NI1_OVER_RIDE_TABLE, 0x50023480) /* established */
#define SHUB_NI1_OVER_RIDE_TABLE_RESET 0x8000000000000000ull /* inferred */
FIELD(SHUB_NI1_OVER_RIDE_TABLE, ENABLE, 63, 1) /* established */
FIELD(SHUB_NI1_OVER_RIDE_TABLE, V0, 4, 1) /* established */
FIELD(SHUB_NI1_OVER_RIDE_TABLE, DIR0, 0, 4) /* established */

REG64(SHUB_MD_LOCAL_TABLE, 0x50024000) /* established */
#define SHUB_MD_LOCAL_TABLE_COUNT 128
#define SHUB_MD_LOCAL_TABLE_STRIDE 0x8
#define SHUB_MD_LOCAL_TABLE_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_LOCAL_TABLE, VALID, 63, 1) /* established */
FIELD(SHUB_MD_LOCAL_TABLE, NI_SEL1, 13, 1) /* established */
FIELD(SHUB_MD_LOCAL_TABLE, V1, 12, 1) /* established */
FIELD(SHUB_MD_LOCAL_TABLE, DIR1, 8, 4) /* established */
FIELD(SHUB_MD_LOCAL_TABLE, NI_SEL0, 5, 1) /* established */
FIELD(SHUB_MD_LOCAL_TABLE, V0, 4, 1) /* established */
FIELD(SHUB_MD_LOCAL_TABLE, DIR0, 0, 4) /* established */

REG64(SHUB_MD_GLOBAL_TABLE, 0x50024400) /* established */
#define SHUB_MD_GLOBAL_TABLE_COUNT 16
#define SHUB_MD_GLOBAL_TABLE_STRIDE 0x8
#define SHUB_MD_GLOBAL_TABLE_RESET 0x0ull /* inferred */
FIELD(SHUB_MD_GLOBAL_TABLE, VALID, 63, 1) /* established */
FIELD(SHUB_MD_GLOBAL_TABLE, NI_SEL1, 13, 1) /* established */
FIELD(SHUB_MD_GLOBAL_TABLE, V1, 12, 1) /* established */
FIELD(SHUB_MD_GLOBAL_TABLE, DIR1, 8, 4) /* established */
FIELD(SHUB_MD_GLOBAL_TABLE, NI_SEL0, 5, 1) /* established */
FIELD(SHUB_MD_GLOBAL_TABLE, V0, 4, 1) /* established */
FIELD(SHUB_MD_GLOBAL_TABLE, DIR0, 0, 4) /* established */

REG64(SHUB_MD_OVER_RIDE_TABLE, 0x50024480) /* established */
#define SHUB_MD_OVER_RIDE_TABLE_RESET 0x8000000000002000ull /* inferred */
FIELD(SHUB_MD_OVER_RIDE_TABLE, ENABLE, 63, 1) /* established */
FIELD(SHUB_MD_OVER_RIDE_TABLE, NI_SEL1, 13, 1) /* established */
FIELD(SHUB_MD_OVER_RIDE_TABLE, V1, 12, 1) /* established */
FIELD(SHUB_MD_OVER_RIDE_TABLE, DIR1, 8, 4) /* established */
FIELD(SHUB_MD_OVER_RIDE_TABLE, NI_SEL0, 5, 1) /* established */
FIELD(SHUB_MD_OVER_RIDE_TABLE, V0, 4, 1) /* established */
FIELD(SHUB_MD_OVER_RIDE_TABLE, DIR0, 0, 4) /* established */

REG64(SHUB_XNNI_VCSWITCH_FLOW, 0x500303a0) /* established */
#define SHUB_XNNI_VCSWITCH_FLOW_COUNT 2
#define SHUB_XNNI_VCSWITCH_FLOW_STRIDE 0x200
#define SHUB_XNNI_VCSWITCH_FLOW_RESET 0x0ull /* inferred */
FIELD(SHUB_XNNI_VCSWITCH_FLOW, ASYNC_FIFOES, 34, 1) /* established */
FIELD(SHUB_XNNI_VCSWITCH_FLOW, DISABLE_SYNC_BYPASS_OUT, 33, 1) /* established */
FIELD(SHUB_XNNI_VCSWITCH_FLOW, DISABLE_SYNC_BYPASS_IN, 32, 1) /* established */
FIELD(SHUB_XNNI_VCSWITCH_FLOW, IILB_VCFIFO_SWITCH, 24, 1) /* established */
FIELD(SHUB_XNNI_VCSWITCH_FLOW, MD_VCFIFO_SWITCH, 16, 1) /* established */
FIELD(SHUB_XNNI_VCSWITCH_FLOW, PI_VCFIFO_SWITCH, 8, 1) /* established */
FIELD(SHUB_XNNI_VCSWITCH_FLOW, NI_VCFIFO_DATELINE_SWITCH, 0, 1) /* established */

REG64(SHUB_XNNI_FIFO02_FLOW, 0x500303c0) /* established */
#define SHUB_XNNI_FIFO02_FLOW_COUNT 2
#define SHUB_XNNI_FIFO02_FLOW_STRIDE 0x200
#define SHUB_XNNI_FIFO02_FLOW_RESET 0x0ull /* inferred */
FIELD(SHUB_XNNI_FIFO02_FLOW, COUNT_VC2_CAP, 40, 4) /* established */
FIELD(SHUB_XNNI_FIFO02_FLOW, COUNT_VC2_DYN, 32, 4) /* established */
FIELD(SHUB_XNNI_FIFO02_FLOW, COUNT_VC2_LIMIT, 24, 4) /* established */
FIELD(SHUB_XNNI_FIFO02_FLOW, COUNT_VC0_CAP, 16, 4) /* established */
FIELD(SHUB_XNNI_FIFO02_FLOW, COUNT_VC0_DYN, 8, 4) /* established */
FIELD(SHUB_XNNI_FIFO02_FLOW, COUNT_VC0_LIMIT, 0, 4) /* established */

REG64(SHUB_XNNI_FIFO13_FLOW, 0x500303d0) /* established */
#define SHUB_XNNI_FIFO13_FLOW_COUNT 2
#define SHUB_XNNI_FIFO13_FLOW_STRIDE 0x200
#define SHUB_XNNI_FIFO13_FLOW_RESET 0x0ull /* inferred */
FIELD(SHUB_XNNI_FIFO13_FLOW, COUNT_VC3_CAP, 40, 4) /* established */
FIELD(SHUB_XNNI_FIFO13_FLOW, COUNT_VC3_DYN, 32, 4) /* established */
FIELD(SHUB_XNNI_FIFO13_FLOW, COUNT_VC3_LIMIT, 24, 4) /* established */
FIELD(SHUB_XNNI_FIFO13_FLOW, COUNT_VC1_CAP, 16, 4) /* established */
FIELD(SHUB_XNNI_FIFO13_FLOW, COUNT_VC1_DYN, 8, 4) /* established */
FIELD(SHUB_XNNI_FIFO13_FLOW, COUNT_VC1_LIMIT, 0, 4) /* established */

REG64(SHUB_XNNI_NI_FLOW, 0x500303e0) /* established */
#define SHUB_XNNI_NI_FLOW_COUNT 2
#define SHUB_XNNI_NI_FLOW_STRIDE 0x200
#define SHUB_XNNI_NI_FLOW_RESET 0x0ull /* inferred */
FIELD(SHUB_XNNI_NI_FLOW, VC3_CAP, 60, 4) /* established */
FIELD(SHUB_XNNI_NI_FLOW, VC3_DYN, 56, 4) /* established */
FIELD(SHUB_XNNI_NI_FLOW, VC3_LIMIT, 48, 4) /* established */
FIELD(SHUB_XNNI_NI_FLOW, VC2_CAP, 44, 4) /* established */
FIELD(SHUB_XNNI_NI_FLOW, VC2_DYN, 40, 4) /* established */
FIELD(SHUB_XNNI_NI_FLOW, VC2_LIMIT, 32, 4) /* established */
FIELD(SHUB_XNNI_NI_FLOW, VC1_CAP, 28, 4) /* established */
FIELD(SHUB_XNNI_NI_FLOW, VC1_DYN, 24, 4) /* established */
FIELD(SHUB_XNNI_NI_FLOW, VC1_LIMIT, 16, 4) /* established */
FIELD(SHUB_XNNI_NI_FLOW, VC0_CAP, 12, 4) /* established */
FIELD(SHUB_XNNI_NI_FLOW, VC0_DYN, 8, 4) /* established */
FIELD(SHUB_XNNI_NI_FLOW, VC0_LIMIT, 0, 4) /* established */

REG64(SHUB_XNNI_DEAD_FLOW, 0x500303f0) /* established */
#define SHUB_XNNI_DEAD_FLOW_COUNT 2
#define SHUB_XNNI_DEAD_FLOW_STRIDE 0x200
#define SHUB_XNNI_DEAD_FLOW_RESET 0x0ull /* inferred */
FIELD(SHUB_XNNI_DEAD_FLOW, VC3_CAP, 60, 4) /* established */
FIELD(SHUB_XNNI_DEAD_FLOW, VC3_DYN, 56, 4) /* established */
FIELD(SHUB_XNNI_DEAD_FLOW, VC3_LIMIT, 48, 4) /* established */
FIELD(SHUB_XNNI_DEAD_FLOW, VC2_CAP, 44, 4) /* established */
FIELD(SHUB_XNNI_DEAD_FLOW, VC2_DYN, 40, 4) /* established */
FIELD(SHUB_XNNI_DEAD_FLOW, VC2_LIMIT, 32, 4) /* established */
FIELD(SHUB_XNNI_DEAD_FLOW, VC1_CAP, 28, 4) /* established */
FIELD(SHUB_XNNI_DEAD_FLOW, VC1_DYN, 24, 4) /* established */
FIELD(SHUB_XNNI_DEAD_FLOW, VC1_LIMIT, 16, 4) /* established */
FIELD(SHUB_XNNI_DEAD_FLOW, VC0_CAP, 12, 4) /* established */
FIELD(SHUB_XNNI_DEAD_FLOW, VC0_DYN, 8, 4) /* established */
FIELD(SHUB_XNNI_DEAD_FLOW, VC0_LIMIT, 0, 4) /* established */

REG64(SHUB_XNNI_INJECT_AGE, 0x50030400) /* established */
#define SHUB_XNNI_INJECT_AGE_COUNT 2
#define SHUB_XNNI_INJECT_AGE_STRIDE 0x200
#define SHUB_XNNI_INJECT_AGE_RESET 0x0ull /* inferred */
FIELD(SHUB_XNNI_INJECT_AGE, REPLY_INJECT, 8, 8) /* established */
FIELD(SHUB_XNNI_INJECT_AGE, REQUEST_INJECT, 0, 8) /* established */

REG64(SHUB_XN_IILB_LB_CMP_EXP_DATA1, 0x50031110) /* established */
#define SHUB_XN_IILB_LB_CMP_EXP_DATA1_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_LB_CMP_EXP_DATA1, DATA, 0, 64) /* established */

REG64(SHUB_XN_IILB_LB_CMP_ENABLE0, 0x50031120) /* established */
#define SHUB_XN_IILB_LB_CMP_ENABLE0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_LB_CMP_ENABLE0, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_IILB_LB_CMP_ENABLE1, 0x50031130) /* established */
#define SHUB_XN_IILB_LB_CMP_ENABLE1_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_LB_CMP_ENABLE1, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_IILB_II_CMP_EXP_DATA0, 0x50031140) /* established */
#define SHUB_XN_IILB_II_CMP_EXP_DATA0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_II_CMP_EXP_DATA0, DATA, 0, 64) /* established */

REG64(SHUB_XN_IILB_II_CMP_EXP_DATA1, 0x50031150) /* established */
#define SHUB_XN_IILB_II_CMP_EXP_DATA1_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_II_CMP_EXP_DATA1, DATA, 0, 64) /* established */

REG64(SHUB_XN_IILB_II_CMP_ENABLE0, 0x50031160) /* established */
#define SHUB_XN_IILB_II_CMP_ENABLE0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_II_CMP_ENABLE0, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_IILB_II_CMP_ENABLE1, 0x50031170) /* established */
#define SHUB_XN_IILB_II_CMP_ENABLE1_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_II_CMP_ENABLE1, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_IILB_MD_CMP_EXP_DATA0, 0x50031180) /* established */
#define SHUB_XN_IILB_MD_CMP_EXP_DATA0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_MD_CMP_EXP_DATA0, DATA, 0, 64) /* established */

REG64(SHUB_XN_IILB_MD_CMP_EXP_DATA1, 0x50031190) /* established */
#define SHUB_XN_IILB_MD_CMP_EXP_DATA1_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_MD_CMP_EXP_DATA1, DATA, 0, 64) /* established */

REG64(SHUB_XN_IILB_MD_CMP_ENABLE0, 0x500311a0) /* established */
#define SHUB_XN_IILB_MD_CMP_ENABLE0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_MD_CMP_ENABLE0, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_IILB_MD_CMP_ENABLE1, 0x500311b0) /* established */
#define SHUB_XN_IILB_MD_CMP_ENABLE1_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_MD_CMP_ENABLE1, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_IILB_PI_CMP_EXP_DATA0, 0x500311c0) /* established */
#define SHUB_XN_IILB_PI_CMP_EXP_DATA0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_PI_CMP_EXP_DATA0, DATA, 0, 64) /* established */

REG64(SHUB_XN_IILB_PI_CMP_EXP_DATA1, 0x500311d0) /* established */
#define SHUB_XN_IILB_PI_CMP_EXP_DATA1_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_PI_CMP_EXP_DATA1, DATA, 0, 64) /* established */

REG64(SHUB_XN_IILB_PI_CMP_ENABLE0, 0x500311e0) /* established */
#define SHUB_XN_IILB_PI_CMP_ENABLE0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_PI_CMP_ENABLE0, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_IILB_PI_CMP_ENABLE1, 0x500311f0) /* established */
#define SHUB_XN_IILB_PI_CMP_ENABLE1_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_PI_CMP_ENABLE1, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_IILB_NI0_CMP_EXP_DATA0, 0x50031200) /* established */
#define SHUB_XN_IILB_NI0_CMP_EXP_DATA0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_NI0_CMP_EXP_DATA0, DATA, 0, 64) /* established */

REG64(SHUB_XN_IILB_NI0_CMP_EXP_DATA1, 0x50031210) /* established */
#define SHUB_XN_IILB_NI0_CMP_EXP_DATA1_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_NI0_CMP_EXP_DATA1, DATA, 0, 64) /* established */

REG64(SHUB_XN_IILB_NI0_CMP_ENABLE0, 0x50031220) /* established */
#define SHUB_XN_IILB_NI0_CMP_ENABLE0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_NI0_CMP_ENABLE0, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_IILB_NI0_CMP_ENABLE1, 0x50031230) /* established */
#define SHUB_XN_IILB_NI0_CMP_ENABLE1_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_NI0_CMP_ENABLE1, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_IILB_NI1_CMP_EXP_DATA0, 0x50031240) /* established */
#define SHUB_XN_IILB_NI1_CMP_EXP_DATA0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_NI1_CMP_EXP_DATA0, DATA, 0, 64) /* established */

REG64(SHUB_XN_IILB_NI1_CMP_ENABLE0, 0x50031260) /* established */
#define SHUB_XN_IILB_NI1_CMP_ENABLE0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_NI1_CMP_ENABLE0, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_IILB_NI1_CMP_ENABLE1, 0x50031270) /* established */
#define SHUB_XN_IILB_NI1_CMP_ENABLE1_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_IILB_NI1_CMP_ENABLE1, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_PI_IILB_CMP_EXP_DATA0, 0x50031300) /* established */
#define SHUB_XN_PI_IILB_CMP_EXP_DATA0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_PI_IILB_CMP_EXP_DATA0, DATA, 0, 64) /* established */

REG64(SHUB_XN_PI_IILB_CMP_EXP_DATA1, 0x50031310) /* established */
#define SHUB_XN_PI_IILB_CMP_EXP_DATA1_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_PI_IILB_CMP_EXP_DATA1, DATA, 0, 64) /* established */

REG64(SHUB_XN_PI_IILB_CMP_ENABLE0, 0x50031320) /* established */
#define SHUB_XN_PI_IILB_CMP_ENABLE0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_PI_IILB_CMP_ENABLE0, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_PI_IILB_CMP_ENABLE1, 0x50031330) /* established */
#define SHUB_XN_PI_IILB_CMP_ENABLE1_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_PI_IILB_CMP_ENABLE1, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_PI_NI0_CMP_EXP_DATA0, 0x50031340) /* established */
#define SHUB_XN_PI_NI0_CMP_EXP_DATA0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_PI_NI0_CMP_EXP_DATA0, DATA, 0, 64) /* established */

REG64(SHUB_XN_PI_NI0_CMP_ENABLE0, 0x50031360) /* established */
#define SHUB_XN_PI_NI0_CMP_ENABLE0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_PI_NI0_CMP_ENABLE0, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_PI_NI0_CMP_ENABLE1, 0x50031370) /* established */
#define SHUB_XN_PI_NI0_CMP_ENABLE1_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_PI_NI0_CMP_ENABLE1, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_PI_SIC_CMP_EXP_HDR0, 0x500313c0) /* established */
#define SHUB_XN_PI_SIC_CMP_EXP_HDR0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_PI_SIC_CMP_EXP_HDR0, DATA, 0, 64) /* established */

REG64(SHUB_XN_PI_SIC_CMP_EXP_HDR1, 0x500313d0) /* established */
#define SHUB_XN_PI_SIC_CMP_EXP_HDR1_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_PI_SIC_CMP_EXP_HDR1, DATA, 0, 42) /* established */

REG64(SHUB_XN_PI_SIC_CMP_HDR_ENABLE0, 0x500313e0) /* established */
#define SHUB_XN_PI_SIC_CMP_HDR_ENABLE0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_PI_SIC_CMP_HDR_ENABLE0, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_PI_SIC_CMP_HDR_ENABLE1, 0x500313f0) /* established */
#define SHUB_XN_PI_SIC_CMP_HDR_ENABLE1_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_PI_SIC_CMP_HDR_ENABLE1, ENABLE, 0, 42) /* established */

REG64(SHUB_CPU_HIST, 0x50031500) /* established */
#define SHUB_CPU_HIST_COUNT 4
#define SHUB_CPU_HIST_STRIDE 0x10
#define SHUB_CPU_HIST_RESET 0x0ull /* inferred */
FIELD(SHUB_CPU_HIST, VALUE, 0, 64) /* established */

REG64(SHUB_FW_WORD_1540, 0x50031540) /* inferred */
#define SHUB_FW_WORD_1540_RESET 0x0ull /* inferred */
FIELD(SHUB_FW_WORD_1540, DATA, 0, 64) /* established */

REG64(SHUB_CPU_BITS, 0x50031550) /* established */
#define SHUB_CPU_BITS_RESET 0x0ull /* inferred */
FIELD(SHUB_CPU_BITS, DATA, 0, 64) /* established */

REG64(SHUB_FW_DEBUG_WORD, 0x50031560) /* inferred */
#define SHUB_FW_DEBUG_WORD_RESET 0x0ull /* inferred */
FIELD(SHUB_FW_DEBUG_WORD, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_MD_NI0_CMP_ENABLE1, 0x50031570) /* established */
#define SHUB_XN_MD_NI0_CMP_ENABLE1_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_MD_NI0_CMP_ENABLE1, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_MD_NI1_CMP_EXP_DATA0, 0x50031580) /* established */
#define SHUB_XN_MD_NI1_CMP_EXP_DATA0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_MD_NI1_CMP_EXP_DATA0, DATA, 0, 64) /* established */

REG64(SHUB_XN_MD_NI1_CMP_EXP_DATA1, 0x50031590) /* established */
#define SHUB_XN_MD_NI1_CMP_EXP_DATA1_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_MD_NI1_CMP_EXP_DATA1, DATA, 0, 64) /* established */

REG64(SHUB_XN_MD_NI1_CMP_ENABLE0, 0x500315a0) /* established */
#define SHUB_XN_MD_NI1_CMP_ENABLE0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_MD_NI1_CMP_ENABLE0, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_MD_NI1_CMP_ENABLE1, 0x500315b0) /* established */
#define SHUB_XN_MD_NI1_CMP_ENABLE1_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_MD_NI1_CMP_ENABLE1, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_MD_SIC_CMP_EXP_HDR0, 0x500315c0) /* established */
#define SHUB_XN_MD_SIC_CMP_EXP_HDR0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_MD_SIC_CMP_EXP_HDR0, DATA, 0, 64) /* established */

REG64(SHUB_XN_MD_SIC_CMP_HDR_ENABLE0, 0x500315e0) /* established */
#define SHUB_XN_MD_SIC_CMP_HDR_ENABLE0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_MD_SIC_CMP_HDR_ENABLE0, ENABLE, 0, 64) /* established */

REG64(SHUB_XN_MD_SIC_CMP_DATA0, 0x50031600) /* established */
#define SHUB_XN_MD_SIC_CMP_DATA0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_MD_SIC_CMP_DATA0, DATA0, 0, 64) /* established */

REG64(SHUB_XN_MD_SIC_CMP_DATA1, 0x50031610) /* established */
#define SHUB_XN_MD_SIC_CMP_DATA1_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_MD_SIC_CMP_DATA1, DATA1, 0, 64) /* established */

REG64(SHUB_XN_MD_SIC_CMP_DATA2, 0x50031620) /* established */
#define SHUB_XN_MD_SIC_CMP_DATA2_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_MD_SIC_CMP_DATA2, DATA2, 0, 64) /* established */

REG64(SHUB_XN_MD_SIC_CMP_DATA3, 0x50031630) /* established */
#define SHUB_XN_MD_SIC_CMP_DATA3_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_MD_SIC_CMP_DATA3, DATA3, 0, 64) /* established */

REG64(SHUB_XN_MD_SIC_CMP_DATA_ENABLE0, 0x50031640) /* established */
#define SHUB_XN_MD_SIC_CMP_DATA_ENABLE0_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_MD_SIC_CMP_DATA_ENABLE0, DATA_ENABLE0, 0, 64) /* established */

REG64(SHUB_XN_MD_SIC_CMP_DATA_ENABLE1, 0x50031650) /* established */
#define SHUB_XN_MD_SIC_CMP_DATA_ENABLE1_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_MD_SIC_CMP_DATA_ENABLE1, DATA_ENABLE1, 0, 64) /* established */

REG64(SHUB_XN_MD_SIC_CMP_DATA_ENABLE2, 0x50031660) /* established */
#define SHUB_XN_MD_SIC_CMP_DATA_ENABLE2_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_MD_SIC_CMP_DATA_ENABLE2, DATA_ENABLE2, 0, 64) /* established */

REG64(SHUB_XN_MD_SIC_CMP_DATA_ENABLE3, 0x50031670) /* established */
#define SHUB_XN_MD_SIC_CMP_DATA_ENABLE3_RESET 0x0ull /* inferred */
FIELD(SHUB_XN_MD_SIC_CMP_DATA_ENABLE3, DATA_ENABLE3, 0, 64) /* established */

/* Offsets from here are relative to SHUB_JUNK_BASE. */

REG16(SHUB_JUNK_BUS_LED, 0x0) /* established */
#define SHUB_JUNK_BUS_LED_COUNT 4
#define SHUB_JUNK_BUS_LED_STRIDE 0x10000

#define SHUB_1_1_MAX_REVISION 0x2u /* established */
#define SHUB_IPI_BASE_VALUE 0xfeeu /* established */
#define SHUB_PIO_WRITE_STATUS_ALIAS_CLEAR 0x7u /* established */
#define SHUB_PIO_WRITE_STATUS_IDLE 0x3f00000000000000ull /* established */
#define SHUB_PI_CAM_WAR_VALUE 0x8000000000000010ull /* established */
#define SHUB_RTC_CONFIG_MASK 0xff3ffffffefffffull /* established */
#define SHUB_RTC_ENABLE_MASK 0x1u /* established */
#define SHUB_RTC_MASK 0x7fffffffffffffull /* established */

#endif /* HW_SHUB_REGS_H */
