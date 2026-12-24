# UV global reference unit (GRU)

Also known as / searched as: UV GRU, global reference unit, `sgi-gru` driver, `gru_instructions.h`, GRU control block, GRU TLB, GRU chiplet, `gru_ordered_store_ulong`.

The GRU is a per-hub engine that lets a user program issue loads, stores, block copies, message-queue operations and
atomic memory operations on global addresses, with its own TLB that the kernel fills on a miss. Each hub carries two
GRU chiplets. Constants, handle words and the instruction word are in [registers.toml](registers.toml); the
reference is [registers.md](registers.md). Grades: **established** where SGI's Linux driver states a number or
a macro, **inferred** where a field position follows from the declared bitfield order (those words say so).
Source: the Linux v5.3 tree's `drivers/misc/sgi-gru` driver and `uv_hub.h` (GPL, SGI-written; only v5.3 was read, and every
`linux-5.3` citation on this page is that tree). No hardware specification is held.

## What the driver supports

The driver runs only when the hub's software revision is below 5, which is UV1 and UV2 (established). UV3 and later
have GRU registers in the kernel header but no driver. Where the unit lives: the base of the GRU window is the base
field of `rh_gam_gru_overlay_config` (UV1 to UV4) in the local MMR window, masked to 47 bits. The driver's range check treats base to base plus 128 MiB times the maximum blade count as GRU space
(established), though chiplet addresses (below) step 128 MiB per chiplet and each pnode has two, so that range looks too small for high
pnodes (inferred; what the hardware decodes beyond it is **unknown**). The GRU's own MMR space has a second address form: `uv_hub.h` defines a fixed GRU MMR base of 0x4000000
(the same offset as the handle area below) and the hub info holds a firmware-supplied GRU base and pnode shift, but
v5.3 has no helper that combines them and the driver never uses either (inferred form: base, plus pnode shifted by that shift, plus
offset).

## Layout of one chiplet (128 MiB)

| Range | Contents | Grade |
|---|---|---|
| 0 to 0x4000000 | user segments, one per context, every 4 MiB; each maps control blocks then the data segment | established |
| 0x4000000 | TLB fault maps, 16, one per cpu core (see below) | established |
| 0x4008000 | TLB global handles, 24 | established |
| 0x4010000 | control block extended handles, 128 | established |
| 0x4018000 | TLB fault handles, 128 | established |
| 0x4020000 | context configuration handles, 16 | established |

Every handle starts on a 256-byte boundary and uses the first 64 bytes. Within a user segment control block *n* is at
256 times *n* (128 blocks, 0 to 0x8000). The data segment starts at 0x20000 (128 KiB into the segment), is 32 KiB
long and ends at 0x28000, in 64-byte cache lines. The user mapping of one segment is 256 KiB and starts at the base of
its 4 MiB slot: the driver maps the physical address chiplet base plus 4 MiB times the context number, 256 KiB long, so
it covers slot offsets 0 to 0x3ffff and the other 3.75 MiB of the slot is never mapped. The bytes between the control
blocks and the data segment, and those above it, are not used by the driver. What the hardware decodes in the unmapped
part of a slot is **unknown** (established, `gru.h`, `gruhandles.h`, `grumain.c`).
Chiplet address is the base plus 128 MiB times (2 times pnode plus chiplet number).

**TLB fault map.** Each map is a 256-byte slot of which the first 64 bytes are used: two 64-bit words of fault bits
(bytes 0 to 15), 16 bytes unused, two words of done bits (bytes 32 to 47), 16 bytes unused. Bit *n* of a word pair
belongs to control block *n* of the chiplet, 128 bits each. The hardware sets a fault bit when a block takes a TLB
miss and the context's fault bit enable is set; it sets a done bit when a block of a context with the done bit enable
(the kernel's own context) completes. The map is private to a cpu core, chosen as core number plus the per-socket core
count times the socket number, so up to 16 maps per chiplet; several cpus may share one on ia64, where it is the
blade processor number modulo 16. The kernel reads each word and clears it with an atomic exchange, because the
hardware sets bits asynchronously (established, `grufault.c`, `grumain.c`, `gruhandles.h`). The map is not
indexed by context; the context configuration handle's interrupt select field picks which of the 16 TLB interrupt registers, and so which cpu, is signalled. The driver sets up a TLB interrupt only for the first hyperthread of each core and only for core numbers below 16 (8 per socket, two sockets).

## How software uses it

1. **Configure a context** through its context configuration handle: write the control block allocation map, the data
   segment allocation map and eight address space ids, then issue the allocate opcode and poll the handle's status
   (idle, exception, active) until it is idle; on exception the cause says why. A handle operation is started by
   writing the opcode and then ORing 0x20001 (command bit 0, status active) into dword 0, and is complete when the
   status (bits 17:16) is no longer active; the kernel panics after 10 seconds (the fault handle's write-and-restart,
   user polling mode and exception opcodes are not polled). Bit 1 of the context configuration and TLB global handles
   is also the kernel's lock bit, set and cleared with atomic bit operations, so the handle must keep it, and it is
   set while these opcodes run (established, `gruhandles.c` and `grutables.h` at v5.3).
   The order is: allocate, restore control blocks and data segment (or zero them for a new context), start; to
   unload, interrupt-and-wait, save, deallocate; to change a running context, interrupt, edit, start (established,
   `grumain.c`).
   Control blocks allocate two at a time and data segment space in 1 KiB units (established).
   For a user context the driver loads eight consecutive address space ids, and when it flushes an address it uses
   the base id plus virtual address bits 62:61, so the unit presumably picks the id the same way (inferred,
   `grutables.h`, `grutlbpurge.c`). Unknown: what selects the other four ids; a hub reference would settle it.
2. **Issue an instruction** by filling control block dwords 1 to 7 (addresses, element count, stride, operands), then a
   single ordered 64-bit store of dword 0 containing the start bit, status field set to active, opcode, extended
   opcode, element type, access attributes and the data-segment index, and a cache line flush of the block. The block's
   status field then moves from active to idle, exception or "call OS" (established).
3. **Handle a TLB miss.** The block ends in "call OS". The kernel reads the matching TLB fault handle (missing address
   and address space id, cause), builds a TLB entry (page frame shifted right 12, size code, global address attribute,
   dirty bit, fill address space) and issues write-and-restart; or issues exception to fail the block. Faults reach
   the kernel either by an interrupt from the context's TLB interrupt register or by polling the fault map; the
   interrupt registers are `gr0_tlb_int0_config`, `gr0_tlb_int1_config`, `gr1_tlb_int0_config`, `gr1_tlb_int1_config`
   in the UV1 to UV4 register maps. The register for core *n* is the chiplet's `int0` register plus *n* times the distance between its
   `int0` and `int1` registers (0x40), so the 16 registers of a chiplet sit at that stride from `int0`; the maps list only the first
   two of each chiplet (established, `grufile.c`; that the stride holds for all 16 is **inferred** from the driver). Chiplet 1's block is not at a fixed offset from chiplet 0's across generations: its `int0` register is 0x400 above chiplet 0's in UV1 and 0x600 above it in UV4 (established, the offsets in the [uv1](../uv1/registers.toml) and [uv4](../uv4/registers.toml) register files).
4. **Flush the GRU TLB** when a mapping changes by writing the TLB global handle (address, mask, address space id,
   page size, page count minus one, context bitmap) with the invalidate opcode and polling its status (established,
   `grutlbpurge.c`).

## Instruction set

Opcodes 0 to 15: no-op, block copy, vector load, indirect vector load, vector store, indirect vector store, vector set,
indirect vector set, message queue, masked compare exchange, atomics with implicit operands (plain and registered),
atomics with explicit operands (plain and registered), block store, vector flush. Extended opcodes select the atomic
operation (fetch, clear, increment, decrement, queue check, and for the registered form decrement-update-on-zero; swap, or, and,
xor, add, compare-swap, equality and inequality poll; masked compare exchange). Explicit-operand value 0x0c is named compare-add
but commented as a queue check, and no driver file read issues it, so its meaning is **unknown**; a hub reference would settle it. Element types are byte, 2, 4, 8 bytes and a 64-byte line
(types 4, 5 and 7 are not defined in the driver). All values are in the constants of the register map.

Exception causes in the extended control block are bit masks (listed in the CBE word). The driver retries an exception
only when every set cause is in the retry group: execution hardware error, TLB hardware error, requester-side request
timeout, non-fatal response (requester or home side), response data error (requester or home side) (established, `gru_instructions.h`).

## Message queue

The queue is ordinary memory at a global address; the message-queue opcode (8) is the only hardware-visible part.
Everything here is established from the kernel services in `grukservices.c` and `gru_instructions.h`.

- **Head word.** The first 64-bit word of the queue holds two 32-bit fields, head in the low half and limit in the high
  half, both counted in 64-byte lines from the start of the queue. The kernel takes a queue of *b* lines (a 2-line
  header included), sets *n* = *b* - 2, and starts it with head 2 and limit *n*/2 + 1, so a send uses the first half of the queue. When a send reports the
  limit reached, software moves the head word to the other half (head *n*/2 + 1, limit *n*, or back) with a compare and
  swap on this word, guarded by two software flags. The driver reads the old head and limit back from the control block's
  atomic result value, so the unit returns the head word it fetched (inferred from the driver's use).
- **Send.** The control block carries the queue address in its first address field and the line count (1 or 2) in its
  element count; the source is the data segment. The unit advances the head by the line count and stores the lines at
  the old head (inferred from how the driver recovers: it rewrites the lines at the old head by hand after a failed
  put). A result other than idle gives a message-queue substatus in the control block (`isubstatus` in
  [registers.md](registers.md)): 1 buffer overflowed (retry), 2 limit reached (the half is full), 3 page overflow (the
  driver treats it as a bug), 4 atomic update refused (retry), 5 put refused. After substatus 5 the driver stores the
  message itself and then sends a one-line no-op message, because the interrupt that hardware raises after a normal send
  is not delivered in that case (the driver's comment).
- **Message layout (software, not hardware).** Byte 0 of each message is a present flag (0 empty, 1 full, 2 no-op), byte 1
  the flag for the second line of a two-line message, byte 2 the line count. The sender sets the flags and the receiver
  clears them. Software sends at most two lines. The head word is the only field the hardware is known to read or write.
- **Not settled.** Where the unit gets the receive interrupt's destination (the driver keeps the target pnode, vector and apic id in a
  software descriptor only and writes none of them into the queue header), whether the unit raises that interrupt for every message or only some, the order of the head
  update and the line stores, and what a failed put leaves behind. The driver comment says one line of a two-line message
  may already be written, and the driver clears both present flags before retrying.

## Unknown

Everything about how the engine behaves beyond what the driver does: TLB size and replacement, ordering rules between
blocks, the message queue points listed under "Not settled" above, and reset state of every
handle. A UV hub reference would settle them; so would a trace of a UV system (needs the owner's approval). See
[questions/uv-open.md](../../questions/uv-open.md).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Handle, instruction and constant words](registers.md#words); the interrupt configuration registers `gr0_tlb_int*_config` and `gr1_tlb_int*_config` are in the hub maps [uv1](../uv1/registers.md#registers) to [uv4](../uv4/registers.md#registers) |
| reset values | Unknown: reset state of every handle and register (listed in [Unknown](#unknown)); would be settled by a UV hub reference (none held; administration guides 007-5629-005 and 007-5636-006 searched 2026-12-13) or a trace of a UV system |
| bring-up sequence | [How software uses it](#how-software-uses-it) step 1 (configure and allocate a context) and [what the driver supports](#what-the-driver-supports) |
| interrupts | [How software uses it](#how-software-uses-it) step 3 (TLB fault interrupt registers, or polling the fault map) |
| DMA and descriptor formats | [Layout of one chiplet](#layout-of-one-chiplet-128-mib) (handles and control blocks) and [instruction set](#instruction-set) |
| byte order | [How software uses it](#how-software-uses-it): control blocks are 64-bit words written by a little-endian x86-64 CPU; hub-side interpretation of sub-word operands is Unknown, would be settled by a UV hub reference (not held) |
| error behaviour | [Instruction set](#instruction-set): exception causes and the retry group; the block status moves to exception or call-OS |
| timing and ordering | [How software uses it](#how-software-uses-it) step 2 (one ordered 64-bit store, memory barrier, cache line flush of the block) and step 1 (poll the handle status) |
| revision differences | [What the driver supports](#what-the-driver-supports) (UV1 and UV2 only; UV3 and UV4 define registers with no driver, UV5 only a configuration register) |
| software expectations | [How software uses it](#how-software-uses-it) and [instruction set](#instruction-set) |
| pixel formats and arithmetic | Not applicable: the GRU does loads, stores, block copies and atomics on memory and interprets no pixels |
| algorithms | [Instruction set](#instruction-set): the atomic operations and their extended opcodes, and the TLB entry construction in [how software uses it](#how-software-uses-it) step 3 |
| errata and driver workarounds | Unknown: the driver names no erratum or hardware workaround (a search of the sgi-gru files for workaround, erratum and bug words finds only kernel assertions); would be settled by a hub errata sheet (none held) |
| board wiring | Not applicable: the GRU is inside the hub; its interrupts are hub APIC messages set by the `gr*_tlb_int*_config` registers, with no board-level pin |

Checklist: complete

## Cold read

Last read at d24b4d56c5cb on 2026-12-24: 9 gaps fixed, 14 hardware-only, 0 model approximations listed below.
