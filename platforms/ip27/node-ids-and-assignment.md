# IP27 node numbers: where they live, who assigns them, and the KLCONFIG hub record

Also searched as: NASID, node id, node number, software node-id, Change Node ID, `nasid_assign`, NI_STATUS_REV_ID node
field, NSRI_NODEID, port descriptor, hub port index, PCFG record, pcfg_ent, KLCONFIG hub component, `klhub_t`, `klport_t`,
single-node Origin 200 NASID, populate site, populate gate, PCFG entry addresses (`0x1b00220`, `0x1b00420`), self record and peer slot node-number halfword (`+0x22`, `+0x222`), who writes it.

This page says which structures carry a node number on an IP27 (Origin 200, Origin 2000, Onyx2) boot, who writes each one
and when, how the PROM chooses the values (including a lone node and a back-to-back pair), and the byte layout of the
KLCONFIG hub record that the kernel reads afterwards. The order of the writes to the Hub registers and what the other
processors do meanwhile is in [../../software/firmware/ip27/prom-node-numbering.md](../../software/firmware/ip27/prom-node-numbering.md). The advertisement word, barrier,
discovery deadlines and launch are in [../../software/firmware/ip27/cross-node-boot-checks.md](../../software/firmware/ip27/cross-node-boot-checks.md).

Sources and ratings. **Established** means read in the 6.156 image's code (addresses given, payload load addresses, low 32
bits) or in the IRIX 6.5.7 IP27 PROM sources and cross-checked against the same code in the 6.156 image. The 6.5.7 sources
are older than PROM 6.156, so a point read only there is marked "source only". **Inferred**, **unknown** as in
[AGENTS.md](../../AGENTS.md). KLCONFIG layouts are from the 6.5.7 kernel headers; the 64-bit offsets were computed from
them, and the SN2 page [platforms/sn2/klconfig.md](../sn2/klconfig.md) uses the same common header, whose 56-byte size
agrees with the computation here.

## The places a node number lives

| Where | Width and position | Written by | Read by | Notes |
|---|---|---|---|---|
| Hub NI_STATUS_REV_ID (`0x600000`) node field | 9 bits, 16:8 (mask NSRI_NODEID) | PROM only: `net_node_set` (0x1fc4d37c), and a vector read-modify-write from the global master for a hub with no processors | PROM `get_nasid`, kernel `get_nasid`; the slave loop at 0x1fc04858 takes 8 bits (15:8) | **Established** that firmware writes it: the same routine takes the new number, rewrites the register twice and then writes the new value, each time keeping the other bits. The kernel only reads it. Reset value **inferred** 0 (see below) |
| Hub NI_STATUS_REV_ID bit 17 | 1 = fine region size, 0 = coarse | PROM, cleared by `set_coarse_mode` when the numbering needs it | PROM, kernel | See [decode-mapped-uncached-and-region.md](../decode-mapped-uncached-and-region.md) |
| Hub NI_SCRATCH_REG1 (`0x600108`) advertisement | 16 bits, 15:0, `ADVERT_NASID`; `0xffff` means none yet | PROM: the global master's distribution step, or a node for itself | PROM node waiting for its number | Before assignment the same 16 bits count objects found in discovery. Layout in [../../software/firmware/ip27/cross-node-boot-checks.md](../../software/firmware/ip27/cross-node-boot-checks.md) |
| PROM configuration table (`pcfg_t`) hub entry | signed 16 bits at entry offset 2 | PROM discovery (default `0xffff`), `nasid_assign` (global master only), then copied to the other masters | PROM routing, partitioning, KLCONFIG build | Memory-resident table at physical `0x1b00000` of the node whose number is used to form the address |
| KLCONFIG common header (`klinfo_t`) | signed 16 bits at byte 34 of every component | PROM KLCONFIG build | kernel, tools | `-1` (`0xffff`) is the invalid value |
| KLCONFIG hub component, port record | signed 16 bits at byte `0x3c` | PROM, `setup_hub_port` | kernel | Node number of the board across the link, not this node's own number |

## Where the PROM reads its own node number

Every PROM routine that needs it calls `get_nasid`, which reads bits 16:8 of the local NI_STATUS_REV_ID through the local
Hub alias (**established**; the 6.156 routines at 0x1fc02560 and 0x1fc04858 do the same read with different widths). It
does not read KLCONFIG or the PROM configuration table. The table is addressed with the number, not the other way round:
the PROM builds `PCFG(get_nasid())`, and builds the address again after the number changes (source only: the 6.5.7 code
prints a note when the address moved; the 6.156 image has no such string). So a node whose NI_STATUS node field has never been written computes every per-node address with
node 0, which is what the kernel hand-off sees on a one-node machine.

## What number a node gets

`nasid_assign` is called only on the global master, after discovery and after the global-master election (**established**,
6.5.7 source, matches 6.156 at 0x1fc4dfe4, 0x1fc4e694, 0x1fc4e808, 0x1fc4e848 and 0x1fc4e864). It looks at the master's own hub entry first.

1. **Link down, or only one hub found.** Discovery returns early with a count of one and the hub's port index left at its
   default of `-1` (`PCFG_INDEX_INVALID`). The branch stores node 0 into the hub entry (6.156: `sh $0,34($4)` at
   0x1fc4e808, entry offset 34 = table offset 0x20 + 2). So **a real single-node Origin 200 carries node number 0**, and
   the node-numbering step does run on it: the global master stamps 0, publishes 0 in its own advertisement word,
   and the Change-Node-ID code writes 0 again with the same delays as any other node. The port index is `-1`, not a peer.
2. **Hub on the other end of the link (two nodes back to back, no router).** If the master's hub already has a valid number
   the peer gets its complement (0 becomes 1, 1 becomes 0). Else if the peer already has a valid number the master gets the
   complement of that. Else the master gets 0 and the peer 1 (6.156: the gate that tests "peer number still invalid" is at
   0x1fc4e848 and the constant 1 is stored into the peer's entry at 0x1fc4e868). Both gates test numbers already in the table
   (default `-1`, or what an earlier step wrote); neither tests an advertisement bit, the identity-validation result or any
   byte of the one-wire record. The value comes from the constants and the complement rule only.
3. **Router in the path.** Numbers follow from the router's meta-id arithmetic; not read here.

The global master gets node 0, which is not necessarily the node in the lowest slot: the master is the election winner
(priority order in [../../software/firmware/ip27/cross-node-boot-checks.md](../../software/firmware/ip27/cross-node-boot-checks.md)).

After the assignment the master adds the `NASIDOffset` environment value to every number and sets coarse mode if any number
exceeds 63 (source only for the threshold). A node that does not hold the master role learns its number from the
advertisement word, and only then does `net_node_set` write it into the Hub.

### Is the node field firmware-writable?

Yes. **Established**: `net_node_set` is a read-modify-write of the field, the global master vector-writes it for headless
hubs, `set_coarse_mode` writes the same register's bit 17 on every hub, and the partition code writes it for hubs in
another partition. The kernel has no writer. Nothing held says whether the silicon makes any bit of the register read-only
(the chip-id and revision bits in 7:0 plainly are); the PROM's source comments say changing the number under traffic is
unsafe because outstanding processor-interface and memory transactions lose their acknowledgements, while network-interface
(NI), uncached-alias, boot-time and I/O-alias transactions are safe, which is why the PROM runs the write from the
uncached alias with the other processors held in a delay. **Reset value: unknown.** The PROM's network
initialisation writes the field to 0 on every pass ([../../software/firmware/ip27/prom-soft-reset-and-node-number.md](../../software/firmware/ip27/prom-soft-reset-and-node-number.md)), and
a source comment says the field "may be non-zero on reset", so the PROM never relies on the power-on value; by the time it
addresses its own table the field is 0. No read of the field before that write is held. A read-only access on a node board
straight after reset would settle it (needs the owner's agreement first).

### What each node's field holds at the launch wait

Everything that changes the numbers comes before the slave loop, so by the time a node's second processor waits for launch,
its NI_STATUS_REV_ID node field holds its assigned number: 0 on the global master, 1 on the peer of a back-to-back pair
(**established** from the order of the main routine; see the table of steps in
[../../software/firmware/ip27/prom-node-numbering.md](../../software/firmware/ip27/prom-node-numbering.md)). A node that never got that far, for example one still in the
pre-assignment barrier, still reads 0 and would look for its launch block in node 0's memory image, the same address it
used for the PROM table.

A node-number field that reads `0xc0` is a value the nine-bit field can hold, as can the 16-bit KLCONFIG and advertisement
fields; no PROM path produces it on a one-node machine (the only constants are 0 and 1, plus `NASIDOffset`).

## Short answers to questions about node-id inputs, PROM globals and table addresses

- **What does the node-id assignment read?** Only the tables the PROM has already filled: the hub entries of its own configuration table (default `0xffff`,
  or a number an earlier step stored), whether discovery found one hub or two, and (with a router) the router meta-id arithmetic. It reads no widget id, no
  crosstalk or Bridge register and does not use the NUMAlink status beyond what discovery already recorded by probing neighbours. The neighbour probe is the
  discovery's vector reads of the peer's scratch registers ([../../software/firmware/ip27/cross-node-boot-checks.md](../../software/firmware/ip27/cross-node-boot-checks.md)). Established (see "What number a node gets").
- **What do the words at gp-26536 and gp+8504 hold?** They are not PROM 6.156 globals: no PROM routine in the unpacked 6.156 image uses either offset. Both
  belong to the kernel's own global-pointer area, where the node-id routine derives the number as bits 16:8 of `NI_STATUS_REV_ID` read through the Hub alias; these
  words are indirections used to reach code or the Hub, not a stored node number. A value of `0xc0` in the node field has no source in the PROM (above), so a
  model that shows it is returning the wrong word for the Hub alias read (for example a Bridge identification word such as `0xc002`, whose bits 16:8 are
  `0xc0`; see [the Hub I/O page](../../devices/hub/io-interface.md#ialias-widget-1-and-what-answers-it)). Inferred from the code and the arithmetic; not observed on hardware.
- **How is the PROM's per-node runtime data filled at handoff?** The node number is always computed by reading `NI_STATUS_REV_ID`; per-node addresses are
  built from it (`PCFG(n)` and the KLCONFIG addresses), not read back from KLCONFIG or the group data area. Input that would store `0xc0` for a single node: none
  in the PROM (see above). Established.
- **What sets the PROM global at gp-29696 to a widget-2 pointer?** It is a constant, not a discovered device: gp-29696 holds the address the PROM's Hub
  error-status workaround reads, the Hub alias base plus `0x1400208` (`IIO_IIBUSERR`, whose read is documented to cause a bus error), `0x9200000002400208` in the
  PROM's 64-bit form; the "widget 2" is only how that offset reads under the 16 MB widget split, and no widget 2 exists on an Origin 200. gp-29712 holds the
  PI error-status register (`0x9200000001000458`, B read-and-clear) that the routine clears before the load and checks afterwards. The routine is at `0x1fc56548`
  in 6.156 (loads the pointer at `0x1fc565e8`) and returns 1 after catching the fault. Established (6.5.7 source for the constants; the 6.156 routine read). The
  fault is meant: [the Hub I/O page](../../devices/hub/io-interface.md#a-load-to-an-absent-widget).
- **Where is node 1's table, and is its base `0xffffffff01b00000`?** No. The configuration table of node *n* is at the cached-coherent base `0xa800000000000000`,
  or-ed with the physical offset `0x01b00000` and the node number shifted left 32: node 1's table is at `0xa800000101b00000` (6.156: `0x1fc496b8` to `0x1fc496cc`
  build exactly that). No `0x80000000` or K0-sign-extended form is used for another node's table, because or-ing node bits into a sign-extended address would
  lose them. Kernel code reaches the KLCONFIG through the uncached base, `0x9600000000000000 | (nasid << 32) | offset`. Established.

## PROM configuration table layout

(**Established**, 6.5.7 header; 6.156 offsets 0x30 and 0x22 relative to an entry and 0x20 for the header are consistent
with the loads at 0x1fc4e808 and 0x1fc4dfe4 above.)

Header, 0x20 bytes: magic, allocation, entry count, a three-entry count by type, global-master index, partition-master
index. Each entry is 512 bytes (the type is padded to the union size); entry `n` starts at `0x20 + 0x200 * n`.

Hub entry:

| Entry offset | Field |
|---|---|
| 0 | type (1 = hub) |
| 1 | version |
| 2 | node number, signed 16 bits; default `0xffff` (`PCFG_METAID_INVALID`) |
| 4 | flags, 32 bits (below) |
| 8 | partition, 9 PROM version, 10 PROM revision, 11 slot, 12 module |
| 16 | port: index, signed 16 bits (`-1` if no connection); 18 port number; 19 port flags; 24 port error, 64 bits |
| 32 | hub NIC (the hub's identifier number) |

A router entry has its meta-id at offset 2 and an array of seven ports. Flags: bits 0..3 CPU n present; 16 headless; 17 I2C;
18 XBOW; 19 BRIDGE; 20 BASEIO; 21 GMASTER; 22 POWERON; 23 LOCALPOD; 24 GLOBALPOD; 25 and 26 port status; 27 PREMDIR; 28
REMOTE_SPACE (hub is in the reset space of this partition, "already programmed"); 29 PARTPROM; 30 EXCP; 31 MEMLESS.
Slot, module and the flags in the table come from the hub's own advertisement word (`set_hub_data`), not from the one-wire
record. The one-wire read of `0x2000a8` seen in traces during discovery is the memory-controller MLAN control register the PROM uses to read the
hub's NIC and the board record; it supplies identity, not the node number. A hub already in another partition's reset space
takes its node number from its own NI_STATUS_REV_ID.

In the master's table the node fields are valid as soon as `nasid_assign` finishes, long before the other nodes sync. A
non-master local master has `0xffff` in every node field until the Change-Node-ID step is over; then `pttn_pcfg_nasid_update`
copies the numbers from the global master's table (found at `PCFG(master_node)`, matched by hub NIC; a headless hub's own
NI_STATUS_REV_ID is read by vector). So when node 1 syncs and copies, node 0's record is already stamped; node 1 does not
copy the sentinel (**established**, source; 6.156 not traced for this copy).

### Entry addresses, and who writes each entry's node number

The table sits at physical `0x1b00000` of each node's own memory (`PCFG(nasid)` forms the address from the node's number), so
every node that runs the PROM builds and keeps its own copy; one node writing its copy does not change another's. The header
takes the first `0x20` bytes, so entry `n` begins at `0x1b00020 + 0x200 * n` and its node-number halfword is at
`0x1b00022 + 0x200 * n` (**established**, 6.5.7 header). Counting records from `0x1b00000` is off by `0x20`:

| Address | What it is |
|---|---|
| `0x1b00020` / `0x1b00022` | entry 0, the node's own hub (type, version / node number) |
| `0x1b00220` / `0x1b00222` | entry 1, the first object discovery found (a hub or a router; a revision 3 hub reads type and version as `0x0103`) |
| `0x1b00420` / `0x1b00422` | entry 2 |

So a peer entry at "rec0 + 0x20" is entry 0, the node itself, and the first peer is at `0x1b00220`. Header offset 24 holds the
index of the global master, which is how code finds the global master's entry.

Every store to a hub entry's node number in the 6.5.7 PROM source (**established** for that source only). Version gap: the shipped
Origin 200/2000 PROM is 6.156 (November 2003), a later build than the 6.5.7 source; its store sites for this halfword have not been
traced, so for 6.156 this table is a **software expectation**, and tracing the halfword stores at entry offset `0x22` in `ip27prom.img` would settle it. Entries start at `0xffff` when the hub is added to the table (`add_hub`).

| Writer | Runs on | Stores |
|---|---|---|
| `discover_hub`, for a hub that is not in the booting partition's reset space (its advertisement says it is already booted) | the node discovering | that hub's NI_STATUS_REV_ID node field |
| `nasid_assign` (back-to-back pair and router cases) | global master only | 0, or the complement of the peer, or meta-id plus hub number |
| the NASIDOffset step | global master only | adds the environment offset to every hub entry; over 63 selects coarse mode |
| `touch_pcfg_nasids` | global master only | entry 0 from its own register, the others from each hub's NI_STATUS_REV_ID by vector read |
| `pttn_pcfg_nasid_update`, after Change-Node-ID | every local master that is not the global master | every hub entry, itself included: copied from the global master's table by matching hub NIC, or read from the hub's NI_STATUS_REV_ID by vector for a headless hub |
| the simple-assignment build option | global master | 0, 1, 2 ... in table order; compiled out in the shipped build |

Consequences, all from that source order. A node that is not the global master has `0xffff` in its own entry 0 (`+0x22`) and in
every peer entry (`+0x222` and later) until it runs `pttn_pcfg_nasid_update`; the global master's table is stamped by
`nasid_assign` before anyone else syncs, and node 0's table being filled does not touch node 1's copy. The update finds the
global master's number by reading that hub's NI_STATUS_REV_ID through the network, not by reading its own entry, because its own
copy is still `0xffff`; if that read fails the PROM prints "Can't find global master nasid" and the table stays at `0xffff`.
`read_midplane_mfgnic` is the PROM code that does read it from its own table: it takes the global master's entry's node number,
forms `PCFG(that number)` and reads the entry count. It runs in program order after the update, with barriers between, on each
local master, so the field is always written first on real hardware unless that vector read failed. A processor that walks the
table earlier than the update, or whose update was skipped, loads `0xffff`, sign-extends it into the high bits of the table
pointer and takes an address error (the instruction pattern of the 6.156 faulting walk matches this routine; inferred).
Whether a particular model run reads `0xffff` at a given moment is a model measurement, not a hardware fact.

## KLCONFIG hub component

`klinfo_t`, common to every component (56 bytes): byte 0 struct type, 1 version, 2 flags, 3 revision, 4 diagnostic value
(16 bits), 6 diagnostic parameter, 8 inventory, 16 NIC (64 bits), 24 physical id, 28 virtual id (32 bits), 32 widget id, 34
node number (signed 16 bits), 36..37 pad, 40 pointer to the ARCS component, 48 error info (32 bits), 52 and 54 pad.

The hub component (`klhub_t`) follows: 56 hub flags (32 bits), then the **port record `klport_t`** at **0x3c**: `0x3c`
node number of the board across the link (signed 16 bits, `-1` / `INVALID_NASID` if nothing), `0x3e` port flags (one byte;
the fence bit is `SN0_PORT_FENCE`), `0x3f` pad, `0x40` offset of that board's KLCONFIG record (32 bits). Then box NIC,
manufacturing NIC and speed. Assignment: the PROM's `setup_hub_port` fills the node number from the connected board's own
record and the fence bit from the discovery port flags.

So "the hub port descriptor that starts at 0x3c" is this KLCONFIG record, and it has no `index` field. The `index` that
`nasid_assign` reads is a different structure: the **PROM configuration table's** hub port, at entry offset 16 (absolute
`0x30` for entry 0, `lh 48($4)` in the 6.156 code). Its neighbours are the port number (offset 18), flags (19) and the 64-bit
error word (24). It is built by discovery and is not read back from KLCONFIG. Both layouts are **established** from the
header definitions; the 6.156 table offsets by the loads cited above.

## The flip routine

The routine the traces call the flip routine is `net_node_set` (6.156 at about 0x1fc4d37c, epilogue restores at 0x1fc4d39c
through 0x1fc4d3b4). Every processor runs it from the uncached node-bits-zero mapping (UALIAS), where a read of the
routine's stack lands in the reader's own node's RAM copy. Both nodes run the same code at the same depth, so the values a
node-0 processor restores equal what a node-1 processor would read from its own copy: the stacks are separate per node and
identical by construction (**established** for the mapping, **inferred** for equality, which needs no hardware help).

## Unknown

- Power-on value of the NI_STATUS_REV_ID node field on silicon (the PROM zeroes it early in every pass); would be settled by a read-only access before the PROM runs.
- Whether any bit of NI_STATUS_REV_ID above bit 7 is read-only in the silicon (the PROM writes only 16:8, 17).
