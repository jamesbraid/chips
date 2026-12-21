# IP35 multiprocessor start: who starts the other processors, the per-processor registers, the waits and the Tezro topology

Question. On an Origin 3000 family node (Bedrock node controller, IP35 board: Origin 300, Origin 350, Fuel, Tezro, Onyx 350) with up
to four R14000 or R16000 processors, what do the PROM and IRIX write to start the other processors, in what order, which processor-interface
registers are involved (enable, present, number, NMI, inter-processor interrupt, real-time compare, processor ID), what ends each
bounded wait, what must a model provide for four processors on one Bedrock, and how are a 2-processor and a 4-processor Tezro built?
This page collects the answers and links the pages that hold the evidence. Grades: **established** (read in the shipped PROM 6.210
(unpacked segment sha256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`) or IRIX 6.5.30 kernel), **software expectation**,
**inferred**, **unknown**. **Observed** and **approximation** are as in [AGENTS.md](../../../AGENTS.md).

## 1. What starts the other processors

- **Nothing the PROM does.** No PROM store starts a processor. The processors that are fitted and enabled all leave reset together and
  each runs the same PROM; the PROM elects the lowest present slice as master and the others wait for it
  ([reset barrier](ip35-prom-reset-barrier.md)). Established for the stores; **inferred** that all leave reset on the same clock.
- **At run time** IRIX starts a processor by calling the PROM's launch routine through its jump table (slot at `0xbfc00038`, routine
  `0x1fc04854`). The routine writes the target's launch block (entry, its bitwise complement, argument, stack, global pointer, go flag) in node memory at
  node-local `0x2400 + 0x100 x slice` and then stores `((slice & 1) + 10) | 0x100` to the target interface's pending-modify register
  (`PI+0x90`; interface 1 at `+0x200000`), which sets bit 10 (slot A) or 11 (slot B) of the target's pending bank 0 (modify word: bit 8 set, bank bit 6 clear, number 10 or 11). The waiting processor polls that bit (through `PI+0x98` or `+0xa0`) and the go flag
  in [the launch loop](prom-restart-blocks.md) (progress value 0x45, [codes](prom-console-and-progress-codes.md)). Established.
- IRIX `setmodebits` and the flash tool store 1 to the CPU enable registers, the two NMI registers and the soft-reset register
  (local block `+0x4018`, node alias `+0x1e04018`; the shipped header names it `LB_SOFT_RESET`). Established for the stores.
- **Coherence traffic.** The PROM's start-up uses only uncached accesses (registers, the launch block through the uncached window), so no
  cache-coherence traffic is needed to start a processor. Shared cacheable memory with a coherent directory and load-linked and store-conditional is needed from
  IRIX on: software expectation (IRIX relies on it; the directory is [the memory controller](../../../devices/bedrock_md/README.md)).

## 2. The per-processor registers

All 64-bit, in the processor interface block ([Bedrock PI](../../../devices/bedrock_pi/README.md)): the local view at `0x1000000` reaches the
interface of the reading processor, the node view at `0x1800000` reaches interface 0, and interface 1 is `+0x200000` from interface 0
(the first is inferred as a hardware fact from the PROM's use, see the reset barrier page). Offsets from the block base:

| Register | Offset | Access | Reset | Visibility and effect |
|---|---|---|---|---|
| CPU number | `0x20` | read | 0 per the PROM table | answers the reading processor: bit 0 slot (A=0, B=1), bit 1 interface; slice = `interface << 1 \| slot`; established (header, PROM election, launch slot). Writes: unknown, see below |
| CPU present A and B | `0x40`, `0x48` | read | 0 | set by the interface on the first transaction of that slot; both processors of the interface see both words |
| CPU enable A and B | `0x50`, `0x58` | read and write | 1 (PROM register table; software expectation) | a clear bit makes the interface ignore that processor's bus request; the PROM writes 0 to a missing partner's enable |
| NMI A and B | `0x70`, `0x78` | write | none | a write raises a non-maskable interrupt on that slot; IRIX stores 1 |
| inter-processor interrupt A and B | `0x80`, `0x88` | write | none | Itanium nodes only; MIPS IP35 uses pending bits |
| pending modify | `0x90` | write | none | modify write of a pending bit: bit 8 set, bit 6 bank, bits 5:0 number; this is how IRIX and the PROM raise a software interrupt on another processor |
| pending bank 0 and 1 | `0x98`, `0xa0` | read | 0 | one register per interface; each processor has its own masks |
| real-time compare A and B | `0x108`, `0x110` | read and write | 0 (PROM register table lists no nonzero initial value: software expectation; the PROM's own first store is the marker 0x24 or a progress value) | per processor; the PROM also uses them as scratch for progress values and the pair marker |
| real-time counter | `0x30100` | read | counts | one per interface; 1.25 MHz as the PROM programs it |

The processor ID register is not a Bedrock register: it is the CP0 PRId register of the R14000 or R16000 itself. The interface-side
per-processor number is the register at `0x20`.

**Offset 0x20 writes.** The PROM writes to `0x20` in its exception stubs (Cause, EPC, BadVAddr) and once with `0xdeadbeefcafecafe` in
early reset code ([boot probes](ip35-boot-probe-registers.md)). Inferred: no effect, the register keeps returning the
slice number; unknown: whether silicon flags the write, settled by a read-back after a write on hardware.

**Where the enable's reset value comes from.** The PROM only ever clears the enable registers (the missing-partner case); nothing in the PROM sets
them nonzero. The register table in the PROM lists `PI_CPU_ENABLE_A` and `_B` with initial value 1, so the reset value is 1 as a software expectation. The
L1 sets no hub register. Whether the value 1 is strapped or comes from reset logic, and what the module controller does, is **unknown**; a read of the
register straight after reset on a board with a missing partner would show it.

## 3. The bounded waits and what ends them

| Wait | Where | Bound | What ends it and what happens on a miss | Grade |
|---|---|---|---|---|
| Reset barrier | local-block scratch 1 (`+0x608008`), mask `0x07f80000` | none | each processor clears the register on the cold path; the master stores `0x07f80000` after its election; the others spin until any mask bit is set | established ([page](ip35-prom-reset-barrier.md)) |
| Pair liveness marker | partner's real-time compare register | 200,000 reads (0x30d40) | the partner shows 0x24; on a miss the waiter stores 0 to the partner's enable register and publishes only its own presence | established ([page](ip35-prom-mp-presence-poll.md)) |
| Post-publication wait | delay routine 0x1fc6b79c | 2000 microseconds (the timer unit) | fixed | established; microsecond unit inferred |
| Node lock (local-block scratch 3, `+0x8058`/`+0x8018`) | acquire routine 0x1fc641d4 | 10,000,000 units = 10 s | the waiter clears the lock itself and carries on | established |
| Pair and cross-interface rendezvous | polls of II scratch 0 and pending bank 1 | none | the partner's flag, or the partner's presence bit being 0 | established |

So there are no four 2 s parks: three waits have no bound at all, one is bounded in reads, one in 2 ms and one in 10 s. Real time of the 200,000-read poll
needs the cost per read from hardware (bounds about 35 ms to 0.23 s, [poll timing](ip35-prom-poll-timing.md); unknown).

**Presence bits.** II scratch 0 (`+0x400150`; the PROM reaches it as `0x1400150` on the local alias) holds bit `0x10 << slice` for each present
slice: bits 4 and 5 are slices 0 and 1 (interface 0, slots A and B), bits 6 and 7 slices 2 and 3. Established as the PROM's use. A local reset leaves them
as the PROM finds them: whether hardware clears them is unknown (no reset value is recorded; [the local block](../../../devices/bedrock_lb/README.md) lists which reset clears scratch 1 and 2 as unknown).

**A late processor.** The barrier has no timeout and no check that every clear landed; a processor that clears after the master's release store would spin for
ever. The PROM relies on all processors leaving reset together (inferred); no register (present, enable or dead bits) is consulted. No hardware mechanism that makes a
late processor see the release value is known: **unknown**, settled by the Bedrock reference or a measurement of reset skew.

**Rewriting the memory configuration.** The master-only memory step (`0x1fc6a8a0`) rewrites the memory controller's configuration word (`+0x8`, bank decode) while the
other processors sit in the polls above (stores at 0x1fc54f14, 0x1fc56e28, 0x1fc57c20), so yes: the PROM rewrites it with other processors running but parked
([memory bank configuration](ip35-prom-memory-bank-config.md)). Established. A cold boot of an eight-bank node makes 11 stores to the word, 10 or 11 of which change the decode (single-bank probe layouts, restore,
default layout, final layout), plus one per failed bank and per scan retry ([memory configuration writes](prom-md-config.md)), so a model that re-lays 4 to 9 times per
guest reboot is consistent with the code; why the PROM probes bank by bank is the size probe. No real-machine or captured count is held, so
"has it been seen on an Origin 3000" is **unknown**; a write trace of the word on hardware would settle it.

**Node number out of reset.** The node number is bits 39:32 of the local block revision register (`+0x600000`); the PROM table lists reset `0x23012049`, node 0
(software expectation), but the hardware value before the PROM runs is **unknown** (only a read before the PROM runs settles it). The first PROM read is
in the main routine at `0x1fc6991c`, through the getter at `0x1fc6b5d0`; see [reset and the compatibility segment](../../../platforms/decode-reset-and-kseg1.md) section 5.

## 3a. A serial boot of more than one node

Beyond a single node the PROM needs: the network-interface link up between the two Bedrocks (with no router, a direct hub-to-hub link); numbering by the
node-number distribution after the master's calculation (two hubs wired directly get NASIDs 0 and 1, [NASID numbering](../../../platforms/ip35/nasid-numbering.md)); each node's lead processor
reaching the global barrier, which reads the other hubs' local-block scratch 1 (`+0x608008`) by vector read, bit 13, with no timeout ([L1 link page](prom-l1-link-and-delay-loop.md), follow-up);
and, until that numbering runs, both hubs read node 0 (the "both carry number 0" message of a model is expected before it). Router and metarouter roles are in
[router role flags](prom-router-role-flags.md). Established for the code paths; what the network-interface registers must return on silicon is not recorded.

## 4. Topology of a 2-processor and a 4-processor Tezro

Published captures show one Bedrock hub, no routers and no other nodes on a 4-processor Tezro ("One hub, no routers", NASID 0, [fitment page](../../../platforms/ip53/tezro-fitment.md)),
so a 4-processor Tezro is one node. Slices 0 and 1 are slots A and B of interface 0, slices 2 and 3 slots C and D of interface 1. A 2-processor board is
slices 0 and 1 (inferred: present words say so, no capture of an interface with only one slot filled beyond the PROM's missing-partner path). The rack's second
enclosure carries no processors and joins over a NUMAlink-class cable; no peer node exists in a one-Tezro system. Per-processor
discovery registers read by the PROM: CPU number, CPU present, CPU enable, II scratch 0 ([host port](prom-host-xio-port.md); widgets in [tezro-widgets](../../../platforms/ip35/tezro-widgets.md)).

## 5. What a Bedrock processor-interface multiprocessor needs from the processor side

For the Octane's HEART the guest relies on per-CPU interrupt delivery, IPIs, a start path, NMI and timers. The Bedrock equivalents, from sections 1 and 2:
per-interface pending banks with per-processor masks (levels 2 and 3 as Cause bits 10 and 11); software interrupts and IPIs as modify writes to `PI+0x90`; NMI by write to `PI+0x70` or `+0x78`; processor start by the launch
block plus a pending bit (section 1); per-processor real-time compare registers against one counter per interface; halt by clearing the enable register (inferred from the enable's description). Whether more than two
processors work in a given emulator is a statement about that emulator, not about the hardware: a Bedrock supports four per node.

## 6. Not settled

| Item | Route |
|---|---|
| Reset value of CPU enable and whether it is strapped | read after reset on a board with an empty slot |
| Effect of writes to `0x20` | read-back after a write |
| Reset skew between processors, cost per poll read | a hardware measurement |
| What the second node's attachment looks like on a rack with two nodes (link numbers, widget ids) | a capture of a two-node system; none is held |
