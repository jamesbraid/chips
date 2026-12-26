# What the SAL 5.04 PROM needs from a NUMAlink neighbour

The SHub 1 PROM (`shub1snprom.bin`, SAL 5.04, snprom 10.54, sha256 `51ccf9ad830b85ee6c88d6d73d2512322a86454e63db51c57454679283a34617`)
finds other nodes and routers by sending vector requests out of the node's two network ports. This page is the contract a
stand-in must keep so the PROM goes on: what a second SHub 1 node reached over a linked port (case S1) and an NUMAlink 4
router reached over a linked port (case S2) have to answer, what to record, and what an unexpected access means. The
mechanisms are read in [boot-sequence.md](boot-sequence.md#numalink-discovery-with-a-linked-port-the-neighbour-crawl-sal-504),
[the vector request](../../../devices/router_nl4/node-access.md#shub-1-sal-504-the-vector-request-as-the-image-sends-it) and
[router access](../../../devices/router_nl4/global-config.md#router-access-from-a-shub-1-node-sal-504); this page only
collects them by register.

**Order of a multi-node boot in one list** (SHub 1, SAL 5.04; established, each step read in the image; the execution-order table with the bit-by-bit detail is [in the boot sequence page](boot-sequence.md#when-each-node-publishes-bits-5455-and-22-execution-order)):

1. `main`: first publication of the node's advertisement word (`0xffa46530`), after the DIMM probe.
2. `main_two`, progress 28: the neighbour crawl (`0xffa47290`; per neighbour the step `0xffa45780`, link check `0xffa46a50`, claim test `0xffa5d2a0`, vector read `0xffa0bd20` and write `0xffa0c560`).
3. Count publication and the wait for peers (`0xffa47870`), which sets bit 22.
4. The two master elections (global `0xffa445b0`, partition `0xffa44660`), `0xffa44ba0`, then the first global barrier (`0xffa1b14c`).
5. Progress 29: node numbering (`0xffa4d390`), route calculation (`0xffa5a670`), table distribution (`0xffa5b5d0`), the second barrier (`0xffa1b1ac`) and the node-number install (`0xffacd2b0`).
6. `main_three`: bit 40 ("node number final") set, then the later barriers.

Router and TIO behaviour at step 2 is under S2 and the TIO class slots below.

Method: Ghidra (the whole-image decompile with this repository's IA-64 processor) for every function, an
`ia64-linux-gnu-objdump` listing for the branch tests and constants. Nothing was run, no hardware was read.

Amended on 2026-11-21 after an emulator run of the stock PROM against a stub built from this page (the rows below that
say so came from it). An emulator run shows what the PROM did against that stub, not what hardware does: where a
row says "seen in an emulator run" the fact is graded *inferred* unless the sentence also names the code path read in the
image. The amendments (S1 rows 2 and 10, S2 rows 4, 6 and 9, the two sections after the S2 table and the interrupt-scrub
row) were checked against the image on 2026-11-21 (open items are listed at the end of this page).

**Grades.** *established*: read in the image (established: the PROM does this or requires this value; it says
nothing about what the hardware does). *inferred*: reasoned, with the reasoning. *unknown*. **Stand-in choice** marks a
value the image does not constrain and the stand-in has to pick; it is inferred of the hardware, not a reading.
A reset value is established only when the PROM depends on it; none of the neighbour's registers has one that was read
from hardware.

## Address checks

Every address the request named, read in the image (the SHub 2 column is for the comparison the request asked for).

| Claimed | Verdict |
|---|---|
| `0x1_101d_0080` is a firmware mailbox word | confirmed: it is `SH_SCRATCH1`; the word is built by `0xffa46530`, bit table in boot-sequence |
| `0x1_5000_0010 + (port << 13)` bit 0 | confirmed: `LLP_RESET_EN.OK`, read by `0xffa5e0b0` only when the neighbour's word has bit 40 set |
| crawl at `0xffa47290` | confirmed (`0xff44fd70` in SHub 2) |
| step `0xffa45780` | confirmed: the per-neighbour step; reads chip word via `0xffa46a50` ("intcon_chklink") |
| `0xffa469f0` | confirmed: reads the neighbour's `0x1_5003_1580` through the vector read |
| `0xffa5b5d0` as a vector-request routine | **wrong: it is "intcon_distribute_numbers" ("Distributing routing tables")**; the vector routines are `0xffa0bd20` (read) and `0xffa0c560` (write) |
| route calculation `0xff4663d0` (SHub 2) | SHub 1 counterpart `0xffa5a670` ("Calculating routes"; 3936 against 3920 bytes) |
| SHub 2 read `0xff419e80` and "write neighbour" | write is `0xff41ad30`; SHub 1 counterparts `0xffa0bd20`, `0xffa0c560`; the SHub 2 pair has no error-summary poll |
| router parts `0x239` / `0x4422` "inferred from SHub 2 only" | closed for 5.04: the four method tables are read: `0x4363` SHub, `0x3017` NL3 router, `0x239` NL4 router, `0x4422` TIO |
| the node-bring-up page's "(hops - 1) * 2" in the request word | wrong: it is `(first route nibble - 1) * 2` |

## What the local node must give the PROM first

For either case the node the PROM runs on (A) needs, besides everything its single-node bring-up already needs:

| Register (A, SHub 1 offsets) | Answer | Grade |
|---|---|---|
| `VEC_PARMS` `0x1_1006_6080` | bit 63 (`BUSY`) reads 0 whenever idle; a write with bit 62 set starts a request: `PIO_ID` 45:35, `ADDRESS` 34:3, `NI_PORT` bit 1, `TYPE` bit 0 | established |
| `VEC_DATA` `0x1_1006_6000`, `VEC_ROUTE` `0x1_1006_6100` | storage; log each request with route, address, data | established |
| `VEC_STATUS` `0x1_1007_4100` | a write of 0 clears it and bit 63 must then read 0; within 100 us of the start (the first poll; the PROM polls up to 1024 times at 100 us) it reads: bit 63 set, bit 62 0, `TYPE` 0 for a read or 1 for a write, `PIO_ID` the request's (`0x1c8` read, `0x7b` write), bits 34:3 the request's address, bits 59:46 any | established |
| `VEC_RDDATA` `0x1_1007_4000` | the PROM stores `0xdeadbeefdeadbeef` first (a read of it before the reply is stale), then reads the answer here | established |
| `LB_ERROR_SUMMARY` `0x1_1005_0580`, `LB_ERROR_DETAIL_1` `0x1_1005_0200` | read 0 (bit 16 clear; low byte not `0xe9` or `0xea`); the alias, mask and detail writes are accepted | established |
| `NI_PORT` routing | the first route nibble (1 = NI0, 2 = NI1) minus one picks the port; the remaining nibbles go to `VEC_ROUTE` shifted down one nibble, or `0xf00000000` when none remain | established |
| `LLP_STAT` `0x1_5000_0000 + p * 0x2000` | low nibble 9 on the linked port p; any other value on the other port | established (the nibble); the other bits unknown |
| `LLP_ERR` `0x1_5000_0048 + p * 0x2000` | bit 27 clear (the PROM writes it back clear and re-reads if set; set again means "down, no message"); bytes 0 and 1 constant. The node set-up also writes 0 to it on both ports (S1 row 2): accept the write and keep bit 27 clear after it; ignoring it was enough in an emulator run | established (reads and the write); the effect of the write on the counters is not read |
| `0x1_5000_1040 + p * 0x2000 + 16 * i`, i = 0 to 3 | bits 22:16 non-zero (value `0x10000`: **stand-in choice**; the PROM tries 128 times per register, then fails the port; skipped when CPU ID register 2 is `0xaeeeeeee8badbeef`) | established |
| `LLP_RESET_EN` `0x1_5000_0010 + p * 0x2000`, `LLP_CONFIG` `+0x20`, `LLP_CHAN_MODE` `+0x18`, `LLP_TEST_CTL` `+0x28`, `LLP_RESET` `+0x08`, the flow registers `0x1_5003_03a0` to `0x1_5003_0400` | storage; `LLP_RESET_EN` resets to 1 (inferred from the header's init macro) | established (the accesses) |

**Why node set-up writes 0 to `LLP_ERR` on both ports.** The write is two entries of the PROM's network error-clear list (offsets `0x1_5000_0048` and `0x1_5000_2048`, value 0), which sits with the aliases and first-error words of the network block. The register holds the link's error history, not control state. The public SGI-written Linux SN2 header (`include/asm-ia64/sn/sn2/shub_mmr.h`, as in kernels before 2.6.10; the 5.3 header no longer carries the NI registers) gives `SH_NI0_LLP_ERR` with mask `0x001f_ffff_ffff_ffff` and reset 0, and these fields: bits 7:0 sequence-number errors received, 15:8 check-byte errors received, 23:16 retries, bit 24 retry timeout, bit 25 link reset received, bit 26 a micropacket squashed, bit 27 `POWER_NOT_OK` (a trapped loss of power-OK), 51:28 wire-test error count, bit 52 its overflow. A write of 0 therefore starts every counter and every trapped bit from nothing: the link has been through reset and training before the PROM runs, and the counters and bit 27 that this leaves behind would otherwise be read as faults. Two later steps depend on a clean start: the probe `0xffa5cf40` tests bit 27 (and itself writes it back clear), and the link-quality check fails the step when the byte-0 or byte-1 counter grows by more than 50 between two reads, so it needs a baseline. established for the fields (header) and for the write (list contents); that the clear exists for those two readers is inferred, because no source states the PROM author's reason, and that a write of 0 clears the counters (rather than being ignored) is inferred from the PROM's own write-back-clear of bit 27.

A's other port must read as "down" (nibble not 9): the PROM then prints "shub_port_status: vector ... failed" for it,
which is expected, and during distribution retries a link reset on it for up to about 700 us.

## S1: a stand-in second SHub 1 node, one linked port

A is node 0 with its port `p` (0 = NI0, 1 = NI1) wired to the stand-in's port `q`. The route to the stand-in is the single
nibble `p + 1`. Rules: every register not listed is plain 64-bit storage (reads return the last write, 0 before) and the
first touch of each is logged; every request is logged with route, address and, for a write, data. Offsets are the
stand-in's own node-relative offsets (the request's `ADDRESS` carries bit 32, so the `0x1_` bias is part of it).

**Expected sequence (established, in order):** chip word reads; the link-quality re-reads; claim (read, two writes, port reads on both of the stand-in's ports, a write); the `SCRATCH2` read; the insert (no further access); "Discovery
results"; route calculation (no access); distribution writes; `SH_SHUB_ID` read-modify-write; nothing more was read for
the PROM's stages after "Distributing routing tables". With the stand-in claimed, the wait loop skips it and no barrier or election includes it (established, see
[the barrier section](#barriers-master-election-and-the-stages-after-distribution-with-a-second-node)); the stages after
distribution that do touch it are in the same section.

| # | Stand-in register | Accessed by | Answer | Log | An unexpected access means |
|---|---|---|---|---|---|
| 1 | chip word `0x1_0000_0000`, read | `0xffa46a50`: first, then 1, 2 or 4 more (debug-word bits 1:0 = 0, 2, 3; the value 1 skips them), retried once on error | bits 27:12 `0x4363` (established: the only value that selects the SHub method table); bits 31:28 the same revision A's own word has (stand-in choice); bits 42:32 the stand-in's NASID (read only if its `SCRATCH1` bit 40 is set; 0 until the PROM writes `SH_SHUB_ID`, stand-in choice); **bit 56 = q** (established as the field read; that it is the port is inferred); everything else 0 | every read; count | a read with a route of two or more nibbles is **expected** once the claim has published port q (row 7): the crawl steps out of the stand-in's port q, the request goes back to A and A answers it as its own chip word ([loop-back](#accesses-the-stand-in-sees-after-distribution)) |
| 2 | `LLP_ERR` `0x1_5000_0048 + k * 0x2000`, read (k = q for the link-quality check; both ports for the claim, which reads it first on each); **written 0 on both ports by the node set-up** | link-quality check; claim; the error-clear list (below) | reads: bit 27 clear; bytes 0 and 1 constant (0): the PROM fails the step if a counter grows by more than 50 between its reads. The write: accept it (plain storage or ignore it, and keep bit 27 clear) | each read and write, with the caller's `b0` | a write of 0 whose caller is the list writer (return address `0xffae4050`) is expected, not a sign of a set bit 27: slot 84 (the local node) and slot 85 (the remote node set-up, so also the stand-in through its global window) write the 70-entry error-clear list at `0xffbd8e18` through `0xffae3f50`, whose `NI0_LLP_ERR` and `NI1_LLP_ERR` entries are 0 at `0x1_5000_0048` and `0x1_5000_2048` ([prom-reset.md](../../../devices/shub/prom-reset.md#the-xn-compare-words-the-prom-zeroes-in-the-chip-object-method-at-0xffa236f0)); slot 85 calls the writer at `0xffa2389c` (this list) and `0xffa238bc` (the 24-entry list at `0xffbd93e0`), established in the listing. Only a write from the probe `0xffa5cf40` is the clear of a set bit 27 (a read returned it set) |
| 3 | `LLP_STAT` `0x1_5000_0000 + k * 0x2000`, k = 0, 1, read | claim (`shub_port_status` against the stand-in) | port q: low nibble 9; the other port: not 9 | each read | the other port read as 9 would set both mask bits |
| 4 | `0x1_5000_1040 + q * 0x2000 + 16 * i`, i = 0 to 3, read | same | bits 22:16 non-zero | each read | more than 128 reads of one register: the value is wrong |
| 5 | `SCRATCH1` `0x1_101d_0080`, read | claim; the wait loop only for an entry that was not claimed | **0** on the first read (established: 0, or any word with bit 41 or bit 39 set and bits 55:54 clear, lets the claim go on; non-zero otherwise stalls the claim 300 s and then forces bit 41; bits 55:54 non-zero makes the PROM skip the claim entirely, which is the "already prepared" model, not S1) | each read | a read that returns bits 55:54 set before any write: the claim was skipped and the stand-in is not programmed |
| 6 | `0x1_5003_1550`, `0x1_5003_1540`, write | claim | accept; expected data 0 | each write | none |
| 7 | `SCRATCH1`, write | claim | accept; expected value `0x0040008000000000` for q = 0 or `0x0080008000000000` for q = 1 (bit 39, plus bit `54 + q`: only port q is up) | the write | a value with bit 41 only: the claim timed out |
| 8 | `SCRATCH2` `0x1_101d_0100`, read | `0xffa8d120`, from `shub_discover` | low byte `0x6c`; bits 34:26 rack, 25:20 bay, 18:16 slab, 15:8 partition; **must differ from A's in the geoid key** (A's is `0x0410006c` for rack 1 bay 1 slab 0). For the second node of one brick use A's rack, bay and partition with slab 1: `0x0411006c` (the shape the brick's L1 writes; [A second node that runs its own PROM](#a-second-node-that-runs-its-own-prom-the-two-node-brick)). `0x0420006c` (bay 2) also passes and is a stand-in choice | the read | a read failure prints "shub_discover: sysctl_get_pushed_data failed", and a stand-in that returns A's value is dropped as the same chip |
| 9 | `0x1_5003_1580`, read | only the wait loop and the barrier, neither of which includes a claimed stand-in | storage | each read | a read means the stand-in was waited for: its flags lack `0x10000` |
| 10 | NI tables: local `0x1_5002_2000 + k * 0x1000 + 8 * i` (i < 128), global `+0x400` (16), override `+0x480`; memory `0x1_5002_4000`, `+0x400`, `+0x480`; I/O `0x1_5002_0000`, `+0x400`, `+0x480`; processor `0x1_5002_1000`, `+0x400`, `+0x480`; k = 0, 1 | `0xffa5e880` (distribution), vector writes; read-back first when the entry's NASID is final | accept; read back what was written | every write: address, value | writes to NI tables with a valid bit (63) in an entry other than 0 and A's and the stand-in's own: a route to a third node |
| 11 | `0x1_5003_03a0 + k * 0x200` (read-modify-write, OR `0x100`, or `0x101` when the port record's bit 5 is set), `0x1_5003_0400 + k * 0x200` (`(v & ~0xff00) | 0xc000` only when A has no router), flow registers `0x1_5003_03c0`, `03d0`, `03e0`, `03f0` (read-modify-write, mask clears) | distribution; `0xffa5d850` | storage with read-back | each access | none |
| 12 | `LLP_CONFIG` `0x1_5000_0020 + k * 0x2000` (bits 9:0 set to 400), `LLP_CHAN_MODE` `+0x18` (read, bit 0), `LLP_TEST_CTL` `+0x28` (read; bits 41:40 written), `LLP_RESET` `+0x08` (write 1 when the port reads down) | `0xffa5d850` | storage | each access | `LLP_RESET` writes on port q: the PROM saw q down |
| 13 | `0x1_2000_0000`, write `0x0001000100000000`; `0x1_5003_1550` read-modify-write clearing bits 29:26; 300 ms wait on A's side | `0xffa9fc70` | accept | each access | none |
| 14 | `SH_SHUB_ID` `0x1_1006_0580`, read then write | `0xffa95a30` | read: whatever A's reads; the PROM writes back with NASID bits 42:32 = the stand-in's new NASID (2 by the defaults, inferred) and two size fields (bits 45:44 and 52:48, values not decoded) | read and write | a NASID other than 2 means the defaults changed |

Table values for local entry 0 are the turn nibble, not `VALID | 4`. **Established** for the rule: in `0xffa5e880`
the value of an entry is the turn nibble of the PROM's route table for it (`0xf` when the route programmer stored none), and
`VALID` (bit 63) is added when the entry is entry 0, or its nibble is not `0xf`, or it is the node's own entry (the
global tables get `VALID` only for a nibble other than `0xf`). **Seen in an emulator run** for the values the stand-in
received (the run had no router, so the route programmer stored nothing for the stand-in's own tables): local tables
(`0x1_5002_2000` and `0x1_5002_3000`) entry 0 (A, NASID 0) and entry 2 (the stand-in) are `VALID | 0xf`, every other entry
is plain `0xf`, the global tables are plain `0xf`, the override tables 0. The node-end turn count 4 (0 for a router, from
`0xffa5e510`) appears in the memory (`0x1_5002_4000`), I/O (`0x1_5002_0000`) and processor (`0x1_5002_1000`) tables, which
are written by the same routine straight after the local tables (not at progress 0x23): entry 0 is `VALID | 0x0404` (the
nibble in both byte fields), entry 2 is `VALID | 0x0f0f`, the rest plain `0x0f0f`. The vector route for each write is the
nibble `p + 1` alone, so `VEC_ROUTE` reads `0xf00000000`. What the values 4 and 0 are, which register fields they land in and which
word the memory, I/O and processor tables get from the two ports is in
[the terminal hop values](../../../devices/router_nl4/global-config.md#the-terminal-hop-values-0-and-4): 4 when the
destination is the neighbouring node, 0 when it is the neighbouring router, both the same in the SHub 2 image. Words for a router that reports part `0x3017` (NL3) on a node's NI port also carry `V0`/`V1` in the processor table.

**What S1 does not establish.** The barriers, the election and `main_three` for two nodes are read in
[the section below](#barriers-master-election-and-the-stages-after-distribution-with-a-second-node). Two results change
this page: the claimed stand-in is **not** inert after distribution (the node set-up and its latch run against it at
progress 0x23, and the board walk reads the peer's memory), and a stand-in that publishes its own word with bit 22 set is
excluded from every election and barrier, so a passive stand-in can be the other model.

## A second node that runs its own PROM (the two-node brick)

**In short (the two nodes of an Altix 3300 or 3700 C-brick; what a model of the brick must do).** Neither node's PROM waits
for the other to release it. Each node runs the whole PROM from reset on its own processors, asks its own system controller who
it is (node 0 is slab 0, node 1 slab 1), publishes its own state word, then looks at the neighbour's. In the normal case both
have published before either looks, so neither claims the other; each waits in "Waiting for peers" until the other's object
count matches its own, the two score each other for global and partition master (the tie goes to the earlier entry, slab 0
= node 0, inferred from the sort order and the equal default scores), both pass the barriers, and node 1 installs its NASID
(2) in its own `SHUB_ID` itself. The master alone runs the local I/O discovery. A node whose word is still zero when
the other looks is claimed instead: the claimer writes the neighbour's tables and NASID. Nothing in the PROM holds node 1's
processors or lets node 0 start them: whether the hardware or the L1 holds the second node's processors in reset is unknown
([smp-and-timers.md](smp-and-timers.md#1-starting-the-other-processors-in-the-prom)). At the hand-off every processor that is not
the boot processor parks in the slave loop, and the operating system releases it with vector `0x12` (the SAL system table's
wake-up descriptor), which Linux sends to any node's processor ([what releases a parked processor](smp-and-timers.md#what-releases-a-parked-processor-established-as-code)).
Details and grades below and in [the election](#candidate-arrays-and-the-election-0xffa42640).

Read on 2026-11-22 in the same image (Ghidra decompiles of `0xffa8d120`, `0xffa5df20`, `0xffa5d2a0`, `0xffa7d010`, `0xffa7d510`, `0xffa7d760`, `0xffa7d950`, `0xffa7ca10`, `0xffa7cbe0`, `0xffa7ce90`, `0xffaac4b0`, `0xffa11ab0`, `0xffa450e0`, `0xffa4d390`; the `ia64-linux-gnu-objdump` listing for call order). Nothing was run. The Altix 3300 and 3700 C-brick holds two nodes joined by one internal NUMAlink ([altix-3000.md](../../../platforms/sn2/altix-3000.md)); both run this PROM. S1 above is the case where node B is a passive register file. Here B executes the same code as A. Timeline of the `SCRATCH1` events: [boot-sequence.md](boot-sequence.md#when-each-node-publishes-bits-5455-and-22-execution-order).

**Identity of one node (what its own PROM derives; established).** In `main` (call `0xffaac4b0(2, nasid)` at `0xffa19d8c`) the node asks its own system controller over its own UART window (the request carries no node selector: the L1 tells the nodes apart by the link the request arrives on), caches the answers per node object (`0xffa81510` lookup, `0xffa81630` store) and builds the 12-byte local geoid:

| Field | L1 request | Site | Lands in |
|---|---|---|---|
| rack, bay, type | `0x0003` (word: rack bits 15:6, bay 5:0; second integer the type letter) | `0xffa7ca10`, folded by `0xffa7d510` (`5`, `o`, `m`, `@` to `c`), packed by `0xffa7d010` | module word `rack << 16 \| type << 8 \| bay`, so rack 1 bay 1 type `c` is `0x00016301` |
| slot | `0x0013` (first integer) | `0xffa7d760` via `0xffa80270` | geoid bits 47:44 |
| slab | `0x000e` (one integer, a signed byte) | `0xffa7d950` via `0xffa802f0` | geoid bits 43:40 |
| partition | `0x0009` | `0xffa7db00`, call at `0xffa19dec` | record byte `+5`, the same byte `SCRATCH2` bits 15:8 carries |

So the **slab is the SHub's index in the brick**: node 0 of a C-brick answers `0x000e` with 0 and node 1 with 1 over its own UART ([altix-3000.md](../../../platforms/sn2/altix-3000.md) names node 0 as slab 0). The same reply feeds `SCRATCH2` bits 18:16 when the L1 writes that register at reset (`(shub & 0xf) << 16`, [prom-reset.md](../../../devices/shub/prom-reset.md)); `0xffa8d120` reads bits 18:16 (3 bits), 38:35 (4 bits, the slot nibble), 34:26 and 25:20 (rack, bay) and 15:8 (partition), packs type `c` (99) fixed, and returns -1 for a low byte other than `0x6c` (`0xffa5df20` then prints "shub_discover: sysctl_get_pushed_data failed" and stores a type-0 geoid, so a stand-in's SCRATCH2 left at 0 is read as a failure, not as a node). It ORs a flag when bit 19 is set (`0xffaac0a0` stores a 1 in a RAM record byte; its reader was not traced). Established.

**What the neighbour sees, and what must agree (established code; the consequences inferred).**

1. A reads B's `SCRATCH2` in `0xffa5df20`, after the claim test `0xffa5d2a0` returned non-negative: for a claimed node and for one found "already prepared" (bits 55:54 non-zero) alike. The geoid built from it is compared with every table entry by `0xffa11ab0`: the low 32 bits of the module word with bits 15:8 masked (`0xffffffffffff00ff`; that clears the type byte of `rack << 16 | type << 8 | bay`, so only rack and bay are compared and the type is not), then the slot nibble, then the slab (signed), then the kind. Equal means the same chip and nothing is added.
2. A's own entry is built from L1 answers, B's from `SCRATCH2`, and each node also meets *itself* through the loop-back crawl. For that dedup, and for the two entries to differ, the L1 answers and `SCRATCH2` of each node have to agree: `0x0003` rack and bay (the type letter is not part of the compare); `0x0013` equal to `SCRATCH2` bits 38:35; `0x000e` equal to bits 18:16. A C-brick's L1 reports type `5`, which the PROM folds to `c` for the module word; the dedup does not depend on it.
3. The two entries differ only by slab, so they are one brick's two nodes; the partition byte is the same. A lower slab compares lower (`0xffa450e0` inserts a negative compare in front): **slab 0 is first in the list and gets NASID 0, slab 1 gets NASID 2** from `0xffa4d390` with the default `NASIDOffset` 0 and `NASIDStride` 2 (read in `0xffa4d390`: the entries are walked in list order, each entry whose NASID is not final takes the lowest unused index from a counter that starts at 0 for nodes (kind 1) and 1 for the others and steps by 2 on a collision, so nodes get the even indexes 0, 2, 4; the NASID is `NASIDOffset + index * (NASIDStride >> 1)`, which is the index itself for the defaults 0 and 2; `0xffa149c0` is a signed integer divide done with `frcpa`, used to turn existing NASIDs back into indexes, not to assign them; with no router the fat-tree path is not taken. Established). Each node runs the same numbering on its own list, so both reach the same assignment if both lists hold both entries. Node B then installs NASID 2 in its own `SHUB_ID` (`0xffacd2b0`) and runs the NASID-change block of `main_three` that node A skips.
4. A passive B that A has claimed (S1) gets its NASID, tables and `SHUB_ID` from A's distribution instead; its `SCRATCH2` still has to carry its slab.

**Router module word (S2 row 7) for comparison.** `0xffa668b0` builds the router's `SCRATCH0` from the same three L1 requests (`0xffa80dd0` module id in bits 31:0, `0xffa81170` slab `& 0xf` at bit 32, `0xffa80f90` slot `& 0xf` at bit 42), so a router's L1 plays the same role as a node's.

**Per-node accesses before the neighbour exists (summary of the order, established).** Own `SCRATCH2` pre-loaded by the L1; L1 requests `0x0003`, `0x0013`, `0x000e`, `0x0009`, `0x0001` (rows 3 to 7 of the request list in [boot-sequence.md](boot-sequence.md#the-l1-requests-from-reset-to-the-end-of-memory-set-up-with-arguments)); first `SCRATCH1` publication; crawl; count; wait; bit 22; elections; barrier; numbering; distribution; barrier; NASID install.

**What B's hardware and L1 must present for A to come out right.**

| # | Item | Value | Grade |
|---|---|---|---|
| 1 | B's `SCRATCH2` at A's read | low byte `0x6c`; A's rack, bay and partition; slab 1; bits 38:35 equal to B's `0x0013` answer (0 for racks below 512); bit 19 clear | established (decode); the L1's own write is established in the sysco repository |
| 2 | B's L1 over B's UART | `0x0003`, `0x0013`, `0x000e` (= 1), `0x0009` consistent with row 1; replies per [l1-requests.md](l1-requests.md) | established |
| 3 | B's `SCRATCH1` when A's crawl reads it | non-zero with bits 55:54 = B's port-up mask at B's own publication (bit `54 + q` for the internal link on B's port q), bit 20, and **no** bit 39, 41 or 22 | established (the claim test); inferred (that this is what real hardware shows at that moment) |
| 4 | the link | `LLP_STAT` low nibble 9 on A's port p and B's port q by the time of each node's first publication (progress 22 in `main`); otherwise the claim test stalls 300 s | established (code); unknown (when hardware trains the link) |
| 5 | B's chip word `0x1_0000_0000` | part `0x4363`, bit 56 = q | established (S1 row 1) |
| 6 | B as a barrier participant | B must run its half of the tree and global barriers, since its word has no bit 22 at A's read | established |

## S2: a stand-in NL4 router on a linked port

A's port `p` goes to router port `R` (1 to 8). The Altix 350 guide's table puts the module's NUMAlink 1 on the router, which
this page reads as NI1, `p = 1`, first route nibble 2, A's registers at `0x1_5000_2000` (the page of the guide's other
reading, "port 0", is the open item in [numalink4-router-open.md](../../../questions/numalink4-router-open.md); the
numbers change with `p` only). The route to the router is `p + 1`. Addresses are router register numbers (the `ADDRESS`
value after masking; the image writes them with bit 38 set, which the mask drops). Port block of router port n:
`0x800_0000 + (n - 1) * 0x100_0000`. Same storage and logging rules as S1.

**Expected sequence (established):** chip word reads; counter reads at both ends; `SCRATCH0` read, lock, a second `SCRATCH0` read (both must give 0, or the PROM treats the router as advertised and releases the lock), first-time set-up writes, three system-controller requests, `SCRATCH0` write, unlock; insert (reads); then, if the router reports a
link on other ports, a chip word read through each; then the distribution writes.

| # | Router register | Accessed by | Answer | Log | An unexpected access means |
|---|---|---|---|---|---|
| 1 | register 0 (`STATUS_REV_ID`), read; the request carries `ADDRESS` `0x1_0000_0000`, so the router must decode that as register 0 (**inferred**: the image has no other read for it) | `0xffa46a50` (also 1, 2 or 4 more reads) and `0xffa67220` | part `0x239` in 27:12 (established as required); `INPORT` bits 43:40 = R (established: the PROM stores it as the router's port the link lands on); bit 0 = 1 (the `force1` field; the PROM does not test it: stand-in choice); revision, manufacturer: stand-in choice; `POSITION` 47:44: **chooses the router's kind** (established as code, `0xffa67220`: bits 45:44 read `10` make a meta router, bit 45 clear a repeater router, bits 47:46 and 44 set the level; see [inputs of the table writer](../../../devices/router_nl4/global-config.md#inputs-of-the-table-writer)). `0xf` gives an ordinary router (flag halfword 0, **inferred** as the intended stand-in value: whether the numbering then accepts it was not traced); 0 gives a repeater at level 3, six translation writes in row 9. Bits 15 (`floc`) and 4 of the same flag halfword are set later by the numbering (`0xffa547e0`: a level-2 router in a three-level topology; `0xffa49fc0`: a loop through routers), so a one- or two-router stand-in sees them 0 (inferred); `LOCAL_POK` 57: 1 (stand-in choice); error flags 56:48: 0; link-up flags 39:32: see the next paragraph | every read | a read of any other register before this one: the crawl order changed |
| 2 | port counters `R base + 0x18a0` | link-quality check (`0xffa66fb0`: bits 15:0 and 47:16) | constant (0); a rise of more than 50 fails the step | each read | none |
| 3 | `SCRATCH0` `0x1000`, read | `0xffa668b0` | 0 first (established: non-zero means "already advertised": the PROM then neither programs nor sets the router's mark) | each read | a non-zero first read: the router is treated as advertised by someone else |
| 4 | lock: `SCRATCH3_ALIAS` `0x1038` read, `SCRATCH3` `0x1030` write 0 | `0xffa9a6f0` (to `0xffa0ad80`), `0xffa9a750` | read returns bit 0 clear when free; the write of 0 frees it. The PROM only tests bit 0 of the read (`0xffa0ad80` returns on a read with bit 0 clear, else re-reads until its deadline) and writes only 0 to `0x1030`, so plain storage and a test-and-set alias (**inferred** from the name) cannot be told apart by it. Seen in an emulator run with plain storage: five reads of `0x1038`, each followed by a write of 0 | each access | a read with bit 0 set: the lock is held; the PROM retries for up to 10 s (`nl4r_config_global`) and a held lock at `cache_advert` makes it re-read `SCRATCH0` every 10 ms |
| 5 | set-up writes: `0x1001900` (`0x888888888`), `0x1010` (0), `0x1001938` (1), `0x20` read-modify-write (clear bits 20:16 and 12:8), per port `+0x18d0` and `+0x1840` read-modify-write, 40 credit registers (`0x2000010`, `0x2000030`, `0x2000050`, `0x2000070`, `0x2000090`, `0x20000b0`, `0x20000d0`, `0x20000f0`, `0x2000120`, `0x2000140`, each at `+0`, `+8`, `+0x10`, `+0x18`) `0x111111111`, ten age registers (`0x2000400`, `0x2000408`, `0x2000428`, `0x2000430`, `0x2000438`, `0x2000440`, `0x2000410`, `0x2000418`, `0x2000420`, `0x2000448`) `0x10101010` | `0xffa66460`, once, when `SCRATCH0` was 0 | accept; storage | every write | none |
| 6 | L1 mailbox `ASIC_TO_L1_STATUS` `0x30`, `ASIC_TO_L1_DATA` `0x38`, `L1_TO_ASIC_STATUS` `0x40`, `L1_TO_ASIC_DATA` `0x48` | the requests of `0xffa80dd0`, `0xffa80f90`, `0xffa81170` (module id, slot, slab) through the frame layer `0xffa82a10`; the word protocol is [below](#the-routers-l1-mailbox-s2-row-6) | **read, not unknown**: `0x30` bit 0 clear before each word the PROM writes to `0x38` (8 frame bytes, first byte in bits 7:0, `0x7e` fill); a reply is one word at a time, `0x40` bit 0 set with 8 bytes in `0x48`, and the PROM writes 0 to `0x40` after taking it. The requests, in the order the PROM sends them: `0x0003`, `0x000e`, `0x0013`, `0x000e` (an emulator run saw all four; the code gives `0x0003` in module id, `0x000e` inside its type switch, `0x0013` in slot, `0x000e` in slab). **Silence is not survivable:** no reply within 3 s of the node's RTC parks the boot processor | every access, in order, with data | a missing reply: the PROM polls `0x40` for 3 s (about 12,647 polls in an emulator run), then takes the die path (write `0x0001000100000000` to `0x1_2000_0000`, then the park). The three prints "cache_advert: sysctl_vec_moduleid_get failed" (and `slot_get`, `slab_get`) are the form of an *error reply* (status below 0), after which the PROM goes on; they are not the form of silence |
| 7 | `SCRATCH0` write | `0xffa668b0` | accept; the word is module id (31:0) \| slab << 32 \| slot << 42 \| `0x0400008000000000` (bits 58 and 39), plus bit 41 if `0xffaac160` is non-zero; if all three requests failed it is `0x04003c8fffffffff` (module id, slot and slab all read as all ones, so the module id fills bits 31:0 and the slab and slot fields are `0xf`; `0x04003e8fffffffff` with bit 41; derived from `0xffa668b0`) | the value | a value without bit 39: the code path changed |
| 8 | `GLOBAL_PARM0` `0x10` read; per port n = 1 to 8: write 1 to `+0x2208`, read `+0x2200` | `0xffa67220` | read: any; `+0x2200` bit 0 clear | each access | a port whose `+0x2200` bit 0 is set is not crawled |
| 9 | tables per port: local `+0x0` (512 entries), global `+0x1000` (256), neighbour `+0x1800` (8) and then that port's six `nl4r_config_port` writes of row 10 (`0xffa67cb0` calls `0xffaab070` itself); multicast `0x4e80 + 8 * i`, `0x4f90`; `0x5000` and `0x6000` tables; `0x4000`; `PROTECTION_CONFIG` `0x1003018` read-modify-write; the multicast translation entries `0x4e00`, `0x4e08`, `0x4e10`, `0x4e18`, `0x4e40` (`0x80000000f1010f68`, `0x80000000f1030f69`, `0x80000000f1050f6a`, `0x80000000f1070f6b`, `0x80000000f1028787`) and `0x4f80` (`0x1f00`) from the table at `0xffbdfc90`, when bit 0 of the router entry's flag halfword is clear (when it is set, only `0x4e00` = `0x80000000f1016a6a` and `0x4e08` = `0x80000000f1016b6b` from `0xffbdfcf0`); the fence routine `nl4r_fence_ports` (`0xffa69d20`, slot `0x1f0`: lock, read-modify-write of `0x1003018`, then, when bit 1 of its flag argument is set, of each port reset mask `0x1003020 + 8 * i` whose bit `i` is set in its mask argument; the emulator run saw all eight); then `SCRATCH0` bit 40 | `0xffa67cb0` (distribution, only for a router the PROM advertised itself); `0xffa69d20` | accept; storage with read-back (an entry is read back before it is written only in compare mode, that is when the `SCRATCH0` value the PROM saw has bit 40 set; a fresh router gets plain writes: [inputs](../../../devices/router_nl4/global-config.md#inputs-of-the-table-writer)). On a default boot the multicast destination entries are all `0x0f0f0000` (not valid), `0x4f90` is 0, `LB_DATELINE` (`0x4000`) is 0 and bits 30:22 of `0x1003018` are 0 (inferred for one or two routers: the multicast byte stores need the `RtrRoutes` variable, and the other two are set only by a loop through routers and by a three-level topology) | every write: address, value | **all eight ports are written whether or not they have a link** (the writer loops over the router's port records 1 to 8 with no link test; seen in an emulator run). `0x1003018` is read and written more than once (seen in an emulator run: `0x100`, then `0x101`; the code's two writers are the table writer, which keeps bits 21:8 and sets the nine bits 30:22, and the fence routine, which sets or clears a mask), the eight `0x1003020 + 8 * i` each read-modify-written twice |
| 10 | board-walk set-up: `0x2000`, `0x2010`, `0x2020`, `0x2050`, `0x2060`, `0x2030`, `0x1003100`, `0x1001908`, `0x1001900`, `0x2008`, `0x4f00` to `0x4f78`; per port `+0x2200`, `+0x2210`, `+0x2100`, `+0x18a0`, `+0x18a8`, `+0x2218` (the per-port six are also written during the distribution, row 9) | `nl4r_init_global`, `nl4r_config_global`, `nl4r_config_port` (the board walk, `main_three` side) | accept; storage | every write | none; when in the boot this runs is open |

**The link-up flags of register 0 decide how far the crawl goes.** The PROM crawls through every router port whose
link-up flag (bits 39:32) is set and whose error summary bit 0 is clear. The port the node itself is on is one of them in
hardware. Two options: (a) **minimal, a stand-in choice that deviates from the hardware:** report no link on any port, the
crawl ends at the router and nothing is forwarded; (b) **full:** report the link on R and forward a request whose route is
`p + 1`, `R` out of router port R back to A's port `p`, so that A reads its own chip word through the router (bit 56 = p)
and finds itself already in the table (dropped as the same chip). Option (b) is what hardware does and needs the router to
carry a request in both directions; the reply's `INPORT`, route and `TYPE` fields for a two-hop request are inferred, not read.

## The router's L1 mailbox (S2 row 6)

Read on 2026-11-21 in the same image (Ghidra decompiles, `ia64-linux-gnu-objdump` for the branch predicates and
constants). Nothing was run for this section. The requests of `cache_advert` go through the PROM's controller object in
"vector mode" (bit 5 of its flag word at `+0x50`, set by the `1` argument of `0xffa8f900`): the object does not use the
node's UART but four registers of the router's own register space, reached with vector requests on the router's route. An
emulator run of the stock PROM against a stub, 2026-11-21, agrees with every row below (it answered one frame and the PROM
accepted it).

| Register | PROM access | What the PROM does with it | Grade |
|---|---|---|---|
| `ASIC_TO_L1_STATUS` `0x30` | read before each word it sends | bit 0 set: sleep 100 us and read again, for at most 5,000,000 us per word; on expiry the rest of the frame is dropped without an error (`0xffa8d870`) | established (access, test, limits); the reading "bit 0 = busy" is inferred |
| `ASIC_TO_L1_DATA` `0x38` | write, 8 bytes per word | frame bytes, **first byte in bits 7:0**; when fewer than 8 remain the high bytes are `0x7e` (`0xffa8d720`) | established |
| `L1_TO_ASIC_STATUS` `0x40` | write 0 once at start (`0xffa8e290`); read to poll; write 0 after taking a word | bit 0 set: a word is waiting in `0x48`. No other bit is tested by the two routines that read it (`0xffa8daa0` byte reader, `0xffa8dff0` drain) | established (access, bit 0); the other bits are unknown |
| `L1_TO_ASIC_DATA` `0x48` | read, 8 bytes per word, only while `0x40` bit 0 is set | reply bytes, **first byte in bits 7:0**. The byte reader hands out one byte per call from the word it read and writes 0 to `0x40` after the eighth; the drain takes all 8 and writes 0 at once | established |

The register numbers come from the NL4 router's method slot `0x268` (`0xffa8ce60`): index `i` of the controller object's
16550-style register set maps to router offset `0x30 + 8 * (i xor 1)`, so index 0 (transmit data) is `0x38`, 1 (transmit
status) `0x30`, 2 (receive data) `0x48` and 3 (receive status) `0x40`. The SHub class has its own slot `0x268` (`0xffa942d0`, not read here; its UART path is the
`0x8000000ffed40000` register set of [l1-requests.md](l1-requests.md#the-link-start-before-the-first-request)). Established for the router.

The bytes are the frames of [l1-requests.md](l1-requests.md#the-requests-in-order) unchanged: flag `0x7e`, header byte, big-endian
address word, request code, argument count, arguments, then the FCS-16 (reflected `0x8408`, residue `0xf0b8`), with
`0x7e` and `0x7d` escaped. The first frame of the emulator run, `7e 05 0f ff f0 06 00 03 69 27 7e` (request `0x0003`, no
arguments, so no count byte), went out as two words: `7e 05 0f ff f0 06 00 03`, then `69 27 7e` and five `0x7e` fill bytes. The
header `0x05` is the open handle `5 + slice`; the reply the PROM accepts has header `0x20 | 5 + slice` (`0x25` for slice 0) and
any frame with residue `0xf0b8` completes the slot ([l1-requests.md](l1-requests.md), "Silence"). The status word, the
argument count and the argument tags are then checked by `0xffa82270` ("tag and count mismatch" gives -32 and -33).
The reply layout of each request is in the sysco repository's `software/firmware/l1/sn2-prom-link-1.62.1.md`.

**Timing and silence (established).** A request first waits for the transmitter (up to 50 tries 500 us apart, then -26),
sends, and then waits for a complete reply for 3,000,000 us of the node's own RTC (`0xffa82c10` to `0xffa82a10` to
`0xffa82730`; the timer `0xffa0da70` is the local `0x81_101c_0000` count times the period field of `0x81_1006_0280` bits
13:4, `field * 10 + 10` (nanoseconds, inferred), divided by 1000). On expiry the status is -24 and the die routine `0xffad2cb0` runs before any
caller sees it; for the local node and the boot processor it parks the processor ([l1-requests.md](l1-requests.md), "Silence"). The
router's requests are all addressed to the local controller object (the route is the router's), so a silent mailbox parks the
boot processor at the first request; error *replies* are the case the three "failed" prints describe.

**The L1's end (inferred).** The sysco repository records that for the NL4 router and TIO families the L1 reaches the chip
through the scan chain: `NL4R_SysComInt` calls `SysComJTagReadReady`, which calls `JTAG_UART_read`; `JTAG_UART_write` and
`JTAG_UART_read` access the test data registers `WR_SYSCOM` and `RD_SYSCOM`, packing bytes with bit-reversal masks. That
`RD_SYSCOM` returns what the PROM wrote to `ASIC_TO_L1_DATA` and `WR_SYSCOM` fills `L1_TO_ASIC_DATA` is by name only; the
bit reversal is the L1's own packing and is not visible in the PROM's words; the status handshake the L1 performs (when it
clears `0x30` bit 0 and sets `0x40` bit 0) was not read. **Unknown:** the meaning of the other bits of `0x30` and `0x40`,
whether the hardware queues a second word before the first is taken, and the real latency between a request and its reply.

**Each router's answers must differ.** The three answers (module id, slot, slab) are the router's whole identity in the object count: two routers whose answers agree on rack, bay, slot and slab are merged into one object ([object-count page](numalink-object-count.md#where-a-routers-identity-comes-from-established)).

**For a stand-in (inferred, not a reading).** Keep `0x30` reading 0, answer a frame with header `0x20 | 5 + slice`, status
0 and the values the request needs (rack and bay, type, slab, slot), cut into 8-byte words with `0x7e` fill; present one word
at a time (`0x40` = 1 and the word in `0x48` until the PROM writes 0 to `0x40`, then the next word or `0x40` = 0).

## Barriers, master election and the stages after distribution with a second node

Read for this contract in the same image (Ghidra decompile, plus the `ia64-linux-gnu-objdump` listing for every call
site and constant; Ghidra misses some direct `br.call` sites, so callers come from the listing). Nothing was run.
Grades as above; **stand-in choice** marks a value the stand-in invents.

### Where the barriers run

The wrappers are `0xffa44710` (global scope: candidate array at `[[0x1000070] + 0x20]`, master index at record `+4`) and
`0xffa44950` (partition scope: array at `+0x40`, master index at record `+8`, partition byte at entry 0 `+0x35`). Both
do nothing but a local-slice barrier unless the slice passes the gate `0xffa0ff30`. On the first slice they read
`cpu_bits` bit 4 (`0x81_5003_1550`, local): clear, they run the tree barrier `0xffa42a30`; it returning 0 ends the
barrier; it returning non-zero sets bit 4 and the global barrier `0xffa43d20` runs in the same call; with bit 4 already
set every later call skips the tree and runs the global barrier. Established.

| Call site | Wrapper | Place |
|---|---|---|
| `0xffa1b14c` | global | `main_two`, after discovery, the master elections (`0xffa445b0`, `0xffa44660`) and `0xffa44ba0` |
| `0xffa1b1ac` | global | `main_two`, after "Distributing routing tables", before the NASID install |
| `0xffad73dc` | global | `main_three`, after the interrupt-enable scrub `0xffae3160` |
| `0xffad742c`, `0xffad750c`, `0xffad757c`, `0xffad75bc`, `0xffad766c` | partition | `main_three`, around progress 0x23 to 0x26 |

No call site tests the return value (checked at the three global sites): a failed barrier is not fatal. Established.

### Candidate arrays and the election (`0xffa42640`)

The record's entries are a list sorted by the geoid compare `0xffa11ab0` (it is a three-way compare, not a hash: insertion
`0xffa450e0` walks the list, a result of 0 means "same chip, add nothing", a negative result stops the walk and the new
entry goes in front). The key, in order: the 32-bit geoid word with bits 15:8 (the type byte) masked (rack in 31:16, bay in 7:0, built
by `0xffa7d010` from `SCRATCH2` bits 34:26 and 25:20), then a 4-bit field (`SCRATCH2` bits 38:35), then a signed 4-bit
field (`SCRATCH2` bits 18:16), then the geoid kind (2 for a node found through `SCRATCH2`). The partition byte
(`SCRATCH2` 15:8) is not in the key. Established, including the mapping of the two 4-bit fields (`0xffa8d120` outputs
and the arguments of the geoid builder `0xffa11f10` at `0xffa5dfdc`: bits 47:44 and 43:40 of the geoid) and the
constant `99` in bits 15:8 that the compare masks.

The array holds, in list order, every entry of class 1 (a node) whose flag word has neither `0x10000` (claimed, or dead)
nor `0x800000` (`SCRATCH1` bit 22, finished discovery); the partition array also needs the same partition byte. The
local entry's position goes into array word 0, the count into word 1. Highest score wins, the earlier list entry wins a
tie; the winner's index is stored (record `+4` global, `+8` partition), `cpu_bits` bit 0 or 1 is set when the winner is
the local entry, and "Global master is %I" / "Partition master is %I" is printed. Established.

`0xffa44ba0` (called between the elections and the first barrier) ORs the published switches of every non-claimed node:
flag `0x100000` (`SCRATCH1` bit 20), `0x200000` (bit 18) and `0x400000` (bit 19) become `cpu_bits` bits 13, 14 and 15
(the walk includes A's own entry, so bit 13 is always set),
and it then calls the router routine `0xffa5c900` ("nl4r_mip_clear failed" on a negative result). Established. This
is the reader the bit table lists as "not found"; `cpu_bits` bits 14 and 15 are tested in `main_three` at `0xffad76a0` and
`0xffad7736` (what the branches do was not read).

### The tree barrier (`0xffa42a30`, 240 s)

A is at position `pos` of `count`; its children are positions `2 * pos + 1` and `2 * pos + 2`, its parent `(pos - 1) / 2`.
The sense `s` is `~(local 0x1_5003_1570 & 1) & 1` read at entry. The two child flag registers are `0x1_5003_13f0` (first
child) and `0x1_5003_13d0` (second child), table at `0xffbdfbb0`. Established.

| # | Access | When | Value |
|---|---|---|---|
| 1 | read the child's `0x1_5003_1580` (vector read, child's route) | before waiting for each real child | baseline for the progress check |
| 2 | poll A's own `0x1_5003_13f0`, then `0x1_5003_13d0`, bit 0 until it equals `s` | per real child, in that order | the child writes it, below |
| 3 | write A's own `0x1_5003_13f0` / `13d0` = `s` | for a child position at or beyond `count` (no child) | local store |
| 4 | root (`pos` 0): write A's own `0x1_5003_1570` = `s` | after both children | local store |
| 5 | non-root: vector write the parent's `0x1_5003_13f0` (`pos` 1) or `0x1_5003_13d0` (`pos` 2) = `s`, then read the parent's `0x1_5003_1580` as the baseline | after its own children | the arrival message |
| 6 | non-root: poll A's own `0x1_5003_1570` bit 0 until it equals `s` | after row 5 | the parent writes it, row 7 |
| 7 | vector write each real child's `0x1_5003_1570` = `s` | last (release) | root after row 4, others after row 6 |

While it polls, each pass increments A's own `0x1_5003_1580` (`0xffa46980`), sleeps 1 ms and may print a spinner
character (`cpu_bits` bit 1 set only). Every 240 s of RTC time (`240000000` microseconds) it re-reads the awaited node's
`0x1_5003_1580`: unchanged since the previous read prints "tree barrier at %I timed out" (the awaited node's geoid) and
returns -1; changed, it keeps waiting with the new value as baseline. A failed vector access prints
"tree_barrier: vector 0x%lx/%d from %I failed: %s" and returns the error. Entry prints "Tree barrier " and success
"Tree barrier passed." (both through the debug-level print `0xffa17770`; the two failure texts always print). A
stand-in whose `0x1_5003_1580` keeps changing therefore stalls the barrier for ever; a constant one stalls it 240 s.
Established.

### The global barrier (`0xffa43d20`; no timeout)

The mailbox is bit 17 (`0x20000`) of each node's own `SCRATCH1` `0x1_101d_0080`, read and written through the chip
method slots `0x168` and `0x170`. It prints "Global barrier " and, at the end, "Global barrier passed." (debug level).
Established.

- **Local node is the elected master (index 0):** read own word, write it back with bit 17 set; for every other entry
  that is a node, is not flagged `0x810000` and (partition scope) has the partition byte: wait for its bit 17 **set**;
  then read own word again and write it back with bit 17 clear; wait for every such entry's bit 17 **clear**. The
  partition scope tests the byte only when the byte passed in is non-zero: the wrapper passes the local entry's
  partition byte, so with a local byte of 0 (A's `SCRATCH2` `0x0410006c` has bits 15:8 clear) the global-barrier
  fallback waits on every unflagged node whatever its partition byte; the arrays of the tree barrier still filter.
- **Another node is the master:** wait for the master's bit 17 set; read own word, write it with bit 17 set; wait for the
  master's bit 17 clear; write own word with bit 17 clear.
- **The wait (`0xffa43670`):** prints "> Waiting for master|slave set|clear: index %d, %I, nasid %d", then loops: read
  the awaited node's `SCRATCH1` (a negative result prints "> Global barrier failed node %d" and returns -1); exit when
  bit 17 matches; **the console interrupt check (`0xffa1f340`, a ^C, prints "^C") also ends the wait as success**; a read
  with bit 41 set (and `0x81_5003_1560` bit 8 clear) disables a slave (flag `0x1010000`) and ends the wait, and fails
  against a master; bit 39 does the same with flag `0x10000`. Otherwise it prints "waiting for node, %I, at global
  barrier..." once and ".." on every 100th pass, and sleeps 100 ms (100 us under the simulator signature). There is no
  deadline and no progress-counter test.

### The peer words the two barriers touch, in one place

These are the words of a peer SHub that the tree barrier and the global barrier read or write. Every word is an 8-byte access through the peer's global window or the vector
engine; names are the 2.4 header's, INIT 0 for all of them.

| Word on the peer | Header name | Tree barrier | Global barrier | What the peer must do |
|---|---|---|---|---|
| `0x1_5003_13f0` | `SH_XN_PI_SIC_CMP_HDR_ENABLE1` (42 bits) | written `s` by its first child (row 5) | no | store and return bit 0 |
| `0x1_5003_13d0` | `SH_XN_PI_SIC_CMP_EXP_HDR1` (42 bits) | written `s` by its second child | no | store and return bit 0 |
| `0x1_5003_1570` | `SH_XN_MD_NI0_CMP_ENABLE1` | written `s` by the parent to release (row 7), polled bit 0 | no | store and return bit 0 |
| `0x1_5003_1580` | `SH_XN_MD_NI1_CMP_EXP_DATA0` | read as a progress counter; the waiter increments its own copy | no | return a value that changes while the node is alive, else the wait times out after 240 s |
| `0x1_101d_0080` bit 17 | `SH_SCRATCH1` | no | read by every waiter, set and cleared by each node on its own word | store; both polarities must be visible to the other node |

All five are PROM scratch use of registers the header gives other roles (comparison and debug registers of the crossbar
and a scratch word). A peer that stores them as plain 64-bit cells satisfies every access above (inferred from the
accesses and from INIT 0; no source says what silicon does with a write to the compare words, so plain storage is the
established, not an observation).

### What A needs, per model

| # | Model | What the stand-in must do | Grade |
|---|---|---|---|
| 1 | **S1, claimed stand-in** (flag `0x10000`) | Nothing for any barrier or election: it is in no candidate array, so every wrapper call sees `count` 1, writes only A's own `0x1_5003_13f0`, `13d0` and `1570`, reads no remote register and prints "Tree barrier passed." (`count` 1 and `pos` 0 checked in the loop bounds). A is the global and the partition master. A's NASID is 0 only if A sorts first (see row 5). | established (code); inferred (the whole-run consequence) |
| 2 | **Self-published, bit 22 set** | `SCRATCH1` constant with bits 55:54 non-zero (claim skipped), bit 22 set, bits 15:0 equal to A's object count (2 for two nodes), bits 39 and 41 clear: A's wait loop is satisfied by the count, and flag `0x800000` keeps the stand-in out of every candidate array, the election, and both barriers. A passive stand-in suffices for the barriers. Because the flags are decoded once at the crawl (`0xffa5e0b0`; bit 22 to `0x800000`), the first read of the word during the crawl must already carry bit 22. Keep bit 40 clear: the wait loop (`0xffa47870`) tests only entries whose NASID-final byte is clear, and distribution (`0xffa5b5d0`) gives such an unclaimed entry the number -1 and skips it; with bit 40 set the entry is numbered like a claimed one and A's table writes (slot `0x1d8`) can reach it. With bit 40 clear A does not program the stand-in: its own tables and NASID are a **stand-in choice**. Stage 0x23 does not touch it (it needs flag `0x10000`), so no board record is built for it, and the board-walk driver (`0xffaa7190`, from `0xffaa7090`) prints "setup_hub_port: no connecting hub board! Node %d port %d" for each port and goes on (its callers ignore the result). | established (decode, filters, wait loop, distribution numbering, stage 0x23 condition); inferred (that nothing else reads it: the three `0x810000` sites are the only readers of the flag by constant, and no accessor call with index `0x18` was found, in a listing search that is not exhaustive) |
| 3 | **Self-published, bit 22 clear** | A passive stand-in cannot pass the tree barrier. As a candidate it needs a peer that writes A's `0x1_5003_13f0` (position 1) with the sense value and then A's `0x1_5003_1570` to release (the roles in the tree table); with a constant `0x1_5003_1580` A prints "tree barrier at %I timed out" after 240 s and falls back to the global barrier. There, if A is the master (it is, on a tie, when it sorts first), the stand-in's `SCRATCH1` must read with bit 17 **set** at the first read of the set wait and **clear** at the first read of the clear wait; bit 17 of A's own word is set when the first wait starts and cleared before the second, so "bit 17 equals A's bit 17" is the simplest rule, or "set on one read, then clear". If the stand-in is the master (its word has bit 21, or it sorts first on a score tie) the roles reverse and it must drive A's wait: no passive answer. | established |
| 4 | **S1, partition** | A stand-in with a different partition byte (`SCRATCH2` bits 15:8) is not in A's partition arrays (so not in the partition tree barrier); with the same byte a claimed stand-in is still excluded. A local partition byte of 0 turns the byte filter off in the global-barrier loops (see that section). | established |
| 5 | NASID order | `0xffa4d390` numbers type-1 entries in **list order** with 0, 2, 4, and so on (not in insertion order): A is NASID 0 only if its geoid compares lower than the stand-in's. With A's `SCRATCH2` `0x0410006c` (rack 1, bay 1) and the stand-in's `0x0420006c` (bay 2) it does. With no router in the table the fat-tree depth is 0 (debug-level prints "ftdepth = 0" and "nasid_nlocal_bits = 1", no `nasid_loop` message). | established (order, depth); the writer of A's own `SCRATCH2` low bits was not traced here |

The geoid compare treats the stand-in as the same chip as A when rack, bay, the two 4-bit fields and the kind all match. The compare, the counting and what a router's identity is are on [the object-count page](numalink-object-count.md); two stand-in routers whose controller answers agree on rack, bay, slot and slab are one object there.

### `main_three` and the stages that touch a claimed stand-in

Read at call level. For A at NASID 0 the NASID-change block of `main_three` is skipped (as on a lone node); all its barrier
calls are local with a claimed stand-in (row 1).

| # | Stage | Accessed by | What a claimed stand-in sees | Grade |
|---|---|---|---|---|
| 1 | Progress 0x23 walk `0xffa1a9e0`, then a partition barrier, then `0xffa1ac80` | `main_three` at `0xffad74fc`, `0xffad7510` | For each entry of class 1 or 3 in A's partition with flag `0x10000` set and the "NASID final" byte (`+0x5b` bit 0) clear: the latch `0xffa1a6d0` (below), then flag `0x4000000` set and a call of **class slot 5** (`0xffacc6e0`, the node set-up of the SHub page) on that entry. `0xffa1ac80` calls **class slot 6** (`0xffaccae0`) for entries with that flag. The class pointer is the entry's own `+0x50` (the 40-byte entry copy overlaps the saved-class slot, which is how the call reads it). So the claimed stand-in is the target of the remote node set-up; this settles that slot 5 has callers. The accesses of the two methods are in [the section below](#what-the-prom-does-to-a-claimed-remote-node-class-slots-5-and-6-and-the-board-walk). | established (conditions, targets); the bodies as graded there |
| 2 | Latch `0xffa1a6d0` | stage 1 | Read the stand-in's `SCRATCH1` (vector); if bit 56 is set stop; else take lock 17 (class slot `0xd8`, `0xffa0f1a0`), read the word again, write it with bit 56 set (vector write), release (slot `0xf0`, `0xffa0f650`). The lock acts on the stand-in's own registers: a vector read of `0x1_101d_0188` (bit 0 must read 0; polled for up to 1 s, then -9) takes a spin lock, the lock word `0x1_5003_1540` is read and written (bit 17 set to lock, cleared by the release, which repeats the spin lock; the wait for bit 17 to clear has no deadline, the third argument is 0) through the global window `0x9_5003_1540 \| nasid << 38`, and a vector write of 0 to `0x1_101d_0180` frees the spin lock. A plain-storage stand-in satisfies it; the global window must route by the NASID A assigned. | established |
| 3 | Interrupt scrub `0xffae3160`, called just before the first global barrier of `main_three` (`0xffad73cc`, then `0xffad73dc`) | `main_three` | Local to A. With a port up (A's own link mask, class slot `0x1b0`) it skips the "no NI ports are up" notice and runs the ICC underflow workaround: A's own `0x1_5002_1400 + 8 * k` (saved, written, restored), `0x1_2000_0100` (saved, `0x5f5e06`, restored), `0x1_2000_0180` (saved, count + 2, restored), 20 zero stores (`WrbWARCnt` default 20, at most 0x20) of 8 bytes at 128-byte strides ending at `0x4_0000_0000` in node `nasid ^ 0x400`'s uncached window (`0x8000_0030_0000_0000 + ((nasid ^ 0x400) << 38) + 0x4_0000_0000 - 128 * count`: for NASID 0 and 20 stores the first is at physical `0x1_0033_ffff_f600`, as seen in an emulator run), a 4 s and a 1 s wait, then `0xffa30b40(nasid, 5)` and `0xffa24810`. The stores go out of the first up NI port: before them the PROM saves and rewrites A's own `0x1_5002_1400 + 8 * ((address >> 45) & 0xf)` (entry 8 for NASID 0) with `0xf0f | port << 5 | port << 13` (port 0 or 1, the lowest up one) and restores it afterwards. Nothing is read back; the error clear that follows is the PROM's only reaction. | established (list, the routing entry, the port choice); unknown (what the neighbour does with the stores: a model that accepts and drops them is inferred, and an emulator without a node behind the window gets a bus error) |
| 4 | Board walk `0xffaa03f0` (`0xffaa7090`, `0xffaf1350`, `0xffaeeb20`, `0xffaedff0`), after the progress 0x26 code, partition master only (`cpu_bits` bit 1) | `main_three` at `0xffad765c` | For each connection of A's HUB component it reads bytes `+5` and `+9` of the peer's board record and sets bit 3 of `+9` (a write) at `(peer nasid << 38) + 0x30_0000_0000 + offset`, so that memory must answer reads and writes. The record is built by A in stage 1 (slot 99) in the stand-in's RAM or, if it is memory-less, in A's RAM; details and the router branch in [the section below](#what-the-prom-does-to-a-claimed-remote-node-class-slots-5-and-6-and-the-board-walk). | established (reads, write, address, source of the record); unknown (the three closing routines) |
| 5 | Console and `Loading EFI` | `main_three` at `0xffad76ec` to `0xffad777c` | `0xffae77a0` reads only the RAM table of CPU ids at `[0x1000038] + 0x18` and `cr.lid`; no register access, so a stand-in without CPUs is not an input. | established |

### What the PROM does to a claimed remote node: class slots 5 and 6, and the board walk

Read in the same image (Ghidra decompile, objdump listing for the branch conditions). Slots 5 and 6 are sequences of
calls through the class method table of the entry's chip class (SHub 1: the table at `0xffbd7c18`); the entry copy is
the object (`obj`: the NASID A assigned is the halfword at `+0`, the vector route at `+0x18`, the class at `+0x20`).
Every method below reads its NASID and route from `obj`, so each register access reaches the stand-in either through
its global window (bit 63, `0x8_0000_0000`, `nasid << 38` and the offset, so `1_101d_0100` appears as
`0x8000_0009_101d_0100` with the NASID shifted in) or, when `obj`'s route is non-zero, through the vector engine (slots 45 and 46 and the latch). The
local-node rows of [prom-reset.md](../../../devices/shub/prom-reset.md#slot-5-after-the-permission-set-up-slot-by-slot)
therefore describe the stand-in's accesses too, with the stand-in's NASID in place of A's; this section lists where the
remote case differs. **Stub choice** marks a value the stand-in invents. Nothing was run.

**Slot 5 (`0xffacc6e0`), in order (established from the listing).** Print (A's console); slot 36; slot 95; slot 85;
slot 97; `0xffa788b0(nasid)`; when it returns 0 ("no memory"): `0xffa13190(index, 0x15, 1)` (sets flag `0x2000000` in A's
entry) and `0xffa0afd0(obj)`; slot 45 (read `SCRATCH1`); a negative result prints a message and stops here; else slot 46
(write it back with bits 57 and 40 set, whatever else it held); then slots 3, 81, 99 and 92 with the no-memory flag as
the fourth, third, third and third argument. **Slot 6 (`0xffaccae0`)**: `ffa129f0(index, 0x15)` (the same flag), then
slots 37, 96, 98, 4, 64, 82, 100, 86, 93 with it.

| # | Call | Accesses at the stand-in | What it needs back | Grade |
|---|---|---|---|---|
| 1 | slot 36 `0xffa96180` | `0xffa964e0(obj, 2, 50)` (the `SH_GC_SRC_CTRL` write of the SHub page), write 0 to `1_101c_0000` (`rtc`), slot 34 (`0xffa95c20`, the SHub page's store list), read `1_2000_0000` and `1_1006_0580` (`SHUB_ID`), write `1_2000_0000` OR-ed with `0x3f1` (`SHUB_ID` bits 31:28 below 3) or `0x3b03f7`, then `0xffa97960(nasid)`: read `SHUB_ID`, six permission writes (`1_1006_0000`, `0400`, `0180`, `0380`, `0480`, `0100`) | nothing tested. The mask in the permission writes comes from the node table of block A in A's RAM, so it depends on whether A has put the stand-in's NASID in it (not read) | established (accesses); unknown (mask value) |
| 2 | slot 95 `0xffa1ef70` to `0xffa1f430` | NASID differs from A's, so the remote branch: `0xffa8fb80` reads `SCRATCH2` `1_101d_0100` (the offset comes from slot 78) in the `0x8_0000_0000` form and writes it back with bits 41:39 set to 7; then `0xffa8f960` runs the node-object body `0xffa8b5d0` with `obj` as the node and the record in A's RAM. That body is the one in the SHub page's slot 95 table: the UART step is taken because bits 41:39 now read 7 (poll the line status at `0xf_fed4_0028 \| nasid << 38` until bit 6 is set, 100 ms limit, then the eight line-control writes), the lock on `1_5003_1540` bit 6 (slot 71 via `1_101d_0188` and `1_101d_0180`) and its release, the `SCRATCH2` read, clear bits 41:39, increment bits 49:42, write bit 63 clear, and the read-backs. Last, the `0x100b` PROM-version request goes out over the stand-in's UART (`0xffa90e60` on the object just initialised for the stand-in: see [the remote L1 section](#requests-to-a-remote-nodes-l1-and-what-a-stub-l1-must-answer)) | `SCRATCH2` must read back what was written (bits 41:39 = 7); the UART line status must read with bit 6 set within 100 ms; `1_101d_0188` bit 0 clear | established (branch, accesses); inferred (that the UART steps are the SHub page's rows 3 and 4: same code, remote NASID; that the `0x100b` argument is A's slice record) |
| 3 | slot 85 `0xffa23850` | `0xffa2bd60`, the two error lists, then `0xffa23a20(obj, local)`; per slice `i` whose bit `0x1a + i` is set in A's local `cpu_bits`: write `SH_LOCAL_INT0/1_CONFIG`, write `SH_INT_NODE_ID_CONFIG` `1_1000_0300` = A's NASID or `0x800` (the stand-in is not the local node), write the enables `0x7ef`; one read of `1_1001_0000` (`SH_EVENT_OCCURRED`) whose `& 0x7ef` selects error-list clears | storage; `SH_EVENT_OCCURRED` 0 skips the clears | established (same constants as the SHub page rows, remote NASID) |
| 4 | slot 97 `0xffa6a100` | with memory flag 0, on the stand-in's NASID and whatever the DIMM word holds: `0xffa733d0` (`1_0003_0000` read-modify-write, `1_0005_0000` write), `0xffa78100` (DIMM discovery `0xffa77bb0`, controller programming, DRAM initialisation commands), `0xffb94670`, `0xffb94680`, `0xffa6f000` (the test driver), `0xffa788b0` (read `SH_JNR_DIMM_CFG` `1_0001_0010`) and `0xffa7c6d0` while the debug-word bit 8 is clear; `0xffa782c0` and `0xffa73590` only if `0xffa788b0` is non-zero. A zero result (every bank byte's density bits 2:0 equal 7) is "no memory": `0xffa0afd0(obj)` sets bit 58 of the stand-in's `SCRATCH1` through slots 45 and 46 (vector). The DIMM word is the PROM's own output: discovery writes it from SPD answers, which it requests through the node's L1 channel (`0xffa7fcb0(nasid)`, a node record built from the entry, so by inference the stand-in's UART); no answer for a bank gives density 7 on the SHub page's evidence (local node) | the registers of the SHub page's slot 97 table and [memory-init.md](../../../devices/shub/memory-init.md) as plain storage at the stand-in's NASID, plus L1 replies over the stand-in's UART (no DIMM in any slot) or a tolerable timeout (its length not read) | established (order, test, no-memory path); inferred (the L1 channel is the stand-in's UART); unknown (remote behaviour of discovery, timeouts) |
| 5 | slots 45, 46 | vector read of `SCRATCH1` `1_101d_0080`, write back with bits 57 and 40 set (so the stand-in's word ends with at least bits 40, 56 (the latch) and 57 set, and bit 58 when memory-less) | the read result is not tested | established |
| 6 | slot 3 `0xffacbfa0` (memory present only) | `0xffac42d0(1, nasid, 0)` and the RAM table work in the stand-in's memory: reads `[0x8000_0030_0100_0070 \| nasid << 38]` and `[... 0100_0038]` (the pointer table at node offset `0x0100_0000`), writes a 40-byte copy of the entry, the heap arena (`0xffadd540`), copies A's words `0x1000040` and `0x1000078` into the same offsets of the stand-in, then `0xffafbca0` (the EFI-store checksum: 16 reads of 64 KiB from the stand-in's flash, `0xffa0fa00`) | real RAM behind node offset `0x0100_0000` and above, readable and writable, and a flash window; the checksum text only changes a message | established (accesses); inferred (that the flash is the stand-in's) |
| 7 | slot 81 `0xffa915f0` | memory present: record work in the stand-in's RAM (`[0x1000010]`, `0x188`) and `0xffa80720`; memory-less: `0xffa8f9c0(obj, local)` builds the record in A's RAM and a missing record prints a message (`0xffbb4978`) and returns | no register beyond rows 1 and 2 | established (shape); unknown (bodies) |
| 8 | slot 99 `0xffaacaf0` | memory present: `0xffaa0100(nasid)` allocates the `0xb0000`-byte hardware-configuration block from the stand-in's heap and lays it out (stores into the stand-in's RAM); then, always, the board builder `0xffa9fe80(obj, 0x11, flag)` (see the board record below) | see rows 6 and the board record | established |
| 9 | slot 92 `0xffaadae0` | `0xffa99870(obj, 2)`: read `1_5003_1550` of the stand-in (global window) and test bit 2. Set: no I/O set-up. Clear: slot 91 (`0xffaad720`, the I/O initialisation of the SHub page: long, includes II-block accesses at the stand-in) and, if it returns 0 or less, a locked read-modify-write setting bit 2 (`1_101d_0208` poll, `1_101d_0200` release). Then `0xffb91760` | plain storage: the claim wrote 0 (row 6), so bit 2 reads 0 and slot 91 runs; with the II block reading 0 it returns 0 at the brick check, and the read-modify-write leaves bit 2 set. See [bit 2 of `0x1_5003_1550`](#bit-2-of-0x1_5003_1550-every-access-and-whose-word-it-is) | established (test, both branches); unknown (slot 91 body past the brick check, as on the SHub page) |
| 10 | slot 6: slots 37, 96, 64, 82, 100, 86 | nothing: each method is a 16-byte return | | established |
| 11 | slot 6: slot 98 `0xffa6a310` and slot 4 `0xffacc680` | only when the flag is 0 (memory present). Slot 98 reads the stand-in's RAM pointer (`0x8000_0030_0100_0038 \| nasid << 38`, then `+0x188`) and stores a zero word. Slot 4 is the EFI-store synchronisation `0xffaf72e0`: for every present NASID it reads `SH_JNR_DIMM_CFG` and the checksum word at `[[0x0100_0070] + 0x80]` of that node's RAM, votes, and, if A's checksum loses, copies flash blocks from the winner (`0xffaf6640`) | RAM and flash as in row 6 | established (accesses); unknown (the copy's reads and writes) |
| 12 | slot 6: slot 93 `0xffaadc10` | `0xffab38b0(nasid)`: on the slice gate, `0xffa99870(obj, 2)` again; clear: prints "Discovering local I/O on nasid %d" and runs `0xffab15c0`: the crossbar initialisation `0xffab0560` on the stand-in's window (`0x8000_0008_0000_0000 \| nasid << 38`; it compares the node's link with the crossbar master and prints "early return from xbow_init" if they differ, else walks the widget ports), then a 4-byte identification read at that window and a continue only for part `0xd000` or `0xd100`; any other value prints "New Widget %x connected to HUB." and stops. Set (what row 9 leaves behind when slot 91 returned 0 or less): returns at once | | established (gate, first read); unknown (the rest of the I/O walk) |

**The peer's board record (established for the source and the condition).** Slot 99's board builder `0xffa9fe80` goes
to `0xffaa1ea0(obj, 0x11, flag)`, which allocates the board (`0xffaed240` through `0xffaa4c60`), writes type `0x11`, the
node's geoid words from `obj` and the chip method `+0x138` (slot 39, a global read of `SHUB_ID` bits 31:28), builds the
HUB component (`0xffaa1310`: the board's EEPROM text through an L1 request to the node, `0xffaeccd0`; a failure prints
"init_klcfg_hub: Could not retrieve EEPROM info on nasid %d" and continues; the two port-connection slots are set to
`0xffff`), the error structures (`0xffaa4f50`, `0xffaa4560`) and the rest. So the record exists only because A built it
in stage 0x23. Where it lives: `0xffaa4c60` asks `0xffa99b80(entry)` whether the node is memory-less: that reads the
stand-in's `SCRATCH1` (vector) and answers memory-less if bit 58 is set, or if bit 39 is set with bit 57 clear; any other
word means it has memory. A memory-bearing node's board is allocated in its own RAM (`0xffaa33a0`), a memory-less
node's in a memory-bearing node of the same partition (A, `0xffaa3960`; "WARNING: Unable to find host for memless node %d!"
if none). The connections that tie A's HUB component to the stand-in's board are written by `0xffaa7190` (called from
`0xffaa7090`, before the walk) through `setup_hub_port` (`0xffaa5c30`), which needs the peer's board: it finds it by
NASID and geoid and otherwise prints "setup_hub_port: no connecting hub board!". It runs on the partition master only.

**The board walk (`0xffaa03f0`; partition master only, after the slice gate).** `0xffaf1350` ("hwcfg_node_probe") finds
A's own type `0x11` board in A's block and breadth-first walks the connections of each HUB component (two entries per
HUB, a 12-byte record each: peer NASID halfword, flag byte, a 32-bit board offset, port halfword). For each connected
board it forms `(offset & 0x7fffffcfffffffff) | ((nasid << 38) + 0x30_0000_0000)` (a physical address in the peer's, or
its host's, memory), reads byte `+5` (type: high nibble `0x10` node board, `0x30` router board, other values print
"Unknown brd type"), reads byte `+9` and sets its bit 3 (the visited mark) **with a write**, and, for a node board, reads
the board's components (`0xffaa93c0`) and queues it; for a router board it also runs the router chip's class slots
`0x330` and `0x338` (`nl4r_config_global` and a per-port method) and follows the router's ports. Afterwards it checks
that the master HUB's NASID equals A's ("node_probe: Error - Master hub NASID == 0x%x not 0x%x") and runs
`0xffaeedf0`, `0xffaef420`, `0xffaefa20` (not read). The memory the walk reads and writes is the board memory above, so
a claimed stand-in needs no register access here beyond rows 1 to 9; a memory-less one adds nothing to its own side.
Grade: established (the reads, the write of `+9`, the address form, the source of the record); unknown (the three
closing routines and the router branch for a node-only configuration).

**What a stub must give for the two models (inferred as a summary of the rows; every value marked is a stub choice).**

| Model | Stub requirements |
|---|---|
| bit-22 stand-in (unclaimed) | None of this section runs (stage 0x23 needs flag `0x10000`). Keep bit 40 clear. The board walk prints "no connecting hub board" per port and goes on. |
| claimed S1 stand-in, memory-less | Plain storage for the registers in rows 1 to 5 and the SHub page's slot 97 tables at the stand-in's NASID (`SCRATCH1` and `SCRATCH2` read back what was written; the vector lock pair `1_101d_0188` reads 0 with bit 0 clear and `1_101d_0180` takes writes); UART line status `0xf_fed4_0028` reading bit 6 set; an L1 behind the UART that answers the SPD and EEPROM requests with "no DIMM" and an error (stub choice), or silence with the timeout lengths unread; `1_5003_1550` plain storage (bit 2 is not a stub choice, see [bit 2 of `0x1_5003_1550`](#bit-2-of-0x1_5003_1550-every-access-and-whose-word-it-is)) and the II block's `0x8_01c0_0128` reading 0 (no brick); `1_5003_1540` bits 6 and 17 clear. A's RAM hosts the board. |
| claimed S1 stand-in with memory | The above, plus RAM and a flash window at the stand-in's NASID for rows 6, 7, 8 and 11, and real SPD answers. Use the memory-less model first. |

### Bit 2 of `0x1_5003_1550`: every access, and whose word it is

The word is the PROM's flag word (`cpu_bits`, plain storage on the SHub page). Bit 2 means "the I/O set-up of this node has
been dealt with": the PROM tests it before running slot 91 and sets it when slot 91 returns 0 or less. Read in
`shub1snprom.bin` (SAL 5.04, snprom 10.54) in Ghidra (`--sn2-prom`, decompile of every function named) and in the
`ia64-linux-gnu-objdump` listing, which supplies every branch sense and constant below; nothing was run. Grades are *established* (code) unless stated.

**The routines that reach the word's bits.** A scan of every `adds ...=248` or `=256` near an `adds ...=32` found no other
dispatch of the two object slots; the other uses of those offsets are data fields.

| Routine | Does | Address | Whose word |
|---|---|---|---|
| `0xffa0eb40` (alias `0xffa0ecd0`) | test bit n | local window `0x8000_0081_5003_1550` | the running node's |
| `0xffa0e730` (alias `0xffa0eae0`) | set or clear bit n under the local lock: the whole `0x1_101d_0208` must read 0 (a stuck lock is broken after 1,000,000 us by writing 0 to `0x1_101d_0200`); release writes `0x1_101d_0200` | local window | the running node's |
| `0xffa0ebc0` (slot 32, `+0x100` of the table `0xffbd7c18`, part `0x4363`), through `0xffa99870(obj, n)` | test bit n | `0x8000_0009_5003_1550 \| sext16([obj]) << 38` | `obj`'s node (the halfword at `obj +0` is the NASID A gave it) |
| `0xffa0e880` (slot 31, `+0xf8`), through `0xffa99800(obj, n, v)` | set or clear bit n; lock through the node-object read: bit 0 of `0x1_101d_0208` of `obj` must read clear (limit 1,000,000 us; the -9 result of a timeout is ignored, so the set goes ahead); release writes 0 to `0x1_101d_0200` of `obj` | same global form | `obj`'s node |
| `0xffa0e9e0` (alias `0xffa0eb10`) | write a multi-bit field (shift, width, value) under the local lock | local window | the running node's (sites `0xffa99dcc`, `0xffa9a0ac`: bits 47 to 52) |
| `0xffa0ec50` (alias `0xffa0ed00`) | read a field (shift, width) | local window | the running node's (site `0xffa9a0ec`: bits 47 to 52) |

The class table for part `0x4422` (`0xffbd8698`; slots 31 and 32 are `0xffa99000` and `0xffa99170`) works on words at
`0x8_901d_0000 | nasid << 38`, not here; the three bit-2 calls in its slots 91 to 93 (`0xffaade3c`, `0xffaadedc`,
`0xffaadf4c`) are not this word. The local view and the global view with the node's own NASID must be one storage word
(inferred: the PROM uses both on the same node).

**Every site that touches bit 2.** The bit argument was resolved at each of the 118 calls of the routines above (115 of the test and set routines, 3 of the field routines; the other
bits are 0, 1, 3, 4, 10 to 15, 21 + n, 25, 26 + n, 30 + n, 34, 35 + n, 47, 50, 59 and 60). Direct references outside the routines: reads at `0xffa1d466`, `0xffa1d6d6` and `0xffb123c6` (bits 21 + slice and 60, not 2) and the whole-word read-modify-write through the node object at `0xffa9fcd6` and `0xffa9fd56`, which clears 29:26 and keeps bit 2.

| # | Site | Access | Whose word | What it decides |
|---|---|---|---|---|
| 1 | `0xffc4ea00`, SAL_A `0xffc4e970` | W64 0 to the whole word (and `1540`, `1560`) | the running node's | only the election winner writes (`0xffc4e9b6`: the value read at `0x101d_0080` equals the slice + 1 stored at `0x101d_0088`); bit 2 is 0 from here |
| 2 | `main` `0xffa19fcc` | test | the running node's | clear: `0xffa19fdc` branches to `0xffa1a400`, which calls slot 91 for `main`'s node through `0xffab3840` (`0xffa1a40c`); set: that call is skipped. Both reach progress 20 (`0xffa19fe0`) and `0xffa483d0` |
| 3 | `main` `0xffa1a45c` | set to 1 | the running node's | after that call returned 0 or less (`0xffa1a410`, branch `0xffa1a426`); a positive return leaves it clear |
| 4 | `0xffa5d44c`, the claim `0xffa5d2a0` | W64 0 to the whole word (then `1540`), node-object write at the peer's NASID | the peer's | every path of the claim except two early exits: bits 55:54 of the peer's `SCRATCH1` already set, and a negative return of `0xffa959d0` |
| 5 | slot 92 `0xffaadb1c` | test | `obj`'s | clear: slot 91 (`+0x2d8`) for `obj`; set: skipped |
| 6 | slot 92 `0xffaadbfc` | set to 1 | `obj`'s | after slot 91 returned 0 or less (`0xffaadbc6`); a positive return calls `0xffb91720` and leaves it clear |
| 7 | `0xffab394c` in `0xffab38b0` (slot 93) | test, `obj` from `0xffa0fa00(nasid)` | the NASID argument's | clear (and the slice gate `0xffa0ff30` non-zero): "Discovering local I/O" and `0xffab15c0`; set: returns 1 |
| 8 | `0xffb49fdc` in `0xffb49e40` | test, per node of a walk | each node's | a node of the type byte it looks for, with the bit clear, gets `0xffb49a60` and bit 30 set; `0xffb49a60` is the widget-id scan (4-byte `ld4.acq` of each corelet's id word, [TIO page](../../../devices/tio/prom-access-shub1.md#3-corelet-probing-and-the-0xe020-test-established)) |

Nothing else writes bit 2. The other writers clear bits 29:26 (`0xffa9fcd6`, `0xffaf5ea6`, `0xffc4e216`, the die chain) or
touch one other bit. The history registers `0x1_5003_1500 + 16 * lid[26:23]` (SAL_A and `0xffa1e3xx`) are rewritten whole
and reach `0x1550` only for `lid[26:23]` = 5, which a SHub 1 node does not produce if its slices are 0 to 3 (inferred).

**Slot 91's test reads the stand-in's own word, not A's.** Slot 92 passes `obj`, the stand-in's entry with its NASID in the
halfword at `+0`, to `0xffa0ebc0`, which forms the address from that halfword. A's own word is read by sites 2 and 3, and
by sites 5 to 8 only when `obj` is A's own node.

**What slot 91 does at a stand-in whose II block reads 0.** After the gates (debug-word bit 14 clear, slice gate, module
type from `0xffa80430`) it runs `0xffab1cc0` and `0xffab30e0`, then the brick check `0xffab2e60`: it reads `0x8_01c0_0128`
of that node, tests bit 13 (`extr.u 12,2`, then `& 2`) and returns 0 at once when clear (`0xffaad940`, `0xffaad956`).
`0xffa91260`, the only caller of the second `0x100b` routine, comes after the check. So the second `0x100b` and its 3 s wait
need bit 13 set, which plain storage does not give. The return of 0 makes site 6 set bit 2, so slot 93 (site 7) returns at
once. That holds only when the slice gate `0xffa0ff30` passes: with the gate 0 slot 91 returns +1 (`0xffaad8c0`, `0xffaad840`), and bit 2 stays clear. Whether any loop in `0xffab1cc0` or `0xffab30e0` waits on zeros was not traced (an emulator run with plain zeros
reached the shell, inferred).

**The two readings are one bit in two roles.**

| Role | What the word must read | Grade |
|---|---|---|
| a peer's word, read by A's slot 92 (and sites 7, 8) | plain 64-bit storage. The claim wrote 0 (site 4), so bit 2 reads 0 and slot 91 runs. Nothing requires 1. Forcing 1 over the claim's write skips only slot 91's II-block accesses; it is inferred of the register, not a reading | established (reads, writes, order); inferred (forcing) |
| a peer that prepared itself (bits 55:54 of `SCRATCH1` set, claim skipped) | whatever its own PROM left: 0 after site 1, then 1 after site 3 when its own slot 91 returned 0 or less | inferred |
| a node's own word at reset | irrelevant for the election winner: site 1 zeroes it before `main` reads it. It matters only when no processor wins (the store at `0x101d_0088` does not read back at `0x101d_0080`): nothing then zeroes the word, a reset 1 reaches site 2 and that node skips its own slot 91. That is the emulator reading, and the code agrees with it | established (code); inferred (the emulator run) |

Plain-storage `0x1_101d_0208` reading 0 satisfies both lock forms. The `obj` form (site 6) tests bit 0
only; the local form (sites 3, and every `0xffa0eae0`) needs the whole 64-bit word to be 0. `0x1_101d_0200` takes writes.

### The router routines: when they run

- `nl4r_init_global` (`0xffaaa840`) and `nl4r_config_port` (`0xffaab070`) are called inside the router table writer
  `0xffa67cb0` (call sites `0xffa68ffc` and `0xffa695ac`), which `0xffa5b5d0` calls through slot `0x1d8` for a router
  the PROM advertised itself. So they run in the distribution of `main_two`, not in the crawl. Established.
- `nl4r_config_global` (slot `0x330`, entry `0xffaaab10`) is called from the board walk `0xffaedff0` of the table above
  (once per router board in the configuration), and itself calls `nl4r_init_global` (`0xffaaac5c`). So it runs in
  `main_three` on the partition master, after the distribution. Established for the call chain.
- The crawl `0xffa47290` has no test of its own for a router port: for every entry it asks the class for its port count
  (slot `0x188`) and steps every port whose record byte `+3` has bit 0 set. For a node that bit comes from bits 55:54 of
  the word the node published; for an NL4 router from `0xffa67220` (link-up flag in register 0 bits 39:32 and bit 0 of
  the port's `+0x2200` clear, read in the listing at `0xffa674c0` to `0xffa67500`). A failed step is counted; the fourth
  failure prints "LLP link was up but could not talk to router." and fails the crawl (the caller waits 10 s and runs it
  once more). A set bit 11 of the debug word `0x81_5003_1560` skips the crawl with "*** Skipping NUMAlink discovery".
  Established.

## Accesses the stand-in sees after distribution

Seen in an emulator run of the stock PROM against a stub built from this page (observation only: the stub's answers are choices,
not hardware). Each item says what in the image confirms it.

- **The claimed stand-in is reached through its global window.** After distribution the PROM drives the stand-in with plain
  loads and stores at `0x88_0000_0000 + offset` (NASID 2 << 38, bit 35), not with vector requests; the run touched 239
  registers that are not rows here. They are the accesses of slots 5 and 6 listed in
  [the section above](#what-the-prom-does-to-a-claimed-remote-node-class-slots-5-and-6-and-the-board-walk): the `SCRATCH2`
  read-modify-write (`0x420006c`, bay 2, to `0x3800420006c`: bits 41:39 set to 7), the UART line-status polling at
  `0xf_fed4_0028 | nasid << 38` and its eight line-control writes, the lock words `0x1_101d_0180` and `0x1_101d_0188`, the
  error-clear lists (row 2), and the `SCRATCH1` words: `0x0140008000000000` (the claim's `0x0040008000000000` plus the latch
  bit 56), then `0x0740018000000000` (plus bits 57 and 40 from slots 45 and 46 and bit 58 from the memory-less path), which is
  the sequence this page derives. The flash probe at the stand-in's offsets `0x7ff800000` and `0x7ff810000` (a 2-byte write of `0xf0`, then four 8-byte
  reads at +0 to +0x18 of each) is **inferred** only (seen in an emulator run; the callers `0xffaceb40` and `0xffacef70` were not read).
- **The spin after memory initialisation is a receive wait, not a lock wait.** The run polled `0x1_5003_1540` of the stand-in
  about 8.4 million times from return address `0xffa0f300`, each read returning 0. That address is the second read in the lock
  acquire `0xffa0f1a0` (the first is at `0xffa0f240`): `0xffa0f1a0(nasid, bit, timeout)` reads the lock word through the
  global window, takes the spin lock `0x1_101d_0188`, reads the word again and, if the bit is clear, sets it; the release
  `0xffa0f650` clears it. Both are the PROM's software lock on that word; the UART methods take bit 6 of it around each UART access (`0xffa93cd0`,
  `0xffa93d80`, see [l1-requests.md](l1-requests.md#the-link-start-before-the-first-request)), and the loop takes and drops
  it around every poll of the receiver `0xffa87830` (the run's earlier acquisitions of the word used bits 17, the latch, and
  2; the log did not record the bit taken in the spin). Nobody has to write `0x1_5003_1540` or `0x1_5003_1550` for the loop to end, and on real hardware
  nothing on the peer's side would: the loop ends when a complete reply frame arrives on the stand-in's UART (the line status
  `0xf_fed4_0028` reading bit 0 set, the byte in `0xf_fed4_0000`; the stub answered `0x60`, transmitter empty and no data), which on
  hardware is the L1 of the stand-in's brick answering the request the PROM wrote there, or when 3,000,000 us of A's RTC have
  passed (`0xffa82730`). On expiry the die routine runs with the stand-in's NASID, so it writes the stand-in's
  `0x1_2000_0000` and waits 300 ms but does not park (the park needs the local node), and the request fails with -24. The
  requests on that channel at this point are most likely the sixteen `0x0006` DIMM reads of the remote memory discovery
  (inferred from the slot 97 row; the run's log does not name the request): 16 failures, about 3.3 s each, and then the
  node is memory-less (`SCRATCH1` bit 58). Why the run's timeout did not end the loop is a model question: the count comes
  from A's RTC and the period field above. Grades: established (the loop, the polled registers and the limit); the requests that can be waiting, the lock bit (bit 6) and
  the way the wait can fail to end are read in [the remote L1 section](#requests-to-a-remote-nodes-l1-and-what-a-stub-l1-must-answer).
- **`0x1_5003_13f0` writes.** A's own `0x1_5003_13f0` and `0x1_5003_13d0` are zeroed at `0xffa48510` to `0xffa48550` (documented
  in [prom-reset.md](../../../devices/shub/prom-reset.md)) and written again with the sense bit by `0xffa42dc0` once per tree
  barrier call on the first slice (the no-child case of the table in the barrier section, both words). The run logged
  only the `13f0` word, so "three writes" is the node set-up write plus the two barrier calls of the early boot (after
  discovery and after distribution). Established.
- **Interrupt scrub.** The 20 zero stores at physical `0x1_0033_ffff_f600` are the scrub's stores (row 3 of the table in the
  `main_three` section, which gives the address formula and the routing-entry write). Without a node behind that window the model
  gets a bus error; the PROM routes them out of the up port.
- **The loop-back is not an artefact of the stub.** The claim writes `SCRATCH1` with bit `54 + q` (row 7), and row 3 needs
  `LLP_STAT` nibble 9 on port q for the claim at all. The crawl `0xffa47290` steps every port of every entry whose record bit
  is set; neither it nor the step `0xffa45780` tests the port an entry was reached on. So the PROM sends a chip-word read
  with the route `p + 1, q + 1` (out of A's port p, then out of the stand-in's port q). On a real two-node cable port q is
  the other end of the link to A's port p, so that packet comes back to A, which answers it as its own chip word, bit 56 the
  port it arrived on; the insert (`0xffa450e0`) finds the same geoid and adds nothing. Established (code); inferred
  (that the hardware forwards the second nibble and delivers it to A's vector engine, which is the hardware behaviour the
  S2 option (b) also assumes). A stand-in that wants the crawl to end at it must either leave port q down in its own
  `LLP_STAT` (then the claim does not happen) or loop the request back as the run did.

## Address bit 32 and the router registers the PROM reads before writing (SAL 5.04)

Read on 2026-11-22 in the same image (Ghidra decompiles of `0xffa0bd20`, `0xffa0c560`, `0xffa66460`, `0xffa67220`, `0xffa668b0`; the listing for the address tests). The names are the Linux v5.3 SHub 1 header's (`SH1_*_MMR_OFFSET` in `arch/ia64/include/asm/sn/addrs.h`, `SH_SHUB_ID` in `shub_mmr.h`).

**What bit 32 selects (established as code and as the Linux expectation).** Every SHub 1 register offset the PROM uses has bit 32 set (`0x1_xxxx_xxxx`). The two access routines test it in the argument address, route 0 only (`tbit` at `0xffa0bda6` in the read, `0xffa0c5e6` in the write): with bit 38 of the argument clear they form `0x8000_0008_0000_0000 | nasid << 38 | address` (bit 63 uncached, bit 35 the global MMR window, `0x8_0000_0000`) and

| Bit 38 of the argument | Bit 32 | Address issued |
|---|---|---|
| clear | set | the address as given: the SHub's own register block |
| clear | clear | the address plus `0x180_0000` (widget 1, offset `0x80_0000`): the small-window path |
| set | either | bit 38 cleared, nothing added (the form the PROM uses for router register numbers) |

Linux does the same for a remote SHub 1 register: `SH1_IS_BIG_WINDOW_ADDR(x)` is `x & BWIN_TOP` with `BWIN_TOP` = `0x1_0000_0000`; set goes straight through `GLOBAL_MMR_ADDR`, clear goes to `NODE_SWIN_BASE(n, 1) + 0x800000 + x`, and `0x180_0000` is `1 << 24` plus `0x80_0000`. For the local window the Linux offset is `0x80_0000_0000` (bit 39), for the global window `0x8_0000_0000` (bit 35). So, for the node: **bit 32 set means the register block of the SHub itself; clear means the small-window path through widget 1.** A stand-in must decode `0x1_xxxx_xxxx` as its registers.

With a non-zero route the same two routines send a vector request and mask the address with `0x7_ffff_fff8` (bits 34:3), so bit 32 reaches the remote chip unchanged inside the request's `ADDRESS` field and bit 38 is dropped ([vector request](../../../devices/router_nl4/node-access.md#shub-1-sal-504-the-vector-request-as-the-image-sends-it)). The neighbour must treat that address like a local offset. **For a router, the one access read here that carries bit 32 is the chip-word read** (`0xffa46a50` passes the constant `0x1_0000_0000` at `0xffa46b36`, the same for node and router); every other router address in the S2 tables is a register number below `0x1000_0000` with no bit 32. So the router must answer the `0x1_0000_0000` read with register 0 (`STATUS_REV_ID`, part `0x239`), by ignoring bit 32 or by decoding it: **inferred** (established: the crawl requires part `0x239` from this read, `0xffa0f7e0`); the hardware decode is **unknown**.

**Router registers the PROM reads before it writes them, and what it needs (all reset values `unknown` in the register table; the PROM's dependence is graded here).** Router register numbers as in S2; each is a vector read on the router's route.

| Register | Read at | What the PROM does with the value | Value it relies on | Grade |
|---|---|---|---|---|
| `SCRATCH0` `0x1000` | `0xffa668b0` (twice, around the lock) | non-zero means "already advertised": no set-up, no mark | 0 until the PROM writes it | established (test); inferred (reset 0) |
| `SCRATCH3_ALIAS` `0x1038` | `0xffa9a6f0` | lock: bit 0 clear means free | bit 0 clear at reset | established (test); inferred (reset) |
| `GLOBAL_PARM1` `0x20` | `0xffa66460`, once, when `SCRATCH0` was 0 | read-modify-write clearing bits 20:16 and 12:8 | none (other bits preserved) | established; any reset works |
| port `+0x18d0`, `+0x1840` (ports 1 to 8) | `0xffa66460` | read-modify-write: low 6 bits of each byte of `+0x18d0` cleared and bit 0 set, bit 29 of `+0x1840` set | none (other bits preserved) | established; any reset works |
| `GLOBAL_PARM0` `0x10` | `0xffa67220` (insert) | bit `16 + n` of the value becomes bit 5 of port n's record; that bit adds `0x1` to the flow-register write of the node's port set-up (row 11 of S1) | bits 23:16 read 0 unless a dateline is meant | established (use); inferred (reset 0) |
| port `+0x2200` | `0xffa67220`, after writing 1 to `+0x2208` | link flag set when chip-word bit `32 + n - 1` is set **and** bit 0 here is clear | bit 0 clear after the clear write (so `+0x2208` must clear it) | established (test); the clear semantics of `+0x2208` inferred from the name |
| `PROTECTION_CONFIG` `0x1003018` | `0xffa67220` (only when `SCRATCH0` bit 40 is set), the table writer `0xffa67cb0` and the fence routine `0xffa69d20` (read-modify-write) | bits 21:8 become the router's id when bit 40 is set (else `0xffff`); bit `n` of the low byte zero sets port n's record bit 1 (fenced) | bits 7:0 and 21:8 zero at reset on a fresh router | established (use); inferred (reset 0) |
| `PORT_RST_MASK` `0x1003020 + 8 * i` | `0xffa69d20` | read-modify-write | none (preserved) | established |
| `RTC_SOURCE` `0x1001900` | `nl4r_config_global` (`0xffaaab20`), after `nl4r_init_global` or the first-time set-up wrote it | read-modify-write of the select nibbles | what the earlier write left: `0x888888888` after first-time set-up | established |
| port counters `+0x18a0` | `0xffa66fb0` (link-quality check) | a rise of more than 50 between reads fails the step | constant | established |
| L1 mailbox `0x30` bit 0, `0x40` bit 0 | S2 row 6 | busy and receive-ready tests | bit 0 of `0x30` clear when idle; bit 0 of `0x40` clear when empty | established (tests) |

A router model therefore needs: `SCRATCH0` 0, lock free, `GLOBAL_PARM0` bits 23:16 zero, `PROTECTION_CONFIG` zero, port `+0x2200` bit 0 clear, and plain storage for every other register it writes; it does not need any other reset value. The reset values themselves stay **unknown** until a capture or the router's own documentation settles them (route: the router's register description in a published SGI router guide, or a read of a router at power-up with the owner's approval).

## Requests to a remote node's L1, and what a stub L1 must answer

Read 2026-11-22 in the SAL 5.04 SHub 1 image: Ghidra decompiles of every routine named, the instruction listing for the
branch predicates and constants. Nothing was run. This section settles what the emulator-run note above left inferred (which
requests the receive wait serves, how long it lasts, what the PROM does with no answer) and gives the contract for a stub L1
behind the stand-in's UART. It covers the passive stand-in that A's PROM drives; a second node running its own PROM asks its own L1
(the section above). The L1 side of each reply is in sysco `software/firmware/l1/sn2-remote-node-replies-1.62.1.md`.
Grades: established is the PROM's code read in full; what real hardware does stays inferred. **Established** are as in [AGENTS.md](../../../AGENTS.md), and so are **inferred** and **unknown**.

### Which object carries a remote request (established)

- Slot 95's body `0xffa1f430`, remote branch, takes the slice's scratch controller object (the pointer at `+0x18` of the
  per-slice record whose address is at `0x1000000 + (slice + 2) * 8`; the local node's own object is the pointer at `+0x188` of the same record),
  runs `0xffa8fb80` (the `SCRATCH2` read-modify-write of the table above), then `0xffa8f960` = `0xffa8b5d0`, which clears the
  `0xeb8`-byte object, copies the stand-in's entry into it (so the halfword at `+0` is the stand-in's NASID) and finishes by
  setting the "display on" flag (bit 6 of the flag word at `+0x50`). It then calls `0xffa90e60` on that object.
  **So the `0x100b` of that row goes to the stand-in's L1, not to A's.** Every register access of the send, the receive and the lock
  uses `NASID << 38` of that object.
- The DIMM reads (`0xffa7bd60`) use this same scratch object directly when the NASID is not A's. The identity wrappers
  (`0xffa80210` to `0xffa80580`) go through `0xffa7fcb0(nasid)`: a node whose `SCRATCH1` reads as memory-less (`0xffa99b80`: bit 58
  set, or bit 39 set with bit 57 clear, which is the word after the claim and the latch) or whose RAM pointer is empty
  takes the pointer in `[[0x1000040] + 0x108][nasid]`, and while that is empty the scratch object, re-initialised for the NASID
  if it holds another one.
- **After slot 81 a memory-less remote node is reached through request slot 9, with a fresh identity cache.** Slot 81 (`0xffa915f0`,
  the method at offset `0x288` of the SHub 1 class table `0xffbd7c18`) builds a new object for it in A's RAM (`0xffa8f9c0`), registers it
  in `[[0x1000040] + 0x108][nasid]`, and calls `0xffa80720` on it, which sets bit 2 (value 4) of the object's flag word at `+0x50` for
  every object (it also stores the object at `[RAM + 0x180]` when the object's NASID equals the halfword at `+0x28`), then `0xffa8c420`
  (allocates a `0x80c`-byte receive ring, clears flag bit 3 so reads go through the ring). `0xffa7fcb0` now returns this object.
  `0xffa819c0`, which opens a request slot, takes slot `5 + slice` on the slice's own object, the slice's scratch object or a
  router-mailbox object; with flag bit 2 set it also scans slots 9 to `0x13` (the slot at object `+0x768`, 152 bytes apart) for a free one.
  So the new object opens slot 9: **the request header byte is 9, not `5 + slice`** (the handle is the header byte, [l1-requests.md](l1-requests.md#conventions-used-below)),
  and the reply must come back as `0x20 | 9`. The new object's cache (`+0xa8`) is empty, so `0x0003`, `0x000e` and `0x0013` are asked again
  for it. Established for all of this code; that the wrapper callers after slot 81 reach it on each path was not traced.

### The requests, in the order they are reached

Frame, destination word `0x0ffff006` (`0x4ffff006` only on the I/O board path), header byte `5 + slice` of the sending processor and
the reply rules are those of [l1-requests.md](l1-requests.md#conventions-used-below). Reply header: `0x20` plus that same
index. "Cost if silent" is one wait (below) plus the failure tail.

| # | Request | Sent from | Arguments | Reply the PROM accepts | L1 handler (ARM L1 1.62.1) | Cost if silent | Grade |
|---|---|---|---|---|---|---|---|
| 1 | `0x100b` PROM version | slot 95, `0xffa90e60` | ints 1 and the two PROM version bytes (count byte 3) | none: the real L1 sends no frame; a status 0, count 0 frame is accepted (`0xffa82270` with no arguments) | `0xcb474` | 3.0 s + tail | established (PROM, L1 silence per sysco) |
| 2 | `0x0006` DIMM SPD, 16 times | slot 97, `0xffa78100` > `0xffa77bb0` > `0xffa7bd60` > `0xffa85470` > `0xffa84680` > `0xffa843f0` | device id, 4, 0, 48; ids bank-major: 8,16,9,17 (bank 0), 10,18,11,19, 12,20,13,21, 14,22,15,23 | status 0, count 2: int (bytes left), raw block of 48 SPD bytes; any negative status or other count marks the slot empty, -107 included | `0xc9658` | 3.0 s + tail each | established |
| 3 | `0x0003` rack, bay, type | after each bank's four reads, `0xffa76290` > `0xffa80210` > `0xffa7d510` > `0xffa7d1f0` > `0xffa7ca10`; also `0xffa6f000` and the name formatter `0xffaac4b0`; while the answer is not cached | none | status 0, count 2: int `rack << 6 \| bay`, int type character (upper case is lowered by the PROM) | `0xc8bb8` | 3.0 s + tail, not cached | established |
| 4 | `0x000e` slab | `0xffa76290` > `0xffa802f0` > `0xffa7d950` > `0xffa7ce90`, once per bank until it succeeds; also `0xffa7d510` for the type letters `l`, `b`, `{`, `f` (the fold to `c` when the slab is 0 or -1) | none | status 0, count 1: int slab (255 is read as failure) | `0xca214` | 3.0 s + tail, not cached | established |
| 5 | `0x0013` slot | `0xffa6f000` > `0xffaac4b0` > `0xffa80270` > `0xffa7d760` > `0xffa7cbe0` | none | status 0, count 2: ints (slot, type character) | `0xca2f8` | 3.0 s + tail, not cached | established (reached); order against 3 and 4 unknown |
| 6 | `0x0006` id 1, selector 2: node board area | only for a type letter `o` (EEPROM read repeated up to 10 times in `0xffa7d1f0`); slot 99's board builder `0xffaa1ea0` > `0xffaa1310` > `0xffaeccd0` > `0xffa84fd0`; I/O discovery `0xffaf1ee0` | 1, 2, 0, 64, then offsets 64, 128 ... until bytes-left is 0 | board area as in [the I/O request section](l1-requests.md#request-0x0006-in-io-discovery); any negative status prints "Could not retrieve EEPROM info" and goes on | `0xc9658` | 3.0 s + tail | established for the sites; for a memory-less stand-in after slot 81 through slot 9 (see above); for one with memory the object in its RAM was not read |
| 7 | `0x0010` processor presence | slot 99, `0xffaa1ea0` > `0xffae8660` > `0xffae8250` | none | status 0 (bytes 0 to 3), then from byte 5: int nodes (at most 4), int CPUs (at most 16), then per node int presence mask, int enable mask; the count byte 4 is not tested | `0xca5f4` | 3.0 s + tail | established (parser); L1 layout inferred |
| 8 | `0x100b` again, target `0x4ffff000` | slot 91, `0xffaad720` > `0xffa91260` > `0xffa91060`: needs bit 2 of the word clear (the word of whichever node slot 91 runs for) **and** the brick check `0xffab2e60` to pass (bit 13 of `0x8_01c0_0128` of that node set); a stand-in with plain-storage zeros stops at the check and never sends it | same as row 1 | same as row 1 | `0xcb474` | 3.0 s + tail | established (site and both conditions); the L1 sees a second `0x100b` only for a node with a brick |
| 9 | `0x1005` display text | the failure routine, when the failing request's object can open another slot (flag bit 2, see above), and the bank-hole check `0xffa764a0` (`<name>:ERR d8`, code `0xd8`, also fatal text on the console) | one string | status 0, count 0 | `0xcaeb4` | 3.0 s + tail | established (sites) |

Before slot 81 the traffic is rows 1 to 5; after it, for a memory-less stand-in, the new object re-asks the identity requests (rows 3 to 5) and
reaches rows 6 and 7 (slot 99) and, with the I/O set-up, row 8. A stub that answers every row at once adds no 3 s wait to A's boot.
Row 9 needs care. The failure routine sends `<name>:ERR 8d` while the object's display flag (bit 6) is set, and clears it only after the
send returns. On the scratch object (before slot 81) the failing request still holds its slot and the open is refused, so nothing goes out.
On an object with flag bit 2 the open succeeds on the next free slot, a silent L1 fails that display request too, and the failure re-enters
the routine with the flag still set: one more send per free slot (slots 9 to `0x13`) until none is left, up to eleven extra waits of 3.3 s
(established from the code; not run). The bank-hole check `0xffa764a0` and the I/O code also call the routine with codes other than `0x8d`;
each has the same display send.

**What the 16 DIMM reads give the PROM.** "No DIMM": status -104 (`ff ff ff 98`), count 0, six payload bytes, in every one of the 16
(the L1 answers the ids 14, 15, 22, 23 and every unpopulated slot that way). The PROM then has bank mask 0 in all four banks, every bank
density bits 7, `0xffa788b0` returns 0, slot 97 calls `0xffa0afd0`, which reads the stand-in's `SCRATCH1` through the vector
read and writes it back with bit 58 set (`& 0xfbff...` then `| 0x0400000000000000`), and skips `0xffa782c0` and `0xffa73590`.
Slot 5 then repeats the zero test, sets flag `0x2000000` in A's entry and calls `0xffa0afd0` again. Nothing is fatal and
nothing needs a retry: the memory-less path is the same code as a node with no DIMMs. (Established.) With DIMMs present, an
SPD set that leaves a hole between banks, or mixes `tRCD` between DIMMs, ends in `0xffa764a0`, `0xffa7b410` and the node-die routine with the
stand-in's NASID, which does not park A (the park needs the local node; see below); the boards of a stand-in must still be
filled contiguously because the bank mask check prints the fatal text first.

### Time, retries, failure (established)

- **Wait.** `0xffa82c10` = `0xffa82a10` with 3,000,000, polled by `0xffa82730`: it calls the receiver `0xffa87830` and compares `0xffa0da70`
  (microseconds) against the value taken after the send. `0xffa0da70` is A's own RTC at `0x1_101c_0000` times a period in
  nanoseconds, `((0x1_1006_0280 >> 4) & 0x3ff) * 10 + 10` (`0xffa0da00`; 50 ns after the slot-36 write of 4 into that field), divided by
  1000. **If A's RTC does not advance, no wait ever ends.** That is the one reason found in the code for a receive wait that
  outlasts its 3 s (inferred as the cause of the run noted above: the run's RTC behaviour was not looked at).
- **Retries.** None for the wait: one send, one wait. The send alone is retried when it was only partly accepted (status -26): up to 50
  attempts in all (49 retries), 500 us apart, then -26. The DIMM caller `0xffa7bd60` does not repeat a failed slot, and the identity callers repeat only on
  a later call (the answer is cached only when it succeeded: `0xffa81630`). The one loop is the type `o` EEPROM read, 11 attempts. A simulator CPU signature makes `0xffa82a10` return -24 at once without sending (and
  without the die routine) and shifts the RTC reading left by 7 in `0xffa0da70`; neither applies to an emulated real CPU id.
- **On expiry** (`-24`): `0xffa82a10` calls the die routine `0xffad2cb0(nasid, 0x8d)`. For the stand-in it (a) sends the display
  text `<name>:ERR 8d` if the open succeeds (row 9; refused on the scratch object), then clears the display flag, (b) for k = 0 to 3 writes `(old << 8) | 0x8d` to `0x1_5003_1500 + 16 * k` of
  the stand-in and two 16-bit stores of the code (with bits 5 and 6 added on one of them) into its junk-bus windows `0xf_fed0_0000` to `0xf_fed3_0000` (`0xffa0e0d0`), (c) calls class method `+0xf8` (`0xffa0e880`) four times, with bit `0x1a + k`: it polls `0x1_101d_0208` until bit 0 reads 0 (1 s limit, so a
  register that never clears costs 4 s per failure), clears that bit of `0x1_5003_1550`, and writes 0 to `0x1_101d_0200`, (d) sets bit 39 of its `SCRATCH1` `0x1_101d_0080` (`0xffa0aee0`), (e) writes `0x1_0001_0000_0000` to its
  `0x1_2000_0000`, clears bits 29:26 of its `0x1_5003_1550`, and (f) waits 300,000 us (`0xffa9fc70`). It returns; only for A's own NASID
  and slice does it end in the park. Total per silent request about 3.3 s of A's RTC. (Bit 39 of `SCRATCH1` is what makes the stand-in
  read as memory-less afterwards: `0xffa99b80`.)
- **Receive path.** `0xffa87830` reads the stand-in's `SCRATCH2` at the top of every call (parse state in bits 41:39, count in 49:42), takes
  the UART lock, reads line status `+0x28` and the byte at `+0x00` until no byte is ready, then drops the lock. It returns -24 only
  through the wait above.

### A node with no processor: where the store to `0x1_2000_0000` comes from

Question from an emulator run: a second node with no processors made the model refuse an 8-byte store of `0x1_0001_0000_0000` at offset `0x1_2000_0000` of that node's SHub (global window, `0x8000_0009_2000_0000 | nasid << 38`,
logged as "PAL reported a fault"), and the run ended. Same image and method as above; nothing was run. Established unless marked.

- **Why the node is "headless".** A node with no processor never runs SAL_A or its own SAL_B, so it never publishes `SCRATCH1` bits 55:54. The PROM on the booted node claims it (flag `0x10000`) and, in the early-init walk (progress 35), calls
  SHub class slot 5 (`0xffacc6e0`) on it, which prints "Initializing headless node %I". A node with processors runs its own PROM and is not claimed: the run that gave node 1 two processors did not print the line.
- **What slot 5 sends first.** In order: class slot `0x120` (register set-up), slot `0x2f8` (`0xffa1ef70`, a jump to `sysctl_init` `0xffa1f430`, whose remote branch sends the `0x100b` PROM-version request to the node's L1, row 1 of the table above), slot `0x2a8`,
  slot `0x308`, the memory step `0xffa788b0` and the later slots. The first request that can time out is therefore the `0x100b`, which the real L1 never answers, so after 3,000,000 ticks `0xffa82a10` runs the die routine for the node's NASID.
- **The store.** The die routine ends in `0xffa9fc70(nasid, 0, 0)`, which writes `0x1_0001_0000_0000` to `0x1_2000_0000` through the direct global window of that NASID, clears bits 29:26 of `0x1_5003_1550`, and returns after 300,000 us because the node is not
  the local one. That is the direct form. The write the run logged was a direct store (a bus error on a store at the node's own window, not a vector write at the booted node's registers), so it is this path or the flash code, and the flash code does not run at boot.
  The same value is also stored at progress 29 for every claimed node by the route install (`0xffa5e880`, call at `0xffa5f82c`, with the route word, so as a **vector** write); a model that implements the vector path to the target must accept that one too.
- **No fault is reported.** `SH_CRB_MESSAGE_CONTROL` has no reset or fault meaning in any source held ([l1-requests.md](l1-requests.md)); the PROM prints nothing for the store. "PAL reported a fault" is the model's own text for an offset it does not decode. SAL_A's "PAL early self-test failed" store is the
  same value in the local window `0x81_2000_0000`, but it needs a processor on the node, which this node lacks.
- **What the model must do.** Accept the 8-byte store (and the reads and writes in the die routine's list: [the TIO page, section 8](../../../devices/tio/prom-access-shub1.md#8-the-0x1_5003_15xx-block-at-a-tios-nasid-the-node-die-routine-not-a-peer), which are the same accesses against a SHub), or answer the `0x100b`
  so the die routine never runs (inferred).
- **To tell the two causes apart (unknown which ran).** The die routine first rewrites `0x1_5003_1500 + 0x10 k`, k = 0 to 3, with a low byte of `0x8d`, and stores `0x8d` to the node's LED words (`0xf_fed0_0000`, `0xf_fed2_0000`); a log of the node's stores shows those four writes
  before the `0x1_2000_0000` one if the die routine ran. Without them the direct store came from another caller.

### The lock the spin takes (established)

Each receiver call starts with `0xffa8d630` > class method `+0x238` (`0xffa93cd0`) and ends with `+0x240` (`0xffa93d80`). **The bit is
bit 6** of the stand-in's `0x1_5003_1540`, reached in the global window (`0x8000000950031540 | nasid << 38`; `0xffa0f1a0(obj, 6, 10,000,000)`
through class slot `+0xd8`, release `0xffa0f650` through slot `+0xf0`). Acquire: read the word and spin while bit 6 is set (the first read at `0xffa0f240`; limit 10 s,
after which `0xffa93cd0` clears the bit by force and retries); take the spin lock by reading `0x1_101d_0188` until bit 0 reads 0 (limit 1 s); read the word again
(the second read, `0xffa0f300`); if bit 6 is still clear write it set; write 0 to `0x1_101d_0180`; try again if it was set. Release:
the same spin lock, read, write with bit 6 cleared, write 0 to `0x1_101d_0180`. The bits 17 (the latch) and 2 of the same word belong to other callers.
Plain storage for `0x1_5003_1540`, a read of `0x1_101d_0188` that returns 0 and a write sink at `0x1_101d_0180` satisfy all of it.

### Contract for a stub L1 behind the stand-in's UART

| Row | What the stub does | Grade |
|---|---|---|
| UART | 16550-style registers at `0xf_fed4_0000 | nasid << 38`, 8-byte stride: line status `+0x28` bit 6 set within 100 ms of reset and bit 5 set (transmit empty), bit 0 set only while a reply byte is waiting; data `+0x00`; the PROM's divisor, line-control, modem, FIFO and scratch writes need only storage | established (PROM side) |
| Frames | HDLC-style byte stuffing, FCS-16 residue `0xf0b8`, payload at most 127 bytes ([l1-requests.md](l1-requests.md#conventions-used-below)); answer each complete request frame with one frame whose first payload byte is `0x20 | n`, n being the request's header byte (`5 + slice` before slot 81, 9 or higher after) | established |
| Request 1, `0x100b` | send nothing (what the real L1 does), accepting a 3.3 s cost in A's RTC; or answer `20+n 00 00 00 00 00` (status 0, count 0) to skip it | established (both accepted by the PROM) |
| Rows 3, 4, 5 | answer at once with the node's identity words: they are asked repeatedly until one succeeds, and the answer is cached afterwards. A negative status or wrong count fails the request (-33 for a wrong count, -32 for a wrong tag) | established |
| Row 2 | "No DIMM": six bytes `20+n ff ff ff 98 00`, sixteen times, any time. An SPD image: status 0, count 2, int `256 - 48 = 208` and a 48-byte raw block with a valid checksum in byte 63 (sysco), equal `tRCD` across DIMMs, banks filled in order | established |
| Rows 6 to 9 | sent after slot 81 on header byte 9 (the reply must carry `0x20 \| 9`): `0x0006` id 1 selector 2 gets a board area or status -104, `0x0010` the layout above, `0x100b` silence or `20+n 00 00 00 00 00`, `0x1005` status 0 | established (what the PROM accepts); L1 side inferred |
| Timing | the PROM's RTC must run: A's `0x1_101c_0000` and the period field of `0x1_1006_0280`, or the 3 s waits never end | established (code); inferred as the cause of the run above |
| Registers on the stand-in | `SCRATCH2` and `SCRATCH1` read back what was written; `0x1_5003_1540` and `0x1_5003_1550` plain storage; `0x1_101d_0188` reads bit 0 clear; `0x1_101d_0208` reads 0 (the `obj`-form lock tests bit 0 only, the local-window lock needs the whole word 0, see the bit 2 section); `0x1_101d_0180` and `0x1_101d_0200` write sinks; the die-routine writes of row (b) to (e) above need storage | established |
| RAM pointer | `0x8000_0030_0100_0038 \| nasid << 38` must read 0 (or be unmapped-safe): `0xffa7fcb0` takes the node's RAM object when that word is non-zero and the node does not read as memory-less | established |
| Unexpected | a request frame the PROM never sends (any code outside rows 1 to 9) is a finding, not something to answer; a second `0x100b` (row 8, only for a node with a brick) and a `0x1005` (row 9) are expected | inferred |


## Contract rows: the scrub stores, the clock and the atomics

Same image and method as [the scrub and clock section of boot-sequence.md](boot-sequence.md#the-icc-underflow-workaround-stores-and-the-clock-distribution-sal-504-read-2026-11-22), which has the reading behind each row. Ghidra decompile and an `ia64-linux-gnu-objdump` listing; nothing was run. Rows say what A (the node running the PROM that reaches a neighbour) does and what it expects back. A stand-in is a claimed node whose registers are plain storage (S1).

| # | Item | What A does | What A expects back, and what a stand-in must do | Grade |
|---|---|---|---|---|
| 1 | The 20 zero stores (`0xffae3160`, port up only) | 8-byte stores of 0, 128 bytes apart, ending at the top of the first 16 GiB of node `nasid ^ 0x400` (memory space, bits 37:36 = 3; NASID 0: `0x1_0033_ffff_f600` to `0x1_0033_ffff_ff80`), routed out of A's lowest up NI port by A's `SH_PI_GLOBAL_TABLE[8]` entry | Nothing is read back from them. With `cpuid[2]` = `0xaeeeeeee8badbeef` the stores (and the delays) are skipped, the register writes and error clears still run; with `n` = 0 only the stores are skipped. The neighbour need not answer; no node `nasid ^ 0x400` exists to answer. They are not writes to the neighbour's registers: a neighbour that stores them (a plain-storage stand-in whose window covers that NASID) changes nothing the PROM reads | established (stores, routing entry, no readback); inferred (that no node owns the target); unknown (what hardware does with them) |
| 2 | CRB words after the stores (`0xffa24810`) | Write `0x1_2005_0300` = `0x8000_0000_0000_0000 \| (0x20 + i)`, read `0x1_2006_0100`, `0x1_2006_0180`, `0x1_2006_0200`, repeat until two passes agree, for i = 0 to 31 | Any stable value ends the loop. Bit 4 of the third word marks entry i in a RAM word that later CRB checks skip; zero everywhere is the idle answer | established |
| 3 | Clock set-up of a claimed node (class slot 36, `0xffa96180`) | Global-window writes: `0x1_1006_0280` = `0x1_0000_0041` (period 50 ns, own clock, counter enabled), `0x1_101c_0000` = 0 | No clock register is read back at this point (slot 36 does read `0x1_2000_0000` and `SHUB_ID`, [prom-reset.md](../../../devices/shub/prom-reset.md)). A stand-in that models a counter must start it here, at 20 MHz | established |
| 4 | Clock distribution (board walk, partition master) | For each other node: `0x1_1006_0280` rewritten (slave: bits 33:32 = 0 or 2, bit 0 clear; or `0x1_0000_0041` if the node has no upstream connection byte), then `0x1_101c_0000` = `T`, A's own counter value read just before. 5 microseconds on A's RTC later, `0x1_101c_0000` read for every NASID in the table | Each value must be **greater than `T`**. Not greater: for an even NASID the node's hub components get status 211 and a cleared enable bit, and A prints `ERROR: RTC is not advancing on` plus the link or board; for an odd NASID only `%I: clock is bad`. A stand-in's counter must therefore run after it was loaded with `T` whatever its control register holds, 20 MHz. This is the SHub 1 class; a TIO reads its counter at `0x8_901c_0000` and a router through register `0x4000002008` (class tables, [boot-sequence.md](boot-sequence.md#the-icc-underflow-workaround-stores-and-the-clock-distribution-sal-504-read-2026-11-22)), and the odd-NASID check reads those | established (code, SHub 1 class); inferred (that slave mode is driven by the network clock, what the status does later; the TIO and router set-up not read) |
| 5 | Which RTC bounds A's waits | A's own `0x8000_0081_101c_0000` and its own period; the 3,000,000 microsecond L1 request limit, the 240 s tree-barrier progress check and every delay | A's own counter must advance 20,000,000 ticks per second after the reset-entry write. The neighbour's counter plays no part, and the ITC is not used | established |
| 6 | A neighbour that runs its own PROM | The same code on B: every delay polls B's `0x1_101c_0000` until it passes the start value | The counter must have been enabled by B's own reset entry (`0x1_0000_0041`) or by A's row 3 write; the control register's reset value `0x1_0000_0000` (inferred) does not count. A counter that does not advance hangs B's first delay | established (code); inferred (reset value) |
| 7 | The node lock (`0xffa0f1a0`, `0xffa0f650`) | Plain 8-byte accesses through the global window: read the lock word `0x1_5003_1540`; if the bit is set, spin (optional deadline in microseconds of A's RTC); else wait until bit 0 of `0x1_101d_0188` reads 0 (up to 1 s; the -9 on timeout is ignored), read the lock word again, store it with the bit set if still clear, write 0 to `0x1_101d_0180`; release clears the bit the same way. `0x1_101d_0188` and `0x1_101d_0180` go through the [vector request](../../../devices/router_nl4/node-access.md#shub-1-sal-504-the-vector-request-as-the-image-sends-it) engine when the node object's route word is non-zero. No deadline applies on the path where the second read finds the bit set (it retries) | The lock word is read back as written. Bit 0 of `0x1_101d_0188` must read 0 when free. A plain register file satisfies it. Whether a read of `0x1_101d_0188` sets anything in hardware is unknown | established (code); unknown (hardware side effect) |
| 8 | Barrier flags (tree barrier, global barrier) | Plain 8-byte stores and polls of `0x1_5003_13f0`, `13d0`, `1570`, `1580` (tree) and bit 17 of `SCRATCH1` (global), by vector request or global window | The value written is read back by the owner; no read-modify-write is atomic across nodes (each node only changes its own word) | established |
| 9 | Fetch-op (AMO, address space 2) | None found in the lock, the barriers, the latch `0xffa1a6d0` or the board walk. No fetch-increment, fetch-clear, AND or OR operation, and no uncached-versus-fetch-op distinction, is used by these sites; there is nothing a stand-in must answer for them | A scan of the 64-bit `movl` immediates in `0xffa00000` to `0xffba0000` (PROM and SAL_B) for an address with bit 63 and bits 37:36 = 2 found one: `0xffb033a0`, a word handler of a stack machine (operand stack at `+0x410`, depth at `+0x510`, 32 entries; descriptor `0xffc4ce80`, table entry `0xffc4dcb0`, slot 98 of the table at `0xffc4d9a0`) that pops an address, ANDs `0x7fffffcfffffffff` and ORs `0x8000_0020_0000_0000`. Its dispatcher was not found. Two other `0x20_0000_0000` immediates (`0xffb23fa6`, ORed with a NASID shifted by 35, and `0xffb2fe06`, a compare) were not traced. Ordinary-memory atomics exist (`fetchadd8` at `0xffb0fcd0`, `0xffb0fd80`, `0xffb0fd90`, `0xffb0fe40`, a ticket lock; `cmpxchg4` at `0xffa14ae0`, `0xffa14b20`, `0xffa14b80`; `cmpxchg8` at `0xffae7a20`); none was traced to fetch-op space | inferred (a scan is not a proof: an address built by shifts would be missed); the Linux AMO encodings are in [address-map.md](../../../platforms/sn2/address-map.md#amo-space-as--2) |

## NUMAlink 3 router (part `0x3017`): what the PROM accepts and does to one

Read in the SHub 1 image (`shub1snprom.bin`, sha256 `51ccf9ad...`) from an `ia64-linux-gnu-objdump -D` listing of the whole
image (base `0xffa00000`) and, for the SAL runtime component, of the inflated ELF (gzip stream at image offset `0x252000`).
Every address, immediate and "no other" statement below is from those listings; Ghidra was used only to find routines. The
runtime ELF carries symbol names, which name the PROM's anonymous routines. Nothing was run and no hardware was read, so
every row is established.

### Which part numbers are accepted (established)

- A router is never recognised by a test of its own. Each object found by the crawl is read once at `0x1_0000_0000`
  through the vector read helper `0xffa0bd20` (register 0: part number bits 27:12, revision 31:28). `chipset_init_chip`
  (`0xffa0f8c0`) stores both and calls the classifier `0xffa0f7e0`, which is table-driven: it walks the zero-terminated
  array of four type tables at `0xffbd8a18` (`0xffbd7c18`, `0xffbd7f98`, `0xffbd8318`, `0xffbd8698`) and stores the first
  table whose match method returns 1; if none does it returns 0. The classifier has twelve direct callers (`0xffa0f9cc`,
  `0xffa0fb6c`, `0xffa20dfc`, `0xffa44fac`, `0xffa46bcc`, `0xffa5c3fc`, `0xffa7c83c`, `0xffa8d55c`, `0xffa8d5dc`, `0xffa8d68c`,
  `0xffae0d5c`, and `0xffb0935c` in the node-id setter `0xffb09210`).
- Each match method loads the 16-bit part number and compares it with one immediate, then returns 1 or 0. The "compare at"
  addresses below are the immediate loads; each `cmp4` is in the next bundle (for example `0xffa948dc` loads, `0xffa948e0` compares):

  | Type table | Match | Part | Name |
  |---|---|---|---|
  | `0xffbd7c18` | `0xffa959a0` (compare at `0xffa959ac`) | `0x4363` (17251) | "SHub" |
  | `0xffbd7f98` | `0xffa948d0` (`0xffa948dc`) | `0x3017` (12311) | "NL3router" (`0xffa948b0`, string `0xffbb49e8`) |
  | `0xffbd8318` | `0xffa949e0` (`0xffa949ec`) | `0x239` (569) | "NL4router" (`0xffa949c0`) |
  | `0xffbd8698` | `0xffa97ce0` (`0xffa97cec`) | `0x4422` (17442) | "TIO" |

  So `0x3017` is the NUMAlink 3 router and `0x239` the NUMAlink 4 router: those two are the only router part numbers the
  image accepts. Any other value classifies as nothing (`boot-sequence.md` and `node-bringup.md` record what the callers do
  with the zero). The SAL runtime has the same four-way split: `nl3r_name` (`0xee80`, runtime offset), `nl3r_probe`
  (`0xeea0`, compare at `0xeeac` with 12311), `nl4r_probe` (compare `0xefbc` with 569), `shub_probe` (`0xfb4c`) and the TIO
  probe (`0x10ccc`), reached through `find_chipfunc` (`0x11550`) and the tables `chipfunc_nl3r` (`0xa1f50`), `chipfunc_nl4r`,
  `chipfunc_shub`, `chipfunc_tio`.
- The only other reader of the array is `0xffad0c26`, the monitor listing "Supported chips:" (names only).
- Immediate compares of the same constants outside the match methods, all found by searching the listing for `12311` and
  `569` (decimal) and `0x3017` and `0x239` (hex, `movl` forms; none): for `0x3017` `0xffa5211c` (in `0xffa517b0`, the
  partition meta-router set-up, string "intcon_pttn_meta_routers"): a neighbour whose part is not `0x3017` has bit 3 of the
  halfword at record `+104` set and the routine branches to `0xffa51af0`; `0xffa5a44c` (in `0xffa59030`, the route search):
  a record whose part (`+0x32`) is `0x3017` takes the branch to `0xffa599c0`; `0xffaa0ac6` (in `0xffaa0a30`, the klconfig
  record builder): the router's id field is stored from a different source for `0x3017`; `0xffb0f896` (in `0xffb0f840`, the
  operator command that prints router link status, below): any other part prints "Destination must be a router." and
  stops, so an NL4 router is refused by it; `0xffa5ef00`, `0xffa5ef10`, `0xffa5f300`, `0xffa5f306` (in `0xffa5e880`): the
  V0/V1 bits (bits 4 and 12, [global-config.md](../../../devices/router_nl4/global-config.md#the-terminal-hop-values-0-and-4)) of the table words for a neighbour on NI port 0 or 1 that is
  an NL3 router. Those four write the `0x1_5002_xxxx` tables of the object being distributed, which can be a neighbour node and not
  only the local one; they are not router accesses. For `0x239`:
  `0xffa5368c`, `0xffa53916` (in `0xffa53650`), `0xffa5b6b0` (distribution `0xffa5b5d0`), `0xffa5c11c`, `0xffa5c5a6`,
  `0xffa5c60c` (route programmer `0xffa5c0f0`) and `0xffa5cd4c` (in `0xffa5c910`).
- The listing has no other immediate 12311, 569, 17251 or 17442 in the boot routines (`0xffa00000` to `0xffb10000`); the
  further hits above `0xffc00000` (`0xffc35f20` to `0xffc35fc0`, `0xffdfe4d0`, `0xffeaf4d0`, `0xfff617d0`) fall in the packed
  components and strings that objdump decodes as code.

### NL3 methods that reach the router (established as code; names from the runtime)

Slot offsets are byte offsets in the type table (`0xffbd7f98`); the table is a pointer to a function descriptor per slot, as
for the other chips. A slot holding the null stub `0xffa1a600` is not listed. Register numbers are the third argument of the
vector helpers (`0xffa0bd20` read, `0xffa0c560` write) with no bit 38, which the NL4 routines add. A **port block** is
`((p+1) & 0xe) << 15 | ((p+1) & 1) << 11` for port `p` = 1 to 8, that is `0x10000`, `0x10800`, `0x20000`, `0x20800`,
`0x30000`, `0x30800`, `0x40000`, `0x40800`, the layout [the router page](../../../devices/router_nl4/README.md#how-software-reaches-the-router)
records from the public header. Register names are those of the PROM's own
[NUMAlink 3 register table](../../../devices/router_nl3/README.md), which also gives the field positions (established).
In the table's terms, `0x10` bits 11:8 are `GLOB_ID`, `0x20` bits 4:1 are `GLOBAL_CLOCK_SEL`, the "advertisement
register" `0x100` is `SCRATCH_REG0`, the lock pair `0x518` and `0x118` is `SCRATCH_REG3_SZ` and `SCRATCH_REG3`, `0x50`
is `JBUS_CONTROL` and `0x240` to `0x278` are `JBUS1_0` to `JBUS1_7`. That reading `0x518` sets the bit is **inferred**
from its use as a lock and its name. **Inferred** for the purpose given in the last column.

| Slot | Entry | Runtime name | Router accesses |
|---|---|---|---|
| `0x0`, `0x8` | `0xffa948b0`, `0xffa948d0` | `nl3r_name`, `nl3r_probe` | none |
| `0xc8` | `0xffa9a4a0` | `nl3r_lock` | poll-read `0x518` (through `0xffa0ad80`) until bit 0 reads 0 or the argument timeout expires (-9); callers pass 10 s (`0x989680`) or 0 |
| `0xd0` | `0xffa9a4f0` | `nl3r_unlock` | write 0 to `0x118` |
| `0x108` | `0xffa9a550` | `nl3r_set_nasid` | read `0x10` (`PROT_CONF`), replace bits 11:8 with `(id >> 7) & 0xf`, write back |
| `0x148` | `0xffa9a660` | `nl3r_clock_port` | read `0x20` (`GLOBAL_PARMS0`), return bits 4:1 |
| `0x168` | `0xffa94900` | `nl3r_advert_read` | read `0x100` ("advertisement register" in the PROM's own error text) |
| `0x170` | `0xffa94960` | `nl3r_advert_write` | write `0x100` |
| `0x178`, `0x180`, `0x188`, `0x190` | `0xffa64280`, `0xffa64290`, `0xffa642a0`, `0xffa642b0` | | none: return 256, 16, 8 (ports), 2 (type code) |
| `0x198` | `0xffa66440` | `nl3r_latency` | none: returns 3 for argument 2, else 255 |
| `0x1a0` | `0xffa642c0` | | none: bits 55:52 of the register 0 word minus 1, the port the request entered by (NL4: bits 43:40) |
| `0x1a8` | `0xffa642e0` | | read port block `+0x8` (`PORT_STATUS_ERROR`) (block number = argument + 2, argument 0-based); returns the low byte and bits 15:8 |
| `0x1c0` | `0xffa643c0` (body `0xffa63bb0`) | | first contact, see below |
| `0x1c8` | `0xffa64570` | | for ports 1 to 8 (loop variable p, block number p + 1): write `+0x8` of the block with `0x4000000000` and read it back; with bit 31 of the flag argument set it first reads `0x10` |
| `0x1d0` | `0xffa64940` | | none: edits the PROM's own route table (nibble get and set, `0xffa0cec0`, `0xffa0cf20`) |
| `0x1d8` | `0xffa64d10` | | the table writer, see below |
| `0x1e0` | `0xffa65a10` | | write port block `+0x200 + 8 * (entry mod 128)` for one port (argument + 2 is the block number, so the argument is 0-based) and entry |
| `0x1e8` | `0xffa65b80` | | reads (diagnostic print): `+0x200 + 8 * i` for i = 0 to 127, twice, then `+0x100 + 8 * j` for j = 0 to 15, in each of the 8 port blocks |
| `0x1f0` | `0xffa66040` | | under the lock: bit 0 of the flag argument read-modify-writes `0x10` (set or clear a mask), bit 1 does the same to `+0x18` (`PORT_RESET_MASK`) of each port in a mask |
| `0x208` to `0x258` | `0xffa924b0` to `0xffa940c0` | `sc_uart_*` | none of the vector helpers: these are the system-controller UART routines, identical to the SHub's, with a direct local-register branch and a branch for "vector mode" (bit 5 of the controller object's flag at `+0x50`) that reaches the router through slots `0x260` to `0x268` |
| `0x260` | `0xffa8cc10` | `sc_nl3r_dev_reg` | returns 0 |
| `0x268` | `0xffa8cc20` | `sc_nl3r_dev_reg_offset` | maps UART register index `i` to router offset `0x240 + 8 * i` (NL4: `0x30 + 8 * (i xor 1)`) |
| `0x280` | `0xffa8cc40` | `sc_nl3r_uart_divisor` | returns 13 |
| `0x298` | `0xffa912d0` | `sc_nl3r_sim_data` | read `0x50000` and fill a record of fixed constants (16, 18, 26, 28, 114, 2048) from it |
| `0x330` | `0xffaaa4e0` | `nl3r_config_global` | when its port argument is non-zero: read `0x20`, replace bits 4:1 with `port - 1`, write back; then `0xffa16750`, a memset wrapper that zero-fills 88 bytes at `nasid << 38 + 0x3000000000 +` an offset (not a router access) |
| `0x338` | `0xffaaa740` | `nl3r_config_port` | one read of port block `+0x88` (`ERROR_CLEAR`) (block number = argument + 1, argument 1-based); the value is discarded. A read that clears is possible and not shown |

The NL3 table has no entry at slot `0x328`: the NL4 `nl4r_init_global` is not called for an NL3 router. The slots
`0x208` to `0x258` are shared with the SHub table by address; the vector branch of the UART routines uses
the register map of slot `0x268`, so an NL3 router's controller UART is at `0x240` to `0x278` (eight registers, index 0 to
7; the framing layer `0xffa8d720`, `0xffa8d870`, `0xffa8daa0`, `0xffa8dff0` and `0xffa8e290` uses indexes 0 to 3, as for NL4,
and `0xffa918c0`, `0xffa91c20`, `0xffa91d60` and `0xffa91f90` use others, not decoded).

The framing layer is shared and reaches every chip through slot `0x268`, so its use of each index holds for NL3
(**established** from the SHub 1 image; a Bx2 or 3700 runs the same code):

| Index | NL3 offset | Use | Read at |
|---|---|---|---|
| 0 | `0x240` | transmit data, one 8-byte word | `0xffa8d7d0` to `0xffa8d84c` |
| 1 | `0x248` | transmit status; the writer waits while bit 0 is set | `0xffa8d8f0` to `0xffa8da4c` |
| 2 | `0x250` | receive data, one 8-byte word | `0xffa8dbc6` to `0xffa8dc0c`, `0xffa8e0bc` |
| 3 | `0x258` | receive status; bit 0 set means a word is waiting, and writing 0 takes it | `0xffa8db0c`, `0xffa8de96` to `0xffa8deec` |

`sc_nl3r_sim_data` reads `0x50000` once and builds its record from the low 24 bits `v` (**established**, `0xffa912d0`):
word 0 is `(v >> 2) + 1`, word 1 is 16, 18, 26 or 28 as `v & 3` is 0 to 3, and the other words are constants (114 at
bytes 8 and 12, 0 at 16 and 20, -1 at 24, 2048 at 28). A failed read returns the error and fills nothing. What the
register is in silicon is **unknown**.

The PROM's table gives the layouts of `+0x8` and `+0x88` and of the two routing tables
([Status, port errors and routing tables](../../../devices/router_nl3/README.md#status-port-errors-and-routing-tables),
established). The two counts slot `0x1a8` returns are the SN and CB error counts, and the `0x4000000000` that slot
`0x1c8` writes is `POWER_NOT_OK`. The Origin 300 router has the same part number and software reports revision 1 there
([its page](../../../devices/router_sn1/README.md)); that a 3700 R-brick's router reports it too is **inferred** from
the part number, and no 3700 register read is held. One difference between table and code: the table gives each
`JBUS1` register an 8-bit `DATA` field, while the framing layer moves 8-byte words through `0x240` and `0x250`.

**First contact, slot `0x1c0` (`0xffa63bb0`), in order.**

1. Read `0x100` (`0xffa94900`). Non-zero and the lock not taken here: return success without claiming (as the NL4
   `cache_advert`).
2. Zero: take the lock (`0xffa9a4a0`, timeout 0) and read `0x100` again, every 10 ms for up to 10 s while it stays zero
   and the lock was not obtained (the same wait as the NL4 `cache_advert`).
3. Still zero: `0xffa63930`: read-modify-write `0x20` (clear bit 52, bits 19:16 and the fields under `0xffeffffffff0fe01`,
   set bit 4); read-modify-write `0x28` (bits 31:12 cleared with bit 30 set, bits 11:8 := 7); for each of the 8 port blocks
   read-modify-write `+0x0` (low 10 bits := 400). Then read `0x50` into a word. The `0x100` word is built locally from it:
   bits 31:24 cleared (mask `0xffffffff00ffffff`), the module id (`0xffa80dd0`) in bits 63:32, the slot (`0xffa80f90`) in bits
   15:12, bit 19 set if `0xffaac160` returns non-zero, the slab (`0xffa81170`) in bits 18:16; written through `0xffa94960`;
   then unlock (write 0 to `0x118`). That the three requests go through the router's controller UART at `0x240` is **inferred**:
   those bodies were not read. Bit 31 and bits 30:24 are not set here; that pattern belongs to the table writer.

**The table writer, slot `0x1d8` (`0xffa64d10`).** For each port block (no lock held) the 128 entries at `+0x200 + 8 * i`
and the 16 entries at `+0x100 + 8 * j`: read, and write only when the value differs from the one built from the PROM's route
table (a flag argument that skips the read was not traced). Then lock (10 s timeout), read-modify-write `0x10` (set bit 13,
replace bits 11:8 and bit 12), read-modify-write `0x100` (bit 31 set, bits 30:24 replaced), unlock, and write `0x18` with a
word built from the PROM's per-port fields.

### Where each slot is called from (established for the dispatch sites)

The dispatch sites are `adds rX = slot` after the `[object + 0x20]` type-table load, followed by the descriptor load and
`br.call` through b6. Only routines in the `intcon` family appear, so an NL3 router is driven by the same generic code
as an NL4 router:

- `0x1c0` from `0xffa45a16` in `0xffa45780` (`discover_object`); `0x1a0` from `0xffa45b00` there, `0xffa46c50` in
  `0xffa46a50` (`intcon_chklink`) and `0xffa5c43c` in `0xffa5c0f0`; `0x1a8` from `0xffa46c96`, `0xffa46d80`, `0xffa46e50`, `0xffa46f30` in `0xffa46a50`;
  `0x1c8` from `0xffa45510` in `0xffa450e0`; `0x188` (port count), `0x178`, `0x180`, `0x190`, `0x198` from the crawl and
  the numbering routines.
- `0x1d8` from `0xffa5bf30` in the distribution `0xffa5b5d0`; `0x1e0` from `0xffa5c4f0` and `0xffa5c730` in the route
  programmer `0xffa5c0f0`; `0x1d0` from `0xffa54fd0`, `0xffa5531c`, `0xffa55a10` in `0xffa54b80`, and `0xffa5a366` in
  `0xffa59030`.
- `0x1f0` from `0xffa51650`, `0xffa516b0` in `0xffa51200` (the reset fences, string "intcon_pttn_erect_reset_fences") and
  `0xffa5272c`, `0xffa52780`, `0xffa52820`, `0xffa52880`, `0xffa52a40` in `0xffa517b0` (the meta-router set-up).
  The two calls in the reset-fence routine `0xffa51200` (listing read) pass a port mask held in `r38` with flag 1 (the first call, `0xffa51650`) and its complement with flag 2 (the second, `0xffa516b0`), with the same trailing arguments 3 and 255 in both; where `r38` comes from was not traced here. Flag 1 reaches the protection word and flag 2 each port's reset mask (the routine's own rule above); what each call sets or clears is the rule on [the R-brick page](../../../platforms/bricks/rbrick.md). The order of table distribution, clock set-up and fences on SHub 1 beyond these call sites was not traced (**unknown**).
- `0x168`, `0x170`, the advertisement register: `0xffa0affc`, `0xffa0b276`, `0xffa0b5e0`, `0xffa1a710`, `0xffa1a7d0`,
  `0xffa43f36`, `0xffa438ec`, `0xffa474b6`, `0xffa47b00`, `0xffa47eb6`, `0xffa480fc`, `0xffa5c020`, `0xffa605c6`,
  `0xffa637dc`, `0xffa99c06` and others; the strings are "Error: reading advertisement register". `0x108` from `0xffa97836`
  (`0xffa976e0`, the node-id install), `0xffa91c7c`, `0xffb09366`; `0x148` from `0xffa522c6` and `0xffaf0520`,
  `0xffaf07a0`.
- `0x330` and `0x338` from the board walk `0xffaedff0` (`0xffaee190`, `0xffaee2c6`).
- `0x298` from `0xffa7c840` and `0xffa8d1f0`; `0x268` and the UART routines from the controller framing layer above.
- The operator commands, which the boot does not run: the router link-status command `0xffb0f840` (register 0 at
  `0x1_0000_0000`, then for each port block read `+0x8`, `+0x20`, `+0x28`, print them, and write 0 to `+0x20` and
  `+0x28`, through the wrappers `0xffa0cd90` and `0xffa0ce00`), a vector dump `0xffb09620` (slot `0x1e8`), a node-id setter
  `0xffb09210` (slot `0x108`), and two commands that call the same wrappers (`0xffb089f0`, which prints "RdData: %y", and `0xffb08ad0`; where they get
  the register was not read).

### SAL runtime (what the operating system can make the firmware do to an NL3 router)

`chipfunc_nl3r` (runtime `0xa1f50`) binds only `nl3r_name`, `nl3r_probe`, `nl3r_lock` (`0x11ef0`, the same `0x518` poll),
`nl3r_unlock` (`0x11f40`, write 0 to `0x118`), `nl3r_advert_read` (`0xeed0`, `0x100`), `nl3r_latency`, the `sc_uart_*` set with
`sc_nl3r_dev_reg`, `sc_nl3r_dev_reg_offset` (`0x240 + 8 * i`), `sc_nl3r_uart_divisor` (13) and `sc_nl3r_sim_data`, and the
`nl3r_hwperf_*` set (slots `0x340` to `0x378`). Slots `0x108`, `0x148` and `0x170` point to `salruntime_chipfunc_unimplemented`,
as in the NL4 and SHub tables: `nl3r_set_nasid` (`0x11fa0`, `0x10` bits 11:8), `nl3r_clock_port` (`0x120b0`, `0x20` bits 4:1)
and `nl3r_advert_write` (`0xef30`) exist as code in the runtime but nothing references them. `nl3r_hwperf_acquire`, `_release` and
`_force_release` touch no register. `nl3r_hwperf_get_mmrs` (`0x1bb80`) and `_set_mmrs` (`0x1b950`) take their addresses
from the caller, but a validator (`0x1aeb0`) checks each against a table at runtime `0xa3f08` of 33 entries of 16 bytes (address, write-permit
flag): entry 0 is register 0 with flag 0 (readable, not writable) and entries 1 to 32 are, for each of the eight port blocks,
`+0x0`, `+0x8`, `+0x20` and `+0x28` (`0x10000` to `0x40828`) with flag 1. `set_mmrs` passes mode 1 and `get_mmrs` mode 0. Anything
else is refused. The runtime has none of the table-writing
routines. `salruntime_irouter_op` (`0xaff0`) is the system-controller channel (`sysctl_irtr_open`, `_send_chunk` and the
rest), not a router register access; as [the router README](../../../devices/router_nl4/README.md#how-software-reaches-the-router) says of `SN_SAL_IROUTER_OP`.

### What this settles, and what it does not

- **Answered.** `0x3017` is the NL3 router; `0x239` the NL4 router; no other router part is accepted. The PROM does much
  more than read the part number to an NL3 router: it reads the part, revision and (bits 55:52) the entry port from register 0, and reads and writes the global registers
  `0x10`, `0x18`, `0x20`, `0x28`, `0x50` (read), `0x100`, the lock pair `0x518` and `0x118`, the per-port blocks (`+0x0`, `+0x8`, `+0x18`, `+0x20`, `+0x28`
  in the operator command, `+0x88`, the two tables at `+0x100` and `+0x200`), `0x50000` and the controller UART at `0x240`.
  V0 and V1 are bits of the node's own tables, not router state.
- **Unknown without a capture or hardware.** The effect of any of those registers; what read-to-clear the `+0x88`
  and `+0x8` reads have; what an NL3 router returns at `0x50000`, which the register table does not list; reset values (no read before
  a write was looked for in the NL3 routines beyond the ones above). **Not read:** the bodies of `0xffa80dd0`, `0xffa80f90`,
  `0xffa81170` and `0xffaac160` beyond their call lists, the two operator commands `0xffb089f0` and `0xffb08ad0`, the UART
  routines `0xffa918c0` to `0xffa91f90` and the validator's use of its second column.
- **Not checked.** That the PROM is ever run on a system whose router reports `0x3017`: the classification is code, and no
  capture of a 3700 router's register 0 is held. Which router part a 3700 R-brick reports is unknown: the guide's "NUMAlink 3
  cable" (007-4579-001 pp.31 and 33) is the L1 control cable that carries USB signals, not the data link, and p.81 names
  NUMAlink 4 for the internal channel. A register 0 read from an R-brick would settle it.

## Sixteen modules on one router: the lock, the mailbox and the two stop codes

Image `shub1snprom.bin` (SHA-256 `51ccf9ad830b85ee6c88d6d73d2512322a86454e63db51c57454679283a34617`). The code facts were
read in it. The run facts are model output from a 16-module single-plane layout (model revision `42042fe331ae`, 32
vCPUs), not hardware evidence.

**The lock in `cache_advert` (`0xffa668b0`; established).** A node reads router register `0x1000` (`SCRATCH0`,
`0xffa94a10`) and goes on only while it reads 0. Each pass then makes one try at the lock (`0xffa9a6f0` with a timeout of
0: one vector read of `0x1038`, taken when bit 0 reads 0), reads `SCRATCH0` again, and waits 10,000 us. The limit is
10,000,000 us of the node's own real-time clock, counted from that node's first pass. On expiry it prints
`cache_advert: timed out locking 0x%lx from %I`, treats the lock as held and continues with the set-up writes
(`0xffa66460`), the router's mailbox requests (`0xffa80dd0`, `0xffa80f90`, `0xffa81170`), the `SCRATCH0` write and a
write of 0 to `0x1030` (`0xffa9a750`). The register is the router's, reached by vector; no hub lock is involved.

**The number in the message is the vector route to the router, not a status** (established: the argument is the object's
route word at `+0x18`). Route nibbles are consumed from bit 0, and each names the port the request leaves by. In the
single-plane cabling, modules 5 to 12 have NI1 on the router, so their route is `0x2`. Modules 1 to 4 and 13 to 16 reach
it over NI0 to a partner module and out of the partner's NI1, so their route is `0x21`.

**What the router and hubs must answer** so that no node prints it (established for the accesses and values; the timing
follows from the code):

| Access, by vector | Answer |
|---|---|
| read `0x1000` | 0 until a node writes it, then that value, the same to every node |
| read `0x1038` | bit 0 clear when free. For one node at a time it must read set while held (inferred: the mailbox below has no other guard) |
| write 0 to `0x1030` | frees the lock |
| mailbox `0x30`, `0x38`, `0x40`, `0x48` | as in [the mailbox table](#the-routers-l1-mailbox-s2-row-6); each reply within 3,000,000 us of the sender's clock |
| set-up writes of S2 row 5 | accepted |

The first holder must get from the lock to its `SCRATCH0` write within 10,000,000 us of the earliest waiter's first pass,
and every vector access over one or two hops must complete. A hub has nothing further to answer.

**Why one late holder stops every node.**

1. A waiter that times out uses the mailbox while the holder and the other waiters do too. The controller object in vector
   mode takes no lock of its own: its lock and unlock methods (`0xffa8f770`, `0xffa8f820`) do nothing when bit 5 of the
   flag word is set, which `0xffa8f900` sets. Established.
2. Interleaved words make bad frames and lost replies. A request with no reply for 3,000,000 us returns -24, and
   `0xffa82a10` calls the die routine `0xffad2cb0(nasid, 0x8d)` at `0xffa82bfc`. Code `0x8d` therefore means a
   system-controller request got no reply; it is not a router register test. Established.
3. The die routine appends the code to the history words of all four slices (`0xffa0e0d0`), sets `SCRATCH1` bit 39, and
   through `0xffa9fc70` writes `0x0001000100000000` to `0x1_2000_0000`, clears bits 29:26 of `0x1_5003_1550` and, for the
   node's own NASID, halts the calling processor. It does not release the router lock. Established.
4. Bits 29:26 mark the processors present. With them clear, the node's second processor leaves the barrier it was waiting
   in (`0xffa9a130`) and passes the first-processor test `0xffa0ff30`, which looks for a lower-numbered processor's bit. It
   then runs `main_two`'s numbering: `0xffa4d390` returns negative and `0xffa1b2ec` calls the die routine with `0x8b` (139,
   "numbering failed"). So `0x8b` follows from `0x8d`. **Inferred**: the code paths are established, and in the model run
   16 history appends end in `0x8d`, six of those nodes then append `0x8b`, and exactly six second processors are halted
   while the other ten still poll a register. Which return path in `0xffa4d390` fails is **unknown**.

### What the holder does between the lock and its two writes

Read in the listing of the same image. Every exit after the lock is taken writes 0 to `0x1030`, except the die routine.

| Step | Address in `0xffa668b0` | Accesses |
|---|---|---|
| read `SCRATCH0`, try the lock, read `SCRATCH0` again | `0xffa669cc`, `0xffa66e1c` (`0xffa9a6f0`, read `0x1038`), `0xffa66e4c` | non-zero `SCRATCH0`: unlock and return |
| router set-up | `0xffa66b4c` calls `0xffa66460` | vector reads and writes only |
| module id | `0xffa66b6c` calls `0xffa80dd0` | mailbox `0x0003`; more for some type letters, below |
| slot | `0xffa66bcc` calls `0xffa80f90` | mailbox `0x0013` (status -101 falls back to `0x0003`) |
| slab | `0xffa66c8c` calls `0xffa81170` | mailbox `0x000e` |
| write `SCRATCH0` | `0xffa66cfc` (`0xffa94a70`) | |
| unlock | `0xffa66d1c` (`0xffa9a750`, write 0 to `0x1030`) | |

Each of the three request routines rebuilds the controller object (`0xffa8f900`, which clears it through `0xffa8b5d0`), so no
answer is carried from one to the next (established). The task is 6 and the codes are the immediates at `0xffa7ca90`
(3), `0xffa7cc50` (19) and `0xffa7cf16` (14). **Established.**

**No `0x100b` goes to a router** (established for direct calls). Its builder calls are in `0xffa90e60` (at `0xffa90f5c`) and
`0xffa91060` (at `0xffa9115c`). The one call of the first, at `0xffa1f62c`, passes the node's own object, built in UART mode
by `0xffa8f960` at `0xffa1f61c`; the second has no direct caller. The NUMAlink 4 first contact reaches a router through
`0xffa80dd0`, `0xffa80f90` and `0xffa81170` only.

**The type letter changes the request count** (established). The module-id step lower-cases the letter in the `0x0003`
reply (`0xffa7ca10`) and then:

- `d` is stored as `r` (`0xffa7d626` to `0xffa7d630`). No further request. This is the letter a router brick's controller reports.
- `f`, `l`, `b` and `{` send `0x000e` as well (`0xffa7d70c`).
- `o` makes `0xffa7d1f0` read the board information area first (`0xffa7d440` to `0xffa7d490`): `0xffa84fd0` sends `0x0006`
  with device 1, selector 2, in chunks of up to 64 bytes until the bytes-left integer is 0 (`0xffa843f0`), and the parser
  `0xffa84990` rejects an area whose second byte (length in 8-byte units) is 0 or whose checksum is not 0. A rejected area is
  read again, eleven attempts in all. The letter is then stored as `c`, as `5` and `m` and `@` are.

**SAL 1.54 and an Altix 4700 or 450 router blade.** Read in `shub2snprom.bin` (snprom 10.54, sha256
`3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793`, flat at `0xff400000`) with Ghidra, the compares
checked in `objdump`. The IRU's L1 answers for its router blades: `0x0003` gives the enclosure's type, `.` on a 4700 and
`}` on a 450, and `0x0013` gives the router slot and `D` (sysco, `software/firmware/l1/sn2-prom-link-1.62.1.md`, L1
1.62.1; which chassis is which machine is inferred there, so these two letters are inferred for the machines).

- The router advert (`0xff4706d0`) calls module id (`0xff4931e0`), slot (`0xff4933a0`, at `0xff47098c`) and slab
  (`0xff493580`). Established.
- The module-id step (`0xff48f3d0`) lower-cases `A` to `Z` in the `0x0003` letter, then stores `o`, `5`, `m` and `@` as
  `c` (`0xff48f43c` to `0xff48f610`), `,` and `}` as `.` (`0xff48f49c` to `0xff48f4d0`) and `d` as `r` (`0xff48f4e6`).
  `l`, `b`, `{` and `f` send `0x000e` and become `c` for slab 0 or -1 (`0xff48f500` to `0xff48f5f0`). Every other letter,
  `.` and `c` included, is stored unchanged. Established.
- The slot step passes no type pointer (`mov r45=r0` at `0xff470976`), so the `0x0013` type is not stored: `D`, `d`, `r`
  and `c` are alike there (`0xff48ebb0` lower-cases `D` and does no other fold; only a value above 255 sets a flag,
  `0xff48ed9c`). Established.

So an L1 answering `c` to a router's `0x0003` costs no extra request and no failure here, but the module word's type byte
is `0x63` where an IRU gives `0x2e`. A `D` answer to `0x0003` would give `r`, the router brick's letter. What later reads
the router's type byte was not traced.

**Reply the PROM accepts** (established for the parser, `0xffa82270`): frame header `0x20 | (5 + slice)`, four-byte status 0,
argument count, then each integer as tag `0x00` and four bytes big-endian. `0x0003`: two integers, `rack << 6 | bay` and the
type letter. `0x0013`: two integers, slot and type letter. `0x000e`: one integer, the slab. A wrong tag gives -32 and a wrong
count -33. These and any other status except -24 only print `cache_advert: sysctl_vec_... failed`. No complete reply within
3,000,000 us is -24, and `0xffa82a10` runs the die routine at `0xffa82bfc` before returning.

**A model run that stopped (model output, not hardware evidence).** In the model build `34d5a2775564` the router's
controller reports type `O` (the default it shares with the node modules), and its `0x0006` answer for device 1, selector 2 is
a 512-byte record that starts with a common header `01 00`. By the code above the holder then makes eleven attempts of eight
chunks each: 88 `0x0006` requests on top of `0x0003`, `0x0013` and `0x000e`, where a `d` answer needs three requests in
all (**inferred** from the two sources; no request trace of the run was read). That this is what carries the holder past the
waiters' 10 s is **inferred** and not measured. The waiters then share the mailbox without the lock, which is consistent with
the invalid frames and the reads of `0x48` with no word waiting. A run with the router's controller answering `D`, with its
requests traced, would settle it.

**A later model run that got through (model output, not hardware evidence).** A 16-module, dual-plane Altix 350 model
with the router controllers answering `D` took node 0 to the PROM shell, which found 16 chipsets and 2 routers (32
processors) with no lock timeout. Each router's controller saw `0x0003`, `0x0013` and `0x000e` once each and no `0x0006`
or `0x100b`; the router lock was taken 10 times. That agrees with the static trace above. It does not show what a real
router brick answers: `D` stays inferred, and an L2 listing or a captured `0x0003` reply would settle it.

## Unknown, and the route that would settle it

- What reply types 4 and 5 are, and whether a route error gives one of them: the image only groups them with link errors
  ([the vector request](../../../devices/router_nl4/node-access.md#shub-1-sal-504-the-vector-request-as-the-image-sends-it));
  route: the SHub 2 image's decoder of the vector status, or a hardware capture (needs the owner's approval).
- The router's decode of address bit 32 (the PROM sends a node's and a router's chip-word read with the same address, [below](#address-bit-32-and-the-router-registers-the-prom-reads-before-writing-sal-504)). The L1 mailbox framing and the PROM's wait per request are now read ([the
  mailbox section](#the-routers-l1-mailbox-s2-row-6)); still unknown are the other bits of the mailbox status registers and
  the hardware's queueing; route: the L1's scan-chain side (`JTAG_UART_read`, `JTAG_UART_write`) in the sysco repository, or a capture.
- When the internal link between the two nodes of a brick is trained, and which NI port of each node it uses; route: a capture of `LLP_STAT` on both nodes around the memory probe, or the training sequence in SAL_A and PAL (not traced).
- What the bit-19 flag of `SCRATCH2` does (`0xffaac0a0` sets a RAM record byte); route: that byte's readers.
- What `0` and `4` select in a node's direction tables, and the meaning of `POSITION`: route: the node table-write
  routines (`0xffa5e880`, `0xffa5e510`) read against the SHub 1 header names, and the Linux `sn_hwperf` heap.
- What slots 5 and 6 leave unread on a claimed stand-in ([the section above](#what-the-prom-does-to-a-claimed-remote-node-class-slots-5-and-6-and-the-board-walk)):
  the memory-present bodies of slots 3, 81 and 99, slot 91's I/O set-up, the EFI-store copy
  `0xffaf6640`, the builders `0xffaa1a10`, `0xffaa1930`, `0xffaa5450`, `0xffaa2760` and the three closing routines of the
  board walk (`0xffaeedf0`, `0xffaef420`, `0xffaefa20`), and the mask `0xffa97960` writes for the stand-in's NASID. Route:
  read those bodies with the stand-in's NASID; a run with the stand-in under the interpreter would show model behaviour only,
  never hardware.
- What hardware does with the ICC underflow workaround's 20 stores at `0xffae3160` ([row 1 above](#contract-rows-the-scrub-stores-the-clock-and-the-atomics); they do leave A's NI port when a
  port is up, row 3 of the `main_three` table); route: a capture of the CRB words (`0x1_2006_0100` to `0x1_2006_0200`) after them. What the `cpu_bits` 14 and 15 branches at `0xffad76a0` and `0xffad7736` do is also open.
- Who stores the upstream-connection byte (component `+0x7c`) that picks each node's clock mode, and what reads status 211 afterwards; route: the three routines closing `0xffaf1350` (`0xffaeedf0`, `0xffaef420`, `0xffaefa20`) and the readers of status `0xd3`.
- Whether a node in slave clock mode counts on its own until the network clock arrives; route: the 2.4 header's field text for `SH_GC_SRC_CTRL` against the router's `RTC_SOURCE` fields.
- What `0xffa5c900` ("nl4r_mip_clear") accesses when the table has a router.
- The meaning of `SCRATCH1` bits 16 and 46 to 53, and of the debug-word fields behind bits 18 and 19: no reader found. Bits 18 to
  20 are read (OR-ed over the non-claimed nodes into `cpu_bits` 14, 15 and 13 by `0xffa44ba0`); what those `cpu_bits` do is open.
- NUMAlink 3 router ([section above](#numalink-3-router-part-0x3017-what-the-prom-accepts-and-does-to-one)):
  the effect and width of every register the PROM touches and what `0x50000` returns; route: a register capture from a
  matching R-brick or a router specification. Whether a 3700 R-brick reports
  `0x3017`: route: one read of its register 0.

## Checked against the image: routers, barriers and the mailbox

Checked against `shub1snprom.bin` (sha256 `51ccf9ad...`) with this repository's IA-64 loader and Ghidra, every cited routine re-read with its listing, the method tables read as raw words from the image, and the SHub 2 image (`shub2snprom.bin`) imported for the counterpart table. The emulator-run counts and logged values were not re-run; they are taken as reported. Nothing was run.

**Checked and matching.**

- `SH_SCRATCH1` producer `0xffa46530` and decoder `0xffa5e0b0`, every row of the bit table (including the version bytes 5 and 4 at `0xffba20e8`, the debug-word bits 4:3 and 8, and bit 3 of `0x81_5003_1550`); `shub_port_status` and its per-port helper `0xffa5cf40` (`LLP_ERR` bit 27 write-back, `LLP_STAT` nibble 9, the four `+0x1040` registers with 128 tries, the simulator skip); the part numbers `0x4363`, `0x3017`, `0x239` and `0x4422` and their method tables (slots `0x168`, `0x170`, `0x1a0`, `0x1a8`, `0x1c0`, `0x1c8`, `0x1d8`); `0xffa5b5d0` is the distribution routine; the SHub 2 counterpart sizes of the crawl, wait, route and distribution routines; the vector read and write (all register addresses, the `PARMS` constants, `(nibble - 1) * 2`, the 1024-pass polls, the retry waits, the result-code and message map); the claim (`0xffa5d2a0`), the wait loop's skip test, the turn counts (`(out - in)` modulo the port count; node-end 0 for a router and 4 otherwise); the router lock, `cache_advert`, the set-up tables and values, register 0 field uses, the insert, and the table writer's addresses.
- The claim does two writes before the port reads (`0x1_5003_1550`, `0x1_5003_1540`). A word with bit 41 or bit 39 set lets the claim go on whatever its other bits (55:54 clear).
- The claim reads `LLP_ERR` on both of the stand-in's ports, not only on the linked one.
- `cache_advert` reads `SCRATCH0` a second time after taking the lock; a non-zero second read is treated as advertised.
- The router table writer `0xffa67cb0` calls `nl4r_config_port` itself for each port, so those six writes belong to the distribution row.
- The error pre-check writes 0 to `0x1_1007_1000` when its bit 3 is set; it does not clear the one bit.
- The vector pair is matched to SHub 2 by constants, not by size (the SHub 2 forms are larger).
- Register 0 bit 0 is not tested by the PROM; it is a stand-in choice, not a requirement.
- The derived `SCRATCH0` word when all three router requests fail is `0x04003c8fffffffff`: `0xffa668b0` ORs the all-ones module id, slab `0xf` at bit 32 and slot `0xf` at bit 42 into `0x0400008000000000`. With bit 41 set it is `0x04003e8fffffffff`. The row's "bits 58 and 39" is consistent with this word.
- `nl4r_fence_ports` touches `0x1003018` when bit 0 of its flag argument is set, and a mask `0x1003020 + 8 * i` only when bit 1 is set and bit `i` of its mask argument is set. It does not touch all eight port masks unconditionally.
- The error-clear list `0xffbd8e18` (70 entries, terminated by a zero address; `NI0_LLP_ERR` `0x1_5000_0048` and `NI1_LLP_ERR` `0x1_5000_2048`, both value 0) and the 24-entry list `0xffbd93e0`; the writer `0xffae3f50` (the return address `0xffae4050` is the call to its store helper) and the two call sites `0xffa2389c` and `0xffa238bc` in slot 85 (`0xffa23850`) with the lists they load.
- The table-value rule of `0xffa5e880`: the entry is the route table's nibble, `VALID` for entry 0, a nibble other than `0xf` or the node's own entry in the local tables, for a nibble other than `0xf` only in the global tables; memory, I/O and processor tables take `nibble | nibble << 8`, so the node-end turn count 4 gives `0x0404`; the override tables are written 0. The node-end count of `0xffa5e510` is 0 for a router, else 4.
- The two multicast tables (`0xffbdfc90`: six entries `0x4e00`, `0x4e08`, `0x4e10`, `0x4e18`, `0x4e40`, `0x4f80` with the values in row 9; `0xffbdfcf0`: `0x4e00`, `0x4e08`) and their selection by bit 0 of the router record's flag halfword in `0xffa67cb0`. The table writer loops over all eight port records with no link test; the only per-port test is record byte `+0x2b` bit 5, which builds a mask.
- The method slot numbers (`0x1d8` writer, `0x1f0` fence, `0x268` mailbox register map, from the descriptors in the table at `0xffbd8318`); the mailbox register map of `0xffa8ce60` (`(index xor 1) * 8 + 0x30`: 0 gives `0x38`, 1 `0x30`, 2 `0x48`, 3 `0x40`, with bit 38 set).
- The transmit routine `0xffa8d870` (reads `0x30`, sleeps 100 us while bit 0 is set, gives up the rest of the frame after 5,000,000 us); `0xffa8d720` (eight bytes per word, first byte in bits 7:0, `0x7e` fill); the byte reader `0xffa8daa0` (index starts at 7 so the first byte is bits 7:0; writes 0 to `0x40` after the eighth) and the drain `0xffa8dff0`; the start-up write of 0 to `0x40` (`0xffa8e290`).
- The request wrapper `0xffa82c10` (50 transmitter tries 500 us apart then -26; 3,000,000 us wait; -24 calls the die routine `0xffad2cb0`) and the timer `0xffa0da70` (count times the period field, divided by 1000, microseconds). The die routine writes `0x1_2000_0000`, waits 300 ms, and parks only when the processor is local (`0xffa9fc70`).
- The lock acquire `0xffa0f1a0` (word `0x1_5003_1540` through the global window, spin lock `0x1_101d_0188`, second read, return addresses `0xffa0f240` and `0xffa0f300`). The router lock reads `0x1038` and writes 0 to `0x1030` (`0xffa9a6f0`, `0xffa9a750`), with the 10 s limit in the fence and table writer.
- The crawl `0xffa47290` and step `0xffa45780` have no test of the port a node was reached on beyond record byte `+3` bit 0.
- Barriers: the wrappers `0xffa44710` and `0xffa44950` (record `+4` or `+8`, array `+0x20` or `+0x40`, partition byte at entry 0 `+0x35`, the gate `0xffa0ff30`, `cpu_bits` bit 4) and all eight call sites; no call site tests the result.
- The tree barrier `0xffa42a30` row by row: sense from `0x1_5003_1570`, the two child flags `0x1_5003_13f0` and `0x1_5003_13d0` from the table at `0xffbdfbb0`, the release writes, the 240 s test on the awaited node's `0x1_5003_1580`, and the two failure texts.
- The global barrier `0xffa43d20` and its wait `0xffa43670` (bit 17, no deadline, the `^C` exit, bits 41 and 39). The election `0xffa42640` (class 1, mask `0x810000`, scores 2 and 1, tie to the earlier list entry, the index stored as an array index so that index 0 is the local entry).
- The geoid compare `0xffa11ab0` is a three-way compare with the key order stated; the mapping of the two 4-bit geoid fields is established; the insertion `0xffa450e0`.
- The flag decode (bit 22 to `0x800000`) and the three `0x810000` sites; the stage 0x23 walk, the latch `0xffa1a6d0` and the lock routines `0xffa0f1a0` and `0xffa0f650`; `0xffa44ba0` and its mapping to `cpu_bits` 13 to 15; the slot addresses 5 and 6 and their table (`0xffbd7c18`, entries `0xffbd7c40` and `0xffbd7c48`).
- The interrupt scrub `0xffae3160` runs just before the first global barrier of `main_three`.
- The master branch of the global barrier re-reads its own word before the clear write. The partition scope filters by partition byte only when the byte is non-zero, which A's `0x0410006c` (bits 15:8 clear) makes a no-op in the global-barrier fallback.
- A self-published stand-in with bit 22 is skipped by distribution only while its bit 40 is clear; with bit 40 set it is numbered and can be programmed. The wait loop also tests only entries whose bit 40 is clear.
- When A is not first in list order the tree barrier roles swap (A writes the neighbour's flag and waits for its own `1570`). The boot-sequence text covers the A-root case.
- The board walk reads bytes `+5` and `+9` and writes bit 3 of `+9`.
- The latch's lock wait has no deadline.
- The bit-22 claim holds. Flag `0x800000` is set in the decode whatever the other bits; the election and both global-barrier loops skip entries with `0x810000`; the tree barrier walks only the election's array; the distribution and stage 0x23 skip the entry. The listing search for other readers (the `0x810000` constant, the flag accessor with index `0x18`, bit 23 tests near the flags offset) found none, but it is not exhaustive. The statement that no passive stand-in satisfies the rule is true for the bit-22-clear case.
- Second node and NL3 part (`0x3017`): the four part compares and addresses (`0x4363`, `0x3017`, `0x239`, `0x4422`; table array `0xffbd8a18`; "NL3router" at `0xffbb49e8`); the twelve direct callers of `0xffa0f7e0`; the immediate-compare list (every `12311` and `569` hit, including `0xffa5211c`, `0xffa5a44c`, `0xffb0f896`; the hits above `0xffc00000` are data); every NL3 slot entry named in the table (read from the type table at `0xffbd7f98`, null stub at `0xffa1a600`, no entry at `0x328`); the slot call sites listed under "Where each slot is called from" (the `adds` of the slot offset precedes each).
- The small NL3 bodies (`0x518` lock poll, `0x118` unlock, `0x10` bits 11:8, `0x20` bits 4:1, `0x100`, returns 256, 16, 8, 2, latency 3 or 255, register 0 bits 55:52 minus 1, port block `+0x8`, `0x240 + 8 * i`, divisor 13, the `0x50000` record constants, `0x330` and `0x338` offsets); first contact's constants (400, 7, `0xffeffffffff0fe01`, bit 4, `0x1000038`); the table writer's `0x80000000`, `0x2000`-class stores and `0x18` write.
- The runtime `chipfunc_nl3r` binding (only the listed slots bound, `0x108`, `0x148`, `0x170` unimplemented) and the 33-entry validator table at runtime `0xa3f08` (loop bound 33).
- Two-node section: the geoid decode of `0xffa8d120` (bits 18:16, 38:35, 34:26, 25:20, 15:8, bit 19, low byte `0x6c`, type 99); the module word packing of `0xffa7d010` and the fold of `5`, `o`, `m`, `@` in `0xffa7d510`; the compare mask `0xffffffffffff00ff` in `0xffa11ab0`; the L1 request codes (3, 14, 19, 9) at their sites; the call sites in `main`.
- A 3700 R-brick's `0x3017` is not shown by the "NUMAlink 3 cable": that cable is the control cable (p.33 Table 2-1, p.31), and the same guide names NUMAlink 4 for the internal channel. The source of the `0x3017` value on that brick is unknown; the route that settles it is given below.

**Contract rows to read with care.**

- S1 row 7 and the claim: the final `SCRATCH1` value depends on the stand-in's *other* port reading down; if it reads 9 both mask bits are set (as row 3 says).
- S1 row 10: with the stand-in's word bit 40 clear (the S1 case) the table writes are plain writes with no read-back. "Read back what was written" is the stand-in's storage behaviour, not something the PROM checks on that row.
- S1 row 11: "A has no router" means no entry with part `0x239` in the configuration (a count in `0xffa5b5d0`), which holds for S1 and not for S2.
- S2 row 6 (L1 mailbox): "reads of 0 are the cheapest answer" is a guess; the page elsewhere says the wait per request is unread. Treat it as a stand-in choice until `0xffa80dd0` is read.
- `0x1_1007_1000`, `0x1_1001_0008` and `0x1_1001_0088` are written only when the error summary reads non-zero; a stand-in that always returns 0 never sees them.

**Not yet checked.** The call sites of the router set-up routines `nl4r_init_global` and `nl4r_config_global` (so whether they run during discovery); the crawl routine `0xffa47290`'s own port test for router ports; the global barrier and `main_three`; the geoid hashing at `0xffa11ab0`; the claim that A's `SCRATCH2` is `0x0410006c` (taken from another page). The `0x1_5003_03a0` flow-register mask values were read only from the decompile.

- The emulator-run counts and logged values; the order and codes of the four mailbox requests (`0x0003`, `0x000e`, `0x0013`, `0x000e`); the `-2` result of the receiver `0xffa87830` and its use of the lock around each poll (the call to the lock acquire was not found in the listing's first calls of that routine); the interrupt scrub's processor-table entry; the flash probe callers; whether the insert method slot `0x1c8` clears record bit 0 for the arrival port. So "the crawl does not test the arrival port" is established for the two routines named only, and the hardware behaviour stays inferred.
- The bodies listed under "What slots 5 and 6 leave unread"; the `main_two` position of the elections relative to distribution (only the call order around `0xffa1b14c` was read); the nesting of `main_three` calls between `0xffad7436` and `0xffad766c` beyond the barrier and stage calls.
- The NASID numbering walk of `0xffa4d390` beyond its constants (read only for the stride and offset names), the insert order of `0xffa450e0`, the bodies named "not read" on the page, and the `0xffa8cc50` to `0xffa91f90` UART framing.
