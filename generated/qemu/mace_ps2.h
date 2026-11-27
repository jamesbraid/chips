/* generated from devices/mace_ps2/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 b243c79c86ba30bb30dbc062fb19e73de4b1f29d4f89d8d5f06a0348851208b4 */
/* O2 MACE PS/2 keyboard and mouse ports */
/* Names are IP32_MACE_PS2_*; name source: ours (A register carries name_source
 * public when its own name is the spelling a public document prints: the NetBSD
 * sgimips MACE headers, the Linux ip32 mace.h, the Linux rtc-ds1685 header or a
 * specification register name. Field, enum and constant names are our
 * descriptive spellings, from the specification text unless an item says
 * otherwise.). */
#ifndef HW_IP32_MACE_PS2_REGS_H
#define HW_IP32_MACE_PS2_REGS_H

#include "hw/core/registerfields.h"

/* established; name source: public (Linux asm/ip32/mace.h struct mace_ps2port
 * tx) */
REG64(IP32_MACE_PS2_TX, 0x0)
#define IP32_MACE_PS2_TX_RESET 0x0ull /* established */
FIELD(IP32_MACE_PS2_TX, BYTE, 0, 8) /* established */

/* established; name source: public (Linux asm/ip32/mace.h struct mace_ps2port
 * rx) */
REG64(IP32_MACE_PS2_RX, 0x8)
#define IP32_MACE_PS2_RX_RESET 0x0ull /* established */
FIELD(IP32_MACE_PS2_RX, STATUS_ALIAS, 8, 8) /* established */
FIELD(IP32_MACE_PS2_RX, BYTE, 0, 8) /* established */

/* established; name source: public (Linux asm/ip32/mace.h struct mace_ps2port
 * control) */
REG64(IP32_MACE_PS2_CONTROL, 0x10)
#define IP32_MACE_PS2_CONTROL_RESET 0x10ull /* established */
FIELD(IP32_MACE_PS2_CONTROL, INTERNAL_RESET, 5, 1) /* established */
FIELD(IP32_MACE_PS2_CONTROL, CLOCK_ENABLE, 4, 1) /* established */
FIELD(IP32_MACE_PS2_CONTROL, RECEIVE_INTERRUPT_ENABLE, 3, 1) /* established */
FIELD(IP32_MACE_PS2_CONTROL, TRANSMIT_INTERRUPT_ENABLE, 2, 1) /* established */
FIELD(IP32_MACE_PS2_CONTROL, TRANSMIT_ENABLE, 1, 1) /* established */
FIELD(IP32_MACE_PS2_CONTROL, INHIBIT_AFTER_TRANSMIT, 0, 1) /* established */

/* established; name source: public (Linux asm/ip32/mace.h struct mace_ps2port
 * status) */
REG64(IP32_MACE_PS2_STATUS, 0x18)
FIELD(IP32_MACE_PS2_STATUS, FRAMING_ERROR, 7, 1) /* established */
FIELD(IP32_MACE_PS2_STATUS, PARITY_ERROR, 6, 1) /* established */
FIELD(IP32_MACE_PS2_STATUS, RECEPTION_IN_PROGRESS, 5, 1) /* established */
FIELD(IP32_MACE_PS2_STATUS, RECEIVE_FULL, 4, 1) /* established */
FIELD(IP32_MACE_PS2_STATUS, TRANSMIT_EMPTY, 3, 1) /* established */
FIELD(IP32_MACE_PS2_STATUS, TRANSMIT_IN_PROGRESS, 2, 1) /* established */
FIELD(IP32_MACE_PS2_STATUS, CLOCK_ENABLED, 1, 1) /* established */
FIELD(IP32_MACE_PS2_STATUS, CLOCK_LEVEL, 0, 1) /* established */

#define IP32_MACE_PS2_BASE 0x1f320000u /* established */
#define IP32_MACE_PS2_DEVICE_POLL_INTERVAL_US 0x64u /* established */
#define IP32_MACE_PS2_FRAME_BITS 0xbu /* established */
#define IP32_MACE_PS2_KEYBOARD_BASE 0x0u /* established */
#define IP32_MACE_PS2_MOUSE_BASE 0x20u /* established */

#endif /* HW_IP32_MACE_PS2_REGS_H */
