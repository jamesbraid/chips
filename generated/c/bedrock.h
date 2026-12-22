/* generated from devices/bedrock/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 d653116c99e92fc5bfb3ce155cefb604186c477ea33475216ea29e20ceaa1cd6 */
/* Bedrock (node controller), Origin 3000 family */
#ifndef BEDROCK_GEN_H
#define BEDROCK_GEN_H

#include <stdint.h>


/* pi_cpu_protect: rw64, reset unknown; census: 19 sites, 16 routines */
#define BEDROCK_PI_CPU_PROTECT                       0x000000 /* established */

/* pi_io_protect: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI_IO_PROTECT                        0x000010 /* established */

/* pi_region_present: rw64, reset 0xffffffffffffffff; census: 1 sites, 1
 * routines (r); census: 8 sites, 5 routines (rw, indexed) */
#define BEDROCK_PI_REGION_PRESENT                    0x000018 /* established */

/* pi_cpu_num: rw64, reset 0x0; census: 115 sites, 24 routines (rw); census: 1
 * sites, 1 routines (r, indexed) */
#define BEDROCK_PI_CPU_NUM                           0x000020 /* established */

/* pi_calias_size: rw64, reset unknown; census: 3 sites, 3 routines (rw);
 * census: 2 sites, 2 routines (rw, indexed) */
#define BEDROCK_PI_CALIAS_SIZE                       0x000028 /* established */

/* pi_crb_scale_factor: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI_CRB_SCALE_FACTOR                  0x000038 /* established */

/* pi_cpu_present_a: r64, reset 0x0; census: 2 sites, 1 routines (r); census: 1
 * sites, 1 routines (r); census: 2 sites, 1 routines (r, indexed) */
#define BEDROCK_PI_CPU_PRESENT_A                     0x000040 /* established */

/* pi_cpu_present_b: r64, reset unknown; census: 1 sites, 1 routines (r);
 * census: 2 sites, 1 routines (r, indexed) */
#define BEDROCK_PI_CPU_PRESENT_B                     0x000048 /* established */

/* pi_cpu_enable_a: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI_CPU_ENABLE_A                      0x000050 /* established */

/* pi_cpu_enable_b: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI_CPU_ENABLE_B                      0x000058 /* established */

/* pi_int_pend_mod: w64, reset unknown; census: 9 sites, 7 routines (w); census:
 * 9 sites, 8 routines (w, indexed) */
#define BEDROCK_PI_INT_PEND_MOD                      0x000090 /* established */

/* pi_int_pend0: r64, reset 0x0; census: 12 sites, 7 routines (r); census: 3
 * sites, 2 routines (r, indexed) */
#define BEDROCK_PI_INT_PEND0                         0x000098 /* established */

/* pi_int_pend1: r64, reset 0x0; census: 5 sites, 3 routines (r); census: 2
 * sites, 2 routines (r, indexed) */
#define BEDROCK_PI_INT_PEND1                         0x0000a0 /* established */

/* pi_int_mask0_a: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI_INT_MASK0_A                       0x0000a8 /* established */

/* pi_int_mask1_a: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI_INT_MASK1_A                       0x0000b0 /* established */

/* pi_int_mask0_b: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI_INT_MASK0_B                       0x0000b8 /* established */

/* pi_int_mask1_b: rw64, reset unknown; census: 5 sites, 2 routines */
#define BEDROCK_PI_INT_MASK1_B                       0x0000c0 /* established */

/* pi_cc_pend_set_a: w64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_PI_CC_PEND_SET_A                     0x0000c8 /* established */

/* pi_cc_pend_set_b: w64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_PI_CC_PEND_SET_B                     0x0000d0 /* established */

/* pi_cc_mask: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI_CC_MASK                           0x0000e8 /* established */

/* pi_int_pend1_remap: rw64, reset unknown; census: 2 sites, 1 routines */
#define BEDROCK_PI_INT_PEND1_REMAP                   0x0000f0 /* established */

/* pi_rt_compare_a: w64, reset 0x0; census: 24 sites, 2 routines (w, indexed);
 * census: 3 sites, 3 routines (w, indexed) */
#define BEDROCK_PI_RT_COMPARE_A                      0x000108 /* established */

/* pi_rt_compare_b: w64, reset unknown; census: 3 sites, 3 routines */
#define BEDROCK_PI_RT_COMPARE_B                      0x000110 /* established */

/* pi_profile_compare: w64, reset 0x0; census: 2 sites, 2 routines */
#define BEDROCK_PI_PROFILE_COMPARE                   0x000118 /* established */

/* pi_rt_int_pend_a: w64, reset 0x0; census: 1 sites, 1 routines */
#define BEDROCK_PI_RT_INT_PEND_A                     0x000120 /* established */

/* pi_rt_int_pend_b: w64, reset 0x0; census: 1 sites, 1 routines */
#define BEDROCK_PI_RT_INT_PEND_B                     0x000128 /* established */

/* pi_prof_int_pend_a: w64, reset 0x0; census: 1 sites, 1 routines */
#define BEDROCK_PI_PROF_INT_PEND_A                   0x000130 /* established */

/* pi_prof_int_pend_b: w64, reset 0x0; census: 1 sites, 1 routines */
#define BEDROCK_PI_PROF_INT_PEND_B                   0x000138 /* established */

/* pi_rt_int_en_a: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI_RT_INT_EN_A                       0x000140 /* established */

/* pi_rt_int_en_b: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI_RT_INT_EN_B                       0x000148 /* established */

/* pi_prof_int_en_a: w64, reset 0x0; census: 2 sites, 2 routines (w); census: 1
 * sites, 1 routines (w, indexed) */
#define BEDROCK_PI_PROF_INT_EN_A                     0x000150 /* established */

/* pi_prof_int_en_b: w64, reset 0x0; census: 2 sites, 2 routines (w); census: 1
 * sites, 1 routines (w, indexed) */
#define BEDROCK_PI_PROF_INT_EN_B                     0x000158 /* established */

/* pi_err_int_pend: rw64, reset unknown; census: 14 sites, 4 routines (rw);
 * census: 3 sites, 2 routines (rw, indexed) */
#define BEDROCK_PI_ERR_INT_PEND                      0x000400 /* established */

/* pi_err_int_mask_a: rw64, reset 0x0; census: 10 sites, 6 routines (rw);
 * census: 5 sites, 1 routines (rw, indexed) */
#define BEDROCK_PI_ERR_INT_MASK_A                    0x000408 /* established */

/* pi_err_int_mask_b: rw64, reset 0x0; census: 10 sites, 6 routines (rw);
 * census: 5 sites, 1 routines (rw, indexed) */
#define BEDROCK_PI_ERR_INT_MASK_B                    0x000410 /* established */

/* pi_err_stack_addr_a: r64, reset 0x0; census: 1 sites, 1 routines (r); census:
 * 1 sites, 1 routines (r, indexed) */
#define BEDROCK_PI_ERR_STACK_ADDR_A                  0x000418 /* established */

/* pi_err_stack_addr_b: r64, reset 0x0; census: 2 sites, 2 routines (r); census:
 * 1 sites, 1 routines (r, indexed) */
#define BEDROCK_PI_ERR_STACK_ADDR_B                  0x000420 /* established */

/* pi_err_stack_size: r64, reset unknown; census: 6 sites, 3 routines */
#define BEDROCK_PI_ERR_STACK_SIZE                    0x000428 /* established */

/* pi_err_status0_a: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI_ERR_STATUS0_A                     0x000430 /* established */

/* pi_err_status0_a_clr: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI_ERR_STATUS0_A_CLR                 0x000438 /* established */

/* pi_err_status1_a: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI_ERR_STATUS1_A                     0x000440 /* established */

/* pi_err_status1_a_clr: w64, reset unknown; census: 1 sites, 1 routines (w);
 * census: 1 sites, 1 routines (w, indexed) */
#define BEDROCK_PI_ERR_STATUS1_A_CLR                 0x000448 /* established */

/* pi_err_status0_b: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI_ERR_STATUS0_B                     0x000450 /* established */

/* pi_err_status0_b_clr: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI_ERR_STATUS0_B_CLR                 0x000458 /* established */

/* pi_err_status1_b: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI_ERR_STATUS1_B                     0x000460 /* established */

/* pi_err_status1_b_clr: w64, reset unknown; census: 1 sites, 1 routines (w);
 * census: 1 sites, 1 routines (w, indexed) */
#define BEDROCK_PI_ERR_STATUS1_B_CLR                 0x000468 /* established */

/* pi_spurious_hdr_0: rw64, reset unknown; census: 2 sites, 1 routines (rw);
 * census: 1 sites, 1 routines (w, indexed) */
#define BEDROCK_PI_SPURIOUS_HDR_0                    0x0004c8 /* established */

/* pi_spurious_hdr_1: rw64, reset unknown; census: 2 sites, 1 routines (rw);
 * census: 1 sites, 1 routines (w, indexed) */
#define BEDROCK_PI_SPURIOUS_HDR_1                    0x0004d0 /* established */

/* pi_rt_counter: rw64, reset 0x0; census: 103 sites, 56 routines */
#define BEDROCK_PI_RT_COUNTER                        0x030100 /* established */

/* pi1_cpu_protect: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_CPU_PROTECT                      0x200000 /* established */

/* pi1_io_protect: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_IO_PROTECT                       0x200010 /* established */

/* pi1_region_present: w64, reset unknown; census: 5 sites, 5 routines */
#define BEDROCK_PI1_REGION_PRESENT                   0x200018 /* established */

/* pi1_calias_size: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_CALIAS_SIZE                      0x200028 /* established */

/* pi1_crb_scale_factor: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_CRB_SCALE_FACTOR                 0x200038 /* established */

/* pi1_cpu_present_a: r64, reset unknown; census: 2 sites, 1 routines */
#define BEDROCK_PI1_CPU_PRESENT_A                    0x200040 /* established */

/* pi1_cpu_present_b: r64, reset unknown; census: 2 sites, 1 routines */
#define BEDROCK_PI1_CPU_PRESENT_B                    0x200048 /* established */

/* pi1_cpu_enable_a: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_CPU_ENABLE_A                     0x200050 /* established */

/* pi1_cpu_enable_b: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_CPU_ENABLE_B                     0x200058 /* established */

/* pi1_int_pend_mod: w64, reset unknown; census: 7 sites, 6 routines */
#define BEDROCK_PI1_INT_PEND_MOD                     0x200090 /* established */

/* pi1_int_pend0: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_INT_PEND0                        0x200098 /* established */

/* pi1_int_mask0_a: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_INT_MASK0_A                      0x2000a8 /* established */

/* pi1_int_mask1_a: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_INT_MASK1_A                      0x2000b0 /* established */

/* pi1_int_mask0_b: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_INT_MASK0_B                      0x2000b8 /* established */

/* pi1_int_mask1_b: rw64, reset unknown; census: 5 sites, 2 routines */
#define BEDROCK_PI1_INT_MASK1_B                      0x2000c0 /* established */

/* pi1_cc_mask: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_CC_MASK                          0x2000e8 /* established */

/* pi1_int_pend1_remap: rw64, reset unknown; census: 2 sites, 1 routines */
#define BEDROCK_PI1_INT_PEND1_REMAP                  0x2000f0 /* established */

/* pi1_rt_compare_a: w64, reset unknown; census: 3 sites, 3 routines */
#define BEDROCK_PI1_RT_COMPARE_A                     0x200108 /* established */

/* pi1_rt_compare_b: w64, reset unknown; census: 3 sites, 3 routines */
#define BEDROCK_PI1_RT_COMPARE_B                     0x200110 /* established */

/* pi1_rt_int_en_a: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_RT_INT_EN_A                      0x200140 /* established */

/* pi1_rt_int_en_b: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_RT_INT_EN_B                      0x200148 /* established */

/* pi1_prof_int_en_a: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_PROF_INT_EN_A                    0x200150 /* established */

/* pi1_prof_int_en_b: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_PROF_INT_EN_B                    0x200158 /* established */

/* pi1_err_int_pend: rw64, reset unknown; census: 3 sites, 2 routines */
#define BEDROCK_PI1_ERR_INT_PEND                     0x200400 /* established */

/* pi1_err_int_mask_a: rw64, reset unknown; census: 5 sites, 1 routines */
#define BEDROCK_PI1_ERR_INT_MASK_A                   0x200408 /* established */

/* pi1_err_int_mask_b: rw64, reset unknown; census: 5 sites, 1 routines */
#define BEDROCK_PI1_ERR_INT_MASK_B                   0x200410 /* established */

/* pi1_err_stack_addr_a: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_ERR_STACK_ADDR_A                 0x200418 /* established */

/* pi1_err_stack_addr_b: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_ERR_STACK_ADDR_B                 0x200420 /* established */

/* pi1_err_stack_size: r64, reset unknown; census: 4 sites, 2 routines */
#define BEDROCK_PI1_ERR_STACK_SIZE                   0x200428 /* established */

/* pi1_err_status0_a_clr: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_ERR_STATUS0_A_CLR                0x200438 /* established */

/* pi1_err_status1_a_clr: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_ERR_STATUS1_A_CLR                0x200448 /* established */

/* pi1_err_status0_b_clr: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_ERR_STATUS0_B_CLR                0x200458 /* established */

/* pi1_err_status1_b_clr: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_ERR_STATUS1_B_CLR                0x200468 /* established */

/* pi1_spurious_hdr_0: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_SPURIOUS_HDR_0                   0x2004c8 /* established */

/* pi1_spurious_hdr_1: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_PI1_SPURIOUS_HDR_1                   0x2004d0 /* established */

/* reg_210000: w64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_REG_210000                           0x210000 /* established */

/* ii_widget_status: r64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_II_WIDGET_STATUS                     0x400008 /* established */

/* ii_widget_control: r64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_II_WIDGET_CONTROL                    0x400020 /* established */

/* ii_outbound_widget_access: rw64, reset 0x0; census: 1 sites, 1 routines (w);
 * census: 6 sites, 3 routines (rw, indexed) */
#define BEDROCK_II_OUTBOUND_WIDGET_ACCESS            0x400110 /* established */

/* ii_inbound_widget_access: r64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_II_INBOUND_WIDGET_ACCESS             0x400118 /* established */

/* ii_inbound_device_error_mask: rw64, reset unknown; census: 5 sites, 3
 * routines */
#define BEDROCK_II_INBOUND_DEVICE_ERROR_MASK         0x400120 /* established */

/* ii_link_control: rw64, reset 0x3fc03ff040a; census: 3 sites, 1 routines (rw);
 * census: 6 sites, 5 routines (rw, indexed) */
#define BEDROCK_II_LINK_CONTROL                      0x400128 /* established */

/* ii_llp_log: rw64, reset 0x0; census: 2 sites, 1 routines (rw); census: 3
 * sites, 2 routines (rw, indexed) */
#define BEDROCK_II_LLP_LOG                           0x400130 /* established */

/* ii_interrupt_destination: rw64, reset unknown; census: 7 sites, 4 routines */
#define BEDROCK_II_INTERRUPT_DESTINATION             0x400138 /* established */

/* ii_translation_table_entry_1: rw64, reset unknown; census: 5 sites, 4
 * routines */
#define BEDROCK_II_TRANSLATION_TABLE_ENTRY_1         0x400160 /* established */

/* ii_translation_table_entry_7: w64, reset unknown; census: 1 sites, 1 routines
 */
#define BEDROCK_II_TRANSLATION_TABLE_ENTRY_7         0x400190 /* established */

/* ii_pio_request_buffer_w0: rw64, reset unknown; census: 7 sites, 4 routines */
#define BEDROCK_II_PIO_REQUEST_BUFFER_W0             0x400198 /* established */

/* ii_misc_error_mask: rw64, reset unknown; census: 4 sites, 3 routines */
#define BEDROCK_II_MISC_ERROR_MASK                   0x4001e8 /* established */

/* ii_error_clear: rw64, reset 0x0; census: 4 sites, 2 routines (w); census: 5
 * sites, 4 routines (rw, indexed) */
#define BEDROCK_II_ERROR_CLEAR                       0x4001f8 /* established */

/* ii_bte_global_control: rw64, reset unknown; census: 5 sites, 3 routines */
#define BEDROCK_II_BTE_GLOBAL_CONTROL                0x400200 /* established */

/* ii_incoming_error_header_1: rw64, reset unknown; census: 2 sites, 1 routines
 */
#define BEDROCK_II_INCOMING_ERROR_HEADER_1           0x400220 /* established */

/* ii_incoming_error_header_2: w64, reset unknown; census: 1 sites, 1 routines
 */
#define BEDROCK_II_INCOMING_ERROR_HEADER_2           0x400228 /* established */

/* reg_4002c8: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_REG_4002C8                           0x4002c8 /* established */

/* ii_pio_read_address: rw64, reset unknown; census: 2 sites, 1 routines */
#define BEDROCK_II_PIO_READ_ADDRESS                  0x400308 /* established */

/* ii_pio_deallocation: rw64, reset unknown; census: 3 sites, 2 routines */
#define BEDROCK_II_PIO_DEALLOCATION                  0x400388 /* established */

/* ii_crb_deallocation: rw64, reset unknown; census: 3 sites, 1 routines */
#define BEDROCK_II_CRB_DEALLOCATION                  0x400390 /* established */

/* ii_request_buffer_management: w64, reset unknown; census: 1 sites, 1 routines
 */
#define BEDROCK_II_REQUEST_BUFFER_MANAGEMENT         0x4003a8 /* established */

/* ii_request_buffer_control: rw64, reset unknown; census: 7 sites, 1 routines
 */
#define BEDROCK_II_REQUEST_BUFFER_CONTROL            0x4003b0 /* established */

/* ii_crb_timeout: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_II_CRB_TIMEOUT                       0x4003b8 /* established */

/* ii_crb_timeout_prescaler: w64, reset unknown; census: 2 sites, 1 routines */
#define BEDROCK_II_CRB_TIMEOUT_PRESCALER             0x4003c0 /* established */

/* ii_crb_a: rw64, reset unknown; census: 8 sites, 6 routines */
#define BEDROCK_II_CRB_A                             0x400400 /* established */

/* ii_crb_b: r64, reset unknown; census: 3 sites, 3 routines */
#define BEDROCK_II_CRB_B                             0x400408 /* established */

/* ii_crb_c: r64, reset unknown; census: 3 sites, 3 routines */
#define BEDROCK_II_CRB_C                             0x400410 /* established */

/* ii_crb_d: r64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_II_CRB_D                             0x400418 /* established */

/* ii_performance_control: rw64, reset unknown; census: 4 sites, 2 routines */
#define BEDROCK_II_PERFORMANCE_CONTROL               0x430000 /* established */

/* ii_performance_profiling: r64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_II_PERFORMANCE_PROFILING             0x430008 /* established */

/* lb_rev_id: r64, reset 0x23012049; census: 16 sites, 13 routines (r); census:
 * 1 sites, 1 routines (r, indexed) */
#define BEDROCK_LB_REV_ID                            0x600000 /* established */

/* lb_cpu_permission: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_LB_CPU_PERMISSION                    0x604000 /* established */

/* lb_io_permission: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_LB_IO_PERMISSION                     0x604010 /* established */

/* lb_region_present: rw64, reset 0xfffffffffffffff; census: 1 sites, 1 routines
 * (r); census: 4 sites, 4 routines (w, indexed) */
#define BEDROCK_LB_REGION_PRESENT                    0x604020 /* established */

/* lb_nodes_absent: r64, reset 0x0; census: 1 sites, 1 routines */
#define BEDROCK_LB_NODES_ABSENT                      0x604028 /* established */

/* lb_microlan_ctl: rw64, reset unknown; census: 6 sites, 1 routines */
#define BEDROCK_LB_MICROLAN_CTL                      0x604030 /* established */

/* lb_error_bits: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_LB_ERROR_BITS                        0x604040 /* established */

/* lb_error_mask_clr: w64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_LB_ERROR_MASK_CLR                    0x604048 /* established */

/* lb_error_hdr1: w64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_LB_ERROR_HDR1                        0x604050 /* established */

/* lb_error_hdr2: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_LB_ERROR_HDR2                        0x604058 /* established */

/* lb_error_data: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_LB_ERROR_DATA                        0x604060 /* established */

/* lb_rt_local_ctrl: rw64, reset 0x100000640; census: 67 sites, 36 routines */
#define BEDROCK_LB_RT_LOCAL_CTRL                     0x604200 /* established */

/* lb_scratch0: w64, reset 0x0; census: 1 sites, 1 routines */
#define BEDROCK_LB_SCRATCH0                          0x608000 /* established */

/* lb_scratch1: rw64, reset 0x0; census: 17 sites, 5 routines */
#define BEDROCK_LB_SCRATCH1                          0x608008 /* established */

/* lb_scratch2: rw64, reset 0x0; census: 3 sites, 1 routines (rw); census: 2
 * sites, 1 routines (w, indexed) */
#define BEDROCK_LB_SCRATCH2                          0x608010 /* established */

/* lb_vector_parms: rw64, reset unknown; census: 6 sites, 2 routines */
#define BEDROCK_LB_VECTOR_PARMS                      0x60c000 /* established */

/* lb_vector_route: w64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_LB_VECTOR_ROUTE                      0x60c008 /* established */

/* lb_vector_data: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_LB_VECTOR_DATA                       0x60c010 /* established */

/* lb_vector_status: r64, reset unknown; census: 4 sites, 2 routines */
#define BEDROCK_LB_VECTOR_STATUS                     0x60c020 /* established */

/* lb_vector_read_data: rw64, reset unknown; census: 2 sites, 1 routines */
#define BEDROCK_LB_VECTOR_READ_DATA                  0x60c030 /* established */

/* lb_vector_status_clear: r64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_LB_VECTOR_STATUS_CLEAR               0x60c038 /* established */

/* ni_port_status: r64, reset 0x0; census: 2 sites, 2 routines (r); census: 4
 * sites, 3 routines (r, indexed) */
#define BEDROCK_NI_PORT_STATUS                       0x680000 /* established */

/* ni_port_reset: w64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_NI_PORT_RESET                        0x680008 /* established */

/* ni_reset_enable: rw64, reset 0x0; census: 2 sites, 2 routines (w); census: 3
 * sites, 2 routines (r, indexed) */
#define BEDROCK_NI_RESET_ENABLE                      0x680010 /* established */

/* ni_port_errors: rw64, reset unknown; census: 8 sites, 4 routines */
#define BEDROCK_NI_PORT_ERRORS                       0x680100 /* established */

/* ni_port_header_a: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_NI_PORT_HEADER_A                     0x680108 /* established */

/* ni_port_header_b: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_NI_PORT_HEADER_B                     0x680110 /* established */

/* ni_port_sideband: r64, reset 0x0; census: 1 sites, 1 routines */
#define BEDROCK_NI_PORT_SIDEBAND                     0x680118 /* established */

/* ni_port_error_clear: r64, reset 0x0; census: 1 sites, 1 routines (r); census:
 * 13 sites, 6 routines (r, indexed) */
#define BEDROCK_NI_PORT_ERROR_CLEAR                  0x680120 /* established */

/* ni_local_table: r64, reset 0x0; census: 2 sites, 1 routines (r); census: 3
 * sites, 1 routines (r, indexed) */
#define BEDROCK_NI_LOCAL_TABLE                       0x681000 /* established */

/* ni_local_table_1: r64, reset 0x0; census: 1 sites, 1 routines */
#define BEDROCK_NI_LOCAL_TABLE_1                     0x681008 /* established */

/* ni_local_table_2: r64, reset 0x0; census: 1 sites, 1 routines */
#define BEDROCK_NI_LOCAL_TABLE_2                     0x681010 /* established */

/* ni_local_table_3: r64, reset 0x0; census: 1 sites, 1 routines */
#define BEDROCK_NI_LOCAL_TABLE_3                     0x681018 /* established */

/* ni_global_table: r64, reset 0x0; census: 1 sites, 1 routines (r); census: 2
 * sites, 1 routines (r, indexed) */
#define BEDROCK_NI_GLOBAL_TABLE                      0x682000 /* established */

/* reg_682008: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_REG_682008                           0x682008 /* established */

/* xb_poq0_error_clear: w64, reset unknown; census: 2 sites, 1 routines */
#define BEDROCK_XB_POQ0_ERROR_CLEAR                  0x700120 /* established */

/* md_current_cell: rw64, reset 0xffffffffffffffff; census: 1 sites, 1 routines
 * (r); census: 3 sites, 3 routines (rw, indexed) */
#define BEDROCK_MD_CURRENT_CELL                      0x780000 /* established */

/* md_memory_config: rw64, reset unknown; census: 3 sites, 3 routines (r);
 * census: 4 sites, 3 routines (rw, indexed) */
#define BEDROCK_MD_MEMORY_CONFIG                     0x780008 /* established */

/* md_fetchop_cache_status0: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_MD_FETCHOP_CACHE_STATUS0             0x780020 /* established */

/* md_fetchop_cache_status1: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_MD_FETCHOP_CACHE_STATUS1             0x780028 /* established */

/* md_misc_error0: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_MD_MISC_ERROR0                       0x780040 /* established */

/* md_misc_error1_clr: r64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_MD_MISC_ERROR1_CLR                   0x780058 /* established */

/* md_perf_counter0: w64, reset 0x0; census: 2 sites, 2 routines */
#define BEDROCK_MD_PERF_COUNTER0                     0x790010 /* established */

/* md_refresh_control: r64, reset 0x800; census: 1 sites, 1 routines */
#define BEDROCK_MD_REFRESH_CONTROL                   0x7a0000 /* established */

/* md_junk_bus_timing: rw64, reset 0xffffffffffff; census: 2 sites, 1 routines
 * (rw); census: 2 sites, 1 routines (rw, indexed) */
#define BEDROCK_MD_JUNK_BUS_TIMING                   0x7a0008 /* established */

/* md_self_test_data: rw64, reset 0x0; census: 1 sites, 1 routines (r); census:
 * 2 sites, 2 routines (w, indexed) */
#define BEDROCK_MD_SELF_TEST_DATA                    0x7a0038 /* established */

/* md_dir_config: r64, reset unknown; census: 30 sites, 18 routines */
#define BEDROCK_MD_DIR_CONFIG                        0x7c0000 /* established */

/* md_dir_error: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_MD_DIR_ERROR                         0x7c0010 /* established */

/* md_dir_error_clr: r64, reset 0x0; census: 1 sites, 1 routines (r); census: 4
 * sites, 3 routines (r, indexed) */
#define BEDROCK_MD_DIR_ERROR_CLR                     0x7c0018 /* established */

/* md_protocol_error_clr: r64, reset unknown; census: 2 sites, 2 routines */
#define BEDROCK_MD_PROTOCOL_ERROR_CLR                0x7c0028 /* established */

/* md_mig_diff_thresh: w64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_MD_MIG_DIFF_THRESH                   0x7c0040 /* established */

/* md_outgoing_request_queue_size: rw64, reset unknown; census: 2 sites, 1
 * routines */
#define BEDROCK_MD_OUTGOING_REQUEST_QUEUE_SIZE       0x7c0050 /* established */

/* md_mem_error: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_MD_MEM_ERROR                         0x7e0010 /* established */

/* md_mem_error_clr: r64, reset 0x0; census: 1 sites, 1 routines (r); census: 5
 * sites, 3 routines (r, indexed) */
#define BEDROCK_MD_MEM_ERROR_CLR                     0x7e0018 /* established */

/* boot_space_off_000064: r32, space bedrock_boot_space, reset unknown; census:
 * 2 sites, 1 routines */
#define BEDROCK_BOOT_SPACE_OFF_000064                0x000064 /* established */

/* boot_space_off_000078: r64, space bedrock_boot_space, reset unknown; census:
 * 2 sites, 2 routines */
#define BEDROCK_BOOT_SPACE_OFF_000078                0x000078 /* established */

/* boot_space_off_000080: r64, space bedrock_boot_space, reset unknown; census:
 * 1 sites, 1 routines */
#define BEDROCK_BOOT_SPACE_OFF_000080                0x000080 /* established */

/* boot_space_off_00008c: r32, space bedrock_boot_space, reset unknown; census:
 * 1 sites, 1 routines */
#define BEDROCK_BOOT_SPACE_OFF_00008C                0x00008c /* established */

/* boot_space_off_00009c: r32, space bedrock_boot_space, reset unknown; census:
 * 1 sites, 1 routines */
#define BEDROCK_BOOT_SPACE_OFF_00009C                0x00009c /* established */

/* boot_space_off_0000a0: r32, space bedrock_boot_space, reset unknown; census:
 * 2 sites, 2 routines */
#define BEDROCK_BOOT_SPACE_OFF_0000A0                0x0000a0 /* established */

/* boot_space_off_0000a4: r32, space bedrock_boot_space, reset unknown; census:
 * 2 sites, 2 routines */
#define BEDROCK_BOOT_SPACE_OFF_0000A4                0x0000a4 /* established */

#define BEDROCK_BOOT_SPACE_OFF_000064_B_15_0         0xffffu /* inferred */
#define BEDROCK_BOOT_SPACE_OFF_000064_B_8_0          0x1ffu /* inferred */
#define BEDROCK_II_CRB_A_B_0                         0x1u /* inferred */
#define BEDROCK_II_CRB_A_B_2_0                       0x7u /* inferred */
#define BEDROCK_II_CRB_A_B_3_0                       0xfu /* inferred */
#define BEDROCK_II_CRB_A_B_4_0                       0x1fu /* inferred */
#define BEDROCK_II_CRB_B_B_1_0                       0x3u /* inferred */
#define BEDROCK_II_CRB_DEALLOCATION_B_4              0x10u /* inferred */
#define BEDROCK_II_CRB_DEALLOCATION_V_10             0x10u /* inferred */
#define BEDROCK_II_CRB_TIMEOUT_V_FF                  0xffu /* inferred */
#define BEDROCK_II_ERROR_CLEAR_V_1                   0x1u /* inferred */
#define BEDROCK_II_ERROR_CLEAR_V_10000               0x10000u /* inferred */
#define BEDROCK_II_ERROR_CLEAR_V_20000               0x20000u /* inferred */
#define BEDROCK_II_ERROR_CLEAR_V_FF0000              0xff0000u /* inferred */
#define BEDROCK_II_ERROR_CLEAR_V_FFFF                0xffffu /* inferred */
#define BEDROCK_II_INTERRUPT_DESTINATION_V_1000000   0x1000000u /* inferred */
#define BEDROCK_II_LINK_CONTROL_B_1                  0x2u /* inferred */
#define BEDROCK_II_LINK_CONTROL_B_10_0               0x7ffu /* inferred */
#define BEDROCK_II_LINK_CONTROL_B_13                 0x2000u /* inferred */
#define BEDROCK_II_LINK_CONTROL_V_100                0x100u /* inferred */
#define BEDROCK_II_LLP_LOG_B_15_0                    0xffffu /* inferred */
#define BEDROCK_II_MISC_ERROR_MASK_B_0               0x1u /* inferred */
#define BEDROCK_II_MISC_ERROR_MASK_B_4               0x10u /* inferred */
#define BEDROCK_II_MISC_ERROR_MASK_B_4_0             0x11u /* inferred */
#define BEDROCK_II_MISC_ERROR_MASK_B_8               0x100u /* inferred */
#define BEDROCK_II_MISC_ERROR_MASK_V_101             0x101u /* inferred */
#define BEDROCK_II_OUTBOUND_WIDGET_ACCESS_V_FF01     0xff01u /* inferred */
#define BEDROCK_II_PIO_DEALLOCATION_B_4              0x10u /* inferred */
#define BEDROCK_II_PIO_READ_ADDRESS_B_7_0            0xffu /* inferred */
#define BEDROCK_II_REQUEST_BUFFER_CONTROL_V_800      0x800u /* inferred */
#define BEDROCK_II_REQUEST_BUFFER_MANAGEMENT_V_F0    0xf0u /* inferred */
#define BEDROCK_II_TRANSLATION_TABLE_ENTRY_1_B_3_0   0xfu /* inferred */
#define BEDROCK_II_TRANSLATION_TABLE_ENTRY_1_B_4_0   0x1fu /* inferred */
#define BEDROCK_II_TRANSLATION_TABLE_ENTRY_1_B_7_0   0xffu /* inferred */
#define BEDROCK_II_TRANSLATION_TABLE_ENTRY_1_V_300   0x300u /* inferred */
#define BEDROCK_II_WIDGET_CONTROL_B_3_0              0xfu /* inferred */
#define BEDROCK_LB_MICROLAN_CTL_B_0                  0x1u /* inferred */
#define BEDROCK_LB_MICROLAN_CTL_B_1                  0x2u /* inferred */
#define BEDROCK_LB_REV_ID_B_1_0                      0x3u /* inferred */
#define BEDROCK_LB_REV_ID_B_3_0                      0xfu /* inferred */
#define BEDROCK_LB_REV_ID_B_6_0                      0x7fu /* inferred */
#define BEDROCK_LB_REV_ID_B_7_0                      0xffu /* inferred */
#define BEDROCK_LB_RT_LOCAL_CTRL_B_13_4              0x3ff0u /* inferred */
#define BEDROCK_LB_RT_LOCAL_CTRL_B_9_0               0x3ffu /* inferred */
#define BEDROCK_LB_SCRATCH1_V_7F80000                0x7f80000u /* inferred */
#define BEDROCK_LB_SCRATCH2_B_8                      0x100u /* inferred */
#define BEDROCK_LB_SCRATCH2_V_7                      0x7u /* inferred */
#define BEDROCK_MD_DIR_CONFIG_B_0                    0x1u /* inferred */
#define BEDROCK_MD_MEMORY_CONFIG_B_1_0               0x3u /* inferred */
#define BEDROCK_MD_MEM_ERROR_CLR_B_0                 0x1u /* inferred */
#define BEDROCK_MD_REFRESH_CONTROL_B_11_0            0xfffu /* inferred */
#define BEDROCK_MD_SELF_TEST_DATA_B_0                0x1u /* inferred */
#define BEDROCK_NI_PORT_ERROR_CLEAR_B_3_0            0xfu /* inferred */
#define BEDROCK_NI_PORT_ERROR_CLEAR_B_7_0            0xffu /* inferred */
#define BEDROCK_NI_PORT_STATUS_B_0                   0x1u /* inferred */
#define BEDROCK_NI_PORT_STATUS_B_1                   0x2u /* inferred */
#define BEDROCK_NI_PORT_STATUS_B_2_1                 0x6u /* inferred */
#define BEDROCK_NI_RESET_ENABLE_V_1                  0x1u /* inferred */
#define BEDROCK_PI1_INT_PEND_MOD_V_100               0x100u /* inferred */
#define BEDROCK_PI1_INT_PEND_MOD_V_64                0x64u /* inferred */
#define BEDROCK_PI_CALIAS_SIZE_V_1                   0x1u /* inferred */
#define BEDROCK_PI_CPU_NUM_B_0                       0x1u /* inferred */
#define BEDROCK_PI_CPU_NUM_B_1                       0x2u /* inferred */
#define BEDROCK_PI_CPU_NUM_V_CAFE                    0xcafeu /* inferred */
#define BEDROCK_PI_CRB_SCALE_FACTOR_V_200000         0x200000u /* inferred */
#define BEDROCK_PI_INT_PEND0_B_4                     0x10u /* inferred */
#define BEDROCK_PI_INT_PEND1_B_0                     0x1u /* inferred */
#define BEDROCK_PI_INT_PEND_MOD_B_0                  0x1u /* inferred */
#define BEDROCK_PI_INT_PEND_MOD_V_100                0x100u /* inferred */
#define BEDROCK_PI_INT_PEND_MOD_V_40                 0x40u /* inferred */
#define BEDROCK_PI_INT_PEND_MOD_V_64                 0x64u /* inferred */
#define BEDROCK_PI_INT_PEND_MOD_V_6B                 0x6bu /* inferred */
#define BEDROCK_PI_INT_PEND_MOD_V_7                  0x7u /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_1                  0x1u /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_2                  0x2u /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_2A                 0x2au /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_2B                 0x2bu /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_3                  0x3u /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_35                 0x35u /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_36                 0x36u /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_4                  0x4u /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_5                  0x5u /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_5D                 0x5du /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_5E                 0x5eu /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_5F                 0x5fu /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_60                 0x60u /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_81                 0x81u /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_83                 0x83u /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_84                 0x84u /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_A                  0xau /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_B                  0xbu /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_B4                 0xb4u /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_C                  0xcu /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_E                  0xeu /* inferred */
#define BEDROCK_PI_RT_COMPARE_A_V_F                  0xfu /* inferred */
#define BEDROCK_PI_SPURIOUS_HDR_0_B_7_0              0xffu /* inferred */

#endif /* BEDROCK_GEN_H */
