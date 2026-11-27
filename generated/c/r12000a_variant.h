/* generated from devices/r12000a_variant/registers.toml by defs-gen - do not
 * edit, change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 019c253194952249dda2835ac68a2da35d33264a94d145f92e77c60fe0e8a304 */
/* R12000A mode-bit fields and performance control 0 syndrome field */
#ifndef R12KA_GEN_H
#define R12KA_GEN_H

#include <stdint.h>


/* established */
#define R12KA_MODE_HSTL_MASK                         0x60000000u
#define R12KA_MODE_HSTL_SHIFT                        0x1du /* established */
#define R12KA_MODE_SCCLKDIV_MASK                     0x380000u /* established */
#define R12KA_MODE_SCCLKDIV_SHIFT                    0x13u /* established */
#define R12KA_MODE_SCCLKDIV_TEST_CODE                0x7u /* established */
#define R12KA_MODE_SYSCLKDIV_CODE_A_ONLY             0xcu /* established */
#define R12KA_MODE_SYSCLKDIV_MASK                    0x1e00u /* established */
#define R12KA_MODE_SYSCLKDIV_SHIFT                   0x9u /* established */
/* established */
#define R12KA_PERF_CTL0_SYNDROME_MASK                0xff800000u
#define R12KA_PERF_CTL0_SYNDROME_SHIFT               0x17u /* established */

#endif /* R12KA_GEN_H */
