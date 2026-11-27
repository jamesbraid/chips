/* generated from devices/r10000_config/registers.toml by defs-gen - do not
 * edit, change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 362dcb7df00a43068f61a7a68c09c0919ae82e712b4e06d619267bedd01d0bee */
/* R10000 family CP0 Config register field positions and hardwired primary-cache
 * codes */
#ifndef R10KCFG_GEN_H
#define R10KCFG_GEN_H

#include <stdint.h>


#define R10KCFG_R10KCFG_BE_BIT                       0xfu /* established */
#define R10KCFG_R10KCFG_BE_MASK                      0x8000u /* established */
#define R10KCFG_R10KCFG_CACHE_32K_CODE               0x3u /* established */
/* established */
#define R10KCFG_R10KCFG_DC_MASK                      0x1c000000u
#define R10KCFG_R10KCFG_DC_SHIFT                     0x1au /* established */
#define R10KCFG_R10KCFG_DSD_BIT                      0x18u /* established */
/* established */
#define R10KCFG_R10KCFG_DSD_MASK                     0x1000000u
#define R10KCFG_R10KCFG_EC_MASK                      0x1e00u /* established */
#define R10KCFG_R10KCFG_EC_SHIFT                     0x9u /* established */
/* established */
#define R10KCFG_R10KCFG_IC_MASK                      0xe0000000u
#define R10KCFG_R10KCFG_IC_SHIFT                     0x1du /* established */
/* established */
#define R10KCFG_R10KCFG_MODE_BITS_MASK               0x1ffffffu
#define R10KCFG_R10KCFG_PM_MASK                      0x180u /* established */
#define R10KCFG_R10KCFG_PM_SHIFT                     0x7u /* established */
#define R10KCFG_R10KCFG_SC_MASK                      0x380000u /* established */
#define R10KCFG_R10KCFG_SC_SHIFT                     0x13u /* established */
#define R10KCFG_R10KCFG_SK_BIT                       0xeu /* established */
#define R10KCFG_R10KCFG_SK_MASK                      0x4000u /* established */

#endif /* R10KCFG_GEN_H */
