# More than one node: the Altix 4700 IRU backplane and what the SHub 2 PROM does with peers

Question. A model of an Altix 4700 with several blades has to answer the SHub 2 PROM as the IRU's routers, router controllers and peer SHub 2s would. Which router port does each blade reach, what identity does each router give, and what do the nodes exchange? The discovery crawl, the router accesses and the router mailbox are on [the router-discovery page](../../../devices/shub/shub2-router-discovery.md); the local port test and the vector engine are on [the neighbour page](../../../devices/shub/shub2-numalink-neighbour.md); what makes two objects one is on [the object-count page](numalink-object-count.md).

Sources. The SHub 2 PROM is snprom 10.54 (image sha256 `3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793`), read in an `ia64-linux-gnu-objdump` listing at base `0xff400000`; nothing on this page was run or read from hardware. The wiring comes from the Altix 4700 System User's Guide 007-4823-003 (Figure 3-4, printed p.54) and from the L1 program in IRIX 6.5.30 `l1.bin` for the ARM Linux L1 (L1 1.44.0, program sha256 `b33154e53b00531623db6ff365e80b1c1825bc9427961c59fdc132c24f0c819e`).

Labels: **established** (read in the listing, the L1 program or the guide), **inferred** (reason given), **unknown** (route given).

## The IRU backplane wiring (established)

The IRU has two router boards, in slots 10 and 11, each with two NL4 routers, A and B. The guide's figure draws them as the upper and lower board with lettered ports; the L1's connection tables give the same twenty blade links. Port A to H is port number 1 to 8 in the PROM's chip words and route nibbles ([the router page](../../../devices/router_nl4/README.md)).

- A blade's NI0 goes to the slot 10 board, NI1 to the slot 11 board.
- On each board, port 1 (A) of router A connects to port 1 of router B. The two boards have no link to each other on the backplane.
- Ports 7 and 8 (G, H) of every router go to the IRU's front NUMAlink connectors, eight in all.

| Blade slot | NI0 goes to | at port | NI1 goes to | at port |
|---|---|---|---|---|
| 0 | slot 10, router A | 6 (F) | slot 11, router B | 2 (B) |
| 1 | slot 10, router A | 5 (E) | slot 11, router B | 3 (C) |
| 2 | slot 10, router A | 4 (D) | slot 11, router B | 4 (D) |
| 3 | slot 10, router A | 3 (C) | slot 11, router B | 5 (E) |
| 4 | slot 10, router A | 2 (B) | slot 11, router B | 6 (F) |
| 5 | slot 10, router B | 6 (F) | slot 11, router A | 2 (B) |
| 6 | slot 10, router B | 5 (E) | slot 11, router A | 3 (C) |
| 7 | slot 10, router B | 4 (D) | slot 11, router A | 4 (D) |
| 8 | slot 10, router B | 3 (C) | slot 11, router A | 5 (E) |
| 9 | slot 10, router B | 2 (B) | slot 11, router A | 6 (F) |

The L1 tables are `th191010_slot0_portConn` to `th191010_slot9_portConn`, `th191010_rtru_portConn` (slot 10) and `th191010_rtrl_portConn` (slot 11), with port records in `rtr1010_portCfg` (16 records, router A ports A to H then router B).

## What this means for the crawl

- The PROM holds no table of expected routes or router ids (inferred: the crawl builds its list from chip words and L1 replies, and no compare against a fixed value was seen). A route is a string of nibbles, the first being the local network port plus 1 (NI0 = 1, NI1 = 2), each later one the output port of a router.
- From blade slot 0, route `0x1` reaches slot 10 router A, which reports arrival port 6 in chip-word bits 43:40. Route `0x11` leaves router A by port 1 and reaches router B, arrival port 1. Route `0x611` leaves router B by port 6 and reaches slot 5's NI0 (established from the table and the crawl rule on [the router-discovery page](../../../devices/shub/shub2-router-discovery.md#2-the-crawl-step-toward-a-router-established-values-established)).
- With all ten blades present and nothing cabled outside, every router has ports 1 to 6 up and 7 and 8 down, so chip-word bits 39:32 read `0x3f`. A port to an empty slot reads down (inferred: no far end).

## Router identity on the IRU

The PROM asks each router's controller `0x0003`, `0x0013` and `0x000e` through the router mailbox ([router-discovery page](../../../devices/shub/shub2-router-discovery.md#5-the-controller-mailbox-established-for-the-accesses-the-l1s-end-inferred)). L1 1.44.0 for the IRU (brick type `.`) answers as follows.

| Object | `0x0003` | `0x0013` slot | `0x000e` slab | Label |
|---|---|---|---|---|
| compute blade n | the IRU's rack and bay | n | 0 | established for the slab (one channel per blade), inferred for the slot |
| slot 10 router A, B | same | 10 | 0, 1 | established for the two channels (JTAG ids `0x600`, `0x601`), inferred for which is 0 |
| slot 11 router A, B | same | 11 | 0, 1 | as above |

The four routers therefore have four different geoids and the PROM counts four (established by the rule on [the object-count page](numalink-object-count.md)).

How the L1 gets there (established unless said): each blade's probe registers its channels with `SysComAdd(slot, table, count)`; a compute blade has one (`IP73_SysComCfg`), a router board two (`rtr1010_SysComCfg`). For type `.`, `SysComSetTasknum` numbers a channel `channel * 32 + subchannel % 32`, and `SysComGetSlab` returns the task number shifted right 5, which is the channel index. The `0x0013` case of `L1ReqIRouter` replies status 0, the requester's slot (bits 7:3 of the source word) and a per-blade halfword, or status -106 when the blade's state check fails. That the source slot is the blade slot (10 and 11 for router boards) is inferred from the table index. The halfword's value is unknown; the PROM sets bit 41 in the router's `SCRATCH0` when it is `0x100` or more (`0xff48ebb0`). The text of the `0x0003` reply for type `.` is taken from L1 1.62.1 and inferred for 1.44.0.

To settle the inferred values: watch the router `SCRATCH0` write after the identity calls (`0xff470670`) in a capture from a 4700. Bits 45:42 are the slot and 35:32 the slab.

## The discovery reads

The accesses are on other pages and are the same on a 4700:

- the local port test (`0xff4690b0`; the `shub2_port_status: ... Hub got HW err accessing rtr` line of a one-node run is its failure message for a port with no link) on [the shell page](../../../devices/shub/shub2-to-shell.md) and [the neighbour page](../../../devices/shub/shub2-numalink-neighbour.md);
- the vector engine and its reply types on [the neighbour page](../../../devices/shub/shub2-numalink-neighbour.md#step-2-the-vector-engine-established);
- the router chip word, set-up writes, mailbox, insert and outcomes on [the router-discovery page](../../../devices/shub/shub2-router-discovery.md), with the minimum for N nodes in its section 8a.

## What the nodes exchange after discovery

Order in `main` (established): discovery (`0xff450350`), `nl4r_mip_clear` (`0xff44d500`), the global barrier (`0xff44d070`), numbering (`0xff455e80`, progress `0x1d`), distribution (`0xff467320`), the global barrier again, then `0xff4db670`, which prints "Flushing caches and changing nasid...". Every node runs these on its own, on its first slice (inferred: the test is `0xff423920`, which was not read here).

Addresses below are written as a peer reaches them through a route; a node reaches its own copy at the same address in the `0x2_0000_0000` window.

### Waiting for peers (established)

1. Each node writes its object count to `SCRATCH1` (`0x101d_0080`) bits 15:0.
2. It loops over list entries 1 to count - 1 and waits only for SHubs; TIOs, routers and the local node are not waited for (`0xff450750` to `0xff45085c`: class 1, byte 91 bit 0 clear). An entry already marked done (flag bit 16) is skipped; with bit 24 as well it prints "Chipset took an exception".
3. For each, it reads the peer's `SCRATCH1` until bits 15:0 are non-zero. They must equal its own count, otherwise "Inconsistent discovery results" and discovery fails (`0xff450e10`). Bit 39 or 41 set with a zero count marks the peer as failed (`0xff450dc0`).
4. While it waits it reads the peer's heartbeat word `0x5003_1580`; a change restarts a 300 s limit (`0x11e1_a300` microseconds). On expiry it prints "Timed out waiting for %I reason: Chipset not done yet", marks the peer and goes on (`0xff450d10`). A failed access prints "Chipset %I is no longer accessible" and fails.
5. It then sets its own `SCRATCH1` bit 22.

### The barriers (established)

- Tree barrier (`0xff44b420`): the candidate list is a binary tree (children 2i+1 and 2i+2). The phase is the inverse of bit 0 of the node's `0x5003_1570`. A child writes the phase to its parent's `0x101d_0400` (first child) or `0x101d_0480` (second child); the parent polls its own. The root then writes its own `0x5003_1570` and each node writes its children's. It increments its `0x5003_1580` while it watches the other side's, with a 240 s limit ("tree barrier at %I timed out").
- Global barrier (`0xff44c680`, helper `0xff44bfd0`): two phases on `SCRATCH1` bit 17. A non-master waits for the master's bit set, sets its own, waits for the master's to clear and clears its own. The master waits for every SHub's, sets its own, waits for each to clear and clears its own. A peer with bit 39 or 41 is reported and passed over. No time limit was found (inferred from the part read).

[The neighbour page](numalink-neighbours.md#the-peer-words-the-two-barriers-touch-in-one-place) collects the same words for SHub 1.

### NASIDs

- SHubs take even numbers and TIOs odd, in list order, which is geoid order: with the default `NASIDOffset` 0 and `NASIDStride` 2, two compute blades get 0 and 2 and four get 0, 2, 4, 6, the lowest slot first (inferred: [the neighbour page](../../../devices/shub/shub2-numalink-neighbour.md#what-the-prom-does-after-found-n-objects-established) has the numbering from the decompile; only its counters were re-read here). Every node computes the same list.
- Numbering also returns the highest NASID in use (`0xff457ea0`), which the node id write below uses.

### The node id register

The SHub 2 class method at slot `0x108` (`0xff4a9880`) reads `0x1006_0f00` through the target's route, sets and writes back:

| Bits | Field | Value |
|---|---|---|
| 45:32 | `NODE_ID` | the new NASID |
| 47:46 | `SHARING_MODE` | from h = highest NASID / 2: 0 if h <= 31, 1 if <= 63, 2 if <= 127, else 3 |
| 53:48 | `NODES_PER_BIT` | 1 if h <= 255, 2 if <= 511, 4 if <= 1023, 8 if <= 2047, 16 if <= 4095, else 32 |
| 55 | | set |

So two or four nodes get mode 0 and 1 node per bit. Established for the writes.

### Registers written on another node

The distribution method (slot `0x1d8`, `0xff46a910`) writes by vector, through the target's route:

- routing tables `0x5002_0000` to `0x5002_9fff` ([routing-table page](../../../devices/shub/shub2-ni-routing-tables.md));
- `0x1006_8300` and `0x1006_8200` on a path whose condition was not decoded;
- at the end, 0 to `0x5002_1000`, `0x5002_9000` and `0x5002_3000`;
- only if the target's entry has flag bit 16 set (the peer wait sets it on a peer that timed out or took an exception; other setters were not searched): `0xff469a50`, the stop tail `0xff4b7b60` (which writes `0x2000_0000` flush fields, clears bits 29:26 of `0x101d_0300` and waits) and then the node id register. A healthy peer's `NODE_ID` is left for its own PROM (inferred).

A node changes its own id in `0xff4db670` (inferred from the message; the write was not traced).

Which node writes which object's tables is chosen by `0xff4cc900`, a remainder of the object's ordinal by the SHub count, compared with the writer's ordinal (inferred: each node writes its own and a share of the routers and TIOs).

## L1 requests with more than one blade

Each blade's L1 channel answers for its own node (inferred from the channel layout above).

| Code | What differs between blades | Label |
|---|---|---|
| `0x0003` | nothing within one IRU: same rack, bay and type | inferred |
| `0x000e` | slab 0 on every compute blade; 0 and 1 for the two routers of a board | see the identity table |
| `0x0013` | the slot. Two blades answering the same slot merge into one object | established (the compare), inferred (the reply) |
| `0x0009` | must be the same on every node of one partition | inferred |
| `0x0010` | each node's own processors; the limits (2 slabs, 8 processors) are per reply | established (`0xff4fbe90`) |
| `0x0016` | each node sends it for itself. The export check reads even-numbered nodes' results from their PROM state through the node window and sends `0x0016` only for odd list entries, then compares the sum with the `0x0017` limit | established ([export check](../../../devices/shub/shub2-to-shell.md#the-export-check)) |

So a model must give each node a node window that serves that node's PROM state object, and a `0x0017` limit at least the sum of the weights, or an error reply.

## What a model needs for two or more nodes

1. Route-addressed vector access from each node to every router and peer over the wiring above.
2. Router chip words with part `0x239`, the arrival port in bits 43:40, link flags in 39:32 and pins `0xf` in 47:44, and router set-up and identity as on the router-discovery page, with the identities of the table above.
3. For each peer SHub 2: chip word part `0x254`, and `SCRATCH1`, `0x5003_1570`, `0x5003_1580`, `0x101d_0400`, `0x101d_0480` and the node id register reachable through the route. These are plain storage that both sides read and write.
4. Every node running its PROM at the same time: the peer wait and both barriers need the other side to move.
5. After the NASID change, the global window must address each node by its new `NODE_ID`.

## Unsettled, and what a trace should watch

| Question | Watch | What settles it |
|---|---|---|
| Which node writes a router's or TIO's tables | `0xff4cc900` (arguments: object ordinal, SHub count), and the call at `0xff467cac` | the object and node for each call on a two-node run |
| When `0x1006_8300` and `0x1006_8200` are written | `0xff46b59c` (flag byte that picks the branch) | the flag value and the targets |
| Where a node writes its own `NODE_ID` | writes to `0x2_1006_0f00` under `0xff4db670` and `0xff516500` | the address and value of the write |
| Which node is the global barrier's master | `0xff44c680` | the `SCRATCH1` bit 17 write order on two nodes |
| Router slot and slab values | `SCRATCH0` written by `0xff470670` | bits 45:42 and 35:32 from a 4700 |
