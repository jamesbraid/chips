# IP35 PROM: the global barrier routine and the places the boot calls it

The master's boot calls one barrier routine, `0x1fc5ea08`, ten times with a source line number as its argument; this page lists the sites, what the routine does on the master, and the order of the master's steps between the NASID walk and the first barrier after it. The barrier's wait loop and delay are on [the L1 link and delay-loop page](prom-l1-link-and-delay-loop.md), the lead test on [the lead-test page](prom-lead-test-and-shared-uart.md), the route and NASID steps on [the MetaRouter page](../../../platforms/ip35/metarouter-route-and-roles.md) and [the NASID page](../../../platforms/ip35/nasid-numbering.md).

Labels as in [AGENTS.md](../../../AGENTS.md). Addresses are of the unpacked `ip35prom` segment of SGI Version 6.210 (sha256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`, load address `0x1fc00000`). Everything here is read from instructions; nothing was run.

## Call sites (established)

`li a0,N` before each `jal 0x1fc5ea08`:

| Line number N | Call site | Where in the boot |
|---|---|---|
| 4315 | `0x1fc60c04` | first barrier after discovery |
| 4348 | `0x1fc60c70` | second, still before the NASID walk |
| 4823 | `0x1fc611e8` | after node-ID distribution |
| 4928 | `0x1fc6139c` | later in the same master routine, after 4823 |
| 5089 | `0x1fc61550` | later in the same master routine, after 4928 |
| 5300 | `0x1fc61914` | after 5089, the last call site in this routine |
| 7714, 7715 | `0x1fc5bad4`, `0x1fc5bb28` and again `0x1fc5bd7c`, `0x1fc5bd98` | pairs of sites in routines at `0x1fc5babc` and `0x1fc5bd6x`; each pair surrounds a delay (1000 times the value returned by `0x1fc6b5d0`) and a lead-only call to `0x1fc578ec` |

The text of the message the routine prints is `Global barrier (line %d)` (hardware path: `HW Global barrier (line %d)`, `... passed ...`, `... failed ...`; failure: `> Global barrier failed at line %d node %d`). The strings sit around file offset `0x6f46a` to `0x6f4e3`.

## What the routine does (established)

1. It calls the lead test (`0x1fc68f64`) first and returns at once when the CPU is not a lead (`0x1fc5ea14`, branch at `0x1fc5ea30`).
2. The hardware path (re-read). The routine reads the hub's own scratch 1 through its local alias (`0x9200000001608008`, the pointer
   at `gp - 0x7ee8`; the barrier's own line and phase writes store through the same pointer). When bit 41 of it is set the routine
   prints "HW Global barrier (line %d)" and calls the hardware wait `0x1fc5860c` with arguments 9 and `0xee6b280` (250,000,000). A
   zero return means success: the routine prints "HW Global barrier passed (line %d)" and returns 0 at once, without the software
   handshake (`0x1fc5ea78` branch to `0x1fc5ed28`). A non-zero return prints "HW Global barrier failed (line %d)", clears bit 41 of
   scratch 1 with the mask `0xfffffdffffffffff` (`0x1fc5ea88` to `0x1fc5ea94`) and falls into the software handshake below. Whether
   bit 41 is ever set on a stock boot was not found: no store of it appears on the barrier's own path.
3. Otherwise it prints `Global barrier (line N)` and goes to the software barrier. The master (the second lead test at `0x1fc5eab8`, plus bit 0 of a second global word) writes its own word with the line number in bits above 19 and bit 13 set (`0x1fc5eaf8`), then walks the discovery table from entry 1 in 1 KiB records. For each record of kind 1 (hub) whose flag word at `+0x24` has neither bit 16 nor bit 28 set, it calls the wait `0x1fc44758` with argument 1 (the **set** pass), and prints a progress line when bit 30 of the same flag word is set. It then clears bit 13 of its own word and makes a second pass over the same records with argument 0 (the **clear** pass, `0x1fc5ec24`). Routers are never waited for.
4. A non-master lead takes the other branch (`0x1fc5ec70`): it writes its own word and calls the wait on its own entry.

So each barrier is a set pass over every non-headless hub followed by a clear pass, in discovery order. The mechanism and the wait's per-poll delay are the ones on the pages linked at the top.

### The handshake, per role (software expectation, re-read at `0x1fc5ea08` to `0x1fc5ed24`)

The barrier line number is stored in bits 34:19 of the lead's own scratch 1 (the line is shifted left 19, the old field cleared with
`0xfffffff80007ffff`) and the phase is bit 13. A lead writes only its own scratch 1, by local store to
`0x9200000001608008`; it reads other hubs' scratch 1 only by vector read. No interrupt, router register or route table is used.

| Step | Global master (lead with II scratch 0 bit 0) | Every other lead processor |
|---|---|---|
| 1 | own scratch 1: bits 34:19 := line, bit 13 := 1 (`0x1fc5eaf8` to `0x1fc5eafc`) | own scratch 1: bits 34:19 := line, bit 13 left as it is (0 in a normal pass) (`0x1fc5ec98`) |
| 2 | for each discovery entry from 1 that is a hub, not headless (flag `0x10000`) and not outside the reset space (flag `0x10000000`): wait for that hub's bit 13 = 1 | wait for the master's bit 13 = 1; the master's entry index is the word at `+0x18` of the discovery table header |
| 3 | own bit 13 := 0 (`0x1fc5ebbc`) | own bit 13 := 1 (`0x1fc5ecc0`) |
| 4 | for the same hubs: wait for bit 13 = 0 (`0x1fc5ec24`) | wait for the master's bit 13 = 0 |
| 5 | prints "Global barrier passed." | own bit 13 := 0 (`0x1fc5ece4`), prints "Global barrier passed." |

One poll of the wait (`0x1fc44758`):

1. it looks up the vector route from entry 0 to the target (`0x1fc5306c`) and vector-reads the target hub's `0x608008`. A missing
   route or a failed read prints "Internal error: could not find route to dest %d" or "Vector read error: ...", then
   "> Global barrier failed at line %d node %d", and the barrier returns failure (-1): a broken path does not hang;
2. it passes when bit 13 has the wanted value. On a set wait whose bits 34:19 differ from its own line it prints
   "*** Barrier sync warning: ... (promrev mismatch?)" and still passes; a counter limits the warning (the limit of 10 is re-read at
   `0x1fc44854` and `0x1fc4488c`, and a further line prints when the tenth is reached);
3. otherwise, when the target is not the master, target bit 40 (ignored when flag-word bit 56 is set; the barrier later prints
   "*** %S has taken an exception! Continuing...") or bit 35 means "drop this hub": the routine ORs `0x10000` (bit 35) or `0x40010000`
   (bit 40) into the hub's entry flag word at `+0x24`, so later loops treat it as headless, and the wait passes. Either bit on the
   master fails the barrier (re-read: `0x1fc448ec` to `0x1fc44934` for bit 40, `0x1fc449d8` to `0x1fc449f8` for bit 35). A Ctrl-C on the
   console also ends the wait;
4. otherwise it waits 100,000 delay units (`0x1fc4497c`, loaded as `0x186a0`) and polls again with no timeout. After every 100
   failed polls (`0x1fc44968` modulus) it prints, without a verbosity flag, "waiting for node with nic %x at module %M at global
   barrier..." the first time and ".." after; the NIC and module are those of the hub being waited on (`0x1fc449c4`).
The delay unit is read as microseconds, so 100 ms a poll (inferred: the routine scales through the hub's clock control register and
the scaling was not resolved); the number of units is read.

A hang at a global barrier therefore means every vector read is answered and the answered bit 13 never reaches the wanted value; the
console line names the hub.

## Who calculates and who waits for a number (established, IP35 PROM 6.210)

The global master is the lead processor whose hub has II scratch 0 bit 0 set. At `0x1fc60e08` such a lead goes on to calculate NASIDs. A lead without the bit prints `Local Master: Waiting for my NASID ...` (`0x1fc61bc8`) and waits for its number. A processor that is not its node's lead prints `Local Slave : Waiting for my NASID ...` (`0x1fc6218c`) and waits in the node-local rendezvous for its lead, so "Local Slave" names a processor, not a hub; a hub behind the other router reports through its lead's "Local Master" line. Both lines need a PROM verbosity flag.

A waiting lead polls its own scratch 1 bits 11:0 every 100,000 delay units until they are not `0xfff` (`0x1fc62364` to `0x1fc62374`), with no timeout, and Ctrl-C ends the wait (the wait interval of about 100 ms is inferred). It then prints ` finished  waiting for nasid`, formats `*** NASID assigned to %d` for a logging call tagged `NASID` (whether it reaches the console was not traced), prints `Changing node ID to %d`, programs its revision word and enters barrier 4823. Nothing else releases it: a hub behind the second router is released only by the master's vector write of its scratch 1 arriving through both routers. The master's distribution loop tests only the entry type and the headless flag, never a partition ID (`0x1fc5cd20` to `0x1fc5cd6c`), so distribution reaches every hub machine-wide.

## Order of the master's steps after the walk (established)

From the calls of the master's routine (`0x1fc60df0` to `0x1fc61130`) and the message strings they print:

| Step | Call | Text printed |
|---|---|---|
| NASID calculation | `0x1fc60e48` calls `0x1fc5d63c` | `Calculating NASIDs`; failure `NASID calculation failed` |
| NASID offset and region size | `0x1fc60e58` to `0x1fc60f80` | `NASIDOffset` warning, `Setting region size` when a number is 64 or more |
| Topology printout | `0x1fc60fc0` calls `0x1fc5e160` | `Master System Topology Graph` (that `0x1fc5e160` is the printer rests on the adjacent string; **inferred**) |
| Route calculation | `0x1fc60fc8` calls `0x1fc5d450` | failure `Router table calculation failed` |
| Route table distribution | `0x1fc60fd8` calls `0x1fc5cff0` | `Distributing routing tables`; failure `Router table distribution failed` |
| Two helpers at `0x1fc61060` and `0x1fc61088` | `0x1fc5cf3c`, `0x1fc5ce88` | not read |
| Node-ID distribution | `0x1fc610a8` calls `0x1fc5cc60` | `Distributing NASIDs`; failure `Node ID distribution failed` |
| Barrier 4823, then later 4928, 5089, 5300 | sites above | as above |

The offset add, the 64-or-more branch, the headless-hub marking loop (`0x1fc61000` to `0x1fc610a4`) and the routine `0x1fc578ec` called between 7714 and 7715 (called from `0x1fc5bb0c`, `0x1fc5bc30` and `0x1fc5bd84`; that it is the CPU-less node initialiser is read: it prints `Initializing headless node at nasid %d` at `0x1fc579d0` inside it, and the [memory-controller page](prom-md-config.md) names the same routine the per-node routine; see [initialising CPU-less nodes](../../../platforms/ip35/partitioning.md#initialising-cpu-less-nodes-software-expectation-prom-6210)) were read as code only and not exercised.

### Verbose-only lines and the route entry cleared around barrier 4823 (software expectation, re-read)

The master's step lines "Master System Topology Graph (pre-nasid_assign):", "Calculating NASIDs", "Calculating routes",
"Distributing routing tables" and "Distributing NASIDs" are all printed by the verbose-gated routine `0x1fc67d4c` (see
[the numbering text switch](../../../platforms/ip35/nasid-numbering.md#what-turns-the-numbering-text-on-software-expectation-code-re-read)), so none prints
without debug switch `0x0004` or `verbose 1`. The failure texts of the steps ("NASID calculation failed", "Router table calculation
failed", "Router table distribution failed", "Node ID distribution failed") use the unconditional routine, and each is followed by the
failure-indicator call with codes `0xac`, `0xad`, `0xae`, `0xaf` and a branch back into the normal path.

Right after "Changing node ID to %d", each lead reads its own hub's local route-table entry 0 (`0x9200000001681000`, the local alias
of `0x681000`, from the pointer at `gp - 0x7bb8`), stores 0 there in the delay slot of the call to barrier 4823 (`0x12d7`, at
`0x1fc611dc` to `0x1fc611f0`), and stores the old value back after the barrier. Why is unknown. Inferred: value 0 is turn 0 at the first
router, which would send a table-routed packet for NASID 0 back where it came from; the barrier's own traffic is vector traffic and
does not depend on that entry.

After the number change each lead builds node addresses from its new number n: the vector engine through
`0x9200000001800000 + (n << 33) + 0x60c0xx`, the discovery table at `0xa800000002000000 | n << 33` (the barrier reads the master's
index from it), and the route cache at `0x9600000003000000 | n << 33` (software expectation: `0x1fc5eae4` to `0x1fc5eaf4`,
`0x1fc530bc` to `0x1fc530d4`). That the hub decodes these as its own registers and memory is inferred, as on
[the local block page](../../../devices/bedrock_lb/README.md).

## Sources

- SGI Version 6.210 IP35 CPU PROM, routines named above.
