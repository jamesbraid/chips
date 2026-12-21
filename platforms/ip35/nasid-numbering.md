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

- **IP35 PROM 6.210**, the build listed in [ip35-prom-md-config.md](../../software/firmware/ip35/prom-md-config.md), SHA-256 of the
  unpacked segment `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`. Read by disassembly.
  The routines were found by their console text and by the string-pool base the PROM sets at reset.
  Addresses below are 6.210 image addresses (`0x1fc00000` plus the segment offset); strings resolve through the
  global pointer table at `gp = 0xc00000001fd6f740`.
- **IRIX 6.5.30 IP35 kernel**, SHA-256 `412a1aae553a348376bc30cacbaf65044de1745d30222f02ec5f88297dcb1dfa`.
  Read by disassembly with its symbol table. The routines below are named by role, not by symbol. A second linked
  6.5.30 IP35 kernel exists (14,238,624 bytes, SHA-256 `8404e226a649c622ebefe452a234566d74cbb81e802d793f22acdcbab518b9a8`); the node table names that one as its kernel. Both
  hashes are real, two builds of the same release, not a transcription error. Other pages found their routines
  identical in the two builds (the [big-window alias page](pic-alias-big-window.md)); the node-table routines were not
  compared across them for this page (unknown, would be settled by a byte comparison of those routines).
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
| Module ids come from the L1's rack, bay, type letter and position answers, one per node board, not from the NASID; the duplicate-position check compares them | [IP35 PROM module ids](../../software/firmware/ip35/prom-module-ids.md) |
| The Bedrock region-size field (bits 47:46) and its coarse value | [Bedrock local block](../../devices/bedrock_lb/README.md#identity-and-node-number), `devices/bedrock_lb/registers.toml` |
| Hub and Bedrock node-number writes, and the ordering of those writes | [Hub and Bedrock node-number write timing](../../devices/hub/config-write-timing.md) |

This page does not restate them.

## How the PROM picks a NASID

| Fact | Grade | Evidence and limit |
|---|---|---|
| The global master computes every hub's NASID itself, from the discovered router graph, before it writes any NASID to a hub. The L1 identity queries the PROM sends (rack, slot, type, serial, position) return no NASID-like value. | established | The step prints "Calculating NASIDs" and fails with "NASID calculation failed". |
| The calculation is the routine at `0x1fc5d63c`, called once from the global master's main routine (`0x1fc60e48`) with the master's own discovery record as the starting hub, after discovery and before the NASID offset step. A failure prints "NASID calculation failed". The discovery table is an array of 1 KiB records; the byte at record offset `0x20` is the kind: 1 is a hub, 2 is a router. The routine rejects a start record that is not kind 1 ("expected hub at pcfg entry") and a neighbour that is neither ("bad pcfg entry %d: type = %d"). | established | Read in full, 6.210 image. The record layout is the offsets the routine loads (kind at `+0x20`, number at `+0x22`, flags at `+0x24` and `+0x26`, neighbour index at `+0x30`, neighbour port at `+0x32`, a neighbour list of 16-byte entries from `+0x40`); it is not a published structure. |
| A hub with no neighbour gets NASID 0. Two hubs wired directly together get 0 and 1: the start hub takes 0 when the other is unnumbered, else the opposite of the other's number. | established | Same routine, the two early exits. |
| | A hub on a router gets the router's number plus a hub index that follows the router port the hub is cabled to: a hub on port p takes index p - 2, so hubs on ports 2 and 4 of a router numbered 4 become 4 and 6. When the hubs sit on consecutive ports from 2 the index is also the rank among the hub-facing ports, which is how this page first read it; a replay with a gap decides for the port. Whether a number held from an earlier discovery changes the index was not traced. | software expectation (replay of the shipped code over a hand-built graph) | Routine at `0x1fc5d63c` and the final hub-number store in `0x1fc237d0` (router number plus the index byte of the port word). The port-type array the walk reads is filled by `0x1fc245b8` (see next row). Unknown: whether the store takes the port number directly; would be settled by reading the hub store in `0x1fc237d0` against a graph with a gap. |
| The number of low bits `L` that number hubs on one router is the bit length of (the count of hub-facing ports minus 1), so 2 hubs give 1 bit and 3 or 4 hubs give 2. The PROM prints it as "router links begin at dimn %d". Router numbers start above those bits: a router's number is its parent's number with one bit flipped, bit `L + d` for a link in dimension `d`, or the parent's number plus or minus a weighted step for the metarouter variants. The first router takes 0. | established for the mechanism; the weight table is a run-time table the tree walk fills (see [how the number calculation builds the numbers](#how-the-number-calculation-builds-the-numbers-software-expectation-code-read-and-replay)) | `0x1fc5d63c` and the walk `0x1fc237d0`. The weight table the walk indexes sits just past the end of the 0x1686a8-byte image: the walk loads the base `0x1fd686a8` through gp-31536 and reads the 32-bit word at base + 8 + 4 x (column + 9 x row), where the column is a 1 to 8 count derived from the record and the row is bits 14:12 of a record word; the weight is bits 15:8 of that word (`0x1fc23af8` to `0x1fc23b7c`), and the router number bit is that weight plus the byte at `+7244` of another global (read as `L`, the low-bit count above). The row is masked to 0 to 7 and the column is 1 to 8 in a stride of 9 words, so the cells read lie between `0x1fd686bc` and `0x1fd687cc`; the stride-9 grid they sit in spans at most 81 words, 324 bytes at `0x1fd686b0` (the shape is the stride, not a proven 9 x 9 table). The search found no store into that range: the stores through the six gp-pool words that name the base land at offsets 12 to 16 and from 23328 up (2026-11-27, whole-image search, each load's register and its copies followed 60 instructions; inferred absence, since a store through an address built another way would be missed). If that holds, the contents are whatever the loader leaves there (the start-up clears of the data area were not read), not a table the PROM computes. `0x1fc245b8` ("assigned dimn %d to port %d", "assigned mdimn %d to port %d") gives each router link its dimension number. |
| A router also keeps a "meta" bit (record flag word `+0x26` bit 0) that routes it through a separate counter ("metaid") so metarouters are numbered apart from ordinary routers; the debug lines are "metaid fixed to %d" and "next metaid set to %d". | established for the counter split; the physical meaning of the bit is inferred | Same routines. |
| The master delivers each number through the target's local-block scratch 1 (`+0x608008`), not through the identity word. "Node ID distribution" (`0x1fc5cc60`) first writes the master's own number into the low 12 bits of its own scratch 1 (other bits kept), then for every other hub record (prints "Notifying Hub" or "Headless Hub") vector-reads the target's scratch 1, replaces the low 12 bits with that hub's number and vector-writes it back. A node that waits for its number ("Local Master: Waiting for my NASID", `0x1fc61bc8`; "Local Slave : Waiting for my NASID", `0x1fc62190`) polls its own scratch 1 until the low 12 bits are no longer `0xfff`. | established | Routines read in full. What the target does with the value afterwards (writing it into the identity word) is covered by [the write-timing page](../../devices/hub/config-write-timing.md). |
| After discovery, the PROM checks that each hub's NASID agrees with the router port it was found on, and prints a mismatch message if not ("nasid %d and router port mismatch during rediscovery" is in the 6.210 image). | established | The check is inside `0x1fc5d63c`: when a hub already carries a number, its low bits must equal the index of the router port it hangs off, and a router's number must agree with its dimension bits; a mismatch aborts the calculation. |
| An optional environment setting adds a fixed offset to the number of every discovery-table entry, hubs and routers alike, after the calculation. The PROM prints "*** Warning: NASIDOffset set to %d" when it is set. The PROM's flag word makes it skip reading this setting and the `force_coarse` setting below when its bit 53 is set. | established | The loop (`0x1fc60e60` to `0x1fc60f1c`) was read in full. The flag word is kept in floating-point register `$f0` (getter `0x1fc03a20`, setter `0x1fc03a14`; the PROM has no RAM at that point). Bits 48 and up hold the system controller's DIP-switch value, read as hex text from the L1 at `0x1fc6b30c` to `0x1fc6b344`, so bit 53 is DIP switch `0x20`, printed by the PROM as "20:default env" and acknowledged as "Ignoring env. vars/using defaults". |
| Only entries of kind 1 (hubs) are then tested against 64. The offset itself is added to every entry, hubs and routers, because the add sits in the branch delay slot of the kind test. | established | Same loop; kind 1 is a hub from the "expected hub" check above. |
| No input to the calculation is a node board number, an L1 position or a serial. The inputs are the record kind, neighbour index and port, the router flag and dimension bits, the neighbour list, the per-router port-type words, a run-time weight table and a global "rediscovery" flag (set when numbers already exist, which turns the walk into a consistency check: "nasid %d and router port mismatch during rediscovery", "inconsistent port dimensions %d and %d during rediscovery"). | established for `0x1fc5d63c`, `0x1fc237d0` and `0x1fc245b8` as read | The module and L1 identity words sit in other record fields (for example the byte at `+0x28` that the master's main routine fills after the calculation) and none of the three routines loads them. |

**Node-number distribution in detail (software expectation, re-read).** The routine is `0x1fc5cc60`. The master first stores its own scratch 1 with bits 11:0 := its number, bits 60:59 cleared and bit 59 set when flag-word bit 24 selected the coarse region size (`0x1fc5ccd0`, mask `0xe7ffffffffffffff`). For each other hub entry, over the vector route from the master's entry 0: a headless hub (flag `0x10000`, "> Headless Hub:") gets a vector read of its revision word at `0x600000`, bits 39:32 := number, bits 47:46 := region size, and a vector write back; any other hub ("> Notifying Hub:") gets a vector read of `0x608008`, bits 11:0 := number, bits 60:59 as for the master, and a vector write back (`0x1fc5ce18` to `0x1fc5ce58`). A failure ends the loop with "*** %S: Node ID distribution failed" and failure code `0xaf`. The loop visits every hub entry from entry 1 and tests only the type and the headless flag, never a partition id, so distribution reaches every hub machine-wide. A lead without the master bit waits on its own scratch 1 bits 11:0 every 100,000 delay units until they are not `0xfff`, with no timeout, prints " finished  waiting for nasid", formats "*** NASID assigned to %d", prints "Changing node ID to %d", programs its revision word and enters barrier 4823. A hub behind a second router is released only by the master's vector write of its scratch 1 arriving through both routers.

## How the number calculation builds the numbers (software expectation: code read and replay)

Everything here is the PROM 6.210 number calculation (`0x1fc5d63c`) and its router walk (`0x1fc237d0`), read in the image and
run unmodified over hand-built discovery tables (a replay, which shows what this code does with a given graph, not what a real
discovery would hand it). The replay graphs assume one hub per C-brick.

| Fact | Rating | Where |
|---|---|---|
| A router's port record is 16 bytes. Its type word has bits 3:0 for what is on the far end (1 hub, 2 router), bits 5:4 for a link class (1 express, 2 meta, 3 dimension), bits 7:6 for a state (1 unset, 2 unused, anything else set) and bits 15:8 for the dimension number once set. A debug dump of the graph prints this word ("0x232" is dimension 2, router, dimension class; "0x62" is unset, meta class, router). | software expectation, not re-read against the dump routine; the express flag bit is re-read | dump routine `0x1fc24034` to `0x1fc24170`; the express flag is set in the record flag byte at `0x1fc24c84` |
| The calculation counts the ports of the master's router that lead to hubs, H, and takes hub bits = the bit length of (H - 1). It prints that as "router links begin at dimn N". Router-to-router dimensions are numbered from there. | software expectation (bit length re-read) | `0x1fc5d8a4` to `0x1fc5d8f0`, string through the verbose print routine |
| A hub's number is its router's number plus (router port - 2). The index follows the port the hub is cabled to, not the order ports are filled. Hubs on ports 2 and 4 of a router numbered 4 become 4 and 6. Replays matched this rule with no exception on 64, 72, 104 and 128 hubs. | software expectation (replay) | replays; the hub store is in the walk at `0x1fc237d0` |
| An ordinary router link makes the neighbour's number this router's number XOR (1 << d), d being the dimension number of the port the walk leaves by. A second cable to the same neighbour gets no dimension of its own: on an R-brick pair joined on ports 1 and 6 the walk classifies port 1 and leaves port 6 unused. | software expectation (replay, code read) | `0x1fc23f20` to `0x1fc23f48` |
| On eight routers with four hubs each wired as the 128-processor rack pattern (ports 1 and 6 within a rack, 7 to the next rack, 8 two racks away), ports 1 and 6 are dimension 2, port 7 dimension 3, port 8 dimension 4; router numbers are 0, 4, 8, 12, 16, 20, 24, 28 and hub numbers 0 to 31. | software expectation (replay) | replay |
| Local bits. After the tree walk (`0x1fc5c438`) the PROM stores B - M in a global it prints as "nasid_nlocal_bits", where B is the bit length of (number of hubs - 1) and M is the number of bits used by meta dimensions. If M is 0, or B - M exceeds 3, the routine returns 0 without printing, the stored value is not updated, and the tree depth printed as "ftdepth" stays 0. | software expectation (the B - M test and the print-and-store at `0x1fc5c820` to `0x1fc5caf4` re-read; the way M is summed was read only in outline) | `0x1fc5c804` to `0x1fc5c830`, `0x1fc5cae4` to `0x1fc5caf8` |
| The tree walk fills, at run time, a table of expected port types per tree depth and compares the cabling with it (the PROM prints "set ftptype[depth][port]"). Depth 0, a rack router with four hubs: ports 2 to 5 hubs 0 to 3, ports 1 and 6 dimension class dimension 2, port 7 dimension class dimension 3, port 8 meta class unset. Depth 1, a MetaRouter: ports 3, 4, 7 and 8 router links with meta dimensions 0, 1, 2 and 3; ports 1, 2, 5 and 6 are not in the depth-1 table. | software expectation (replay prints it) | `0x1fc5c50c`, replay |
| Crossing a MetaRouter. Between two routers of the same depth the neighbour's number is this number XOR (1 << (d + nlocal)), d being the meta dimension of the port used. Between routers of different depths the number moves by (d << nlocal), added going down from the MetaRouter and subtracted going up, d being the meta dimension of the MetaRouter's port in both directions. A MetaRouter carries the number of its lowest group. | software expectation (code re-read: XOR at `0x1fc23b78` to `0x1fc23b9c`, add or negated add at `0x1fc23db4` to `0x1fc23e08`); the group reading of the number is inferred | `0x1fc23b78`, `0x1fc23db4` |
| The weight word the different-depth branch reads is bits 15:8 of the entry's word in the run-time-filled port table above, so the "weight table" is the table the tree walk writes at run time, not initial data. This is why a search of the static image finds no store into it. | inferred (the consumer is re-read; that the table is the same one the tree walk fills is carried from a prior reading, not re-read) | `0x1fc23dd8` to `0x1fc23df4` |
| A master with no router neighbour numbers itself 0 and, if it is cabled directly to another hub, gives that hub 1 (the Origin 3200 pair is 0 and 1). Replayed for two hubs and for one. | software expectation (replay) | `0x1fc5df74` to `0x1fc5df84`, `0x1fc5e0ec` |

Replay results. Each row is the PROM's own number assignment on the graph described, hubs numbered in discovery order, master is hub 0 unless stated.

| Graph | Hub numbers | Router numbers | Printed |
|---|---|---|---|
| One hub on each of two routers, ports 2, joined 1 to 1 and 6 to 6 | 0, 1 | 0, 1 | links begin at dimension 0 |
| Two hubs per router (ports 2 and 3) | 0, 1, 2, 3 | 0, 2 | dimension 1 |
| Three hubs per router (ports 2 to 4) | 0, 1, 2 and 4, 5, 6 | 0, 4 | dimension 2 |
| Four hubs per router (ports 2 to 5), two routers | 0 to 7 | 0, 4 | dimension 2 |
| Four hubs on one router, one hub on port 4 of the other | 0, 1, 2, 3 and 6 | 0, 4 | dimension 2 |
| Same graph, master a hub of the second router | second router's hubs 0 to 3, first router's 4 to 7 | 4, 0 | dimension 2 |
| Eight routers, four hubs each, the 128-processor rack pattern | 0 to 31 | 0, 4, 8 ... 28 | dimensions 2, 3, 4 |
| 128-processor draft table with four MetaRouters (ports 3, 4, 7, 8), far-end port byte 1-based | 0 to 31 | all 12 numbered | nasid_nlocal_bits = 3, ftdepth = 2, no error |
| 256-processor table with four MetaRouters, and the shipped 256-processor drawing | 0 to 63 | all 20 numbered | no nasid_nlocal_bits line, ftdepth = 0, no error |

The far-end port byte of a port record is 1-based. The repeat-router pairing computes `((far + 3) & 7) + 1` at `0x1fc23a54` and the hub-side port mask is `1 << (byte - 1)` at `0x1fc5d9d4` (software expectation, both read). A replay that uses a zero-based byte rejects the 128- and 256-processor tables and the regular graph; that rejection is a harness artefact. Rejection by the walk therefore means a cabling the code does not accept, not a wiring finding, unless the byte base is stated.

## Why a router that was already numbered can fail the walk (software expectation, replay)

The router walk keeps a 512-bit set of router numbers already handed out. When it fixes an ordinary router's number it sets that
number's bit and, if the bit was already set, prints "Configuration Error: please check NUMAlink cabling." and returns failure
(set test and set at `0x1fc23e4c` to `0x1fc23e88`, test at `0x1fc234ac`, message at `0x1fc24008`; this is not one of the per-module
messages of the link checks). MetaRouters and repeat routers are not entered in the set.

A router whose scratch 0 already has bit 63 set when discovery reads it keeps that number: the walk zeroes a start router's number
only when it is unset, and accepts a not-yet-visited neighbour as already correct when the neighbour's existing number differs
from the walker's by exactly one bit. Only otherwise does it compute number XOR (1 << dimension).

Worked case, replayed. Four routers all joined to each other (the 64-processor wiring: ports 1 and 6 in a rack, port 7 between
same-unit routers of two racks, port 8 between different-unit routers), every router reading back as already booted with number
83 (flag word `0x24`, graph dump `METAID=0 (83)`, `SPACE=NON-RESET`). The master's router A keeps 83. B becomes 83 XOR 4 = 87 over
port 1 and C becomes 83 XOR 8 = 91 over port 7. Router D is reached from B on port 7 and from C on port 1 with its stale 83, one bit
from 87 and one bit from 91, so both visits print "next metaid consistent at 83"; D is then processed as a start router with
"metaid fixed to 83", which A already holds, and the walk fails. With fresh routers (number unset) the same table gives A 0, B 4,
C 8, D 12 with no error: the wiring is accepted and port 8 on each router is flagged express and not followed. So a rejection of
this graph says the routers carried equal stale numbers, not that the cabling is wrong.

On real hardware a router an earlier boot has programmed reads back its earlier number, which in a consistent system is unique; a
freshly powered router reads unset (inferred from the read; not observed).

## Rack and slot do not enter the number walk (software expectation, replay)

The router walk reads, per router, its type, number, flag word and eight port records (neighbour, far-end port, a flag byte). It
reads no module id and no rack; only the walk's error reporter reads the module halfword at record offset `+0xc2`, to print it. A
discovery table with every module, rack and bay field zero produced, line for line, the walk text a run with real module ids
printed (`0x1fc237d0` to `0x1fc24030`). A second rack therefore enters numbering only through the routers it adds, which become
more nodes joined on ports 7 and 8 and so take the next dimensions. The module id (and the rack inside it) matters to the
global-master election tie-break, to the `/hw/rack/<n>/bay/<m>` name the master prints, to module and router names and to the
kernel's duplicate rack/bay check, not to numbers.

## What turns the numbering text on (software expectation, code re-read)

The numbering lines ("Calculating NASIDs", "num_routers is %d", "ftdepth = %d", "router links begin at dimn %d",
"nasid_nlocal_bits = %d", the tree walk's "fat_tree router" and "set ftptype" lines, "Port types, pre dimension assignment:",
"Set up Hub" and "Set up Router") all go through one print routine, `0x1fc67d4c`. It first calls `0x1fc03a70`, which returns bit 16
of the PROM's flag word (the processor's floating-point register 0, used as private storage before RAM exists), and returns
without printing when that bit is 0. The two error texts of the calculation ("expected hub at pcfg entry", "bad pcfg entry")
use the unconditional routine at `0x1fc680cc`. The same gating applies to the topology graph header and to the master's
"Distributing routing tables", "Distributing NASIDs" and "Calculating routes" lines: all of them are verbose-only.

Boot sets bit 16 from bit 50 of the same word (`0x1fc69d2c` to `0x1fc69d3c`: read the word, shift out bit 50, call the bit-16
setter at `0x1fc03a44`). Bits 63:48 hold the system controller's two debug-switch bytes (stored by a routine that asks the
controller, `0x1fc28d04`, called from `0x1fc68964` to `0x1fc689e8`, which also sets bit 17 and sets bit 23 when either byte is
non-zero). Switch value `0x0004` is therefore bit 50 and turns the numbering text on. A processor reaches the calculation only
when it is a lead processor with bit 0 of II scratch 0 set (global master).

Two lines print whatever else is set and show whether the value arrived: "*** Warning: System controller debug switches are
non-zero (0x%x)" (bit 23, `0x1fc6a454` to `0x1fc6a470`) and "*** Info level set to verbose" (bit 50, `0x1fc6a49c` to `0x1fc6a4a0`
and `0x1fc6b1b8`). Both use the unconditional routine.

Other bits tested in the same block (`0x1fc6a49c` to `0x1fc6a4f8`): `0x0020` (bit 53) ignores environment variables and prints
"Ignoring env. vars/using defaults"; `0x0040` (bit 54) bypasses the first IO7; `0x0080` (bit 55) gives up global-master status;
`0x0008` and `0x0010` (bits 51 and 52) give the boot-stop request (value 2 x bit 51 + bit 52: 1 local, 2 global, 3 no memory, at
`0x1fc6a3d0` to `0x1fc6a3f4`). Which text goes with `0x0040`, `0x0080` and `0x0020` is from a prior reading, not re-read against the printed text
(inferred for the exact bit-to-text pairing). `0x4000` (bit 62) prints "DIP switch 15 set. Will skip IO and NUMAlink discovery" and
sets bit 1 of a status word the boot routine keeps (`0x1fc6b1a0` to `0x1fc6b1b0`); what that word changes later was not traced.

### More PROM 6.210 code sites for the number calculation

All rows are software expectation (disassembly of the IP35 PROM 6.210 image, with the replay where it says so).

| Address | What is there |
|---|---|
| `0x1fc25670`, `0x1fc27220` | The constructors the replay's discovery result was built to match: one for a router, one for a hub. Each object is 0x400 bytes with the type at `+0x20`, the number at `+0x22`, the role flags at `+0x26` and one 16-byte record per port from `+0x40`. |
| `0x1fc5d67c`, `0x1fc5d688` | Prints of "Calculating NASIDs" and "num_routers is %d". |
| `0x1fc5d764` | Print of "ftdepth = %d". |
| `0x1fc5caf0` | Print of "nasid_nlocal_bits = %d". |
| `0x1fc5c500`, `0x1fc5c50c` | The tree walk loads the texts of its "fat_tree router" and "set ftptype" lines here; the call sites were not listed. |
| `0x1fc5da74` to `0x1fc5dca4` | The later walk, including "Port types, pre dimension assignment:". |
| `0x1fc5d114`, `0x1fc5d184` | The "Set up Hub: ... nasid %d" and "Set up Router: ... meta %d ..." prints. All the lines above go through the one print routine. |
| `0x1fc67d70`, `0x1fc67d78` | Inside that print routine (`0x1fc67d4c`): the call to the bit-16 reader at `0x1fc03a70` and the skip when it returns zero. |
| `0x1fc5d660`, `0x1fc5d8dc`, `0x1fc5da68` | Reads of a data word that gates four of the prints (`0x1fc5d67c` and `0x1fc5d688` together, `0x1fc5d8f0`, `0x1fc5da74`). The image holds 1 and no payload code stores to it, so the prints are on; the value is inferred because the payload's initial data was read as bytes and the word is relocated at run time. |
| `0x1fc5d8a4` to `0x1fc5d8e0`, `0x1fc5d924` to `0x1fc5d950` | Count of the master router's hub ports and its bit length; the hub's index follows the port. |
| `0x1fc5c52c` to `0x1fc5c76c` | The loop that sums the meta-dimension bits M (read only in outline). |
| `0x1fc236b4` to `0x1fc23774`, `0x1fc238e0` to `0x1fc23e0c` | The walk's test of a router's existing number and its keep-or-set branch (replay). |
| `0x1fc23ec0` to `0x1fc23f1c` | The up-direction crossing of a MetaRouter, next to the same-depth and different-depth sites above. |
| `0x1fc24c70` to `0x1fc24cc0` | Where the express flag is set, the second branch of the express rule (port marked unused and no dimension slots left). |

## Region size from NASIDs

| Fact | Grade | Evidence and limit |
|---|---|---|
| If any hub's NASID is 64 or more after the offset, the PROM sets the flag-word bit that selects region size 1, and prints "Note: Setting region size to %d (%s mode)", with the size and the mode name filled in. Node-number distribution later writes that size into every hub's node-number word. Region size 1 is the coarse value of the Bedrock local block. | established | The loop that tests each hub against 64, the flag store and the message. The node-number setter's stores to the same register are read in [the write-timing page](../../devices/hub/config-write-timing.md). |
| The `force_coarse` setting can force a larger region size. The PROM then prints "*** Warning: force_coarse = %d". | established | Same routine. The switch name is also noted in the write-timing page. |

## What IRIX does with NASIDs

| Fact | Grade | Evidence and limit |
|---|---|---|
| The kernel gives compact node id *i* to the NASID in entry *i* of the node table in the global data area. The table has 128 halfword entries and the kernel skips empty ones. A second, short table marked by a four-letter tag can add up to four more nodes. | established for the node ids | The node-probe loop walks 128 halfword entries. Each non-empty entry is stored into both lookup arrays and passed, with its index, to the per-node processor routine. OpenBSD's walk agrees. |
| The kernel does not number processors itself. In the IRIX 6.5.7m public source (IP27, the SN kernel PROM-interface code, `cpu_node_probe` and `do_cpumask`) each processor's number is the virtual id stored in its CPU record of the configuration data the PROM builds; the per-node routine only records which compact node holds it and sets the enabled bit. The kernel then asserts that processor numbers rise with compact node id (numbers of a disabled processor may break the order). So processor order follows table order, not ascending NASID, provided the PROM assigns virtual ids that way. | established (IP27, 6.5.7m source); inferred (IP35, 6.5.30 kernel not re-read) | The IP35 I/O PROM assigns them in compact-node order (next rows). |
| The first physical memory click is computed from the lowest NASID in the table, not from node 0 or the console node. | established | The first-click routine calls a lowest-NASID helper and turns the result into a 16 KiB click. |
| A running kernel reads its own NASID from the local block identity word at each use, and builds its NASID tables once, at boot. It never reads local-block scratch 1, where the PROM posts each hub's number (see how the PROM delivers it above). It has no handler for a renumbering. A rewrite of the identity word under a running kernel is undefined and, by the code, fails at the next use. | inferred | Code read, not run. |
| The IRIX 6.5.7m kernel (IP27) does not require the boot node, or the console node, to be compact node 0 or to have the lowest NASID. It takes `master_nasid` from the node of the processor it boots on and asserts that the compact id it finds for that processor maps back to the same NASID (the SN kernel initialisation code, `mlreset`); the console node is read separately from the console record of the PROM's configuration data (the SN kernel PROM-interface code, `get_console_nasid`) and is used to find the console IOC3. Only the source's simulator path, which fakes the PROM, forces the master to compact node 0 (`init_gda`); it is not used with a real PROM. | established (IP27, 6.5.7m source); inferred (IP35, 6.5.30 kernel not re-read) | The IP35 I/O PROM places the master node first in the table (node-table row below). |
| The node table is filled by the base I/O PROM, not by the CPU PROM. Its routine `number_cpus_and_nodes` (6.5.30 I/O PROM image, load address `0xc000000013000000`, code at `0x130e0860` to `0x130e0960`) writes the table as the NASIDs of the nodes found: first the master's NASID as entry 0, then every found NASID above it in ascending order, then every found NASID below it, so compact node 0 is the master node and the rest rise with NASID, wrapping past the highest. If the count differs from the number of nodes found it prints "Nodes numbered 0x%x. Nodes found 0x%x!". The routine matches `number_cpus_and_nodes` in the public IRIX 6.5.7m I/O PROM source (the IO6 PROM source (node traversal)), which also fills the table for IP27. The IP35 CPU PROM image has no store to the global data area's table (the three places that test the global data area magic only read it). | established | The shipped I/O PROM was read at the routine; the source was read for the same logic and the strings ("number_cpus_and_nodes: Error - No IP35 on nasid %d!") match the shipped image. |
| The same routine assigns each processor its virtual id, which is the id the kernel uses (see the processor-numbering row above). It walks compact nodes in table order; within a node, enabled processors take the next number from one running counter and disabled processors take numbers from a second counter that starts at the count of enabled processors in the whole system, so every enabled processor is numbered before any disabled one. The hub record's own virtual id is its compact node number. | established | Same code (`0x130e0a40` to `0x130e0b88`: the stores of the counters to byte offset `0x1c` of each component record); source: the node-traversal code, `number_cpus_and_nodes`. |

## Consequence for the Cx-brick

| Fact | Grade | Evidence and limit |
|---|---|---|
| With the guide's numbers, the lowest NASID is board 1 (NASID *n*), not board 0 (*n*+2). IRIX would start its physical memory at the lowest-NASID board's memory (board 1 here). Compact node 0 is the master node (the boot node's board), and the other boards follow in ascending NASID from the master, wrapping past the highest. | inferred | Follows from the first-click fact and the guide's order. Nothing read requires the console node to be node 0 or the lowest NASID, but the kernel's boot-node selection was not read. |
| Hypothesis: the PROM numbers hubs by their place in the router graph, so the guide's order is the order in which the boards' links reach the router ports. One reading puts board 1 on router port 2, board 2 on port 3, board 0 on port 4 and board 3 on port 5. | unknown | The guide and the rear XIO labels give numbers, not ports. The router port order is already unknown on the [Cx-brick page](../bricks/cxbrick.md#what-is-not-settled). Route: the real router-board wiring, or a real `hinv -v` with NASIDs. |

## Origin 300 captures and the numbering order

Three published Origin 300 console captures show the numbers coming from discovery, not from the module number, and two different orders appeared for similar hub pairs; so the order of discovery is a possible input to the calculation as well as router port (observed in the captures; the captures' machines are not recorded here). The hypothesis above that the guide's board order 1, 2, 0, 3 is the order in which boards' links reach router ports 2, 3, 4 and 5 remains unknown. If it holds, wiring board *n* to port *n* + 2 reproduces board order, not the guide's order. A test that would settle it: with every L1 answer held identical, run the stock PROM 6.210 on a four-board Cx-brick wired both ways and compare the printed NASIDs (they should follow the ports); repeat with three and then two boards to read off the base *n* and the order with fewer boards; set the offset setting so the highest NASID reaches 64 to see the coarse-mode note; write-watch the node table to see its fill order.

## What is not settled

| Unknown | Route that would settle it |
|---|---|
| The contents of the weight table (stride 9 words) `0x1fc237d0` indexes (how many bits a metarouter link adds), and which hub-facing port each Cx-brick board lands on | What leaves the table's memory (`0x1fd686b0` to `0x1fd687f4`) with data (the loader or a data-area clear that was not read; no store into it was found, which fits a table the tree walk fills at run time through an address the search missed, inferred), and the router board wiring |
| The NASID base *n* and the order with fewer than four boards | A real `hinv -v` with NASIDs, from a brick with fewer boards |
| The real board-to-port wiring of the Cx-brick router board | A router-board schematic or photograph, or a real `hinv -v` with NASIDs |
