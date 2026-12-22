/* generated from devices/hub_windows/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 bcc5d659a29662ec7e5730f2148de6abc55f3d4ff1a00b3e8cd68e2703cba80d */
/* Hub register arrays for the runs without a name per entry */
#ifndef HUB_WIN_GEN_H
#define HUB_WIN_GEN_H

#include <stdint.h>


/* enum iio_prb_mode */
#define HUB_WIN_IIO_PRB_MODE_NORMAL                  0 /* established */
#define HUB_WIN_IIO_PRB_MODE_COLLECT_A               1 /* established */
#define HUB_WIN_IIO_PRB_MODE_SERVICE_A               2 /* established */
#define HUB_WIN_IIO_PRB_MODE_SERVICE_B               3 /* established */

/*
 * Memory/directory performance counters 1 to 5 as one array, with the layout of
 * counter 0 (md_perf_cnt0 in the hub memory unit). The header gives no access
 * type, so rw is an assumption.
 */
/* md_perf_cnt1: rw64, reset unknown; Linux SN0 Hub memory/directory header:
 * MD_PERF_CNT0 to MD_PERF_CNT5 */
#define HUB_WIN_MD_PERF_CNT1                         0x210018 /* inferred */
#define HUB_WIN_MD_PERF_CNT1_COUNT                   5
#define HUB_WIN_MD_PERF_CNT1_STRIDE                  8

/*
 * Microcontroller and UART 0 registers 2 to 7 as one array; registers 0 and 1
 * are listed under their own names in the hub unit. The header gives no access
 * type, so rw is an assumption.
 */
/* md_ureg0_2: rw64, reset 0x0; Linux SN0 Hub memory/directory header:
 * MD_UREG0_0 to MD_UREG0_7 */
#define HUB_WIN_MD_UREG0_2                           0x220010 /* inferred */
#define HUB_WIN_MD_UREG0_2_COUNT                     6
#define HUB_WIN_MD_UREG0_2_STRIDE                    8

/*
 * The I/O partial-request buffer entries 8 to f as one array, eight bytes
 * apart. Entry 0 is iio_ioprb_0 in the hub unit and has the same layout. The
 * header gives no access type, so rw is an assumption. The header says the nak
 * and overflow counters are status fields to be used only when cleaning up
 * after errors.
 */
/* iio_ioprb_8: rw64, reset 0x1; Linux SN0 Hub I/O header: IIO_IOPRB_0 to
 * IIO_IOPRB_F, IIO_NUM_IPRBS; the iprb_t structure */
#define HUB_WIN_IIO_IOPRB_8                          0x4001a0 /* inferred */
#define HUB_WIN_IIO_IOPRB_8_COUNT                    8
#define HUB_WIN_IIO_IOPRB_8_STRIDE                   8
#define HUB_WIN_IIO_IOPRB_8_ERROR_SHIFT              48 /* established */
#define HUB_WIN_IIO_IOPRB_8_ERROR_MASK               0x1ull
#define HUB_WIN_IIO_IOPRB_8_ERROR_INPLACE (HUB_WIN_IIO_IOPRB_8_ERROR_MASK << HUB_WIN_IIO_IOPRB_8_ERROR_SHIFT)
#define HUB_WIN_IIO_IOPRB_8_OVFLOW_SHIFT             43 /* established */
#define HUB_WIN_IIO_IOPRB_8_OVFLOW_MASK              0x1full
#define HUB_WIN_IIO_IOPRB_8_OVFLOW_INPLACE (HUB_WIN_IIO_IOPRB_8_OVFLOW_MASK << HUB_WIN_IIO_IOPRB_8_OVFLOW_SHIFT)
#define HUB_WIN_IIO_IOPRB_8_FIRE_AND_FORGET_SHIFT    42 /* established */
#define HUB_WIN_IIO_IOPRB_8_FIRE_AND_FORGET_MASK     0x1ull
#define HUB_WIN_IIO_IOPRB_8_FIRE_AND_FORGET_INPLACE (HUB_WIN_IIO_IOPRB_8_FIRE_AND_FORGET_MASK << HUB_WIN_IIO_IOPRB_8_FIRE_AND_FORGET_SHIFT)
#define HUB_WIN_IIO_IOPRB_8_MODE_SHIFT               40 /* established */
#define HUB_WIN_IIO_IOPRB_8_MODE_MASK                0x3ull
#define HUB_WIN_IIO_IOPRB_8_MODE_INPLACE (HUB_WIN_IIO_IOPRB_8_MODE_MASK << HUB_WIN_IIO_IOPRB_8_MODE_SHIFT)
#define HUB_WIN_IIO_IOPRB_8_BNAKCTR_SHIFT            24 /* established */
#define HUB_WIN_IIO_IOPRB_8_BNAKCTR_MASK             0x3fffull
#define HUB_WIN_IIO_IOPRB_8_BNAKCTR_INPLACE (HUB_WIN_IIO_IOPRB_8_BNAKCTR_MASK << HUB_WIN_IIO_IOPRB_8_BNAKCTR_SHIFT)
#define HUB_WIN_IIO_IOPRB_8_ANAKCTR_SHIFT            8 /* established */
#define HUB_WIN_IIO_IOPRB_8_ANAKCTR_MASK             0x3fffull
#define HUB_WIN_IIO_IOPRB_8_ANAKCTR_INPLACE (HUB_WIN_IIO_IOPRB_8_ANAKCTR_MASK << HUB_WIN_IIO_IOPRB_8_ANAKCTR_SHIFT)
#define HUB_WIN_IIO_IOPRB_8_XTALKCTR_SHIFT           0 /* established */
#define HUB_WIN_IIO_IOPRB_8_XTALKCTR_MASK            0xffull
#define HUB_WIN_IIO_IOPRB_8_XTALKCTR_INPLACE (HUB_WIN_IIO_IOPRB_8_XTALKCTR_MASK << HUB_WIN_IIO_IOPRB_8_XTALKCTR_SHIFT)

/*
 * PIO read address table entries 1 to 7 as one array. Entry 0 is iio_prte_0 in
 * the hub unit and has the same layout. The header gives no access type, so rw
 * is an assumption.
 */
/* iio_prte_1: rw64, reset 0x0; Linux SN0 Hub I/O header: IIO_PRTE_0,
 * IIO_PRTE(x), IIO_NUM_PRTES; the iprte_a structure */
#define HUB_WIN_IIO_PRTE_1                           0x400310 /* inferred */
#define HUB_WIN_IIO_PRTE_1_COUNT                     7
#define HUB_WIN_IIO_PRTE_1_STRIDE                    8
#define HUB_WIN_IIO_PRTE_1_VALID_SHIFT               56 /* established */
#define HUB_WIN_IIO_PRTE_1_VALID_MASK                0x1ull
#define HUB_WIN_IIO_PRTE_1_VALID_INPLACE (HUB_WIN_IIO_PRTE_1_VALID_MASK << HUB_WIN_IIO_PRTE_1_VALID_SHIFT)
#define HUB_WIN_IIO_PRTE_1_SRCNODE_SHIFT             46 /* established */
#define HUB_WIN_IIO_PRTE_1_SRCNODE_MASK              0x1ffull
#define HUB_WIN_IIO_PRTE_1_SRCNODE_INPLACE (HUB_WIN_IIO_PRTE_1_SRCNODE_MASK << HUB_WIN_IIO_PRTE_1_SRCNODE_SHIFT)
#define HUB_WIN_IIO_PRTE_1_INITIATOR_SHIFT           44 /* established */
#define HUB_WIN_IIO_PRTE_1_INITIATOR_MASK            0x3ull
#define HUB_WIN_IIO_PRTE_1_INITIATOR_INPLACE (HUB_WIN_IIO_PRTE_1_INITIATOR_MASK << HUB_WIN_IIO_PRTE_1_INITIATOR_SHIFT)
#define HUB_WIN_IIO_PRTE_1_ADDR_SHIFT                3 /* established */
#define HUB_WIN_IIO_PRTE_1_ADDR_MASK                 0x3fffffffffull
#define HUB_WIN_IIO_PRTE_1_ADDR_INPLACE (HUB_WIN_IIO_PRTE_1_ADDR_MASK << HUB_WIN_IIO_PRTE_1_ADDR_SHIFT)

#define HUB_WIN_BWIN_INDEX_BITS                      0x3u /* established */
#define HUB_WIN_BWIN_SIZE_BITS_M_MODE                0x1du /* established */
#define HUB_WIN_BWIN_SIZE_BITS_N_MODE                0x1cu /* established */
#define HUB_WIN_HUB_REGISTER_WIDGET                  0x1u /* established */
#define HUB_WIN_HUB_REGISTER_WINDOW_SIZE             0x800000u /* established */
#define HUB_WIN_NASID_BITS_M_MODE                    0x8u /* established */
#define HUB_WIN_NASID_BITS_N_MODE                    0x9u /* established */
#define HUB_WIN_NASID_LOCAL_BITS                     0x4u /* established */
#define HUB_WIN_NASID_SHIFT_M_MODE                   0x20u /* established */
#define HUB_WIN_NASID_SHIFT_N_MODE                   0x1fu /* established */
#define HUB_WIN_NODE_SIZE_BITS_M_MODE                0x20u /* established */
#define HUB_WIN_NODE_SIZE_BITS_N_MODE                0x1fu /* established */
#define HUB_WIN_SWIN_SIZE_BITS                       0x18u /* established */

#endif /* HUB_WIN_GEN_H */
