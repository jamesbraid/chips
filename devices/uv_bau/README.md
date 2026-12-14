# UV broadcast assist unit (BAU)

Also known as / searched as: UV BAU, broadcast assist unit, TLB shootdown assist, `tlb_uv.c`, `uv_bau.h`, `lb_bau_*` registers, software acknowledge, swack, payload queue, distribution vector.

The BAU sends one message to many hubs at once and tracks acknowledgements. Linux uses it to broadcast TLB shootdowns
to the processors of other blades. Registers sit in the hub maps ([uv1](../uv1/README.md) to [uv4](../uv4/README.md);
names starting `lb_bau_` and `bau_`); [registers.toml](registers.toml) here holds the descriptor and queue layouts and
constants. Source: Linux v5.4 `arch/x86/include/asm/uv/uv_bau.h` and `arch/x86/platform/uv/tlb_uv.c` (GPL, SGI-written;
removed from later kernels). Grades are **established** for what the driver programs and **inferred** where a position
follows from bitfield order. UV5 has no BAU registers in the header.

## Registers the driver touches

| Register | Role (software expectation from the driver) |
|---|---|
| `lb_bau_sb_descriptor_base` | physical page address of the descriptor array and the home node id; one array of 64 sets of 8 descriptors of 64 bytes |
| `lb_bau_sb_activation_control` | write the set index plus the push bit to start the broadcast; init bit 63 written once at start |
| `lb_bau_sb_activation_status_0` and `_1` (and `_2` from UV2) | two status bits per set, read to learn completion |
| `lb_bau_intd_payload_queue_first`, `_last`, `_tail` (UV1 to UV3) | destination queue bounds; the kernel maintains the tail |
| `lb_proc_intd_queue_first`, `_last`, soft-ack pending and clear (UV4) | the same on UV4, with hardware managing the tail |
| `lb_bau_intd_software_acknowledge` (+ alias) | eight pending and eight timeout bits, one per destination ack resource; software writes the alias to acknowledge |
| `lb_bau_misc_control` | mode bits: software acknowledge mode, 4-bit timeout period, extended status, prefetch hint (UV3), UV2 and UV3 workarounds |
| `bau_data_config` | vector, delivery mode, destination mode and apic id of the message interrupt the destination raises |
| `bau_data_broadcast` | UV2 and later: enable broadcast of the interrupt to both sockets |

## Sequence (software expectation, `tlb_uv.c`)

1. Per hub: allocate the descriptor array, fill every descriptor with the software-ack flag, base destination nasid,
   subnode id 0x10 and the endpoint-interrupt command (0x38 on UV1, 0x28 on later hubs), write the descriptor base,
   allocate the destination queue (20 entries of 32 bytes, 32-byte aligned), write first and last (and the tail before
   UV4), then program `bau_data_config` with the apic id and vector.
2. Enable timeouts on UV1 to UV3: with software-ack mode off write the 4-bit period (9 on UV1, 15 later), then turn
   software-ack mode on; UV3 also clears prefetch hint and sets extended status; UV2 clears extended status.
3. Initialise: write 1 shl 63 to activation control on every hub, and 1 to `bau_data_broadcast` on UV2 and later.
4. Send: set bits of the destination vector (bit *n* is node base plus 2n), message type regular, sequence number;
   write push plus the per-cpu set index to activation control (local window); poll the two status bits for the set
   (idle, busy, destination timeout, strong nack, source timeout, put error); retry as message type retry, falling
   back to IPIs on repeated timeouts.
5. Receive: the destination hub writes the message into its queue with the software-ack vector in byte 15 and raises the
   configured interrupt; the handler flushes the TLB per message, clears the matching ack bits through the alias and
   advances through the queue.

## Message formats

Distribution vector, 32 bytes: one bit per destination, even node ids from the base. Header, 16 bytes (the UV1 form
differs from the UV2 and UV3 form; only the UV2 and UV3 form is in [registers.toml](registers.toml)). Payload, 16 bytes with 12 usable: the address (or all
TLBs), sending cpu, ack count; UV4 adds a 24-bit qualifier the source sets to the value for the ASCII string SGI. The
UV1 header, the payload words and the queue entry layout are not yet in the register file. The
queue entry carries the address, sender, ack count filled in by hardware, replied-to bit, message type, cancel bit, the
software-ack vector and the sequence number.

## Hardware bugs the driver works around

Software expectations from the driver's own comments (linux-5.3 `tlb_uv.c`, `uv_bau.h`); the driver is SGI-written but states no erratum numbers.

- **UV1:** a hardware bug limits the number of concurrent requests, so the driver counts active descriptors per hub and spins when it reaches a configured maximum. No other UV1 workaround is named.
- **UV2:** a descriptor can go into a permanent busy wait because of a hardware bug; the driver gives up on that flush and falls back to interrupts. An arriving message can fail to set its bit in the software-acknowledge register; the driver then looks for another message that set the pending bit and ignores this one. The extended-status bit of the misc control register is cleared on UV2 "because of a hardware bug".
- **UV3:** no bug is named; the driver clears the prefetch-hint bit and sets the extended-status bit, and has no message workaround. UV4 has none named either.

## Unknown

Status encodings of the UV4 hardware queue, the meaning of header fields the driver always writes zero, and the
bit-level contract of the three status registers (the driver reads them through helpers whose bits agree with the
register maps). See [questions/uv-open.md](../../questions/uv-open.md).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers the driver touches](#registers-the-driver-touches) and [descriptor and queue constants](registers.md#words); per-generation register offsets are in [uv1](../uv1/registers.md#registers) to [uv4](../uv4/registers.md#registers) |
| reset values | Unknown: the kernel header states none and the queue and descriptor state is software-owned after init; would be settled by a UV hub reference (none held: UV administration guides 007-5629-005 and 007-5636-006 contain no hub register facts, text search 2026-12-13) or a UV system trace (needs the owner's approval) |
| bring-up sequence | [Sequence](#sequence-software-expectation-tlb_uvc) steps 1 to 3 |
| interrupts | [Receive step of the sequence](#sequence-software-expectation-tlb_uvc) and the `bau_data_config` row in [registers the driver touches](#registers-the-driver-touches) |
| DMA and descriptor formats | [Message formats](#message-formats) and [descriptor and payload words](registers.md#words) |
| byte order | [Message formats](#message-formats): the structures are written by an x86-64 CPU (little-endian) and read by the hub; the hub-side interpretation is Unknown, would be settled by the UV hub reference (not held) or a descriptor trace |
| error behaviour | [Sequence step 4](#sequence-software-expectation-tlb_uvc) (status results: idle, busy, destination timeout, strong nack, source timeout, put error) and [Unknown](#unknown) for the UV4 queue status encodings |
| timing and ordering | [Sequence](#sequence-software-expectation-tlb_uvc) (timeout period 9 on UV1, 15 later; poll and retry order); hub-side ordering is Unknown, would be settled by the UV hub reference (not held) |
| revision differences | [Registers the driver touches](#registers-the-driver-touches) (UV1 to UV3 queue versus UV4 proc queue, UV5 none) and [sequence](#sequence-software-expectation-tlb_uvc) (command 0x38 on UV1, 0x28 later) |
| software expectations | [Sequence](#sequence-software-expectation-tlb_uvc) |
| pixel formats and arithmetic | Not applicable: the unit sends interrupt-class messages to other hubs and has no pixel data |
| algorithms | [Sequence step 4](#sequence-software-expectation-tlb_uvc): the distribution vector (bit n selects node base plus 2n) and the swack resource assignment |
| errata and driver workarounds | [Hardware bugs the driver works around](#hardware-bugs-the-driver-works-around) |
| board wiring | Not applicable: the unit is inside the hub and has no board-level pin; the interrupt it raises is a hub APIC message configured by `bau_data_config` |

Checklist: complete
