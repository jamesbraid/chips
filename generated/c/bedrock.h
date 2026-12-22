/* generated from devices/bedrock/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 73b9ed9aa8abcb421078976fc4c3d73c6e7d00c57f5fcdea732c47c6b91ffe71 */
/* Bedrock (node controller), Origin 3000 family */
#ifndef BEDROCK_GEN_H
#define BEDROCK_GEN_H

#include <stdint.h>


/* intr_dumpvec: rw64, reset unknown; census: 19 sites, 16 routines */
#define BEDROCK_INTR_DUMPVEC                         0x000000 /* established */

/* part_init_node: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PART_INIT_NODE                       0x000010 /* established */

/* handle_cac_buserr: rw64, reset 0xffffffffffffffff; census: 1 sites, 1
 * routines (r); census: 8 sites, 5 routines (rw, indexed) */
#define BEDROCK_HANDLE_CAC_BUSERR                    0x000018 /* established */

/* sub_1bcf0: rw64, reset 0x0; census: 115 sites, 24 routines (rw); census: 1
 * sites, 1 routines (r, indexed) */
#define BEDROCK_SUB_1BCF0                            0x000020 /* established */

/* memory_iscalias: rw64, reset unknown; census: 3 sites, 3 routines (rw);
 * census: 2 sites, 2 routines (rw, indexed) */
#define BEDROCK_MEMORY_ISCALIAS                      0x000028 /* established */

/* per_hub_init: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PER_HUB_INIT                         0x000038 /* established */

/* reg_000040: r64, reset 0x0; census: 2 sites, 1 routines (r); census: 1 sites,
 * 1 routines (r); census: 2 sites, 1 routines (r, indexed) */
#define BEDROCK_REG_000040                           0x000040 /* established */

/* reg_000048: r64, reset unknown; census: 1 sites, 1 routines (r); census: 2
 * sites, 1 routines (r, indexed) */
#define BEDROCK_REG_000048                           0x000048 /* established */

/* hub_error_init: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUB_ERROR_INIT                       0x000050 /* established */

/* hub_error_init_58: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUB_ERROR_INIT_58                    0x000058 /* established */

/* sub_20ee0: w64, reset unknown; census: 9 sites, 7 routines (w); census: 9
 * sites, 8 routines (w, indexed) */
#define BEDROCK_SUB_20EE0                            0x000090 /* established */

/* sub_200f0: r64, reset 0x0; census: 12 sites, 7 routines (r); census: 3 sites,
 * 2 routines (r, indexed) */
#define BEDROCK_SUB_200F0                            0x000098 /* established */

/* sub_20250: r64, reset 0x0; census: 5 sites, 3 routines (r); census: 2 sites,
 * 2 routines (r, indexed) */
#define BEDROCK_SUB_20250                            0x0000a0 /* established */

/* intr_clear_all: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_INTR_CLEAR_ALL                       0x0000a8 /* established */

/* intr_clear_all_b0: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_INTR_CLEAR_ALL_B0                    0x0000b0 /* established */

/* intr_clear_all_b8: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_INTR_CLEAR_ALL_B8                    0x0000b8 /* established */

/* do_intr_block_bit: rw64, reset unknown; census: 5 sites, 2 routines */
#define BEDROCK_DO_INTR_BLOCK_BIT                    0x0000c0 /* established */

/* part_activate: w64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_PART_ACTIVATE                        0x0000c8 /* established */

/* part_activate_d0: w64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_PART_ACTIVATE_D0                     0x0000d0 /* established */

/* part_init_node_e8: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PART_INIT_NODE_E8                    0x0000e8 /* established */

/* hub_error_init_f0: rw64, reset unknown; census: 2 sites, 1 routines */
#define BEDROCK_HUB_ERROR_INIT_F0                    0x0000f0 /* established */

/* set_timer_intr: w64, reset 0x0; census: 24 sites, 2 routines (w, indexed);
 * census: 3 sites, 3 routines (w, indexed) */
#define BEDROCK_SET_TIMER_INTR                       0x000108 /* established */

/* set_timer_intr_110: w64, reset unknown; census: 3 sites, 3 routines */
#define BEDROCK_SET_TIMER_INTR_110                   0x000110 /* established */

/* startkgclock: w64, reset 0x0; census: 2 sites, 2 routines */
#define BEDROCK_STARTKGCLOCK                         0x000118 /* established */

/* acktmoclock: w64, reset 0x0; census: 1 sites, 1 routines */
#define BEDROCK_ACKTMOCLOCK                          0x000120 /* established */

/* acktmoclock_128: w64, reset 0x0; census: 1 sites, 1 routines */
#define BEDROCK_ACKTMOCLOCK_128                      0x000128 /* established */

/* ackkgclock: w64, reset 0x0; census: 1 sites, 1 routines */
#define BEDROCK_ACKKGCLOCK                           0x000130 /* established */

/* ackkgclock_138: w64, reset 0x0; census: 1 sites, 1 routines */
#define BEDROCK_ACKKGCLOCK_138                       0x000138 /* established */

/* hub_rtc_init: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUB_RTC_INIT                         0x000140 /* established */

/* hub_rtc_init_148: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUB_RTC_INIT_148                     0x000148 /* established */

/* startkgclock_150: w64, reset 0x0; census: 2 sites, 2 routines (w); census: 1
 * sites, 1 routines (w, indexed) */
#define BEDROCK_STARTKGCLOCK_150                     0x000150 /* established */

/* startkgclock_158: w64, reset 0x0; census: 2 sites, 2 routines (w); census: 1
 * sites, 1 routines (w, indexed) */
#define BEDROCK_STARTKGCLOCK_158                     0x000158 /* established */

/* hubpi_eint_handler: rw64, reset unknown; census: 14 sites, 4 routines (rw);
 * census: 3 sites, 2 routines (rw, indexed) */
#define BEDROCK_HUBPI_EINT_HANDLER                   0x000400 /* established */

/* err_int_block_mask: rw64, reset 0x0; census: 10 sites, 6 routines (rw);
 * census: 5 sites, 1 routines (rw, indexed) */
#define BEDROCK_ERR_INT_BLOCK_MASK                   0x000408 /* established */

/* err_int_block_mask_410: rw64, reset 0x0; census: 10 sites, 6 routines (rw);
 * census: 5 sites, 1 routines (rw, indexed) */
#define BEDROCK_ERR_INT_BLOCK_MASK_410               0x000410 /* established */

/* hubpi_spool_get_next: r64, reset 0x0; census: 1 sites, 1 routines (r);
 * census: 1 sites, 1 routines (r, indexed) */
#define BEDROCK_HUBPI_SPOOL_GET_NEXT                 0x000418 /* established */

/* hubpi_spool_get_next_420: r64, reset 0x0; census: 2 sites, 2 routines (r);
 * census: 1 sites, 1 routines (r, indexed) */
#define BEDROCK_HUBPI_SPOOL_GET_NEXT_420             0x000420 /* established */

/* show_hub_pi_err: r64, reset unknown; census: 6 sites, 3 routines */
#define BEDROCK_SHOW_HUB_PI_ERR                      0x000428 /* established */

/* hubpi_spool_get_next_430: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUBPI_SPOOL_GET_NEXT_430             0x000430 /* established */

/* hub_error_clear: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUB_ERROR_CLEAR                      0x000438 /* established */

/* hubpi_spool_get_next_440: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUBPI_SPOOL_GET_NEXT_440             0x000440 /* established */

/* hubpi_spool_get_next_448: w64, reset unknown; census: 1 sites, 1 routines
 * (w); census: 1 sites, 1 routines (w, indexed) */
#define BEDROCK_HUBPI_SPOOL_GET_NEXT_448             0x000448 /* established */

/* hubpi_spool_get_next_450: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUBPI_SPOOL_GET_NEXT_450             0x000450 /* established */

/* hub_error_clear_458: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUB_ERROR_CLEAR_458                  0x000458 /* established */

/* hubpi_spool_get_next_460: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUBPI_SPOOL_GET_NEXT_460             0x000460 /* established */

/* hubpi_spool_get_next_468: w64, reset unknown; census: 1 sites, 1 routines
 * (w); census: 1 sites, 1 routines (w, indexed) */
#define BEDROCK_HUBPI_SPOOL_GET_NEXT_468             0x000468 /* established */

/* hubpi_eint_handler_4c8: rw64, reset unknown; census: 2 sites, 1 routines
 * (rw); census: 1 sites, 1 routines (w, indexed) */
#define BEDROCK_HUBPI_EINT_HANDLER_4C8               0x0004c8 /* established */

/* hubpi_eint_handler_4d0: rw64, reset unknown; census: 2 sites, 1 routines
 * (rw); census: 1 sites, 1 routines (w, indexed) */
#define BEDROCK_HUBPI_EINT_HANDLER_4D0               0x0004d0 /* established */

/* restore_hub_err: rw64, reset 0x0; census: 103 sites, 56 routines */
#define BEDROCK_RESTORE_HUB_ERR                      0x030100 /* established */

/* part_init_node_200000: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PART_INIT_NODE_200000                0x200000 /* established */

/* part_init_node_200010: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PART_INIT_NODE_200010                0x200010 /* established */

/* mlreset: w64, reset unknown; census: 5 sites, 5 routines */
#define BEDROCK_MLRESET                              0x200018 /* established */

/* mlreset_200028: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_MLRESET_200028                       0x200028 /* established */

/* per_hub_init_200038: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PER_HUB_INIT_200038                  0x200038 /* established */

/* hub_error_init_200040: r64, reset unknown; census: 2 sites, 1 routines */
#define BEDROCK_HUB_ERROR_INIT_200040                0x200040 /* established */

/* hub_error_init_200048: r64, reset unknown; census: 2 sites, 1 routines */
#define BEDROCK_HUB_ERROR_INIT_200048                0x200048 /* established */

/* hub_error_init_200050: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUB_ERROR_INIT_200050                0x200050 /* established */

/* hub_error_init_200058: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUB_ERROR_INIT_200058                0x200058 /* established */

/* sub_1bcf0_200090: w64, reset unknown; census: 7 sites, 6 routines */
#define BEDROCK_SUB_1BCF0_200090                     0x200090 /* established */

/* intr_connect_level: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_INTR_CONNECT_LEVEL                   0x200098 /* established */

/* intr_clear_all_2000a8: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_INTR_CLEAR_ALL_2000A8                0x2000a8 /* established */

/* intr_clear_all_2000b0: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_INTR_CLEAR_ALL_2000B0                0x2000b0 /* established */

/* intr_clear_all_2000b8: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_INTR_CLEAR_ALL_2000B8                0x2000b8 /* established */

/* do_intr_block_bit_2000c0: rw64, reset unknown; census: 5 sites, 2 routines */
#define BEDROCK_DO_INTR_BLOCK_BIT_2000C0             0x2000c0 /* established */

/* part_init_node_2000e8: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PART_INIT_NODE_2000E8                0x2000e8 /* established */

/* hub_error_init_2000f0: rw64, reset unknown; census: 2 sites, 1 routines */
#define BEDROCK_HUB_ERROR_INIT_2000F0                0x2000f0 /* established */

/* set_timer_intr_200108: w64, reset unknown; census: 3 sites, 3 routines */
#define BEDROCK_SET_TIMER_INTR_200108                0x200108 /* established */

/* set_timer_intr_200110: w64, reset unknown; census: 3 sites, 3 routines */
#define BEDROCK_SET_TIMER_INTR_200110                0x200110 /* established */

/* hub_rtc_init_200140: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUB_RTC_INIT_200140                  0x200140 /* established */

/* hub_rtc_init_200148: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUB_RTC_INIT_200148                  0x200148 /* established */

/* hub_rtc_init_200150: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUB_RTC_INIT_200150                  0x200150 /* established */

/* hub_rtc_init_200158: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUB_RTC_INIT_200158                  0x200158 /* established */

/* sub_3ec6c: rw64, reset unknown; census: 3 sites, 2 routines */
#define BEDROCK_SUB_3EC6C                            0x200400 /* established */

/* hub_error_init_200408: rw64, reset unknown; census: 5 sites, 1 routines */
#define BEDROCK_HUB_ERROR_INIT_200408                0x200408 /* established */

/* hub_error_init_200410: rw64, reset unknown; census: 5 sites, 1 routines */
#define BEDROCK_HUB_ERROR_INIT_200410                0x200410 /* established */

/* hub_error_init_200418: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUB_ERROR_INIT_200418                0x200418 /* established */

/* hub_error_init_200420: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUB_ERROR_INIT_200420                0x200420 /* established */

/* show_hub_pi_err_200428: r64, reset unknown; census: 4 sites, 2 routines */
#define BEDROCK_SHOW_HUB_PI_ERR_200428               0x200428 /* established */

/* hub_error_clear_200438: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUB_ERROR_CLEAR_200438               0x200438 /* established */

/* hub_error_init_200448: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUB_ERROR_INIT_200448                0x200448 /* established */

/* hub_error_clear_200458: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUB_ERROR_CLEAR_200458               0x200458 /* established */

/* hub_error_init_200468: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUB_ERROR_INIT_200468                0x200468 /* established */

/* hub_error_clear_2004c8: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUB_ERROR_CLEAR_2004C8               0x2004c8 /* established */

/* hub_error_clear_2004d0: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUB_ERROR_CLEAR_2004D0               0x2004d0 /* established */

/* md_perf_start_count: w64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_MD_PERF_START_COUNT                  0x210000 /* established */

/* hubii_check_widget_disabled: r64, reset unknown; census: 2 sites, 2 routines
 */
#define BEDROCK_HUBII_CHECK_WIDGET_DISABLED          0x400008 /* established */

/* hub_widget_id: r64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_HUB_WIDGET_ID                        0x400020 /* established */

/* reg_400110: rw64, reset 0x0; census: 1 sites, 1 routines (w); census: 6
 * sites, 3 routines (rw, indexed) */
#define BEDROCK_REG_400110                           0x400110 /* established */

/* hub_device_inquiry: r64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_HUB_DEVICE_INQUIRY                   0x400118 /* established */

/* hub_widgetdev_enable: rw64, reset unknown; census: 5 sites, 3 routines */
#define BEDROCK_HUB_WIDGETDEV_ENABLE                 0x400120 /* established */

/* reg_400128: rw64, reset 0x3fc03ff040a; census: 3 sites, 1 routines (rw);
 * census: 6 sites, 5 routines (rw, indexed) */
#define BEDROCK_REG_400128                           0x400128 /* established */

/* ii_llp_error_monitor: rw64, reset 0x0; census: 2 sites, 1 routines (rw);
 * census: 3 sites, 2 routines (rw, indexed) */
#define BEDROCK_II_LLP_ERROR_MONITOR                 0x400130 /* established */

/* hub_error_clear_400138: rw64, reset unknown; census: 7 sites, 4 routines */
#define BEDROCK_HUB_ERROR_CLEAR_400138               0x400138 /* established */

/* hub_piomap_alloc: rw64, reset unknown; census: 5 sites, 4 routines */
#define BEDROCK_HUB_PIOMAP_ALLOC                     0x400160 /* established */

/* mlreset_400190: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_MLRESET_400190                       0x400190 /* established */

/* hub_error_clear_400198: rw64, reset unknown; census: 7 sites, 4 routines */
#define BEDROCK_HUB_ERROR_CLEAR_400198               0x400198 /* established */

/* bte_error_handler: rw64, reset unknown; census: 4 sites, 3 routines */
#define BEDROCK_BTE_ERROR_HANDLER                    0x4001e8 /* established */

/* sub_3d1d8: rw64, reset 0x0; census: 4 sites, 2 routines (w); census: 5 sites,
 * 4 routines (rw, indexed) */
#define BEDROCK_SUB_3D1D8                            0x4001f8 /* established */

/* sub_3dbbc: rw64, reset unknown; census: 5 sites, 3 routines */
#define BEDROCK_SUB_3DBBC                            0x400200 /* established */

/* bte_error_handler_400220: rw64, reset unknown; census: 2 sites, 1 routines */
#define BEDROCK_BTE_ERROR_HANDLER_400220             0x400220 /* established */

/* bte_error_handler_400228: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_BTE_ERROR_HANDLER_400228             0x400228 /* established */

/* hub_error_devenable: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_HUB_ERROR_DEVENABLE                  0x4002c8 /* established */

/* hub_widget_reset: rw64, reset unknown; census: 2 sites, 1 routines */
#define BEDROCK_HUB_WIDGET_RESET                     0x400308 /* established */

/* hub_widget_reset_400388: rw64, reset unknown; census: 3 sites, 2 routines */
#define BEDROCK_HUB_WIDGET_RESET_400388              0x400388 /* established */

/* hubiio_crb_free: rw64, reset unknown; census: 3 sites, 1 routines */
#define BEDROCK_HUBIIO_CRB_FREE                      0x400390 /* established */

/* per_hub_init_4003a8: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PER_HUB_INIT_4003A8                  0x4003a8 /* established */

/* bte_crb_error_handler: rw64, reset unknown; census: 7 sites, 1 routines */
#define BEDROCK_BTE_CRB_ERROR_HANDLER                0x4003b0 /* established */

/* per_hub_init_4003b8: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PER_HUB_INIT_4003B8                  0x4003b8 /* established */

/* per_hub_init_4003c0: w64, reset unknown; census: 2 sites, 1 routines */
#define BEDROCK_PER_HUB_INIT_4003C0                  0x4003c0 /* established */

/* hubiio_crb_free_400400: rw64, reset unknown; census: 8 sites, 6 routines */
#define BEDROCK_HUBIIO_CRB_FREE_400400               0x400400 /* established */

/* hubiio_crb_error_handler: r64, reset unknown; census: 3 sites, 3 routines */
#define BEDROCK_HUBIIO_CRB_ERROR_HANDLER             0x400408 /* established */

/* hubiio_crb_error_handler_400410: r64, reset unknown; census: 3 sites, 3
 * routines */
#define BEDROCK_HUBIIO_CRB_ERROR_HANDLER_400410      0x400410 /* established */

/* dump_crb: r64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_DUMP_CRB                             0x400418 /* established */

/* io_perf_start_count: rw64, reset unknown; census: 4 sites, 2 routines */
#define BEDROCK_IO_PERF_START_COUNT                  0x430000 /* established */

/* io_perf_start_count_430008: r64, reset unknown; census: 2 sites, 2 routines
 */
#define BEDROCK_IO_PERF_START_COUNT_430008           0x430008 /* established */

/* sub_1bcf0_600000: r64, reset 0x23012049; census: 16 sites, 13 routines (r);
 * census: 1 sites, 1 routines (r, indexed) */
#define BEDROCK_SUB_1BCF0_600000                     0x600000 /* established */

/* part_init_node_604000: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PART_INIT_NODE_604000                0x604000 /* established */

/* part_init_node_604010: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PART_INIT_NODE_604010                0x604010 /* established */

/* sub_1bcf0_604020: rw64, reset 0xfffffffffffffff; census: 1 sites, 1 routines
 * (r); census: 4 sites, 4 routines (w, indexed) */
#define BEDROCK_SUB_1BCF0_604020                     0x604020 /* established */

/* sub_1bcf0_604028: r64, reset 0x0; census: 1 sites, 1 routines */
#define BEDROCK_SUB_1BCF0_604028                     0x604028 /* established */

/* nic_access_hub: rw64, reset unknown; census: 6 sites, 1 routines */
#define BEDROCK_NIC_ACCESS_HUB                       0x604030 /* established */

/* bte_error_handler_604040: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_BTE_ERROR_HANDLER_604040             0x604040 /* established */

/* hub_error_clear_604048: w64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_HUB_ERROR_CLEAR_604048               0x604048 /* established */

/* hub_error_clear_604050: w64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_HUB_ERROR_CLEAR_604050               0x604050 /* established */

/* bte_error_handler_604058: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_BTE_ERROR_HANDLER_604058             0x604058 /* established */

/* bte_error_handler_604060: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_BTE_ERROR_HANDLER_604060             0x604060 /* established */

/* sub_28e3c: rw64, reset 0x100000640; census: 67 sites, 36 routines */
#define BEDROCK_SUB_28E3C                            0x604200 /* established */

/* reg_608000: w64, reset 0x0; census: 1 sites, 1 routines */
#define BEDROCK_REG_608000                           0x608000 /* established */

/* reg_608008: rw64, reset 0x0; census: 17 sites, 5 routines */
#define BEDROCK_REG_608008                           0x608008 /* established */

/* reg_608010: rw64, reset 0x0; census: 3 sites, 1 routines (rw); census: 2
 * sites, 1 routines (w, indexed) */
#define BEDROCK_REG_608010                           0x608010 /* established */

/* vector_write_node: rw64, reset unknown; census: 6 sites, 2 routines */
#define BEDROCK_VECTOR_WRITE_NODE                    0x60c000 /* established */

/* vector_write_node_60c008: w64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_VECTOR_WRITE_NODE_60C008             0x60c008 /* established */

/* vector_write_node_60c010: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_VECTOR_WRITE_NODE_60C010             0x60c010 /* established */

/* vector_write_node_60c020: r64, reset unknown; census: 4 sites, 2 routines */
#define BEDROCK_VECTOR_WRITE_NODE_60C020             0x60c020 /* established */

/* vector_read_node: rw64, reset unknown; census: 2 sites, 1 routines */
#define BEDROCK_VECTOR_READ_NODE                     0x60c030 /* established */

/* vector_write_node_60c038: r64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_VECTOR_WRITE_NODE_60C038             0x60c038 /* established */

/* sub_11984: r64, reset 0x0; census: 2 sites, 2 routines (r); census: 4 sites,
 * 3 routines (r, indexed) */
#define BEDROCK_SUB_11984                            0x680000 /* established */

/* sub_10c0: w64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_SUB_10C0                             0x680008 /* established */

/* sub_10c0_680010: rw64, reset 0x0; census: 2 sites, 2 routines (w); census: 3
 * sites, 2 routines (r, indexed) */
#define BEDROCK_SUB_10C0_680010                      0x680010 /* established */

/* sub_18a24: rw64, reset unknown; census: 8 sites, 4 routines */
#define BEDROCK_SUB_18A24                            0x680100 /* established */

/* sub_18a24_680108: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_SUB_18A24_680108                     0x680108 /* established */

/* sub_18a24_680110: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_SUB_18A24_680110                     0x680110 /* established */

/* sub_18a24_680118: r64, reset 0x0; census: 1 sites, 1 routines */
#define BEDROCK_SUB_18A24_680118                     0x680118 /* established */

/* ni_llp_error_monitor: r64, reset 0x0; census: 1 sites, 1 routines (r);
 * census: 13 sites, 6 routines (r, indexed) */
#define BEDROCK_NI_LLP_ERROR_MONITOR                 0x680120 /* established */

/* part_discovery: r64, reset 0x0; census: 2 sites, 1 routines (r); census: 3
 * sites, 1 routines (r, indexed) */
#define BEDROCK_PART_DISCOVERY                       0x681000 /* established */

/* part_discovery_681008: r64, reset 0x0; census: 1 sites, 1 routines */
#define BEDROCK_PART_DISCOVERY_681008                0x681008 /* established */

/* part_discovery_681010: r64, reset 0x0; census: 1 sites, 1 routines */
#define BEDROCK_PART_DISCOVERY_681010                0x681010 /* established */

/* part_discovery_681018: r64, reset 0x0; census: 1 sites, 1 routines */
#define BEDROCK_PART_DISCOVERY_681018                0x681018 /* established */

/* part_discovery_682000: r64, reset 0x0; census: 1 sites, 1 routines (r);
 * census: 2 sites, 1 routines (r, indexed) */
#define BEDROCK_PART_DISCOVERY_682000                0x682000 /* established */

/* part_discovery_682008: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PART_DISCOVERY_682008                0x682008 /* established */

/* hub_error_clear_700120: w64, reset unknown; census: 2 sites, 1 routines */
#define BEDROCK_HUB_ERROR_CLEAR_700120               0x700120 /* established */

/* sub_1bcf0_780000: rw64, reset 0xffffffffffffffff; census: 1 sites, 1 routines
 * (r); census: 3 sites, 3 routines (rw, indexed) */
#define BEDROCK_SUB_1BCF0_780000                     0x780000 /* established */

/* mdir_xlate_addr_mem: rw64, reset unknown; census: 3 sites, 3 routines (r);
 * census: 4 sites, 3 routines (rw, indexed) */
#define BEDROCK_MDIR_XLATE_ADDR_MEM                  0x780008 /* established */

/* fetchop_flush: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_FETCHOP_FLUSH                        0x780020 /* established */

/* fetchop_flush_780028: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_FETCHOP_FLUSH_780028                 0x780028 /* established */

/* log_md_errors: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_LOG_MD_ERRORS                        0x780040 /* established */

/* hub_error_clear_780058: r64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_HUB_ERROR_CLEAR_780058               0x780058 /* established */

/* reg_790010: w64, reset 0x0; census: 2 sites, 2 routines */
#define BEDROCK_REG_790010                           0x790010 /* established */

/* reg_7a0000: r64, reset 0x800; census: 1 sites, 1 routines */
#define BEDROCK_REG_7A0000                           0x7a0000 /* established */

/* reg_7a0008: rw64, reset 0xffffffffffff; census: 2 sites, 1 routines (rw);
 * census: 2 sites, 1 routines (rw, indexed) */
#define BEDROCK_REG_7A0008                           0x7a0008 /* established */

/* doacvec: rw64, reset 0x0; census: 1 sites, 1 routines (r); census: 2 sites, 2
 * routines (w, indexed) */
#define BEDROCK_DOACVEC                              0x7a0038 /* established */

/* show_dir_state: r64, reset unknown; census: 30 sites, 18 routines */
#define BEDROCK_SHOW_DIR_STATE                       0x7c0000 /* established */

/* memerror_sbe_intr: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_MEMERROR_SBE_INTR                    0x7c0010 /* established */

/* reg_7c0018: r64, reset 0x0; census: 1 sites, 1 routines (r); census: 4 sites,
 * 3 routines (r, indexed) */
#define BEDROCK_REG_7C0018                           0x7c0018 /* established */

/* hub_error_clear_7c0028: r64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_HUB_ERROR_CLEAR_7C0028               0x7c0028 /* established */

/* migr_effthreshold_diff: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_MIGR_EFFTHRESHOLD_DIFF               0x7c0040 /* established */

/* sub_1242c: rw64, reset unknown; census: 2 sites, 1 routines */
#define BEDROCK_SUB_1242C                            0x7c0050 /* established */

/* memerror_sbe_intr_7e0010: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_MEMERROR_SBE_INTR_7E0010             0x7e0010 /* established */

/* reg_7e0018: r64, reset 0x0; census: 1 sites, 1 routines (r); census: 5 sites,
 * 3 routines (r, indexed) */
#define BEDROCK_REG_7E0018                           0x7e0018 /* established */

/* boot_space_off_000064: r32, space bedrock_boot_space, reset unknown; census:
 * 2 sites, 1 routines */
#define BEDROCK_BOOT_SPACE_OFF_000064                0x000064 /* established */

/* boot_space_nic_get_phase_bits: r64, space bedrock_boot_space, reset unknown;
 * census: 2 sites, 2 routines */
#define BEDROCK_BOOT_SPACE_NIC_GET_PHASE_BITS        0x000078 /* established */

/* boot_space_off_000080: r64, space bedrock_boot_space, reset unknown; census:
 * 1 sites, 1 routines */
#define BEDROCK_BOOT_SPACE_OFF_000080                0x000080 /* established */

/* boot_space_off_00008c: r32, space bedrock_boot_space, reset unknown; census:
 * 1 sites, 1 routines */
#define BEDROCK_BOOT_SPACE_OFF_00008C                0x00008c /* established */

/* boot_space_off_00009c: r32, space bedrock_boot_space, reset unknown; census:
 * 1 sites, 1 routines */
#define BEDROCK_BOOT_SPACE_OFF_00009C                0x00009c /* established */

/* boot_space_cpuprom_detailed_inventory_info_add: r32, space
 * bedrock_boot_space, reset unknown; census: 2 sites, 2 routines */
/* established */
#define BEDROCK_BOOT_SPACE_CPUPROM_DETAILED_INVENTORY_INFO_ADD 0x0000a0

/* boot_space_cpuprom_detailed_inventory_info_add_a4: r32, space
 * bedrock_boot_space, reset unknown; census: 2 sites, 2 routines */
/* established */
#define BEDROCK_BOOT_SPACE_CPUPROM_DETAILED_INVENTORY_INFO_ADD_A4 0x0000a4

#define BEDROCK_BOOT_SPACE_OFF_000064_B_15_0         0xffffu /* inferred */
#define BEDROCK_BOOT_SPACE_OFF_000064_B_8_0          0x1ffu /* inferred */
#define BEDROCK_BTE_CRB_ERROR_HANDLER_V_800          0x800u /* inferred */
#define BEDROCK_BTE_ERROR_HANDLER_B_0                0x1u /* inferred */
#define BEDROCK_BTE_ERROR_HANDLER_B_4                0x10u /* inferred */
#define BEDROCK_BTE_ERROR_HANDLER_B_4_0              0x11u /* inferred */
#define BEDROCK_BTE_ERROR_HANDLER_B_8                0x100u /* inferred */
#define BEDROCK_BTE_ERROR_HANDLER_V_101              0x101u /* inferred */
#define BEDROCK_DOACVEC_B_0                          0x1u /* inferred */
#define BEDROCK_HUBIIO_CRB_ERROR_HANDLER_B_1_0       0x3u /* inferred */
#define BEDROCK_HUBIIO_CRB_FREE_400400_B_0           0x1u /* inferred */
#define BEDROCK_HUBIIO_CRB_FREE_400400_B_2_0         0x7u /* inferred */
#define BEDROCK_HUBIIO_CRB_FREE_400400_B_3_0         0xfu /* inferred */
#define BEDROCK_HUBIIO_CRB_FREE_400400_B_4_0         0x1fu /* inferred */
#define BEDROCK_HUBIIO_CRB_FREE_B_4                  0x10u /* inferred */
#define BEDROCK_HUBIIO_CRB_FREE_V_10                 0x10u /* inferred */
#define BEDROCK_HUBPI_EINT_HANDLER_4C8_B_7_0         0xffu /* inferred */
#define BEDROCK_HUB_ERROR_CLEAR_400138_V_1000000     0x1000000u /* inferred */
#define BEDROCK_HUB_PIOMAP_ALLOC_B_3_0               0xfu /* inferred */
#define BEDROCK_HUB_PIOMAP_ALLOC_B_4_0               0x1fu /* inferred */
#define BEDROCK_HUB_PIOMAP_ALLOC_B_7_0               0xffu /* inferred */
#define BEDROCK_HUB_PIOMAP_ALLOC_V_300               0x300u /* inferred */
#define BEDROCK_HUB_WIDGET_ID_B_3_0                  0xfu /* inferred */
#define BEDROCK_HUB_WIDGET_RESET_400388_B_4          0x10u /* inferred */
#define BEDROCK_HUB_WIDGET_RESET_B_7_0               0xffu /* inferred */
#define BEDROCK_II_LLP_ERROR_MONITOR_B_15_0          0xffffu /* inferred */
#define BEDROCK_MDIR_XLATE_ADDR_MEM_B_1_0            0x3u /* inferred */
#define BEDROCK_MEMORY_ISCALIAS_V_1                  0x1u /* inferred */
#define BEDROCK_NIC_ACCESS_HUB_B_0                   0x1u /* inferred */
#define BEDROCK_NIC_ACCESS_HUB_B_1                   0x2u /* inferred */
#define BEDROCK_NI_LLP_ERROR_MONITOR_B_3_0           0xfu /* inferred */
#define BEDROCK_NI_LLP_ERROR_MONITOR_B_7_0           0xffu /* inferred */
#define BEDROCK_PER_HUB_INIT_4003A8_V_F0             0xf0u /* inferred */
#define BEDROCK_PER_HUB_INIT_4003B8_V_FF             0xffu /* inferred */
#define BEDROCK_PER_HUB_INIT_V_200000                0x200000u /* inferred */
#define BEDROCK_REG_400110_V_FF01                    0xff01u /* inferred */
#define BEDROCK_REG_400128_B_1                       0x2u /* inferred */
#define BEDROCK_REG_400128_B_10_0                    0x7ffu /* inferred */
#define BEDROCK_REG_400128_B_13                      0x2000u /* inferred */
#define BEDROCK_REG_400128_V_100                     0x100u /* inferred */
#define BEDROCK_REG_608008_V_7F80000                 0x7f80000u /* inferred */
#define BEDROCK_REG_608010_B_8                       0x100u /* inferred */
#define BEDROCK_REG_608010_V_7                       0x7u /* inferred */
#define BEDROCK_REG_7A0000_B_11_0                    0xfffu /* inferred */
#define BEDROCK_REG_7E0018_B_0                       0x1u /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_1                   0x1u /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_2                   0x2u /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_2A                  0x2au /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_2B                  0x2bu /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_3                   0x3u /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_35                  0x35u /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_36                  0x36u /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_4                   0x4u /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_5                   0x5u /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_5D                  0x5du /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_5E                  0x5eu /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_5F                  0x5fu /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_60                  0x60u /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_81                  0x81u /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_83                  0x83u /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_84                  0x84u /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_A                   0xau /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_B                   0xbu /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_B4                  0xb4u /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_C                   0xcu /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_E                   0xeu /* inferred */
#define BEDROCK_SET_TIMER_INTR_V_F                   0xfu /* inferred */
#define BEDROCK_SHOW_DIR_STATE_B_0                   0x1u /* inferred */
#define BEDROCK_SUB_10C0_680010_V_1                  0x1u /* inferred */
#define BEDROCK_SUB_11984_B_0                        0x1u /* inferred */
#define BEDROCK_SUB_11984_B_1                        0x2u /* inferred */
#define BEDROCK_SUB_11984_B_2_1                      0x6u /* inferred */
#define BEDROCK_SUB_1BCF0_200090_V_100               0x100u /* inferred */
#define BEDROCK_SUB_1BCF0_200090_V_64                0x64u /* inferred */
#define BEDROCK_SUB_1BCF0_600000_B_1_0               0x3u /* inferred */
#define BEDROCK_SUB_1BCF0_600000_B_3_0               0xfu /* inferred */
#define BEDROCK_SUB_1BCF0_600000_B_6_0               0x7fu /* inferred */
#define BEDROCK_SUB_1BCF0_600000_B_7_0               0xffu /* inferred */
#define BEDROCK_SUB_1BCF0_B_0                        0x1u /* inferred */
#define BEDROCK_SUB_1BCF0_B_1                        0x2u /* inferred */
#define BEDROCK_SUB_1BCF0_V_CAFE                     0xcafeu /* inferred */
#define BEDROCK_SUB_200F0_B_4                        0x10u /* inferred */
#define BEDROCK_SUB_20250_B_0                        0x1u /* inferred */
#define BEDROCK_SUB_20EE0_B_0                        0x1u /* inferred */
#define BEDROCK_SUB_20EE0_V_100                      0x100u /* inferred */
#define BEDROCK_SUB_20EE0_V_40                       0x40u /* inferred */
#define BEDROCK_SUB_20EE0_V_64                       0x64u /* inferred */
#define BEDROCK_SUB_20EE0_V_6B                       0x6bu /* inferred */
#define BEDROCK_SUB_20EE0_V_7                        0x7u /* inferred */
#define BEDROCK_SUB_28E3C_B_13_4                     0x3ff0u /* inferred */
#define BEDROCK_SUB_28E3C_B_9_0                      0x3ffu /* inferred */
#define BEDROCK_SUB_3D1D8_V_1                        0x1u /* inferred */
#define BEDROCK_SUB_3D1D8_V_10000                    0x10000u /* inferred */
#define BEDROCK_SUB_3D1D8_V_20000                    0x20000u /* inferred */
#define BEDROCK_SUB_3D1D8_V_FF0000                   0xff0000u /* inferred */
#define BEDROCK_SUB_3D1D8_V_FFFF                     0xffffu /* inferred */

#endif /* BEDROCK_GEN_H */
