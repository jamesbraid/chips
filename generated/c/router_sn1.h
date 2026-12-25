/* generated from devices/router_sn1/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 9abfb3ce0ffb5b6b7984883edf9d198daa538893b0271212ca917b7bf5d24c79 */
/* SN1 network router: port block, local routing table and remote reset mask
 * (public header positions) */
#ifndef ROUTER_SN1_GEN_H
#define ROUTER_SN1_GEN_H

#include <stdint.h>


/*
 * Remote reset mask of one port (RR_RESET_MASK, 0x18 from the port base). Bit L
 * minus 1 is the reset-allowed bit for link L (RRM_RESETOK). The header names
 * the bit but not what a reset does with it. The kernel code that reads it is
 * in the router census.
 */
/* reset_mask: rw64, reset unknown; Linux v2.5.0 ia64 SN router header
 * (RR_LOCAL_TABLE0, RR_LOCAL_TABLE, RR_RESET_MASK, RRM_RESETOK, RTABLE_SHFT,
 * RTABLE_MASK, MAX_ROUTER_PORTS, RR_LOCAL_ENTRIES, RR_META_ENTRIES) */
#define ROUTER_SN1_RESET_MASK_OFFSET                 0x18u /* established */

/*
 * Local routing table of one port: entry x sits at 0x200 plus 8 times x from
 * the port base (RR_LOCAL_TABLE). The header defines eight 3-bit fields, one
 * per link. SGI's router diagnostic requires bits above 11 to read zero
 * (inferred for the silicon), so link4 to link8 are header positions the part
 * does not store. The header gives no meaning for a field value, and the 4-bit
 * stride leaves bits 31 to 63 unnamed. The PROM writes a whole 4-bit value into
 * each field slot, so firmware uses bit 3 of a slot (in the unset marker 0xf)
 * though the header names only three bits. The SHub 1 PROM's table for the same
 * part number names only three slots (devices/router_nl3), so the link1 to
 * link8 reading of the header macro is doubtful. Reset unknown.
 */
/* local_table: rw64, reset unknown; Linux v2.5.0 ia64 SN router header
 * (RR_LOCAL_TABLE0, RR_LOCAL_TABLE, RR_RESET_MASK, RRM_RESETOK, RTABLE_SHFT,
 * RTABLE_MASK, MAX_ROUTER_PORTS, RR_LOCAL_ENTRIES, RR_META_ENTRIES) */
#define ROUTER_SN1_LOCAL_TABLE_OFFSET                0x200u /* established */
#define ROUTER_SN1_LOCAL_TABLE_COUNT                 128
#define ROUTER_SN1_LOCAL_TABLE_STRIDE                8
#define ROUTER_SN1_LOCAL_TABLE_LINK8_SHIFT           28 /* inferred */
#define ROUTER_SN1_LOCAL_TABLE_LINK8_MASK            0x7ull
#define ROUTER_SN1_LOCAL_TABLE_LINK8_INPLACE (ROUTER_SN1_LOCAL_TABLE_LINK8_MASK << ROUTER_SN1_LOCAL_TABLE_LINK8_SHIFT)
#define ROUTER_SN1_LOCAL_TABLE_LINK7_SHIFT           24 /* inferred */
#define ROUTER_SN1_LOCAL_TABLE_LINK7_MASK            0x7ull
#define ROUTER_SN1_LOCAL_TABLE_LINK7_INPLACE (ROUTER_SN1_LOCAL_TABLE_LINK7_MASK << ROUTER_SN1_LOCAL_TABLE_LINK7_SHIFT)
#define ROUTER_SN1_LOCAL_TABLE_LINK6_SHIFT           20 /* inferred */
#define ROUTER_SN1_LOCAL_TABLE_LINK6_MASK            0x7ull
#define ROUTER_SN1_LOCAL_TABLE_LINK6_INPLACE (ROUTER_SN1_LOCAL_TABLE_LINK6_MASK << ROUTER_SN1_LOCAL_TABLE_LINK6_SHIFT)
#define ROUTER_SN1_LOCAL_TABLE_LINK5_SHIFT           16 /* inferred */
#define ROUTER_SN1_LOCAL_TABLE_LINK5_MASK            0x7ull
#define ROUTER_SN1_LOCAL_TABLE_LINK5_INPLACE (ROUTER_SN1_LOCAL_TABLE_LINK5_MASK << ROUTER_SN1_LOCAL_TABLE_LINK5_SHIFT)
#define ROUTER_SN1_LOCAL_TABLE_LINK4_SHIFT           12 /* inferred */
#define ROUTER_SN1_LOCAL_TABLE_LINK4_MASK            0x7ull
#define ROUTER_SN1_LOCAL_TABLE_LINK4_INPLACE (ROUTER_SN1_LOCAL_TABLE_LINK4_MASK << ROUTER_SN1_LOCAL_TABLE_LINK4_SHIFT)
#define ROUTER_SN1_LOCAL_TABLE_LINK3_SHIFT           8 /* inferred */
#define ROUTER_SN1_LOCAL_TABLE_LINK3_MASK            0x7ull
#define ROUTER_SN1_LOCAL_TABLE_LINK3_INPLACE (ROUTER_SN1_LOCAL_TABLE_LINK3_MASK << ROUTER_SN1_LOCAL_TABLE_LINK3_SHIFT)
#define ROUTER_SN1_LOCAL_TABLE_LINK2_SHIFT           4 /* inferred */
#define ROUTER_SN1_LOCAL_TABLE_LINK2_MASK            0x7ull
#define ROUTER_SN1_LOCAL_TABLE_LINK2_INPLACE (ROUTER_SN1_LOCAL_TABLE_LINK2_MASK << ROUTER_SN1_LOCAL_TABLE_LINK2_SHIFT)
#define ROUTER_SN1_LOCAL_TABLE_LINK1_SHIFT           0 /* inferred */
#define ROUTER_SN1_LOCAL_TABLE_LINK1_MASK            0x7ull
#define ROUTER_SN1_LOCAL_TABLE_LINK1_INPLACE (ROUTER_SN1_LOCAL_TABLE_LINK1_MASK << ROUTER_SN1_LOCAL_TABLE_LINK1_SHIFT)

#define ROUTER_SN1_LOCAL_ENTRIES                     0x80u /* established */
#define ROUTER_SN1_MAX_PORTS                         0x8u /* established */
#define ROUTER_SN1_META_ENTRIES                      0x10u /* established */
#define ROUTER_SN1_RTABLE_FIELD_BITS                 0x3u /* established */
#define ROUTER_SN1_RTABLE_FIELD_STRIDE_BITS          0x4u /* established */

#endif /* ROUTER_SN1_GEN_H */
