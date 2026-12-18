/* generated from devices/ds1744/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 df8e135137d1fb0c4ac31151bbb2af9563dd246859ee806c8a3e0c014e5f28b5 */
/* Dallas DS1744 nonvolatile timekeeping SRAM (32 KiB, byte-wide, with clock) */
#ifndef DS1744_GEN_H
#define DS1744_GEN_H

#include <stdint.h>


/*
 * Battery-backed RAM below the clock bytes. The sources give no layout inside
 * it. The 32,760 is inferred from the clock placement, not stated by a source.
 */
/* ram: rw8, space chip1744, reset unknown */
#define DS1744_RAM_OFFSET                            0x0u /* inferred */
#define DS1744_RAM_COUNT                             32760
#define DS1744_RAM_STRIDE                            1

/*
 * The eight clock and calendar bytes at the top of the chip. Table 2 (page 6)
 * gives their order and bit meanings, which the device README transcribes; this
 * entry names each byte by position only.
 */
/* clock: rw8, space chip1744, reset unknown */
#define DS1744_CLOCK_OFFSET                          0x7ff8u /* established */
#define DS1744_CLOCK_COUNT                           8
#define DS1744_CLOCK_STRIDE                          1

#endif /* DS1744_GEN_H */
