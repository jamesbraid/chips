<!-- generated from devices/uv_bau/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 7b784fec6a468f4ab8f5bf817006cf071c564c28281bd0f3d53d082224c26387 -->

# UV broadcast assist unit (BAU): descriptor, payload queue and constants

The BAU registers are in the per-generation hub units (names containing BAU). This unit holds what the registers point at: the 64-byte activation descriptor and the destination payload queue entry, plus the constants the TLB shootdown driver uses. Positions come from the driver's bitfield structs, packed least-significant first in 32-bit units. Role text paraphrases the driver and is software expectation.

Unit `uv_bau`, macro prefix `UV_BAU`.
Default source: Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL).

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `DESC_HDR_HI` | 64 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) |
| `DESC_HDR_LO` | 64 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) |
| `DESC_HDR_UV1_HI` | 64 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) |
| `DESC_HDR_UV1_LO` | 64 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) |
| `DESC_PAYLOAD_DW0` | 64 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) |
| `DESC_PAYLOAD_DW1_UV123` | 64 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) |
| `DESC_PAYLOAD_DW1_UV4` | 64 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) |
| `PQ_ENTRY_DW0` | 64 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) |
| `PQ_ENTRY_DW1` | 64 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) |
| `PQ_ENTRY_DW2` | 64 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) |

### Word `DESC_HDR_HI`

High dword of the UV2 and UV3 message header at descriptor bytes 0x28 to 0x2f (the 16-byte header starts at 0x20: the driver's struct places it after the 32-byte distribution vector), bit positions counted from the dword (header bit minus 64).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `command` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Message type, the endpoint interrupt command. |
| 31 | `multilevel` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Multilevel multicast format; zero for TLB shootdowns. |
| 30 | `chaining` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Next descriptor is part of this activation. |
| 29:14 | `sequence` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Message sequence number. |
| 13:11 | `fairness` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Usually zero. |

### Word `DESC_HDR_LO`

Low dword of the UV2 and UV3 message header (descriptor bytes 0x20 to 0x27 and the high dword DESC_HDR_HI at 0x28 to 0x2f: the message header follows the 32-byte distribution vector and precedes the payload, in the driver's struct order). Only fields the driver sets or reads are listed; the rest are reserved or payload.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 52 | `swack_flag` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Destination interrupt waits for a software acknowledge. |
| 25 | `canceled` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Message canceled; the resource is to be freed. |
| 24:22 | `msg_type` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Software message type. |
| 21 | `replied_to` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Sent as 0; the destination sets it when it has answered. |
| 19:15 | `dest_subnodeid` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Must be 0x10, the local block. |
| 14:0 | `base_dest_nasid` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Nasid of the first destination in the distribution vector. |

### Word `DESC_HDR_UV1_HI`

High dword of the UV1 message header, bit positions counted from the dword (header bit minus 64).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 42 | `chaining` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Next descriptor is part of this activation. |
| 41 | `multilevel` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Multilevel multicast format; zero for TLB shootdowns. |
| 40:38 | `fairness` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Usually zero. |
| 37 | `int_both` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Interrupt both sockets of the destination hub; the driver sets it. |
| 25 | `swack_flag` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Destination interrupt waits for a software acknowledge. |

### Word `DESC_HDR_UV1_LO`

Low dword of the UV1 message header (header bits 63:0). Only fields the driver sets or reads are listed; the rest are reserved or payload.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `canceled` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Message canceled; the resource is to be freed. |
| 61:59 | `msg_type` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Software message type. |
| 58 | `replied_to` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Sent as 0; the destination sets it when it has answered. |
| 56:41 | `sequence` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Message sequence number. |
| 28:21 | `command` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Message type, 0x38 for the endpoint interrupt. |
| 20:6 | `base_dest_nasid` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Nasid of the first destination in the distribution vector. |
| 5:0 | `dest_subnodeid` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Must be 0x10, the local block. |

### Word `DESC_PAYLOAD_DW0`

First payload dword, all generations.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `address` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Page address, or all ones for all TLBs of the cpu. |

### Word `DESC_PAYLOAD_DW1_UV123`

Second payload dword on UV1 to UV3; the upper 32 bits are unused.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `acknowledge_count` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Cpus on the destination hub that received the interrupt. |
| 15:0 | `sending_cpu` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Cpu that sent the message. |

### Word `DESC_PAYLOAD_DW1_UV4`

Second payload dword on UV4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:40 | `qualifier` | inferred |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Set by the source to DESC_QUALIFIER so the destination can check the origin; position from the declared bitfield order after an 8-bit reserved field. |
| 31:16 | `acknowledge_count` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Cpus on the destination hub that received the interrupt. |
| 15:0 | `sending_cpu` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Cpu that sent the message. |

### Word `PQ_ENTRY_DW0`

Destination queue entry, bytes 0 to 7. An entry is 32 bytes; bytes 24 to 31 are unused.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `address` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Page address, or all ones for all TLBs of the cpu. |

### Word `PQ_ENTRY_DW1`

Destination queue entry, bytes 8 to 15.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `swack_vec` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Software acknowledge resource vector, written by the hub; the driver treats a nonzero value as a valid message. |
| 36 | `canceled` | inferred |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Sent as 0 by the source; position from the declared bitfield order. |
| 35:33 | `msg_type` | inferred |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Software message type; position from the declared bitfield order. |
| 32 | `replied_to` | inferred |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Sent as 0 by the source; position from the declared bitfield order in byte 12. |
| 31:16 | `acknowledge_count` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Filled in by the destination. |
| 15:0 | `sending_cpu` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Cpu that sent the message. |

### Word `PQ_ENTRY_DW2`

Destination queue entry, bytes 16 to 23.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `number_of_cpus` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Filled in at the destination. |
| 15:0 | `sequence` | established |  | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Message sequence number. |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `DESC_BYTES` | 0x40 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Size of one activation descriptor. |
| `DESC_QUALIFIER` | 0x534749 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | UV4 payload qualifier the source sets so the destination can verify the origin (ASCII SGI). |
| `DISTRIBUTION_BITS` | 0x100 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Destination bit vector in bytes 0 to 31 of the descriptor: bit n is the node whose number is the base destination nasid plus n times 2 (multi-unicast mode, multilevel flag 0). |
| `DS_ACTIVE` | 0x1 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | UV1 descriptor status: active. |
| `DS_DESTINATION_TIMEOUT` | 0x2 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | UV1 descriptor status: destination timeout. |
| `DS_IDLE` | 0x0 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | UV1 two-bit descriptor status in the activation status registers: idle. |
| `DS_SOURCE_TIMEOUT` | 0x3 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | UV1 descriptor status: source timeout. |
| `ITEMS_PER_SET` | 0x8 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Descriptors per set; a set is 512 bytes and the driver uses the first of each. |
| `LB_SUBNODEID` | 0x10 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Destination subnode id every descriptor carries: the local block. |
| `MSG_NOOP` | 0x0 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Software message type. |
| `MSG_REGULAR` | 0x1 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Software message type: first transmission. |
| `MSG_RETRY` | 0x2 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Software message type: retransmission. |
| `NUM_SETS` | 0x40 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Descriptor sets, selected by the 6-bit index written to the activation control register. |
| `PAYLOADQ_GNODE_SHIFT` | 0x31 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Position of the home node number in the payload queue first pointer before UV4. |
| `PAYLOAD_QUEUE_ENTRIES` | 0x14 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Entries the driver allots to the destination payload queue. |
| `PAYLOAD_QUEUE_ENTRY_BYTES` | 0x20 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Bytes per queue entry in software acknowledge mode; 17 usable, the software ack vector in byte 15. |
| `SW_ACK_RESOURCES` | 0x8 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Destination software acknowledge resources, one pending and one timeout bit each in the acknowledge register. |
| `UV1_ENDPOINT_COMMAND` | 0x38 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Command code of the endpoint interrupt message on UV1. |
| `UV1_SOFT_ACK_PERIOD` | 0x9 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Soft ack timeout period the driver programs on UV1. |
| `UV2_DESC_BUSY` | 0x2 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | UV2 descriptor state: busy. |
| `UV2_DESC_DEST_PUT_ERR` | 0x7 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | UV2 descriptor state: destination side put failed. |
| `UV2_DESC_DEST_STRONG_NACK` | 0x5 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | UV2 descriptor state: destination rejected the interrupt. |
| `UV2_DESC_DEST_TIMEOUT` | 0x4 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | UV2 descriptor state: software ack timeout at the destination. |
| `UV2_DESC_IDLE` | 0x0 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | UV2 and later: status code with bit 2 error, bit 1 busy, bit 0 aux error (the driver shifts the two status-register bits left by one and ORs the aux bit from status register 2 on UV4 only): idle. |
| `UV2_DESC_SOURCE_TIMEOUT` | 0x6 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | UV2 descriptor state: source side timeout. |
| `UV2_ENDPOINT_COMMAND` | 0x28 | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Command code of the endpoint interrupt message on UV2 and later. |
| `UV2_SOFT_ACK_PERIOD` | 0xf | established | Linux v5.3 SGI UV broadcast assist unit header and TLB shootdown driver (GPL) | Soft ack timeout period the driver programs on UV2 and UV3. |
