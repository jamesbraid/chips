/* generated from devices/ics1890/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 52545871a4e54a1aca0f24f7514741921bd377cec31fddd0bdc8372addafab54 */
/* ICS1890 10Base-T/100Base-TX PHYceiver, MII management registers (Octane base
 * I/O) */
#ifndef ICS1890_GEN_H
#define ICS1890_GEN_H

#include <stdint.h>


/* enum model_number */
#define ICS1890_MODEL_NUMBER_ICS1889                 1 /* established */
#define ICS1890_MODEL_NUMBER_ICS1890                 2 /* established */

/* enum revision_number */
#define ICS1890_REVISION_NUMBER_ICS_INTERNAL_RELEASE 0 /* established */
#define ICS1890_REVISION_NUMBER_FIRST_ALPHA_CUSTOMER_SAMPLES 1 /* established */
#define ICS1890_REVISION_NUMBER_FIRST_GENERAL_RELEASE 2 /* established */
#define ICS1890_REVISION_NUMBER_ICS1890_J_RELEASE_AND_ABOVE 3 /* established */

/*
 * PHY identifier, first word: the low 16 bits of the 24-bit OUI. The part
 * resets to the Integrated Circuit Systems OUI. Writes take effect only after
 * the command override bit of register 16 is set, so each write needs that bit
 * set first.
 */
/* physid1: rw16, space mii, reset 0x15; ICS1890 revision G datasheet, PHY
 * identifier register (register 2), PDF p. 23 (printed p. 23) */
#define ICS1890_PHYSID1_OFFSET                       0x2u /* established */
#define ICS1890_PHYSID1_OUI_BITS_3_18_SHIFT          0 /* established */
#define ICS1890_PHYSID1_OUI_BITS_3_18_MASK           0xffffu
#define ICS1890_PHYSID1_OUI_BITS_3_18_INPLACE (ICS1890_PHYSID1_OUI_BITS_3_18_MASK << ICS1890_PHYSID1_OUI_BITS_3_18_SHIFT)

/*
 * PHY identifier, second word: OUI bits 19 to 24, the model number and the
 * revision number. Reset value is the ICS1890 identity. Writes need the command
 * override bit of register 16, as for register 2.
 */
/* physid2: rw16, space mii, reset 0xf423; ICS1890 revision G datasheet, PHY
 * identifier register (register 3), PDF p. 24 (printed p. 24) */
#define ICS1890_PHYSID2_OFFSET                       0x3u /* established */
#define ICS1890_PHYSID2_OUI_BITS_19_24_SHIFT         10 /* established */
#define ICS1890_PHYSID2_OUI_BITS_19_24_MASK          0x3fu
#define ICS1890_PHYSID2_OUI_BITS_19_24_INPLACE (ICS1890_PHYSID2_OUI_BITS_19_24_MASK << ICS1890_PHYSID2_OUI_BITS_19_24_SHIFT)
#define ICS1890_PHYSID2_MODEL_NUMBER_SHIFT           4 /* established */
#define ICS1890_PHYSID2_MODEL_NUMBER_MASK            0x3fu
#define ICS1890_PHYSID2_MODEL_NUMBER_INPLACE (ICS1890_PHYSID2_MODEL_NUMBER_MASK << ICS1890_PHYSID2_MODEL_NUMBER_SHIFT)
#define ICS1890_PHYSID2_REVISION_NUMBER_SHIFT        0 /* established */
#define ICS1890_PHYSID2_REVISION_NUMBER_MASK         0xfu
#define ICS1890_PHYSID2_REVISION_NUMBER_INPLACE (ICS1890_PHYSID2_REVISION_NUMBER_MASK << ICS1890_PHYSID2_REVISION_NUMBER_SHIFT)

/*
 * Extended control. Pre-programs the part; reset loads the defaults from the
 * datasheet's table. Only the bits below are transcribed here. Other bits (for
 * example the stream cipher and scrambler controls) are in the datasheet's full
 * table and are not part of this unit yet, so the reset value of the whole
 * register is unknown here.
 */
/* extended_control: rw16, space mii, reset unknown; ICS1890 revision G
 * datasheet, extended control register (register 16), PDF p. 29 (printed p. 29)
 */
#define ICS1890_EXTENDED_CONTROL_OFFSET              0x10u /* established */
#define ICS1890_EXTENDED_CONTROL_COMMAND_OVERRIDE_SHIFT 15 /* established */
#define ICS1890_EXTENDED_CONTROL_COMMAND_OVERRIDE_MASK 0x1u
#define ICS1890_EXTENDED_CONTROL_COMMAND_OVERRIDE_INPLACE (ICS1890_EXTENDED_CONTROL_COMMAND_OVERRIDE_MASK << ICS1890_EXTENDED_CONTROL_COMMAND_OVERRIDE_SHIFT)
#define ICS1890_EXTENDED_CONTROL_PHY_ADDRESS_SHIFT   6 /* established */
#define ICS1890_EXTENDED_CONTROL_PHY_ADDRESS_MASK    0x1fu
#define ICS1890_EXTENDED_CONTROL_PHY_ADDRESS_INPLACE (ICS1890_EXTENDED_CONTROL_PHY_ADDRESS_MASK << ICS1890_EXTENDED_CONTROL_PHY_ADDRESS_SHIFT)
#define ICS1890_EXTENDED_CONTROL_RESERVED_FOR_ICS_4_SHIFT 4 /* established */
#define ICS1890_EXTENDED_CONTROL_RESERVED_FOR_ICS_4_MASK 0x1u
#define ICS1890_EXTENDED_CONTROL_RESERVED_FOR_ICS_4_INPLACE (ICS1890_EXTENDED_CONTROL_RESERVED_FOR_ICS_4_MASK << ICS1890_EXTENDED_CONTROL_RESERVED_FOR_ICS_4_SHIFT)

#endif /* ICS1890_GEN_H */
