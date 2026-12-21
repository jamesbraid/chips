/* generated from devices/uv_bau/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 0a92b361906ec7ab8375826da655ef3715f4de6755731ff24ba3b770cc073c14 */
/* UV broadcast assist unit (BAU): descriptor, payload queue and constants */
#ifndef UV_BAU_GEN_H
#define UV_BAU_GEN_H

#include <stdint.h>


/*
 * High dword of the UV2 and UV3 message header at descriptor bytes 0x28 to 0x2f
 * (the 16-byte header starts at 0x20: the driver's struct places it after the
 * 32-byte distribution vector), bit positions counted from the dword (header
 * bit minus 64).
 */
/* word DESC_HDR_HI: 64 bits; Linux v5.3 SGI UV broadcast assist unit header and
 * TLB shootdown driver (GPL) */
#define UV_BAU_DESC_HDR_HI_WIDTH                     64 /* established */
#define UV_BAU_DESC_HDR_HI_COMMAND_SHIFT             56 /* established */
#define UV_BAU_DESC_HDR_HI_COMMAND_MASK              0xffull
#define UV_BAU_DESC_HDR_HI_COMMAND_INPLACE (UV_BAU_DESC_HDR_HI_COMMAND_MASK << UV_BAU_DESC_HDR_HI_COMMAND_SHIFT)
#define UV_BAU_DESC_HDR_HI_MULTILEVEL_SHIFT          31 /* established */
#define UV_BAU_DESC_HDR_HI_MULTILEVEL_MASK           0x1ull
#define UV_BAU_DESC_HDR_HI_MULTILEVEL_INPLACE (UV_BAU_DESC_HDR_HI_MULTILEVEL_MASK << UV_BAU_DESC_HDR_HI_MULTILEVEL_SHIFT)
#define UV_BAU_DESC_HDR_HI_CHAINING_SHIFT            30 /* established */
#define UV_BAU_DESC_HDR_HI_CHAINING_MASK             0x1ull
#define UV_BAU_DESC_HDR_HI_CHAINING_INPLACE (UV_BAU_DESC_HDR_HI_CHAINING_MASK << UV_BAU_DESC_HDR_HI_CHAINING_SHIFT)
#define UV_BAU_DESC_HDR_HI_SEQUENCE_SHIFT            14 /* established */
#define UV_BAU_DESC_HDR_HI_SEQUENCE_MASK             0xffffull
#define UV_BAU_DESC_HDR_HI_SEQUENCE_INPLACE (UV_BAU_DESC_HDR_HI_SEQUENCE_MASK << UV_BAU_DESC_HDR_HI_SEQUENCE_SHIFT)
#define UV_BAU_DESC_HDR_HI_FAIRNESS_SHIFT            11 /* established */
#define UV_BAU_DESC_HDR_HI_FAIRNESS_MASK             0x7ull
#define UV_BAU_DESC_HDR_HI_FAIRNESS_INPLACE (UV_BAU_DESC_HDR_HI_FAIRNESS_MASK << UV_BAU_DESC_HDR_HI_FAIRNESS_SHIFT)

/*
 * Low dword of the UV2 and UV3 message header (descriptor bytes 0x20 to 0x27
 * and the high dword DESC_HDR_HI at 0x28 to 0x2f: the message header follows
 * the 32-byte distribution vector and precedes the payload, in the driver's
 * struct order). Only fields the driver sets or reads are listed; the rest are
 * reserved or payload.
 */
/* word DESC_HDR_LO: 64 bits; Linux v5.3 SGI UV broadcast assist unit header and
 * TLB shootdown driver (GPL) */
#define UV_BAU_DESC_HDR_LO_WIDTH                     64 /* established */
#define UV_BAU_DESC_HDR_LO_SWACK_FLAG_SHIFT          52 /* established */
#define UV_BAU_DESC_HDR_LO_SWACK_FLAG_MASK           0x1ull
#define UV_BAU_DESC_HDR_LO_SWACK_FLAG_INPLACE (UV_BAU_DESC_HDR_LO_SWACK_FLAG_MASK << UV_BAU_DESC_HDR_LO_SWACK_FLAG_SHIFT)
#define UV_BAU_DESC_HDR_LO_CANCELED_SHIFT            25 /* established */
#define UV_BAU_DESC_HDR_LO_CANCELED_MASK             0x1ull
#define UV_BAU_DESC_HDR_LO_CANCELED_INPLACE (UV_BAU_DESC_HDR_LO_CANCELED_MASK << UV_BAU_DESC_HDR_LO_CANCELED_SHIFT)
#define UV_BAU_DESC_HDR_LO_MSG_TYPE_SHIFT            22 /* established */
#define UV_BAU_DESC_HDR_LO_MSG_TYPE_MASK             0x7ull
#define UV_BAU_DESC_HDR_LO_MSG_TYPE_INPLACE (UV_BAU_DESC_HDR_LO_MSG_TYPE_MASK << UV_BAU_DESC_HDR_LO_MSG_TYPE_SHIFT)
#define UV_BAU_DESC_HDR_LO_REPLIED_TO_SHIFT          21 /* established */
#define UV_BAU_DESC_HDR_LO_REPLIED_TO_MASK           0x1ull
#define UV_BAU_DESC_HDR_LO_REPLIED_TO_INPLACE (UV_BAU_DESC_HDR_LO_REPLIED_TO_MASK << UV_BAU_DESC_HDR_LO_REPLIED_TO_SHIFT)
#define UV_BAU_DESC_HDR_LO_DEST_SUBNODEID_SHIFT      15 /* established */
#define UV_BAU_DESC_HDR_LO_DEST_SUBNODEID_MASK       0x1full
#define UV_BAU_DESC_HDR_LO_DEST_SUBNODEID_INPLACE (UV_BAU_DESC_HDR_LO_DEST_SUBNODEID_MASK << UV_BAU_DESC_HDR_LO_DEST_SUBNODEID_SHIFT)
#define UV_BAU_DESC_HDR_LO_BASE_DEST_NASID_SHIFT     0 /* established */
#define UV_BAU_DESC_HDR_LO_BASE_DEST_NASID_MASK      0x7fffull
#define UV_BAU_DESC_HDR_LO_BASE_DEST_NASID_INPLACE (UV_BAU_DESC_HDR_LO_BASE_DEST_NASID_MASK << UV_BAU_DESC_HDR_LO_BASE_DEST_NASID_SHIFT)

/*
 * High dword of the UV1 message header, bit positions counted from the dword
 * (header bit minus 64).
 */
/* word DESC_HDR_UV1_HI: 64 bits; Linux v5.3 SGI UV broadcast assist unit header
 * and TLB shootdown driver (GPL) */
#define UV_BAU_DESC_HDR_UV1_HI_WIDTH                 64 /* established */
#define UV_BAU_DESC_HDR_UV1_HI_CHAINING_SHIFT        42 /* established */
#define UV_BAU_DESC_HDR_UV1_HI_CHAINING_MASK         0x1ull
#define UV_BAU_DESC_HDR_UV1_HI_CHAINING_INPLACE (UV_BAU_DESC_HDR_UV1_HI_CHAINING_MASK << UV_BAU_DESC_HDR_UV1_HI_CHAINING_SHIFT)
#define UV_BAU_DESC_HDR_UV1_HI_MULTILEVEL_SHIFT      41 /* established */
#define UV_BAU_DESC_HDR_UV1_HI_MULTILEVEL_MASK       0x1ull
#define UV_BAU_DESC_HDR_UV1_HI_MULTILEVEL_INPLACE (UV_BAU_DESC_HDR_UV1_HI_MULTILEVEL_MASK << UV_BAU_DESC_HDR_UV1_HI_MULTILEVEL_SHIFT)
#define UV_BAU_DESC_HDR_UV1_HI_FAIRNESS_SHIFT        38 /* established */
#define UV_BAU_DESC_HDR_UV1_HI_FAIRNESS_MASK         0x7ull
#define UV_BAU_DESC_HDR_UV1_HI_FAIRNESS_INPLACE (UV_BAU_DESC_HDR_UV1_HI_FAIRNESS_MASK << UV_BAU_DESC_HDR_UV1_HI_FAIRNESS_SHIFT)
#define UV_BAU_DESC_HDR_UV1_HI_INT_BOTH_SHIFT        37 /* established */
#define UV_BAU_DESC_HDR_UV1_HI_INT_BOTH_MASK         0x1ull
#define UV_BAU_DESC_HDR_UV1_HI_INT_BOTH_INPLACE (UV_BAU_DESC_HDR_UV1_HI_INT_BOTH_MASK << UV_BAU_DESC_HDR_UV1_HI_INT_BOTH_SHIFT)
#define UV_BAU_DESC_HDR_UV1_HI_SWACK_FLAG_SHIFT      25 /* established */
#define UV_BAU_DESC_HDR_UV1_HI_SWACK_FLAG_MASK       0x1ull
#define UV_BAU_DESC_HDR_UV1_HI_SWACK_FLAG_INPLACE (UV_BAU_DESC_HDR_UV1_HI_SWACK_FLAG_MASK << UV_BAU_DESC_HDR_UV1_HI_SWACK_FLAG_SHIFT)

/*
 * Low dword of the UV1 message header (header bits 63:0). Only fields the
 * driver sets or reads are listed; the rest are reserved or payload.
 */
/* word DESC_HDR_UV1_LO: 64 bits; Linux v5.3 SGI UV broadcast assist unit header
 * and TLB shootdown driver (GPL) */
#define UV_BAU_DESC_HDR_UV1_LO_WIDTH                 64 /* established */
#define UV_BAU_DESC_HDR_UV1_LO_CANCELED_SHIFT        62 /* established */
#define UV_BAU_DESC_HDR_UV1_LO_CANCELED_MASK         0x1ull
#define UV_BAU_DESC_HDR_UV1_LO_CANCELED_INPLACE (UV_BAU_DESC_HDR_UV1_LO_CANCELED_MASK << UV_BAU_DESC_HDR_UV1_LO_CANCELED_SHIFT)
#define UV_BAU_DESC_HDR_UV1_LO_MSG_TYPE_SHIFT        59 /* established */
#define UV_BAU_DESC_HDR_UV1_LO_MSG_TYPE_MASK         0x7ull
#define UV_BAU_DESC_HDR_UV1_LO_MSG_TYPE_INPLACE (UV_BAU_DESC_HDR_UV1_LO_MSG_TYPE_MASK << UV_BAU_DESC_HDR_UV1_LO_MSG_TYPE_SHIFT)
#define UV_BAU_DESC_HDR_UV1_LO_REPLIED_TO_SHIFT      58 /* established */
#define UV_BAU_DESC_HDR_UV1_LO_REPLIED_TO_MASK       0x1ull
#define UV_BAU_DESC_HDR_UV1_LO_REPLIED_TO_INPLACE (UV_BAU_DESC_HDR_UV1_LO_REPLIED_TO_MASK << UV_BAU_DESC_HDR_UV1_LO_REPLIED_TO_SHIFT)
#define UV_BAU_DESC_HDR_UV1_LO_SEQUENCE_SHIFT        41 /* established */
#define UV_BAU_DESC_HDR_UV1_LO_SEQUENCE_MASK         0xffffull
#define UV_BAU_DESC_HDR_UV1_LO_SEQUENCE_INPLACE (UV_BAU_DESC_HDR_UV1_LO_SEQUENCE_MASK << UV_BAU_DESC_HDR_UV1_LO_SEQUENCE_SHIFT)
#define UV_BAU_DESC_HDR_UV1_LO_COMMAND_SHIFT         21 /* established */
#define UV_BAU_DESC_HDR_UV1_LO_COMMAND_MASK          0xffull
#define UV_BAU_DESC_HDR_UV1_LO_COMMAND_INPLACE (UV_BAU_DESC_HDR_UV1_LO_COMMAND_MASK << UV_BAU_DESC_HDR_UV1_LO_COMMAND_SHIFT)
#define UV_BAU_DESC_HDR_UV1_LO_BASE_DEST_NASID_SHIFT 6 /* established */
#define UV_BAU_DESC_HDR_UV1_LO_BASE_DEST_NASID_MASK  0x7fffull
#define UV_BAU_DESC_HDR_UV1_LO_BASE_DEST_NASID_INPLACE (UV_BAU_DESC_HDR_UV1_LO_BASE_DEST_NASID_MASK << UV_BAU_DESC_HDR_UV1_LO_BASE_DEST_NASID_SHIFT)
#define UV_BAU_DESC_HDR_UV1_LO_DEST_SUBNODEID_SHIFT  0 /* established */
#define UV_BAU_DESC_HDR_UV1_LO_DEST_SUBNODEID_MASK   0x3full
#define UV_BAU_DESC_HDR_UV1_LO_DEST_SUBNODEID_INPLACE (UV_BAU_DESC_HDR_UV1_LO_DEST_SUBNODEID_MASK << UV_BAU_DESC_HDR_UV1_LO_DEST_SUBNODEID_SHIFT)

/*
 * First payload dword, all generations.
 */
/* word DESC_PAYLOAD_DW0: 64 bits; Linux v5.3 SGI UV broadcast assist unit
 * header and TLB shootdown driver (GPL) */
#define UV_BAU_DESC_PAYLOAD_DW0_WIDTH                64 /* established */
#define UV_BAU_DESC_PAYLOAD_DW0_ADDRESS_SHIFT        0 /* established */
#define UV_BAU_DESC_PAYLOAD_DW0_ADDRESS_MASK         0xffffffffffffffffull
#define UV_BAU_DESC_PAYLOAD_DW0_ADDRESS_INPLACE (UV_BAU_DESC_PAYLOAD_DW0_ADDRESS_MASK << UV_BAU_DESC_PAYLOAD_DW0_ADDRESS_SHIFT)

/*
 * Second payload dword on UV1 to UV3; the upper 32 bits are unused.
 */
/* word DESC_PAYLOAD_DW1_UV123: 64 bits; Linux v5.3 SGI UV broadcast assist unit
 * header and TLB shootdown driver (GPL) */
#define UV_BAU_DESC_PAYLOAD_DW1_UV123_WIDTH          64 /* established */
/* established */
#define UV_BAU_DESC_PAYLOAD_DW1_UV123_ACKNOWLEDGE_COUNT_SHIFT 16
#define UV_BAU_DESC_PAYLOAD_DW1_UV123_ACKNOWLEDGE_COUNT_MASK 0xffffull
#define UV_BAU_DESC_PAYLOAD_DW1_UV123_ACKNOWLEDGE_COUNT_INPLACE (UV_BAU_DESC_PAYLOAD_DW1_UV123_ACKNOWLEDGE_COUNT_MASK << UV_BAU_DESC_PAYLOAD_DW1_UV123_ACKNOWLEDGE_COUNT_SHIFT)
#define UV_BAU_DESC_PAYLOAD_DW1_UV123_SENDING_CPU_SHIFT 0 /* established */
#define UV_BAU_DESC_PAYLOAD_DW1_UV123_SENDING_CPU_MASK 0xffffull
#define UV_BAU_DESC_PAYLOAD_DW1_UV123_SENDING_CPU_INPLACE (UV_BAU_DESC_PAYLOAD_DW1_UV123_SENDING_CPU_MASK << UV_BAU_DESC_PAYLOAD_DW1_UV123_SENDING_CPU_SHIFT)

/*
 * Second payload dword on UV4.
 */
/* word DESC_PAYLOAD_DW1_UV4: 64 bits; Linux v5.3 SGI UV broadcast assist unit
 * header and TLB shootdown driver (GPL) */
#define UV_BAU_DESC_PAYLOAD_DW1_UV4_WIDTH            64 /* established */
#define UV_BAU_DESC_PAYLOAD_DW1_UV4_QUALIFIER_SHIFT  40 /* inferred */
#define UV_BAU_DESC_PAYLOAD_DW1_UV4_QUALIFIER_MASK   0xffffffull
#define UV_BAU_DESC_PAYLOAD_DW1_UV4_QUALIFIER_INPLACE (UV_BAU_DESC_PAYLOAD_DW1_UV4_QUALIFIER_MASK << UV_BAU_DESC_PAYLOAD_DW1_UV4_QUALIFIER_SHIFT)
#define UV_BAU_DESC_PAYLOAD_DW1_UV4_ACKNOWLEDGE_COUNT_SHIFT 16 /* established */
#define UV_BAU_DESC_PAYLOAD_DW1_UV4_ACKNOWLEDGE_COUNT_MASK 0xffffull
#define UV_BAU_DESC_PAYLOAD_DW1_UV4_ACKNOWLEDGE_COUNT_INPLACE (UV_BAU_DESC_PAYLOAD_DW1_UV4_ACKNOWLEDGE_COUNT_MASK << UV_BAU_DESC_PAYLOAD_DW1_UV4_ACKNOWLEDGE_COUNT_SHIFT)
#define UV_BAU_DESC_PAYLOAD_DW1_UV4_SENDING_CPU_SHIFT 0 /* established */
#define UV_BAU_DESC_PAYLOAD_DW1_UV4_SENDING_CPU_MASK 0xffffull
#define UV_BAU_DESC_PAYLOAD_DW1_UV4_SENDING_CPU_INPLACE (UV_BAU_DESC_PAYLOAD_DW1_UV4_SENDING_CPU_MASK << UV_BAU_DESC_PAYLOAD_DW1_UV4_SENDING_CPU_SHIFT)

/*
 * Destination queue entry, bytes 0 to 7. An entry is 32 bytes; bytes 24 to 31
 * are unused.
 */
/* word PQ_ENTRY_DW0: 64 bits; Linux v5.3 SGI UV broadcast assist unit header
 * and TLB shootdown driver (GPL) */
#define UV_BAU_PQ_ENTRY_DW0_WIDTH                    64 /* established */
#define UV_BAU_PQ_ENTRY_DW0_ADDRESS_SHIFT            0 /* established */
#define UV_BAU_PQ_ENTRY_DW0_ADDRESS_MASK             0xffffffffffffffffull
#define UV_BAU_PQ_ENTRY_DW0_ADDRESS_INPLACE (UV_BAU_PQ_ENTRY_DW0_ADDRESS_MASK << UV_BAU_PQ_ENTRY_DW0_ADDRESS_SHIFT)

/*
 * Destination queue entry, bytes 8 to 15.
 */
/* word PQ_ENTRY_DW1: 64 bits; Linux v5.3 SGI UV broadcast assist unit header
 * and TLB shootdown driver (GPL) */
#define UV_BAU_PQ_ENTRY_DW1_WIDTH                    64 /* established */
#define UV_BAU_PQ_ENTRY_DW1_SWACK_VEC_SHIFT          56 /* established */
#define UV_BAU_PQ_ENTRY_DW1_SWACK_VEC_MASK           0xffull
#define UV_BAU_PQ_ENTRY_DW1_SWACK_VEC_INPLACE (UV_BAU_PQ_ENTRY_DW1_SWACK_VEC_MASK << UV_BAU_PQ_ENTRY_DW1_SWACK_VEC_SHIFT)
#define UV_BAU_PQ_ENTRY_DW1_CANCELED_SHIFT           36 /* inferred */
#define UV_BAU_PQ_ENTRY_DW1_CANCELED_MASK            0x1ull
#define UV_BAU_PQ_ENTRY_DW1_CANCELED_INPLACE (UV_BAU_PQ_ENTRY_DW1_CANCELED_MASK << UV_BAU_PQ_ENTRY_DW1_CANCELED_SHIFT)
#define UV_BAU_PQ_ENTRY_DW1_MSG_TYPE_SHIFT           33 /* inferred */
#define UV_BAU_PQ_ENTRY_DW1_MSG_TYPE_MASK            0x7ull
#define UV_BAU_PQ_ENTRY_DW1_MSG_TYPE_INPLACE (UV_BAU_PQ_ENTRY_DW1_MSG_TYPE_MASK << UV_BAU_PQ_ENTRY_DW1_MSG_TYPE_SHIFT)
#define UV_BAU_PQ_ENTRY_DW1_REPLIED_TO_SHIFT         32 /* inferred */
#define UV_BAU_PQ_ENTRY_DW1_REPLIED_TO_MASK          0x1ull
#define UV_BAU_PQ_ENTRY_DW1_REPLIED_TO_INPLACE (UV_BAU_PQ_ENTRY_DW1_REPLIED_TO_MASK << UV_BAU_PQ_ENTRY_DW1_REPLIED_TO_SHIFT)
#define UV_BAU_PQ_ENTRY_DW1_ACKNOWLEDGE_COUNT_SHIFT  16 /* established */
#define UV_BAU_PQ_ENTRY_DW1_ACKNOWLEDGE_COUNT_MASK   0xffffull
#define UV_BAU_PQ_ENTRY_DW1_ACKNOWLEDGE_COUNT_INPLACE (UV_BAU_PQ_ENTRY_DW1_ACKNOWLEDGE_COUNT_MASK << UV_BAU_PQ_ENTRY_DW1_ACKNOWLEDGE_COUNT_SHIFT)
#define UV_BAU_PQ_ENTRY_DW1_SENDING_CPU_SHIFT        0 /* established */
#define UV_BAU_PQ_ENTRY_DW1_SENDING_CPU_MASK         0xffffull
#define UV_BAU_PQ_ENTRY_DW1_SENDING_CPU_INPLACE (UV_BAU_PQ_ENTRY_DW1_SENDING_CPU_MASK << UV_BAU_PQ_ENTRY_DW1_SENDING_CPU_SHIFT)

/*
 * Destination queue entry, bytes 16 to 23.
 */
/* word PQ_ENTRY_DW2: 64 bits; Linux v5.3 SGI UV broadcast assist unit header
 * and TLB shootdown driver (GPL) */
#define UV_BAU_PQ_ENTRY_DW2_WIDTH                    64 /* established */
#define UV_BAU_PQ_ENTRY_DW2_NUMBER_OF_CPUS_SHIFT     32 /* established */
#define UV_BAU_PQ_ENTRY_DW2_NUMBER_OF_CPUS_MASK      0xffffffffull
#define UV_BAU_PQ_ENTRY_DW2_NUMBER_OF_CPUS_INPLACE (UV_BAU_PQ_ENTRY_DW2_NUMBER_OF_CPUS_MASK << UV_BAU_PQ_ENTRY_DW2_NUMBER_OF_CPUS_SHIFT)
#define UV_BAU_PQ_ENTRY_DW2_SEQUENCE_SHIFT           0 /* established */
#define UV_BAU_PQ_ENTRY_DW2_SEQUENCE_MASK            0xffffull
#define UV_BAU_PQ_ENTRY_DW2_SEQUENCE_INPLACE (UV_BAU_PQ_ENTRY_DW2_SEQUENCE_MASK << UV_BAU_PQ_ENTRY_DW2_SEQUENCE_SHIFT)

#define UV_BAU_DESC_BYTES                            0x40u /* established */
#define UV_BAU_DESC_QUALIFIER                        0x534749u /* established */
#define UV_BAU_DISTRIBUTION_BITS                     0x100u /* established */
#define UV_BAU_DS_ACTIVE                             0x1u /* established */
#define UV_BAU_DS_DESTINATION_TIMEOUT                0x2u /* established */
#define UV_BAU_DS_IDLE                               0x0u /* established */
#define UV_BAU_DS_SOURCE_TIMEOUT                     0x3u /* established */
#define UV_BAU_ITEMS_PER_SET                         0x8u /* established */
#define UV_BAU_LB_SUBNODEID                          0x10u /* established */
#define UV_BAU_MSG_NOOP                              0x0u /* established */
#define UV_BAU_MSG_REGULAR                           0x1u /* established */
#define UV_BAU_MSG_RETRY                             0x2u /* established */
#define UV_BAU_NUM_SETS                              0x40u /* established */
#define UV_BAU_PAYLOADQ_GNODE_SHIFT                  0x31u /* established */
#define UV_BAU_PAYLOAD_QUEUE_ENTRIES                 0x14u /* established */
#define UV_BAU_PAYLOAD_QUEUE_ENTRY_BYTES             0x20u /* established */
#define UV_BAU_SW_ACK_RESOURCES                      0x8u /* established */
#define UV_BAU_UV1_ENDPOINT_COMMAND                  0x38u /* established */
#define UV_BAU_UV1_SOFT_ACK_PERIOD                   0x9u /* established */
#define UV_BAU_UV2_DESC_BUSY                         0x2u /* established */
#define UV_BAU_UV2_DESC_DEST_PUT_ERR                 0x7u /* established */
#define UV_BAU_UV2_DESC_DEST_STRONG_NACK             0x5u /* established */
#define UV_BAU_UV2_DESC_DEST_TIMEOUT                 0x4u /* established */
#define UV_BAU_UV2_DESC_IDLE                         0x0u /* established */
#define UV_BAU_UV2_DESC_SOURCE_TIMEOUT               0x6u /* established */
#define UV_BAU_UV2_ENDPOINT_COMMAND                  0x28u /* established */
#define UV_BAU_UV2_SOFT_ACK_PERIOD                   0xfu /* established */

#endif /* UV_BAU_GEN_H */
