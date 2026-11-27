# Origin 3000 NASID numbering

This page covers how the IP35 (Bedrock) PROM numbers the hubs of a Bedrock system (their NASIDs), what it
does with the numbers, and what IRIX does with them after boot. It answers a question the
[Cx-brick page](../bricks/cxbrick.md#module-identity-and-node-names) leaves open: the Origin 3900 guide gives the four
boards of a Cx-brick the NASID order 1, 2, 0, 3 by board, and does not say how that order arises. It is not a
register contract. No Cx-brick capture exists in this repository, so statements about a real Cx-brick are
either printed in a manual or unknown.

What the region-present register does to the decode, and how mapped uncached pages reach the Bedrock: [decode-mapped-uncached-and-region.md](../decode-mapped-uncached-and-region.md).

Each fact carries one grade, as elsewhere in the repository. **Established** means a published document, a
shipped binary or a public driver states it, with the citation. **Inferred** means it follows from established
facts but no source states it. **Unknown** means it is not settled, with the route that would settle it.

## Sources

- **IP35 PROM 6.210**, the build listed in [ip35-prom-md-config.md](prom-md-config.md), SHA-256 of the
  unpacked segment `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`. Read by disassembly.
  The routines were found by their console text and by the string-pool base the PROM sets at reset.
  Addresses below are 6.210 image addresses (`0x1fc00000` plus the segment offset); strings resolve through the
  global pointer table at `gp = 0xc00000001fd6f740`.
- **IRIX 6.5.30 IP35 kernel**, SHA-256 `412a1aae553a348376bc30cacbaf65044de1745d30222f02ec5f88297dcb1dfa`.
  Read by disassembly with its symbol table. The routines below are named by role, not by symbol.
- **SGI Origin 3900 Server User's Guide**, `007-4653-001` printed p. 62 (Figure 3-5 and the text above it): IP53 node board 1 is NASID n, board 2 is n+1, board 0 is n+2 and board 3 is n+3. Rechecked.
- **Public code.** OpenBSD `sginode.c` walks the same node table. The 128-entry size of that table is taken from
  the public Linux IP27 header as the reading states it. Neither public tree is checked out in this clone, so
  neither was re-read for this page.

The facts below come from the binary reading, the published guide and, where marked, the public IRIX 6.5.7m tree (read for facts, nothing copied).

## Already covered elsewhere

| Question | Where it is settled |
|---|---|
| The four Cx-brick boards take consecutive NASIDs in the order board 1, 2, 0, 3 | [Cx-brick node numbering](../bricks/cxbrick.md#module-identity-and-node-names) |
| Module and slab names come from the L1's rack, slot and `0x000e` answers, not from the NASID | [Cx-brick, brick type letter 6](../bricks/cxbrick.md#brick-type-letter-6-in-the-prom-and-kernel) |
| Module ids come from the L1's rack, bay, type letter and position answers, one per node board, not from the NASID; the duplicate-position check compares them | [IP35 PROM module ids](prom-module-ids.md) |
| The Bedrock region-size field (bits 47:46) and its coarse value | [Bedrock local block](../../devices/bedrock_lb/README.md#identity-and-node-number), `devices/bedrock_lb/registers.toml` |
| Hub and Bedrock node-number writes, and the ordering of those writes | [Hub and Bedrock node-number write timing](../../questions/hub-bedrock-config-write-timing.md) |

This page does not restate them.

## How the PROM picks a NASID

| Fact | Grade | Evidence and limit |
|---|---|---|
| The global master computes every hub's NASID itself, from the discovered router graph, before it writes any NASID to a hub. The L1 identity queries the PROM sends (rack, slot, type, serial, position) return no NASID-like value. | established | The step prints "Calculating NASIDs" and fails with "NASID calculation failed". |
| The calculation is the routine at `0x1fc5d63c`, called once from the global master's main routine (`0x1fc60e48`) with the master's own discovery record as the starting hub, after discovery and before the NASID offset step. A failure prints "NASID calculation failed". The discovery table is an array of 1 KiB records; the byte at record offset `0x20` is the kind: 1 is a hub, 2 is a router. The routine rejects a start record that is not kind 1 ("expected hub at pcfg entry") and a neighbour that is neither ("bad pcfg entry %d: type = %d"). | established | Read in full, 6.210 image. The record layout is the offsets the routine loads (kind at `+0x20`, number at `+0x22`, flags at `+0x24` and `+0x26`, neighbour index at `+0x30`, neighbour port at `+0x32`, a neighbour list of 16-byte entries from `+0x40`); it is not a published structure. |
| A hub with no neighbour gets NASID 0. Two hubs wired directly together get 0 and 1: the start hub takes 0 when the other is unnumbered, else the opposite of the other's number. | established | Same routine, the two early exits. |
| A hub on a router gets the router's number plus a hub index. The hub index is assigned per router: the router's ports are walked in ascending port order, and each port whose neighbour is a hub takes the next unused index starting at 0 (an index already held by a hub that has a number from an earlier discovery is skipped). So the low hub index is the rank of the hub's router port among the hub-facing ports. | established for the rule; the port-type array it walks is filled by `0x1fc245b8` (see next row) | Routine at `0x1fc5d63c` (dimension and index assignment loops) and the final hub-number store in `0x1fc237d0` (router number plus the index byte of the port word). |
| The number of low bits `L` that number hubs on one router is the bit length of (the count of hub-facing ports minus 1), so 2 hubs give 1 bit and 3 or 4 hubs give 2. The PROM prints it as "router links begin at dimn %d". Router numbers start above those bits: a router's number is its parent's number with one bit flipped, bit `L + d` for a link in dimension `d`, or the parent's number plus or minus a weighted step for the metarouter variants. The first router takes 0. | established for the mechanism; the weight table is not in the image | `0x1fc5d63c` and the walk `0x1fc237d0`. The weight table the walk indexes sits just past the end of the 0x1686a8-byte image: the walk loads the base `0x1fd686a8` through gp-31536 and reads the 32-bit word at base + 8 + 4 x (column + 9 x row), where the column is a 1 to 8 count derived from the record and the row is bits 14:12 of a record word; the weight is bits 15:8 of that word (`0x1fc23af8` to `0x1fc23b7c`), and the router number bit is that weight plus the byte at `+7244` of another global (read as `L`, the low-bit count above). The row is masked to 0 to 7 and the column is 1 to 8 in a stride of 9 words, so the cells read lie between `0x1fd686bc` and `0x1fd687cc`; the stride-9 grid they sit in spans at most 81 words, 324 bytes at `0x1fd686b0` (the shape is the stride, not a proven 9 x 9 table). The search found no store into that range: the stores through the six gp-pool words that name the base land at offsets 12 to 16 and from 23328 up (2026-11-27, whole-image search, each load's register and its copies followed 60 instructions; inferred absence, since a store through an address built another way would be missed). If that holds, the contents are whatever the loader leaves there (the start-up clears of the data area were not read), not a table the PROM computes. `0x1fc245b8` ("assigned dimn %d to port %d", "assigned mdimn %d to port %d") gives each router link its dimension number. |
| A router also keeps a "meta" bit (record flag word `+0x26` bit 0) that routes it through a separate counter ("metaid") so metarouters are numbered apart from ordinary routers; the debug lines are "metaid fixed to %d" and "next metaid set to %d". | established for the counter split; the physical meaning of the bit is inferred | Same routines. |
| The master delivers each number through the target's local-block scratch 1 (`+0x608008`), not through the identity word. "Node ID distribution" (`0x1fc5cc60`) first writes the master's own number into the low 12 bits of its own scratch 1 (other bits kept), then for every other hub record (prints "Notifying Hub" or "Headless Hub") vector-reads the target's scratch 1, replaces the low 12 bits with that hub's number and vector-writes it back. A node that waits for its number ("Local Master: Waiting for my NASID", `0x1fc61bc8`; "Local Slave : Waiting for my NASID", `0x1fc62190`) polls its own scratch 1 until the low 12 bits are no longer `0xfff`. | established | Routines read in full. What the target does with the value afterwards (writing it into the identity word) is covered by [the write-timing page](../../questions/hub-bedrock-config-write-timing.md). |
| After discovery, the PROM checks that each hub's NASID agrees with the router port it was found on, and prints a mismatch message if not ("nasid %d and router port mismatch during rediscovery" is in the 6.210 image). | established | The check is inside `0x1fc5d63c`: when a hub already carries a number, its low bits must equal the index of the router port it hangs off, and a router's number must agree with its dimension bits; a mismatch aborts the calculation. |
| An optional environment setting adds a fixed offset to the number of every discovery-table entry, hubs and routers alike, after the calculation. The PROM prints "*** Warning: NASIDOffset set to %d" when it is set. The PROM's flag word makes it skip reading this setting and the `force_coarse` setting below when its bit 53 is set. | established | The loop (`0x1fc60e60` to `0x1fc60f1c`) was read in full. The flag word is kept in floating-point register `$f0` (getter `0x1fc03a20`, setter `0x1fc03a14`; the PROM has no RAM at that point). Bits 48 and up hold the system controller's DIP-switch value, read as hex text from the L1 at `0x1fc6b30c` to `0x1fc6b344`, so bit 53 is DIP switch `0x20`, printed by the PROM as "20:default env" and acknowledged as "Ignoring env. vars/using defaults". |
| Only entries of kind 1 (hubs) are then tested against 64. The offset itself is added to every entry, hubs and routers, because the add sits in the branch delay slot of the kind test. | established | Same loop; kind 1 is a hub from the "expected hub" check above. |
| No input to the calculation is a node board number, an L1 position or a serial. The inputs are the record kind, neighbour index and port, the router flag and dimension bits, the neighbour list, the per-router port-type words, a run-time weight table and a global "rediscovery" flag (set when numbers already exist, which turns the walk into a consistency check: "nasid %d and router port mismatch during rediscovery", "inconsistent port dimensions %d and %d during rediscovery"). | established for `0x1fc5d63c`, `0x1fc237d0` and `0x1fc245b8` as read | The module and L1 identity words sit in other record fields (for example the byte at `+0x28` that the master's main routine fills after the calculation) and none of the three routines loads them. |

## Region size from NASIDs

| Fact | Grade | Evidence and limit |
|---|---|---|
| If any hub's NASID is 64 or more after the offset, the PROM sets the flag-word bit that selects region size 1, and prints "Note: Setting region size to %d (%s mode)", with the size and the mode name filled in. Node-number distribution later writes that size into every hub's node-number word. Region size 1 is the coarse value of the Bedrock local block. | established | The loop that tests each hub against 64, the flag store and the message. The node-number setter's stores to the same register are read in [the write-timing page](../../questions/hub-bedrock-config-write-timing.md). |
| The `force_coarse` setting can force a larger region size. The PROM then prints "*** Warning: force_coarse = %d". | established | Same routine. The switch name is also noted in the write-timing page. |

## What IRIX does with NASIDs

| Fact | Grade | Evidence and limit |
|---|---|---|
| The kernel gives compact node id *i* to the NASID in entry *i* of the node table in the global data area. The table has 128 halfword entries and the kernel skips empty ones. A second, short table marked by a four-letter tag can add up to four more nodes. | established for the node ids | The node-probe loop walks 128 halfword entries. Each non-empty entry is stored into both lookup arrays and passed, with its index, to the per-node processor routine. OpenBSD's walk agrees. |
| The kernel does not number processors itself. In the IRIX 6.5.7m public source (IP27, `irix/kern/ml/SN/promif.c`, `cpu_node_probe` and `do_cpumask`) each processor's number is the virtual id stored in its CPU record of the configuration data the PROM builds; the per-node routine only records which compact node holds it and sets the enabled bit. The kernel then asserts that processor numbers rise with compact node id (numbers of a disabled processor may break the order). So processor order follows table order, not ascending NASID, provided the PROM assigns virtual ids that way. | established (IP27, 6.5.7m source); inferred (IP35, 6.5.30 kernel not re-read) | The IP35 I/O PROM assigns them in compact-node order (next rows). |
| The first physical memory click is computed from the lowest NASID in the table, not from node 0 or the console node. | established | The first-click routine calls a lowest-NASID helper and turns the result into a 16 KiB click. |
| A running kernel reads its own NASID from the local block identity word at each use, and builds its NASID tables once, at boot. It never reads local-block scratch 1, where the PROM posts each hub's number (see how the PROM delivers it above). It has no handler for a renumbering. A rewrite of the identity word under a running kernel is undefined and, by the code, fails at the next use. | inferred | Code read, not run. |
| The IRIX 6.5.7m kernel (IP27) does not require the boot node, or the console node, to be compact node 0 or to have the lowest NASID. It takes `master_nasid` from the node of the processor it boots on and asserts that the compact id it finds for that processor maps back to the same NASID (`irix/kern/ml/SN/init.c`, `mlreset`); the console node is read separately from the console record of the PROM's configuration data (`irix/kern/ml/SN/promif.c`, `get_console_nasid`) and is used to find the console IOC3. Only the source's simulator path, which fakes the PROM, forces the master to compact node 0 (`init_gda`); it is not used with a real PROM. | established (IP27, 6.5.7m source); inferred (IP35, 6.5.30 kernel not re-read) | The IP35 I/O PROM places the master node first in the table (node-table row below). |
| The node table is filled by the base I/O PROM, not by the CPU PROM. Its routine `number_cpus_and_nodes` (6.5.30 I/O PROM image, load address `0xc000000013000000`, code at `0x130e0860` to `0x130e0960`) writes the table as the NASIDs of the nodes found: first the master's NASID as entry 0, then every found NASID above it in ascending order, then every found NASID below it, so compact node 0 is the master node and the rest rise with NASID, wrapping past the highest. If the count differs from the number of nodes found it prints "Nodes numbered 0x%x. Nodes found 0x%x!". The routine matches `number_cpus_and_nodes` in the public IRIX 6.5.7m I/O PROM source (`stand/arcs/IO6prom/traverse_nodes.c`), which also fills the table for IP27. The IP35 CPU PROM image has no store to the global data area's table (the three places that test the global data area magic only read it). | established | The shipped I/O PROM was read at the routine; the source was read for the same logic and the strings ("number_cpus_and_nodes: Error - No IP35 on nasid %d!") match the shipped image. |
| The same routine assigns each processor its virtual id, which is the id the kernel uses (see the processor-numbering row above). It walks compact nodes in table order; within a node, enabled processors take the next number from one running counter and disabled processors take numbers from a second counter that starts at the count of enabled processors in the whole system, so every enabled processor is numbered before any disabled one. The hub record's own virtual id is its compact node number. | established | Same code (`0x130e0a40` to `0x130e0b88`: the stores of the counters to byte offset `0x1c` of each component record); source: `traverse_nodes.c`, `number_cpus_and_nodes`. |

## Consequence for the Cx-brick

| Fact | Grade | Evidence and limit |
|---|---|---|
| With the guide's numbers, the lowest NASID is board 1 (NASID *n*), not board 0 (*n*+2). IRIX would start its physical memory at the lowest-NASID board's memory (board 1 here). Compact node 0 is the master node (the boot node's board), and the other boards follow in ascending NASID from the master, wrapping past the highest. | inferred | Follows from the first-click fact and the guide's order. Nothing read requires the console node to be node 0 or the lowest NASID, but the kernel's boot-node selection was not read. |
| Hypothesis: the PROM numbers hubs by their place in the router graph, so the guide's order is the order in which the boards' links reach the router ports. One reading puts board 1 on router port 2, board 2 on port 3, board 0 on port 4 and board 3 on port 5. | unknown | The guide and the rear XIO labels give numbers, not ports. The router port order is already unknown on the [Cx-brick page](../bricks/cxbrick.md#what-is-not-settled). Route: the real router-board wiring, or a real `hinv -v` with NASIDs. |

## What is not settled

| Unknown | Route that would settle it |
|---|---|
| The contents of the weight table (stride 9 words) `0x1fc237d0` indexes (how many bits a metarouter link adds), and which hub-facing port each Cx-brick board lands on | What leaves the table's memory (`0x1fd686b0` to `0x1fd687f4`) with data (the loader or a data-area clear that was not read; no store into it was found), and the router board wiring |
| The NASID base *n* and the order with fewer than four boards | A real `hinv -v` with NASIDs, from a brick with fewer boards |
| The real board-to-port wiring of the Cx-brick router board | A router-board schematic or photograph, or a real `hinv -v` with NASIDs |
