# IP27 PROM across nodes: advertisement word, discovery, barrier, number distribution and launch

Also searched as: NI_SCRATCH_REG1, `ADVERT_*`, advertisement, mailbox, check-in, barrier word, barrier warning, "Barrier
sync warning", "promrev mismatch", barrier line number, `global_barrier`, 5108, 5355, generations behind, `discover`, peer
count, discovery deadline, late join, `distribute_nasids`, ADVERT_NASID, node_vec_write, signal2, launch block, launch
mailbox, "Processor #n did not start", slave launch, junk-bus handshake word, `wait_for_node`, routine `0xbfc39124` (`0x1fc39124`), barrier retries and time-out, "waiting for node with nic", "Global barrier failed at line", PCFG walk bracket.

What the nodes of an Origin 2000 or Origin 200 pair tell each other in the PROM before the kernel runs: the per-node
status word in NI_SCRATCH_REG1 (and the hub identity in NI_SCRATCH_REG0), how the global master finds and counts the nodes,
how the barrier compares its operands, how node numbers reach the other nodes, and how a node-0 processor starts a node-1
processor. Node numbers and the PROM table are in [../../../platforms/ip27/node-ids-and-assignment.md](../../../platforms/ip27/node-ids-and-assignment.md); the order of
the register writes in [prom-node-numbering.md](prom-node-numbering.md); the pair liveness check and the peer-wait phase
in [prom-multiprocessor-start.md](prom-multiprocessor-start.md).

Sources and ratings as in the node-ids page: **established** = read in the PROM 6.156 image (addresses are payload load
addresses, low 32 bits) or in the 6.5.7 PROM sources and cross-checked, **inferred**, **unknown**. **Observed** and **software expectation** are as in [AGENTS.md](../../../AGENTS.md), and so is **approximation**. The base-media PROM
6.11 (`firmware/ip27prom-6.11.img`, sha256 `2247a76e51d9dff359315974b25c6ba9daabdc8745caadf7756836a23072fdfe`) was
read for the two addresses marked 6.11.

## NI_SCRATCH_REG0

Per hub: bits 47:0 the hub's NIC (its identity number), bits 55:48 the partition id (all ones until set; 0 means a
headless hub in no partition). All ones in the whole register means "peer not yet running" (**established**, source). It is
a plain read/write register; nothing advances it.

## NI_SCRATCH_REG1: the advertisement word

Each hub publishes its own state in its own NI_SCRATCH_REG1. Nobody "checks in" by writing to a master's location: peers
read each other's word by routed vector reads. **Established** (6.5.7 field names; the 6.156 code tests the same bits).

| Bits | Name | Meaning |
|---|---|---|
| 15:0 | objects / node | Before the global election: number of objects the node's discovery found. After: the node number, `0xffff` = not assigned yet |
| 16 | console | an IOC3 (base I/O) is present |
| 17 | barrier | barrier flag (below) |
| 18, 19 | local pod, global pod | the node stopped in a diagnostic monitor |
| 20 | router war | router workaround |
| 21 | global master | requested the master role (the environment says so) |
| 22 | discovery done | its discovery finished (waiters poll this; the count in 15:0 must then match) |
| 23 | power on | cold power-on, not a reset |
| 31:24, 39:32 | PROM version, revision | before the election |
| 39:24 | barrier line | after the election: the barrier call-site tag (below) |
| 43:40 | slot | |
| 47:44 | CPU mask | processors present |
| 48 | premium directory | |
| 49 | coarse mode | |
| 50 | SN00 | Origin 200 board flag |
| 51 | **booted** | set by each local master when its PROM has finished discovery and reached the numbering step (the global master also sets it for the headless hubs); the discovery recheck treats a hub in the reset space without it as not yet running; becomes the REMOTE_SPACE flag in the PROM table |
| 52 | partition PROM | |
| 53 | **exception** | the node's PROM took an exception (written by the exception entry code); peers then mark it headless and print "took an exception" |
| 54 | unused | |
| 55 | module from PROM | the module number came from the PROM log because the system controller was down |
| 63:56 | module | |

This settles the question of bits 22, 51 and 53 in [prom-node-numbering.md](prom-node-numbering.md) and
[prom-multiprocessor-start.md](prom-multiprocessor-start.md): they are discovery-done, booted and exception.
What "advances the value16 field" in a trace is the 16-bit field at 39:24: it changes only when a node calls the barrier
(below), and it is a constant per call site, not a counter.

## Discovery: announcing and counting

- A hub announces itself by having its first processor write its own NI_SCRATCH_REG0 and REG1 early; the discoverer on the
  other side reads them through the link with vector reads (a read of a remote REG0 that returns all ones means the peer is
  not running yet). No write goes to a peer; there is no check-in location. **Established** (6.5.7 `discover_hub`; the 6.156
  discovery routines at 0x1fc47174 and 0x1fc470a0 are the same shape).
- The discoverer waits up to 45 s (the deadline counts microseconds from the hub's real-time counter) for the peer's REG0 to
  leave all ones; when it times out the peer is treated as headless. The local link must come up within 1 s, or the PROM
  prints "Local network link down" and discovery ends with a count of one.
- After setting REG1 to discovery-done plus its object count, each node reads each non-headless peer's REG1 until the peer's
  bit 22 is set, sleeping 2 s between reads, and requires the peer's count to equal its own; mismatches print "found %d
  objects, not %d" and start rediscovery after 8 s, bounded by a 120 s deadline.
- After a further 0.5 s it re-reads REG0 and REG1 of every hub once more to catch a headless hub that came up late, or a
  node that reset late; up to three reruns, then "Repeatedly inconsistent discovery results; timing out" (return 2, failure
  code 0xab). The rerun test is: a table entry with no NIC whose REG0 has one, without the exception bit; or a hub outside
  the reset space whose REG1 has no booted bit. A node that appears after the count was fixed is noticed only if it was
  counted; a lone node (count 1) rechecks nothing. All **established** from source; same strings and routine shape in 6.156.
- The global master is picked by local arbitration (the two processors of a node use PI_RT_COMPARE_A and _B as progress
  words, 200,000 reads) and then by global arbitration on REG1: the SN00 master switch, then global-master plus console,
  global-master, console, then others; ties go to the lowest NIC (lowest module and slot on large systems).

### The routine at text offset 0x16324 (6.11)

In the 6.11 image the routine containing 0x1fc16324 is the memory-test fill routine: it stores two alternating 64-bit
patterns ORed with ECC bits, 32 bytes per pass, in 64 KiB chunks, and checks the keyboard interrupt after each chunk. It is
used by the directory and ECC passes (patterns 0xA5, 0x5A, 0xC3, 0x3C; callers 0x1fc16d6c to 0x1fc172c8). It is not a
discovery routine: a node that stops there is alive and working through memory test, not parked. In 6.156 the address
0x1fc16324 lies in an unrelated routine. **Established**.

The 6.11 routine at 0x1fc37f0c is a plain return after storing 115 or 116 to the local PI_INT_PEND_MOD: it clears a barrier
interrupt level, not a long wait.

## The barrier

Routine `global_barrier(n)` (6.156 at 0x1fc4f118; the node-local barrier is 0x1fc5862c). Only each node's local master
takes part; local slaves skip it. Its argument is the **source line number of the call**, and nothing else (**established**):

1. The global master stores its line into REG1 bits 39:24 and sets the barrier bit (17), then waits for each non-headless peer
   in its reset space to set bit 17 (reading the peer's REG1 by vector every 100 ms), clears its own bit 17, and waits for each
   peer to clear bit 17.
2. A non-master stores its line into bits 39:24, waits for the global master's bit 17 to be set, sets its own bit 17, waits for
   the master's bit to clear, and clears its own.
3. When the wait for a peer's set bit ends, the waiter compares the line it was given with the line the peer published. If they
   differ it prints "Barrier sync warning: local=%d, NIC=%d (promrev mismatch?)" (at most ten times) and carries on; the
   barrier does not block on a mismatch. A peer whose exception bit (53) is set is marked headless and skipped; a failed
   vector read, or an exception or headless state in the global master itself, prints "Global barrier failed at line %d". There is no time-out: a peer
   that is merely slow or silent is waited for until the console abort key (Ctrl-C) is pressed. "promrev mismatch" is the author's guess at the cause: the
   printed numbers are line numbers.

The six calls in the 6.156 image pass constants 4418 (0x1fc519bc), 4446 (0x1fc51a30), 4908 (0x1fc520b4), 4981 (0x1fc521c4),
5108 (0x1fc523d0, after the headless-hub set-up, the "pre-partition" barrier) and 5355 (0x1fc527e0). The 6.5.7 sources have the
last two at 5090 and 5337, 18 lines lower. **Established**.

### The wait routine at 0x1fc39124 (6.156)

All barrier waits go through one routine, `wait_for_node(pcfg, index, set_or_clear, line)` in the source, at `0x1fc39124` in 6.156 (the call site is inside
`global_barrier`; the failure string and the warning at `0x1fc3923c` are its own). What it does, in order, per pass of a loop (**established**: source and the
6.156 disassembly agree; the instruction-level read was of the 6.156 image only):

1. Read the peer's `NI_SCRATCH_REG1` (offset `0x600108`) with a routed vector read (`0x1fc5a7a0`).
2. Finish when bit 17 (the barrier bit) equals the wanted state (`set_or_clear`).
3. Finish early, with the peer marked exception and headless, when the peer's exception bit 53 is set or its CPU-mask field (bits 47:44) is `0xc`. If that peer
   is the global master the routine instead fails (step 6).
4. Poll the console for Ctrl-C (`0x1fc4d61c`, once per 250,000 microseconds); a Ctrl-C ends the wait with success. This is an abort key, not a time-out.
5. Sleep 100,000 microseconds (`0x1fc5ad88`). Every 100 passes (10 s) print "waiting for node with nic %x at module %d slot %d at global barrier..." and then
   a dot line.
6. **Negative return.** It returns -1 only when the vector read fails, or when the peer is the global master and has the exception bit set or CPU mask `0xc`
   (it prints "Global barrier failed at line %d node %d"). Every other exit, including a line-number mismatch (warning only), returns 0.

So the routine neither retries a fixed count nor proceeds on a time-out: **once the retries "expire" nothing happens, because there are none; it waits
indefinitely** unless the peer's exception bit, headless mask or the abort key ends it. A log line "local=5355, NIC 0x...=5108" together with "has taken an
exception!" therefore means the peer took an exception after barrier 5108 and the waiter left through the exception bit; the line-number warning is a
consequence of that exception and not its cause.

**Conflicting account of the timeout, unresolved.** A separate survey of the same routine (the routine at `0xbfc39124`, read from the 6.5.30 PROM's disassembly and a live run) described the multi-node barriers as advisory: after a timeout the routine emits a warning, rate-limited to ten prints over the whole boot, and returns success so the caller enters the next phase, with no PROM revision field read anywhere in the routine despite the warning's wording suggesting a revision mismatch. It described the barrier as a mailbox in the NI scratch register at `0x600108`, where each call site posts a per-call-site id in bits 39:24 and peers vector-read and strict-compare it. The instruction-level read above finds the barrier bit in bit 17, no time-out at all, and only the Ctrl-C key, the exception bit and the headless mask as ways out. These cannot both describe one routine. Unknown which holds for each PROM release; reading `0x1fc39124` in the 6.156 and the 6.5.30 images side by side for a bounded loop count and a rate-limited warning would settle it. If a timeout exit exists, a node that is merely slow is released past a barrier unsynchronized, and the divergence surfaces as a fault in the next phase (the measured instance was a configuration record a peer had not yet written).

### What brackets the PCFG walk and the writer

In 6.156 `main` runs, in order: global barrier 5108 (`0x1fc523d0`), node-local barrier (`0x1fc52614`), a role test (`0x1fc585a8`, which tests the node's CPU count and enable bits to pick the processor that does the step),
the writer that fills the node's entry in the PROM configuration table (`0x1fc4a008`, call at `0x1fc5262c`), another node-local barrier (`0x1fc52634`), the role
test again, the table walk (`0x1fc49bc4`, call at `0x1fc5264c`, the load that faults when an entry's node field holds the `0xffff` sentinel, which sign-extends to a bad address, is at `0x1fc49c20`),
a node-local barrier (`0x1fc52658`), and global barrier 5355 (`0x1fc527e0`). So the writer and the walk run on the same lead processor, separated only by a
node-local barrier (`0x1fc5862c`), and both lie between the global barriers 5108 and 5355: no other node is waited for between writing an entry and walking it.
Established (disassembly of 6.156).

Consequences for traces:

- 5108 and 5355 are two different barriers in the same boot, not "generations", not a checksum of any region and not
  derived from the one-wire record: a node that reads 5108 from its peer while it sits at 5355 is simply at an earlier
  barrier. A difference of 247 is the distance in source lines between two call sites.
- A constant offset between two nodes' operands would mean the PROM versions differ by a few lines; the same image gives
  equal numbers.
- Each node's word is a single register in its own hub; both "images" the model may keep are the same register. A vector
  read returns the register's value when the request arrives at the peer; the PROM compares only what it reads at the
  moment, and re-reads in a loop (**inferred** for the timing, since the PROM's own code has no timestamp).
- The read of `0x2000a8` seen with the barrier is the MLAN (one-wire) control register used to read the hub NIC; it is
  unrelated to the barrier operand.

## Handing out node numbers

After the election and the first global barrier, in this order (**established**, source; matches the 6.156 sequence in
[prom-node-numbering.md](prom-node-numbering.md)):

1. every node ORs ADVERT_NASID_NONE (`0xffff`) into REG1;
2. the global master computes the numbers ([../../../platforms/ip27/node-ids-and-assignment.md](../../../platforms/ip27/node-ids-and-assignment.md)), sets the booted bit
   (51) in its own REG1 and in each headless hub's, then runs `distribute_nasids`: its own REG1 bits 15:0 get its number; for a headless hub (no processors) a routed
   read-modify-write sets the node field of that hub's NI_STATUS_REV_ID; for every other hub, a routed read-modify-write of
   that hub's NI_SCRATCH_REG1 sets bits 15:0;
3. a non-master local master sets its own booted bit (51) and polls its own REG1 bits 15:0 until they differ from `0xffff` (100 ms
   sleeps, keyboard escape); a local slave waits at the barrier; a node whose number never arrives prints "NASID not
   assigned by master";
4. everyone switches to the node-bits-zero uncached mapping, flushes, and then each local master writes the new number into
   its own NI_STATUS_REV_ID ("Changing node ID to %d", delays before and after) with its second processor held in a longer delay.

So node 0 does write node 1's REG1 number (or node 1's NI_STATUS_REV_ID if node 1 is headless) with an ordinary routed
vector read-modify-write; one register per hub is involved, and the same register is what node 1's own local read sees (a
vector access addresses the target hub's register by route, not a second copy). Whether such a write lands depends only on
the link being up, which it must be for the node to have been counted. **Established** for the sequence; the landing is
**inferred** from the following steps (node 1 polls the field and leaves the loop when it changes).

## The cross-node handshake word at 0x1a20000

The routine at 0x1fc3978c (6.156; callers 0x1fc395d0, 0x1fc399a0, 0x1fc543ac) reads a status byte at +8 (bit 0) and a data
byte at +0 of the register block at physical offset `0x1a20000` of the **node whose number it is handed** (the caller passes the
node's own number; the address is built as `0x9200000001a20000 + (node << 32)`). This is the system-controller (ELSC)
serial receive path with a timeout ("Message from ELSC", "ELSC not responding"). It is a status/data register pair of the
node's own junk-bus block, so it has no cross-node writer and is not a handshake between nodes (**inferred**: the strings and
shape of the routine, not a bus-level read). The one case where one node uses another's block is the headless-hub set-up
on the global master (**inferred**).

## Launching the other processors

The kernel (and the PROM on its own account) starts a processor by filling in its **launch block** and raising an interrupt
at it. **Established**.

- Directory: the kernel directory (KLDIR) is at offset 0x2000 of every node's memory; its launch entry says where the node's
  blocks begin (offset 0x2400 in the 6.5.7 header, size 0x400, two blocks of 0x200; the 6.156 code reads the entry at
  0x2008 and adds the slice stride, see [prom-node-numbering.md](prom-node-numbering.md)). A block is 0x100 bytes: magic, busy
  flag, entry address, its complement, argument, stack, global pointer, then three exception-handler slots.
- Waiter (the slave loop, 0x1fc04884): finds its own block from its own NI_STATUS_REV_ID node field and PI_CPU_NUM (so that
  field must hold the assigned number first, see the launch-wait question in the node-ids page), clears its pending bit
  (level 10 or 11, slice + 10), writes the magic and zeros the block, then loops: 20,000 reads of PI_INT_PEND0 bit `slice+10`
  (the raw pending bit, not gated by any mask), a flash of the LED register, and a check of the busy flag. It leaves when
  either is set, checks magic, busy flag and the entry/complement pair, then calls the entry with the stack and global
  pointer.
- Launcher (`launch_slave`, 0x1fc04bd0): writes entry, complement, argument, stack, global pointer, busy = 1 into the
  target node's block through the node-addressed alias, then writes `(slice + 10) | 0x100` to the target node's
  PI_INT_PEND_MOD (+0x90) to raise the pending bit. Cross-node, by an uncached node-addressed store; no mailbox register
  exists and the block is plain memory.
- **Mask:** the PROM never writes any PI_INT_MASK register for the launch levels. The waiter polls the pending bit directly, so
  no mask write by the slave or by the kernel is needed to wake it. (The kernel clears and sets masks for its own interrupts
  later.)
- Kernel side: `allowboot` calls the launcher once per CPU, waits about `BOOTTIMEOUT * min(cpus, 40)` microseconds, and
  prints "Processor #%d did not start!" if the CPU's `CpuId` has not been set, then panics "Cannot start without all CPUs".
- A processor can only be in the launch loop after the end of the PROM main routine ("Local %s entering slave loop"). A CPU
  that never arrives is still somewhere earlier: typical places are the local barrier (6.156 at 0x1fc58694, delay near
  0x1fc5ad68) or the "Waiting for my NASID" poll. Which one is **not** answered by the PROM alone: it needs a trace of the
  stuck processor's program counter.

## Unknown

- How long the barrier and the discovery waits take in real time on silicon (the deadlines are in microseconds of the hub
  clock; the observed skew between nodes is not held).
- Whether a vector read of a hub's NI_SCRATCH_REG1 returns a value older than the register's latest store (the PROM's
  polling loops make it irrelevant to the algorithm); would be settled by a paired timed read on real hardware.
