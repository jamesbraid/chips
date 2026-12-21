# IP35 PROM 6.210: the router flag word, the partition fence step, and what a reset leaves behind

How the Origin 3000-family PROM marks routers it has already seen, which hubs it lets a network reset reach, what a node reset
writes, and which scratch registers a reset keeps. Image: `SGI Version 6.210` IP35 CPU PROM, unpacked segment `ip35prom`
(sha256 `554924380189a03a...`, load address `0x1fc00000`; the whole-image sha256 is `d74b4b7e...`). Labels as in
[AGENTS.md](../../../AGENTS.md). Each fact says whether this page's author re-read the code ("re-read") or took the address and
reading from a prior independent disassembly of the same image ("prior disassembly", inferred for anything beyond the quoted
instructions). Nothing was run.

## The router flag word (halfword at `+0x26` of a router record)

| Bits | Meaning | Where | Grade |
|---|---|---|---|
| 1:0 | MetaRouter and repeat-router role | see [router role flags](prom-router-role-flags.md) | established |
| 2 | The router was already booted when discovery read it: bit 63 of the router's scratch 0 (register `0x100`) was set. Only then does the same routine take the router's number from scratch 0 bits 62:56 plus the protection register's bits 11:8 shifted left 7, into the halfword at `+0x22` | `0x1fc2674c` to `0x1fc26790` | established (re-read) |
| 3 | Set by a later pass on routers at a given distance from the master, held in a byte at `+0xc1` | `0x1fc5a658`, `0x1fc5a6b8` | setter established (prior disassembly); meaning unknown |
| 7:4 | Visit state: 0 new, 1 queued, 2 done (the value `0x20`). Discovery sets 1 when it queues a router and 2 when all its ports are explored; the number walk clears the field on every router, gives its first router 1, sets 1 on each neighbour it reaches and 2 after it has processed a router, and takes another branch for a router whose state is not 1 | `0x1fc27068`, `0x1fc26f28` (discovery); `0x1fc235f4` to `0x1fc23624`, `0x1fc23cac`, `0x1fc23bc8`, test `0x1fc2392c` (walk) | values and setters established (prior disassembly); "queued" for `0x1fc27068` inferred from its position |
| 11:8 | Walk distance from the master's router: 15 at walk reset, 0 on the first router, parent plus 1 on a neighbour | `0x1fc23604`, `0x1fc2361c`, `0x1fc23984`, `0x1fc23cac` | established (prior disassembly) |
| 14:12 | Tree depth | `0x1fc5c4a0` | established (prior disassembly) |

The graph dump prints `SPACE=NON-RESET` when bit 2 is set and `SPACE=RESET` otherwise, and `METAID=` the number shifted right 7. So a
router whose scratch 0 already has bit 63 set shows flag word `0x24` (bit 2, value 4, plus visit state 2 in bits 7:4, value `0x20`), `NON-RESET` and the
number the earlier boot gave it; the first two are one fact, not two (inferred from the dump's tests).

More sites around the flag word (software expectation, IP35 PROM 6.210; a replay shows the dump text, not the hardware):

| Address | What is there |
|---|---|
| `0x1fc25784` | The router discovery routine reads scratch 0 (`0x100`) at its top; the bit 63 test that sets flag bit 2 is at `0x1fc2674c`. |
| `0x1fc5a588` | The pass in which bit 3 is set (`0x1fc5a658`, `0x1fc5a6b8`); the meaning of bit 3 is unknown. |
| `0x1fc5a92c`, `0x1fc5ada0`, `0x1fc5adf4` | Three later tests of bit 2. The last one drops a link to a booted neighbour router; whether any ran in the replayed runs was not determined (all eight of the second router's links stayed connected in the post-number dump, so the link drop did not apply). |
| `0x1fc236b4` to `0x1fc23774`, `0x1fc238e0` to `0x1fc23e0c` | The number walk's test of a router's existing number and the branch that keeps it or sets a new one. |
| `0x1fc5e2d4` to `0x1fc5e2ec`, `0x1fc5e2f4` to `0x1fc5e300` | The dump prints `METAID=` the number shifted right 7 and the number, and `SPACE=NON-RESET` or `SPACE=RESET` from bit 2. |
| `0x1fc5d1f8` to `0x1fc5d214` | The only store found that builds a router scratch 0 value with bit 63: the router programming routine, which runs after the numbers exist and writes the number masked to 7 bits. So a router that reads back already booted with a number the calculation did not produce was programmed by an earlier boot or master (inferred from the read, not observed). |

## The fence step: which hubs get reset enable 1 or 0

The only PROM code that writes a hub's network-interface reset enable (`+0x680010`) after node numbers are assigned is the fence
step, entered at `0x1fc5ab38` (call at `0x1fc616b8`; re-read). It runs after the "Changing node ID" step and the partition check. For each
table entry that is a hub it requires flag bit 28 of the word at entry `+0x24` clear (`lui 0x1000` test at `0x1fc5acb4`) and the partition-ID
byte at entry `+0x28` equal to the master's (`0x1fc5acc8`); a hub failing either test is not written. It then reads bit 1 of the entry's
link mark (byte `+0x33`, `0x1fc5acd4`) and stores **0 when the mark is set** (`0x1fc5acf0`) and **1 when it is clear** (`0x1fc5ad3c`),
through the remote-register form with the entry's node number. Established (re-read). It does not test the headless mark, so a headless hub
inside the reset space is written too.

- **The link mark** comes from one routine (`0x1fc52be0`; prior disassembly): no neighbour recorded sets it; a hub neighbour clears it when the two
  partition-ID bytes are equal and otherwise sets it; a router neighbour clears it when the router's partition field (entry `+0xc1`) equals the hub's ID,
  and a router with a different field sets it, except when its field is `0xff` and a helper (`0x1fc52b58`) reports a shared router.
- **End states, inferred by applying those rules** (not run): unpartitioned, two hubs, link up at discovery: both reset enables end at 1; a hub whose
  link was down at discovery gets 0. Two partitions with one hub each behind one router: the hub whose ID equals the router's partition field (the lower ID, by the router vote) ends at 1 and the other
  at 0; if the higher-ID partition boots alone first its own hub can end at 1 and later be skipped, so the result depends on boot order. Two hubs joined without a router and different IDs: both 0.
- **Every boot writes 1 first.** The PROM also stores 1 to the hub's own reset enable at hub initialisation (`0x1fc67724`; re-read), and the PROM's
  reboot routine and the kernel store 1 to their own hub just before their port-reset write. So a 0 left by the fence step matters only for a reset that arrives
  over the link from elsewhere, not for a hub resetting itself (the consequence is inferred).

## A CPU hub outside the reset space with partition ID 0 (prior disassembly, inferred beyond the quoted tests)

A hub whose entry has flag bit 28 set (outside the reset space) is skipped by global-master and partition-master selection (`0x1fc5ef34`, `0x1fc5ef3c`),
by both numbered global barriers (`0x1fc5eb4c`, `0x1fc5eb54`, `0x1fc5ec0c`, `0x1fc5ec14`), by the wait for peers to finish discovery (`0x1fc5f4a0` to
`0x1fc5f4ac`), by the headless pass (`0x1fc61040` to `0x1fc6104c`), by the list of NASIDs in the partition (`0x1fc5bf84`) and by the fence step's reset-enable write.
It is **not** skipped by NASID work: the offset loop (`0x1fc60eec`), the number walk (`0x1fc5df74`) and the distribution loop (`0x1fc5cd20`) visit it. The
partition check returns "valid" for it (`0x1fc5b048` to `0x1fc5afbc`) and cannot return a conflict. A restarting C-brick whose peer keeps running is therefore elected global
master and partition master of ID 0 on its own, without printing "No other nodes present" (that text needs fewer than two table entries, `0x1fc5ee7c`), and writes 1 to its own reset
enable (neighbour ID 0 equals its own). Running-node behaviour when its scratch 1 is rewritten by the restarter is unknown.

## What a node reset writes, and what survives

- **The PROM's `reset` command** (string "Resetting the system..." at image offset `0x77ff0`; routine at `0x1fc642b8`, prior disassembly) writes reset enable `0x680010` = 1, then port reset
  `0x680008` = `0x6`, to its own hub only, and touches no router register. `reset all` (after "This will reset ALL partitions, OK? [n]", offset `0x77fb0`) first writes
  `0x680010` = 1 on every hub and sets bits 7:0 of every router's protection configuration and `0xff` to every router's eight reset masks, then runs the same node reset.
- **The kernel's restart** stores its request word to scratch 2 of every node and then calls a routine (`0xc000000000041534`, prior disassembly) that writes reset enable 1 and port reset 6, the same two stores.
  Which nodes a reset reaches beyond the issuing hub is unknown (see [Bedrock reset notes](../../../devices/bedrock/README.md)).
- **The reset vector** writes local-block scratch 0 (`+0x608000`) to all ones (`0x1fc007d4`) and scratch 1 (`+0x608008`) to zero (`0x1fc007ec`; both re-read). It then reads scratch 2,
  clears bits 43:28 and 2:0, sets bits 2:0 to 7 and writes it back (`0x1fc00804` to `0x1fc00828`; re-read), so bits 63:44 and 27:3 (which carry the kernel's restart-request field
  in bits 27:16) are kept. It reads scratch 2 again at `0x1fc00c2c`; bits 27:16 equal to `0x0ead` with bit 8 set take another path (`0x1fc00f14`), and "*** Skipping diags as requested by kernel"
  (offset `0x70568`) prints when a saved flag is set (prior disassembly; that the flag is the one from scratch 2 is inferred).
- **What survives, for a model.** Scratch 2 surviving a node's own reset is a software contract (established that the kernel and PROM rely on it; the hardware property is inferred). Scratch 0 and 1 are
  rewritten by the PROM whatever they held, so their hardware behaviour cannot be told from the PROM (unknown). A peer partition's reset never reaches a hub outside the resetting partition if its fences and
  reset enable 0 block it, so that hub's scratch registers keep their values (inferred: the arrangement is established, the blocking is expected by software and by the Origin 2000 PROM manual). Router scratch
  registers inside the resetting partition: unknown; nothing read needs them to clear or survive.
- **What prints.** The resetting partition prints "Resetting the system..." from the POD `reset`, then its normal boot output: the discovery table with the other partition's hubs marked `SPACE=NON-RESET`,
  "Checking partitioning information", and "Erecting partition fences ... DONE" (strings at `0x7cc28` and `0x7cc90`). The running partition's PROM prints nothing. Its kernel prints nothing from the error
  handler when it has a partition ID, and without one prints "Detected a link reset due to other partition reset NASID n" once per arriving link-reset error that finds reset enable 0
  ([the Bedrock page](../../../devices/bedrock/README.md) gives the handler's tests).

## Master election and its console lines (prior disassembly unless marked)

- **Selection.** Both elections run one routine, called once for the global master and once for the partition master. Candidates are CPU-bearing hubs inside the reset
  space (flag bit 28 clear, tests at `0x1fc5ef34` and `0x1fc5ef3c`); for the partition master the hub's partition ID must also equal the caller's. A hub scores
  (flag bit 20) + 2 x (flag bit 21): bit 20 is "has a base I/O", bit 21 "named by the master variable" (the `GlobalMaster` setting). The highest score wins and
  ties go to the lower nonzero module number. The global master sets bit 0 of its own flag word and the partition master sets bit 9 (II scratch 0 bit 9 on that
  hub), both including the one-node case. There is no partition filter in the global election or in the barriers, so one global master exists across partitions.
  Inferred for the meaning of bits 20 and 21 (from the two warnings below).
- **The lines.** `No other nodes present; becoming %s master` (image offset `0x6f0b0`) prints when the table holds fewer than two entries (`0x1fc5ee7c`); `%s master NIC is 0x%lx`
  (`0x6f0f8`) and then `Global master is entry %d, NIC 0x%lx, %S` (`0x70bc0`) or `Partition master is %S` (`0x71058`) print otherwise, so with two or more objects the extra
  "master NIC is" line appears. `Partition master is` prints only when the partition master's ID is nonzero. A choice made by flag bit 21 prints
  `*** Partition master %S selected by GlobalMaster variable`, a choice without bit 20 `*** Partition master %S does not have a baseio`, and `*** Giving up global master status` exists at
  `0x70690`. Strings re-read; the print conditions are from the prior disassembly.
- **The path text.** `%S` takes a hardware-graph path. The image holds the pieces `rack/` (`0x7df40`) and `/bay/` (`0x7df48`), and model runs print `/hw/rack/001/bay/04`; the module text `001c04`
  is the separate `%M` form used by lines such as "Bedrock Rev: ... Module: %d (%M)". Which form a real console shows for `%S` has no capture here (inferred).
- **The router number field.** The meta ID of a router is assigned only by the number walk of the elected master. A router the PROM has not numbered keeps -1 ("*** metaid(%d)==-1!" at
  `0x6f2c0`), so a second PROM that is not the master leaves -1; both -1 and 0 are consistent with the code, and which one a router shows depends on whether it was already numbered when the PROM
  read it (flag bit 2 above, which reads router scratch 0 bit 63). Inferred from those two sites; the number walk's own tests were not re-read here.
- **The partition check** ("Checking partitioning information", string `0x7cc28`) returns "no partition information" when every hub has ID 0 and none is outside the reset space, "valid" when any hub has a nonzero ID
  or any is outside, and "conflict" when an in-space, non-headless hub with ID above 0 shares its ID byte with an outside hub. A pass sets bit 25 of the boot-flag doubleword (kept in floating-point register 0),
  runs the boundary pass, selects the partition master, and prints the table again after partitioning; only the partition master's lead processor erects fences (prior disassembly, inferred beyond the quoted tests).
  The router vote that fills each router's partition field: the lowest ID held by at least two distinct voters, so a router shared by two partitions with one hub each takes the lower ID (prior disassembly; the timing of
  when both IDs are published is inferred).

## A router shared by two partitions: who fences it, and with what mask

Answers: which partition fences a router that two partitions both reach, what the router's protection and reset-mask registers end up holding, and where the
"outside the reset space" mark comes from. PROM 6.210, re-read in the image unless marked.

- **The router's partition field (entry `+0xc1`)** is filled by the vote routine `0x1fc52e98` before the fence step. It lists the router's neighbours sorted by partition ID, one
  entry per distinct neighbour (equal ID and equal 8-byte identity count once; the insert helper is `0x1fc52e08`, the compare `0x1fc52784`). An ordinary router counts only its hub neighbours
  (their ID at entry `+0x28`); which neighbours count for a meta router, a repeater or a levelled tree depends on the role flags and a tree-level word (`0x1fc52f38` to `0x1fc52f88`) and was not worked through. The result:
  1. an ID held by two or more entries wins, even when a lower ID is held once (the scan at `0x1fc52fc8` stops at the first adjacent equal pair);
  2. with no ID held twice, the lowest ID in the list wins (`0x1fc53044` returns the head of the sorted list);
  3. if a second, different ID is also held twice, an ordinary router keeps the lower of the two, and a meta router (flag bit 0) gets `0xff`, "owned by nobody" (`0x1fc5304c`).

  So a router with one hub of partition 1 and one hub of partition 2 takes ID 1; a router with two hubs of partition 2 and one of partition 1 takes ID 2. Established.
- **Only the partition that owns the router fences it.** The fence step (`0x1fc5ab38`) compares each router's field with the partition ID of the master that is running it (`0x1fc5ac50`
  to `0x1fc5ac54`) and skips every other router, so the other partition's PROM writes nothing to a shared router. A router whose field is `0xff` is fenced by nobody. Established. The other
  partition's hubs behind that router are protected only by their own reset enable (above).
- **The mask.** For an owned router the step builds a port mask F: bit k is 1 when the link mark (bit 1 of byte `+0x43 + 16k` of the router entry) is set. The mark routine for routers
  is `0x1fc52c74`: an empty port is marked; a hub neighbour is marked when its partition ID differs from the router's field; a router neighbour is marked when its field differs, unless the
  shared-router helper `0x1fc52b58` finds a hub outside the reset space with the router's ID (then it is not marked); anything else is not marked. Established. The step then calls the router
  fence helper `0x1fc528dc` twice with route set 0 (the master's own route to that router), mask select `0xff` and both register groups (argument 3): once to fence F
  (clear bits F in the router's protection configuration, register `0x10`, and in each of the eight per-port reset masks at port block `+0x18`), then to un-fence the rest (set bits `~F & 0xff` in the same registers). The helper takes the router's lock
  first (vector read of register `0x518` until it reads free, then write 0 to `0x118` to release) and works on bits 7:0 only. The end state is therefore **`~F & 0xff` in the protection configuration and in all eight reset masks**: bit k set
  means the port keeps accepting a reset from the far end. Established for the code; that bit k is router port k+1 (reset-ok bit L-1 for port L) is inferred from the helper's port-block formula `((p & 0xe) << 15) | ((p & 1) << 11) | 0x18` with p = k + 2.
- **Example** (two C-bricks sharing one router, one hub on router port 2 for each partition, as in a two-partition Origin 3200-style rig): the owner of the router, partition 1 (the lower ID by rule 2),
  has F = `0xfd` (every port marked except port 2, the bit-1 position of its own hub), so the router ends with `0x02` in the protection configuration and all eight reset masks. Partition 2 writes nothing to the router. Inferred
  (rules applied to the topology, not run).
- **Flag bit 28 (outside the reset space)** comes from the hub's local-block scratch 1: bit 38 set at discovery time means a PROM already ran on that hub since its last reset, so the hub is
  outside this boot's reset space; the router counterpart is bit 63 of the router's scratch register 0 (flag bit 2 above). The scratch-1 mapping rests on a prior independent decode of the table builder and was not re-read here: **inferred**. The router half is re-read (`0x1fc2674c`).
- **Where a hub outside the reset space gets its partition ID:** from its own scratch 0 bits 55:48, which its PROM filled from the system controller's reply to request `0x0009` (the partition number), and which the discovering PROM reads back by vector read of scratch 0 (`0x608000`).
  Inferred from that decode; the vote and the fence step use that byte (entry `+0x28`) and nothing else.
- **IRIX 6.5.7, SN0 (Origin 2000), for comparison.** The Origin 2000 PROM source fences with the same primitive (clear the reset-ok bit in the router's protection configuration, then the reset mask of each port, under the router scratch
  lock), but it picks a router's partition differently: meta routers get partition 0, any other router the partition of its first non-headless hub neighbour in port order. Software expectation for the SN0 generation only; do not apply to the IP35 PROM.

## II scratch 0 bit 9, and what IRIX writes for cross-partition pages

- **Bit 9 of II scratch 0 (`+0x400150` in the I/O interface, reached at `+0x1400150` through the local alias) marks the partition master; bit 0 marks the global master.** The election routine ORs `0x1` (`0x1fc5f044`) into the
  winning hub's own doubleword for the global master and `0x200` (`0x1fc5f0b4`) for the partition master, once per election, including the one-node case. Established for the two stores; that the doubleword is the I/O interface scratch register is established by the lead-test page.
  The Origin 2000 firmware used bit 7 for the partition master, not bit 9 (the SN0 header lists global master 0, I/O disable 1, IOC3 present 2, ELSC present 3, processor A alive 4, B alive 5, display taken 6, partition master 7): a different PROM generation, so the two layouts must not be mixed.
- **Whether anything clears it later:** not checked (only the two ORs were located). Unknown; a search of the PROM for stores to `+0x1400150` would settle it.
- **The PROM writes no cell firewall.** Another project's search of the 6.210 image's address constants found no store to the processor-interface CPU-protect, I/O-protect or region-present registers, the local-block permission registers or the memory/directory current-cell register; this page did not repeat that search, so it is **inferred**. Access then follows each register's reset value ([Bedrock local block](../../../devices/bedrock_lb/README.md), [memory/directory](../../../devices/bedrock_md/README.md)).
- **What the shipped IRIX kernels do.** The IP27 and IP35 6.5.30 kernels link stubs for every cross-partition entry point (`part_*`, `xpc_init`); the 8-byte ones just return and the 0x20-byte ones panic with their own name, and no kernel store to a firewall register exists in them
  ([census](../../../devices/hub/runtime-address-decode-changes.md)). Established for the stubs. The real objects are the optional partitioning product's `partition_part.o` and `xpc_part.o` (the `eoe.sw.partition` subsystem, linked in as `partition.o` and `xpc.o`). The 6.5.30 pair is in the reference root under `IP35/usr/cpu/sysgen/IP35boot/` ([routine readings](../../kernel/ip35/readings/IP35-partition.o.md)), and the 6.5.22 pair is on the 6.5.22 overlay disc. Neither pair has been searched here for stores to a firewall register, so what the real objects write is unknown.
- **What IRIX 6.5.7 does on SN0 (the source covers only that generation; software expectation for IP35).** For each node it writes the processor interface CPU-protect and I/O-protect registers and the memory/directory I/O-protect and hub-special-protect registers with a region mask of its own partition; marks every page's permission in
  the directory (premium directory: read-write in both the processor and I/O fields for permitted regions, none otherwise; standard directory: the same in the single field); and turns on I/O protection in the memory configuration on premium nodes. To withdraw a page it reads each cache line exclusive, removes the permission, reads the line again and then looks at the
  directory state: shared, exclusive, poisoned and unowned are accepted; the busy-shared, busy-exclusive and wait states are re-read every microsecond up to 100 times and then the line is set poisoned; any other state is a panic. Established for the SN0 source. Another project's datasheet records the same sequence for the IP35 partitioning objects (register offsets `0x780000` current-cell, `0x604000/10/20` local block, PI `+0x00/0x10/0x18` and `+0xe8`);
  it was not re-verified here, so for IP35 it stays a **software expectation** from another project's reading.

## Short answers: what a reset reaches, the reset-enable values, and a CPU hub outside the reset space

- **Which nodes a local reset plus port reset reaches.** The PROM's `reset` and the kernel's restart write only their own hub: reset enable `0x680010` = 1, then port reset `0x680008` = 6 (above). What else resets is decided in hardware by three gates in
  series: the issuer's own port-reset bits, each router's protection configuration and per-port reset mask (a cleared bit stops a reset arriving on that port), and the far hub's reset enable. The fence step above sets the router bits so that only the
  fenced partition's links stop it, and sets each hub's enable to 0 when its link mark is set. No IP35 capture shows a remote hub resetting from another hub's port reset, so the reach itself is **unknown**; the Origin 2000 generation shows the model
  the PROM relies on. There, a port reset sends a warm reset out of the link (`NPR_PORTRESET`, bit 7), a local reset resets the whole hub (`NPR_LOCALRESET`, bit 0), a link reset is bit 1, the far hub accepts the warm reset only if its `NI_PROTECTION` reset-ok bit (bit 0) is set, and
  the IRIX 6.5.7 partition tools reach each other node of a partition by writing that node's own port reset (port reset and local reset together) through the remote hub window, not by one broadcast. Software expectation for IP35; established for the SN0 source.
- **Reset enable after node-number assignment.** After the fence step, in an unpartitioned two-node system with both links up at discovery, both hubs hold 1 (each hub also wrote 1 to itself at start-up, `0x1fc67724`). In a two-partition system the master of each partition
  writes only hubs of its own partition ID that are inside its reset space: a hub whose link mark is set (its router neighbour carries another partition's field, or its link was down) gets 0, an unmarked hub gets 1. Two single-hub partitions on one shared router: the hub whose ID
  equals the router's field (the lower ID) ends at 1 and the other at 0; with boot order reversed the later partition can rewrite its own hub only, so the result depends on boot order. Inferred by applying the code (not run).
- **A CPU hub outside its reset space with partition ID 0** (one C-brick of an unpartitioned Origin 3200 restarted while the other runs): discovery keeps it in the table with flag bit 28 set and ID 0, treats it as valid for the partition check, skips it for both master elections, both global barriers, the wait for peers, the headless pass and the reset-enable write,
  and still visits it for node numbers (section above). The restarting C-brick elects itself global and partition master and prints no "No other nodes present" line. Inferred beyond the quoted tests (prior disassembly).
- **Whether the far hub's link drops when the near end resets, and whether network-interface port-error bit 52 latches on a reset the router refuses:** **unknown**. The kernel's handler for bit 52 (link reset received) is known ([Bedrock page](../../../devices/bedrock/README.md)), but nothing held shows when the bit sets, whether a reset blocked at a router
  still reaches the far port's error register, or what the far hub's link status reads while the other end resets. Settled by a capture of the far hub's error and status registers (network interface offsets near `0x680000`) across a refused reset on a real Origin 3000 pair, or by the router's own manual for its reset-mask behaviour. On the Origin 2000 generation the error bit for a received link reset is bit 37 of the port error register, not 52.
