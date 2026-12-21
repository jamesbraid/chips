# IP27 PROM 6.156: node numbers, routing tables and reaching nodes beyond the partner

Question answered: on an Origin 2000 or Onyx2 with more than two nodes, how does the boot PROM number the nodes and program the router
and Hub routing tables, and what does a Hub need so that a processor on one node can interrupt a processor on a node that is not its
partner (nodes 2 and 3 of a four-node system, or any node past the first router)?

Image: IP27 CPU PROM 6.156, payload sha256 `c2c69bf33c375b43ec7ac511fab41ddf595be1b6838ae717e58a9a1273437fdd` (the same payload as
[prom-node-numbering.md](prom-node-numbering.md)). Addresses are payload load addresses, low 32 bits (`0x1fc4def0` is `0xc00000001fc4def0`).
Kernel: IRIX 6.5.30 `IP27/unix` (sha256 `567474674eaa83d36431e70f079a35819d0bc3ce1d4b4a2758b8e891b5acc463`), link addresses. Published:
*Origin and Onyx2 Theory of Operations*, 007-3439-002, printed pages 57 and 58 (router board types, connectors) and 80 to 83
(router ASIC, routing table). Public Linux mainline `arch/mips/sgi-ip27/ip27-smp.c`, `ip27-init.c` and
`arch/mips/include/asm/sn/gda.h`, read 2026-12-10.

Grades are the six of the manual-page rules: **established** (read in the shipped bytes, or run unchanged, address given),
**observed** (seen on identified hardware; none here), **software expectation** (a public driver or manual states it),
**inferred** (a reasoned reading), **approximation** and **unknown**. Nothing here was run on hardware.

## Answer

1. **The PROM does all of it; no software has to program a route.** The global master builds a table of every discovered Hub and
   router, numbers them, computes each table entry and writes every router and every Hub, before it hands node numbers out
   (main routine `0x1fc51d00` to `0x1fc51e34`; [prom-node-numbering.md](prom-node-numbering.md)). Established. The Linux IP27 port
   programs no router and no network-interface table; it reads the node list the PROM leaves (`gda.h`, `g_nasidtable`, 64 halfwords
   at GDA offset 128, as `ip27-smp.c` `cpu_node_probe` walks it). Software expectation.
2. **Numbers.** Two Hubs wired straight together (Origin 200, no router): the master gets 0 and its partner 1, and the PROM writes no
   routing table (the route calculation returns 0 when fewer than three objects were found, `0x1fc4dd9c`; before that gate it calls
   the arena allocator `0x1fc1ff64` and zeroes the arena offset global, store at `0x1fc4dd44`; it writes no table). With routers: the router
   holding the master gets number 0, each other router gets the sum of 2, 4, 8, 16 for its hypercube coordinate bits, and the Hubs of
   a router are numbered consecutively from the router's number, port 2 first and then port 1 (a lone Hub takes the router's
   number). A four-node deskside therefore numbers the master's router 0 (Hubs 0 and 1) and the other router 2 (Hubs 2 and 3, the
   one on port 2 being 2). Established for what the shipped code computes from a stated table; inferred for a real machine, whose
   wiring and discovery order were not captured.
3. **Tables.** Hub: 16 local entries at network-interface offset `0x638100` and 32 meta entries at `0x638000`, 8 bytes apart.
   Router: 16 local entries at register `0x70100` and 32 meta entries at `0x70000`, 8 bytes apart. A destination number `d` uses
   local entry `d & 0xf` when `d >> 4` equals the writer's own number `>> 4`, else meta entry `d >> 4`. Entries are turn counts
   (below). Established for the offsets, the split and the values; the names are the public Hub header's for the Hub tables and
   inferred for the router (no public IP27 router header).
4. **Reaching a non-partner node.** Nothing beyond those tables, the node number and the region mode. An interrupt to another
   node is a plain store to that node's Hub-register alias; the sender's tables carry it. Established that the PROM and the kernel
   do it that way; the Hub's acceptance of the store is inferred (no Hub document).

## What was read

| Routine | Address | Role | Grade |
|---|---|---|---|
| NASID calculation | `0x1fc4def0` | numbers routers and Hubs ("Calculating NASIDs", string `0x1fc65488`) | read in full by decompiler listing and run |
| Route calculation | `0x1fc4dd10` | fills each record's table words | driver read in full; helpers `0x1fc1fe10`, `0x1fc1fb4c`, `0x1fc1f978`, `0x1fc1f884` run, not read in full |
| Set one route | `0x1fc1e3ec` | writes the turn counts along one path | read in full |
| Nibble helpers | `0x1fc23884` set, `0x1fc238a4` get, `0x1fc238dc` hop count | 4-bit fields of a path or a table word | read in full |
| Distribution | `0x1fc4d8a8` | writes the tables and router registers ("Distributing routing tables", `0x1fc5e228`) | read in full and run |
| Remote write, remote read | `0x1fc5a854`, `0x1fc5a7a0` | by topology index, not node number | wrappers only; the network layer under them was not read |
| Discovery | `0x1fc4fe4c` and its callees | builds the table | strings and the record fields the routines above use only; not read in full |

The calculation and distribution routines were also run unchanged over a synthetic table
([../../../platforms/ip27/replay/ip27_route_replay.py](../../../platforms/ip27/replay/ip27_route_replay.py): Unicorn, the PROM image with console, vector accessors, environment
and timer stubbed). The table is built by the script in discovery order (breadth first from the master), so a result says what
the shipped code computes for that table, not what discovery produces. The tables the PROM wrote were then walked by an
independent forwarding model (turns as below); every hub pair arrived at the right Hub in every replayed topology.

## The record the routines work on

Record `i` is at table base + `0x200 * i`; the table header holds the object count at `+8`, the Hub count at `+0x10` (inferred: the
distribution compares it with 65) and the router count at `+0x14` (established: printed as "num_routers"). Established for the other fields the
routines above read.

| Offset | Hub | Router |
|---|---|---|
| `+0x20` | type 1 | type 2 |
| `+0x22` | NASID, -1 until numbered | router number, -1 until numbered |
| `+0x24` | flag word (bit 28 printed by the dump routine) | byte: "force local" (set by `0x1fc1fe10`) |
| `+0x26` | | flag half; bit 0 selects the second port-type array in the numbering (read as the meta-router flag, inferred) |
| `+0x30`, `+0x32` | halfword neighbour record, byte router port | |
| `+0x40 + 0x10*(p-1)`, p = 1 to 6 | | halfword neighbour record, byte `+2` neighbour's port, byte `+3` flags 0x10 and 0x20 |
| `+0x48`, `+0x88` | local table (16 words), meta table (32 words) | |
| `+0xa4`, `+0xe4` | | local table (16 words), meta table (32 words) |

A route is a 64-bit vector of 4-bit router exit ports, first hop in the low nibble, at most 15 hops (message "Max vector length 15
exceeded", `0x1fc64320`; hop count by `0x1fc238dc`).

### Vector route words (how the PROM reaches a router or a Hub that has no number yet)

**Established** from the PROM (read in full: `0x1fc23884`, `0x1fc238a4`, `0x1fc238dc`, `0x1fc1d984` to `0x1fc1dbe4`, `0x1fc46b84`, `0x1fc46f2c`, `0x1fc14ed0`) and the kernel's
`vector_write_node`, which stores the same word; the hardware's reading of the word is **inferred** (no Hub or router document).

- **Format.** The word is stored whole to NI_VECTOR (`+0x600208` of the target's own Hub, `sd` at `0x1fc14fdc`) before the register address and command go to NI_VECTOR_PARMS. It is up to 15 nibbles. Nibble `k` (bits `4k+3:4k`, first hop in
  bits 3:0) is the exit port, 1 to 6, that the `k`-th router on the path sends the message out of. A zero nibble ends the path: the hop count is the number of nonzero nibbles from the bottom (`0x1fc238dc`). A word of 0
  is valid and means the router the sending Hub hangs on.
- **What a nibble names.** The path starts at the router attached to the sending Hub, so the Hub's own link contributes no nibble (`0x1fc1dbc4`: a Hub source is replaced by its neighbour router). The last nibble is the port of the last router that faces the target.
  The target can be a router (the sender's own router is word 0) or a Hub (the last nibble is that router's port to the Hub: 5 or 4 on the module wiring below, 1 or 2 in the replay's synthetic topologies).
- **How it is built.** `0x1fc1dad4` searches by iterative deepening from depth 1 to 14 (the loop leaves when the depth counter reaches 15, `0x1fc1db80`), trying a router's ports 6 down to 1 at each level (`0x1fc1d9ac`), so it finds a shortest path and breaks ties toward the higher port. Each level
  prepends its port (`0x1fc46f2c` computes `port | (path << 4 * hops(port))`, which leaves the last hop lowest), and the finished word is nibble-reversed (`0x1fc1d984`) so the first hop is lowest. The result is cached in a 1024-entry table
  indexed by destination (`0x1fc46b84`). Failure returns -1.
- **Worked words for a four-node deskside, first version** (inferred: the same rule on a wiring assumed here, not read). The assumed wiring put the Hubs on ports 1 and 2 of each router and one link port `p`, 3 to 6, on both routers.
  From the master Hub on router 0: the router itself is `0`; the partner Hub on router 0 is the other Hub port (`1` or `2`); the far router is `p`; node 2 (the far router's port 2) is `p | 2 << 4` and node 3 (port 1) is `p | 1 << 4`. With
  `p` = 6 these are `0x26` and `0x16`. The rule is right; the wiring is not the module's. The next subsection redoes the words on the ports the PROM itself expects (Hubs on 5 and 4, link 6), where they are `0x56` and `0x46`.
- **What the wrappers pass.** The remote read and write wrappers (`0x1fc5a7a0`, `0x1fc5a854`) take a topology index, not a node number, and look the word up with the master as source (`0x1fc46b84` with source 0). The access runs through the same
  store sequence as the kernel's `vector_write_node` in [the Hub page](../../../devices/hub/README.md) (data, vector, age, parameters).

### Route words for the Origin 2000 module wiring, and the two statements of the rule

Two statements of the vector word disagreed on the numbers: the first version of the worked example above (`0x26`, `0x16`) and the vector table in QEMU's manual page for the SN0 router
(commit `e92e24c418d6` of its maintained branch, `docs/system/mips/sgi/hardware/router.rst`, "Table 6-1" of *Origin200/2000 IP27 PROM Technical Reference Manual*, 108-0170-001, p. 6-3, as that page
restates it; that manual was not opened here). QEMU's table lists, from N1 or N2: N1 `5`, N2 `4`, N3 `0x56`, N4 `0x46`, R1 `0`, R2 `6`; from N3 or N4 the node words swap and R1 is `6`, R2 `0`.

**Verdict: one rule, two wirings. Neither statement has the nibble order or the hop count wrong.**

| Point | PROM | QEMU's table | Same? |
|---|---|---|---|
| Nibble order | first hop lowest, last hop highest | "one per nybble, in reverse order", `0x512` leaves port 2 first | yes |
| What a nibble is | exit port, 1 to 6, of the next router on the path | output port number | yes |
| Hop count | nonzero nibbles from the bottom (`0x1fc238dc`) | 2 nibbles for a node on the other router | yes |
| Sender's own link | no nibble: a Hub source is replaced by its router (`0x1fc1dbc4`) | none: `0x4` is one hop | yes |
| Hub ports and link port | assumed 1 and 2, link `p` | 5 and 4, link 6 | no, wiring only |

*Derivation of the order (established, `0x1fc1d9ac`, `0x1fc1dad4`, `0x1fc46f2c`, `0x1fc238dc`, `0x1fc1d984`).* The search is recursive. At each router it takes an exit port `e` and calls `0x1fc46f2c(e, path)`, which returns
`e | path << 4 * hops(e)`; `hops` of one nonzero nibble is 1, so the new port goes in the lowest nibble and everything found earlier moves up. After the target is found the top-level routine
calls `0x1fc1d984` (`0x1fc1dbb4`), which rebuilds the word by taking the lowest nibble first and shifting the result up: it reverses the nibbles. So the search builds last hop lowest and the stored
word is first hop lowest. For N1 to N3: the first router (R1) exits on 6, giving `0x6`; the second (R2) exits on 5, giving `5 | 0x6 << 4` = `0x65`; the reversal gives `0x56`.
The sender's Hub is not a nibble: the routine swaps a Hub source for its neighbour router (`0x1fc1dbc4`) before it searches, and a target equal to that router is word 0 (`0x1fc1dbe0`).

*An independent constant (established for the bytes; the reading of the word is inferred).* The routine at `0x1fc470a0`, which probes the partner Hub on the same Crossbow, builds its route not by searching but as
`0x1fc46f2c(6, 4 or 5)` (`0x1fc470e0` to `0x1fc470f4`), that is `0x46` or `0x56`, with bit 0 of a per-node value (`0x1fc5485c`) choosing 5 over 4, and passes it unreversed with register offset `0x600100` to
`0x1fc53954`. The one-hop branch (`0x1fc4712c` to `0x1fc47160`) uses the bare `4` or `5`, the opposite choice for the same bit (the other board on the same router). So the shipped PROM puts node boards on router ports 4 and 5 and the inter-router link on port 6, the wiring QEMU's table
and machine use, and writes a first hop of 6. Read with the last hop lowest, `0x56` would have the first router leave on 5, straight into a Hub that cannot forward the second nibble; only first hop lowest reaches the partner (inferred).

### The partner probe and a module wired as a Star Router

The discovery loop (`0x1fc4fe4c`) checks each Hub's partner on the same Crossbow: `0x1fc46f64` reads the Crossbow and the
partner's link, and `0x1fc470a0` then reads the partner's network interface through the fabric at the fixed vector `0x56` or
`0x46` (out Router port 6, then port 5 or 4), the route to the partner through two Standard Routers (*Origin200/2000 IP27 PROM
Technical Reference Manual*, 108-0170-001, Table 6-1; **established** as the manual's table, **software expectation** for the
PROM's use of it, read in the listing). The two-nibble word assumes the second Router sits one inter-Router link away.

A module wired as a Star Router has Router port 6 leading directly to a Hub (the Star Router carrier has no registers of its
own; see [the Router register map](../../../devices/router_origin2000/register-map.md)). The vector `0x56` or `0x46` sent from a
Hub on that module therefore reaches a Hub with one route nibble still unconsumed. What the Hub's network interface does with
a request that arrives with route steps left over is **unknown** (the Hub network interface page,
[`devices/hub_ni`](../../../devices/hub_ni/README.md), leaves an unanswerable vector open). The stock PROM treats a failed partner
probe as "Peer HUB detected on Xbow but no NUMAlink connection" (the string at `0x1fc5ea99`; the print site was not read for
this page), rediscovers the network, and after repeated inconsistent results prints "Repeatedly inconsistent discovery
results; timing out" and stops (the second string is on [PROM multiprocessor start](prom-multiprocessor-start.md)).

SGI shipped Star-wired deskside Origin 2000 systems, so real hardware must answer that probe somehow (**inferred** from the
product history; no source here states how). The deskside's three- and four-node rows in the published module tables use two
Standard Routers, the fit the PROM probe is known to work on (**established** for the PROM's expectation, per the vector rule
above). Which of two readings holds, a Hub that answers a request with leftover route steps (consuming or ignoring them) or a
Star carrier whose Router port 6 is wired so that the second step is real, is **unknown**; it would be settled by a capture
of a Star-wired deskside's discovery trace, or the Hub network interface specification.

*Where the first version came from.* It assumed Hub ports 1 and 2, because the replay's synthetic topologies hang the Hubs there. With node ports `n` and link `p` the word for a Hub on the far router is `p | n << 4`:
`6 | 2 << 4` = `0x26` for the old assumption, `6 | 5 << 4` = `0x56` for the module. This probe never uses ports 1 and 2 for a Hub; the replay's port 1 and 2 topologies remain valid as tests of the numbering and table code, not as the module's wiring.

*One real difference.* QEMU's table lists a vector for a node to itself (N1 `5` from N1, N2 `4` from N2). The PROM's search returns none when source and target are the same Hub (`0x1fc1db00`; the cache front end `0x1fc46b84` also returns -1 when source and target are both record 0),
so those cells are not something it computes. They are what the rule gives if the packet turns round in the sender's own router. This is a gap in what the PROM asks, not a disagreement.

**Wiring QEMU's machine builds** (its catalogue entry `origin2000-deskside`, three and four nodes; port numbers in the topology file and the generated machine list agree): router R1 port 5 to N1, port 4 to N2, port 6 to R2 port 6; R2 port 5 to N3, port 4 to N4. Three nodes have no N4.
With this wiring the PROM's own numbering code (replay) gives R1 number 0, R2 number 2, and N1 to N4 the Hub numbers 0, 1, 2, 3: the Hub on the higher port takes the lower number, as it does for ports 2 and 1 in the first version.

**Words from the PROM's rule on that wiring** (inferred, as a computation: N1's row was derived by hand above, and the PROM's own search, `0x1fc1dad4` with skip count 0, run unchanged in the replay on this wiring returns every word in the table).
Rows are the sender; `-` is a self cell the PROM does not compute, with QEMU's value in brackets.

| From \ to | N1 | N2 | N3 | N4 | R1 | R2 |
|---|---|---|---|---|---|---|
| N1 | `-` [`5`] | `0x4` | `0x56` | `0x46` | `0x0` | `0x6` |
| N2 | `0x5` | `-` [`4`] | `0x56` | `0x46` | `0x0` | `0x6` |
| N3 | `0x56` | `0x46` | `-` [`5`] | `0x4` | `0x6` | `0x0` |
| N4 | `0x56` | `0x46` | `0x5` | `-` [`4`] | `0x6` | `0x0` |

With three nodes drop the N4 column and row; every remaining cell is unchanged. What each word says (low nibble first):

| Word | Nibble 0 | Nibble 1 | Reaches |
|---|---|---|---|
| `0x0` | none | none | the router the sender hangs on |
| `0x4`, `0x5` | the sender's router exits on 4 or 5 | none | the partner Hub on the same router (N2 or N1 from the other; N4 or N3 on the far router) |
| `0x6` | the sender's router exits on 6, the link | none | the other router |
| `0x56` | exit 6 to the other router | that router exits on 5 | the Hub on its port 5 (N3 from N1 or N2; N1 from N3 or N4) |
| `0x46` | exit 6 | exit 4 | the Hub on its port 4 (N4 from N1 or N2; N2 from N3 or N4) |

**Who asks.** Every caller of the cache front end passes source record 0, the master Hub, and skip count 0 (`0x1fc49078`, `0x1fc4ac80`, `0x1fc4b114`, `0x1fc4c92c`, `0x1fc4db50`, `0x1fc4e9d0`, `0x1fc4f068`, and the
wrappers at `0x1fc5a7c8` and `0x1fc5a87c`). So the PROM computes only the master's row: N1's when N1 is the boot node. The other rows are the same routine given another source, which the PROM never does.

**Ratings.**

- The rule, including nibble order, hop count and the missing nibble for the sender's link: **established** from the PROM addresses above.
- The words for this wiring: **inferred** (a computation from the rule and QEMU's port assignment, checked by running the PROM's search; the hardware's own reading of the word, and the module's real port wiring beyond what `0x1fc470a0` expects, are not established).
- QEMU's table, `5 4 0x56 0x46 0 6` and its swap: **as stated on QEMU's page**, which rates it established from the printed table. It agrees with the rule in every cell the PROM can compute, so no correction is needed; the self cells are outside what the PROM computes.

## Numbering (`0x1fc4def0`)

- It checks that the master record is a Hub. For a Hub whose neighbour is another Hub: with neither numbered, the master gets 0 and
  the neighbour 1 (`0x1fc4e848` to `0x1fc4e86c`). With the master already numbered, the neighbour gets 1 when the master is 0 and 0
  otherwise (`0x1fc4e694` to `0x1fc4e6a4`); with only the neighbour numbered, the master gets the same (`0x1fc4e848` to `0x1fc4e858`).
  Established.
- With a router neighbour it classifies each router's six ports ("Port types, pre dimension assignment") and finds where the router
  links begin: the dimension count is from the number of ports that are router links. It then assigns hypercube dimensions to
  link ports scanning ports in the order 6, 1, 2, 3, 4, 5 (`0x1fc4e32c` loop: port index `n mod 6` for `n` = 5 to 10).
  Established for the scan order; replay shows the effect: one link on any of ports 3 to 6 gives the far router number 2, and in a
  four-dimensional cube the link on port 6 is bit value 2, port 3 is 4, port 4 is 8 and port 5 is 16. The Hubs of a router
  take consecutive numbers from its number, port 2 before port 1, in every replayed case (a router with only port 1 populated
  numbers that Hub with the router's own number). The code that orders the ports was not located; that rule is the replay's.
- Both ends of a router-to-router link have to use the same port number. Replay with the two ends on different ports failed in 12 of 16
  port pairs (the calculation returns -1 after "check_module" lines), and succeeded in the four equal pairs with identical numbers.
  Established for the replayed input.
- The master's router is 0 whichever router the master hangs on; the order Hubs were discovered in does not change the numbers
  (replay, the master on port 2 or on the far router).
- Afterwards the main routine adds the `NASIDOffset` environment value to every Hub number and switches the machine to coarse
  regions when a number reaches 64 (`0x1fc51dc4` to `0x1fc51df0`; [prom-node-numbering.md](prom-node-numbering.md) step 6).
  Established.
- Replay with the Hubs on ports 5 and 4 and the link on 6 (the module wiring above, which `0x1fc470a0` expects) numbers and forwards correctly, and gives the higher port the lower Hub number.
- Not settled: Hubs on router ports other than 1, 2, 4 and 5, meta routers (flag bit 0) and more than 64 Hubs: four link
  ports allow at most 32 Hubs in a replayed cube, so the replay cannot exercise the coarse path.

## Routes and table values (`0x1fc4dd10`, `0x1fc1e3ec`)

- A router has six ports, numbered 1 to 6, and a table word per destination with one 4-bit field per exit port of that router:
  field `x - 1` is the one the PROM fills for a message leaving by port `x`, and it holds the turn count the *next* chip applies,
  counted clockwise modulo 6 from the port the message enters that chip on to that chip's exit port (`0x1fc1e6ac` to `0x1fc1e75c`: the
  field index is the router's own exit port minus 1, the value is computed from the far end's entry port; the same arithmetic is in
  the 6.5.7 discovery source). Established for what the PROM writes; the chip indexing the word the same way is a software
  expectation (the PROM writes tables the chip must read back that way, and the register description names the fields by port).
- **Hub entry for destination `d`**: `(first exit port - the router port the Hub hangs on) mod 6`, stored as the whole word
  (`0x1fc1e4d4`, `0x1fc1e510`). Example, four nodes, the Hub on router port 2 sending to the far router over port 3: 1; to the Hub
  on port 1: 5.
- **Router entry**: pipelined as the published manual says (*Theory of Operations* p. 83: each router chooses the direction for the
  next router). The word at router A for destination `d` holds, in field `x - 1` where `x` is the port A sends the packet out of,
  the turns that next router must take (counted from the port the link enters it on). Field `x - 1`, not the next router's entry
  port, is the index; the two coincide only when both ends of a link use the same port number. A router's own directly attached Hubs have no entry, because the Hub's
  table already gave the first router's turn. Established by `0x1fc1e5b0` to `0x1fc1e75c` and by the forwarding check on the
  written tables.
- Which table: Hub and router use local entry `d & 0xf` when the destination's `>> 4` equals their own number `>> 4`, else the meta
  entry `d >> 4`; a router with the force-local byte set always uses its local table (`0x1fc1e6f4` to `0x1fc1e72c`). Established. With
  fewer than 16 numbers every destination is local; a 32-Hub replay uses the meta table for numbers 16 to 31 and all 992 pairs
  deliver.
- The values the PROM leaves in entries it does not write (a router's entries for its own Hubs, unreachable destinations) are
  what discovery put there. Replay started them all ones; the real fill is **unknown** (route: read a router's table after the
  PROM has run).

Replayed four-node deskside (router A ports 1 and 2 hold Hubs 1 and 0, port 3 linked to router B port 3, B ports 1 and 2 hold Hubs 3
and 2). Hub 0 local table: entry 1 is 5, entries 2 and 3 are 1. Hub 3: entries 0 and 1 are 2, entry 2 is 1. Router A word for
destination 2 has field 2 (exit port 3) equal to 5, for destination 3 field 2 equal to 4 (B reached on port 3, then out of port 2 or 1).

## What the PROM writes (`0x1fc4d8a8`)

Established, read in full and run.

1. The local Hub's own tables from the master's record: 16 words to `0x9200000001638100` onward and 32 to `0x9200000001638000`
   onward (`0x1fc4d924` to `0x1fc4d960`).
2. For every other record, in index order, by remote write (index, offset, value; the path is the route cache entry):
   - **Hub**: 16 words to offset `0x638100 + 8i` from record `+0x48`, then 32 words to `0x638000 + 8j` from `+0x88` (`0x1fc4da00`
     to `0x1fc4da7c`).
   - **Router**: read register `0x18`; with at most 64 Hubs (`+0x10` below 65) clear bits 35:28 and set bit 33 (field 0x20), else clear
     47:36 and 35:28, set bits 47:37 to 0x57f and bits 35:29 to 0x7f, clear bit 0; write it back (`0x1fc4dac8` to `0x1fc4db38`). Then set
     the route timeouts (`0x1fc3c5cc`, 10000 and 3,000,000). Read register `0x20`, set bits 59:56 to the router number's low four
     bits and bit 60, write. Read register `0x10`, set bit 11, bit 12 from the force-local byte and bits 10:6 to the router
     number `>> 4`, write (a router with no number prints "metaid == -1" and is given 0, `0x1fc4dcf8`). Then 16 words to `0x70100 + 8i`
     from record `+0xa4` and 32 words to `0x70000 + 8j` from `+0xe4` (`0x1fc4dc64` to `0x1fc4dcd8`).
3. The kernel's `router_init` (`0xc00000000001c084`, read to `0xc00000000001c1f8`) reads register `0x18` and, when bits 35:28 are not
   32, clears them (mask `0xfffffff00fffffff`, `0xc00000000001c1b8`) and sets bit 33; when a kernel flag is set it clears bit 0,
   masks bits 47:36 (`0xffff000fffffffff`) and ORs in 0x57f << 37 (`0xc00000000001c1d4` to `0xc00000000001c1f8`). So the register layout
   above is the one both sides use. Established for both sides' stores; the field names are unknown (the public router header
   describes the other chip generation, [devices/router/README.md](../../../devices/router/README.md)).

The router registers at `0x70000` and `0x70100` sit in what the kernel's port-block formula (`port << 16`) calls port 7, and
registers `0x10`, `0x18` and `0x20` in the global block. Inferred.

## Interrupts to a node past the partner

- **Launch.** The PROM's launch slot stores `(slice + 10) | 0x100` to `PI_INT_PEND_MOD` through `0x9200000001800000 + (nasid << 32) + 0x90`
  ([prom-node-numbering.md](prom-node-numbering.md), launch handshake). Established.
- **Inter-processor interrupt.** `sendintr` (`0xc000000000039640`, read in full) takes the target processor's record, reads its node
  from the halfword at `+1060` and its slice from the byte at `+1312`, and stores `107 + slice` (or `7 + slice` for action code
  0xab) ORed with 0x100 to the same register in the node alias (pool word `gp - 24584` = `0x9200000001800000`). Established. Linux
  does the same (`ip27-smp.c`: `REMOTE_HUB_SEND_INTR(cpu_to_node(destid), irq)`). Software expectation.
- **Per-node enable.** `intr_connect_level` (`0xc0000000000383ec`) programs the target node's interrupt mask registers through the
  same alias ([devices/hub/README.md](../../../devices/hub/README.md)); Linux sets the masks of every node the same way. Established.
- **I/O interrupts.** `hub_intr_alloc` (`0xc00000000003bd0c`) fills the handle with the target address `0x800001800090 + (nasid << 38)`
  (pool word `gp - 23864`) and the level; the I/O chip writes the level there, so the target node's number is in the address. That
  the local Hub's I/O interface forwards that write over the network is inferred. The I/O interrupt destination register
  (`IIO_IIDSR`, [devices/hub/README.md](../../../devices/hub/README.md)) is written only for the Hub's own error interrupt in the code read.
- **So a Hub needs**: its own node number and the region mode the PROM set (fine below 64, coarse otherwise); local and meta table
  entries in its network interface for the target number; router tables that carry the packet (all written by the PROM); and, at
  the target, the node number and an interrupt mask the kernel sets. No separate interrupt-routing table is programmed by either side.
  Inferred from the absence of any other store in the routines above.

**A published capture of a three-node module.** A public forum posting (2013, nekonomicon forum thread 3/16727716) gives an
Origin 2000 PROM 6.156 boot with `hinv -v` (record 01) and IRIX `hinv -v` listings with three node boards (02) and four (03).
The three-node listing shows working boards in XIO slots IO2, IO4, IO5, IO6 and IO7 (**observed**, `hinv` text). The thread
mentions the machine's MMSC display, the rack's controller, so the machine is probably a rack module (**inferred**); a
deskside capture, which would show two Standard Routers for three nodes, was not found, so whether this listing is a rack
module or a deskside is **unknown** (the poster's photographs or a board list naming the enclosure would settle it).

## Unknown, and the smallest read-only test

| Item | Test |
|---|---|
| What discovery fills in table entries the calculation does not write | Read a router's register `0x70100` to `0x70178` and the Hub's `0x638100` table after the PROM has run on a machine with routers; vector reads, which the PROM itself issues, change nothing |
| The real wiring and discovery order of a deskside, and the router port numbers of the inter-router link | The PROM's own topology print ("Master System Topology Graph", `0x1fc4e888`) from a published console capture of a three- or four-node system |
| Where the shipped code orders the Hubs of one router (port 2 before port 1), Hubs on router ports other than 1 and 2, meta routers, more than 64 Hubs | A published capture of a larger system; the replay cannot reach them with six-port routers |
| Where the PROM writes the GDA node table the kernel reads | Find the store through the GDA magic (`0x58464552`; reads at `0x1fc38268`, `0x1fc1133c`) in the PROM monitor, which was not read |
| Whether the Hub accepts a remote interrupt-modify store with no further setup | No Hub document is held; a capture of the Hub's protection registers after the PROM has run |
| What the I/O interface does with the `0x800001800090 + (nasid << 38)` write | Read the Hub's I/O interface address decode in the same capture |
| The discovery routine itself (`0x1fc4fe4c` and callees) | Read it in full; the table the replay builds assumes breadth-first order |

## How to repeat

Unpack the payload of `root/firmware/ip27prom.img` (SGI Version 6.156) from the PROM image, then point `IP27_PAYLOAD` at it:

```
IP27_PAYLOAD=<unpacked ip27prom payload> python3 platforms/ip27/replay/ip27_route_replay.py \
    2node-null-router 3node 4node 8node-square 16node-cube 32node-cube
```

`ip27_route_replay.py --check` asserts the Hub numbers and the forwarding result recorded above for the small topologies, and the vector words for the Origin 2000 module wiring.
`ip27_route_replay.py --vectors origin2000-4node origin2000-3node` prints the PROM's vector word for every source and target pair.
