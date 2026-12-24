# Router scan-chain tunnel through the L1 (IP35)

Also known as / searched as: scan-chain tunnel, router scan, JTAG tunnel through the L1, `read_rr_reg`, `simp_jtag`, `scancmd`, `smpl_jtagio`, `jtagio.a`, iRouter packet, `l3_bigend`, L1 task 15.

Mode: **no-spec** (see [references/documents/specs.md](../../references/documents/specs.md): no specification is held). The IP35 kernel can read a router's
registers by a second route that touches no memory window and no vector packet: it asks the brick's L1 system controller to
shift a bit pattern through the router's scan (JTAG) chain and hands back the bits that come out. The host-visible part is a
message protocol carried over the L1 link described in [../l1/README.md](../l1/README.md); nothing here is a register
offset. The other route to the same chip is the vector-packet path in [../router/README.md](../router/README.md).

Every fact up to the L1 sections is read from IRIX 6.5.30 objects of the IP35 boot set: the three members of `jtagio.a`
(`read_reg.o`, `scancmd.o`, `smpl_jtagio.o`), `irouter.o`, and `kernel.o` for the one caller. All are relocatable, so
routines are cited by offset. The L1 end comes from the L1 firmware image 1.44.0, and the last section from the MMSC image. The public Linux headers `asm-ia64/sn/ksys/l1.h` and `asm-ia64/sn/router.h` (the pinned `linux-2.5.40`
submodule, see [references/documents/INDEX.md](../../references/documents/INDEX.md)) were read afterwards, for agreement and conflict only.

Census: [census/](census/) and the config [`tools/configs/scan-tunnel.json`](../../tools/configs/scan-tunnel.json), run with
[`retools/tools/chips/callargs.py`](../../retools/tools/chips/callargs.py). It finds the **2 call sites** of `read_rr_reg` in the kernel and resolves
neither: both pass the selector as arithmetic on a loop index (below), which the straight-line pass cannot fold, so
`census.tsv` is empty and `unresolved.tsv` lists them. No header is generated: the values here are selectors, opcodes and
framing constants, not offsets into a window, and a register-offset header would misstate them. The tables below are the
contract.

## What this page covers, and what it does not

- Read in full: `read_rr_reg` and `extract_mux_data` (`read_reg.o`), all four routines of `scancmd.o`, every routine of
  `smpl_jtagio.o` (`simp_jtag_open`, `_close`, `_reset`, `_scan_ir`, `_scan_dr`, `_sel_sic`, `simp_process_scancmd`,
  `scancmd_to_irtr`), and `IRouterInitID`, `IRouterWritePacket`, `IRouterReadPacket`, `add_frame`, `IRouterFreePacket`,
  `IRouterMakeBlankPacket` and `get_frame_base` of `irouter.o`.
- `IRouterMakePacket` and `IRouterExtract` are read in full too; the packet node fields are in [iRouter framing](#irouter-framing-established-from-the-writer-and-reader).
- No routine other than `router_acquire_port_info` calls `read_rr_reg` in the kernel object (the symbol search found two
  calls, both in it). `simp_jtag_reset`, `_scan_ir`, `_scan_dr` and `_sel_sic` are exported but have no caller in the held
  objects; their protocol is read, their use is not known.
- Which router registers a selector names is **unknown**. The reset and idle values of the scan chain are unknown.

## Call chain (established)

| step | routine | what it does | Grade |
|---|---|---|---|
| 1 | `router_acquire_port_info` (`kernel.o` `0x27bc`) | per router port, calls `read_rr_reg` twice with the node halfword at record +4, the halfword at record +504, and selector `2*port - 1` then `2*port - 2` (port is one-based, so `2*(port-1) + 1` and `2*(port-1)`). The first result (two doublewords) lands in the port record at offsets 0 and 8; the second goes to a stack buffer and only its first doubleword is kept, stored at port record +16. A zero return takes the error exit. | established |
| 2 | `read_rr_reg` (`read_reg.o` `0x0`, 364 bytes) | the read-one-register command, below | established |
| 3 | `simp_process_scancmd` (`smpl_jtagio.o` `0x478`) | validates, bit-reverses, hands the command to the packet layer and checks the reply | established |
| 4 | `scancmd_to_irtr` (`smpl_jtagio.o` `0x8b4`) | wraps the command in an iRouter packet, sends it to the L1 and waits for the reply | established |
| 5 | `IRouterWritePacket`, `IRouterReadPacket` (`irouter.o` `0x14`, `0x190`) | frame the packet into 127-byte sends and reassemble the reply | established |

## The command record

`simp_jtag_open` (`0x0`) allocates one global record on the first call and keeps it: `scancmd_create` asks `kmem_zalloc`
for `(ceil(bits/32) + 4) * 4` bytes, 144 for the 1024-bit maximum that `read_rr_reg` passes. The record is a four-word header
followed by payload words. `scancmd_init(bits, record)` zeroes the same count; `read_rr_reg` and the `simp_jtag_*` wrappers
call it with 0 bits, so they clear only the 16-byte header and leave the payload words as they were. The four wrappers and
`read_rr_reg` take no lock around the shared record (no lock call appears in any of the five), so concurrent callers would
share it; the kernel's one caller does not hold its own lock across the two reads either (it takes a spinlock only after
both). `simp_jtag_close` frees the record; nothing in the held objects calls it.

**Grade of the table.** Established, checked against the routines' constants: the operation byte of word 0 (`0x88` in `read_rr_reg`, `0x83` in the scan-instruction and scan-data wrappers, `0x84` in the select wrapper, `0x80` in reset). The word 2 bit assignments are established from the stores as the cells say; what each bit means on the wire is inferred.

| header word | content (established from the stores) | Grade |
|---|---|---|
| word 0 | top byte is the operation: `0x88` read one router register (`read_rr_reg`), `0x80` reset (`simp_jtag_reset`), `0x83` scan an instruction or data register (`simp_jtag_scan_ir`, `simp_jtag_scan_dr`), `0x84` select (`simp_jtag_sel_sic`). The low 24 bits are cleared by the init. The reply is read back from this word: bits 15:8 of the reply's first word are a status byte (below). | established |
| word 2 | bit 31: set by `scan_dr`, cleared by `scan_ir`, and set from the low bit of the second argument by `reset`. Bit 29 is cleared when the global `l3_bigend` is non-zero and set otherwise (below). Bit 27: the low bit of the global `psi`. Bits 15:8: the low byte of the global `state`. Bits 7:0: 1 for `scan_ir` and `scan_dr`, 0 otherwise (`read_rr_reg` clears them explicitly). | established |
| word 3 | the number of bits in the payload: 197 for `read_rr_reg`, 192 for `sel_sic`, the caller's count for IR and DR scans. | established |
| words 4 up | payload, `ceil(bits/32)` words. `sel_sic` stores six words: its second, third and fourth arguments, the fifth (a 64-bit value) split high word then low word, and the sixth; they fill its 192 bits exactly. Its seventh argument is the error buffer. | established |

Globals (`smpl_jtagio.o` `.sdata`, read from the object): `max_sc_len` starts 0, `l3_bigend` starts 1, `psi` starts 0, the
record pointer starts 0. `simp_jtag_open` stores its first argument in `max_sc_len` and 1 in `l3_bigend`. `psi` is never
written in the held objects, so bit 27 of word 2 is 0 as shipped. `state` (in `.sbss`) is stored 0 by a successful reset, 1 by a
successful IR or DR scan and 16 by any of `reset`, `scan_ir`, `scan_dr`, `sel_sic` or `read_rr_reg` on failure; `sel_sic` and
`read_rr_reg` leave it alone on success. Its low byte is copied into word 2 bits 15:8 of the next IR or DR scan. What 0, 1 and
16 stand for is unknown.

## Reading one register: `read_rr_reg` (established)

Arguments: a0 the node halfword (the router's node number as the kernel records it), a1 a packed brick position, a2 the
selector, a3 a pointer for two doublewords, a4 a buffer for an error message.

1. `simp_jtag_open(1024, errbuf)`; `scancmd_init(0, record)`; word 0 top byte set to `0x88`; word 2 bits 15:8 and bits 7:0
   cleared; word 3 set to 197.
2. One input word is stored on the stack: the selector shifted left by one. The routine stores nothing else in the input
   buffer, yet `simp_process_scancmd` reads `ceil(197/32) = 7` words from it, so words 1 to 6 are whatever the stack held
   (read from the instructions: one `sw` to the buffer, no clear); the L1's `0x88` arm uses only word 0 (see the routine at `0xffe7296c`), so they do not reach the chain.
3. The packed position `a1` is rewritten before it is used (next table), and the call is
   `simp_process_scancmd(address, record, input, output at stack+1024, errbuf)`.
4. On success `extract_mux_data(out, reply)` gathers 128 bits from the reply: bit `i` of the result (`i` from 0) is source bit
   `68 + i`, where source bit `k` is bit `31 - (k mod 32)` of reply word `k / 32` (counting words from the first payload
   word), and result bit `i` lands in bit `i mod 64` of doubleword `i / 64`. Return 1. On failure, `state` is set to 16 and
   the return is 0.

So the 197-bit shift-out is read back as 128 bits starting 68 bits in; the 68 leading and 1 trailing bit are discarded. What
the selector chooses inside the router (a multiplexer position is the only hint, from the routine name `extract_mux_data`) is
unknown.

### Packed position to address

Ratings: the arithmetic below is established (read in the kernel routine). Calling the fields a rack and a bay is inferred, from the match with the public address layout.

The routine uses the low 12 bits of `a1`. It passes the low 6 bits unchanged and re-encodes bits 11:6. Let `n = (a1 >> 6) & 0x3f` and
`h = bit 5 of n` (bit 11 of `a1`). If `h` is 1 the tens digit is bits 4:2 of `n` and the units digit bits 1:0; if `h` is 0 the
tens digit is bits 4:3 and the units digit bits 2:0. The value `100*h + 10*tens + units + 1` goes into bits 15:6 of a word, the
low 6 bits of `a1` into bits 5:0 and the node halfword into bits 31:16. `simp_process_scancmd` then forms the destination
address `((word & 0xffff) << 12) | 0xf` and sign-extends the top halfword as the node number.

The destination address is a **local-brick-style L1 address**: type 0 in bits 31:28, a 10-bit rack in bits 27:18, a 6-bit bay
in bits 17:12 and a task in bits 4:0, which is the public `l1.h` layout (agreement; the header gives type 0 as the L1 and tasks
1 to 6, with 0 invalid; read in the Linux 2.5.0 and linux-mips 2.4 copies of `include/asm-ia64/sn/ksys/l1.h`). So the packed position is a bay in its low 6 bits and a rack number, held as a two-field decimal-style code, in bits
11:6; the +1 makes the rack one-based. Inferred: the role (rack and bay) comes from the match with the public layout, the
arithmetic is established. The task value `0xf` is **not** in the public header (it names tasks 1 to 6 only); the L1
firmware answers it (next section).

### The L1 end of the scan command: task 15 (established, firmware 1.44.0)

The L1 firmware image shipped with IRIX 6.5.30 (version 1.44.0, build stamp 20060717182038, ColdFire code loaded at
`0xffe00000`) registers a local endpoint for **task 15 (`0xf`)** at `0xffe71842`, in the routine that also creates a queue
named `SCAN_QUE` and a task named `SCAN_TSK` (entry `0xffe718cc`). So the kernel's `| 0xf` is a task number in the L1's table
of local tasks (the table `packet_deliver` indexes for tasks 1 to 24); the other local tasks registered by the image are 1 to 6,
10 to 12, 14 and 16 to 20, each from its own init routine. The task's loop (`0xffe718cc` to `0xffe71bb4`):

- Takes one packet at a time from `SCAN_QUE`. A packet must carry exactly one argument (byte at packet +0x20 equal to 1), of
  argument type 1 (low three bits of the byte at +0x24); otherwise it logs "Invalid Scan packet received" and drops it with
  no reply. The argument is the data block, its length is the halfword at +0x26.
- Requires bit 31 of the block's first word to be set. If it is clear the task logs `Boundary scan "si" functions disabled
  in this L1 image!` and does not process the request; the reply path is not taken. (When the one-time initialisation flag at `0x30000044` is
  clear it instead logs "Error initializing scan", clears bits 15:8 of that first word, which is the field the kernel reads as
  the reply status, and again sends no reply.)
- When a mode word at `0x3000007c` equals 2 it byte-swaps the first four words (the 16-byte request header) of the block in
  place before and after processing; the routine that does the work is at `0xffe7296c` (read, next subsection).
- Replies through `response_send` with one argument of type 1, a pointer to the same block and the same length, so the reply
  payload is the request block modified in place. Failure to send logs "Error sending Scan packet response".

That grades the role of task 15 as **established**: it is a scan service, named so by its own queue and task strings and by the
message text that calls the function set boundary scan.

### The routine at `0xffe7296c` (established, firmware 1.44.0 package 1, read in full)

It has two callers: the task loop above (`0xffe71ad8`) and the handler of general request `0x0011`, "scan record" (`0xffe12c3c`), which builds its own
command with operation `0x88`, length 197 bits and a counter 0 to 7 (bit-reversed) as the payload word, calls the routine for each value and returns 64 bytes.

- With the one-time initialisation flag at `0x30000044` clear it clears the status byte and returns 0. Otherwise it calls an installed check hook (RAM word `0x30000050`)
  with the top two bytes of header word 1 (zero as the kernel sends them; nothing in the held objects stores that word) and refuses, status 0, when the hook returns nonzero.
- It dispatches on the operation byte, bits 31:24 of header word 0 minus `0x80`, through a 20-entry table at `0xffe72a60`: `0x80` to `0xffe72a88`, `0x81` `0xffe72aba`,
  `0x82` `0xffe72aec`, `0x83` `0xffe72cc4`, `0x84` `0xffe72ef6`, `0x85` `0xffe73094`, `0x86` `0xffe731a0`, `0x87` `0xffe73296`, `0x88` `0xffe73316`, `0x89` `0xffe72b22`,
  `0x91` `0xffe72b8a`, `0x92` `0xffe72e04`, `0x93` `0xffe73324`; `0x8a` to `0x90` and anything above `0x93` copy the message "Invalid command specified in scan packet." into the error buffer and fail.
  The kernel sends only `0x88` (through `read_rr_reg`); the wrappers that build `0x80`, `0x83` and `0x84` have no caller in the held objects; the arms of the other operations were not read (route: disassemble the arm addresses listed here in the L1 1.44.0 package 1 image of the IST 3.24 disc, and the same dispatcher in 1.24.8 and 1.32.15 for the revision comparison, which so far rests on sysco's similarity scores alone).
- Header word 2 bit 29 selects byte-swapping of the payload words on the way in and out (the field the kernel's `l3_bigend` sets, above) and bit 27 and bit 31 are passed on as flags.
- On exit it stores 1 in bits 15:8 of header word 0 on success and 0 on failure, and the reply carries the same block, so the kernel's status byte is that result.
- Operation `0x88` (the kernel's `read_rr_reg`) runs a routine whose failure texts all begin `Read_Router_Hist:` (`scan_init failed`, `reset failed`, `Illegal brick type`, `jmstr_scan IR failed`,
  `jmstr_scan DR failed`). It reads the brick-type character: type `R` (router) runs a chain initialisation (`0xffe74324`) and then four shifts through the L1's scan shifter
  (`0xffe761b8`, pin routine `0xffe72454`; the TMS entry strings are those of the [L1 scan-interface notes in sysco](https://github.com/jamesbraid/sysco/blob/main/software/firmware/l1/scan-interface.md), each 32-bit word goes out most significant bit first, TDI on parallel-port bit 7 and TMS on bit 5): an instruction scan of 5 bits (`0x48000000`),
  a data scan of 6 bits taken from payload word 0, an instruction scan of 5 bits (`0xc8000000`), and a data scan of 197 bits with zeros shifted in. The first three scans end in Run-Test/Idle and the 197-bit one in Pause-DR. The 197 captured bits become seven payload words.
  Type `6` calls an installed hook (RAM word `0x30001fe0`) first and fails with `scan_init failed` when it returns nonzero, else runs the same scans; any other type fails with `Illegal brick type`. Only payload word 0 of the kernel's seven input words is used (read from the stores).

So a 6-bit scan between the two instruction scans carries the selector, and the 197 bits that come out are the captured data of the router's scan chain. The 6-bit scan takes bits 31:26 of payload word 0 (established). The kernel's word is the bit-reversed `selector << 1`, so the wire carries a 0 and then selector bits 0 to 4; with the usual JTAG rule that the first bit in ends in register bit 0, the register holds `selector << 1` (inferred).
Inferred: the routine's own name, `Read_Router_Hist`, suggests the selector picks a router history or port-information word. What the selector chooses inside the router,
and the wiring of the chain to physical pins, stay unknown; a router scan description or a read on a router brick would settle them. The other operations' arms and the check hook's body are not read.

## Sending the command: `simp_process_scancmd` and `scancmd_to_irtr` (established)

- A command whose bit count (word 3) is not below `max_sc_len` is refused with the message "Packet length exceeds maximum
  allowed by library." and a zero return.
- With an input pointer, each of the `ceil(bits/32)` words is reversed bit for bit (adjacent bits, then pairs, nibbles, bytes,
  halfwords) and the reversed word is written back to the caller's buffer as well as to the payload. The output words are not
  reversed here; `extract_mux_data` reads them most-significant-bit first instead, which undoes the reversal.
- Header byte order: with `l3_bigend` non-zero (the shipped default) the four header words go out as they are and word 2 bit 29
  is 0; with it zero, bit 29 is set and each header word is byte-swapped first. Nothing in the held objects writes `l3_bigend`
  after `simp_jtag_open`, so the swapped form is dead code as shipped.
- `scancmd_to_irtr(record, byte_count, address, node)` builds a one-entry description (type 1, length `byte_count`, pointer to the
  record) and calls `IRouterMakePacket` with the tag `0xabcd`. It finds the node's L1 handle (the node halfword indexes the
  kernel's `nasid_to_compact_node` halfword array through a pointer slot in `.srdata`; it reads a pointer from the absolute address
  `0xffffffffffffc400`, follows it to an array of pointers, indexes that with the compact node, reads the doubleword at +0x8620 of the
  record found and adds 40 to get the handle. The shape matches the public source's per-node data: the address is the private data page
  (`0xffffffffffffc000`, established, IRIX source) plus 0x400, whose pointer is the node-data pointer; the first member of the node data
  is the array of node-data pointers indexed by compact node, and the node data holds a pointer to its module, whose controller
  record is the system-controller handle (inferred: the shape of the macros and structures, the offsets +0x400, +0x8620 and +40 were not checked against an IP35 build) and calls `sc_open(handle, 0x0ffff000)`. The source address `0x0ffff000` is the same
  "local" address the L1 command path uses ([../l1/README.md](../l1/README.md)). `sc_open`'s return value is the subchannel
  for every later send and receive. It sends with `IRouterWritePacket`, frees the packet, reads the reply with
  `IRouterReadPacket`, closes the channel, and accepts the reply only if the halfword at node +50 is `0xabcd` and the byte at +48 is 1.
  `IRouterExtract` copies the payload back into the record. A failure at any step returns 0 with no message here.
- After a successful round trip `simp_process_scancmd` takes bits 15:8 of the reply's first word. **Zero is an error:** the
  message is "Unable to process packet; L1 system controller error." followed by "Confirm brick is connected and is powered
  up." and "RJ45 scan cable and ITP must be unplugged from brick." (the last names a physical scan connector that must be free;
  that the L1 shares the chain with an external probe is inferred from this message alone, and a board schematic of a router brick would settle it). A transfer failure gives "IRouter packet send failed, or bad response packet."
  Any nonzero status byte is success; its other values are unused here. On success the payload words are copied to the output buffer
  unchanged, and the return is 1.

## iRouter framing (established from the writer and reader)

`IRouterWritePacket` sends a packet as a sequence of `sc_send` calls, each at most **127 bytes**: a 9-byte header and up to
118 data bytes (it copies `min(remaining, 118)` per send). The header, as the receiver reads it, is:

| offset | content | Grade |
|---|---|---|
| 0 to 3 | zero as sent | established |
| 4 | `0x30` | established |
| 5 | frame type: 1 first frame of a head packet (bit 7 of the node byte at +37 set), 2 first frame of any other packet, 3 each further frame of the same packet | established |
| 6 | for type 1 the low 7 bits of the byte at +37 of the packet node (`IRouterMakePacket` fills it with a descending number and sets bit 7 on the head); zero otherwise | established |
| 7, 8 | the data length of the whole packet, big-endian (as sent in every first-of-packet frame; a continuation frame carries zero here) | established |
| 9 on | data | established |

The receiver, `IRouterReadPacket`, calls `sc_recv_intr` with the constant 4,000,000 (`0x3d0900`) as its time-out argument, in microseconds (`sc_recv_intr` splits it into seconds and nanoseconds by dividing by 1,000,000 and multiplying the remainder by 1,000, then waits with a timed wait; established, read in full), so 4 seconds, and reads the 16 bits at offsets 4 and 5 as `0x3001`, `0x3002` or `0x3003`. For 1 and 2 it takes the length and, for 1, the
packet count; a first-of-packet frame that arrives while the previous packet still has bytes outstanding is an error, as is a data
frame longer than the bytes outstanding, a type other than these three and a failed receive (return -1). It allocates a 1056-byte node
(`kmem_zalloc(1056)`) for each packet and chains them; success returns 0. `IRouterMakePacket` also
allocates 1056-byte nodes and fills them as follows (established, from the stores of both routines; the meaning of each field is inferred from how the reader and `IRouterExtract` use it):

| node offset | content |
|---|---|
| +0 | pointer to the next frame node (a packet is a chain of nodes; `get_frame_base` walks it) |
| +8 | halfword set to 1 on the head node; no reader found |
| +10 | halfword: the number of frames in the packet |
| +32 | halfword: bytes in the packet minus 4 (the 24-byte header, the descriptor table and the data, less 4) |
| +36, +49 | low and high byte of the caller's 16-bit sequence value (the halfword at +6 of its ID record); `scancmd_to_irtr` writes the reply's value back to that halfword |
| +37 | frame number, counting down, with bit 7 set on the head |
| +38, +39 | the caller's fourth argument (0 here) and the byte at +4 of its ID record |
| +40 | the destination address word (from the pointer the caller passes) |
| +48 | the descriptor count |
| +50 | the tag (`0xabcd` here) |
| +52 on | descriptor table, 8 bytes each: type byte (+52), frame number (+53), length halfword (+54) and offset word (+56) |

`IRouterExtract(packet, descriptors, count)` walks the same table and copies each described run out of the frame it names, spilling into the next frame when a run
crosses one, into the pointer at +8 of the caller's 16-byte descriptor of that index (type byte 0 entries are skipped).

## Objects (established, every routine read)

- `IP35/usr/cpu/sysgen/IP35boot/jtagio.a(read_reg.o)` (established): the read-one-register command. `read_rr_reg` (364 bytes)
  builds a 197-bit scan command with operation byte `0x88` and sends it through `simp_process_scancmd`; `extract_mux_data` (208 bytes) then keeps 128 bits of the reply starting at bit 68 as two doublewords. Both routines are described above.
- `IP35/usr/cpu/sysgen/IP35boot/jtagio.a(scancmd.o)` (established): the allocator for the command record. `scancmd_create` and
  `scancmd_init` size it as `ceil(bits/32) + 4` words, `scancmd_destroy` returns at once for a null pointer and otherwise calls `kmem_free` with the size argument 4, not the length `scancmd_create` allocated; the free on `scancmd_create`'s own failure path also passes 4, and `scancmd_dump` is an empty routine that returns at once.
- `IP35/usr/cpu/sysgen/IP35boot/jtagio.a(smpl_jtagio.o)` (established): the command layer. `simp_jtag_open`, `_close`, `_reset`,
  `_scan_ir`, `_scan_dr` and `_sel_sic` fill the header words listed above, `simp_process_scancmd` bit-reverses the data and
  checks the reply status byte, and `scancmd_to_irtr` wraps the record in an iRouter packet to the local L1 and checks the tag
  `0xabcd` on the reply. It holds the globals `max_sc_len`, `l3_bigend`, `psi`, `state` and the record pointer, and six message strings.
- `IP35/usr/cpu/sysgen/IP35boot/irouter.o` (established): the iRouter packet layer. `IRouterWritePacket` cuts a packet into
  sends of at most 127 bytes with a 9-byte header, `IRouterReadPacket` reassembles them from `sc_recv_intr`, and
  `IRouterMakePacket`, `IRouterMakeBlankPacket`, `add_frame`, `get_frame_base`, `IRouterFreePacket` and `IRouterExtract` manage the
  1056-byte packet nodes that carry them (`IRouterInitID` stores an identifier at +4 and zeroes +0 and +6 of its record).

## Public sources (read after the binaries)

- `asm-ia64/sn/ksys/l1.h` (`linux-2.5.40`): the address layout above agrees; it names an "iRouter" task (1) and an L2 and an "L3"
  address type, a C-brick and an I/O-brick type. No public code implements the scan path: a search of the pinned trees found the
  word "iRouter" only in that header's task and error constants, and no `read_rr_reg` or scan-chain routine.
- `asm-ia64/sn/router.h` (`linux-2.5.40`): `RR_LB_TO_L2` (`0x40`) and `RR_L2_TO_LB` (`0x48`) are described as the data to and from
  "the JTAG controller" (a valid bit, a 32-bit data field and, on the return side, a parity bit), and `RR_GLOBAL_PARMS1` bits 7:0 as
  "JTAG Sw Register" bits. Those are router registers on the chip side of the same JTAG controller. They are not reached by the
  vector census ([../router/README.md](../router/README.md): the kernels never touch `0x40` or `0x48` by constant), consistent with
  the scan route being the only software use of that controller. Inferred only: nothing in the held code connects the L1's scan
  messages to those two registers.

## L2 and the rack controller image

The L2 is named by an address-type constant in the public header and by no routine in the held kernels. The held file
`mmscfw.bin` (IRIX 6.5.30, 1,023,075 bytes, sha256 prefix `6c3db7ff`, firmware 2.3) is not an Origin 3000 L2: it is the MMSC, the multi-module
system controller of Origin 2000 and Onyx2 racks (also called the full-feature system controller; strings: `Wind River Systems` copyright, a `vxworks` boot line for a
`pc486` target, `ffsc` target name). It is an x86 a.out with a symbol table and has been read routine by routine in sysco (`software/firmware/mmsc/`, `software/firmware/controllers.md`;
established there). It has an address daemon that assigns rack IDs, a console and command interpreter, and a message pipe. The Origin 3000 L2 is a different board: a PowerPC MPC860 running
embedded Linux ([../l2/README.md](../l2/README.md)). The MMSC reaches the host only over serial ports and an Ethernet link, so it has no register map for software to depend on.

## Open

- **`l1_command.o` and task `0xf`: answered, established.** `l1_command.o` sends nothing to task `0xf`. Its 28 `sc_construct_msg` calls pass task 6 (27 sites) or task 3 (one, `sc_command_interp`; the table is `devices/l1/census/task-sites.tsv`), and none of its 30 `sc_open` source addresses carries a task field (`0x0ffff000`, `0x4ffff000`, or type, rack and bay fields shifted in with the low 12 bits zero). No immediate `0xf` is used as a task anywhere in the object. So the scan service is reached only through `jtagio.a`, as above. Read from a relocation-annotated disassembly of the object; the other IP35 kernel objects were not searched for a second sender.
- **What the router selector chooses, the scan-chain state codes 0, 1 and 16, the physical chain wiring and the reset and idle values of the chain: unknown.** A router scan description (boundary-scan file or datasheet) would settle the selector, wiring and idle values; a read on a live router brick would too, and needs the repository owner's approval. The state codes are the kernel's own bookkeeping byte; the L1 arms for operations `0x83` (`0xffe72cc4`) and `0x84` (`0xffe72ef6`), which receive it, are not read, and reading them is the software route.
- **The L2 controller's part in the path: routing only (inferred).** The request's destination is an L1 address, not one of the L2's own tasks, and the L2 routes brick traffic by rack and slot ([sysco L2 model notes](https://github.com/jamesbraid/sysco/blob/main/software/firmware/l2/altix-l2-model.md), L2 1.44.0, established there). So a request for another brick's L1 that travels through the L2 is forwarded like any other packet. Whether a given router is reached through the L2 or a direct L1 link depends on the cabling; no L2 handling specific to task 15 has been looked for in the L2 image, and a search of `bin/l2` would settle that.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [The command record](#the-command-record) and [reading one register](#reading-one-register-read_rr_reg-established): the tunnel has no register offsets, only selectors, opcodes and framing constants |
| reset values | Unknown: the scan chain's reset and idle values and which router registers the selector reaches; would be settled by a router boundary-scan description or datasheet ([Open](#open)). Router registers as such are on [the router page](../router/README.md) |
| bring-up sequence | [Call chain](#call-chain-established) and [sending the command](#sending-the-command-simp_process_scancmd-and-scancmd_to_irtr-established) |
| interrupts | [IRouter framing](#irouter-framing-established-from-the-writer-and-reader): the receive call and its time-out; no interrupt line is involved on the host side |
| DMA and descriptor formats | [IRouter framing](#irouter-framing-established-from-the-writer-and-reader) (frame header, packet count, 1056-byte nodes) and [the command record](#the-command-record) |
| byte order | [Sending the command](#sending-the-command-simp_process_scancmd-and-scancmd_to_irtr-established) (header byte order flag and the bit reversal of payload words) and [IRouter framing](#irouter-framing-established-from-the-writer-and-reader) (big-endian length) |
| error behaviour | [Sending the command](#sending-the-command-simp_process_scancmd-and-scancmd_to_irtr-established) (the error messages and when a zero status byte is an error) |
| timing and ordering | [IRouter framing](#irouter-framing-established-from-the-writer-and-reader) (receive time-out argument 4,000,000 microseconds and frame ordering rules) |
| revision differences | [The L1 end of the scan command, firmware 1.44.0](#the-l1-end-of-the-scan-command-task-15-established-firmware-1440); sysco's routine comparison pairs the scan operation dispatcher across the L1 package 1 builds: `0xffe70fc8` in 1.24.8 (2268 bytes), `0xffe720a0` in 1.32.15 (2396 bytes) and `0xffe7296c` in 1.44.0 (3366 bytes), each step changed (similarity 0.61 and 0.64), and no change from 1.44.0 to 1.48.1 (established, sysco `generated/version-diffs/l1-routines.tsv`, pairing inferred). What the earlier builds changed was not read, so whether the kernel's `0x88` command behaves the same on them is unknown; reading the older dispatchers would settle it |
| software expectations | [Call chain](#call-chain-established) and [objects](#objects-established-every-routine-read) |
| pixel formats and arithmetic | Not applicable: the tunnel carries scan-chain bits of a router and no pixel data |
| algorithms | [Packed position to address](#packed-position-to-address) and the payload bit reversal in [sending the command](#sending-the-command-simp_process_scancmd-and-scancmd_to_irtr-established) |
| errata and driver workarounds | The one caution recorded (the scan cable must be unplugged) is in [sending the command](#sending-the-command-simp_process_scancmd-and-scancmd_to_irtr-established); the objects read in full and the Linux headers name no other erratum. |
| board wiring | [Sending the command](#sending-the-command-simp_process_scancmd-and-scancmd_to_irtr-established) (the L1 may share the scan chain with an RJ45 probe connector: inferred from an error message, see there) and the L1 link in [the L1 page](../l1/README.md) |

Checklist: complete

## Cold read

Last read at d24b4d56c5cb on 2026-12-24: 4 gaps fixed, 0 hardware-only, 2 model approximations listed below.

- Task 15 (L1 scan service): the QEMU L1 model (sgi-origami d21ddde88792, L1 manual page) drops it with no reply, so `read_rr_reg` times out and fails; the firmware replies with the request block.
- General request `0x0011` (scan record): the QEMU model returns minus 106 with status 1; the firmware runs the `0x88` command and returns 64 bytes.
