# Bedrock local block (LB)

The local block is the Bedrock unit that holds the node's identity and control registers. It also holds the access
vectors that govern processor and I/O access to the local registers of the network, crossbar and memory-directory
units, drives the real-time clock signal that both processor interfaces count, records the block's own errors, and
carries vector I/O requests across the fabric. Its register layouts, with a grade on each field, are in [devices/bedrock_lb/registers.toml](registers.toml);
the generated reference is [devices/bedrock_lb/registers.md](registers.md). The neighbouring units are the
[I/O interface](../bedrock_ii/README.md) and the [internal crossbar](../bedrock_xb/README.md).

No Bedrock specification is held. Every field position and the reset statements come from the public Linux 2.5.40
SN1 local-block register header and its companion masks, and the chip-identity header of the same tree. The Linux
ia64 L1 driver supplies the one software use described below. The configuration default for the real-time counter
comes from the SN1 configuration header. The reset values the defs file lists come from the stock IP35 PROM's register
table, established. None of these is a hardware read, so the grades in the defs file are about what the
sources state, not about silicon.

Reset fetch, the compatibility segment (ckseg1) and the Bedrock node number, as the PROMs and IRIX use them: [platforms/decode-reset-and-kseg1.md](../../platforms/decode-reset-and-kseg1.md).

## Identity and node number

- The revision register holds the chip identity, this node's number and the region size. Its fields are the
  manufacturer (11:1), part (27:12), revision (31:28), node (39:32) and region size (47:46). The header says
  the register sets the node's ID.
- Layout of the identity word (the registered name is `LB_REV_ID`, local-block offset `0x0`, node offset `0x600000`): bit 0 is a fixed one (IEEE 1149.1 identification), manufacturer 11:1, part 27:12, revision 31:28, node 39:32, region size 47:46 (the same positions as the I/O interface's widget identification, which the header says echoes the manufacturer and revision; the PROM table's revisions differ, see [bedrock_ii](../bedrock_ii/README.md#byte-order-revisions-and-wiring)). The PROM register table gives `0x23012049` as the reset value: revision 2, part `0x3012`, manufacturer `0x24`, node 0, region size 0, i.e. a Bedrock 1.1 with node number 0 before the PROM writes it; this is the PROM's table, not a read from an Origin 350 (no raw read is in the published captures). Established: the layout from the shipped header; established: the reset value.
- The part field for the hub chip is `0x3012`. The revision field is 1 for Bedrock 1.0 and 2 for Bedrock 1.1.
- Region size is 0 for one node per region, 1 for two nodes per region, 2 for four (N mode), and 3 is marked
  invalid by the header.
- The header says IBM assigns the manufacturer, part and revision values under IEEE 1149.1. It does not say whether
  those fields accept writes, and it gives no reset value for the register. The header says the widget identification register in the
  I/O interface echoes the manufacturer and revision fields; that is not confirmed (the PROM table's resets give it revision 1 against this register's 2).
- No raw reading of this word from an Origin 350 is in the published captures. The captures print decoded text only. A
  Tezro PROM 6.210 line reads `ASIC BEDROCK Rev 2`, which matches the field value 2. An Origin 350 OpenBSD boot reads
  `Bedrock revision 3`, which is not one of the values 1 and 2 this page lists. It does not come from this register:
  OpenBSD's crossbow attach (`sys/arch/sgi/xbow/xbow.c` at the pinned commit) reads the identification word of widget 0 of the node, looks the
  product up by manufacturer and part (part `0xc110` is named "Bedrock" in its device list) and prints bits 31:28 of that same word as the
  revision. That word is the I/O interface's widget identification ([bedrock_ii](../bedrock_ii/README.md)), so revision 3 is that
  register's field (established for the code path; that widget 0 is the interface's own identification on an Origin 350 is inferred).
  Why that field reads 3 while the Tezro PROM line reads 2 for this register is **unknown**. The reset value `0x23012049` is from the PROM table, not a read from an Origin 350.

## Access permissions and soft reset

- The CPU and I/O permission vectors hold one bit per region. For the local block, network, crossbar and
  memory-directory registers, a region with its bit clear gets no write, and no read that changes state. Such an
  access is not performed and the request gets an error reply. The I/O vector governs accesses that come from the
  I/O interface rather than from a processor.
- Writing the 64-bit ASCII key that the SN1 header names to the override register sets the writer's own region bit in
  the CPU permission vector. The key is not reproduced in this repository.
- A write of bit 0 of the soft-reset register resets the Bedrock. The header does not say which state survives that
  reset.
- Region present lists the regions that may receive an invalidate. When an invalidate names a processor interface in a
  region whose bit is clear, the block acknowledges it on that interface's behalf.
- Nodes absent holds four 16-bit entries. Each entry has a node number in its low eight bits and a valid bit at
  bit 15 of the entry. A node listed with its valid bit set cannot receive an invalidate.

## What the stock PROM writes at hub initialisation

Rating: established, IP35 PROM 6.210 disassembly (SGI Version 6.210, built Aug 26 2004). No Bedrock
specification is held, so what these writes mean for silicon is not independent of the firmware.

- **I/O permission (`0x604010`):** the PROM writes all ones during hub initialisation, so every region may reach the
  local block, network interface, crossbar and memory-directory registers from the I/O interface. The PROM's register
  table lists its reset as 0, so the value software sees after the PROM is permissive while the table's reset is not
  (see the CPU and I/O permission rows of [registers.md](registers.md)).
- **Region present (`0x604020`) and nodes absent (`0x604028`):** after node-number assignment on a one-node boot (routine
  `0x1fc5be80`) the PROM writes 1 to region present and 0 to nodes absent. OpenBSD writes the processor interface's
  register of the same name, not this one.
- **Vector engine:** the routine at `0x1fc676c8` writes 0 to vector route and vector data, and 0 to vector status,
  return route and read data (stores at `0x1fc67764`, `0x1fc67778` and `0x1fc67784`). A vector launch afterwards
  writes route (and data, for a write) and then parameters: type 0 for a read, 1 for a write.

## Errors

- The error bits are: request and reply bad command, short, long and bad data (bits 0 to 7 in pairs, request before
  reply), request bad address (8), request bad invalidate (9), and global clock drop (10).
- Reads of the error bits are non-destructive. A write sets the bits it names. The header says the bits survive reset.
  The power-on value is not stated (the PROM table lists 0, established).
- The error mask clear register clears the bits written as one. Zero bits leave their error bits alone, so any subset
  clears in one atomic write.
- Header 1 holds the command, supplemental and source fields, the error type (32 to 35), overrun (40) and valid (44).
  The first error captures the packet header with valid clear and sets valid. A later error while valid is set sets
  overrun and changes nothing else. The error type uses the same numbering as the error bits, so type 5 is a reply
  with a long packet. A global clock drop does not update header 1.
- Header 2 holds the address field (37:0) of the first erroring packet. The data register holds the data flit of that
  packet for the error kinds that carry data.
- Any set error bit raises the block's error request to both processor interfaces. In the interfaces' pending-1
  register it is bit 55. The header gives this as the local block's pending bit.

## Real-time clock

- The local block gives the real-time clock to both processor interfaces. With the use-internal bit set, it
  generates the clock from the Bedrock's system clock, and the period comes from the maximum-count field (13:4).
  With the bit clear, it filters an incoming global clock.
- The filter control register chooses simple filtering, which drops single-cycle glitches, or complex filtering
  (mask-enable at bit 20), which expects regular positive edges, tracks missing and unexpected ones, and generates an
  edge when one is missing. The header gives the high time after each positive edge for either option as
  (2 times maximum count, plus 1, minus the offset) divided by 2, in cycles of the system clock. Clock loss sets error
  bit 10.
- The SN1 configuration header gives the counter a default frequency of 1,250 kHz. That is a software default for the
  kernel, not a measurement, and the block's registers do not state the frequency that results.
- Neither real-time clock register has a power-on value in the header. The PROM's register table gives `0x100000640` for the local control (use-internal set, global clock enable clear, maximum count `0x64`) and 0 for the filter control (established, a firmware table and not a hardware read); the silicon value is unknown. The PROM's own start-up writes a different maximum count (see [Real-time clock use](#real-time-clock-use-and-header-cites)).

## Scratch registers and locks

- Scratch 0 is reset to zero (the header says so). Scratch 1 and 2 are not reset, and the header does not name the
  reset it means. Scratch 3 and 4 are one-bit registers with no reset value stated. The PROM's register table lists 0 for all five and for the write-if-zero and read-set-if-zero aliases (established, not a hardware read).
- Scratch 0 to 2 each have a write-if-zero alias: a write is accepted only while the current value is zero.
- Scratch 3 and 4 have read-set-if-zero aliases. A read returns the old value and sets the bit when it was zero, so one
  read is a test-and-set.
- The public Linux 2.5.40 ia64 L1 driver (arch/ia64/sn/io/l1.c, lines 214-215) takes its hub-wide lock with the scratch 3 read-set-if-zero alias and releases it by
  writing zero to scratch 3. In the public Linux ia64 and SN1 header trees, no other reader of the scratch registers
  was found.

## Vector I/O

The vector engine sends a read or write request along a route to another device, and the reply comes back to the block.
The header describes the sequence: software waits for the busy bit in the parameter register to clear, initialises the
route and the data, and writes the parameter register last. The block answers the parameter write at once, before the
operation finishes.

- Parameter register: type (1:0, one bit in the header's union and a two-bit mask in its companion), address (23:3),
  write id (39:32), request id (50:40) and busy (63). The header's type values are 0 read, 1 write, 2 undefined and
  3 exchange. It says the IP35 does not support exchange, because scratch registers do locks directly.
- Route, data, return route and read data are 64-bit registers. The header gives no field layout for the route.
- Status: type or error (2:0), address, write id, request id, source (61:51; contents unknown, no shipped software reads it), overrun (62) and valid (63). Bit 2 set
  means error, and the codes are 4 address, 5 command, 6 protection and 7 unknown.
- The header says software clears the status before it launches a request. An error reply leaves the fields alone. A
  reply that arrives while valid is already set sets overrun and leaves the rest alone. Otherwise the block loads the
  reply's fields, sets valid, and updates the return route and read data.
- Status clear has the same field layout. The header says it clears the status but does not say whether a read or a
  write does the clearing.

## MicroLAN control

The register at the MicroLAN offset drives a one-wire serial bus to the node board's add-only serial part. The header
names the part as a Dallas 1990A and says it holds the node board's serial number and configuration. Data moves least
significant bit first.

- Fields: read data (bit 0), done (bit 1), sample offset (9:2), low-pulse duration (19:10), and the phase-0 and phase-1
  dividers (26:20 and 33:27). Bit 33 means a 32-bit access cannot write the whole register.
- The header gives no time unit for the timing fields and no completion latency. The bus transaction is not
  described, so the timing, the command set and the identity content are unknown.
- The public Linux SN1 tree does not use this register outside its header.
- Reset `0x31e300002` from the PROM's register table (established, not a hardware read): done set, both
  dividers 99 (`0x63`), sample offset and low-pulse duration 0.

## What survives a reset

Ratings: the survivors list is the headers' text (established as the header's claim); which reset event it means is
unknown, because the header names none.

- The processor interface's CPU protect, I/O protect, region present, cached-alias size, CPU enables and error-stack
  address and size survive the soft reset the header names. In this unit scratch 0 and its alias reset to zero, scratch 1
  and 2 are not reset, and the error bits survive reset. The network interface's port sideband is not cleared on reset.
- This block's own soft-reset register, the processor interface's "soft reset" and the network interface's local-reset bit
  may be one event or three; no header says. Unknown; would be settled by a trace of scratch values across the PROM's own
  early local reset, or a hardware read after each reset kind.
- Which Bedrock input each of the brick controller's reset lines reaches is unknown (a pin description would settle it).
  The front-panel reset on a C-brick resets processors and ASICs and loses memory contents, and the NMI switch resets
  without losing memory (published manual text, 007-4240-002 pp. 116 and 288, established).
- Inferred: IRIX stores its restart request word in scratch 2 of every node before it asks for a
  reset, and the PROM's cold path reads it back and rewrites only some bits, so scratch 2 is expected to survive the group
  reset. The stock PROM uses scratch 3 only as a hub-wide lock (take by reading the twin until it returns 0, release by
  writing 0, break a lock held longer than a fixed 10,000,000 timer units) and never touches scratch 4. A supply cycle
  loses every register (inferred).

## Bring-up and software expectations

- A one-chassis boot needs: the revision register with part `0x3012`, revision 1 or 2, the node number and region size 0;
  a latched node number and region size; scratch 0 cleared and scratch 1 and 2 kept; the write-if-zero and read-set-if-zero
  aliases so the Itanium port's lock works; error bits held across reset and cleared through the mask-clear register; and
  the processor interfaces' real-time counters running at the SN1 header's default frequency of 1,250,000 Hz, which the
  firmware's configuration block also carries (established).
- Permission vectors: the PROM table's resets are CPU permission `0x0fffffffffffffff` and I/O permission 0, and the PROM
  then writes I/O permission to all ones, so a guest after the PROM sees permissive vectors (established). No
  public consumer other than the PROM writes them, and every consumer's first access assumes its region is allowed
  (inferred). What the silicon resets to before the PROM runs: unknown; a read of `0x604010` at power-on before any
  PROM store would settle it.
- With no link the stock PROM launches no vector operation. Over a cable it reads and writes the peer with route 0 and
  clears the status by reading the status-clear register, so read-to-clear is inferred from that use. A Bedrock
  specification or a hardware read would confirm it. The real-time clock local and filter control reset to the stock PROM
  table's defaults, `0x100000640` and zero (established from the PROM's register table).
- Who decodes the L1 UART is not this unit by any public statement; it sits in Hub special space at the register window
  plus `0x80`, the address contract is with the [L1 controller page](../l1/README.md).

## Interrupts

The error bits raise the block's error request into both processor interfaces as pending-1 bit 55 (see
[Errors](#errors)). No other interrupt originates in this unit (inferred from the header's lack of any other).

## Byte order, DMA and revisions

- DMA: the block has no DMA engine and no descriptors; the vector engine moves single 64-bit values by request packet
  ([Vector I/O](#vector-io)).
- Byte order: all registers are 64-bit and none is documented as swapped. Bit 33 of the MicroLAN register means a 32-bit
  access cannot write the whole register. Unknown: any narrower access behaviour; would be settled by a Bedrock
  specification or hardware reads at narrow widths.
- Revisions: the revision field is 1 for Bedrock 1.0 and 2 for 1.1 ([Identity and node number](#identity-and-node-number)). No
  other difference between revisions is known; would be settled by a Bedrock revision guide.

## Errata and driver workarounds

- Scratch 3 is used as a hub-wide test-and-set lock by both the Itanium L1 driver and the stock PROM, which breaks a lock
  held past a timeout; the PROM therefore tolerates a stuck lock (established).
- The IP35 does not support the vector engine's exchange type because the scratch registers do locks directly (header
  comment).
- No erratum is published. Unknown whether any exists; would be settled by a Bedrock revision guide.

## Timing and ordering

- The vector engine answers the parameter write at once, before the operation finishes; software waits for busy to
  clear, then writes the parameter register last ([Vector I/O](#vector-io)).
- An error while the header-1 valid bit is set sets overrun and changes nothing else ([Errors](#errors)).
- The MicroLAN timing fields have no stated unit or completion latency, so timing is unknown ([MicroLAN control](#microlan-control)).

## Vector read and write as the PROM uses them

Rating: established, from the IP35 PROM 6.210 disassembly, except where marked.

- Primitives: read at `0x1fc1663c`, write at `0x1fc163a4`, behind wrappers at `0x1fc5875c` and `0x1fc58714`. They address
  node n's registers in the remote form `0x9200000001800000 + (n << 33) + 0x60c0xx`.
- Each operation makes up to 8 attempts. A read clears the status register (`0x60c038`), reads status and gives up on
  success if status is valid. It polls parameters bit 63 up to 256 times at 100 us, seeds read data with
  `0xdeadbeefdeadbeef`, writes the route, then writes parameters last (address 23:3, write id 39:32, request id 50:40, type).
  A write stores data, then route, then parameters.
- Reads use request id `0x1c8` and type 0. Writes use request id `0x7b` and type 1. The POD read primitive
  (`0x1fc29054`) uses id `0x123` and a 10,000-iteration poll.
- Completion: poll status up to 256 times, 100 us apart, for valid (25.6 ms per attempt, about 205 ms over the 8 attempts; inferred from the counts).
  A reply is accepted only with overrun clear and the request id, write id and address echoed. Status bits 2:0 must equal
  the launched type (a read requires 0 at `0x1fc16858`; a write requires 1, checks at `0x1fc165ac` to `0x1fc165d8`).
  Values 4, 5 and 6 are address, command and protection errors.
- Route: a string of 4-bit port numbers, first hop in the low nybble, extended by `port << (4 * hops)` (`0x1fc58268`).
  Route 0 reaches the device at the other end of the node's own cable.
- Link test (`0x1fc5f798`): 32 vector reads of `0x600000` with route 0, then a count of port-error check-bit errors
  (bits 15:8); 6 or more means a bad link. Discovery (`0x1fc272dc` to `0x1fc26f70`, `0x1fc26ca4`) reads `0x600000`
  with route 0 and dispatches on the part field (27:12): `0x3012` hub, `0x3017` router, otherwise reported or dropped.
- Both routines test NI port status bit 1 first and launch nothing without a link (a one-node boot launched no vector
  operation).
- The status-clear register is read-to-clear: inferred from the PROM reading it before every launch and never writing it,
  with the Origin 200 sibling in mainline `sn0/hubni.h` line 41.
- The reply checks never use the return route or the source field. Both PROM primitives (`0x1fc163a4`, `0x1fc1663c`) and the IRIX 6.5.30 kernel's
  `vector_read_node` (`kernel.o` `0x6db4`) and `vector_write_node` (`0x6b4c`) test only the valid bit (63), overrun (62), the type in bits 2:0, the
  request id (50:40), the write id (39:32) and the address (23:3) of the status, and none loads the return-route register (`0x60c028`); its only access is
  a store of zero during initialisation. So no shipped software depends on the return route or on status bits 61:51, and their contents are unknown;
  a Bedrock specification or a vector read on a cabled pair would settle them (established for the checks).
- Unknown: a nonzero route on a direct pair, launch with no link, and the reset values of busy and valid.

## Node number assignment as the PROM does it

Rating: inferred, from the same disassembly; the store sequence itself is on
[config write timing](../hub/config-write-timing.md).

- The identity fields behave as read-only: the PROM stores 0 to the whole word at `0x1fc67718`, yet discovery later reads
  part `0x3012`.
- The setter at `0x1fc5c32c` replaces bits 39:32 and, if the region argument is non-negative, 47:46, with the store at
  `0x1fc5c384`. Re-reads are at `0x1fc61294` and `0x1fc612b0`.
- The remote headless path vector-reads the revision word, replaces 39:32 and 47:46, and vector-writes it back (POD routine
  `0x1fc28b04`).
- Later addresses come from the programmed number: `programmed << 33`, cached form `0xa800000002000000 | n << 33`,
  registers through `0x9200000001800000 + (n << 33) + offset`.
- Unknown: why the setter stores three times, the hardware reset node number, and the flag-word bit 24 that selects
  region size 1.

## Scratch words as the PROM uses them

- Scratch 1 bits 11:0 hold the node number, `0xfff` meaning unassigned: `scratch1 |= 0x4000000fff` at `0x1fc60c24`, and the
  master writes its own number at `0x1fc5ccd0`. The same store sets bit 38 (`0x4000000000`), whose meaning is unknown: nothing read here tests it, and a search of the PROM for loads of scratch 1 that test bit 38, or a Bedrock specification, would settle it. Bit 17 is set at the end of discovery (`0x1fc5f3cc`). Bit 13 is set and
  cleared by `0x1fc5ea08`. Established.
- The PROM writes flag words at power-on: `0x0000080690349000` (Origin 300), `0x6000081690349000` (Origin 350) and
  `0x6000081690341000` (Tezro), seen in verbose PROM traces; the storing instruction was not recorded and the bit meanings
  are open. Rating: established; meaning unknown.
- Scratch 0 is written `0x52c5878c` after the PROM prints "Hub NIC: 0x52c5878c". Rating: established.
- OpenBSD's IP35 reboot request goes in scratch 2 (`ip27_machdep.c` lines 680-704, `mnode.h` lines 456-466): magic
  `0x0ead0000` ORed with a command (halt `0x10`, power down `0x20`, restart `0x30`, reboot `0x40`, enter interactive
  monitor `0x50`) and options (no diagnostics `0x100`, no memory init `0x200`). Established. No public source says
  the firmware reads it back; the PROM does (see the scratch 2 item under the further observations below).

## MicroLAN by analogy with the XBridge

Rating: inferred for Bedrock. XBridge ASIC specification rev 0.5 (printed pp. 79-80) describes a control register whose
low 20 bits match this one field for field. A write starts one of four primitives, bit 1 polls for completion and read
data is in bit 0. Example timings in microseconds:

| Primitive | Pulse | Sample |
|---|---|---|
| Reset plus presence | 500 | 65 |
| Write 0 | 80 | 1 |
| Read | 5 | 5 |
| Write 1 | short | 80 (result ignored) |

The Read ROM command is `0x33`, then family code `0x01`, a 48-bit unique value and an 8-bit CRC, least significant bit
first (p. 80). This is the XBridge's. The header names a Dallas 1990A for Bedrock (a header claim, inferred); whether the part fitted
on the node board is that or a DS2505 is not established (a node-board part marking would settle it), and no
public Linux or OpenBSD consumer of the MicroLAN control register exists. The register type is u64 (`arch.h` line 28).

## Real-time clock use and header cites

- The PROM starts the clock at `0x1fc6b600` (called from `0x1fc00a2c`) with use-internal, global-clock-enable and a
  computed maximum count. The tick is (max count + 1) x 10 ns, inferred from
  `counter * (((control & 0x3ff0) >> 3) + 2) / 200` at `0x1fc6b73c`: that is 2 x (max count + 1) cycles of a 200 MHz clock, and 200 MHz is the
  Bedrock clock the PROM prints ("Configured bedrock clock", and "Bedrock freq : 200 MHz" in published captures) and divides by the real-time
  frequency to get the count above. The IRIX 6.5.30 kernel reads the same field and computes the tick as `10 * (max count + 1)` nanoseconds
  (`init_timebase` `0x27864`, `nanotime` `0x292ec`), which agrees. Inferred for the identity of the header's "system clock" input with that
  clock; established for the arithmetic. No public tree reads the real-time local control or
  filter registers. IP27 PROM Technical Reference 108-0170-001 p. 50 names the PI real-time local control only as a POD
  debugger register.
- Public Linux 2.5.40 `hublb.h` lines: error bits 563-569, mask clear 624-632, hdr1 686-699, hdr2 753-755, data 789-821,
  real-time control 919-927, filter 977-995, scratch 0/1/2 at 1047/1069/1091, vector 1327-1339, 1385-1408, 1427-1518 and
  1535-1551, permission 310-319, 338-340 and 359-368, soft reset 387, region present 420-429, nodes absent 448-454.
- Consumer behaviour (established): the Itanium debug code reads and zeroes error bits and zeroes hdr2
  (`klgraph_hack.c` lines 133-134), against the header; `huberror.c` lines 92-93 write all ones to mask clear;
  `hubpi.h` lines 1107-1109 say bit 55 cannot be cleared through the PI; `stubs.c` lines 163-176 make the vector routines
  stubs; `sn1/ip27config.h` line 50 gives 1250 kHz.
- Established (public posts), unexplained: the PROM `hinv -v` output in Nekonomicon thread 16724335 and OpenBSD list message
  marc-139223952727384 (nasid 0 and 1) mark BASEIO "(nasid 0)" on both Bedrocks.
- Manufacturer in the widget identification, settled for the PROM-table value only: A public widget table gives `0x036` (OpenBSD xbowdevs
  lines 21 and 80; Linux `xwidget.h` lines 96 and 109). The PROM table's resets for the revision register here (`0x23012049`, part `0x3012`, the Bedrock) and for the I/O interface's widget
  identification (`0x1c110049`, part `0xc110`, a different unit) both give `0x24` in bits 11:1, as does the IRIX 6.5.7 source's Hub register description. The OpenBSD line predates any Bedrock hardware and no
  hardware read backs `0x036`; the reasoning is under
  [the manufacturer code](../bedrock_ii/README.md#manufacturer-code-0x24-or-0x036). Established for `0x24`; the word
  a real Bedrock returns is unknown.
- Scratch 1 and 2 resets: the header says they are not reset; the PROM table lists 0. Both are recorded; they answer
  different questions.

## Further node-number, scratch and clock observations

- How a hub with processors gets its number (inferred from the PROM disassembly, not executed on one node): for a hub whose
  PROM text prints `> Notifying Hub:`, the master vector-reads the hub's scratch 1, replaces bits 11:0 with the number and
  vector-writes it back. That hub's own processor polls its own scratch 1 every 100,000 delay units of the PROM's delay
  routine (about 100 ms, inferred) until bits 11:0 are no longer `0xfff`, then runs the same local sequence on its own
  revision register. A second POD routine (`0x1fc28b04`, which warns that changing the node ID is very dangerous) either runs
  the local sequence or rewrites a remote revision word through the POD vector primitive. On a directly cabled pair both
  hubs have processors, so the only cross-node writes on this path are the vector writes to scratch 1 (inferred from the two
  paths).
- Scratch 2 at reset (established, IP35 boot PROM 6.210 disassembly): the PROM tests scratch 2 at reset and skips two
  start-up routines (that they are cache self-tests is inferred) when bits 27:16 hold `0x0ead` and bit 8 (the no-diagnostics option) is set; both
  tests are at `0x1fc00c2c` to `0x1fc00c48` ([IP35 PROM notes](../../software/firmware/ip35/prom-md-config.md)).
- Node numbers on a directly cabled pair are not settled by the captures. The Nekonomicon two-brick thread holds two
  inventories of the same two modules. In its 2012 posts the modules are joined through a NUMAlink router and the PROM's
  `hinv -v` shows module 001c01 at nasid 1 and 001c02 at nasid 0, so numbers come from discovery, not from the module number.
  In its November 2010 post the modules are, by inference, cabled directly (the poster writes that he NUMAlinked the two
  modules and only later hooked up a router); there the BASEIO PROM's `hinv -v` prints nasid 0 for both Bedrocks while listing
  processors 4 to 7 on 001c02, unexplained (a print artefact is plausible but not shown). An OpenBSD-list capture of another
  pair (two Origin 300 systems and a NUMA cable, no router in its inventory) prints nasid 0 on 001c01 and nasid 1 on 001c02.
- Clock control (established, IP35 PROM 6.210 disassembly): the PROM's clock start at `0x1fc6b600` first stores
  `0x100000000` (use-internal, clock off), zeroes the processor interface's real-time counter, then stores
  `(freq_hub / freq_rtc / 2 - 1) << 4 | 0x100000001`, where the two frequencies are the doublewords at `+0x78` (hub) and `+0x80` (real-time) of the boot window (loads at `0x1fc6b64c`
  and `0x1fc6b650`; the layout matches the SN1 configuration header's `ip27config`, whose hub and real-time frequency members sit 24 and 32 bytes into the block).
  With the 200 MHz Bedrock clock the PROM prints and the 1,250 kHz real-time frequency the configuration header names, the division gives 79, so the
  word is `0x1000004f1`. The routines at `0x1fc6b68c` and `0x1fc6b6b4` clear and set bit 0 of the register. The later global-clock
  set-up is the IO PROM's, in the next item.
- Global clock across nodes (established, IO PROM 6.210, image `io7prom.bin`, routine `0xc0000000130e3598`). The routine computes the maximum
  count from the same two boot-window words as half their quotient, minus 1 (79 at 200 MHz and 1,250 kHz), unless a lookup made at its start
  returns a value from 3 to 127, which it uses instead. It reads the launching node's local control, clears use-internal, global-clock enable and
  the maximum count, inserts the new count (`0x4f0` for 79 with the other fields zero) and stores the word to that node and to each node in its lists,
  after seeding both processor interfaces' counters on each listed node with the launching node's count. It then sets use-internal and global-clock
  enable on the launching node alone (`0x1000004f1`), reports a listed node whose counters have not passed the seed, and writes `0x100000` (mask enable,
  complex filtering) to the filter control of the nodes in its first list. The QEMU manual page gives the `0x4f0` then `0x1000004f1`
  sequence to the IRIX kernel instead, and says its kernel routine is not located in an image.
- The IRIX 6.5.30 IP35 kernel (`unix.IP35`) only loads the local control, through a pointer to `0x9200000001604200`; a scan of its text found no
  store to it and no other construction of the offset `0x604200` or `0x604208` (inferred, from a static scan).

## Open questions and the test that settles each

| Question | What would settle it |
|---|---|
| Power-on values of the revision, error, permission, real-time clock and vector registers | A read of each after PROM hand-off on an Origin 300, or a Bedrock specification |
| Which reset clears the scratch 1 and 2 values | A Bedrock specification, or a scratch read after each reset kind on hardware |
| Whether a write of a nonzero value to vector status does anything, and whether a read or a write clears vector status clear | A Bedrock specification, or a hardware read of the status after each access kind |
| Route encoding and return-route contents for vector I/O | A Bedrock specification, or a cabled pair of Bedrock nodes read on hardware |
| MicroLAN timing, command set and identity content | A bus trace of the serial part, or the identity part's data sheet; neither is held |
| Real-time counter frequency actually produced | A timed read of the counter on an Origin 300 |
| Meaning of the debug select values | A Bedrock specification |
| Whether identity fields accept writes | A Bedrock specification, or a read-back after a write on hardware |

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) |
| reset values | [What survives a reset](#what-survives-a-reset) |
| bring-up sequence | [Bring-up and software expectations](#bring-up-and-software-expectations) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | Not applicable: the block has no DMA engine; the vector engine moves single 64-bit values by request packet ([Vector I/O](#vector-io)) |
| byte order | [Byte order, DMA and revisions](#byte-order-dma-and-revisions) |
| error behaviour | [Errors](#errors) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Identity and node number](#identity-and-node-number) |
| software expectations | [Bring-up and software expectations](#bring-up-and-software-expectations) |
| pixel formats and arithmetic | Not applicable: no pixel data passes through the block |
| algorithms | [Real-time clock](#real-time-clock) for the filter algorithms; the vector engine is in [Vector I/O](#vector-io) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | Unknown: how the MicroLAN pin reaches the node board's serial part beyond the header's naming of it (see [MicroLAN control](#microlan-control)); would be settled by a node-board schematic or the part's data sheet |

Checklist: complete

## Cold read

Last read at d24b4d56c5cb on 2026-12-24: 6 gaps fixed, 17 hardware-only, 20 model approximations listed below.

- Vector launch with no link, or with a nonzero route on a direct pair, latches nothing and logs; the page leaves both unknown.
- A launch while vector status is valid sets overrun and does not launch; the page does not say what a launch over unread status does.
- A powered-off peer answers route 0 with status valid, error code 4 and return route 0; the page says an error reply leaves the status fields alone.
- Vector request types 2 and 3 are refused with no reply; the page leaves them unknown.
- A vector operation completes inside the parameter write and busy never reads set; the page says only that the reply comes at once.
- Nonzero writes to vector status and status clear are ignored, zero clears, and a read of status clear clears status; the page does not say which access clears.
- Vector registers reset to zero and the real-time controls to the PROM table values (`0x100000640` and zero) on every reset; the silicon values are unknown.
- Node number and region size reset to the machine's configured values on every reset; the hardware reset node number is unknown.
- Soft reset also returns this block's permission vectors and region present to their reset values; the page does not say whether they survive.
- Error bits start at zero at power-on, and the error header and data clear on reset; the page gives no silicon power-on value or reset behaviour for the header and data.
- Error header and data are stored but never captured, so no first-error capture, valid or overrun happens; the Errors section describes capture.
- Permission vectors are stored but not enforced, and the CPU override always sets region 0; the enforcement rules are not modelled.
- Region present and nodes absent are stored, and the invalidate acknowledgement is not modelled.
- Identity fields are read-only, and a write naming region size 3 is ignored whole; the page leaves writability unknown.
- The MicroLAN controller runs one 1 µs slot per write, drops a write made during a slot, and attaches no identity part; the page leaves timing, commands and content unknown.
- Only 8-byte accesses are accepted and narrower ones are rejected; the page leaves narrow access unknown.
- The global-clock filter and clock loss are not modelled: filter registers are stored and the model never raises error bit 10 itself.
- The real-time counter ticks at (max count + 1) x 10 ns, so the reset value 100 counts at about 990 kHz; the page leaves the produced frequency unknown.
- Scratch 1 writes are held and reads release withheld boot posts to other nodes, a firmware rendezvous choice the page does not describe.
- Debug pins read as zero; the page gives no pin values.
