# SHub 2: finding one directly cabled neighbour (network interface, vector engine, TIO)

Question. When a SHub 2 node has one TIO cabled straight to a network port and no router, what does the SHub 2 PROM (`shub2snprom.bin`, snprom 10.54 build 70399, SAL 1.54, sha256 `3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793`) read, write and poll at the network-interface link blocks and the vector registers, in what order, and what must come back for it to print "Found 2 objects" and go on to number and program the TIO? This page is the contract for a model of that pair. It continues [section 4a of the shell page](shub2-to-shell.md#4a-numalink-discovery-for-one-node-0xff450350), which covers one node with nothing cabled. The SHub 1 account of the same mechanism is [numalink-neighbours.md](../../software/firmware/snprom/numalink-neighbours.md); the vector register names are in [the router node-access page](../router_nl4/node-access.md).

**Method.** The whole image was imported flat at `0xff400000` into Ghidra with the IA-64 module and every function decompiled; each constant, width, compare and call order quoted below was then checked in an `ia64-linux-gnu-objdump` listing of the same bytes. Method tables were dumped from the image (the three chip tables at `0xff5fce08`, `0xff5fd188` and `0xff5fd508`, each slot a pointer to an entry/gp pair). Nothing was run and no hardware was read. The decompiler output is navigation; the grades rest on the listing.

**Grades.** *established*: the access, width, value or branch is read in the listing. *software expectation*: what the PROM needs or tolerates, not a silicon fact (no SHub 2 or TIO register specification is held, so no reset value below is established). *inferred*: reasoned, reason given. *unknown*: not settled, with what would settle it.

## What the PROM walks (established)

`main_two` (`0xff42cd70`) runs the discovery at progress `0x1c` (`0xff450350`, call at `0xff42d07c`), then at progress `0x1d` assigns node numbers (`0xff455e80`) and distributes routing tables (`0xff467320`). Stop codes: `0x8f` when discovery fails, `0x8b` when numbering fails, `0x8c` when distribution fails. Discovery skips itself when bit 11 of the debug word `0x2_101d_0380` is set.

The crawl is `0xff44fd70`:

1. Builds a configuration list (magic `0x50434647`, "PCFG"; 0x48 bytes per object, ports array of 0x28 bytes per port, 1-based) and adds the local node as object 0 (`0xff44dad0`).
2. For each object in list order (the count grows while the loop runs) and each of its ports 1 to N (N from method slot `0x188`: 2 for SHub 2, TIO and router), when byte 3 of the port record has bit 0 set it runs one discovery step `0xff44e170` ("discover_object"). A failing step is counted; the fourth failure stops with "LLP link was up but could not talk to router." (return -1, stop `0x8f`).
3. Prints `Found %d objects (%d chipsets, %d routers, %d iochipsets) in %ld usec`. The class of an object is method slot `0x190`: SHub 2 returns 1, the NL4 router 2, the TIO 3.

For one SHub 2 plus one TIO the expected line is `Found 2 objects (1 chipsets, 0 routers, 1 iochipsets)`.

## Which chip answers which question (established)

| Slot | SHub 2 table `0xff5fce08` (part `0x254`) | TIO table `0xff5fd508` (part `0x4422`) |
|---|---|---|
| `0x00` / `0x08` | name `0xff4ae5c0`, accept `0xff4ae5e0` (`mov r14=596`) | name `0xff4af350`, accept `0xff4af370` (`mov r14=17442`) |
| `0x168` read advertisement word | `0xff4ae610`: `0x101d_0080` | `0xff4af3a0`: `0x901d_0080` |
| `0x170` write advertisement word | `0xff4ae560`: `0x101d_0080` | `0xff4b0fc0`: `0x901d_0080` |
| `0x188` ports | 2 | 2 |
| `0x190` class | 1 | 3 |
| `0x1a0` arrival port from the chip word | bit 56 | bit 56 |
| `0x1a8` link error counters of port n | two reads: `0x5000_0050 + 0x2000 n` (low 32 bits) and `0x5000_0058 + 0x2000 n` (`0xff469760`) | one read of `0xd000_0048 + 0x2000 n`: byte 0 and bits 23:8 (`0xff46dc60`) |
| `0x1b0` port-up mask (bit n set when port n is up) | `0xff4698a0`, per port `0xff4690b0` | `0xff46dd30`, per port `0xff46d0f0` |
| `0x1c0` neighbour advertisement and identity | `0xff469f90` | `0xff46e2c0` |
| `0x1c8` object set-up from the two words | `0xff46a120` | `0xff46e4a0` |
| `0x278` register holding the object's geoid word ("pushed data") | `0x1003_8200` | `0x901d_0100` |

The part number selects the table through `0xff423100`, which walks the list at `0xff5fd888` (SHub 2, NL4 router, TIO) calling each accept method with the part (16 bits) and revision. Accept methods test the part only. A part that matches none gives a null table (the next indirect call is through address 0): **an unknown part number crashes the PROM** (inferred from the null return and the immediate call through the table at `0xff44f6cc` to `0xff44f78c`; not run).

## Step 1: the local node's own network interface (established)

The local object is read from the PROM's node record, its advertisement word `SCRATCH1` (`0x2_101d_0080`) is read through slot `0x168`, and the object is added (`0xff44dad0`, which calls slot `0x1c8` = `0xff46a120` with chip word 0 and that `SCRATCH1`). In `0xff46a120`:

- **`SCRATCH1` bit 40 clear:** the object's node id is set to `0xffff`, no port is probed, and the port-up flags come straight from `SCRATCH1` bits 55:54. With a node that has not published either, no port is flagged and the PROM prints "Found 1 objects" (this is the one-node case of the shell page).
- **bit 40 set:** `0xff4698a0` tests both ports (below), the node id becomes bits 45:32 of the chip word passed in (0 for the local object, which is added with chip word 0), and for p = 0, 1 the PROM reads `0x2_5000_0010 + 0x2000 p` (`LLP_RESET_EN`): bit 0 clear sets bit 1 of the port record's flag byte, bit 0 set clears it. Bit 0 of that flag byte is the port-up bit the crawl tests. A model returns `LLP_RESET_EN` with bit 0 set.

Per-port test `0xff4690b0(port p)`, offsets from `0x2_5000_0000 + 0x2000 p` (direct reads and writes of the local node, no vector request):

| # | Access | Condition | Result |
|---|---|---|---|
| 1 | R `+0x48` | bit 35 set | W the same value with bit 35 cleared, R again; still set returns 0 (down, no message) |
| 2 | R `+0x00` | low nibble must be `0xe` | any other value returns -1 (the caller prints `shub2_port_status: vector 0x%lx/%d NI%d from %I failed: %s`, and the port bit stays 0) |
| 3 | for i = 0 to 3: R `+0x1040 + 0x10 i`, each polled up to 128 times | bits 22:16 must become non-zero | 128 reads with bits 22:16 zero returns -1 for the port |
| 4 | none | | returns 1 (up) |

Step 3 is skipped when CPU ID register 2 holds the simulator marker `0xaeeeeeee8badbeef` (read at `0xff4690b0`, `cmp` on the same constant as elsewhere on the shell page). Established for offsets, tests and widths; software expectation for the values.

For the cabled port a model returns `+0x00` low nibble `0xe`, `+0x48` bit 35 clear and `+0x1040`, `+0x1050`, `+0x1060`, `+0x1070` each with a non-zero value in bits 22:16 (`0x1_0000` is enough); for the other port any other nibble (0 is fine) and the PROM prints the expected "failed" line for it.

**Where the node's bit 40 or bits 55:54 come from before the crawl: unknown.** The writers of the node's own `SCRATCH1` found are the election at `0x2_101d_0088` (slice plus 1), `0xff4191b0` (sets bit 41 once all four slices have passed it; callers `0xff402b7c`, `0xff40324c`, `0xff4d423c`, `0xff4d42bc`, `0xff4d435c`; whether that is before progress `0x1c` was not traced) and `0xff418d80` (sets bit 39; its only caller is the fatal-error stop `0xff4e2c30`, "%s:ERR %x"). Bit 40 is written by `0xff457750` at progress `0x23`, after the crawl; the setter method (slot `0x1f8`, `0xff46cf30`) has no caller I could find. So either hardware, the system controller or something not found presets bit 40 (or bits 55:54), or the crawl never leaves a real node. A model that wants a neighbour found must present bit 40 set in `SCRATCH1` from before progress `0x1c`; that is an approximation until the source is found. What would settle it: a trace of `SCRATCH1` on a machine that finds a neighbour, or the caller of slot `0x1f8`.

## Step 2: the vector engine (established)

Every access to a remote chip while the crawl runs goes through `0xff419e80` (read) or `0xff41ad30` (write), arguments (route, issuing node id, register offset on the remote chip, data or result pointer). A zero route is a plain 8-byte access in the target's global window and uses none of the registers below (this is the local-node and post-distribution form). A non-zero route runs the sequence below. The registers are the issuing SHub's own, reached through the global window of its own NASID (`bit 63 | 0x3_0000_0000 | NASID << (40 - V) | offset`, V read from `0x2_2011_0000` on every access), so a model must decode them both at `0x2_xxxx_xxxx` and at the global form of its own NASID.

| Register | Address (offset) | PROM access | A model returns |
|---|---|---|---|
| `VEC_DATA` | `0x1006_7000` | W the data (write request only) | storage |
| `VEC_PARMS` | `0x1006_7080` | R polled until bit 63 reads 0 (up to 1024 reads); then W the command | bit 63 reads 0 when idle; bit 62 is the start bit in the command |
| `VEC_ROUTE` | `0x1006_7100` | W route `>> 4`, or `0xf_0000_0000` when that is 0 | storage |
| `VEC_RDDATA` | `0x1007_4000` | W `0xdeadbeefdeadbeef` (read request only); R the answer when the status goes valid | the reply data |
| `VEC_STATUS` | `0x1007_4100` | W 0, R (bit 63 must read 0); then R every 100 us, up to 1024 times, until bit 63 is set | see the reply row below |
| `VEC_RETURN`, `VEC_STATUS_ALIAS` | `0x1007_4080`, `0x1007_4108` | **never accessed**: no immediate or computed form of either offset occurs in the image (listing scan of every `movl`) | not needed |

Order of one request (read `0xff419e80`, write `0xff41ad30`; same except where marked), established in the listing:

1. Take software lock 9 on the local node (`0xff423070(9, 5000000)`: spin on `0x2_101d_0188` as a lock, test and set bit 9 of `0x2_101d_0280`, release by W 0 to `0x2_101d_0180`; plain storage that reads 0 satisfies it). A lock timeout prints "WARNING: breaking vector lock on node %d." and the request goes on.
2. W `VEC_STATUS` 0; R `VEC_STATUS`; bit 63 set returns -1.
3. Poll `VEC_PARMS` bit 63 clear, up to 1024 reads; if it never clears, release the lock, wait and retry (see below).
4. Read: W `VEC_RDDATA` `0xdeadbeefdeadbeef`. Write: W `VEC_DATA` the data.
5. W `VEC_ROUTE`.
6. W `VEC_PARMS` = `((first route nibble - 1) * 2) | (offset & 0x7_ffff_fff8) | command`, with command `0x4000_0e40_0000_0000` for a read (start bit 62, `PIO_ID` `0x1c8` in bits 45:35, type 0) and `0x4000_03d8_0000_0001` for a write (`PIO_ID` `0x7b`, type 1). The first nibble is 1 or 2 (the local network port plus one) and its value minus one lands in `VEC_PARMS` bit 1 (`NI_PORT`).
7. Read: up to 1024 times, wait 100 us, R `VEC_STATUS`; when bit 63 is set, R `VEC_RDDATA` and stop. Write: the same poll without the data read.
8. Release the lock, then judge the status word: bit 62 set is -2; type (bits 2:0) 4 is -4, 5 is -5, 6 is -6; type 0 for a read (type 1 for a write) with bits 45:35 equal to `0x1c8` (`0x7b`) and `(offset XOR status) & 0x7_ffff_fff8` zero is success; anything else is -3. No reply after the poll: release, wait (the waits start at 100 us and grow), up to eight attempts, then -7 (code `0xfffffffffffffff9`). `SOURCE` bits are not examined.

**A model's reply.** After the `VEC_PARMS` write with bit 62, the next read of `VEC_STATUS` returns bit 63 set, bit 62 clear, bits 2:0 = 0 (read) or 1 (write), bits 45:35 the request's `PIO_ID`, bits 34:3 the request's address, and `VEC_RDDATA` the register's value. Answering at once satisfies the first poll. Error types 4, 5 and 6 and the overrun bit have no model use here; what they mean in hardware is unknown (the SHub 1 page has the same gap).

**Route format (established).** The route is up to sixteen nibbles, lowest first (`0xff41bbb0` counts nibbles up to the first zero one; 16 is "Max vector length 16 exceeded"). The first nibble picks the local network port (1 = NI0, 2 = NI1); `VEC_ROUTE` gets the rest shifted down one nibble. The PROM builds the route to the neighbour of object k through its port q as `route(k) | q << (4 * length)` (`0xff41bca0`), so the TIO reached out of the local port NI0 has route `0x1` and the request leaving the TIO's port 0 again has route `0x11`. What the hardware does with later nibbles is **inferred**: each later nibble names the output port at the next chip the request enters; a router forwards it, and a chip that is the end of the path services it. The PROM relies on exactly this in the loop-back below.

## Step 3: one discovery step toward the TIO (established)

`0xff44e170(cfg, k, q)` for the local node (k = 0) and its port q (1 for NI0), route R = `1`, run only when the local port record has bit 0 set. It zeroes a temporary object whose node id is the issuer's, sets its route to R, then:

1. **Chip-word read and link check, `intcon_chklink` (`0xff44f540`).** Vector read of offset 0 at route R into the chip word (a failed read prints `intcon_chklink: vector read 0x%lx CHIPID from %I failed: %s` and is retried once). Stores part (bits 27:12), revision (31:28) and looks the table up. The number of extra chip-word reads is the low two bits of the debug word: 0 gives one, 1 skips the whole check, 2 gives two, 3 gives four. Around the extra reads the PROM reads the link error counters of both ends (neighbour: slot `0x1a8` at its arrival port, bit 56 of the chip word; local end: the same method on the object one hop back, here the local node, at port `last nibble - 1`) and fails the link (`intcon_chklink: Detected %d %s errors in port %d`, stop code `0x96`) if any of the four counters grows by more than 50. Counters that never change pass.
2. **Slot `0x1c0`** (advertisement and identity of the neighbour, below), called with the temporary object, a pointer for the neighbour's advertisement word and one for the chip word.
3. **Insert, `0xff44dad0`:** compares the new object's geoid against every object in the list (`0xff426220`: the module word with the type byte masked, then slot, then slab, then the kind); an equal geoid adds nothing and returns the existing index. A new one is copied into the list, its class counted, a ports array of `ports + 1` records allocated, and slot `0x1c8` called with the chip word and the advertisement word.
4. The local port record gets the neighbour's index and `arrival port + 1` (slot `0x1a0`), so the link is recorded.

### Chip word returned for a TIO (established for use, unknown for hardware)

Vector read of offset 0 (the PROM's own direct read of a TIO uses `0x8000_0000` for the same word: [TIO identification](../tio/prom-access.md#tio-class-in-the-prom-established)):

| Bits | Used as | Model value |
|---|---|---|
| 27:12 | part number | `0x4422`; anything else selects another table or none |
| 31:28 | revision | any (stored, not tested here); the TIO page's open point on the real revision stands |
| 56 | arrival port (slot `0x1a0`, `extr.u 56,1`) | the TIO network port the request entered by, 0 or 1; the PROM then reads that port's error counters and records `bit 56 + 1` as the neighbour's port |
| 45:32 | node number | **not used** for a TIO whose `SCRATCH1` bit 40 is clear (the object id is set to `0xffff` and numbered later); a SHub neighbour with bit 40 set uses it as its node id |
| all others | not read | 0 |

For a SHub 2 neighbour (part `0x254`) the same word, with bit 56 the arrival port and bits 45:32 the neighbour's node id (read only when its `SCRATCH1` bit 40 is set).

### Slot `0x1c0` for a TIO, `0xff46e2c0` (established)

Reached when the TIO's `SCRATCH1` (`0x901d_0080`) reads 0, which is the case for a TIO nobody has advertised: the PROM advertises it on the TIO's behalf in `cache_advert` (`0xff46d460`):

1. R `0x901d_0080`. While it is 0: try the lock (R `0x901d_0188`: bit 0 must read 0; a timeout of 0, so one try per pass), re-read `0x901d_0080`, keep trying for 10 s with 10 ms between passes ("cache_advert: timed out locking 0x%lx from %I" on expiry).
2. Word still 0 with the lock held: W `0x901d_0000` 0 twice.
3. Port status of both TIO ports through slot `0x1b0` (`0xff46d0f0`, vector reads with route R, per port n at `0xd000_0000 + 0x2000 n`): R `+0x48` (bit 35 set: W it back cleared, R again, still set means down), R `+0x00` (low nibble must be **9**, not `0xe`), then four times R `+0x1040 + 0x10 i` (bits 22:16 non-zero within 128 reads). Result mask bit n = 1 for a port that passes; a port that fails prints `tio_port_status: vector 0x%lx/%d NI%d from %I failed: %s` and the bit stays 0. For a TIO with one cable the other port prints this once; that is expected.
4. Four system-controller requests about the TIO's module (`sysctl_vec_moduleid_get`, `sysctl_vec_slot_get`, `sysctl_vec_slab_get`, `sysctl_vec_partition_get`: `0xff4931e0`, `0xff4933a0`, `0xff493580`, `0xff493750`; request ids `0x0003`, `0x0013`, `0x000e`, `0x0009`, the same four the SHub 1 page decodes). Each prints `cache_advert: sysctl_vec_..._get failed for TIO.` and continues with -1 (byte `0xff`) when it fails; none stops the step. They go through a per-object context (`0xff49ef20`) that also makes global-window accesses to the object, which were not traced. What the controller must answer is the controller-identity question of the base I/O blade and is **not read here**; see the open list.
5. Pushed data (`0xff4a1090`): R `0x901d_0100`, W it back with the geoid fields (`(module >> 16 & 0x1ff) << 26 | (module & 0x3f) << 20 | slab << 16 | slot << 35 | partition << 8`, other bits kept except bit 19, and low byte `0x6c`). A failure here is the one failure that fails the step.
6. W `0x901d_0080` = the old word with bits 58 and 39 set, the port mask in bits 55:54 and the module's bits 15:8 in bits 30:23 (`(uVar7 & 3) << 54 | old & 0xfb3fff7fffffffff | 0x0400_0080_0000_0000`, then `(module >> 8 & 0xff) << 23`).
7. W `0x901d_0180` 0 (unlock).

Then `0xff46e2c0` reads the pushed-data register back (`0xff4a1310`: R `0x901d_0100`; the low byte must be `0x6c` or the step prints `tio_discover: sysctl_get_pushed_data failed` and builds a zero geoid) and decodes it: bits 38:35 slot, 34:26 rack, 25:20 bay, 18:16 slab, 15:8 partition. It builds the TIO's geoid (type 4) from them. A zero geoid (read failed) equals the local node's and the TIO would be dropped as a duplicate: the register must hold what the PROM wrote.

Plain read and write storage for `0x901d_0000`, `0x901d_0080`, `0x901d_0100`, `0x901d_0180`, `0x901d_0188` (reads 0), and `0xd000_0000`, `0xd000_0048`, `0xd000_0010`, `0xd000_1040` blocks with the values above is all this step needs from the TIO.

### What the insert does with a TIO (established)

Slot `0x1c8` for a TIO (`0xff46e4a0`) sets flags `0x2010000` on the object, and with the advertisement word's bit 40 clear (the case here, the PROM's advert does not set it) sets its node id to `0xffff` and takes the two port-up flags from the word's bits 55:54. With bit 40 set it would instead call the port test again, take the node id from the chip word and read `0xd000_0010 + 0x2000 p`. Either way the TIO's ports whose bit is set are crawled next.

## Step 4: the loop-back through the TIO (established, inferred for the hardware)

The TIO's port record for its port 0 has its up bit set, so the crawl runs `0xff44e170(cfg, 1, 1)` with route `0x11`: out of the local NI0, into the TIO, and out of the TIO's port 0 again, which is the same cable back to the local node. The request therefore has to arrive at the local SHub's vector engine and be answered as the local node's own chip word (part `0x254`, bit 56 = the local port it arrived on, 0 for NI0). On a model: **a vector request whose route continues past a chip must be forwarded out of that chip's named port, and a request that comes back to the issuer is serviced by the issuer's own vector target**, not dropped and not answered by the TIO. The SHub 1 page reports the same loop-back for two nodes and for a stand-in ([numalink-neighbours.md](../../software/firmware/snprom/numalink-neighbours.md#what-an-emulator-run-of-the-stock-prom-showed-2026-11-21)).

For this second step the PROM then does against the local node, now through route `0x11` (so as vector requests to the node itself):

- `intcon_chklink` as above: R offset 0 two or more times, with the counters at both ends (the previous hop is the TIO: the counter read of the TIO's arrival port, then the local node's `0x5000_0050`/`0x5000_0058`).
- Slot `0x1c0` for a SHub 2, `0xff469f90` (`0xff469420`): R `0x101d_0080`; **a word with bits 55:54 non-zero returns at once**; a zero word, or one with bit 39 or bit 41 set, goes on; any other non-zero word waits up to 300 s polling every 10 ms (`300000000` microsecond units; then bit 41 is forced). The wait does not happen when the local node's `SCRATCH1` already has bit 41 (set by `0xff4191b0`, timing not traced) or bit 39 set; a model whose `SCRATCH1` is plain storage should keep bit 41 as the PROM wrote it, and one that reads 0 gets the zero-word branch (no wait). It then W `0x101d_0300` 0 and W `0x101d_0280` 0 (the local node's scratch word 6 and software lock word, through the loop-back), tests both local ports again through vector reads, W `0x101d_0080` with the port mask in bits 55:54 and bit 39, then reads the pushed-data word `0x1003_8200` (low byte must be `0x6c`, else "shub2_discover: sysctl_get_pushed_data failed" and a zero geoid) and builds a type-2 geoid from it.
- The insert compares that geoid with the local node's. They match only if the local node's pushed-data word, its geoid from the system controller and the controller's answers agree, or if both are zero. A mismatch adds the local node a second time as object 2 (and a third object, `Found 3 objects`). With a model whose `0x1003_8200` is plain storage reading 0, the read fails softly, the geoid is zero and the loop-back is dropped as a duplicate of the local node only if the local object's geoid is also zero, which was not established (the local geoid is built from controller answers in `main`; not read for SHub 2). **Open: see the end.**

## What the PROM does after "Found N objects" (established)

1. `0xff450350` writes the object count to `SCRATCH1` bits 15:0 of the local node (slot `0x170`), waits up to 300 s for each peer chipset of class 1 whose bit-40 flag is clear (none for a TIO, class 3), then sets `SCRATCH1` bit 22 (`0x40_0000`).
2. Progress `0x1d`, numbering `0xff455e80`: the environment variables `NASIDOffset` (default 0), `NASIDStride` (default 2) and `RtrRoutes` (default 0) are read through the PROM's variable store; with debug word bit 5 set they are not. With no router the fat-tree depth is 0. An object whose bit-40 flag is clear takes the lowest unused number from a counter that starts at 0 for class 1 and at 1 for the others and steps by 2; the node number is `NASIDOffset + number * (NASIDStride / 2) | (number & 1)`. So **the local SHub keeps node 0 and the TIO gets node 1** with the defaults (inferred: the numbering function was read in the decompile only; the SHub 1 image has the same logic, read in full on [that page](../../software/firmware/snprom/numalink-neighbours.md#a-second-node-that-runs-its-own-prom-the-two-node-brick)). An error here prints `*** Configuration Error: please check NUMAlink cabling.` and stops `0x8b`.
3. Distribution `0xff467320`, TIO slot `0x1d8` (`0xff46eaa0`) writes the TIO's tables **by vector write** with route R and the issuer's node id substituted for the object's: per port p = 0, 1 the 256 + 256 entries at `0xd002_4000 + 0x2000 p` and `0xd002_4800 + 0x2000 p`, `0xd002_5000 + 0x2000 p` := 0, optional read-modify-writes of `0xd003_0490 + 0x200 p` and `0xd003_0520 + 0x200 p`, then 256 entries each at `0xd002_0000` and `0xd002_0800`, `0xd002_1000` := 0, slot `0x1b8` (`0xff46dee0`) and finally the TIO's node-number register `0x9006_0e80` (bits 45:32 = its new node number, via `0xff4af670`). Each write is a vector write and must answer type 1, `PIO_ID` `0x7b` and the echoed address. These are the rows the [TIO page](../tio/prom-access.md#order-of-events-established-unless-marked) lists; what is new here is that they are not direct accesses. A counter `0x2_5003_1580` on the local node is read and incremented before each (`0xff44f470`).
4. After that the PROM copies each class-3 object, **sets its route to 0 and uses the TIO's new node number** (`0xff42c980`: `local_8 = 0` zeroes the route word of the copy before slot `0x28` is called). So the TIO's own accesses from then on are the direct global-window ones of the [TIO page](../tio/prom-access.md#how-the-prom-addresses-a-tio-established): the TIO must answer at `bit 63 | 1 << (40 - V) | (1 << (38 - V)) | 0x8000_0000 | offset` (node number 1). The vector engine is not used again for it, except to read `0x901d_0080` for the "already claimed" test (bit 56 of the word, `0xff42c670`; with the route zeroed that is a direct read).

## The contract for a directly cabled TIO

For a model of one SHub 2 node (NASID 0) with a TIO cabled to its NI0:

| # | What | Required | Grade |
|---|---|---|---|
| 1 | `SCRATCH1` of the node before progress `0x1c` | bit 40 set (so the node's network interface is probed); bits 55:54 clear; the word non-zero only if it has bit 39 or 41 set (else the loop-back waits 300 s) | software expectation; the source of bit 40 is unknown (above) |
| 2 | local `0x5000_0000` | low nibble `0xe` | established |
| 3 | local `0x5000_0048` | bit 35 clear | established |
| 4 | local `0x5000_1040`, `+0x10`, `+0x20`, `+0x30` | bits 22:16 non-zero on the first read | established |
| 5 | local `0x5000_0010` | bit 0 set | software expectation |
| 6 | local `0x5000_0050`, `0x5000_0058` | constant (any value that does not rise by more than 50 between reads) | established |
| 7 | the other local port | `0x5000_2000` low nibble not `0xe` | established |
| 8 | vector registers `0x1006_7000`, `0x1006_7080`, `0x1006_7100`, `0x1007_4000`, `0x1007_4100` | as the table above, both at `0x2_` and at the node's global form | established |
| 9 | route resolution | route nibble 1 reaches the TIO's port 0, a further nibble 1 leaves it by port 0 and returns to the SHub, whose own vector target answers it | established (the PROM sends it); inferred (hardware) |
| 10 | TIO chip word | part `0x4422`, bit 56 = the TIO port number the cable is on | established |
| 11 | TIO `0x901d_0000`, `0x901d_0080` (resets to 0), `0x901d_0100`, `0x901d_0180`, `0x901d_0188` (reads bit 0 = 0) | read/write storage | established (access); software expectation (values) |
| 12 | TIO NI port n: `0xd000_0000 + 0x2000 n` low nibble 9 on the cabled port; `+0x48` bit 35 clear; `+0x1040 + 0x10 i` bits 22:16 non-zero; `+0x48` byte 0 and bits 23:8 constant | the PROM prints a "failed" line for a port that is not up | established |
| 13 | system controller | requests `0x0003`, `0x0013`, `0x000e`, `0x0009` about the TIO's module; a failure leaves -1 fields in the geoid and the partition byte `0xff`, which gates the TIO's later set-up (open list) | software expectation |
| 14 | the TIO tables of the distribution step (`0xd002_xxxx`, `0xd003_xxxx`, `0xd000_0020`, `0x9006_0e80`) | read/write storage reached by vector write; `0x9006_0e80` bits 45:32 take the new number | established |
| 15 | afterwards | node 0 for the SHub, node 1 for the TIO; direct global-window accesses to node 1 reach the TIO | established (numbering inferred) |
| 16 | the routing tables the PROM writes into the SHub (`0x5002_4000...`) | plain storage; a model cables the pair directly and does not need to decode them | approximation |

## Open

- **The source of `SCRATCH1` bit 40 (or bits 55:54) before the crawl.** Settle by finding the caller of method slot `0x1f8` (`0xff46cf30`) or the writer in a trace of a system that discovers a neighbour.
- **The local node's geoid and the loop-back.** Whether the loop-back is dropped as a duplicate depends on the local node's geoid and its `0x1003_8200` word agreeing. The local geoid is built from system-controller answers in `main` (as on SHub 1); the SHub 2 builder was not read. Settle by reading that builder, or by a model run that prints `Found %d objects`.
- **What the system controller answers for the TIO's module** (`0x0003`, `0x0013`, `0x000e`, `0x0009` through the per-object context `0xff49ef20`): the identity of the base I/O blade's controller. The partition byte the TIO's pushed data carries (bits 15:8) must equal the local node's record byte `+5` or the TIO's later set-up (`0xff42c980`, which tests that byte) does not run; where the local byte comes from for SHub 2 was not read.
- **Reply types 4, 5, 6 and the overrun bit**: not produced by anything here.
- **The hardware's treatment of a request whose route is not exhausted at a chip** (item 9): inferred from the PROM's use; settle by a TIO or SHub 2 specification.
