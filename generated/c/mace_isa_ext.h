/* generated from devices/mace_isa_ext/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 0492c01116b988804a150b9ced6f69004851d15107c3c262332d48d6e5bc874d */
/* O2 MACE external ISA space: parallel port, ECP registers and calendar clock
 */
#ifndef MACE_ISA_EXT_GEN_H
#define MACE_ISA_EXT_GEN_H

#include <stdint.h>


/* parallel: w8, reset unknown; census: 18 sites, 6 routines */
#define MACE_ISA_EXT_PARALLEL_OFFSET                 0x0u /* established */

/* parallel_100: r8, reset unknown; census: 27 sites, 9 routines */
#define MACE_ISA_EXT_PARALLEL_100_OFFSET             0x100u /* established */

/* parallel_200: rw8, reset unknown; census: 59 sites, 10 routines */
#define MACE_ISA_EXT_PARALLEL_200_OFFSET             0x200u /* established */

/* parallel_300: rw8, reset unknown; census: 46 sites, 7 routines */
#define MACE_ISA_EXT_PARALLEL_300_OFFSET             0x300u /* established */

/* parallel_400: rw8, reset unknown; census: 41 sites, 6 routines */
#define MACE_ISA_EXT_PARALLEL_400_OFFSET             0x400u /* established */

/* ecp1284_8200: rw8, reset unknown; census: 46 sites, 10 routines */
#define MACE_ISA_EXT_ECP1284_8200_OFFSET             0x8200u /* established */

/* rtc_secs: rw8, reset unknown; census: 6 sites, 3 routines */
#define MACE_ISA_EXT_RTC_SECS_OFFSET                 0x20000u /* established */

/* rtc_secs_alarm: w8, reset unknown; census: 1 sites, 1 routines */
#define MACE_ISA_EXT_RTC_SECS_ALARM_OFFSET           0x20100u /* established */

/* rtc_mins: rw8, reset unknown; census: 7 sites, 4 routines */
#define MACE_ISA_EXT_RTC_MINS_OFFSET                 0x20200u /* established */

/* rtc_mins_alarm: w8, reset unknown; census: 1 sites, 1 routines */
#define MACE_ISA_EXT_RTC_MINS_ALARM_OFFSET           0x20300u /* established */

/* rtc_hrs: rw8, reset unknown; census: 7 sites, 4 routines */
#define MACE_ISA_EXT_RTC_HRS_OFFSET                  0x20400u /* established */

/* rtc_hrs_alarm: w8, reset unknown; census: 1 sites, 1 routines */
#define MACE_ISA_EXT_RTC_HRS_ALARM_OFFSET            0x20500u /* established */

/* rtc_wday: rw8, reset unknown; census: 6 sites, 3 routines */
#define MACE_ISA_EXT_RTC_WDAY_OFFSET                 0x20600u /* established */

/* rtc_mday: rw8, reset unknown; census: 7 sites, 4 routines */
#define MACE_ISA_EXT_RTC_MDAY_OFFSET                 0x20700u /* established */

/* rtc_month: rw8, reset unknown; census: 7 sites, 4 routines */
#define MACE_ISA_EXT_RTC_MONTH_OFFSET                0x20800u /* established */

/* rtc_year: rw8, reset unknown; census: 6 sites, 3 routines */
#define MACE_ISA_EXT_RTC_YEAR_OFFSET                 0x20900u /* established */

/* rtc_ctrl_a: rw8, reset unknown; census: 86 sites, 24 routines */
#define MACE_ISA_EXT_RTC_CTRL_A_OFFSET               0x20a00u /* established */

/* rtc_ctrl_b: rw8, reset unknown; census: 22 sites, 5 routines */
#define MACE_ISA_EXT_RTC_CTRL_B_OFFSET               0x20b00u /* established */

/* rtc_ctrl_c: r8, reset unknown; census: 4 sites, 4 routines */
#define MACE_ISA_EXT_RTC_CTRL_C_OFFSET               0x20c00u /* established */

/* rtc: rw8, reset unknown; census: 5 sites, 3 routines */
#define MACE_ISA_EXT_RTC_OFFSET                      0x20e00u /* established */

/* rtc_century: rw8, reset unknown; census: 6 sites, 3 routines */
#define MACE_ISA_EXT_RTC_CENTURY_OFFSET              0x24800u /* established */

/* rtc_mday_alarm: w8, reset unknown; census: 1 sites, 1 routines */
#define MACE_ISA_EXT_RTC_MDAY_ALARM_OFFSET           0x24900u /* established */

/* rtc_ext_ctrl_4a: rw8, reset unknown; census: 34 sites, 10 routines */
#define MACE_ISA_EXT_RTC_EXT_CTRL_4A_OFFSET          0x24a00u /* established */

/* rtc_ext_ctrl_4b: rw8, reset unknown; census: 28 sites, 6 routines */
#define MACE_ISA_EXT_RTC_EXT_CTRL_4B_OFFSET          0x24b00u /* established */

/* established */
#define MACE_ISA_EXT_BASE                            0x1f380000u
/* established */
#define MACE_ISA_EXT_ECP_BASE                        0x1f388000u
#define MACE_ISA_EXT_REG_STRIDE                      0x100u /* established */
/* established */
#define MACE_ISA_EXT_RTC_BASE                        0x1f3a0000u

#endif /* MACE_ISA_EXT_GEN_H */
