/* generated from devices/bedrock/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 42fffc78d6b2a47998b14d024a01558a6ec4737cb10155f5b1418b07a3d764d9 */
/* Bedrock (node controller), Origin 3000 family */
#ifndef BEDROCK_GEN_H
#define BEDROCK_GEN_H

#include <stdint.h>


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

/* reg_4002c8: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_REG_4002C8                           0x4002c8 /* established */

/* reg_682008: r64, reset unknown; census: 1 sites, 1 routines */
#define BEDROCK_REG_682008                           0x682008 /* established */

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
#define BEDROCK_PI1_INT_PEND_MOD_V_100               0x100u /* inferred */
#define BEDROCK_PI1_INT_PEND_MOD_V_64                0x64u /* inferred */

#endif /* BEDROCK_GEN_H */
