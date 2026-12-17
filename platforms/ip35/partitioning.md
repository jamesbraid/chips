# Origin 3000 partitioning: how the PROM and IRIX define, check and fence a partition

Partitioning splits one Origin 3000-family system into several hosts, each running its own PROM and IRIX image, joined by NUMAlink. This page records where the partition definition lives, what the IP35 PROM's partition step reads and decides, what an IRIX kernel in a partition reads and writes, and what a partition needs to boot on its own. It is not a register contract: each register named here belongs to its chip page (Bedrock local block, processor interface, I/O interface, memory directory and the router pages). Grades are established (E), inferred (I) or unknown (U) as in the repository rules. A row marked observed on the model records what the stock PROM or kernel code did when run, not what hardware does.

## Sources

- SGI, *Partitioning Guide for Systems That Contain Cx-bricks*,
  `007-4426-001`, printed pp. 8 to 15 (PDF offset 16). Commands that create
  partitions, where IDs are stored, when fences are made.
- SGI, *Origin 3000 Series Technical Configuration Owner's Guide*,
  `007-4311-002`, printed pp. 61 to 67 (PDF offset 12). Partitioning rules,
  the valid-configuration table, the 16-bit partition-ID definition.
- Stock IP35 PROM, `ip35prom.payload.bin`, `SGI Version 6.210 built 02:33:51 PM
  Aug 26, 2004`, SHA-256
  `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`,
  disassembled flat at its mapped base, with string references resolved by
  constant propagation and through the PROM's own address table. Read in the
  first pass: the partition check, the routine that collects peers' partition
  IDs, the per-hub and headless-hub entry builders' partition-ID paths, the
  duplicate-ID test, the partition setup sequence on the boot master, the
  illegal-configuration path and the discovery-table printer. Read in the
  2026-11-01 pass: the reset entry's scratch writes, hub and router discovery
  and the routine that turns a hub's scratch 1 into flag bits, the
  master-selection routine, the router vote and its list helpers, the hub and
  router boundary passes, the fence routine's hub branch, the conflict
  rewrite, the processor-index test before the check, the KLCONFIG update
  for hubs, and a whole-listing search for stores to the firewall registers.
- The BASEIO image the PROM carries as a gzip member at payload offset
  `0x8bbb0`, decompressed with the standard library, SHA-256
  `f903b3ce33b86c286f168ba43395f36a0073c24b1d4e703adce240f683b8c2d7`
  (the same bytes as the retained `io7prom.bin`), disassembled flat at its
  load address. Read: the global-data-area initialisation and the routine it
  takes the partition ID from.
- The IRIX 6.5.30 IP35 boot-set objects that implement partitioning and
  cross-partition messaging, disassembled with relocations. Read in the first
  pass: the routine that obtains the partition ID, the node initialisation
  that fills kldir slots 8 and 9, the remote-partition probe, and the message
  strings of both objects. Read in the 2026-11-01 pass: the partitioning
  object's initialisation, its per-node firewall initialisation, its page
  permit, page withdraw, page poison and partition error routines; and in the
  shared kernel object, the directory-entry read and state-write helpers, the
  poisoned-state test, the fine-directory test, the BTE poison helper and the
  memory-accessibility tests. Every literal-pool address in every IP35 boot
  object was searched for the firewall registers.
- Linux history `v2.5.0` (`381ab1f538162eb985c9244aa7d56e54315881ab`)
  `include/asm-ia64/sn/sn1/hubmd.h`, `hubmd_next.h`, `hubpi.h`, `hubni.h`,
  `addrs.h` and `router.h`, for register names and offsets only.
- 2026-11-02 L2 pass: the L2's partition service, partition manager and library, read from L2 1.44.0.
- 2026-11-02 pass: the PROM's fetch request builder and reply reader (entries
  `0x1fc53688`, `0x1fc53798`, `0x1fc53968`, `0x1fc5358c`, `0x1fc53ae0`,
  `0x1fc57398`, `0x1fc5e878`, `0x1fc1adec`), the reply-check helper at
  `0x1fc63b24`, the send-retry helper at `0x1fc63d38`, the handle release at
  `0x1fc63e18`, the handler table registration at `0x1fc40384`, and the
  reader's message strings, read from the same payload as above.
- A real Origin 300 verbose PROM transcript (PROM 6.210, one node, retained in
  the capture catalogue) for the one-node discovery line
  `MODULE=001c01 PARTITION=0 SPACE=RESET`.

## How a partition is defined and stored

| Fact | Grade | Source |
|---|---|---|
| Four interfaces set partitions: the L2 `part` command (`r 1 s 7 brick part 1`), IRIX `mkpart`, the command monitor's `setpart`, and `partmgr`, which stores named partition "modes" with PROM environment variables. | established | `007-4426-001` pp. 8, 9, 13, 14 |
| Partition IDs are stored in the L1 controllers; `mkpart` uses a daemon (`mkpd`) to write IDs on remote partitions' L1s; affected partitions are then rebooted. | established | `007-4426-001` p. 12 |
| `partmgr` requires partitioning administration enabled in every L1 with the L1 command `partdb enable`, current L1 and L2 firmware, the `mkpd` daemon running in every partition, and the PROM variable `AutoPROMVars` set to 1. | established | `007-4426-001` p. 14 |
| The PROM's `0x000b` request, a two-bit L1 non-volatile field whose nonzero value makes the PROM fetch a record from the L2 and then set the partition with `0x1006`, is the PROM side of the `partdb`/`partmgr` path. | inferred: the guide ties `partmgr` to an L1 enable and PROM variables; the PROM's only L2-record path depends on this field | settle with an L1 1.44.0 trace of `partdb enable` followed by `0x000b`, or the L1 image's handler for that command |
| The partition record's layout and what the PROM does with it beyond `0x1006`. | partly established: the PROM's reader and the `0x1006` conditions are read (see the partition-record fetch section). The L2's side is read: a task-10 code-1 request (brick in) is answered by one 36-byte segment whose second descriptor is the partition number (0 for an unlisted brick or an unpartitioned mode, never -1), which fits the reader's byte `0x23` and word-at-`0x40` checks; that the PROM sends code 1 is inferred for hardware, observed on the model only | L2 page, reply to code 1; the code halfword of the PROM's request, or a capture of the bulk exchange, would settle it |
| The L2 keeps partitions as a database from a brick (or a whole rack) to a number 1 to 63, with a 4-bit type index, 6-bit rack and 6-bit slot in the brick identifier, and no topology input (from the sysco L2 firmware reading). Whether the L2 or the PROM enforces contiguity or the "specific bricks in each partition" rule above 18 Cx-bricks is unknown (the L2 binary was not searched for a topology test; sysco commit `4b2f695fe9159c0a6aa7b251a1235c8a88aa9a63`). | software expectation for the record format; unknown for the checks |
| Partition ID width: L1 and partitioning guide say 1 to 63; the configuration guide calls it "a 16-bit quantity"; the PROM keeps it in one byte; the kernel reads one byte. | established (the manual statements and the 1 to 63 range); software expectation (the PROM and kernel byte widths) | `007-4426-001` p. 4; `007-4311-002` p. 62; PROM and kernel reads below |
| After discovery a reset fence is created toward a hub or router across a link whose partition ID differs; a partition's discovery and fence generation run while other partitions keep running. | established | `007-4426-001` p. 12 |
| Rules: the smallest partition is one C-brick; each partition needs its own system disk and console; an I/O brick belongs to its C-brick's partition and cannot be shared; partitions must be contiguous (no intra-partition route through another partition) and fully interconnected (a direct route between any two partitions without a third); metarouters joined only to metarouters must not be divided; above 64 C-bricks the minimum is four C-bricks. | established | `007-4311-002` pp. 62 to 63 |
| Above 128 processors (`007-4311-002` pp. 62 to 66, chapter 6): above 64 C-bricks (256 processors) the system runs in coarse mode with at least four C-bricks (16 processors) per partition (the Reference Guide, printed p. 30, adds "all C-bricks connected to a single R-brick" and says each partition's system disk and console are "both located in the I-brick"; `007-4311-002` p. 62 says only "system disk and console connection"). Table 6-1 standard splits: 32 C-bricks (128 processors) 1x32, 2x16, 4x8, 8x4; 64 (256) 1x64, 2x32, 4x16, 8x8, 16x4, 32x2; 128 (512) 1x128, 2x64, 4x32, 8x16, 16x8, 32x4, with mixed splits up to 64+32+16+8+4+4 at 512 (the page lists 64, 32, 16, 8 and two of 4). "Shaded partitions are special order only" but the shading is not in the text layer, so which rows are special order is read from the page image by the reader and is not verified here. The most is 32 partitions of 4 C-bricks at 512 processors; no per-partition I-brick count is given beyond the base rule. Contrast: the Origin 3900 allows up to 8 partitions at 512 processors (`007-4653-001` printed p. 47). | established for the printed rows; shading unverified |
| A two-C-brick system may run as two partitions of one C-brick each. | established | `007-4311-002` Table 6-1, p. 63 |

## What the PROM does

### Scratch words a hub publishes, and the reset space

Every PROM fact in this subsection is established from the PROM listing
unless marked.

| Fact | Grade |
|---|---|
| At reset entry the PROM writes local block scratch 0 (`0x608000`) to all ones and scratch 1 (`0x608008`) to zero (`0x1fc007d4`, `0x1fc007ec`). The one branch ahead of the writes rejoins before them, so it does not skip them; see [what a partition's reset reaches](#what-a-partitions-reset-reaches). | established (writes and the branch); that every reset of a node takes this path is inferred, other entry points of the vector region were not traced |
| Each CPU-bearing hub's PROM sends `0x0009` to its own L1 and keeps the answer as its partition ID. A negative answer branches to an error path; a non-negative answer is stored. It then writes that ID into bits 55:48 of its own scratch 0 with a read-modify-write that keeps the other 56 bits (mask `0xff00ffffffffffff`). The low bits of the same register carry the node's NIC value. | established (write and mask); the NIC content of the low bits is established by the local block page |
| The PROM also saves the ID as a decimal string in a PROM variable that holds the partition ID. | established (the string is formatted and passed to a variable-store routine); that the variable persists is inferred, the store routine was not read |
| After discovery, after selecting the global master and immediately before the `0x000b` request that precedes reading `0x0009`, every CPU-bearing hub's PROM ORs `0x4000000fff` into its own scratch 1: bit 38 and bits 11:0. On a path not traced it also ORs bit 41. | established (write and constant); that every CPU-bearing hub runs this code is inferred from the discovery wait below, which waits for every such hub |
| Earlier, at the end of its own discovery, each CPU-bearing hub ORs bit 17 and its discovery object count (bits 11:0) into its scratch 1. The "Waiting for peers to complete discovery" loop then reads each other hub's scratch 1 by vector read until bit 17 is set and bits 11:0 equal its own count; it skips headless hubs and hubs outside the reset space. | established |
| Later in the same boot path the PROM ORs bit 38 into the scratch 1 of every headless hub that is inside the reset space, by a vector read and write. | established (write); the condition that enters this block was not traced |
| Discovery reads every hub's scratch 0 and scratch 1, by vector read for a remote hub and directly for the local one. A scratch 0 of all ones takes a separate branch (not traced). The NIC is scratch 0 bits 47:0, and the hub's table entry takes its **partition ID from scratch 0 bits 55:48 at that moment**. | established |
| Scratch 1 sets the hub's flag word: scratch 1 bit 38 sets flag bit 28, the **outside-the-reset-space** mark the table printer shows as `SPACE=NON-RESET`. Other mappings from the same routine: bit 12 sets flag bit 20 (the master selection treats it as "has a base I/O"); bit 16 sets flag bit 21 (a master named by the `GlobalMaster` PROM variable); bits 14, 15, 18, 36 and 39 set flag bits 23, 24, 22, 27 and 29; bit 40, when a PROM boot-flag bit is clear, sets flag bits 30 and 16 (bit 16 is the headless mark). The same scratch 1 word also supplies the module number (bits 63:43) and the PROM major (26:19) and minor (34:27) versions. | established (the mapping); the meaning of bits other than 28, 16, 20 and 21 is not used here |
| So a hub is outside the reset space when its scratch 1 bit 38 was already set when this boot discovered it: its PROM, or a master on its behalf, had passed discovery since that hub's last reset. A hub reset with the booting partition has scratch 1 cleared at reset entry and is inside. | inferred from the writes and the reset-entry clear; it rests on scratch 1 surviving every reset except the node's own |
| A hub outside the reset space therefore keeps the partition ID its own PROM published, read from its scratch 0 at discovery. The later collection passes, which re-read scratch 0 bits 55:48 for hubs inside the reset space, skip it because its ID is already current. | established (discovery read, the skip); the reason is inferred |
| On a cold power-on of the whole system, each hub's PROM sets bit 38 only after its own discovery has waited for every other CPU-bearing hub's bit 17, so no CPU-bearing hub reads another's bit 38 during a single discovery pass, and all are inside the reset space. A rerun of discovery after a peer has set bit 38 would mark that peer outside. | inferred; the rerun conditions were not traced |
| Routers have the same mark. Discovery reads router scratch 0 (`0x100`); bit 63 sets bit 2 of the router's flag half-word, which the printer shows as `SPACE=NON-RESET`. Router scratch 0 bits 47:0 hold the router's NIC, cached there by the PROM. The PROM sets bit 63, with the router's 7-bit metarouter identifier in bits 62:56, in the routine that prints `Set up Router: index %d, nic 0x%lx, meta %d, floc %d`. That routine has two callers: the block only the global master runs, and a function reached only through a table of handler pointers, which was not traced. So on the boot path read, one master sets up a router that two partitions share. Discovery copies the identifier into the table (and sets a flag bit) only when bit 63 is set. | established (the caller in the global-master block, the bit 63 write and the discovery copy); the second caller's role is unknown |

### The headless pass

| Fact | Grade |
|---|---|
| The boot master learns other hubs' partition IDs by a router vector read of each hub's local block scratch 0 at `0x608000`, keeping bits 55:48 and dropping bits 63:56 and 47:0. It does this twice: first for CPU-bearing hubs, after publishing its own ID; then, just before the partition check, for headless hubs, after it has written their IDs (next row). Both passes skip the master's own entry and hubs outside the reset space. A failed route lookup or vector read leaves that hub's ID unchanged. | established |
| A headless (CPU-less) hub cannot publish. The master asks that hub's L1 with `0x0009`, either through the general address or through the brick's concrete rack/bay address, and on failure takes the ID its router neighbours vote for, printing `Voted for pttnid for headless HUB. pttn = %d`. It then writes the ID into the headless hub's scratch 0 bits 55:48 through the remote hub window and saves the ID in that node's PROM variable. | established (requests, message, remote write); the headless vote itself was not traced |
| The discovery printer shows each hub as `NASID=%d Mod=%d Flg=0x%x PROM=%d.%d Route=...` followed by `MODULE=%M PARTITION=%d SPACE=%s`, where `SPACE` is `NON-RESET` when flag bit 28 is set and `RESET` otherwise. Bit 16 marks a headless hub; the headless pass selects hubs with bit 16 set and bit 28 clear. | established; the one-node Origin 300 transcript prints `PARTITION=0 SPACE=RESET` |

### Initialising CPU-less nodes (software expectation, PROM 6.210)

The PROM has two CPU-less cases with separate paths: a whole hub with no processors (a "headless hub" or "CPUless node"), and one processor interface of a hub with none behind it while the other has processors (the populated side prints "Other subnode headless. Initializing...." and initialises the empty side, string at `0x71029`).

- Marking. After route distribution and before node-number distribution the master reads each headless hub's scratch 1 (`0x608008`) over a vector route and writes it back with bit 38 set. A failed read prints "*** Headless HUB inaccessible" and the loop goes on to the next hub. A hub with processors sets the same bit itself (see the scratch 1 rows above), so the master does it on behalf of a hub that runs no code. Inferred; what bit 38 means to anything else is unknown.
- After memory and directory setup the master prints "Intializing any CPUless nodes" (the spelling is the PROM's; a "(compat. mode)" variant is chosen from per-node version bytes in the discovery result, inferred to be PROM versions; strings at `0x1fc5bc28` and `0x1fc5bd6c`) and calls one routine (`0x1fc578ec`). It loops over the headless, usable hubs, taking each once through an atomic claim, and prints "Initializing headless node at nasid %d" (site `0x1fc579d0`, re-read) for each. A second flag, inferred to mean unusable, makes every headless loop skip a hub (the barrier's wait sets it for a hub it drops).
- For an ordinary node the routine reads the remote node's EEPROM ("Could not read remote EEPROM for nasid %d." on failure), builds that node's KLCONFIG ("Cannot not init klconfig for node %d" on failure, the spelling is the PROM's), applies the per-slot processor-disable, memory-disable and partition settings of the PROM environment, and falls back to the partition vote ("Voted for pttnid for headless HUB") when no partition is set. "Headless node at NASID %d module %M" prints only under a verbosity flag. A separate branch handles PE-bricks (I/O expansion behind a node).
- The routine reaches the node's registers through that node's own window in the physical map (the node number shifted left by 33 bits, the form used for any remote node), not by vector packets. It claims the node with an atomic flag, writes zero and then a small value to one of the node's local registers, reads its EEPROM (transport not decoded), builds the KLCONFIG and applies the environment settings.
- The shipped kernel treats a node as CPU-less when it has no compact CPU number (read in the 6.5.30 IP35 kernel). A zero-processor node therefore needs more than answers from its local block: its local-block, memory and I/O-interface registers must answer remote accesses that arrive through the router, and its network interface must accept the table writes. The individual registers were not itemised.
- Inferred: a memory-only node's KLCONFIG, partition and environment settings are written by a node with processors over the network and the node runs no code of its own.

Unknown: how the PROM sizes and tests a headless node's memory and whether the master sets up that node's memory and directory over the network (would be settled by reading the routines the initialiser calls, or by a trace of the stock PROM against a zero-processor node); what KLCONFIG such a node ends up with (a node board with zero processor components, or no node board); whether IRIX 6.5.30 accepts it as memory-only (a kernel boot on that trace, or a real `hinv`).

### II scratch 0 bits the partition path uses

| Fact | Grade |
|---|---|
| Bit 4+*i* belongs to the node's processor *i* (*i* is the processor index from the processor-interface register at hub offset `0x20`). At boot entry each processor stores a progress value in a per-slot word and waits a bounded time for its slot partner's word to show the same value. If the partner appears, the processor with index bit 0 clear sets its own bit and the next one (both bits of the pair) and the other sets none; if the wait times out, each sets only its own bit. A path that permanently disables a processor clears its bit. The I/O interface page records the same pair result from a live trace. | established (the three writes and the index-parity split); that the compared word is the partner's progress word is inferred |
| The test the earlier draft called "a count *N*": the PROM reads its own processor index *i* from hub offset `0x20` and passes when no bit from 4 to 4+*i*-1 is set. It passes on processor 0 always, and on processor *i* only when no lower-numbered processor of the node has its bit set: it selects the node's lowest-numbered live processor. | established (the test); "lead processor" is inferred from the writers |
| Bit 0 marks the global master. The master-selection routine sets it when it selects its own hub (table entry 0) as global master, including the one-node case. | established |
| **Bit 9 marks the partition master.** The same routine, asked for a partition master, sets bit 9 when it selects its own hub, including the one-node case that prints `No other nodes present; becoming partition master`. | established |
| The partition master is chosen among hubs that are CPU-bearing, inside the reset space and carry the master's own partition ID. Hubs scoring higher on (flag bit 20) + 2 × (flag bit 21) win; among equals, the lower nonzero module number wins. A choice with flag bit 21 prints `*** Partition master %S selected by GlobalMaster variable`; a choice without flag bit 20 prints `*** Partition master %S does not have a baseio`. | established |

### The partition check

Printed as `Checking partitioning information .........` and ended by `DONE`.
It runs on the boot master's lead processor (the processor-index test above)
after discovery and the headless-hub pass, and only when every CPU-bearing
hub reports a PROM major version of 6 or later.

| Fact | Grade |
|---|---|
| The check visits every hub in the discovery table and returns one of three results: **no partition information** (every hub has ID 0 and none is outside the reset space), **valid** (any hub, headless or not, has a nonzero ID, or any hub is outside the reset space, and no conflict), or **conflict**. | established |
| For each hub that is inside the reset space, not headless, and has an ID *P* greater than 0, it searches for any hub outside the reset space with the same ID byte. A match prints `*** HUB nasid %d has the same partitionid %d` and `Invalid partition %d. Running pttn has same pttn id.` and gives **conflict**. | established |
| A conflict can only arise when a partition boots while another runs, because a cold whole-system power-on puts every hub inside the reset space. | inferred from the test's condition and the reset-space rows above |
| Before the check, the PROM assigns every router a partition field by the vote below. | established |
| On **conflict** the master prints `*** WARNING: %S: Found partition info.` and `*** WARNING: Illegal partition config.`, then rewrites its table: each hub's ID becomes 0 if inside the reset space and `0xff` if outside; each router outside the reset space (router flag bit 2, the `NON-RESET` router mark) gets partition field `0xff` and every other router 0. On every router inside the reset space, a port facing a hub or router outside the reset space is cut from the table and marked to be fenced; every other port's fence mark is cleared. It then updates the processor's CP0 LLAddr register as `(old & ~0xf0) \| 0x0ead0030` and continues without the partitioned setup below, so `Partition master is` is not printed. | established (sequence and values). Correction 2026-11-01: the first draft said the `0xff` field and the cut ports followed the metarouter flag; the rewrite tests the router's `NON-RESET` bit. That the LLAddr value is a restart request is inferred only by analogy with the public reboot-request encoding of local block scratch 2 (magic `0x0ead0000`, command `0x30` restart) in the local block page; nothing read here reads LLAddr back |
| Otherwise it sets bit 25 of the PROM's boot flag word, which it keeps in floating-point register `$f0` (a different word from the per-hub flag word above), runs the boundary pass (below), selects the partition master (setting II scratch 0 bit 9 on that hub), prints `Partition master is %S` when the master's ID is nonzero, prints the `*** After partitioning ***` table dump, and continues to the fences and router configuration. | established |
| Bit 25 is set for **no partition information** as well as **valid**, so it marks "the check passed", not "the machine is partitioned". | established (both results reach the same set) |
| Fences are erected only when bit 25 is set, the processor-index test passes again, and II scratch 0 bit 9 is set: only the lead processor of the partition master erects fences. The metarouter setup and the "Update config" steps below require the same three conditions. | established |
| The NASID-assignment step lists `Nasids in partition:` and `Regions in partition:` and assigns numbers only among hubs whose ID equals the partition's. | inferred: the listing filters on the ID field; the assignment loop was not read in full |
| On a one-node machine the master prints `No other nodes present; becoming partition master` and `Erecting partition fences`, sends `0x0009` (answer 0) and `0x000b` (answer 0), and never sends `0x1006`. | established by the Origin 300 transcript as recorded in the L1 page's boot-step list (step 28) |

### The router partition vote

Before the partition check the PROM gives every router entry a partition
field (a signed byte) by a vote over its port neighbours. All rows are
established from the vote routine and its list helpers unless marked.

| Fact | Grade |
|---|---|
| Ordinary routers (router flag half-word bit 0 clear) are voted first, then routers with bit 0 set. When a PROM count of metarouter levels is zero, routers with bit 0 set and bit 1 clear are voted before those with bit 1 set; otherwise routers are voted level by level (flag half-word bits 14:12). Bits 1:0 come from router register `0x50` bits 21:20, inverted, at discovery. | established (order); reading bit 0 as "metarouter class" and the count as zero on a system without metarouters is inferred |
| Voters for an ordinary router are its neighbouring **hubs**, each contributing the hub's partition ID and NIC. Router neighbours vote only for a router with bit 0 set or within a metarouter hierarchy; those rules were read and are not restated, since no ordinary topology reaches them. | established |
| Voters are kept in a list sorted by (partition ID, NIC), and an identical pair is kept once. | established |
| No voters: the field is 0. | established |
| Otherwise the field is the lowest partition ID held by at least two distinct voters. If a second, different partition ID is also held by at least two voters, an ordinary router keeps the lowest one and a router with flag bit 0 set gets `0xff` (-1). If no partition ID has two voters, the field is the lowest partition ID among the voters. | established |
| So **a router shared by two partitions with one hub each takes the lower partition ID.** On the two-C-brick topology below, the R-brick's field is 1 in both partitions' tables, provided both IDs are published before the vote. | established (rule); the timing condition is inferred |

### Boundary marks, fences and hub link reset

The R-brick page owns the fence register sequence. This subsection settles
which router a partition fences and what it writes to its own hubs. All rows
are established unless marked.

| Fact | Grade |
|---|---|
| The boundary pass runs on every passed check, after bit 25 is set and before master selection. For each router whose field is not `0xff` it recomputes each port's fence mark: an unconnected port is marked; a port to a hub is cleared when the hub's ID equals the router's field and marked otherwise; a port to a router is cleared when that router's field equals this one, and otherwise marked unless that router's field is `0xff` and a helper reports ports of it facing this partition whose neighbours include at least two distinct entries; any other neighbour kind is cleared. | established, except that the helper's port selection ("facing this partition") is inferred, the helper was not read. This settles the R-brick page's untraced "further check" for every router with a real partition field, and its inference that the pass runs |
| For each hub the same pass recomputes a link mark from the hub's one NUMAlink port: an unconnected port, a hub neighbour with a different ID, or a router neighbour whose field differs (subject to the same `0xff` exception) sets the mark; otherwise it is clear. | established |
| The fence step uses the partition master's own ID *P*. It fences exactly the routers whose field equals *P*, whether or not the router is outside the reset space, with mask *F* built from the port marks. A router whose field is another partition's is not written at all. | established |
| For each hub with ID *P* inside the reset space, the fence step writes that hub's NI reset enable (`0x680010`, through the remote hub window for a remote hub): 1 when the hub's link mark is clear, 0 when it is set. | established. The NI page's statement that this write is 0 on one node agrees: an unconnected port sets the mark |
| On the two-C-brick topology below (A in partition 1 at R-brick port 2, B in partition 2 at port 3, ports 1 and 4 to 8 uncabled): partition 1 fences the R-brick with *F* = `0xfd`, so its protection configuration bits 7:0 and all eight reset masks end at `0x02`; partition 2 does not write the R-brick's fence registers; hub A's reset enable ends 1, hub B's 0. | inferred by applying the rules above; not observed on a model or a machine |

### Reset enable and a hub outside the reset space: PROM reading (2026-11-03)

Added from a second disassembly of the stock IP35 PROM 6.210 payload (SHA-256
`554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`), read for
the questions "which hubs keep their NI reset enable at 1 or 0" and "what does
discovery do with a CPU-bearing hub outside the reset space whose partition ID
is 0". Addresses are PROM listing addresses without the
`0xc000000000000000` prefix. Nothing here was run; the rows above stay as
written, and where a row below sharpens one it says so.

| Fact | Grade |
|---|---|
| The only PROM code that writes a hub's reset enable after node-number assignment is the fence step (routine at `0x1fc5ab38`, called at `0x1fc616b8`). It runs after the "Changing node ID" step (`0x1fc611c8`) and after the partition check, and only when the three tests of the fence-step row above pass: boot flag bit 25 (`0x1fc61684`), the processor-index test (`0x1fc61690`) and II scratch 0 bit 9 (`0x1fc616a4`). A one-node boot, an unpartitioned boot and a partitioned boot all reach it. | established |
| For each table entry that is a hub, the fence step requires flag bit 28 clear (`0x1fc5acb4` to `0x1fc5acc0`) and the entry's partition-ID byte equal to the master's (`0x1fc5acc8`). It does not test the headless mark, so a headless hub inside the reset space is written too. It then reads the entry's link mark (byte `+0x33`, bit 1, `0x1fc5acd4` to `0x1fc5ace8`) and stores **0 when the mark is set** (`0x1fc5acf0`) and **1 when it is clear** (`0x1fc5ad3c`), through the remote register form with the entry's node number. A hub that fails either test is not written at all. This replaces the network interface page's earlier reading of the `0x1fc5acf0` store as an unconditional clear: that store is one arm of the two. | established |
| The link mark of a hub comes from one routine (`0x1fc52be0`): neighbour index -1 (no neighbour recorded) sets it; a hub neighbour clears it when the two partition-ID bytes are equal and otherwise sets it; a router neighbour clears it when the router's partition field (entry byte `+0xc1`) equals the hub's ID. A router whose field differs sets the mark, except when its field is `0xff` and the helper at `0x1fc52b58` reports the shared-router case. Any other neighbour kind clears it. | established |
| (a) **Unpartitioned, two hubs, both inside the reset space, link up at discovery.** Both IDs are 0, the neighbour's ID or router field is 0, both marks are clear, and the master writes 1 to both hubs' reset enable, its own included. Both hubs end the boot at 1. A hub whose link was down at discovery has neighbour index -1 and gets 0; that is the one-node trace's 0. | rule established; end state inferred by applying the rule (not run) |
| (b) **Two partitions, one hub each, behind one router.** Each partition's master writes only hubs of its own ID, so partition 1 writes hub A and partition 2 writes hub B. The router's field is the lower ID (router vote rows above), so A's mark is clear (field 1 equals A's ID) and A ends at 1, while B's mark is set (field 1 differs from B's ID 2) and B ends at 0. This is the same answer the boundary-marks table gives, now with the writing code located. | rule established; end state inferred |
| (b), order dependence: if partition 2 boots alone first, the router's voters are B only and its field is 2, so B's mark is clear and B writes 1 to itself. When partition 1 boots later, B is outside its reset space and the fence step skips B's reset enable, so B keeps 1, while partition 1's fence of the router (field now 1) cuts the port toward B. So B's reset enable can end at 0 or at 1 depending on which partition booted first. | inferred from the vote rule, the reset-space rule and the fence-step tests; not run |
| (b), two partitions joined without a router (two C-bricks, IDs 1 and 2): each hub's neighbour is a hub with a different ID, both marks are set and both hubs end at 0. | inferred by applying the rule; whether the PROM accepts that topology as partitioned is not established here |
| Every PROM boot also writes 1 to the hub's own reset enable at hub initialisation (`0x1fc67724`), and the PROM's reboot routine and IRIX write 1 to their own hub immediately before their port-reset write. So the 0 the fence step leaves matters only for a reset that originates somewhere else and arrives over the link; a hub resetting itself arms the enable first. | established (the writes); the consequence is inferred |
| **A CPU-bearing hub outside the reset space with partition ID 0** (the Origin 3200 case: one C-brick restarts while the other runs; the running one's PROM already set scratch 1 bit 38, and its L1 answers `0x0009` with 0, so its scratch 0 bits 55:48 are 0). Discovery puts it in the table with flag bit 28 set and ID 0, as the reset-space rows above say. | established (discovery rows above); that its L1 answers 0 is inferred from the unpartitioned case |
| The partition check returns **valid**, not no-partition-information, because any hub outside the reset space makes the result valid (`0x1fc5b048` to `0x1fc5afbc`). It cannot return **conflict**: the conflict search runs only for a hub inside the reset space, not headless, with an ID above 0 (`0x1fc5afc0` skips headless and outside hubs, `0x1fc5afcc` IDs of 0 or below), and the search it calls (`0x1fc52d80`) compares ID bytes only for hubs outside the reset space. So an outside ID-0 hub prints no conflict warning and the boot goes down the partitioned path. | established |
| The outside hub is skipped by: global master selection and partition master selection (flag tests at `0x1fc5ef34` and `0x1fc5ef3c`); both numbered global barriers (`0x1fc5eb4c`, `0x1fc5eb54`, `0x1fc5ec0c`, `0x1fc5ec14`); the wait for peers to finish discovery (`0x1fc5f4a0` to `0x1fc5f4ac`); the headless-hub pass (`0x1fc61040` to `0x1fc6104c`); the list of NASIDs in the partition (`0x1fc5bf84` to `0x1fc5bf8c`); and the fence step's reset-enable write (above), so its reset enable keeps whatever its own boot wrote. | established |
| The restarting brick is therefore the only candidate: it is elected global master and partition master of ID 0 on its own, without printing "No other nodes present" (that text prints only when the table holds fewer than two entries, `0x1fc5ee7c`). Its own reset enable is written 1 (neighbour ID 0 equals its own, mark clear). | election rule established; the outcome for this case is inferred |
| The outside hub is **not** excluded from NASID work. The offset loop adds the NASID offset to every hub entry (`0x1fc60eec` to `0x1fc60f18`), the NASID walk assigns a hub neighbour the number 1 when the starting hub's number is 0 and 0 otherwise, whatever the neighbour's current number (`0x1fc5df74` to `0x1fc5df80`), and the distribution loop (`0x1fc5cd20`) visits every hub entry after the first with no reset-space test. For a CPU-bearing hub the loop writes the computed number into the peer's local block scratch 1 bits 11:0 by vector write (`0x1fc5cdfc` to `0x1fc5ce58`, address `0x608008`), rewriting bits 60:59 from a boot-flag bit of the master (as it does for its own scratch 1, `0x1fc5ccb0`); only headless hubs get the node-number register written. No test of flag bit 28 appears in those loops or in the NASID walk's callee range (a scan for the flag constant, so a test built another way would escape it). | loops and stores established; the absence of a flag test inferred |
| A restarting hub stores 0 to its own node-number register at hub initialisation (local block page), so it enters the walk numbered 0 and numbers the running peer 1. If the running peer holds 1, the numbers agree and the write is harmless to the node-number register. If the running peer holds 0 (it was the master at power-on), the restarting brick numbers itself 0 and posts 1 to a peer that is running as 0. What IRIX does with a changed scratch 1 on a running node is not read. | inferred; effect on a running guest unknown |
| Public: the Origin 3000 System Architecture guide (`108-0240-002`, PDF page 61) says the L1 RS-422 port of each C-brick in a system without an R-brick carries console and diagnostic data and "propagates resets, NMI, and power between the two C bricks" over the NUMAlink cable. So an L1 `reset` or power action on one C-brick of a pair can reach its peer outside the hub's network interface and outside the reset-enable register. | established (the sentence); how the L1 uses it is the L1 page's |

### What a partition's reset reaches

Rows marked "awaits a re-read" rest on kernel code or on PROM strings and
constants that have not been read a second time. A partition restarts by
resetting its own nodes. This subsection records what the PROM and the IRIX
6.5.30 kernel do to start a reset, what each does when another partition's
reset arrives, and so which scratch registers can be assumed to survive. PROM
addresses are the low 32 bits of the mapped address; kernel addresses are
virtual addresses in the 6.5.30 IP35 kernel image (hashes in the opening paragraph of the
router page). Addresses only locate code. Grades E, I, U as above.

| Fact | Grade |
|---|---|
| The PROM's `reset` command without `all` prints "Resetting the system..." (`0x1fc38d78`) and calls the node reset routine (`0x1fc642b8`). After a short delay the routine writes reset enable (`0x680010`) = 1, then port reset (`0x680008`) = `0x6`. It touches no router register. | E; awaits a re-read by a permitted reader |
| `reset all`, after the operator answers `y` to "This will reset ALL partitions, OK? [n]" (`0x1fc38c8c`), first writes `0x680010` = 1 on every hub and sets bits 7:0 of every router's protection configuration and writes `0xff` to every router's eight reset masks (router page, "Per-link reset masks"), then runs the same node reset. Any other answer returns without resetting (`0x1fc38cd8`). | E; awaits a re-read by a permitted reader |
| The kernel's restart path writes its request word to local-block scratch 2 of every node, then runs a routine (`0xc000000000041534`) that writes reset enable = 1 and port reset = `0x6`, the same two writes as the PROM's. | E (NI page gives the loop; the routine's address is added here); awaits a re-read by a permitted reader |
| The reset vector's straight-line path writes local-block scratch 0 (node-local alias of `0x608000`) with all ones (`0x1fc007d4`) and scratch 1 (`0x608008`) with 0 (`0x1fc007ec`). It then reads scratch 2 (`0x608010`), clears bits 43:28 and 2:0, sets bits 2:0 and writes it back (`0x1fc00804` to `0x1fc00828`). Bits 63:44 and 27:3, which include the kernel's restart-request field in bits 27:16, are kept. | E; awaits a re-read by a permitted reader |
| The branch the earlier draft left untraced is a processor-register write-and-read-back check ahead of those writes (`0x1fc006a8` to `0x1fc006f4`). A mismatch sets an LED code (`0xb4`), calls a routine (`0x1fc50c34`) and rejoins at `0x1fc00780`, before the scratch writes. So both outcomes of that branch write scratch 0 to 1 and scratch 2 as above. Other entry points of the same vector region (`0x1fc01bac`, `0x1fc01c3c`, `0x1fc01cf0`) were not traced, and may skip the writes. | E for the read-back branch; U for the other entry points |
| After the writes the PROM reads scratch 2 again (`0x1fc00c2c`). When bits 27:16 equal `0x0ead` and bit 8 is set it takes a different path (`0x1fc00f14`). The line "*** Skipping diags as requested by kernel" is printed by the C boot code (`0x1fc6a444`) when a saved flag is set (`0x1fc6a438`). | E for the read, the branch and the print; that the flag is the one from scratch 2 is I; awaits a re-read by a permitted reader |
| A request written to scratch 2 before a node's own reset is read by the PROM after it, so the software relies on scratch 2 **surviving that node's own reset**. | E that the software relies on it; the hardware property for scratch 2 is I |
| Nothing found relies on scratch 0 or 1 surviving a node's own reset: the PROM rewrites both whatever they held. Their value after hardware reset, and whether hardware clears them, cannot be told from the PROM. | E for the PROM path; U for the hardware |
| A reset that crosses to another partition is stopped by the fences: the router fence bits (router page) and, for a hub on the boundary, its reset enable written 0 (above). The public Origin 2000 PROM manual describes the same arrangement for that machine: a reset "does not propagate past partition boundaries where the reset signal has been explicitly blocked by the operating system in the routers" (`108-0170-001`, printed p. 4-12; p. 4-27 for the power-up state). | E for the PROM's writes; I that the hardware blocks the reset and that it blocks it at the router |
| The kernel's network-interface error handler reads port error (`0x680100`). When it has errors in bits 52:24: with a partition ID above 0 it clears the port error, then runs a routine that polls port status bit 1 (link up) up to 1000 times with a delay argument of 200 between polls (unit not read), and returns without a message (`0xc000000000058be8` to `0xc000000000058c14`, polling routine `0xc000000000058af4`). With no partition ID, if bit 52 ("link reset in") is set and reset enable (`0x680010`) reads 0, it prints "Detected a link reset due to other partition reset NASID %d" (`0xc000000000058c7c`), clears the error and carries on. The same line is printed at `0xc000000000058e44`, reached with no error bit set when port status bits 1:0 read 0 and reset enable reads 0. Any other combination prints "Fatal NI error interrupt on NASID %d" and the port error word with a line for each flag, then makes two broadcast calls (`0xc000000000058e14`, `0xc000000000058e1c`) (`0xc000000000058ca8` to `0xc000000000058e20`). | E; awaits a re-read by a permitted reader |
| Neither a router register nor a hub scratch register is read or written by that handler. | E for the handler named |
| A message-interrupt handler prints "Spurious message intr, likely partition reboot" (`0xc000000000058824`). Its trigger was not traced. | E for the text; U for the trigger; awaits a re-read by a permitted reader |

**What survives a partition's reset.**

- Scratch 0, 1 and 2, II scratch 0, and every other register of a hub **outside
  the resetting partition** keep their values: the reset does not reach that
  hub. Grade **I**: the arrangement is established (fences, reset enable 0,
  the kernel's treatment of an arriving link reset); that the hardware blocks
  the reset as intended rests on the PROM and kernel software expecting it and
  on the Origin 2000 manual.
- Scratch 0 and 1 of a hub **inside** the resetting partition are rewritten by
  the PROM at the reset vector, so their survival is not observable. Scratch 2
  survives that hub's own reset (software contract E, hardware I).
- Router scratch registers on a router inside the resetting partition: **U**.
  No routine read needs them to clear or to survive. The router mark in the
  discovery table (`SPACE=NON-RESET`) is read from router scratch 0 bit 63, and
  the only use found is the conflict rewrite and the dump text; a surviving bit
  63 on a router of the booting partition would mark it NON-RESET harmlessly,
  because the fence step fences the routers whose field equals the master's ID
  whether or not they are outside the reset space.
- Router scratch registers on a router **outside** every resetting partition:
  keep their values for the same reason as the hubs there (I).

What a partitioned reset prints, in order, for a two-partition system in which
partition 1 restarts while partition 2 runs. All lines are grade E from the code
above unless marked.

- Partition 1's console: the POD `reset` prints "Resetting the system..." and
  the PROM then restarts. Its normal boot output follows, including the
  discovery table with partition 2's hubs marked `SPACE=NON-RESET`, "Checking
  partitioning information", then either the conflict lines (rows above this
  subsection) or "Erecting partition fences ... DONE". On a real unpartitioned
  Origin 350 and Tezro, the published verbose captures print the fence line
  with `PARTITION=0` too.
- Partition 2's console: the PROM prints nothing, because it is not running.
  IRIX prints nothing from the handler above when it has a partition ID. Without
  one, it prints one "Detected a link reset due to other partition reset NASID
  n" line per arriving link-reset error that finds reset enable 0. The Tezro
  capture in the NI page shows 13 such lines from probes, not from a partition
  reset. Whether partition 2 prints the "Spurious message" line is U.
- No routine read here prints anything about the router's own reaction.

### Cross-partition protection

| Fact | Grade |
|---|---|
| The PROM programs no cell firewall on a partitioned boot. A search of every address constant in the PROM, including its address table, found no store to PI CPU-protect, I/O-protect or region-present, II local access protection or its override, or MD current-cell; the MD memory-configuration store read in the remote-node initialisation clears bits 33:0 and sets bits 61 and 58:56, keeping the protection enables in bits 47:44; memory-configuration stores in the memory-sizing and memory-test code were not examined. Its partition-specific protection is the router fences and the hub reset-enable writes above. | established for the constant search and the partition path; a store through a computed address would escape the search |
| IRIX programs the firewalls when the partitioning module is installed. During partition initialisation it runs a per-node routine, pinned to a processor of that node, for each node of the system image; it writes that node (through the remote hub window) with the kernel's region mask *M*, the regions of its own partition: MD current-cell (`0x780000`) = *M*; LB CPU permission (`0x604000`), I/O permission (`0x604010`) and region present (`0x604020`) = *M*; PI0 and PI1 (`+0x200000`) CPU-protect (`0x00`), I/O-protect (`0x10`) and region present (`0x18`) = *M*; PI0 and PI1 `0xe8` (coherency-pending mask) = all ones; and MD memory configuration (`0x780008`) ORed with `0x0700_2000_0000_0000` (bit 45, I/O protection enable, and 7 in bits 58:56). It does not write II local access protection. | established (addresses and values; it runs before the partition ID is read). That *M* is exactly the partition's regions is inferred from the kernel's use of the same mask elsewhere |
| The same routine walks every 16 KiB page of the node's memory and writes every page's protection entries: for each region *r* up to 63 (premium directory) or 15 (standard), the region's field is all ones when *r* is in *M* and zero otherwise, written identically to the four interleaved words at `+0x00`, `+0x10`, `+0x20` and `+0x30`, computed from the first word's old value. | established |
| Field layout IRIX uses, chosen by MD directory-configuration bit 0 (premium) read on the page's home node: premium, a 16-bit field at bit 16 × (bit 5 of *r*) + 32 × (bit 0 of *r*), all ones `0xffff` to permit; standard, a 16-bit field at bit 16 × (bit 0 of *r*), written `0x00ff` to permit. Withdraw writes the field to zero. The entry for region *r* is selected by bits 4:1 of *r* (address bits 9:6) under the `+0x408` protection transform, and all four interleaves are written. | established (values written). The public `MD_PROT_SHFT` macro gives a different layout; which bits are CPU and which I/O protection within a field is not established |
| IRIX's memory-accessibility test reads the home node's memory configuration bit 44 and current-cell register before the protection entry, consistent with the memory/directory page: a region in the cell uses the cell's protection. | established (reads) |

### Page permit, withdraw and poison in IRIX

A cross-partition page is a 16 KiB page, or a larger page made of 16 KiB
pieces, that IRIX exports to other partitions. All rows are established from
the partitioning object and the kernel's directory helpers.

| Fact | Grade |
|---|---|
| Permit ORs the partition's regions into the page's region mask and rewrites each piece's protection entries as above. It does not touch the directory. | established |
| Withdraw rewrites the protection entries first (withdrawn regions to zero), then writes back and invalidates its own caches for the piece, then reads every 128-byte line of the piece once through a fault-tolerant 4-byte cached read (coherent-exclusive attribute). It then reads each line's directory entry and acts on its state. | established |
| The directory-entry reader returns state 1 for the unowned format, 2 for either shared format, and the pointer format's state bits 4:2 otherwise. Withdraw moves on for exclusive (0), unowned (1), shared (2) and poisoned (7). For busy shared (4), busy exclusive (5) and wait (6) it re-reads the entry every 1 µs; any change in state or owner field sends it back to the decision; after 100 unchanged reads it **writes the poisoned state**. Pointer state 3 prints `Invalid partition directory state: pa=0x%x state=%d` and reads the entry again. | established |
| The state writer reads the directory word and leaves it unchanged in either shared format. Otherwise it writes state bits 4:2 and sets the format bits to 0 for state 1 and to 1 (pointer) for any other state, keeping every other bit. Poisoning a pointer-format word therefore sets bits 4:0 to `0b11101` and keeps the owner pointer. | established |
| The partition error handler applies the same rule to the one failing line of a registered cross-partition page: busy or wait unchanged for 100 reads at 1 µs is poisoned; state 3 prints the same message. | established |
| Partition initialisation poisons the 384-byte cross-partition variable area through the BTE: a copy of up to 16 KiB per request with mode word `0x110` (poison and notify, by the I/O interface page's bit names) and a zero destination. When the BTE is disabled the kernel uses a cached-exclusive-on-write alias path instead. IRIX's page-poison routine poisons a whole cross-partition page the same way. | established (calls and mode word); the hardware effect of the poison mode is owned by the I/O interface page |

## The partition-record fetch and its reply

This section covers the stock PROM 6.210 path that runs after a nonzero
`0x000b` answer: the fetch from the L2, the reply reader and the `0x1006`
request. It also records a second `0x1006` sender that does not wait for that
answer. Addresses are PROM virtual addresses (file offset plus `0x1fc00000`,
`$gp` `0x1fd6f740`). Every row is established from the PROM listing unless
marked. The L2's side is read in the L2 page: the reply that fits these checks is the code-1 reply (partition number in the second descriptor, never -1); the PROM's request code is 1: both fetch senders pass 1 to the frame builder at `0x1fc53ae0`, which stores it as the halfword at frame +50 (software expectation from the PROM listing, see [the L2 page](../../devices/l2/README.md)).

### Request and answer to `0x000b`

| Fact | Grade |
|---|---|
| Two routines send `0x000b` and, on a nonzero answer, start the fetch. The first (entry `0x1fc57398`, called at `0x1fc5804c`) addresses a rack/bay destination built from its two arguments. The second (entry `0x1fc5e878`, called from `0x1fc57eb4` and `0x1fc60c28`) addresses the general local destination `0x0ffff000`. | established (sites); the callers' context is unknown |
| The `0x000b` answer is read by the helper at `0x1fc63b24`, which takes the output pointer (the sender's `sp+0x84`) as its first variadic argument and writes a word through it: a byte of the reply masked with `0x7f`. Which descriptor that byte comes from was not confirmed. | partly established |
| A zero answer skips the fetch. A failed send-and-wait, a failed reply check or a negative answer also skips it. Every exit releases the handle at `0x1fc63e18` first, and the sender returns that release's result: 0, or -7 when the handle's slot is busy. The negative code is not the sender's return value. | established |
| The fetch is sent only after a nonzero answer. | established |

### Fetch request

| Fact | Grade |
|---|---|
| The fetch is a bulk request to controller type 1, task `0xa`, destination word `0x1ffff00a`. | established (the word is stored in the header at offset `0x28`); the type and task split follows the L1 page's addressing reading |
| The request's body is a single descriptor entry with a zero type byte. The list walker skips zero types and accepts types 1, 2, 9 and 10 only. Any other nonzero type prints `IRouter Error: bad arg class:%d` and fails. On that reading the body carries no argument descriptors. | established as the walker's code; the body's contents are open. On the model the forwarded segment carries one integer descriptor (type byte 0), value 4, copied from the node's assembled request (observed on the model, below). A zero-type entry is what the walker skips, so the walker's reading does not explain that descriptor. Which reading holds on the PROM is not settled |
| The request code the PROM sends | 1: the third argument both senders pass to the frame builder (software expectation, see the introduction above). The forwarded segment on the model carries code 1 too (observed on the model, see [the observed exchange](#observed-the-stock-prom-against-a-host-side-l2-stand-in)) |
| If the sender returns `-6`, the send is retried up to 49 more times, each after a 500 argument delay. The delay's unit is not traced. | established (count and argument); unknown (unit) |

### Reply reader

The reader takes the frames the L2 sends back. Each frame has the nine-byte
header the L2 page describes: four zero bytes, the chunk code, a count byte
and the total length.

| Fact | Grade |
|---|---|
| Frame bytes 4 and 5 are the chunk code, read big-endian. | established |
| Byte 6 is the fragment count. It is read only for a `0x3001` frame. | established |
| Bytes 7 and 8 are the total length, read big-endian, for both `0x3001` and `0x3002` frames. | established |
| The receive call takes `0x3d0900` (4,000,000) as its timeout argument. The L1 page records a four-second reply timeout for this request. The receive routine's own return codes were not traced. | established (argument); inferred (the unit, from the four-second timeout) |
| A receive error prints `IRouter Error:sc_recv_poll failed, rstat:%d` and returns -1. Nothing is copied. | established |
| A `0x3001` frame starts a message. If the previous message is still incomplete, it prints `IRouter Error: frame underflow` and returns -1. If the frame's payload is longer than the remaining total, it prints `IRouter Error: frame overflow,ilen:%d, blen:%d` and returns -1. | established |
| A `0x3002` frame starts a fragment with the same length field. The reader then expects `0x3003` next. | established |
| A `0x3003` frame continues the message. A code other than the expected one prints `IRouter Error: bad chunk type` and returns -1. | established (messages and the comparison) |
| The expected code after a `0x3001` start is not set on that path. What the register holds then was not traced. | unknown |
| The payload is copied into the request block from offset `0x20`. The reader returns 0 when the frame counter reaches the count from byte 6. | established (copy offset and return value); inferred (completion from the count) |
| The reader checks each frame's payload against the bytes still owed by the total (the overflow message). When the frame count from byte 6 is reached it returns 0 whether or not the total has been met. No check on that exit was traced. | established (the overflow check and the return on the count); unknown (whether a caller checks the leftover) |

### Reply check and the set-partition request

| Fact | Grade |
|---|---|
| After the reader returns 0, byte `0x23` of the reply block must be zero. A nonzero value stops the path with no further request and no message. | established |
| The 32-bit word at block offset `0x40` is read. A value of `-1` stops the path. Any other value is sent as the argument of `0x1006`. | established (reads and comparisons); unknown (what the word means, and how the block offset maps to the descriptor the L2 page describes) |
| `0x1006` is sent by one of two routines. The general routine (entry `0x1fc5358c`) addresses the general destination and takes the value as its argument. The rack/bay routine (entry `0x1fc53688`) addresses the rack/bay destination and takes the value as its last argument. Both use code `0x1006`. Each returns the send's result to its caller unchecked. | established |
| On the paths read, the value goes only into the `0x1006` argument. The PROM writes no KLCONFIG byte, no global data area field and no partition table from the reply. The caller's code after the return was not fully traced. | established (the paths read); inferred (the callers store nothing) |
| On the success path the PROM prints nothing. Only the messages above print. | established |
| The two fetch-path senders send `0x1006` only after a nonzero `0x000b` answer, a reader return of 0, a zero byte `0x23` and a word at `0x40` other than `-1`. | established |
| A third caller reaches the general routine. The PROM handler at `0x1fc1adec` has its pointer in the PROM's handler table at `0x1fd68300`, registered at `0x1fc40384` with flag 1. When its argument is nonzero it sends `0x1006` through `0x1fc5358c`, with the low 32 bits of the value `0x1fc03ad4` returns, and no `0x000b`, `0x23` or `0x40` check. When the argument is zero it prints a message and sends nothing. Whether the dispatcher runs this handler during a boot, and what `0x1fc03ad4` returns, were not traced. | established (the send and the checks it skips); unknown (dispatch during a boot, and what the value means) |

### Failed and short replies

| Fact | Grade |
|---|---|
| A reader error (a receive error, an overflow, an underflow or a bad chunk type) returns -1 before the byte `0x23` and word `0x40` checks. No `0x1006` follows. | established |
| A reply that never completes ends in the receive timeout and the `sc_recv_poll` message. No `0x1006` follows. | observed on the model: a stand-in that never replies gives `IRouter Error:sc_recv_poll failed, rstat:-4`, no `0x1006`, and the boot continues with the L1's own partition numbers. The timeout's duration was not timed. Not a hardware observation |
| With a nonzero `0x000b` and no L2, the fetch request gets the L1's no-route router error reply (minus 1, number 8). No `0x1006` follows on either reading; whether the reader returns -1 at once or reaches the four-second timeout depends on how it decodes that frame. | no `0x1006`: inferred from the two rows above; which of the two paths: unknown (needs the reader's decode of a router error frame, or a PROM run with the field set) |

### Observed: the stock PROM against a host-side L2 stand-in

Every row below is **observed: the stock IP35 PROM 6.210 running on a model** of a two-partition Origin 3400 (two C-bricks, bays 4 and 7, controller partitions 1 and 2) with a host-side script answering as the L2, in November 2026. It shows what the PROM code does when a peer answers, not what an L2 or an L1 does on hardware. The model's L1 copies the node's assembled request and replaces only its source word, and it builds the reply frames itself, so the L1-side fields below are the model's.

| Observation | Grade |
|---|---|
| The fetch follows a `0x000b` query from the same bay. With the rack and bay traced (both L1s linked) the segments come in this order: bay 7 `0x000b`, bay 7 fetch and reply, bay 4 `0x000b`, bay 7 `0x1006` (argument 2), bay 4 fetch, bay 7 `0x0009`, bay 4 reply, bay 4 `0x1006` (argument 1), bay 4 `0x0009`. Bay 7's `0x1006` and `0x0009` therefore fall between bay 4's `0x000b` and its reply, and the two nodes' exchanges interleave. A trace without the bay shows the sequence `0x000b`, `0x0009`, `0x0003`, `0x000e`, `0x000b`, fetch, which mixes the two bays. With no link, the same two `0x000b` queries are sent and nothing is fetched. With only bay 4 linked, bay 7 asks `0x000b` and does not fetch. | observed on the model |
| The fetch is one 28-byte segment: format 0, class 0, destination `0x1ffff00a` (controller type 1, task `0xa`), source `0x00044215` from bay 4 and `0x00047215` from bay 7, one descriptor, request code `0x0001`. The descriptor is an integer (type byte 0) whose value is the sending node's bay: 4 from bay 4 and 7 from bay 7 (the stand-in logs read brick ids 4 and 7). Raw segment from bay 4: `001c 0000 0081 0000 1ffff00a 00044215 01 00 0001 00 00 0000 00000004`. This settles the PROM's request-code halfword, left open above and in the L2 page, as code 1, the L2 partition service's brick-to-partition request, and the descriptor value as following the node on the model rather than a constant 4. Where the PROM obtains the value is not traced. | observed on the model |
| A 36-byte reply is accepted: one `0x3001` frame whose length field is 36, segment count 1, result descriptor 0 and a second integer descriptor holding the partition number. The PROM then sends `0x1006` and re-reads `0x0009`. The `0x1006` argument is one integer equal to the partition served in that L1's reply: bay 7 sent 2 and bay 4 sent 1 (the stand-in served 2 and 1, the bricks' configured partitions); with only bay 4 linked, only bay 4 sent it, with 1. | observed on the model |
| Serving each brick its own partition (brick 4 gets 1, brick 7 gets 2) gives the same partition and CPU lines as no link: bay 4 and bay 7 are master of their own partitions, `4 CPUs on 1 nodes` each, and the System Maintenance Menu is reached on both. Only timing values and the order of progress text differ. | observed on the model |
| Serving 2 for brick 4 puts both nodes in one partition: both consoles print `Partition master is /hw/rack/001/bay/04`, and only the bay-4 node prints `8 CPUs on 2 nodes found`; the bay-7 node prints no CPU line and, being a slave in bay 4's partition, no menu. The value comes from the reply, not from the L1's settings. | observed on the model |
| `0x1006` is sent after the reply and only in runs where a reply was accepted. No `0x1006` follows a reply that fails (`frame underflow`) or no reply. | observed on the model |
| No reply: `IRouter Error:sc_recv_poll failed, rstat:-4`, then the boot continues with the L1's partitions (bay 4 and bay 7 each master of their own) and reaches the menu. The wait was not timed. | observed on the model |
| The `0x3001` frame's length field must be that frame's own payload length. Reply of 300 bytes, traced on the wire : a `0x3001` frame with count 1, length field 113, payload 113, then `0x3003` (length 0, payload 113) and `0x3002` (length 0, payload 74) is accepted with no error. The same frames with the `0x3001` length field 300 give `IRouter Error: frame underflow` and no `0x1006`. A 36-byte reply is one `0x3001` frame with length field 36. The underflow also printed `*** /hw/rack/001/bay/04 failed to vote for pttnid` and bay 4 printed no `Partition master` line. | observed on the model |
| Later frames of a segment carry either a zero length field or their own payload length: both are accepted. A run with later frames carrying their own length and a first frame carrying the whole segment length failed only because of the first frame. | observed on the model |
| The request as the L1 received it from the node is a `0x3001` frame, count 1, length field 28, payload 28, whose descriptor value is 4 (bay 4) or 7 (bay 7) and whose source word is zero. The L1 rewrites only the source word (`00044215` and `00047215` in the forwarded segment). On the model the value is therefore in the node's frame and is not filled in by the L1. Where the node got it (for example from the L1's own earlier answers) is not traced, and the descriptor body's meaning is open; this is not a statement about what an L2 expects. | observed on the model |
| Whether a second segment's first frame must be `0x3001`: both forms were accepted (every segment starts `0x3001`, or only the first does). Not discriminated. Bay 4's node reached the System Maintenance Menu in every run, stopped at the option prompt; where the nodes joined one partition the bay-7 console ended in the slave loop and had no menu. | observed on the model: not discriminating |

The frame variants tried were: later frames with their own length or with zero, a segment's first frame with its own length or with the whole segment's length, and every segment starting with `0x3001` or only the first. Only a first frame carrying the whole segment length failed.

Still unknown after these boots, and not settled by a model run: where the PROM obtains the
bay value it puts in the request (the model's L1 does not fill it in), what a real L1
forwards, what a real L2 replies, the record's content beyond the first integer, and
the receive timeout's duration. The partition-record format remains open below.

## What IRIX reads in a partition

| Fact | Grade |
|---|---|
| The kernel takes its partition ID from the global data area reached through its own node's kldir slot 3 pointer: if the area's version (offset 4, 16 bits) is at least 2, the byte at offset 43, the low byte of the 32-bit field at `0x28`. | established |
| With an older version it takes the partition field (offset `0x10`) of its node board's KLCONFIG record instead and writes that byte back into the global data area's `0x28` field, and prints `GDA Version(%d) expected Version(%d): Partition ID set to %d (check for downrev proms)?`. | established |
| The kernel accepts only an ID from 0 to 63. Outside that range it records -1 and does no partition setup. | established |
| **The PROM writes the KLCONFIG byte.** Its "Update config for hubs and hubless routers" step, on the partition master's lead processor, walks the KLCONFIG of every hub whose table ID equals the partition's, except hubs carrying flag bit 31 (set on paths of the headless-node initialisation and the router-configuration step that were not traced), finds each board record of type `0x11`, and writes the hub's partition ID into that record's byte `0x10`. | established; reading type `0x11` as the node board is inferred from the kernel reading the same byte of its node board, and the meaning of flag bit 31 is unknown |
| **The BASEIO image writes the global data area.** Its initialisation writes the magic `0x58464552` at offset 0, version 2 at offset 4, `0x0ead0000` at offset 8, and at `0x28` the 32-bit sign extension of byte `0x10` of the local node's first type-`0x11` KLCONFIG record, or -1 when there is none. | established (writes); that it runs after the KLCONFIG update on a partitioned boot is inferred from boot order |
| The kernel fills kldir slot 8 (offset `0x200`) and slot 9 (offset `0x240`) of each node with a signature and a pointer to its own cross-partition structures. | established |
| To find other partitions the kernel reads each remote node's kldir slot 9 with a fault-tolerant copy, follows the pointer, and checks a version byte, treating a fault as "not present". Other messages: `partition: Remote partition %d noticed`, `Partition %d activated`, `NASID 0x%x partition[%d] no longer responding`, a version mismatch message. | established |
| Cross-partition messaging sits on these structures and uses the BTE for copies and per-partition interrupts. It is software above the hardware: it needs coherent remote memory reads, BTE copies and interrupts that work across the partition boundary, or that fail observably where protection forbids them. | established (imports and messages); the hardware requirement is inferred |
| The partitioning module is optional: the boot set carries both the real objects and stubs, and the guide requires installing `eoe.sw.partition` and reconfiguring the kernel. | established (both object sets present; `007-4426-001` p. 14) |
| `hinv` prints no partition information. An IRIX 6.5 `hinv` binary (SHA-256 `4f430d6c4da7365641ded906428ba4fa6ad9ee52f420025c9c75043f3841d7e7`) contains no partition, cell or partition-ID text. `mkpart -n` is the user-level query. | established for that binary; which 6.5 release it is was not identified |

## Minimum two-partition topology

Two C-bricks on one R-brick, an I-brick on each C-brick (each partition needs
a disk and a console), C-brick A at router port 2, C-brick B at port 3, as in
the existing Origin 3400 topology with two of its four C-bricks.
`007-4311-002` Table 6-1 lists two one-C-brick partitions as valid; whether a
two-C-brick system with an R-brick (rather than a direct cable) is a
supported product configuration is not stated there.

| Brick | Required state | Grade |
|---|---|---|
| C-brick A L1 | partition 1: `0x0009` answers 1; `0x000b` answers 0; `brick` prints `partition: 1` | established contract (L1 page) |
| C-brick B L1 | partition 2, likewise | established contract |
| I-bricks | no partition of their own; they follow their C-brick. `0x0009` and `brick` report the attached C-brick's value, and `brick partition` is refused with `INFO: can't set partition on I/O brick (it is acquired from attached C-brick)` | refusal text established (the 1.44.0 package's own string, L1 page); what the I-brick reads to acquire the value inferred |
| R-brick L1 | prints `N/A` for partition, refuses a set | established |
| Each Bedrock | local block scratch 0 and 1 and II scratch 0 read back as written, locally and through a router vector read from the other node; scratch 1 survives the other partition's resets | required by the PROM path above, established; survival across a peer reset is inferred |
| Router | ordinary protection-configuration, reset-mask and scratch 0 storage as the R-brick page requires; vector reads of each hub's scratch registers routed through it | established requirement |

What each PROM prints and writes on a cold power-on of both partitions, from
the code read (inferred where noted):

- Discovery finds both hubs and the router. The table dump shows hub A
  `PARTITION=1 SPACE=RESET` and hub B `PARTITION=2 SPACE=RESET` in both
  partitions' dumps (inferred: no hub's scratch 1 bit 38 is set during the
  other's discovery, and both IDs are published before collection). The
  router may show `SPACE=NON-RESET` in the partition whose discovery runs
  after the other has set the router up; that changes no fence (inferred).
  The router's `METAID=` field prints the entry's upper field and then its
  whole value, `-1 (-1)` until a master assigns it. A PROM copies the value
  from the router only when router scratch 0 bit 63 is already set at its
  discovery, so a partition whose discovery ran before the router was set up
  keeps `-1` in every later dump, while the PROM that sets the router up
  prints `0 (0)` after assigning it (next bullet). The two outputs
  follow from the discovery routine and the dump format (established). That a
  cold boot produces both depends on the second PROM finishing its discovery
  before the master sets the router up, which the peer-discovery wait
  suggests but does not guarantee, since a rediscovery after the setup would
  copy `0 (0)` (inferred).
- The two PROMs are not independent. One **global master** is elected over
  the whole discovery table, not per partition: the election ignores partition
  IDs and skips only hubs that are headless or outside the reset space, using
  the same score and module-number tie-break as the partition master below.
  Both PROMs therefore name the same hub, here the lower module number, print
  `Global master NIC is 0x...`, then `Global master is entry N, NIC 0x...`
  and `Global master is` each followed by the master's path
  (`/hw/rack/001/bay/04` here), and the other PROM waits on that hub. The
  numbered global barriers that follow (`Global barrier (line N)` with `Waiting for slave set`, or `master set`,
  then `clear`) cover every other CPU-bearing hub inside the reset space whatever
  its partition (the loop starts at table entry 1, so it skips the PROM's own). They run before the partition check and again after the
  fences. Only the global master calculates NASIDs, prints the topology
  graph that shows them (`metaid fixed to 0` for the one router) and sets up
  and programs the router; the other PROM learns its NASID from it
  (established from the election, barrier and distribution routines on the boot path read; a second caller of the NASID calculation sits in a function reached only through a table of handler pointers and was not traced). A hub
  outside the reset space is skipped by the election and the barriers, which
  is how one partition can reboot while the others run (inferred from the
  reset-space rows above).
- `Checking partitioning information ......... DONE`, with no conflict.
- `Partition master NIC is 0x...` then `Partition master is` and the path
  `/hw/rack/001/bay/04`, naming its own C-brick (each partition has one
  CPU-bearing hub, so it is its own master and sets its II scratch 0 bit 9).
  The master messages print the module in the path form, rack in three digits
  and bay in two digits; the table dump's `MODULE=` field and most other messages print the
  brick form `001c04`. Both come from one formatter fed the hub's 16-bit
  module number, which comes from the L1 and scratch 1 (observed on the model). The
  NIC line comes from the same selection routine as the global master's and
  prints the chosen hub's NIC (scratch 0 bits 47:0) whenever the table has
  more than one object; a one-object table prints `No other nodes present`
  instead and no NIC line (established).
- `Erecting partition fences`. Only partition 1 prints an `erect_fences:
  router NIC ... fence_mask 0xfd` line and writes the R-brick, ending its
  fence registers' bits 7:0 at `0x02`; hub A's reset enable is written 1 and
  hub B's 0 (inferred from the vote and fence rules).
- The router belongs to partition 1 only. Observed on the model (a PROM-only boot of a two-partition Origin 3400 with verbose tables on): both PROMs' `*** After partitioning ***` tables give the router `PARTITION=1`, as the vote predicts, and partition 1's summary reads `No. of RTRs enabled = 1` while partition 2's reads enabled 0 and disabled 0 (the router is not counted at all). IRIX in partition 2 then lists no router in `topology` or `/hw/module`, and partition 1's lists it. This is the stock PROM's result from the partition IDs and router state supplied; partition 2's discovery line finds the router. Reading the count as "routers whose field equals this partition's ID" is inferred; the summary routine was not read. The IDs 1 and 2 were chosen for the run, so which partition owns the router on a real system is not established. Reading the summary routine and its KLCONFIG walk would settle it.
- KLCONFIG node board byte `0x10` and the global data area's `0x28` field
  hold each partition's own ID; global data area version 2.
- NASIDs are assigned by the global master before the partition
  check (call order established; that the assignment spans both partitions'
  hubs is inferred, as the loop was not read), so the two hubs get 0 and 1
  and each PROM's later `Nasids in partition` listing filters on its own ID. Each IRIX therefore sees one node
  of the machine's numbering, writes that node's firewalls with its own
  region mask, and finds the other partition through kldir slot 9. Whether the
  assignment loop itself consults partition IDs was not read; the boot shows
  it does not (observed on the model; not evidence for hardware).

## What each partition needs to boot IRIX on its own

Sources: the BASEIO image
of PROM 6.210 (SHA-256 `f903b3ce...c2d7`, listed above, load base
`0xc000000013000000`; addresses below are in that image unless marked) and the
IRIX 6.5.30 IP35 kernel (SHA-256
`412a1aae553a348376bc30cacbaf65044de1745d30222f02ec5f88297dcb1dfa`), plus the
public statements already cited above.

### Short answers

| Question | Answer | Grade |
|---|---|---|
| What must a partition have to boot its own IRIX? | Its own C-brick or bricks with a distinct nonzero partition ID in the L1; one of those C-bricks carries a base I/O (an I-brick); on that I-brick, a system disk reachable from the base I/O's SCSI controller and a console path; and a battery-backed environment store on the base I/O that the BASEIO PROM can find. | each element is established below; that the I-brick is required follows the public rule and the PROM's node-local search, so it is inferred from them |
| Own I-brick or shared? | Own. The public rule says an I/O brick belongs to one C-brick's partition and cannot be shared. The PROM's environment store, console UART and boot SCSI controller are all found on the base I/O attached to the node the BASEIO PROM runs on; no routine that looks for one on another node was found. | established (public rule; the node-local search); "no cross-node search" inferred from the two searches read |
| How is each partition's boot disk chosen? | By ordinary PROM environment variables held in the base I/O's NVRAM, so each I-brick (and so each partition) has its own set. An optional import from the L2 and a four-variable save and restore keyed by partition ID can rewrite them. | established (variables, offsets, defaults, both mechanisms); what the L2 returns is unknown |

### The base I/O is found per node

| Fact | Grade |
|---|---|
| The BASEIO PROM finds its environment store by searching the node's KLCONFIG for a board of class `0x70` whose record byte `+0x09` has bit `0x10` set and whose component has flag `0x20`, asking first for component type 6 (IOC3) and, on failure, type `0x29` (IOC4). The store is the controller's address plus `0x80000`. The node searched is the executing hub's own node number, read from its identity register (bits 39:32). A second failure reaches the "NVRAM" warning path. | established (the existing NVRAM base analysis and a re-read of the two search entries) |
| The IRIX kernel tests the same bit: per node it walks the node's KLCONFIG boards and treats any board with record byte `+0x09` bit `0x10` as "has a base I/O". A separate kernel test checks bit `0x20` of that byte on the I/O board it finds for a module and reports it as the master base I/O. | established (both tests); naming `0x10` "base I/O" and `0x20` "master" follows the kernel's use and the PROM's own message |
| A node with no such board has no environment store, no boot disk controller and no I-brick UART that this code can reach. | inferred (the searches are node-local; nothing else was read) |
| The PROM's partition-master election scores hubs on "has a base I/O" and prints `does not have a baseio` when the winner lacks one. The page's earlier rows own the scoring. What the PROM does next with a base-I/O-less master was not followed. | established (message, scoring); **unknown** (the continuation) |
| In a partition of several C-bricks only the C-brick with the base I/O needs the I-brick; the election prefers it. | inferred from the scoring |
| The BASEIO PROM code is not read from the I-brick. The CPU PROM carries it as a named segment (two segment names, `io7prom` and `BASEIO prom`, appear with `Uncompressing`, `Copying` and `Failed to jump to PROM` messages), decompresses and runs it. | established (strings, image member); inferred (the load path was not traced) |

### Where a partition's boot target lives

The BASEIO PROM keeps its environment as a table of 48 records of 48 bytes
(inline name, default-value pointer, NVRAM offset, length) at image offset
`0x11fc68` and before. Validation failure (checksum mismatch at NVRAM `0x04bc`)
writes the defaults. Established from the table; the values below are defaults.

| Variable | Default | NVRAM offset | Length |
|---|---|---|---|
| `SystemPartition` | `dksc(0,1,8)` | `0x091` | 128 |
| `OSLoader` | `sash` | `0x111` | 128 |
| `OSLoadPartition` | `dksc(0,1,0)` | `0x325` | 128 |
| `OSLoadFilename` | `unix` | `0x191` | 128 |
| `OSLoadOptions` | empty | `0x211` | 128 |
| `root` | `dks0d1s0` | `0x3a6` | 128 |
| `swap`, `dumpdev` | empty | `0x377c`, `0x3885` | 128 |
| `AutoLoad` | `No` | `0x3a5` | 1 |
| `console` | `d` | `0x00f` | 2 |
| `ConsolePath`, `oldConsolePath` | `default`, empty | `0x011`, `0x3643` | 128 |
| `netaddr` | `192.0.2.1` | `0x428` | 4 |
| `RestorePartEnv` | `y` | `0x37fc` | 1 |
| `AutoPROMVars` | `0` | `0x7e46` | 1 |

- The autoload path reads `SystemPartition`, `OSLoadPartition`, `OSLoader` and
  `OSLoadFilename` and refuses to proceed with `No SystemPartition set`,
  `No OSLoadPartition set` or the matching "is not set correctly" message.
  `AutoLoad` `No` (the default) stops at the PROM menu. Established (strings and
  the reader at `0x130d34c8`). With the defaults, the boot disk is SCSI
  controller 0, target 1: volume-header partition 8 holds the loader, partition
  0 the system. Whether the guest's disk lands there depends on the SCSI bus enumeration, which this page does not own.
- The store is per base I/O, so two I-bricks carry two independent sets, and an
  unpopulated or checksum-bad store gives each partition the defaults above and
  a stop at the menu. Established for the store's location, inferred for
  "independent", since nothing reads a second store.
- **Import from the L2.** If `AutoPROMVars` equals `1`, the PROM, after its
  own validation, prints `Initializing environment from L2...`, finds the
  controller connection, reads its partition ID with request `0x0009`, and
  sends one request to destination `0x1ffff00a` (the L2 task the partition-record fetch uses) carrying that
  ID as a signed byte. It reads the reply as consecutive NUL-terminated name
  and value strings into a `0x1060`-byte buffer, passes each pair to the
  ordinary `setenv` routine, and prints `Packet overflow - environment not
  completely set.` if the buffer ends mid-pair. With any other value it prints
  `Automatic update of PROM environment disabled`. Established (code, strings);
  the L2's reply is **unknown**. This is the PROM side of the guide's
  `partmgr` requirement that `AutoPROMVars` be 1.
- **Save and restore by partition ID.** If `RestorePartEnv` begins with `y` (the default), the PROM reads
  the partition ID from the L1 (`0x0009`) and compares it with NVRAM `0x377b`
  (the last ID seen) and `0x7fcb` (the owner of a saved copy). When the ID
  differs from the last one and equals the saved copy's owner it prints
  `Restoring environment for partition %d` and copies four variables back from
  the save area; otherwise it copies them to the save area; the owner byte at `0x7fcb` is set to `0xff` at the start of the copy and to the current ID after it. The four, with the
  save offsets: `SystemPartition` `0x7f4b`, `OSLoadPartition` `0x7ecb`, `root`
  `0x7e4b`, `netaddr` `0x7e47`. It then stores the current ID at `0x377b`, and,
  if the marker byte at `0x3882` is not `0x5a` or the stored ID at `0x3801`
  differs, records the ID there, writes the marker and copies 128 bytes
  from NVRAM `0x11` to `0x3802`. Established (code, offsets). **Inferred**: the
  purpose is to carry a boot target with an I-brick that moves between
  partitions; one saved copy exists, not one per partition.
- The kernel reads these options by name (`root`, `swap`, `dumpdev`,
  `SystemPartition`, `console`), converts an ARCS-form device path it was given
  into its own disk name, and logs `default root device is %s` or `Root device
  %s not available; trying default`. Established (strings, the converter's
  call sites); which argument carries the path from the loader is inferred.
- On a partition reboot the kernel writes one byte to NVRAM offset `0x46f`. The
  BASEIO checksum skips that offset in its XOR (it still advances its
  rotation there), so the byte can change without a checksum update.
  Established for both; what reads the byte is **unknown**.

### Console per partition

| Fact | Grade |
|---|---|
| Public: the L2 makes the console of the lowest-numbered Cx-brick in a partition that partition's console, preferring a brick with an attached IX-brick; each partition needs its own console. | established (L1 page, Cx-brick console ownership; `007-4426-001` p. 4; `007-4311-002` pp. 62 to 63) |
| The CPU PROM's per-node variable `ConsoleDevice` defaults to `sc` (the system controller). The BASEIO command `console [sc|ioc3|ioc4]` reads and writes it for the local node, prints `%s set as console device`, and warns that a wrong choice can leave the system with no console. `ioc3` and `ioc4` select the I-brick UART. A related CPU PROM variable `ForceConsole` exists. | established (code, strings); storage medium of the CPU PROM's variables not traced |
| After the base I/O is up the BASEIO PROM builds the master I-brick's hardware path from the master module number, compares it with `oldConsolePath`, prints `***WARNING: Master I-brick was %s but is now %s` and `Check for LINK errors or setenv ConsolePath to new value.` on a difference, and otherwise stores the new path in `oldConsolePath` and sets `ConsolePath`. | established (code, strings); that the module is the partition master's is inferred |
| The kernel's console is a fixed vertex under the I-brick (widget 15, PCI slot 4, IOC3 or IOC4 serial). It selects among UARTs with a function of the master base I/O and, when none was found, logs a message that no base-I/O console vertex is set (the row under "The kernel and an I/O brick that is off at boot"). | established (strings, the lookup); that the log is non-fatal is the earlier row's inference |

## What the IRIX kernel does at halt and reboot

Read in the IRIX 6.5.30 IP35 kernel image (the linked kernel of an Origin 300/350 class install). Addresses below are kernel virtual addresses. Facts are graded as in the rest of this page. The kernel is the 6.5.30 IP35 build only; the 6.5.22 kernel was not compared.

### Power-off: local command or L2 command

| Fact | Grade |
|---|---|
| A power-off request (`uadmin` function 9, or the same value passed to the stop routine at `0xc0000000002af460`) sets a kernel flag to 1; a second path, `uadmin` command `0x100` with function 9 (`0xc0000000002f95bc`), sets the same flag and does nothing else. Those are the only stores to it. | established |
| After its stores and 1 second wait (see the reboot table), the routine at `0xc000000000041240` loops forever on every processor that enters it (which is every processor in the processor table; see the next table). The master processor starts at once; any other processor first waits one 3 second round. In the loop, when the flag is set the processor calls the power-down routine at `0xc0000000000d0190`, waits 3 seconds, and repeats. The routine's result is discarded. No count, deadline or reply ends the loop, so there is **no fallback after any number of tries or any time**. The model's repeated sends are this loop (a round is 3 seconds plus up to 2 seconds of reply wait for the unanswered L2 command, from the constants; the model runs do not time a round). | established |
| The power-down routine reads a count kept in the node's platform data (word at offset `0x8c68`). Count not positive: it sends the text `* pwr d` to the local L1 (destination word `0x0ffff000`, task 3). Count positive: it first sends `0x0009` to the local L1 (task 6, destination `0x0ffff000`), takes the low byte of the integer reply as a signed number *p*, and sends `p <p> pwr d` to destination `0x1ffff000` with task 3 (word `0x1ffff003`). The destination word is `type << 28 | rack << 18 | bay << 12`, the rack field `0x3ff` and bay field `0x3f` meaning "no particular brick"; type 0 is this brick's L1 and type 1 the rack's L2. | established |
| The partition number in the L2 command comes only from the L1's reply to `0x0009`. The PROM-written scratch words and KLCONFIG's partition field are not read on this path. A failed query returns a negative error code (`-100`, `-103` or `-112` seen as the code paths), which is formatted as the number: the command text then reads `p -100 pwr d` and is sent anyway. | established |
| The count is built once per node at boot (`0xc000000000051764`): for every compact node it walks KLCONFIG boards of one class and adds one entry for each whose flag byte (board offset 9) has bit 2 clear. The board search is called with `0x31` but compares only the high nibble of the board's type byte (board offset 5), so the class is `0x30`; the count therefore includes every router-class board type, not only the plain router. A node whose node-info type field is `0xc000` takes its starting board from a PE-brick table lookup instead of its own KLCONFIG list; no model topology has one. So the kernel sends the L2 form exactly when KLCONFIG lists at least one such board, and the local form when it lists none. It never tests whether an L2 exists. | established (code); class `0x30` is the router class and flag bit 2 is the duplicate-board mark ("discovered twice, use one"), both from the published Linux IP27 `klconfig.h` board header (`KLCLASS_ROUTER`, `DUPLICATE_BOARD`; same offsets 5 and 9), inferred for the IP35 layout |
| Each power-off command and the partition query waits up to 2,000,000 time units (microseconds, inferred) for its reply; a timeout returns an error that the loop ignores. | established (constant); unit inferred |
| What an L2 answers to `p <p> pwr d`, and what ends the loop on a real machine (the L2 cutting power, which kills the loop's CPU), is not in the kernel. | unknown |

Runs on the model agree: topologies without a router (Origin 3200, Onyx 3000) took the local form and powered off; topologies with a router (Origin 3400, 3900, two-router and the Onyx 3400) sent only the L2 form (observed on the model; consistent with the code, not hardware evidence). A system that lists a router in KLCONFIG and has no L2 to accept the request to destination `0x1ffff003` never powers off under IRIX 6.5.30 (reading of the kernel code, observed on the model).

### Reboot: which resets the kernel writes

| Fact | Grade |
|---|---|
| Before waiting, the same routine stores its command word (`0x0ead0040` for reboot, `0x0ead0030` for restart, with `0x100` ORed in when the panic level is zero) into local block scratch 2 (`0x608010`) of every compact node of the kernel's image, through the node-named remote window, and waits 1 second. | established |
| If the kernel's reboot-on-panic word equals 2 it instead sends the L1 command `0x2001` ("reset") and returns. Otherwise each processor that reaches the loop writes **its own hub only**: network interface reset enable (`0x680010`) = 1 through the local form `0x9200000001680010`, then port reset (`0x680008`) = 6 (bit 1 port reset, bit 2 local reset) through `0x9200000001680008`, in `0xc000000000041534`. While the power-off flag is clear the loop above repeats that call every 3 seconds on every processor in it, so a node that survives the reset is reset again, and a node with several processors is written by each of them. The same two stores, made once, are the fallback when the L1 reset command fails. | established |
| No other kernel write to those two registers or to the remote form of them was found (a search of address constants and of literal-pool words; an address built another way would escape it). | inferred |
| The kernel's own router fence routine (`0xc00000000004314c`) only clears permit and reset-mask bits, for each port whose bit is clear in a per-router byte (read as ports that did not come up; the byte's meaning is inferred). It never sets one, so the kernel can only narrow what the PROM wrote. | established |

### Which processors reach the loop

Read in the same kernel image; routine addresses only. The reading is of the 6.5.30 IP35 build.

| Fact | Grade |
|---|---|
| A stop request (`0xc0000000002af460`, with the callers on the panic path, the shutdown path and the L1 version check) hands one routine to the common stop code at `0xc0000000002af52c`. Orderly reboot, halt, power-off (flag set first) and the two refused request kinds pass the reboot wrapper at `0xc0000000002afa98`; the plain boot request passes the wrapper at `0xc0000000000404c0` directly. | established |
| The common stop code logs `Power off started from CPU <n>` or `Reboot started from CPU <n>` (only when two or more CPUs are configured), runs the I/O halt hooks on the calling CPU, then cross-calls **every other CPU in the processor table** (any entry that is not -1) with a handler at `0xc0000000002af6bc`, and finally runs that handler on the calling CPU. The cross-call queues the request and sends a processor interrupt to the target. | established; the interrupt is the call to the send-interrupt routine at `0xc000000000060824`, the request queue is described by callee names only |
| The handler counts arrivals under a lock. Every CPU except the master (the CPU whose number equals the halfword at offset `0x428` of the pointer held at `0xc000000001645f88`) then runs the wrapper at once. The master waits for the count to reach zero, polling every 100 ms, or for about five clock-frequency counts of the hub clock at `0x9200000001030100` (the unit is the clock's own, inferred), then runs the wrapper too. | established (flow); unit inferred |
| After a panic the other CPUs wait in a loop at `0xc0000000002af314` that services cross-calls every 500 microseconds, so they take this cross-call as well. A CPU that cannot take the interrupt is not reached; only the master's timed wait covers it. | established |
| An orderly stop (no panic string) makes every CPU call the controller power-off command (`0x2005`) when the kernel's power-off-received word is set, and otherwise run the restart routine at `0xc000000000041240` with `0x0ead0030`. After a panic, a non-empty PROM variable named `rebound` decides alone (first character `y` means reboot, anything else stay); when it is empty or absent the kernel's reboot-on-panic word decides (non-zero means reboot, and a value of 2 is kept): for reboot every CPU runs `0xc000000000041240` with `0x0ead0040`; for stay the master logs `[Press reset to restart the machine.]` and waits for a reset, and every other CPU spins forever and never reaches the loop. The plain boot request (first row) also runs the loop with `0x0ead0040` on every CPU, with no panic. | established |
| So on an unpartitioned multi-node system **every node that has a CPU in the processor table** has its own hub written (`0x680010` = 1 then `0x680008` = 6) by each of its CPUs, the master's node from about 1 second and the others from about 4 seconds, repeated every 3 seconds, and local block scratch 2 (`0x608010`) of every node is written by every CPU. A node with no such CPU is not written. | established for each step; the sum follows from them |
| That the CPU named by the pointer at `0xc000000001645f88` and the CPU named by the halfword at `0xc00000000163d380` are the same processor is not shown by code; the two words are never compared. | inferred (same name, same role) |

What a partitioned reboot reaches. Everything in this paragraph past the first sentence is inferred from the rows above and the PROM fence rows earlier in this page and the network interface and router page. The master's hub resets (local-reset bit; the NI page's model ruling is that a local reset does not need the enable, which the public header does not state). Its port reset travels the one link to the neighbour. A neighbouring hub resets only if its reset enable is 1; the PROM sets that to 1 for hubs of the booting partition whose link mark is clear and to 0 otherwise, so a hub of another partition does not reset. A neighbouring router takes the reset only if its permit for the arrival port is set, and forwards it only through ports whose reset-mask bits allow it; the PROM clears the bits of every port toward another partition, a dangling port, or a router that does not pass resets. So the reach of the master's own write is the master's hub, the routers of its partition that permit its port, and the hubs of its partition behind them with enable 1, and not the other partition's hubs. Every other node of the partition that has an online CPU also gets the local writes from its own CPUs (see the table above), after about four seconds, so those hubs reset by their own write and not only because the link reset reaches them; a node's own writes need no enable. A hub of another partition is not written by this partition's kernel. Two points are unknown: whether a router that accepts a warm reset also loses its permit and mask registers (the router page's model policy says it does, which would drop the fences until the next PROM boot), and whether a router forwards the reset on the direction the working reading of its mask register assumes.

### Time of day and init's run-level change

An experiment with no time-of-day chip (single-user, date before 1970, `init 6` printing the run-level notice and nothing more for 7 minutes) was traced to the 6.5.30 `init` binary, not the kernel. `init` limits how fast it respawns a table entry whose action carries the respawn bit (`init` at `0x10004398`): the first respawn records the time and each respawn adds one to a count. Ten respawns are allowed; at the next attempt (the eleventh), if fewer than 120 seconds have passed since the recorded time, `init` prints "respawning too rapidly" and does not respawn, otherwise it clears the count, records the time and respawns. Every later attempt is skipped silently until 420 seconds (`0x1a4`) have passed since the recorded time, after which the count and time are reset and the entry respawns. The comparisons are signed subtractions of two `time()` results. A recorded time of 0 means "unset": the next attempt stores the current time (which is 0 again if the clock reads 0) and carries on. So a clock that sits at or near its epoch or does not advance keeps the difference under 120 or 420 and keeps suppressing respawns. **Grades:** the code and constants are established; that this limiter is what stalled the 7-minute run is inferred (the stall length equals 420 seconds); whether the guest clock advanced during the run is unknown. Other `time()` uses in `init` were read only for their immediate comparisons (a second, per-entry limiter at `0x10004808`, `0x10004f1c` and `0x10007d64`, and the utmp stamp at `0x100039c0`). The `init` waits for children and alarms use `alarm` and `pause`, which do not read the time of day in `init` itself.

### The `IS_KSEG2` assertion on a halted Origin 3400

The assertion text and line sit in the kernel's exception code; the failing check is in the TLB miss routine (`0xc00000000025618c`). From the console: assertion `IS_KSEG2(vaddr)`, line 3089, faulting address `0xc0000fc000000000`, return address `0xc0000000002564d4`. The routine forms `vaddr >= 0xc000000000000000` (the address-class bits) at its entry. When the per-processor word at `0xffffffffffffc020` is zero, it reaches `0xc000000000256330`, where an address below `0xc000000000000000` branches to the report at `0xc0000000002564c0`. An address at or above that class falls through to a compare against the 64-bit word at the global-pointer offset `+0xc68`, which holds `0xc0000fbe00000000` in the image (no store to it was found), and an address not below it branches to the same report, entering at `0xc0000000002564c4` because the report's first load sits in that branch's delay slot. The reported return address is the instruction after the report's call, which ties the console panic to this site. The faulting address is above `0xc0000fbe00000000`, so the second branch is the one that fired. With that per-processor word non-zero the routine takes other paths. Established: the branches, the word's initial value and the line number; inferred: that the word keeps its initial value at run time. A second word (`+0xdb0`, `0x3ffffffffd000000`) and a page-count variable belong to an earlier range check and are not on this path. No fix is proposed. Why a halted kernel (all but one CPU idle after power-off was refused) touches that address, and why that per-processor word is zero on the processor that faulted, are unknown.

### The kernel and a network link that fails after boot

| Fact | Grade |
|---|---|
| The kernel connects three network-interface error interrupts per node: level 126 for the node's own errors and levels 103 and 104 for a "Remote NI interrupt" (`0xc00000000005824c` sets them up). It has no link-up interrupt and no handler that re-reads the topology. | established for the connections; "no other" inferred from searching for callers |
| The handler for those interrupts (called with the node's own number, a description string and a flag, 1 for level 126 and 0 for the remote levels) reads the node's NI error word (offset `0x680100`). With a partition number above zero, an error bit in `0x001fffffff000000` is treated as another partition's reset: the kernel waits up to 1,000 times 200 microseconds for NI status bit 1 to set and clears the error word; the wait applies only when NI status bits 2:1 read 2. With the partition number zero, error bit 52 ("Detected a link reset") together with reset enable `0x680010` reading zero is tolerated; other error bits are not examined in that test. The message is "Detected a link reset due to other partition reset", and no write clears the error word, because the routine that would clear it returns at once when the partition number is not above zero. The handler does read the NI port error clear word (`0x680120`) twice; the public header defines that word as read-to-clear, so whether the interrupt then deasserts depends on a read effect that is inferred, not measured. The network interface page owns that answer. Anything else is fatal, **including an interrupt with no error bit set**. The second routine that reads the same words, run from every processor-interface, I/O-interface and bus error, decides slightly differently when no error bit is set; the network interface page records that one. | established |
| The fatal path masks interrupts, sets a node panic flag, prints the NI and router state, writes `Fatal NUMAlink error: NI error detected by %s NASID %d` to the error log and enters panic mode. For the remote interrupt (flag 0) the CPU then spins forever in the panic wait loop; for the node's own interrupt (flag 1) it logs `Fatal NUMAlink error.` and returns. The second routine named above, on its fatal path, also calls the protected-broadcast routine (`0xc000000000060c04`) with 103 and 104; this routine does not. | established; that the broadcast raises the remote levels is inferred from the matching numbers |
| In the linked IP35 kernel the partition-number routine (`0xc000000000496400`) returns 0, as do three related lookups; the partition-aware branches are therefore never taken in this image. What a partitioning build links in is read in the next subsection. | established for the stub |
| Link-level error counts are only accumulated (sampled every 100 ticks once `syssgi` enables it) and warned about; nothing acts on the link. A router is probed afresh only in the error dump after a fatal error (`0xc000000000051bb4`); router state is otherwise read at boot. No periodic rediscovery of routers or links was found. | established (counting); inferred (absence of rediscovery) |

From the code and not from hardware: a network link that drops after boot ends the IRIX 6.5.30 IP35 kernel in a fatal NUMAlink error unless the hub's NI error word has bit 52 ("link reset") set and reset enable `0x680010` reads zero. The hubs that survive a partition reset are the ones whose enable the PROM left at 0, so a link reset on purpose has to leave bit 52 of the survivors' NI error words set with their enables still 0, and what a read of the port error clear word does to the interrupt it asserted is part of the network interface contract. Whether the real hardware latches bit 52 on a reset the enable refuses is unknown; the tolerated rule only shows that IRIX expects it.

### A partitioning kernel and a link that fails after boot (2026-11-07)

Read from the IRIX 6.5.30 IP35 kernel image (SHA-256
`412a1aae553a348376bc30cacbaf65044de1745d30222f02ec5f88297dcb1dfa`) and the
partitioning object of the same boot set (SHA-256
`2a403e50ad5c03a93c26803bd925483db2f4178e4d0b1c0006448eb42be73bc3`, shipped
under two names with identical bytes), disassembled with relocations. Object
addresses below are `.text` offsets in that relocatable object; image
addresses are as in the rest of this page. The object was not read as part of
a linked image and nothing was run, so every value is the object's initial
data, not a run-time observation. Kernel messages carry a numeric level in the
low three bits of the first argument; the message routine's dispatch table
(`0xc0000000004cdc80`) sends 0 and 2 to the panic path, 1 to the alert prefix,
4 to the warning prefix, 5 to the notice prefix, 6 to a plain console print
and 7 to the debug print. Levels are given as numbers below.

**What a partitioning build is**

| Fact | Grade |
|---|---|
| The partitioning module is a separate pair of boot-set objects (partitioning, cross-partition messaging) with cluster and IP-over-cluster companions. The 6.5.22 module-selection files list the stub module as the alternative used only when the real module is not selected, so a partitioning kernel is the shipped kernel plus those objects, not a different base image. The 6.5.30 install tree used has the objects but not those selection files. | established for the objects; inferred that 6.5.30 selects them the same way |
| The base kernel keeps a one-word hook for a cross-partition bus-error handler (store at `0xc00000000005ec74`, dispatcher at `0xc00000000005ecfc`). With no handler registered the dispatcher prints a level 4 message "partition error handler not registered" and returns 3; with one registered it returns the handler's answer. The partitioning object registers its handler during initialisation (`0x2e24`). | established |
| The local partition number is one byte, initially -1, set once at initialisation (`0x2ddc`) from the PROM's global data area: the global data area is found through the node's own kldir slot 3, and a byte at offset `0x2b` of it is taken when the area's version halfword (offset 4) is 2 or more; with an older version the number is derived from a board record in KLCONFIG and written back at offset `0x28` with a level 5 message that names the version mismatch. A number outside 0 to 63 leaves the byte at -1 and the initialisation returns before registering the handler, starting the heartbeat or starting discovery. | established |
| The number 0 (an unpartitioned system) runs the whole initialisation, heartbeat included, but every network-error branch below tests "number greater than zero", so a partitioning kernel on an unpartitioned system takes the stub kernel's branches. | established |

**The network-error path with a partition number from 1 to 63**

The interrupts, their levels and their fatal path are the ones in the
subsection above; the number is read at each use, so the two routines below
change only when it is positive.

| Fact | Grade |
|---|---|
| The handler for the node's own and the remote network interrupts (`0xc000000000058ea0`) tests the NI port error word (`0x680100` through the remote window) against bits 52:24 first. If any is set and the partition number is positive it calls the link-wait routine for the node, reads the port error clear word (`0x680120`) into a kernel word, and returns without printing, without the panic flag and without the fatal log line. Bit 52 alone is no longer required, and the reset enable (`0x680010`) is not read. | established |
| The second routine, run from every processor-interface, I/O-interface and bus error (`0xc000000000058ba4`), does the same: any bit in 52:24 with a positive number calls the link-wait routine, reads the clear word into a kernel word, and returns "no fatal error". It prints neither "Detected a link reset" message in this case. | established |
| The link-wait routine (`0xc000000000058af4`) returns at once when the number is not positive. Otherwise: if NI status bits 2:1 read `10b` it polls status bit 1 every 200 microseconds, at most 1,000 times (200 ms), and leaves the loop either when the bit sets or when the count runs out, with no message in the second case. In both cases it then reads the clear word, writes 0 to the error word, and repeats read, mask (bits 51:24, then 52:24) and rewrite while the masked read is non-zero, at most three reads in all. Nothing here retries a link, resets a port or reads a router. | established |
| Error bits outside 52:24 (23:0 and 63:53) take the stub kernel's path unchanged **only when no bit in 52:24 is set**. If any bit in 52:24 is set the whole word is tolerated and cleared (the write of zero sits in a branch delay slot), so coexisting bits 23:0 and 63:53 are swallowed, not reported. The stub rule has the same shape for bit 52 with reset enable 0. The fatal path for the remaining bits is: the NI state and router state dump, the virtual-channel decode, the protected-broadcast to levels 103 and 104, and the fatal NUMAlink error. A partition number therefore widens the tolerated set from bit 52 with reset enable 0 to bits 52:24 with any enable, and changes nothing else. | established (object and image data; that a partitioning kernel composes this way in place is inferred) |
| After a tolerated error the node continues with its memory and I/O unchanged. Whether the port error word then stays clear depends on the hardware not setting it again while the link is down for longer than the 200 ms wait, which no code here checks. | established (no check); hardware behaviour unknown |

**Who decides a peer partition is gone**

The network interrupt never marks a partition dead. Liveness is a poll.

| Fact | Grade |
|---|---|
| A heartbeat routine (object `0x51e4`) is armed at initialisation with an interval of 2,000 (initial data of the object, in the units of the kernel's timeout call; the clock rate was not read, so seconds are not established) and re-arms itself at the end of each pass (`0x5408`). A once-per-second kernel routine (`0xc000000000067e60`) adds one to the local heartbeat counter published in the cross-partition variable block, and each heartbeat pass adds one as well. | established |
| Each pass visits partitions 1 to the highest known except its own whose state is "activating with heartbeat", "ready" or "activating" (states 5, 6 and 4 below). For each it reads three of the peer's published variables with a fault-tolerant remote copy: heartbeat counter, the peer's cross-partition state, and a membership mask of the peer's nodes. A failed read is a message at level 6 and a deactivation request: `Partition %d not responding: Access(HB)`, `Access(STATE)` or `Access(PM)`. A counter that has not moved since the last pass while the peer's state is not "stopped" (2), and the local state is not the first-heartbeat state, is `Timeout(HB)`; a peer in the first-heartbeat state that is polled more than 4 times (initial data) without becoming ready is `Timeout(AHB)`; a membership mask that reads zero once the partition is past its first heartbeat is `Removed(PM) 0x%x`. Each ends in a deactivation request. A mask that merely differs from the one recorded is reconciled node by node in a loop that was not traced. | established for the reads, messages and deactivation; inferred for the exact predicates (the branch structure was read, not every operand traced) |
| The partition states are numbered 1 idle, 2 activation requested, 3 waiting to activate, 4 activating, 5 activating with heartbeat, 6 ready, 7 deactivation requested, 8 deactivating (0 is invalid); the deactivation request moves 2, 3, 4, 5 and 6 to 7 (the jump table at object `.rodata` `0x1a0`), redirects any queued partition work to the teardown routine and wakes its waiters, ignores 1, 7 and 8, and a call on state 0 prints a level 0 message and so panics. | established |
| The teardown routine (`0x1878`) runs in the partition's kernel thread. It sets state 8; removes the partition from the shared membership variable; clears that partition's regions from PI0 and PI1 region present (`0x18` and `0x200018`) and local block region present (`0x604020`) of every node in the node table; clears the node-to-partition entries and calls the registered deactivation handlers (the cross-partition messaging object registers one, which marks the peer dead and closes its channels, inferred from the routine's name in the object's symbol table and its strings). Then for each cross-partition page registered to that partition it calls the page's error callback with reason 11 and releases it, waits for outstanding users to drain, and sets state 1. No step panics. | established for the stores and calls; inferred for what the messaging handler does |
| Cross-partition bus errors: the base kernel's processor and hub error classifiers (cached and uncached bus errors at `0xc00000000005da30` and `0xc00000000005d12c`, the hub read and write response-buffer errors) call the hook only when the faulting page carries the registered-page flag in its page record (`0xc00000000005ec7c`); they also look up the faulting node's partition number, and how that is combined with the flag was not followed. The registered handler (object `0x3790`) finds the page, runs its callback if one is set, or applies the poison rule already in the page-permit table above, and answers 0 to 3. With no registered page the classifier is expected to take its ordinary fatal path, but its return codes were not traced to a panic, and the hub classifier consults the hook only when the faulting node's partition differs from the local one (the stub returns 0 for every node, so it never does). What each answer value makes the classifier do was not followed. | established for the calls and the handler's structure; unknown for the answer values; inferred for the fatal path |

**How this differs from the stub and from an unpartitioned build**

| Situation | Link reset on the wire | Peer stops answering | Memory or I/O access to the peer fails |
|---|---|---|---|
| Stub kernel (the shipped image) | tolerated only for bit 52 with reset enable 0; message printed; the error word is not cleared | not examined | fatal bus error (inferred) |
| Partitioning kernel, number 0 | as the stub | heartbeat runs; no other partition is expected to exist | fatal bus error |
| Partitioning kernel, number 1 to 63 | any bit in 52:24; up to 200 ms wait; error word cleared; no message | heartbeat deactivates that partition (messages above); teardown revokes its region bits and fails its registered pages; the node keeps running | fatal unless the page is registered to the peer partition, in which case its callback runs (inferred; the panic itself was not traced) |

**What the code expects** (from the code, not from hardware): the
surviving hubs of a partition reset raise one or more of NI port error
bits 52:24, report NI status bit 1 again within 200 ms, and leave no sticky
error after the clear-word read; the peer's published heartbeat and state
variables must stay readable while it is running and fail with an access error
(not return stale data) while its hub is in reset; a partition that is gone for
good must not be addressed by anything but registered pages. The stub-kernel
rules in the previous subsection still decide what an unpartitioned guest
survives.

### A running node and a peer that restarts and renumbers (2026-11-07)

Same images. The question is what IRIX does when the numbering around it
changes while it runs.

| Fact | Grade |
|---|---|
| The kernel reads its own NASID, live, every time: one uncached 64-bit read of the local block identity word (`0x600000`) taking bits 39:32 (`0xc000000000041434`). It keeps no copy. About 100 call sites in about 70 routines use it: the processor-number lookup (`0xc00000000004e898`, which the message and print routines also call), the network, processor-interface and I/O error handlers, memory-error and directory helpers, the NMI dump, timers and LEDs. A second routine reads the region-size bits 47:46 of the same word at each use (`0xc000000000041460`; zero means fine directory mode). | established |
| Every table indexed by NASID in the kernel (NASID to compact node id at `0xc000000001646f00`, its reverse at `0xc000000001647000`, the processor records) is built once, at boot, by the node probe (`0xc00000000004648c`) from the PROM's node table; its only caller is the early machine initialisation (`0xc00000000004db08`). No other routine that fills them was found. | established for the sole caller; inferred for "no other writer" |
| No kernel code reads or writes the local block scratch 1 (`0x608008`), where the restarting PROM posts a peer's new number. A search of every address constant and every use of the kernel's pointer to the local block found no such access. The pointer's only users are the NASID read, the region-size read and the NMI dump. The kernel never writes its own identity word. | established for constants and the pointer's users; a computed address would escape the search |
| So a number posted to a running node's scratch 1 is invisible to IRIX, and nothing in the kernel connects a network or processor-interface interrupt to a change of node number. There is no handler for it, no re-read of the PROM's node table and no cross-partition message that announces a renumbering. | inferred from the two rows above |
| If something does rewrite the running hub's identity word, IRIX does not notice; the next uses see the new number. By the code: the processor-number lookup then finds no processor record for (new number, slice) and fails an assertion, and the assertion's own report goes through the console print routines, which call the same lookup; the network interrupt handler indexes the NI window of the new number, so it reads and clears another node's (or a missing node's) error word and cannot clear its own; the directory and memory helpers use the new region size. Remote addresses the kernel forms from its boot-time tables keep the old numbers. | inferred; no run |
| In a partitioning kernel the node-to-partition table (128 entries of 28 bytes, object data) is filled by a discovery pass (`0x1f6c`) started once from initialisation (`0x2e34`). It probes (object `0x1c34`) each NASID whose local routing-table entry (`0x681000` plus 8n) or global entry (`0x682000`) names a router exit port 1 to 8, plus its own. A probe reads 64 bytes from kldir slot 9 of that node (offset `0x2240` of the node; its first doubleword must equal the 8-byte tag `0x434d5f53505f5357`), then 16 bytes at the address that block names; a state of 1 to 4 is required. A failed read prints `NASID 0x%x partition[%d] no longer responding` (level 4), deactivates the partition the table had recorded for it and clears the entry; a block that does not check out clears the state; a changed state or partition number deactivates the old partition and records the new data; a node that reports state 4 has its region bit added to the partition's region mask, and an idle partition moves to "activation requested". The version test is the high byte of the block's first halfword equal to 1, and a partition number of 64 or more is treated as unassigned. | established |
| The discovery routine's only caller in the partitioning object is initialisation, and the probe's only caller is the discovery routine. The calls from the messaging object start partition threads by number (0 to 63), not the discovery pass. No routine that re-runs discovery, or moves a torn-down partition from idle back to "activation requested", was found. The activation routine (object `0x1344`) does nothing unless the partition's state is "waiting to activate"; a separate routine (object `0x2240`) prints `Spurious interrupt from partition: %d` (level 4) when called for a partition in the idle state, and its caller is a function pointer that was not identified. | established for the call structure inside the object; unknown for calls through function pointers and for what a returning peer must do to be activated again |
| For a restarting peer partition (not a renumbered running node): the survivor sees the peer's variables stop being readable or stop advancing, prints one of the heartbeat messages at level 6, deactivates and tears the partition down as above, and does not panic. When the peer returns with the same number it is picked up again only by a path not found here. | established for the survivor's reaction; unknown for re-admission |

**Answer** (does it panic, re-discover or ignore?). Object-data reads; composition in a linked kernel and the fatal outcomes are inferred. **Node-scoped reset of one C-brick of an unpartitioned pair is not safe for the running guest**: the code has no recovery hook for memory homed on the restarting node. It is safe only if the restarting node is a separate partition (inferred from the absence of a hook, read from code, not hardware). An unpartitioned
IRIX node, and a partitioned one for its own numbering, **ignores** a peer's
renumbering because it cannot see it: the number the restarting PROM posts to a peer is
in scratch 1 (local block page), which IRIX never reads. It
**does not re-discover** its own NASID or its node tables. It is **safe only
if the running hub's identity word is not changed**; if it is, the outcome is
undefined and, by the code, fatal at the next use of the NASID read (the
processor-number lookup, or the network error handler). A partitioning kernel
additionally **tears down** a peer partition whose variables stop answering,
without panicking, and has no found path to bring it back. What keeps a
restarting peer from taking down a running node is therefore three conditions,
none of them IRIX behaviour: the identity word of the running hub keeps its
node number and region size; the network error word stays inside the tolerated
set (bit 52 with enable 0 for the stub kernel, bits 52:24 for a positive
partition number); and no kernel access reaches memory or I/O homed on the
restarting node without a registered cross-partition page.

### The kernel and an I/O brick that is off at boot

| Fact | Grade |
|---|---|
| The kernel does not probe the link to find an I/O brick. It builds the crossbow vertex of a node from the KLCONFIG board the PROM left (`0xc0000000000737b4`, `0xc000000000072f34`). If the PROM listed no crossbow board for a hub the loop ends silently and nothing is attached below that hub. | established for these routines; that the PROM leaves no board when the brick is down is the PROM's behaviour, not read here |
| The kernel's base-I/O checks log and, by this reading, continue when the base I/O vertices are missing: a message that no base-I/O console vertex is set is logged at message level 4 and the routine returns; two assertions on the base-I/O crossbow and bridge vertices print `assertion failed cpu %d: ...` and the registers and return. | inferred (no panic call on the path read; the debugger word and the fatality of level 4 in every configuration were not followed) |
| If the PROM listed the crossbow but its link is dead when the kernel runs, the first access is the crossbow attach (`0xc000000000097fe0`), whose reads of the crossbow's registers have no fault guard in the routine or in the presence check at `0xc0000000000987a0`. The I/O-interface error handler (`0xc00000000005b17c`) logs `Hub %d to Xtalk Link failed` with a reason and continues. What the processor's bus-error path does for a kernel read of a dead widget was not followed. | established (the handler); **unknown** whether the kernel panics or continues for a dead crossbow that is listed in KLCONFIG |

A C-brick whose I/O brick is off produces a KLCONFIG with no crossbow board only if the PROM's discovery finds it absent; a KLCONFIG that lists the crossbow while its link is dead is an untested case (unknown whether the kernel continues).

## Unknowns and what would settle them

| Unknown | Evidence so far | What would settle it |
|---|---|---|
| Partition record format and its consumer | The PROM's reader and reply check are read (partition-record fetch section). On the model the PROM sends request code 1 and applies a one-integer reply as the partition number (observed section). The L2's reply is read (code 1, one 36-byte segment, partition number in the second descriptor; L2 page). The record's content beyond that integer and the expected chunk after a `0x3001` start (the model accepts both second-segment forms) are not established. | the PROM request's code halfword, or a capture of the bulk exchange; a trace of `partdb` in use |
| Whether the PROM's dispatcher runs the handler at `0x1fc1adec` (the `0x1006` sender outside the fetch path) during a boot, and what value it sends | The handler and its checks are read; the handler table walker and the value from `0x1fc03ad4` are not. | the dispatcher's walk over the handler table traced to a boot-time event; a boot capture showing a `0x1006` with no preceding fetch |
| The `0x000b` field as the `partmgr` path | The guide ties `partmgr` to `partdb enable`. | the L1 image's handler for `partdb`, or an L1 trace |
| Physical effect of fences and of NI reset enable | The PROM writes them as above; the router and NI page own the registers. | a router or Bedrock register document; a partition reset on real hardware (named only) |
| Whether any reset other than the node's own clears local block scratch 1 | The reset-space mark depends on scratch 1 surviving a peer partition's reset. The PROM clears it itself at reset entry. Fences and reset enable 0 keep the peer's reset from reaching the node, so the register is never reset; that is the whole of the evidence (inferred). | a Bedrock reset specification; a register read on a real partitioned machine (named only) |
| What a router does when a reset arrives on a link: whether it resets itself, forwards the reset to other links, and whether its scratch registers clear | The header names the reset-OK and remote reset mask fields and the PROM writes them; no routine read says what the router does with them. The router's scratch registers are not needed to clear or to survive by any routine read. | a router register document; a register read after a reset on a real machine (named only) |
| Whether the other entry points of the reset vector region (`0x1fc01bac`, `0x1fc01c3c`, `0x1fc01cf0`) skip the scratch writes | The straight-line path and its one branch are read. | further disassembly of those entries |
| What discovery does with a hub whose scratch 0 reads all ones | The branch exists and was not followed. | disassembly of that branch |
| Whether the second caller of the router setup and NASID calculation, in a function reached only through a table of handler pointers, runs on any boot path | The call sites were read; the table's users were not. | disassembly of the table's callers |
| The headless hub's neighbour vote | The message and the remote write were read; the vote was not. | disassembly of the headless vote |
| The NASID assignment loop | The listing filters on the ID; the loop was not read. | disassembly of the assignment loop |
| Meaning of hub flag bit 31, which excludes a hub from the KLCONFIG partition write | Set on paths of the headless-node initialisation and the router-configuration step. | disassembly of those paths |
| Which bits of a protection field are CPU and which I/O protection | IRIX writes whole 16-bit fields; the public macro disagrees with IRIX's layout. | a Bedrock memory/directory specification |
| What the hardware does with a BTE poison-mode copy | IRIX issues mode word `0x110` with a zero destination. | owned by the I/O interface page's unknowns |
| Whether partition 2's IRIX prints anything when partition 1 resets, and what triggers "Spurious message intr, likely partition reboot" | The handler's text and addresses are read; its trigger and the partitioned-kernel silent path are read only in outline. | tracing the message-interrupt handler; a console capture of a partitioned reboot |
| LLAddr `0x0ead0030` as a restart request | Only an analogy with local block scratch 2's encoding. | the code that reads LLAddr back after the conflict path |
| What a rack L2 answers to the kernel's `p <p> pwr d` and whether any kernel path ends the halt loop other than power loss | The loop, destination words and the router-count rule are read; the reply is not used by the kernel. | an L2 capture or the L2 firmware's command handler |
| Whether a router that accepts a warm reset keeps its permit and reset-mask registers | The router page models a full reset (model policy, not a hardware fact); the PROM redoes the fences each boot. | the router ASIC specification or a register read after a port reset on a machine (named only) |
| What a running Origin 3200 C-brick does when its restarting peer's PROM posts a NASID into its scratch 1 and renumbers around it | The restarting PROM keeps the running hub in its table with partition ID 0, outside the reset space, and runs NASID calculation and distribution over it (reset-enable section above). IRIX side, read 2026-11-07: the kernel never reads scratch 1, reads its own number live from the identity word and keeps boot-time NASID tables (the renumbering subsection above). Whether the numbers agree depends on which brick was master at power-on. | whether the restarting PROM writes a running hub's identity word, not only its scratch 1 (a PROM trace of the distribution step against a hub that is not in reset, or a model run that resets one C-brick under a running guest; neither done) |
| Whether real hardware accepts a restart of one C-brick of an unpartitioned pair while the other runs | The PROM path above runs to completion in the listing; no source read says the configuration is supported, and the L2 page records the L2 `reset` as acting on a whole partition. | a service guide statement or an L2/L1 reading of what `reset` on one brick of a pair does; the architecture guide only says the L1 link propagates resets between the pair |
| What the PROM expects from hub offsets `0x8000` and `0xc000` of the processor interface (a model run logged hundreds of thousands of reads and eight writes of 1 to each while the PROM's slave processors sat in their wait loop) | The processor interface sheet and the published SN1 and SN0 `hubpi.h` headers name no register at either offset; the headers' only `0x8000` is an error-bit mask. The log shows polling reads and one write of 1 per processor. | the PROM's slave-loop code, found by tracing the program counter of those reads; a different unit's offset reached through the interface window is also possible |
| Why the time-of-day stall lasts as long as it does, and why a halted kernel touches an address at or above `0xc0000fbe00000000` with a zero per-processor word | See the time-of-day and assertion subsections. | a trace of `time()` results in the stalled `init`; the kernel's run-time values of those two words in the halted kernel |
| Whether the master named by the cross-call handler (`0xc000000001645f88`) and the one named by the reset loop (`0xc00000000163d380`) are the same processor | Two different words; neither is compared with the other in the code read. | the runtime values of both on a booted kernel |
| What the kernel does when a kernel read of a dead crossbow's registers fails | The attach and presence-check reads have no guard; the I/O handler logs and continues; the bus-error classifier was not followed. | the classifier's branch for a kernel-mode uncached read error, or a run with a dead crossbow in KLCONFIG |
| Whether a read of NI port error clear deasserts the NI error interrupt (processor-interface pending 1 bit 62) after a tolerated link reset, given that the handler and dispatch write nothing else and no storm guard was found | Public header access classes (read-to-clear; pending 1 bit 62 only reflects the NI); the kernel's handler and dispatch actions, read from the image. Inferred, not measured. | a Bedrock NI and processor-interface specification, or a trace of a real node taking a link reset |
| Whether NI port error bit 52 latches when a link reset is refused because reset enable is 0, and whether the surviving hub's NI port status bit 1 drops, and for how long, while the other end resets | The kernel tolerates bit 52 with the enable 0 and accepts status bits 1:0 both zero in that situation; it polls bit 1 for up to 1,000 times 200 microseconds only on an image with a positive partition number, which the held kernel never has. Inferred IRIX expectation; hardware behaviour unknown. | a two-node trace with the enable cleared on one node |
| What a partitioning IRIX build does in the link-error handler | Read 2026-11-07 (partitioning subsection above): with a partition number from 1 to 63 any NI error bit in 52:24 is tolerated after a wait of up to 200 ms; liveness of the peer is a separate heartbeat poll. | the hardware effect of that wait (NI status bit 1 behaviour on a real partition reset), and a linked partitioning kernel to confirm the object's behaviour in place |
| What re-runs peer discovery or re-admits a torn-down partition in a partitioning build | The discovery pass is started once from initialisation; no other caller of it or of the probe was found in the partitioning object. | the messaging object's activation path and the function-pointer calls into the partitioning object, or a run that resets a peer partition and brings it back |
| What each answer value of the cross-partition bus-error handler makes the classifier do | The handler returns 0 to 3; the classifier's use was not followed. | the classifier's branches after the call |
| What the PROM does after electing a partition master that has no base I/O | The election prints a warning; the continuation was not followed. | disassembly of the code after the warning, or a run with a C-brick that has no I-brick |
| What sets a hub's scratch 1 bit 12 (the "has a base I/O" input) | The conversion to flag bit 20 is read; no store that sets bit 12 was found among the flag-word writers. | the writer of that bit, found by tracing the local I/O discovery |
| What the L2 returns to the BASEIO PROM's environment request, and whether it is the same record the CPU PROM fetches | Same destination word; request body carries the partition ID; reply format read as name and value strings. | an L2 image's handler or a capture with `AutoPROMVars` set to 1 |
| What reads NVRAM offset `0x46f` after a partition reboot | The kernel writes it; the checksum skips it. The Origin 200 PROM environment page records the byte as a restart-reason byte. | the PROM reader of that offset |
| Whether the restore's single saved copy is the whole mechanism for an I-brick moved between partitions | Code read; purpose inferred. | a run with one store under two partition IDs |

