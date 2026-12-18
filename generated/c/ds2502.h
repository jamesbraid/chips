/* generated from devices/ds2502/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 2b38f861f7d1e09c0b4eabd5037bff9121aca523abca10f52a7d673a5ba28949 */
/* Maxim DS2502 1 Kbit add-only 1-Wire memory: ROM, commands, memory layout and
 * timing */
#ifndef DS2502_GEN_H
#define DS2502_GEN_H

#include <stdint.h>


/*
 * One byte of the 128-byte EPROM data field, four pages of 32 bytes (page 0 at
 * 0x00, page 1 at 0x20, page 2 at 0x40, page 3 at 0x60). Programming can only
 * change a bit from 1 to 0, and Write Memory stores the logical AND of the byte
 * already there and the byte written. Reset here means the factory-blank part;
 * a fitted part's contents are not stated by the datasheet. A write-protect bit
 * in status byte 0 stops further programming of its page, which stays readable.
 * A Write Memory address above 0x7f is folded to the low seven bits by the part
 * (stated for Write Memory only).
 */
/* data_byte: rw8, space data, reset 0xff; Maxim DS2502 1Kb Add-Only Memory
 * datasheet, document 19-5075, revision 12/11, pages 5, 6, 10 and 11 (Figure 5)
 */
#define DS2502_DATA_BYTE_OFFSET                      0x0u /* established */
#define DS2502_DATA_BYTE_COUNT                       128
#define DS2502_DATA_BYTE_STRIDE                      1
#define DS2502_DATA_BYTE_VALUE_SHIFT                 0 /* established */
#define DS2502_DATA_BYTE_VALUE_MASK                  0xffu
#define DS2502_DATA_BYTE_VALUE_INPLACE (DS2502_DATA_BYTE_VALUE_MASK << DS2502_DATA_BYTE_VALUE_SHIFT)

/*
 * ROM byte 0, the 1-Wire family code, factory-lasered to 09h and first on the
 * wire in a Read ROM reply. Linux's w1_ds250x driver binds family 0x09 to the
 * DS2502 with a 128-byte memory, which agrees.
 */
/* rom_family_code: r8, space rom, reset 0x9; Maxim DS2502 1Kb Add-Only Memory
 * datasheet, document 19-5075, revision 12/11, pages 2 to 4 (Figure 3) */
#define DS2502_ROM_FAMILY_CODE_OFFSET                0x0u /* established */

/*
 * ROM bytes 1 to 6, the unique 48-bit serial number, least significant byte
 * first. Unique per part, so no reset value exists; which serial a given
 * board's part carries is not in any source read.
 */
/* rom_serial: r8, space rom, reset unknown; Maxim DS2502 1Kb Add-Only Memory
 * datasheet, document 19-5075, revision 12/11, pages 2 to 4 (Figure 3) */
#define DS2502_ROM_SERIAL_OFFSET                     0x1u /* established */
#define DS2502_ROM_SERIAL_COUNT                      6
#define DS2502_ROM_SERIAL_STRIDE                     1

/*
 * ROM byte 7, the CRC-8 of ROM bytes 0 to 6, polynomial x^8 + x^5 + x^4 + 1,
 * accumulator started at zero. Shifting the CRC byte into the generator after
 * the other seven returns it to zero. The value follows from the part's serial
 * number.
 */
/* rom_crc: r8, space rom, reset unknown; Maxim DS2502 1Kb Add-Only Memory
 * datasheet, document 19-5075, revision 12/11, pages 3, 4 and 18 */
#define DS2502_ROM_CRC_OFFSET                        0x7u /* established */

/*
 * The 8-bit scratchpad. Write Memory and Write Status load the byte here, the
 * part returns a CRC over what it received, and the 12 V program pulse then
 * copies the byte to the selected address. It has no bus address and no stated
 * reset value.
 */
/* scratchpad: rw8, space scratch, reset unknown; Maxim DS2502 1Kb Add-Only
 * Memory datasheet, document 19-5075, revision 12/11, pages 3, 5 and 6 (Figures
 * 1 and 5) */
#define DS2502_SCRATCHPAD_OFFSET                     0x0u /* established */

/*
 * Status byte 0. Bits 3:0 are the write-protect bits of pages 3:0: once a
 * page's bit is programmed to 0, the whole 32-byte page can no longer be
 * altered but can still be read. Bits 7:4 are a bitmap of used pages that the
 * datasheet labels as reserved for TMEX, and gives no behaviour for. Like all
 * programmable status bits it only goes from 1 to 0.
 */
/* status_write_protect: rw8, space status, reset 0xff; Maxim DS2502 1Kb
 * Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 5, 6 and
 * 12 (Figure 5) */
#define DS2502_STATUS_WRITE_PROTECT_OFFSET           0x0u /* established */
#define DS2502_STATUS_WRITE_PROTECT_USED_PAGES_SHIFT 4 /* established */
#define DS2502_STATUS_WRITE_PROTECT_USED_PAGES_MASK  0xfu
#define DS2502_STATUS_WRITE_PROTECT_USED_PAGES_INPLACE (DS2502_STATUS_WRITE_PROTECT_USED_PAGES_MASK << DS2502_STATUS_WRITE_PROTECT_USED_PAGES_SHIFT)
#define DS2502_STATUS_WRITE_PROTECT_PROTECT_PAGE3_SHIFT 3 /* established */
#define DS2502_STATUS_WRITE_PROTECT_PROTECT_PAGE3_MASK 0x1u
#define DS2502_STATUS_WRITE_PROTECT_PROTECT_PAGE3_INPLACE (DS2502_STATUS_WRITE_PROTECT_PROTECT_PAGE3_MASK << DS2502_STATUS_WRITE_PROTECT_PROTECT_PAGE3_SHIFT)
#define DS2502_STATUS_WRITE_PROTECT_PROTECT_PAGE2_SHIFT 2 /* established */
#define DS2502_STATUS_WRITE_PROTECT_PROTECT_PAGE2_MASK 0x1u
#define DS2502_STATUS_WRITE_PROTECT_PROTECT_PAGE2_INPLACE (DS2502_STATUS_WRITE_PROTECT_PROTECT_PAGE2_MASK << DS2502_STATUS_WRITE_PROTECT_PROTECT_PAGE2_SHIFT)
#define DS2502_STATUS_WRITE_PROTECT_PROTECT_PAGE1_SHIFT 1 /* established */
#define DS2502_STATUS_WRITE_PROTECT_PROTECT_PAGE1_MASK 0x1u
#define DS2502_STATUS_WRITE_PROTECT_PROTECT_PAGE1_INPLACE (DS2502_STATUS_WRITE_PROTECT_PROTECT_PAGE1_MASK << DS2502_STATUS_WRITE_PROTECT_PROTECT_PAGE1_SHIFT)
#define DS2502_STATUS_WRITE_PROTECT_PROTECT_PAGE0_SHIFT 0 /* established */
#define DS2502_STATUS_WRITE_PROTECT_PROTECT_PAGE0_MASK 0x1u
#define DS2502_STATUS_WRITE_PROTECT_PROTECT_PAGE0_INPLACE (DS2502_STATUS_WRITE_PROTECT_PROTECT_PAGE0_MASK << DS2502_STATUS_WRITE_PROTECT_PROTECT_PAGE0_SHIFT)

/*
 * Status bytes 1 to 4: the page address redirection bytes of pages 0 to 3, in
 * that order. 0xff means the page's data is valid. Any other value means the
 * page is invalid and its replacement is the page whose number is the ones'
 * complement of the byte, so 0xfd in the byte for page 1 points to page 2. The
 * part's hardware makes no decision from these bytes; software follows the
 * redirection.
 */
/* status_redirect: rw8, space status, reset 0xff; Maxim DS2502 1Kb Add-Only
 * Memory datasheet, document 19-5075, revision 12/11, pages 5 and 6 (Figure 5)
 */
#define DS2502_STATUS_REDIRECT_OFFSET                0x1u /* established */
#define DS2502_STATUS_REDIRECT_COUNT                 4
#define DS2502_STATUS_REDIRECT_STRIDE                1
#define DS2502_STATUS_REDIRECT_NEW_PAGE_COMPLEMENT_SHIFT 0 /* established */
#define DS2502_STATUS_REDIRECT_NEW_PAGE_COMPLEMENT_MASK 0xffu
#define DS2502_STATUS_REDIRECT_NEW_PAGE_COMPLEMENT_INPLACE (DS2502_STATUS_REDIRECT_NEW_PAGE_COMPLEMENT_MASK << DS2502_STATUS_REDIRECT_NEW_PAGE_COMPLEMENT_SHIFT)

/*
 * Status bytes 5 and 6, which Figure 5 labels reserved for future expansion.
 * The datasheet says nothing else about them, so their blank value is inferred
 * from the seven programmable status bytes reading as ones.
 */
/* status_reserved: rw8, space status, reset 0xff; Maxim DS2502 1Kb Add-Only
 * Memory datasheet, document 19-5075, revision 12/11, pages 6 and 12 (Figure 5:
 * byte 5 and byte 6 reserved for future expansion) */
#define DS2502_STATUS_RESERVED_OFFSET                0x5u /* established */
#define DS2502_STATUS_RESERVED_COUNT                 2
#define DS2502_STATUS_RESERVED_STRIDE                1

/*
 * Status byte 7: factory-programmed to 0x00 and the last byte of the status
 * field, ahead of the CRC that Read Status returns. Write Status programs only
 * the first seven bytes.
 */
/* status_factory: r8, space status, reset 0x0; Maxim DS2502 1Kb Add-Only Memory
 * datasheet, document 19-5075, revision 12/11, pages 6, 10 and 12 (Figure 5) */
#define DS2502_STATUS_FACTORY_OFFSET                 0x7u /* established */

/*
 * The two address bytes after a memory command byte, low byte TA1 (T7:T0)
 * first, then TA2 (T15:T8). For Write Memory the part keeps the low seven bits
 * and forces the nine upper bits to zero, so an address above 0x007f folds into
 * the memory and the CRC the part returns no longer matches the master's (page
 * 11). The datasheet states this under Write Memory only: that the read
 * commands fold the same way, and what an out-of-range status address does, are
 * not stated.
 */
/* word ADDRESS: 16 bits; Maxim DS2502 1Kb Add-Only Memory datasheet, document
 * 19-5075, revision 12/11, pages 5, 10 and 11 (TA1 and TA2) */
#define DS2502_ADDRESS_WIDTH                         16 /* established */
#define DS2502_ADDRESS_FORCED_ZERO_SHIFT             7 /* established */
#define DS2502_ADDRESS_FORCED_ZERO_MASK              0x1ffu
#define DS2502_ADDRESS_FORCED_ZERO_INPLACE (DS2502_ADDRESS_FORCED_ZERO_MASK << DS2502_ADDRESS_FORCED_ZERO_SHIFT)
#define DS2502_ADDRESS_BYTE_ADDRESS_SHIFT            0 /* established */
#define DS2502_ADDRESS_BYTE_ADDRESS_MASK             0x7fu
#define DS2502_ADDRESS_BYTE_ADDRESS_INPLACE (DS2502_ADDRESS_BYTE_ADDRESS_MASK << DS2502_ADDRESS_BYTE_ADDRESS_SHIFT)

#define DS2502_ADDRESS_MAX                           0x7fu /* established */
#define DS2502_BLANK_BYTE                            0xffu /* established */
#define DS2502_BUS_LOW_RESET_US                      0x78u /* established */
#define DS2502_BUS_RATE_MAX_BPS                      0x3facu /* established */
#define DS2502_CMD_MATCH_ROM                         0x55u /* established */
#define DS2502_CMD_READ_DATA_CRC                     0xc3u /* established */
#define DS2502_CMD_READ_MEMORY                       0xf0u /* established */
#define DS2502_CMD_READ_ROM                          0x33u /* established */
#define DS2502_CMD_READ_STATUS                       0xaau /* established */
#define DS2502_CMD_SEARCH_ROM                        0xf0u /* established */
#define DS2502_CMD_SKIP_ROM                          0xccu /* established */
#define DS2502_CMD_WRITE_MEMORY                      0xfu /* established */
#define DS2502_CMD_WRITE_STATUS                      0x55u /* established */
#define DS2502_CRC16_POLY                            0x8005u /* inferred */
#define DS2502_CRC16_VALID                           0xb001u /* inferred */
#define DS2502_CRC8_HEADER_BYTES                     0x3u /* established */
#define DS2502_CRC8_POLY_REFLECTED                   0x8cu /* inferred */
#define DS2502_CRC8_ROM_BYTES                        0x7u /* established */
#define DS2502_CRC8_STATUS_BYTES                     0x8u /* established */
#define DS2502_CRC_INIT                              0x0u /* established */
#define DS2502_CRC_POLY                              0x31u /* inferred */
#define DS2502_EPROM_BYTES                           0x80u /* established */
#define DS2502_FAMILY_CODE                           0x9u /* established */
#define DS2502_FAMILY_CODE_UNW                       0x89u /* inferred */
#define DS2502_PAGE0_BASE                            0x0u /* established */
#define DS2502_PAGE1_BASE                            0x20u /* established */
#define DS2502_PAGE2_BASE                            0x40u /* established */
#define DS2502_PAGE3_BASE                            0x60u /* established */
#define DS2502_PAGE_BYTES                            0x20u /* established */
#define DS2502_PAGE_COUNT                            0x4u /* established */
#define DS2502_PROGRAM_CURRENT_MIN_MA                0xau /* established */
#define DS2502_PROGRAM_PULSE_US                      0x1e0u /* established */
#define DS2502_REDIRECT_NONE                         0xffu /* established */
#define DS2502_ROM_BITS                              0x40u /* established */
#define DS2502_SERIAL_BITS                           0x30u /* established */
#define DS2502_STATUS_BYTES                          0x8u /* established */
#define DS2502_STATUS_FACTORY_LAST                   0x0u /* established */
#define DS2502_STATUS_PROGRAMMABLE_BYTES             0x7u /* established */
#define DS2502_STATUS_WP_MASK                        0xfu /* established */
#define DS2502_T_DP_MIN_US                           0x5u /* established */
#define DS2502_T_DV_MIN_US                           0x5u /* established */
#define DS2502_T_FP_MAX_NS                           0x1388u /* established */
#define DS2502_T_FP_MIN_NS                           0x1f4u /* established */
#define DS2502_T_LOW0_MIN_US                         0x3cu /* established */
#define DS2502_T_LOW1_MAX_US                         0xfu /* established */
#define DS2502_T_LOW1_MIN_US                         0x1u /* established */
#define DS2502_T_LOWR_MAX_US                         0xfu /* established */
#define DS2502_T_LOWR_MIN_US                         0x1u /* established */
#define DS2502_T_PDH_MAX_US                          0x3cu /* established */
#define DS2502_T_PDH_MIN_US                          0xfu /* established */
#define DS2502_T_PDL_MAX_US                          0xf0u /* established */
#define DS2502_T_PDL_MIN_US                          0x3cu /* established */
#define DS2502_T_PP_MAX_US                           0x1388u /* established */
#define DS2502_T_PP_MIN_US                           0x1e0u /* established */
#define DS2502_T_RDV_US                              0xfu /* established */
#define DS2502_T_REC_MIN_US                          0x1u /* established */
#define DS2502_T_RELEASE_MAX_US                      0x2du /* established */
#define DS2502_T_RELEASE_MIN_US                      0x0u /* established */
#define DS2502_T_RELEASE_TYP_US                      0xfu /* established */
#define DS2502_T_RP_MAX_NS                           0x1388u /* established */
#define DS2502_T_RP_MIN_NS                           0x1f4u /* established */
#define DS2502_T_RSTH_MIN_US                         0x1e0u /* established */
#define DS2502_T_RSTL_MAX_US                         0x3c0u /* established */
#define DS2502_T_RSTL_MIN_US                         0x1e0u /* established */
#define DS2502_T_SLOT_MAX_US                         0x78u /* established */
#define DS2502_T_SLOT_MIN_US                         0x3cu /* established */
#define DS2502_T_SU_MAX_US                           0x1u /* established */
#define DS2502_VPP_MAX_MV                            0x2ee0u /* established */
#define DS2502_VPP_MIN_MV                            0x2cecu /* established */
#define DS2502_VPUP_MAX_MV                           0x1770u /* established */
#define DS2502_VPUP_MIN_MV                           0xaf0u /* established */

#endif /* DS2502_GEN_H */
