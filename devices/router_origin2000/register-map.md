# Origin 2000 router: register map and software behaviour

The Origin 2000 and Onyx2 router is the six-port CrayLink switch described on the Origin 2000 router page. That page holds the public facts. This page holds what the software that drives the chip shows: the full vector-addressed register map with field layouts and reset values, the routing-table entry encoding, the fences, the one-wire identity register, the histogram, and the order in which the stock PROM and the kernel touch the chip. It is for the Origin 2000 router; the Origin 3000 router is a different chip and none of this transfers to it (see the SN0 and SN1 router census).

Sources, all from IRIX 6.5.7 unless stated and restated in our own words: the PROM's machine-readable router register table (the PROM library's router description table, also compiled identically into the crash-analyser's register library); the kernel router header (the kernel's router header, revision 1.53; the 6.5.5 copy, 1.52, differs only in two size limits); the PROM's discovery, routing, diagnostic, self-test, partition and boot code; the PROM libraries' vector and one-wire primitives; the kernel's router, error-dump, system-controller and link-statistics code and the `linkstat` command; and a bounded disassembly of the PROM 6.156 payload from IRIX 6.5.30 (SHA-256 `c2c69bf33c375b43ec7ac511fab41ddf595be1b6838ae717e58a9a1273437fdd`) for router vector completion and its error display. Public sources are the SGI Origin2000 PROM manual (printed p. 1-3), Prestor's thesis (printed p. 81), Galles' Spider paper, the Origin and Onyx2 Theory of Operations manual (007-3439-002, printed pp. 80-83) and the Dallas DS2505 specification. Software expectations are not silicon measurements: every row below is graded as established unless it says otherwise.

## Role

The Router is a six-port CrayLink switch. It connects Hubs and other Routers,
chooses an output for each incoming message, and moves the message through a
six-way crossbar. The Theory of Operations manual calls the routing adaptive and
says different messages for one destination may take different paths (printed
80, PDF 94); the designer's paper describes software-programmed tables that
define a static route between every pair of endpoints, with software free to
reprogram them (printed 36, PDF 3). The public record does not reconcile the
two. A router register document, or a console observation of two messages to one destination taking different paths, would settle it. Wormhole forwarding lets a message advance
before the Router has received its final unit.

Each port has a source-synchronous physical interface, link-level protocol
logic, a receiver, a sender, and routing-table access. The receiver manages
virtual channels and temporarily stores blocked traffic in dynamically allocated
memory queues (DAMQs). It bypasses those queues when the requested output is
available. The sender accounts for link credits before transmitting. Packet
age raises the priority of traffic that has failed to advance.

The following describes one of six identical ports. A message enters through LLP,
the receiver selects a virtual channel, and the routing table determines the
direction the message should take after its next Router hop. If the output is
free, bypass logic presents the message directly to the crossbar. Otherwise the
receiver assigns DAMQ storage. Arbitration chooses among contenders, giving
older traffic priority, and the selected sender transmits only while the remote
link grants enough credits (Theory of Operations, printed pp. 80-83).

## Message layer

Established by the designer's paper (the matrix's message-header and
flow-control rows):

- A message is a header micropacket followed by zero or more data micropackets;
  a tail bit marks the last one. A micropacket is 128 bits of data plus 8 bits of
  sideband, and the sideband carries virtual-channel tags and credits.
- The header carries a 9-bit destination identifier, a 4-bit direction, an 8-bit
  age, and 2 bits of congestion control, 23 bits in all. How many of the
  remaining bits carry data is open: the paper's figure labels a 42-bit data
  field while its prose reserves 23 of 128 bits and says the rest function as
  data (the matrix's message-header row). The direction
  is the exit port of the chip that receives the header. Direction 0 is reserved
  for the chip's own administration block, so a data message uses directions 1
  through 6.
- The destination identifier is the node number, which the PROM manual describes
  as the nine-bit value placed in address bits 40:32 to reach a node (the
  remote-addressing row). Its upper 5 bits are the meta address and its lower 4
  bits the local address.
- Four virtual channels, credit-based flow control per channel, 256-byte receive
  buffers per virtual channel per port, and a per-port set of linked lists, one
  per output port per virtual channel, so a blocked head does not stall traffic
  for other outputs.
- Age is 0 to 239 for ordinary traffic and 240 to 255 for sixteen high-priority
  levels; a message ages at a programmable rate as it crosses chips and the
  arbiter favours the oldest. A tail-timeout timer fabricates a tail and flags an
  error when a channel stalls mid-message; a deadlock timer resets a port that
  stays full with no progress.

The paper's "direction" and the routing-table entry encoding established below are reconciled in the routing-table section: the value the PROM writes is a turn count relative to the port a message enters on, and the paper's statement that the direction names an exit port is true of the port the count resolves to.

## Facts the public sections lack

The routing, vector-routing and register-name facts from the public manuals, the
paper and the patent are on the Origin 2000 router page. These two facts come from
IRIX source.

- A vector holds at most fifteen hops. The vector register is sixteen nybbles and
  the terminating nybble must be zero, so the PROM refuses to probe past a path
  fifteen hops long (the PROM's discovery code).

- The per-port reset-mask registers are the paper's reset fences, and the PROM's
  `FencePorts` log variable lists the ports it fences; the fence section below
  gives the two registers that implement a fence.

## Register map

Every fact in this section comes from the PROM's machine-readable Router register
table, cross-checked against the kernel's Router header; the two agree on every
address and every field position. Where software behaviour qualifies a table
entry (a field the table marks read-only that software writes, a clearing
behaviour the table does not state), the qualification is given with the
register and its source named.

### How a vector access selects a register

A Router has no window in the processor's address space. Every access is a vector
operation launched from a Hub: the Hub's vector-parameters register carries a
17-bit register address in its bits 19:3 and a two-bit operation (read, write, or
exchange), the vector register carries the route, and the vector-data register
carries a 64-bit datum (the Hub network interface page, `devices/hub_ni`, whose
address field the PROM's Hub register table gives as bits 19:3 too). Consequences
for the Router:

- **Addresses are 20 bits with the low three bits always zero.** Every Router
  register sits on an 8-byte boundary and the table entries are 8 bytes apart.
- **Bits 19:16 select a block.** Block 0 holds the chip-wide registers, blocks 1
  through 6 hold that port's five registers at the same low offsets, and block 7
  holds the two routing tables. Bits 15:0 select the register within the block.
- **Every access is a whole-register, 64-bit operation.** There are no byte,
  halfword, or word vector accesses; a register narrower than 64 bits returns its
  defined bits and ignores writes to the rest, except where the map says the
  upper bits read undefined.
- **The three operations.** A read returns the register. A write stores the
  datum. An exchange is what the PROM's own vector code describes: the datum is
  stored only if the register currently holds zero, and the value before the
  operation is returned either way (the PROM library's vector code, the exchange routine's
  description). Every exchange the PROM issues targets scratch register 1, and
  its lock protocol works under either a conditional or an unconditional
  exchange, so the conditional reading rests on the routine's description alone.
- **The response echoes the request.** The reply the Router builds carries back
  the access identifier, write identifier, register address, and operation type
  the request carried, and the Hub latches them in its vector-status register.
  Software checks the request identifiers, operation type, and address and
  treats a mismatch as a fatal reply error.
- **Reply source encoding is unsettled.** The Hub vector-status source field is at bits 61:51 in the register table and bits 60:51 in the shared kernel and public Linux header mask, in both the 6.5.5 and 6.5.7 copies. The 6.5.7 standalone PROM driver and kernel vector driver test valid, overrun, response type and the echoed request fields without looking at the source field; the only direct consumer is a maintenance command that prints the masked field after an error, and error capture can keep the whole raw status word. A bounded disassembly of the PROM 6.156 payload shows that successful mapped read, write and exchange completion does not consume, mask, compare or branch on bits 61:51, and that its maintenance error display extracts bits 60:51 only after another check has classified the operation as failed. Unmapped accesses, failed completions, raw-status reporting, other firmware and the separate Return Vector latch are outside that result. The value a router really puts in the field is unknown.
- **A vector that ends at this chip.** When the remaining vector nybble is zero
  the request is for this Router's own registers. The status register's
  input-port field then tells the requester which port the request arrived on.
- **An access to an unmapped address:** not established. No code read touches an address outside the map and no comment says what the chip answers. The Hub-side status type 4 (address error) is the receiver's verdict for a bad address in the vector protocol; whether the router renders it, or answers with the undefined register contents, is open.


### Access-type legend

The register table classifies every field. The classes that occur in the Router
table, in our words:

| Class | Meaning |
| --- | --- |
| read-only | Readable; writes are ignored. |
| read-write | Readable and writable. |
| write, one clears | Readable; writing a one to a bit clears that bit. Software clears these registers by writing zero, which under this class would clear nothing, and the error and histogram sections below note that the software consumers write zero to the clearing alias and the histogram. |
| read-clear | Readable; the read itself clears the register. |
| write, side effect | Not readable as state; a write performs an action. |
| write, value ignored | A write performs an action and the datum does not matter. |
| write-only | The field can be written and does not read back. |

### Chip-wide registers (block 0)

| Offset | Name | Width | Access | Reset | Purpose |
| --- | --- | --- | --- | --- | --- |
| `0x00000` | `RR_STATUS_REV_ID` | 49 | mixed | see fields | Identity, revision, straps, per-port link state, local errors, LEDs, and the port a request arrived on. |
| `0x00008` | `RR_PORT_RESET` | 8 | write, side effect | 0 | Reset triggers: bit 7 a warm reset, bits 6:1 reset link 6 through 1 (bit *p* resets port *p*), bit 0 resets the chip's own administration block. |
| `0x00010` | `RR_PROTECTION_CONFIG` | 21 | read-write | see fields | Partition identifier, force-local, meta identifier and its valid bit, and the six chip-level reset permits. |
| `0x00018` | `RR_GLOBAL_PARMS` | 64 | read-write | see fields | Timeouts, aging, retry limit, clock select, bypass enable. |
| `0x00020` | `RR_SCRATCH_REG0` | 64 | read-write | 0 | Scratch. Software keeps the cached NIC, the local identifier, and the booted flag here. |
| `0x00028` | `RR_SCRATCH_REG1` | 16 | read-write | 0 | Scratch, 16 bits. The kernel header says the upper 48 bits read back as garbage; software masks them. Used as the Router lock. |
| `0x00030` | `RR_DIAG_PARMS` | 20 | read-write | 0 | Histogram mode, reset-on-deadlock, per-port force-eight-bit, per-port disable, per-port send-data-error. |
| `0x00038` | `RR_NIC_ULAN` | 34 | mixed | see fields | The one-wire bus master for the board's identity chip. |

**`RR_STATUS_REV_ID` fields.** Bits 63:49 are not defined.

| Bits | Access | Reset | Meaning |
| --- | --- | --- | --- |
| 48:46 | read-only | 0 | Input port: the port number (1 to 6) on which the request that is reading this register arrived. |
| 45, 44, 43 | read-only | 0 | Port 6: eight-bit mode, link working, reset failed. |
| 42, 41, 40 | read-only | 0 | Port 5: the same three. |
| 39, 38, 37 | read-only | 0 | Port 4: the same three. |
| 36, 35, 34 | read-only | 0 | Port 3: the same three. |
| 33, 32, 31 | read-only | 0 | Port 2: the same three. |
| 30, 29, 28 | read-only | 0 | Port 1: the same three. In general port *p* has reset-failed at bit 25+3*p*, link-working at 26+3*p*, eight-bit-mode at 27+3*p*. |
| 27 | write, one clears | 0 | Local single-bit (sideband) error. |
| 26 | write, one clears | 0 | Local stuck error. |
| 25 | write, one clears | 0 | Local bad direction: a vector or direction the administration block could not use. |
| 24 | write, one clears | 0 | Local tail error. |
| 23:22 | read-write | 0 | Unused. |
| 21:16 | see note | 0 | Software LEDs: one bit per port, port *p* at bit 15+*p*. These drive the board's yellow LEDs, which the PROM manual says system software controls. The register table marks the field read-only; the PROM and the kernel both write it through a whole-register write, so the write must be accepted and read back. |
| 15:12 | read-write | 1 | Chip outputs, four general-purpose output pins. |
| 11:8 | read-only | 1 (table) | Chip inputs, four general-purpose input pins wired to board straps; the strap decode is below. |
| 7:4 | read-only | 1 (table) | Chip revision. Production Routers read 2; see below. |
| 3:0 | read-only | 1 | Chip identity. 1 is a Router; 0 is a Hub (public Linux `hub.h`). |

The kernel decodes each port's link-working and reset-failed pair as a two-bit
state: both clear, the link came up and then failed; reset-failed alone, the link
never came out of reset; link-working set, the link is up (the fourth combination
is not used).

**Chip-input straps.** The PROM reads bits 11:8 and treats bit 3 of the field
(bit 11 of the register) clear as "this is a MetaRouter". For an ordinary Router
the field's value 15 is slot R1 and 14 is slot R2 (values 0 to 13 map to no
slot); for a MetaRouter values 0 through 7 are slots 8 down to 1 (`slots.c`,
the PROM's discovery code). So the Origin 2000 module's R1 Router reports `0xf` and R2 reports
`0xe` in bits 11:8 (inferred: public `hinv -v` captures of real Origin 2000 and Onyx2 systems, such as Nekonomicon
thread 16285, list Routers at `/hw/module/M/slot/r1/router` and `r2`, names the IP27 PROM's slot table gives an
ordinary Router only for 15 and 14. The PROM records any other value as router slot 0, so it would show as `r0`; the
IRIX 6.5.7 kernel's substitute slot and jumpering warning need a record without the router class, which that PROM path
does not write); the field is set per board.

**Chip revision on production parts.** Bits 7:4 read 2 on the captured machines (established: IRIX 6.5.7 kernel
router inventory code and `hinv` print this field as the Router's `Revision`, and the Router lines in Nekonomicon
threads 16285, 16731252 and 17194 and the mimgfx Origin 2000 inventory read `Revision 2`). The register table gives 1,
and the PROM's workaround for revisions below 2 is compiled out of the 6.5.7 build.

**`RR_PROTECTION_CONFIG` fields.**

| Bits | Access | Reset | Meaning |
| --- | --- | --- | --- |
| 20:13 | read-write | 0 | Partition identifier, eight bits. |
| 12 | read-write | 0 | Force local: every lookup uses the local table. |
| 11 | read-write | 0 | Meta identifier valid. |
| 10:6 | read-write | 0 | Meta identifier, five bits: this chip's own meta domain. |
| 5:0 | read-write | all ones | Reset permitted from port *p* at bit *p*-1 (the chip-level half of a fence). |

**`RR_GLOBAL_PARMS` fields.** Reset values are those of the register table.

| Bits | Reset | Meaning |
| --- | --- | --- |
| 63:58 | `0x0f` | Local grant timeout. |
| 57:48 | `0x3ff` | Maximum retry count before a link is given up. |
| 47:36 | `0xffe` | Tail-timeout wrap. |
| 35:28 | `0x0a` | Age wrap: the aging rate. |
| 27:20 | `0x01` | Urgent wrap. |
| 19:16 | `0xf` | Deadlock timeout value. |
| 15:12 | `0xf` | Age value at which a message becomes urgent. |
| 11:10 | 3 | Read-only, reads 3. |
| 9:8 | 3 | Local urgent timeout. |
| 7:4 | `0xf` | Tail-timeout value. |
| 3:1 | 0 | Global clock select. |
| 0 | 1 | Bypass enable: the receiver may present a message directly to the crossbar. |

Every field is read-write except bits 11:10. Which of these are timeouts, which
aging, and which credits: bits 63:58, 47:36, 19:16, 9:8, and 7:4 are timeouts
(the tail timeout has a value and a wrap, the deadlock timeout a value, the
local grant and local urgent timeouts a value each); bits 35:28, 27:20, and 15:12
are aging (the rate at which age advances, the urgent-level wrap, and the urgent
threshold); bits 57:48 are the LLP retry limit. No field of this register holds a
credit count. No credit-count field is identified in the documented register map.
This does not establish that every software observation mechanism is absent.

**`RR_DIAG_PARMS` fields.** All read-write, all reset 0.

| Bits | Meaning |
| --- | --- |
| 19 | Absolute histogram mode. |
| 18 | Reset a port on deadlock timeout. |
| 17:12 | Force eight-bit link mode on port *p* at bit 11+*p*. Sampled when the port's link next resets; see [port link reset and forced eight-bit mode](#port-link-reset-and-forced-eight-bit-mode). |
| 11:6 | Disable port *p* at bit 5+*p*. |
| 5:0 | Send a deliberate data error on port *p* at bit *p*-1. |

**`RR_NIC_ULAN` fields.** Bits 63:34 are not defined.

| Bits | Access | Reset | Meaning |
| --- | --- | --- | --- |
| 33:27 | read-write | `0x31` | Clock divider, second phase. |
| 26:20 | read-write | `0x31` | Clock divider, first phase. |
| 19:10 | write-only | 0 | Pulse width. |
| 9:2 | write-only | 0 | Sample point. |
| 1 | read-only | 1 | Done: the bit slot has completed. |
| 0 | read-only | 0 | Received data: the wire level sampled in the slot just completed. |

The layout is the Hub's one-wire master register, field for field
(the Hub one-wire register, `devices/hub_ni`), and the behaviour is
the same: one write starts one bit slot, software polls the done bit, and the
data bit beside it is the bit read. The inspected IRIX 6.5.7 consumer derives
both divider fields from the configured Hub frequency, including when addressing
a Router. It first truncates the frequency to whole megahertz, halves that integer
with truncation, then subtracts one. A 97.5 MHz configuration therefore programs
47 in both fields; a 100 MHz configuration programs 49, matching the register's
reset fields. These are observed software calibration values, not a specification
of the Router's divider circuitry or the physical duration of arbitrary settings.
The bit timings the PROM requests
are the standard one-wire ones: a reset pulse of 520 µs with sample argument 65 and a 500 µs recovery (presence detect), a
write-one as a 6 µs pulse sampled at 110 µs, a write-zero as an 80 µs pulse
sampled at 30 µs, and a read as a 6 µs pulse sampled at 13 µs then a 100 µs
recovery (`nic.c`). The done bit is the output of a bus that has to exist; the PROM reads a Router's
NIC through this register during discovery, and later reads the NIC's
manufacturing pages through it as well.

### Per-port registers (blocks 1 to 6)

Port *p*'s registers are at `(p << 16) + offset`, so `RR_PORT_PARMS1` is
`0x10000` and `RR_ERROR_CLEAR6` is `0x60088`.

| Offset | Name | Width | Access | Reset | Purpose |
| --- | --- | --- | --- | --- | --- |
| `0x0000` | `RR_PORT_PARMS`*p* | 20 | read-write | see fields | LLP tuning and histogram selection. |
| `0x0008` | `RR_STATUS_ERROR`*p* | 34 | write, one clears | 0 | Error flags and counters. |
| `0x0010` | `RR_HISTOGRAM`*p* | 64 | write, one clears | 0 | Four 16-bit counters. |
| `0x0018` | `RR_RESET_MASK`*p* | 6 | read-write | all ones | The per-port half of a fence. |
| `0x0088` | `RR_ERROR_CLEAR`*p* | 34 | read-clear | 0 | The status/error register behind a clearing read. |

**`RR_PORT_PARMS` fields.**

| Bits | Reset | Meaning |
| --- | --- | --- |
| 19:18 | 0 | Histogram select: 0 characterises message age, 1 measures link utilisation, 2 characterises the DAMQ (kernel header). |
| 17:16 | 0 | Virtual channel selected for the DAMQ histogram. |
| 15:10 | 6 | Null-packet timeout. |
| 9:0 | `0x3f0` | Maximum burst. |

**`RR_STATUS_ERROR` and `RR_ERROR_CLEAR` fields.** The same layout; bits 63:34
are not defined.

| Bits | Meaning |
| --- | --- |
| 33 | Receiver FIFO overflow. |
| 32 | A packet arrived for an illegal port. |
| 31:28 | Deadlock timeout bits. |
| 27:24 | Receiver tail timeout bits. |
| 23:16 | Retry count. |
| 15:8 | Check-bit error count. |
| 7:0 | Sequence-number error count. |

The kernel treats a count that reads as all ones as having overflowed. The PROM's
link diagnostics compare the check-bit count before and after a burst of vector
reads and fail the link when it grew by more than 5 (`rtr_diags.h`).

**`RR_HISTOGRAM` fields.** Bits 63:48 bucket 3, 47:32 bucket 2, 31:16 bucket 1,
15:0 bucket 0. What the buckets count depends on the port's histogram select.
The exact definitions and the 50 MHz utilisation timebase are in the histogram sections.

**`RR_RESET_MASK` fields.** Bits 5:0, bit *p*-1 for port *p*, all ones at reset.
Their reading is in the fence section.

### Routing tables (block 7)

| Offset | Name | Count | Width | Access | Reset |
| --- | --- | --- | --- | --- | --- |
| `0x70000` + 8×*n* | `RR_META_TABLE` entry *n* | 32 (*n* = 0 to 31) | 24 | read-write | undefined |
| `0x70100` + 8×*n* | `RR_LOCAL_TABLE` entry *n* | 16 (*n* = 0 to 15) | 24 | read-write | undefined |

An entry holds six 4-bit fields, one per exit port: the field for exit port *p*
occupies bits 4*p*-1 down to 4*p*-4, so port 1 is bits 3:0 and port 6 is bits
23:20. The register table gives no reset value; the PROM writes every entry of
every Router before any table-routed traffic exists. Entry encoding and lookup
are in the routing-table section below.

### Built-in self-test registers (block 0)

| Offset | Name | Width | Access | Reset | Purpose |
| --- | --- | --- | --- | --- | --- |
| `0x00050` | `RR_BIST_DATA` | 64 | read-write | 0 | Scan data in and out. |
| `0x00058` | `RR_BIST_READY` | 1 | read-only | 0 | Bit 0: the scan engine is ready for the next operation. |
| `0x00060` | `RR_BIST_COUNT_TARGET` | 8 | write-only | 0 | Bits 7:6 the target scan chain (1 logic self-test, 2 array self-test, 3 clock control); bits 5:0 the number of bits in the next shift, where 0 means 64. |
| `0x00068` | `RR_BIST_SHIFT_LOAD` | 64 | write, value ignored | 0 | Shift the data register into the target chain. |
| `0x00070` | `RR_BIST_SHIFT_UNLOAD` | 64 | write, value ignored | 0 | Shift the target chain out into the data register. |
| `0x00078` | `RR_BIST_ENTER_RUN` | 64 | write, value ignored | 0 | Start the self-test. The Router resets itself when it finishes. |

The PROM drives these only from the POD `rbist` command, never on the boot path. Its first action is an unbounded ready poll, so a router that answers vectors must eventually report ready; no source gives that delay. The table's zero is the asserted-reset value, before the administration interface is available.

The driver's sequence, for a chain written 64 bits at a time, waits for ready,
writes count and target, waits again, writes a bit-reversed data word, triggers a
load, and waits for completion. Reading replaces the data write and load with an
unload followed by a data read. A zero count means 64 bits. Targets 1, 2, and 3
select the logic, array, and clock chains.

`rbist le` loads the one-bit clock chain and the 191-bit logic chain before
starting the test. `rbist ae` loads the clock chain and the 110-bit array chain.
Both reset the Router. The selected result chain survives reset so the later
`rbist lr` or `rbist ar` command can unload it after the Router returns. A
completed run reports status 2. Any other status is incomplete or failed for
acceptance. The status is a two-bit field at the end of either result chain: in the first 64-bit word unloaded it reads 2 as bit 62 set and bit 63 clear (the PROM's self-test code and scan-chain layout, IRIX 6.5.7). The logic result chain contains a 62-bit signature, but the
inspected PROM narrows it to a 32-bit integer before printing it. Array results
expose and print 12 result bits. The PROM compares neither result with an
expected Router value and emits no Router pass/fail result. Deterministic opaque
result fields are not compared by the PROM. A literal router BIST acceptance needs a revision-matched expected
result or an observed known-good Router result.

The enter-run request may lose its normal vector reply when the router resets; the command interpreter discards the execution return value and relies on a later result command. A ready bit or an echo of loaded scan data is not a completed self-test.

## Behaviour

### Reset state

The reset values below are the ones the IRIX PROM's register table states (a firmware table, established, not a hardware read): identity 1, revision 1,
chip outputs 1, every link-state bit clear, no local errors, LEDs off, every reset
permit set (protection configuration bits 5:0 and every port's reset mask all
ones), meta identifier 0 and not valid, force-local clear, partition 0, the global
parameters at their table values with bypass enabled, diagnostic parameters 0,
both scratch registers 0, every port's parameters at null-timeout 6 and maximum
burst `0x3f0`, error and histogram registers 0, self-test ready 0, and the
one-wire dividers at 49 with done set. The routing tables hold undefined values.
The PROM's discovery relies on scratch register 0 and 1 being zero after a reset
(its own precondition list says so) and on the tables being unprogrammed.

The port-reset register defines three scopes: bits 1 through 6 reset one link engine, bit 0 resets the local administration block, and bit 7 requests a warm whole-chip reset. Neither the published block boundary nor the firmware's use of the register gives a register-retention table for any of them: unknown. Firmware sets the forced width and then resets selected ports without rebuilding the router, which rules out a whole-chip reset for that use.


### Link state, and the port a request arrived on

Each port comes up when its peer does: link-working sets, reset-failed stays
clear, and eight-bit-mode reflects the width negotiated at the port's last link
reset. A force-eight-bit bit in the diagnostic parameters is an input to that
negotiation, not a direct view of the status bit; see
[port link reset and forced eight-bit mode](#port-link-reset-and-forced-eight-bit-mode).
The kernel reads reset-failed set as a port that never
came out of reset and both bits clear as a port that came up and then dropped;
whether an unconnected port reports the former or the latter is not fixed by the
source read. Every reader of a Router's
status register learns which port it is attached to from bits 48:46, which the
chip fills per request with the arrival port. The PROM uses that field to learn
the topology (which port of the Router the current hop entered), to pick which
per-port error register describes the link it just crossed, and to decide which
diagnostic-parameter bit sends an error back along it.

A port shuts down after the retry limit is exceeded (the paper) and its
link-working bit clears; software sees this only by polling, and the kernel
polls every Router every 2 seconds. Nothing in the source read raises an
interrupt from a Router toward a Hub; the Hub's own NI error interrupt covers the
Hub's end of the link only.

### Port link reset and forced eight-bit mode

Status words: *established* is stated by a cited document or fixed by the code read;
*inferred* is a conclusion the code supports but does not state; *unknown* is
not settled by anything held.

**Who uses it.** Firmware and the kernel switch the module-external Router links
between eight-bit and sixteen-bit mode as a power-fail workaround. The stock PROM
does it during boot on a partitioned system (see the programming sequence
below). IRIX does it at run time: it selects sixteen-bit mode when the system
controller driver starts and eight-bit mode on the power-off path and when the
module controller reports a power-down event. The run-time sequence, executed by
one processor per module while the other processors are held in an interrupt
handler (the processor that started a software power-off is masked and never
enters it), is: read-modify-write `RR_DIAG_PARMS` on the Router through
port 6 (if that is a Router) and on the first-hop Router, setting or clearing
bits 14:12 (ports 1 to 3); wait 100 µs; write `0xe` to `RR_PORT_RESET` on the
port-6 Router and then on the first-hop Router; wait 100 µs. IRIX later reads
the first-hop Router's `RR_DIAG_PARMS` bits 14:12 to decide which mode the
system is in, and skips the whole sequence if the mode already matches.
*Established* (IRIX 6.5.7 kernel and PROM source; the IRIX 6.5.30 disassembly
in the power-fail barrier note
shows the same register sequence).

**`RR_PORT_RESET` bit *p*, 1 to 6.** Write one to act. The register holds no
state: a written one starts a link reset of port *p* and nothing reads back
(the register table classes every field as a write side effect; a read is not
used by any consumer, so its value is unspecified). Several ports may be reset by one write. *Established* for the encoding
and the access class.

What a port link reset does:

- The port's link layer re-runs its reset handshake with the peer, including
  width negotiation. The public Spider paper says the peers negotiate at reset,
  using a narrow width, to the widest port width they have in common; both ends
  then run at that width. *Established* for negotiation at reset (Galles 1997).
  That a software-requested link reset re-runs the same negotiation is
  *inferred*: the firmware and kernel change only the force bits and then reset
  the ports, which would be pointless otherwise.
- The force-eight-bit bit for port *p* (`RR_DIAG_PARMS` bit 11+*p*) is sampled
  at that negotiation. If it is set, or the peer forces eight-bit on its end, the
  link comes up eight bits wide. Writing the force bit alone does not change the
  running link. *Inferred* from the set-then-reset order in both firmware and
  kernel and from the paper's negotiate-at-reset statement; no source states
  the timing directly.
- After the reset completes, the port's status bits in `RR_STATUS_REV_ID` read
  link-working set, reset-failed clear, and eight-bit-mode equal to the
  negotiated width (bit 27+3*p*). The peer's own width indication (a Router's
  bit 27+3*q* for its port *q*, or a Hub's network-interface status bit 30)
  reads the same width, because width is a property of the link. *Inferred*: a
  kernel test aid prints exactly these bits on both Routers and on a Hub as the
  check that a switch worked, which shows the expectation but not the timing.
- During the reset the link carries no traffic and link-working is clear.
  *Inferred* from link-working meaning "came out of reset and working". The
  kernel's timeline allows up to 1250 µs for a link reset in the worst case,
  when negotiation fails, and normally waits 100 µs before reading results.
  *Established* as the kernel's stated budget; real duration is *unknown*.
- If the peer does not answer, the port does not come out of reset: link-working
  clear, reset-failed set. *Inferred* from the field meanings.
- `RR_STATUS_ERROR` has no link-reset bit, so the Router itself latches no
  "link was reset" indication. The error counters, histograms, port parameters,
  diagnostic parameters and routing tables are preserved, as the reset notes above state. That `RR_DIAG_PARMS` survives is *established*
  as a software dependency: IRIX reads the force bits back after the reset to
  decide the current mode. Whether a reset bumps the retry, sequence or
  check-bit counts is *unknown*.
- When the peer is a Hub (a Star Router carries Hubs on some of ports 1, 2, 3 and 6),
  the Hub latches its port-error link-reset bit, bit 37 of its port error
  register. *Inferred*: the kernel makes every processor in the handler, on every node, clear
  that bit after the Router resets, and the Hub register is named for the event,
  not the requester. The Hub side is on the Hub network interface page (`devices/hub_ni`).
- In-flight traffic on the reset link: *unknown*. Both firmware and kernel
  quiesce the system first (every processor sits in the handler and the kernel
  forbids remote references until the link is back), so no software
  depends on the answer.

**Reset fences.** Whether the protection-configuration permits or per-port
reset masks apply to a *link* reset, as opposed to the warm reset they were
described for, is *unknown*. Software only link-resets ports whose fences are
open, so no software shows whether the fences apply to a link reset.

**What would settle the inferences:** the Router ASIC specification's
description of the reset handshake and status timing, or a vector read of
`RR_STATUS_REV_ID` on a real Origin 2000 before and after `RR_PORT_RESET` with a
force bit changed. Neither the specification nor such a capture is held.

### Errors the chip latches

Bits 27:24 of the status register are the administration block's own errors
(single-bit error, stuck, bad direction, tail error), write-one-to-clear. The
kernel prints them when dumping Router state and uses them to decide the chip has
an error state worth printing; nothing acts on them. The bad-direction bit is the
one an implementer will meet first: it is where a vector nybble or a table
direction that names no usable port ends up. Which values trigger it (a direction
of 0 in a data message, a direction above 6, a fenced or down port) is not stated
in the source read and stays open.

### Error counters and the clearing alias

Each port's status/error register and its clearing alias are one register at two
addresses. Software reads the plain address to inspect (discovery saves all six
per Router, the diagnostics compare before and after, the kernel's state dump
prints them) and reads the clearing alias to inspect-and-clear (the POD `rstat`
command and the kernel's periodic poll). The PROM's diagnostic path also writes
zero to the clearing alias, expecting it to clear the counters. The register
table specifies write-one-to-clear for the plain register and read-clear for the
alias. Preserve those separate address contracts. The diagnostic zero write
establishes established at the alias only. It does not establish that
arbitrary nonzero writes store values at either address, or that zero clears
the plain register.

### Histograms

Each port has its own 64-bit histogram register at address
`(p << 16) + 0x0010`, from `0x10010` for port 1 through `0x60010` for port 6.
Every vector access transfers the complete 64-bit register. Its four 16-bit
buckets are interpreted by the selector in that port's parameters:

| Selector | Bucket 0 | Bucket 1 | Bucket 2 | Bucket 3 |
| --- | --- | --- | --- | --- |
| 0, message age | Age 0 to 63 | Age 64 to 127 | Age 128 to 191 | Age 192 to 255 |
| 1, link utilisation | A received micropacket bypassed queued arbitration | A micropacket was received | A micropacket was sent | One tick of a 50 MHz timebase |
| 2, selected DAMQ virtual channel | No entries occupied | 1 to 7 entries occupied | 8 to 14 entries occupied | 15 entries occupied |

Prestor's thesis, printed page 81 (PDF page 82), supplies these definitions. A
bypass count requires a received micropacket to find its dynamically allocated
queue empty and no contention for the requested crossbar output. The thesis
does not say which event samples age or DAMQ occupancy, so those two modes have
defined bucket ranges but no cleared progression rule.

The kernel selects utilisation mode on every port at Router initialisation and
uses buckets 0 through 2 against bucket 3 to report bypass, receive, and send
utilisation. The PROM's midplane-speed measurement uses that same mode on the
local Router's port toward the booting Hub. The complete timing, clearing,
rescaling, mode-transition, reset, and migration contract follows under the
first-boot dependencies.

### First-boot behavioral dependencies

#### One-wire discovery

The public IP27 PROM manual, printed page 1-3 (PDF 17), places a Dallas NIC on
each Router board. It describes a unique 48-bit number plus nonvolatile inventory
memory. The public DS2505 specification, revision 071107, pages 4, 15, and 18,
describes the ROM layout, reset/presence sequence, and search protocol. These establish a compatible protocol, not that every Router board fits that
exact part number.


The inspected IRIX 6.5.7 discovery consumer verifies the complete ROM CRC and extracts the serial without selecting a particular family. Searching reads the ROM through reset and presence, the search command `0xf0` and 64 read-bit, read-complement, write-choice triplets, least significant bit first; the ROM holds a family byte, a 48-bit serial and a valid CRC-8. After a branch choice mismatches the ROM, a responder releases the line for the rest of the search until reset. A Router NIC read that fails leaves the PROM using the real-time clock value as a stand-in identifier.

The observed software programs divider fields using the configured Hub clock.
Its reset, write, and read pulse/sample arguments are recorded in the NIC
register section. The published Bridge ASIC specification, revision 4.0, printed page 31
(PDF 45), Table 24, defines the matching low twenty bits: the pulse is measured
in microseconds, and sampling follows release of the master pulse by the
programmed offset. Its original page was visually checked. The public Linux
`drivers/w1/masters/sgi_w1.c` consumer corroborates reset, read, and write-zero
timing pairs. Its write-one uses the read pair with recovery instead of the
inspected PROM's dedicated write-one pair.

A reset pulse releases after 520 microseconds and is sampled 65 microseconds later (the PROM's request). Reading those arguments as microseconds on a Router transfers the Bridge master's timing to a Router interface by inference; it is not a Router measurement, and other pairs, unequal phases and the general clock-to-duration mapping are unverified. The software calibration the PROM uses for the divider fields is:

| Configured Hub frequency | First phase | Second phase |
| --- | --- | --- |
| 97.5 MHz | 47 | 47 |
| 100 MHz | 49 | 49 |

These are observed software values; the Router's divider circuit and the physical duration of other settings are not specified by any source. The separate recovery delay occurs after polling completion in the PROM's router accessor.

#### Histogram clock

Prestor's thesis describes bucket 3 in utilisation mode as a 50 MHz full-link-speed counter: a histogram timebase, not the 100 MHz router core or the 390 MHz node-facing link named elsewhere in the thesis.

This rate is consistent with the inspected IRIX 6.5.7 PROM. The PROM selects
utilisation mode on the port facing the measuring Hub, writes zero to the
histogram, waits 100 microseconds using the Hub real-time clock, then compares
bucket 3 with elapsed processor Count ticks. Under the machine contract, a
250 MHz processor advances Count at 125 MHz. An ideal interval therefore gives
12,500 Count ticks and 5,000 histogram ticks. The PROM's integer expression,
`12500 * 1170 / 5000`, gives 2,925, inside its 390 MHz classification band,
strictly greater than 2,700 and strictly less than 3,125. A zero bucket or a
value outside the applicable band fails
the measurement. This arithmetic establishes compatibility; it is not a
measurement of another Router clock domain.
#### Histogram writes and the thesis' rescaling

The protected register table classifies the 64-bit histogram as readable with written one bits clearing the corresponding counter bits. The inspected IRIX 6.5.7 PROM consumers and the 6.5.5 and 6.5.7 kernel consumers instead write a 64-bit zero when they need a fresh interval, and each issues a separate zero write after changing the selector; none writes a nonzero value. Why zero clears, and whether an arbitrary mixed write behaves like the table's per-bit class, is unknown. The 2-bit mode selector and the 2-bit DAMQ virtual-channel selector are ordinary read-write fields. The SN0 register map has no separate histogram enable field.

The thesis states that overflow of any one bucket divides all four by two. It does not define integer order or rounding, and what event samples an age bucket or DAMQ occupancy is not stated (see the unknowns below). Whether the 50 MHz bucket advances while a link is down or administratively disabled is unknown.

### Scratch registers and the Router lock


Scratch register 0 is 64 bits of storage with a software convention layered on
it: bits 47:0 hold the Router's 48-bit NIC once some Hub has read it, bits 59:56
hold the local part of the Router's assigned identifier, and bit 60 is a "booted"
flag the global master sets when it programs the Router. Scratch register 1 is 16
bits and is the Router lock: a Hub takes the lock by exchanging `0xffff` into it
and treating a returned low 16 bits of zero as success (polling every 10 ms for up
to 3 s), and releases it by writing zero. The lock protects the slow NIC read
during discovery and the identifier and fence writes later.

### The one-wire identity register

See the NIC register's fields above. The Router's NIC is read through it during
discovery by the first Hub to reach the Router (which caches the 48-bit value in
scratch register 0 so every other Hub can skip the read), and the NIC's
manufacturing pages are read through it after configuration by one Hub per Router
for the inventory. A failed NIC read leaves the PROM using the real-time clock
value as a stand-in identifier; the identifier is then not the NIC.

### Reset fences: protection configuration and the per-port reset masks

The Router's place in the module power domain, and what other modules' Routers see when one
module loses power, are in SN0 power and reset domains.

Two registers implement a fence, and the PROM programs them together under the
Router lock:

- The protection configuration's bits 5:0 are the chip-level permits: bit *p*-1
  clear means a reset arriving on port *p* does not reset this chip.
- Each port *n*'s reset mask has bits 5:0, bit *p*-1 for port *p*, and controls the
  propagation of a reset between port *p* and port *n*.

What the PROM writes (the PROM's router and partition code): for a Router in the booting
partition it computes the set F of fenced ports (ports with no connection, ports
whose peer is in another partition, and ports toward a MetaRouter that does not
need to pass resets through), clears the permit bits of F in the protection
configuration and clears the bits of F in every port's reset mask, then sets the
permit bits and every mask's bits for the ports not in F. For a MetaRouter
attached to the partition it clears all six permits (a MetaRouter is never reset
by a partition), and for each of its ports toward the partition sets that port's
mask to exactly the partition's port set. The kernel, after each Router comes up,
clears the permit bit of every port that is down and clears every down port's bit
in every up port's mask, describing the effect as turning off resets from ports
that are down. The POD partitioning command does the same as the PROM for a
port list.

The direction of the per-port mask is not fixed by the code read, because every
programming of it is symmetric: either port *n*'s mask bit *p* means "a reset
arriving on *p* is forwarded out *n*" or it means "a reset arriving on *n* is
forwarded out *p*". The naming pattern (the register's fields carry the same
per-port "reset permitted" names as the chip-level permits) and the kernel's
"resets from ports that are down" description both favour the first reading, and
it is the working reading here, with the alternative named. A
real-machine partition reset is what would settle it.

The PROM manual's `FencePorts` variable is the list the PROM derives F from at a
partition boundary.

### Routing-table entry encoding and lookup

This is the fact that closes the gap ledger's largest item, and it is not what a
reader of the paper would guess: **a table direction is a turn count relative to
the port the message enters on, not an absolute exit port.** The PROM computes
every entry as (exit port − entry port) modulo 6, a value 0 to 5, and the chip
resolves a direction *d* received on port *e* to the exit port *e*+*d*, wrapping
from 6 back to 1 (the PROM's discovery and network code, and the kernel header's turn and distance
helpers, which are the only arithmetic the PROM ever applies to a direction). A
Hub's own table entry (the Hub network interface page: a 4-bit direction per entry) is
the same quantity computed at the Router the Hub is attached to.

The lookup, hop by hop, as the PROM's table construction implies it:

1. A message enters Router R on port *e* carrying direction *d* in its header. R
   exits it on port *x* = *e*+*d* (mod 6, in 1..6).
2. While doing so, R looks up the direction the *next* chip will use: it selects
   the local table if the destination's meta bits (node number bits 8:4) equal
   R's meta identifier or R's force-local bit is set, else the meta table; indexes
   it by the destination's local bits (node number bits 3:0) or meta bits
   respectively; and takes the 4-bit field for exit port *x* from the entry. That
   field is the turn count at the next chip relative to the port the link enters
   it on, and it replaces *d* in the outgoing header. The meta-identifier-valid bit (protection configuration bit 11) is not part of this test in this reading; what it does when clear is unknown (see below).
3. A Hub, being the endpoint, is where a route ends; a Hub's own table gives the
   direction for the first Router.

Firmware initializes router entries to `0xffffff`, constructs fields only where a subsequent router needs a direction, and distributes the remaining fields unchanged. A one-router path can therefore terminate successfully with the selected router entry still `0xffffff`. This follows from the complete table construction and the public one-hop-ahead routing description (inferred); it is not a statement about silicon error latches for malformed packets. A turn of 0 resolves to the ingress port itself. The chip's response to a consumed direction of 6 to 15, or to unprogrammed reset contents, is unknown.

A selected, working link to a Hub ends a valid route only when that Hub's programmed node number matches the destination; the terminal next-turn field (`0xf` or `0xffffff`) is not consumed by anything. If the selected link leads to another Router, its field is consumed there and has to be a turn in 0 to 5 (inferred, from the table construction). One PROM routine that clears a Router's tables writes an 18-bit all-ones pattern instead of a 24-bit one, and the PROM's simulation-era self-tests pack directions in 3-bit fields; neither is on the boot path (the clearing routine has no caller), and the register table, the kernel header's 4-bit spacing and the boot path's nybble arithmetic all agree on 4-bit fields. What the meta-identifier-valid bit does when clear is not stated; the PROM sets it whenever it sets a meta identifier.

Which port indexes a table field (settled): the field for exit port *x* of the Router doing the lookup, as the sheet above says. Both the PROM's table construction in the 6.5.7 discovery source and the IP27 PROM 6.156 code (`0x1fc1e6ac` to `0x1fc1e75c`) store a Router's entry in field *x* − 1, where *x* is the port that Router sends the message out of, and compute the value from the port the link enters the next chip on and that chip's exit port (established: IRIX source and firmware; the register description names the six fields `P1_NEXT_PORT` to `P6_NEXT_PORT`, which fits). A field index of the next chip's entry port would give the same fields only on links whose two ends use the same port number, which is why a replay of the PROM over such topologies cannot tell the two readings apart; the replay now forwards by the exit port. Unknown: silicon behaviour independent of what firmware writes; a router register document or a captured table on a link joining unequal port numbers would settle it.

### Global and diagnostic parameters, as software uses them

- The PROM's table distribution rewrites the age wrap to `0x20` on every Router
  (or, on a system with more than 64 Hubs, age wrap `0xfe`, tail-timeout wrap
  `0xafe`, and bypass disabled). The kernel then sets age wrap `0x20`, tail
  timeout wrap `0xafe`, and enables bypass unless a MetaRouter is present or a
  tunable disables it; the kernel's comment claims the PROM boots with bypass
  disabled, which the 6.5.7 PROM does only on the large-system path. Reset
  value, PROM value, and kernel value therefore differ for the age wrap
  (`0x0a`, `0x20`, `0x20`) and the tail-timeout wrap (`0xffe`, unchanged, `0xafe`).
- The diagnostic parameters' send-data-error bits are toggled by the PROM's
  heavy-mode and manufacturing-mode diagnostics to inject one LLP error and check
  that the peer's check-bit or sequence-number count grows; the normal-mode boot
  does not touch them. The force-eight-bit bits 17:12 and the port resets are
  used together by the PROM's power-fail workaround on partitioned systems
  (below) and by IRIX at boot and power-off, as
  [port link reset and forced eight-bit mode](#port-link-reset-and-forced-eight-bit-mode)
  describes. The kernel's link-kill debugging aid sets a port-disable bit.

### What the Router reports toward a Hub, and how

The inspected software observes Router state through vector responses and LEDs.
No interrupt or unsolicited-message mechanism is established by the sources read.
The documented register access uses vectors rather than a memory-mapped window.
The PROM manual's
FRU analyser and the kernel's error dumps read the status register and the six
status/error registers by vector operations, and the yellow LEDs are written by
software into status-register bits 21:16 (the PROM lights the LED of a port
whose link diagnostic failed; the kernel blinks them as a heartbeat and to mark
errors). The green LEDs follow the link-working bits in hardware.

## Programming sequence as the PROM performs it

The stock IP27 PROM (6.5.7 source) touches a Router only through vector
operations launched from a Hub. Every operation is issued with write identifier 0
and access identifiers 456 (read), 123 (write), or 789 (exchange); the PROM polls
the Hub's vector status 128 times per attempt (back-to-back register reads for a
read or exchange, with a 1000-iteration instruction delay between polls for a
write), retries a timed-out attempt 8 times (4 for an exchange), and treats an
address-error, command-error, or protection-error response, or a response whose
identifiers or address do not match, as an immediate failure without retry. A
response of a type other than the one requested, other than those three, is a
"reply mismatch" failure. What follows is the order of Router accesses on the
boot path, per Hub, in normal diagnostic mode.

**Before discovery.** The local master initialises its Hub's NI and, only if the
system is partitioned (a partition identifier of 1 to 63 in the system
controller's NVRAM), runs the power-fail link-mode workaround: read address 0 at
vector 0; if a Router answered, read address 0 through its port 6, and if that is
a Router too, read-modify-write its diagnostic parameters to set (or clear) the
force-eight-bit bits of ports 1, 2, and 3, reading the register back afterwards;
do the same on the first Router; pause briefly; then write the port-reset
register of each with bits 3:1 set. Then the local link diagnostic (skipped only in
no-diagnostics mode): 32 vector reads of address 0 at vector 0, failing if any
read fails or the Hub's own check-bit count exceeds 5.

**Discovery** (the PROM's discovery code, run by every local master concurrently, and re-run
whenever a peer Hub reports a different object count or stops answering, within
a 120 s budget, plus up to three further runs when a Hub appears late):

1. Wait up to 1 s for the local Hub's link-up bit. If it never sets, print that
   the CrayLink is down, report one Hub and zero Routers, and skip everything
   below. This is the path the peerless Origin 200 takes.
2. Vector 0: read address 0. On failure read it again; if that fails too, mark
   the Hub's port bad, print that discovery met a bad link, and continue with one
   object. (The return code of this first probe is discarded by the caller, so a
   Router that never answers costs the two reads plus their retries and the boot
   goes on as a single node.) Decode bits 3:0: 0 is a Hub (the Null Router
   configuration; the Hub side is `devices/hub_ni`), 1 is a
   Router; anything else prints an unknown-chip message and is ignored.
3. For a Router at path P, in this order:
   1. Refuse if P is already fifteen hops.
   2. Read scratch register 0. If bits 47:0 are nonzero, that is the NIC. Else
      lock the Router (exchange `0xffff` into scratch 1 until the returned value's
      low 16 bits are zero; 10 ms poll, 3 s limit), read scratch 0 again, and if
      still no NIC read the NIC through the one-wire register (a presence pulse,
      the search command, and 64 bit-triplets, each bit one write and a poll of
      the done bit; the PROM's own note puts the whole read at 0.235 s when
      running from cached memory), write it into scratch 0 bits 47:0, and unlock
      by writing 0 to scratch 1.
   3. From the status value read in step 2: input port from bits 48:46, revision
      from bits 7:4, MetaRouter flag and slot from bits 11:8.
   4. Read all six status/error registers (plain addresses) and save them.
   5. Link diagnostic: read address 0 again and take the input port; read that
      port's status/error register; read the error count on the source side (the
      Hub's port-error register, or the source Router's status/error register for
      the port the path left by); issue 64 reads of scratch register 0; re-read
      the input port's status/error register and the source side's; fail the link
      if either check-bit count grew by more than 5. On failure, print, and
      read-modify-write the status register of the Router under test (and of the
      source Router, if the source was a Router) to light the LED of the failing
      port.
   6. Read the protection configuration. If scratch 0 bit 60 is set, the Router
      belongs to a running partition: take its meta identifier from protection
      configuration bits 10:6 and its local identifier from scratch 0 bits 59:56.
   7. For each port 1 to 6: link-working set means up; up with the protection
      configuration's permit bit for that port clear means fenced.
   8. Queue the Router. When it is dequeued, probe each up port in turn with the
      path extended by that port (step 2 onward at the new path).

   A Star Router module appears to the PROM as one Router with Hubs on some of
   ports 1, 2, 3, and 6 as well as 4 and 5; the carrier itself has no registers.
   A Null Router module appears as a Hub at vector 0 and no Router at all.

4. After each run, consistency: read every other Hub's scratch registers (Hub
   side) and re-run discovery if any peer counts a different number of objects
   or became unreachable.

**Midplane speed** (the PROM's router code, local master, only when the Hub is at 90, 97, or
100 MHz and the processor at neither 180 nor 195 MHz): on the local Router's port
toward this Hub, read the port parameters, write them back with histogram-select
1 (and maximum burst 4 for a 90 MHz Hub), write the histogram to zero, wait 100
µs, read the histogram, require bucket 3 nonzero and the ratio described in the
histogram section, and possibly write the port parameters again with maximum
burst `0x3f0`. A ratio outside the bands halts the boot at LED code `0xb5`.

**Numbering and routing** (global master only; nothing here touches a Router):
global arbitration through Hub scratch registers, node-number and Router
meta-identifier assignment over the discovered graph, route calculation
(shortest paths, one turn count per hop), and the translation of each route into
Hub and Router table entries as the routing-table section describes.

**Table distribution** (`main.c`, global master, for each Router in discovery
order after its own Hub's tables):

1. Read the global parameters; set age wrap `0x20` (or the large-system triple);
   write them back.
2. Lock the Router (scratch 1 exchange). Read scratch 0, set bits 59:56 to the
   local part of the Router's identifier and set bit 60, write it back. Unlock.
3. Read the protection configuration; set force-local (bit 12) if the route
   calculation marked this Router, set meta-identifier-valid (bit 11), set the
   meta identifier (bits 10:6); write it back.
4. Write all 16 local-table entries, then all 32 meta-table entries, each as a
   24-bit value with `0xf` in every unrouted field.

Then the node numbers are distributed to the Hubs (Hub side) and every node
switches to its new number. The manual's LED codes `0xad` (route calculation
failed) and `0xae` (route distribution failed) mark a failure of these steps;
either halts the boot at a flashing LED code until Ctrl-C.

**Fences** (the PROM's partition code, global master, only on a validly partitioned system):
for each ordinary Router in the booting partition, lock, then read-modify-write
the protection configuration and all six reset masks as the fence section
describes, unlock; then for each MetaRouter attached to the partition, the
MetaRouter programming from the same section.

**Inventory:** one Hub per Router (the Hub with the highest node number among
those attached to it) reads the Router's NIC manufacturing pages through the
one-wire register and stores the text in KLCONFIG; MetaRouters and Routers with
no Hub are read by the partition master. What the PROM writes into KLCONFIG for a
Router is the machine contract's business and is not recorded here.

**After configuration:** the midplane-speed follow-up adjusts the maximum burst
of a Router port toward a headless 90 MHz Hub, and the POD commands (`vr`, `vw`,
`vx`, `rtab`, `rstat`, `rnic`, `rbist`, `chklink`, and the partition command that
programs fences) are available from the command monitor. `rstat` reads the
status register, then for each port the clearing alias and the histogram, and
writes the histogram to zero. `rtab` reads the 16 local then 32 meta entries.

**What IRIX does afterwards** (6.5.7 kernel, per Router, at boot): read the
status register and global parameters; set age wrap `0x20`, tail-timeout wrap
`0xafe`, and bypass on or off as described; write them; for each up port
read-modify-write the port parameters to histogram-select 1, write the histogram
to zero, and read the clearing alias; program fences from the up-port set; read
the NIC through the one-wire register; then every 2 seconds read each port's
histogram and clearing alias and write the LEDs through the status register.

## How the PROM treats an unanswered vector operation

The stock PROM guards every vector operation on the boot path behind the local
Hub's link-up bit and never launches one on a down link. Where it does launch, it
tolerates both outcomes for an unanswerable
operation: an error-type response fails the operation at once, and no response
fails it after the poll-and-retry budget (8 attempts of 128 polls for a read),
after which discovery marks the link bad and continues. The types the PROM
accepts as success are the request's own type (0 for a read, 1 for a write, 3
for an exchange) with matching identifiers and address; it recognises 4, 5, and
6 as address, command, and protection errors; and it treats 2 and 7 as a reply
mismatch. Nothing in the PROM distinguishes "timeout" from "error response"
beyond the message it prints and the time it spends.

## Link boundary

LLP detects transmission errors with a CCITT CRC and recovers by retransmitting
through a sliding window. It supports 8-bit and 16-bit links. The
source-synchronous driver and receiver convert between the Router's 64-bit,
100 MHz core side and the example manual's 16-bit, 400 MHz link side.

The Router decides message direction and output-port scheduling. It does not
own coherence state, service memory, translate PCI DMA, or deliver processor
interrupts. Those jobs remain with the Hub interfaces and I/O endpoints.

Link errors are counted per port; after repeated retry failures the
administration module shuts the port down until software examines the error
state and resets the link (the errors-and-fences row). The Router-board LEDs show
per-port connection state from the chip's point of view (the LED row).

## Board identity record

The Router board's own one-wire part holds the same fixed-offset board record
the Bridge board record layout (`devices/bridge`) specifies,
and IRIX lists it at `/hw/module/M/slot/rN/router`. Every `030-0841-003` record in
the retained public captures reads `ROUTER_IR1`, part `030-0841-003`, revisions B,
C or D, with `Group ff Capability ffffffff Variety ff` (the Origin 2400 rack capture
posted 2007-11-08; also
the Origin 2400 rack capture posted 2016-11-20 and
the Onyx2 rack capture posted 2007-12-03). Those are IP31 machines.
SGI's parts catalogue HMM-408-B, page 29, lists `030-0841-002` as the standard Router board and
`030-0841-003` as the later board specified for IP31, as
the fitted-board identity record records.

| Field | Value | Grade |
|---|---|---|
| Name | `ROUTER-IR1` | established for `030-0841-002` by Tyson's `hinv -m` (below), which prints the hyphen; the later `030-0841-003` boards print `ROUTER_IR1` |
| Part | `030-0841-002` | established as a Router board by HMM-408-B; its use with IP27 is inferred (see [Boards](README.md#boards)) |
| Revision | `G` | one capture: Tyson's `hinv -m` of an IP31 Origin 2000 still fitted with two `030-0841-002` Routers at revision G (comp.sys.sgi.hardware, 4 December 2001, `<9uhh6o$j75@dispatch.concentric.net>`, in the project's Usenet mirror) |
| Group, capability, variety | `0xff` ×6 | established for 030-0841-003 (three captures, see [Boards](README.md#boards)); inferred for 030-0841-002, where no held capture shows these bytes |

## What stays open

- The source encoding in a mapped router vector reply. The Hub's source field is 60:51 in the Linux header and 61:51 in the IRIX table; none of the three kernel vector routines examines it, so neither width is settled by code read so far ([hub_ni](../hub_ni/README.md#open-conflicts-inside-the-public-header)); a Hub ASIC document or a captured reply with a nonzero source would settle it.
- What the chip answers to a vector access at an unmapped address. A router register document, or a vector read of an unmapped offset on a real router followed by a read of the vector status, would settle it.
- Which conditions set the local bad-direction bit, and what happens to a message whose lookup yields an unrouted (`0xf`) or unprogrammed direction, a direction of 0, or a direction above 5. Injecting a vector route whose nybble is 0 or above 6 on a real router and reading the status register's error bits afterwards would settle it, or a router register document.
- The direction of the per-port reset mask (two symmetric readings; the fence section records the working one).
- What the meta-identifier-valid bit does when clear.
- The event that samples a message into an age-histogram bucket and the event or clock that samples DAMQ occupancy. The bucket ranges themselves are established.
- Whether the exchange operation is conditional on the register holding zero (the PROM's description) or unconditional; every use works either way.
- Hardware histogram clearing when the table's written-one-bit classification and software zero writes disagree.
- The effect of absolute histogram mode; the hardware effects of selector or DAMQ virtual-channel transitions; the exact rescaling order, rounding and simultaneous-event behavior.
- When a force-eight-bit bit takes effect (next link reset, as inferred, or immediately), how long a port link reset takes, whether link resets obey the reset fences, whether they change any error count, and what happens to traffic in flight on the reset link.
- Silicon retention and timing for link, administration-block, warm and self-test completion resets.
- Revision-specific self-test logic signatures and array results. The PROM-visible scan sequence and completed status are defined, but do not prove silicon self-test coverage.
- Which external router peers and optional I/O placements apply to a specific four-node Origin 2000 module installation. Internal router ports and installed Hub and BaseIO widgets are fixed; external cables and optional I/O need an explicit installation selection (SGI 108-0175-001 describes installation choices, not one complete installed system). Public schematics or a firmware inventory tied to the exact enclosure and board revisions would settle it.

- Whether the 50 MHz histogram timebase advances while a link is down or administratively disabled, and what histogram selector 3 does (it is unassigned; the kernel header defines only 0 to 2).

The Origin 300 and Origin 3000 installation questions that were listed here are on [router_sn1](../router_sn1/README.md) and [router_origin3000_rbrick](../router_origin3000_rbrick/README.md).
