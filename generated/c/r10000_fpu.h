/* generated from devices/r10000_fpu/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 0eb8df2d49de84f3256f34ac030b2591ff1ffce3fe3694c30515373b78198591 */
/* R10000 family floating-point control register (FCSR) fields */
#ifndef R10K_GEN_H
#define R10K_GEN_H

#include <stdint.h>


#define R10K_FCSR_CAUSE_E_BIT                        0x11u /* established */
#define R10K_FCSR_CAUSE_E_MASK                       0x20000u /* established */
#define R10K_FCSR_CAUSE_MASK                         0x3f000u /* established */
#define R10K_FCSR_ENABLE_MASK                        0xf80u /* established */
#define R10K_FCSR_FLAG_MASK                          0x7cu /* established */
#define R10K_FCSR_FS_BIT                             0x18u /* established */
/* established */
#define R10K_FCSR_FS_MASK                            0x1000000u
#define R10K_FCSR_RM_MASK                            0x3u /* established */
#define R10K_FCSR_UNIMPL_MASK                        0x7c0000u /* established */

#endif /* R10K_GEN_H */
