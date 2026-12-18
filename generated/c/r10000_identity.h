/* generated from devices/r10000_identity/registers.toml by defs-gen - do not
 * edit, change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 c17ccc7ccc6cf1ef47a7bd99c82d7b3e9888790808ced4ad3360f2be770c8e38 */
/* R10000 family processor identity and secondary-cache configuration fields */
#ifndef R10K_GEN_H
#define R10K_GEN_H

#include <stdint.h>


#define R10K_CONF_SB_BIT                             0xdu /* established */
#define R10K_CONF_SB_MASK                            0x2000u /* established */
#define R10K_CONF_SS_MASK                            0x70000u /* established */
#define R10K_CONF_SS_SHIFT                           0x10u /* established */
#define R10K_IMP_R10000                              0x9u /* established */
/* software expectation */
#define R10K_IMP_R12000                              0xeu
/* software expectation */
#define R10K_IMP_R14000                              0xfu
#define R10K_PRID_IMP_MASK                           0xff00u /* established */
#define R10K_PRID_IMP_SHIFT                          0x8u /* established */
#define R10K_PRID_REV_MASK                           0xffu /* established */
#define R10K_R16000_DISPLAY_MAJOR_OFFSET             0x2u /* inferred */
#define R10K_R16000_PRID_1GHZ                        0xf50u /* inferred */
/* software expectation */
#define R10K_R16000_REV_MAJOR_MIN                    0x3u
/* software expectation */
#define R10K_R16000_TLB_ENTRIES                      0x40u
#define R10K_SCACHE_LINE_BASE_BYTES                  0x40u /* established */
#define R10K_SCACHE_SIZE_UNIT                        0x80000u /* established */
/* software expectation */
#define R10K_SCACHE_WAYS                             0x2u

#endif /* R10K_GEN_H */
