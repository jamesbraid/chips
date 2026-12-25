# UV broadcast assist unit (BAU)

Also known as / searched as: UV BAU, broadcast assist unit, TLB shootdown assist, `tlb_uv.c`, `uv_bau.h`, `lb_bau_*` registers, software acknowledge, swack, payload queue, distribution vector.

The BAU sends one message to many hubs at once and tracks acknowledgements. Linux uses it to broadcast TLB shootdowns
to the processors of other blades. Registers sit in the hub maps ([uv1](../uv1/README.md) to [uv4](../uv4/README.md);
names starting `lb_bau_` and `bau_`); [registers.toml](registers.toml) here holds the descriptor and queue layouts and
constants. Source: Linux v5.3 `arch/x86/include/asm/uv/uv_bau.h` and `arch/x86/platform/uv/tlb_uv.c` (GPL, SGI-written;
only v5.3 was read). The driver was removed in Linux 5.10 (commit `39297dde7390`, "x86/platform/uv: Remove UV BAU TLB Shootdown Handler", 2020-10-07; the v5.10 tag has no `tlb_uv.c`), so later kernels carry no BAU code. Every `linux-5.3` citation on this page is the same tree.
Grades: the values and bit positions the driver defines are **established** as the driver's definitions (as in [registers.toml](registers.toml)); a position that follows only from bitfield order is **inferred**; the sequences and role text on this page are **established** (what the driver does, not a hardware requirement). UV5 has no BAU registers in the header.

## Registers the driver touches

| Register | Role (established from the driver) |
|---|---|
| `lb_bau_sb_descriptor_base` | physical page address of the descriptor array and the home node id; one array of 64 sets of 8 descriptors of 64 bytes |
| `lb_bau_sb_activation_control` | write the set index plus the push bit to start the broadcast; init bit 63 written once at start |
| `lb_bau_sb_activation_status_0` and `_1` (and `_2` from UV2, which the driver reads only on UV4, for the aux bit) | two status bits per set, read to learn completion |
| `lb_bau_intd_payload_queue_first`, `_last`, `_tail` (UV1 to UV3) | destination queue bounds; the kernel maintains the tail |
| `lb_proc_intd_queue_first`, `_last`, soft-ack pending and clear (UV4) | the same on UV4, with hardware managing the tail |
| `lb_bau_intd_software_acknowledge` (+ alias) | eight pending and eight timeout bits, one per destination ack resource; software writes the alias to acknowledge |
| `lb_bau_misc_control` | mode bits: software acknowledge mode, 4-bit timeout period, extended status, prefetch hint (UV3), UV2 and UV3 workarounds |
| `bau_data_config` | vector, delivery mode, destination mode and apic id of the message interrupt the destination raises |
| `bau_data_broadcast` | UV2 and later: enable broadcast of the interrupt to both sockets |

## Sequence (established, `tlb_uv.c`)

1. Per hub: allocate the descriptor array, fill every descriptor with the software-ack flag, base destination nasid,
   subnode id 0x10 and the endpoint-interrupt command (0x38 on UV1, 0x28 on later hubs), write the descriptor base,
   allocate the destination queue (20 entries of 32 bytes, 32-byte aligned), write first and last (and the tail before
   UV4), then program `bau_data_config` with the apic id and vector.
2. Enable timeouts on UV1 to UV3: with software-ack mode off write the 4-bit period (9 on UV1, 15 later), then turn
   software-ack mode on; UV3 also clears prefetch hint and sets extended status; UV2 clears extended status.
3. Initialise: write 1 shl 63 to activation control on every hub, and 1 to `bau_data_broadcast` on UV2 and later.
4. Send: set bits of the destination vector (bit *n* is node base plus 2n), message type regular, sequence number;
   write push plus the per-cpu set index to activation control (local window); poll the two status bits for the set
   (idle, busy, destination timeout, strong nack, source timeout, put error; see below); retry as message type retry, falling
   back to IPIs on repeated timeouts.
   Status decode on UV2 and later: the 3-bit code is error (bit 2), busy (bit 1), aux error (bit 0), values 0, 2, 4, 5, 6, 7 (`UV2_DESC_*`).
   UV2 and UV3 read only the two bits per descriptor in status registers 0 and 1 (low bit busy, high bit error) and leave the aux bit
   zero, so a strong nack reads as a destination timeout and a put error as a source timeout; UV4 also reads the descriptor's
   bit in status register 2 for the aux bit (`read_status`, linux-5.3 `tlb_uv.c`). The UV1 codes (`DS_*`) are the two bits as read.
5. Receive: the destination hub writes the message into its queue with the software-ack vector in byte 15 and raises the
   configured interrupt; the handler flushes the TLB per message, clears the matching ack bits through the alias and
   advances through the queue.

## Message formats

The activation descriptor is 64 bytes: a 32-byte distribution vector at 0x00, a 16-byte message header at 0x20 and a
16-byte payload at 0x30. That is the order of the driver's `bau_desc` struct, and the driver fills every descriptor
through it: the command byte (header bits 127:120) lands at byte 0x2f and the payload address at 0x30. The comments on
the header and payload structs say the opposite (payload 0x20 to 0x2f, header 0x30 to 0x3f). The driver works on shipped
hubs, so the struct order is what the hardware accepts (established, inferred from that); the comments are
wrong or count from the other end. Hub-side confirmation is still missing. Header and payload positions below are from
the driver's bit comments and bitfield order (linux-5.3 `uv_bau.h`).

Distribution vector, 32 bytes: one bit per destination, even node ids from the base.

**Header, UV2 and UV3 form:** [registers.toml](registers.toml) (`DESC_HDR_LO` at descriptor byte 0x20, `DESC_HDR_HI` at 0x28).

**Header, UV1 form** (`DESC_HDR_UV1_LO`, `DESC_HDR_UV1_HI`), header bit numbers:

| Bits | Field | Notes |
|---|---|---|
| 5:0 | dest_subnodeid | 0x10, the local block (5 bits wide on UV2 and UV3, at 19:15) |
| 20:6 | base_dest_nasid | nasid of the first bit of the distribution vector (bits 14:0 on UV2 and UV3) |
| 28:21 | command | 0x38 on UV1, the endpoint interrupt message (bits 127:120 on UV2 and UV3, 0x28) |
| 40:29 | reserved | must be zero |
| 56:41 | sequence | message sequence number; copied to queue bytes 16 and 17 |
| 57 | reserved | must be zero |
| 58 | replied_to | sent as 0; the destination sets it; queue byte 12 bit 0 |
| 61:59 | msg_type | software message type; queue byte 12 bits 3:1 |
| 62 | canceled | message canceled, resource to be freed; queue byte 12 bit 4 |
| 65:63 | payload bits | not used by the driver; queue byte 12 bits 7:5 |
| 73:66 | payload bits | not used by the driver; queue byte 13 |
| 81:74 | payload bits | not used by the driver; queue byte 14 |
| 88:82, 95:90, 100:96 | reserved | must be zero |
| 89 | swack_flag | destination interrupt waits for a software acknowledge; the driver sets it |
| 101 | int_both | interrupt both sockets of the hub; the driver sets it (UV2 and later use `bau_data_broadcast`) |
| 104:102 | fairness | usually zero |
| 105 | multilevel | zero for TLB shootdowns |
| 106 | chaining | next descriptor is part of this activation |
| 127:107 | reserved | must be zero |

The 24 bits 81:58 of the UV1 header (bits 44:21 on UV2 and UV3: replied_to at 21, msg_type 24:22, canceled 25,
unused 44:26) are copied in order into queue bytes 12 to 14, eight bits per byte, lowest bit first; the UV1 sequence
(bits 56:41, and 93:78 on UV2 and UV3) is declared at queue bytes 16 and 17 (byte 17 is in doubt, see the queue
entry below). The copy rule is the driver's own comment on the
queue entry struct, not a hub reference (inferred). The prose block above that struct gives the UV2 sequence as "bits
70-78", which disagrees with the header struct's field comments (bits 93:78); the field comments are used here.

**Payload, 16 bytes with 12 usable:**

| Bytes | Field | UV1 to UV3 | UV4 |
|---|---|---|---|
| 0 to 7 | address | page address, or all TLBs | same |
| 8 to 9 | sending_cpu | cpu that sent the message | same |
| 10 to 11 | acknowledge_count | filled in by the destination | same |
| 12 to 15 | qualifier | not present | bits 7:0 reserved, bits 31:8 the qualifier |

The UV4 qualifier is a 24-bit value, bits 63:40 of the second payload dword, that the source sets to 0x534749, the
ASCII letters "SGI", so the destination can check the origin (positions inferred from the declared bitfield order;
the value is established from the driver). Words: `DESC_PAYLOAD_DW0`, `DESC_PAYLOAD_DW1_UV123`,
`DESC_PAYLOAD_DW1_UV4`.

**Queue entry, 32 bytes** (`PQ_ENTRY_DW0` to `PQ_ENTRY_DW2`; dword 3 unused). Byte 15 is written by the hub, the
rest comes from the payload and header bits above. The same entry struct is used on UV4 (linux-5.3 `tlb_uv.c`
`pq_init`):

| Bytes | Field | Source |
|---|---|---|
| 0 to 7 | address | payload |
| 8 to 9 | sending_cpu | payload |
| 10 to 11 | acknowledge_count | filled in by the destination |
| 12 | replied_to (bit 0), msg_type (bits 3:1), canceled (bit 4) | UV1 header bits 58 to 62 (UV2 and UV3 bits 21 to 25); bits 7:5 are header bits 63 to 65, unused |
| 13 to 14 | unused | UV1 header bits 66 to 81 (UV2 and UV3 bits 29 to 44), eight bits each |
| 15 | swack_vec | written by the hub, the software-ack resource vector |
| 16 to 17 | sequence | header |
| 18 to 19 | unused | |
| 20 to 23 | number_of_cpus | filled in at the destination |
| 24 to 31 | unused | |

The header comment on the entry struct says an entry holds only 17 usable bytes, byte 15 included, quoting a hub
specification that is not held; that is the figure in the `PAYLOAD_QUEUE_ENTRY_BYTES` row of
[constants](registers.md#constants). The same header's payload comment says two header bytes are carried after byte 14 and
the first of them is overwritten by the vector in byte 15, which leaves one sender byte, byte 16; the struct and the
comment block above it put a 16-bit sequence at bytes 16 and 17 (linux-5.3 `uv_bau.h`). The driver only writes the
sequence into the send header and never reads it, or number_of_cpus, from the queue (linux-5.3 `tlb_uv.c`).
Unknown: whether the hub delivers byte 17, and which sequence bits byte 16 holds; the hub specification or a queue dump
from a UV system would settle it.

The queue is 20 entries from a 32-byte-aligned base, all zero after init (message type no-op). Before UV4 the
`first` register holds the home node number at bit 49 over the queue's offset and the kernel keeps the tail; on UV4
`first` and `last` hold socket physical addresses of the first and last entry and the hub keeps the tail (established, `pq_init`).

## Hardware bugs the driver works around

Software expectations from the driver's own comments (linux-5.3 `tlb_uv.c`, `uv_bau.h`); the driver is SGI-written but states no erratum numbers.

- **UV1:** a hardware bug limits the number of concurrent requests, so the driver counts active descriptors per hub and spins when it reaches a configured maximum. No other UV1 workaround is named.
- **UV2:** a descriptor can go into a permanent busy wait because of a hardware bug; the driver gives up on that flush and falls back to interrupts. An arriving message can fail to set its bit in the software-acknowledge register; the driver then looks for another message that set the pending bit and ignores this one. The extended-status bit of the misc control register is cleared on UV2 "because of a hardware bug".
- **UV3:** no bug is named; the driver clears the prefetch-hint bit and sets the extended-status bit, and has no message workaround. UV4 has none named either.

## Unknown

Queue status on UV4 beyond what the driver reads (it uses the UV2 descriptor status codes there and reads only the
software-ack byte of a queue entry), the hub-side interpretation of descriptor and queue byte order, the meaning of
header fields the driver always writes zero, and the bit-level contract of the three status registers (the driver
reads them through helpers whose bits agree with the register maps). A UV hub reference or a descriptor trace from a
UV system would settle them. See [questions/uv-open.md](../../questions/uv-open.md).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers the driver touches](#registers-the-driver-touches) and [descriptor and payload words](registers.md#words) and [constants](registers.md#constants); per-generation register offsets are in [uv1](../uv1/registers.md#registers) to [uv4](../uv4/registers.md#registers) |
| reset values | Unknown: the kernel header states none and the queue and descriptor state is software-owned after init; would be settled by a UV hub reference (none held: UV administration guides 007-5629-005 and 007-5636-006 contain no hub register facts, text search 2026-12-13) or a UV system trace (needs the owner's approval) |
| bring-up sequence | [Sequence](#sequence-established-tlb_uvc) steps 1 to 3 |
| interrupts | [Receive step of the sequence](#sequence-established-tlb_uvc) and the `bau_data_config` row in [registers the driver touches](#registers-the-driver-touches) |
| DMA and descriptor formats | [Message formats](#message-formats) and [descriptor and payload words](registers.md#words) |
| byte order | [Message formats](#message-formats): the structures are written by an x86-64 CPU (little-endian) and read by the hub; the hub-side interpretation is Unknown, would be settled by the UV hub reference (not held) or a descriptor trace |
| error behaviour | [Sequence step 4](#sequence-established-tlb_uvc) (status results: idle, busy, destination timeout, strong nack, source timeout, put error) and [Unknown](#unknown) for the UV4 queue status encodings |
| timing and ordering | [Sequence](#sequence-established-tlb_uvc) (timeout period 9 on UV1, 15 later; poll and retry order); hub-side ordering is Unknown, would be settled by the UV hub reference (not held) |
| revision differences | [Registers the driver touches](#registers-the-driver-touches) (UV1 to UV3 queue versus UV4 proc queue, UV5 none) and [sequence](#sequence-established-tlb_uvc) (command 0x38 on UV1, 0x28 later) |
| software expectations | [Sequence](#sequence-established-tlb_uvc) |
| pixel formats and arithmetic | Not applicable: the unit sends interrupt-class messages to other hubs and has no pixel data |
| algorithms | [Sequence step 4](#sequence-established-tlb_uvc): the distribution vector (bit n selects node base plus 2n) and the swack resource assignment |
| errata and driver workarounds | [Hardware bugs the driver works around](#hardware-bugs-the-driver-works-around) |
| board wiring | Not applicable: the unit is inside the hub and has no board-level pin; the interrupt it raises is a hub APIC message configured by `bau_data_config` |

Checklist: complete

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 2 gaps fixed, 6 hardware-only, 0 model approximations listed below.
