# IP35 PROM 6.210: the router flag word, the partition fence step, and what a reset leaves behind

How the Origin 3000-family PROM marks routers it has already seen, which hubs it lets a network reset reach, what a node reset
writes, and which scratch registers a reset keeps. Image: `SGI Version 6.210` IP35 CPU PROM, unpacked segment `ip35prom`
(sha256 `554924380189a03a...`, load address `0x1fc00000`; the whole-image sha256 is `d74b4b7e...`). Labels as in
[AGENTS.md](../../AGENTS.md). Each fact says whether this page's author re-read the code ("re-read") or took the address and
reading from an earlier independent disassembly of the same image ("earlier reading", inferred for anything beyond the quoted
instructions). Nothing was run.

## The router flag word (halfword at `+0x26` of a router record)

| Bits | Meaning | Where | Grade |
|---|---|---|---|
| 1:0 | MetaRouter and repeat-router role | see [router role flags](prom-router-role-flags.md) | established |
| 2 | The router was already booted when discovery read it: bit 63 of the router's scratch 0 (register `0x100`) was set. Only then does the same routine take the router's number from scratch 0 bits 62:56 plus the protection register's bits 11:8 shifted left 7, into the halfword at `+0x22` | `0x1fc2674c` to `0x1fc26790` | established (re-read) |
| 3 | Set by a later pass on routers at a given distance from the master, held in a byte at `+0xc1` | `0x1fc5a658`, `0x1fc5a6b8` | setter established (earlier reading); meaning unknown |
| 7:4 | Visit state: 0 new, 1 queued, 2 done (the value `0x20`). Discovery sets 1 when it queues a router and 2 when all its ports are explored; the number walk clears the field on every router, gives its first router 1, sets 1 on each neighbour it reaches and 2 after it has processed a router, and takes another branch for a router whose state is not 1 | `0x1fc27068`, `0x1fc26f28` (discovery); `0x1fc235f4` to `0x1fc23624`, `0x1fc23cac`, `0x1fc23bc8`, test `0x1fc2392c` (walk) | values and setters established (earlier reading); "queued" for `0x1fc27068` inferred from its position |
| 11:8 | Walk distance from the master's router: 15 at walk reset, 0 on the first router, parent plus 1 on a neighbour | `0x1fc23604`, `0x1fc2361c`, `0x1fc23984`, `0x1fc23cac` | established (earlier reading) |
| 14:12 | Tree depth | `0x1fc5c4a0` | established (earlier reading) |

The graph dump prints `SPACE=NON-RESET` when bit 2 is set and `SPACE=RESET` otherwise, and `METAID=` the number shifted right 7. So a
router whose scratch 0 already has bit 63 set shows flag word `0x24` (bit 2, value 4, plus visit state 2 in bits 7:4, value `0x20`), `NON-RESET` and the
number the earlier boot gave it; the first two are one fact, not two (inferred from the dump's tests).

## The fence step: which hubs get reset enable 1 or 0

The only PROM code that writes a hub's network-interface reset enable (`+0x680010`) after node numbers are assigned is the fence
step, entered at `0x1fc5ab38` (call at `0x1fc616b8`; re-read). It runs after the "Changing node ID" step and the partition check. For each
table entry that is a hub it requires flag bit 28 of the word at entry `+0x24` clear (`lui 0x1000` test at `0x1fc5acb4`) and the partition-ID
byte at entry `+0x28` equal to the master's (`0x1fc5acc8`); a hub failing either test is not written. It then reads bit 1 of the entry's
link mark (byte `+0x33`, `0x1fc5acd4`) and stores **0 when the mark is set** (`0x1fc5acf0`) and **1 when it is clear** (`0x1fc5ad3c`),
through the remote-register form with the entry's node number. Established (re-read). It does not test the headless mark, so a headless hub
inside the reset space is written too.

- **The link mark** comes from one routine (`0x1fc52be0`; earlier reading): no neighbour recorded sets it; a hub neighbour clears it when the two
  partition-ID bytes are equal and otherwise sets it; a router neighbour clears it when the router's partition field (entry `+0xc1`) equals the hub's ID,
  and a router with a different field sets it, except when its field is `0xff` and a helper (`0x1fc52b58`) reports a shared router.
- **End states, inferred by applying those rules** (not run): unpartitioned, two hubs, link up at discovery: both reset enables end at 1; a hub whose
  link was down at discovery gets 0. Two partitions with one hub each behind one router: the hub whose ID equals the router's partition field (the lower ID, by the router vote) ends at 1 and the other
  at 0; if the higher-ID partition boots alone first its own hub can end at 1 and later be skipped, so the result depends on boot order. Two hubs joined without a router and different IDs: both 0.
- **Every boot writes 1 first.** The PROM also stores 1 to the hub's own reset enable at hub initialisation (`0x1fc67724`; re-read), and the PROM's
  reboot routine and the kernel store 1 to their own hub just before their port-reset write. So a 0 left by the fence step matters only for a reset that arrives
  over the link from elsewhere, not for a hub resetting itself (the consequence is inferred).

## A CPU hub outside the reset space with partition ID 0 (earlier reading, inferred beyond the quoted tests)

A hub whose entry has flag bit 28 set (outside the reset space) is skipped by global-master and partition-master selection (`0x1fc5ef34`, `0x1fc5ef3c`),
by both numbered global barriers (`0x1fc5eb4c`, `0x1fc5eb54`, `0x1fc5ec0c`, `0x1fc5ec14`), by the wait for peers to finish discovery (`0x1fc5f4a0` to
`0x1fc5f4ac`), by the headless pass (`0x1fc61040` to `0x1fc6104c`), by the list of NASIDs in the partition (`0x1fc5bf84`) and by the fence step's reset-enable write.
It is **not** skipped by NASID work: the offset loop (`0x1fc60eec`), the number walk (`0x1fc5df74`) and the distribution loop (`0x1fc5cd20`) visit it. The
partition check returns "valid" for it (`0x1fc5b048` to `0x1fc5afbc`) and cannot return a conflict. A restarting C-brick whose peer keeps running is therefore elected global
master and partition master of ID 0 on its own, without printing "No other nodes present" (that text needs fewer than two table entries, `0x1fc5ee7c`), and writes 1 to its own reset
enable (neighbour ID 0 equals its own). Running-node behaviour when its scratch 1 is rewritten by the restarter is unknown.

## What a node reset writes, and what survives

- **The PROM's `reset` command** (string "Resetting the system..." at image offset `0x77ff0`; routine at `0x1fc642b8`, earlier reading) writes reset enable `0x680010` = 1, then port reset
  `0x680008` = `0x6`, to its own hub only, and touches no router register. `reset all` (after "This will reset ALL partitions, OK? [n]", offset `0x77fb0`) first writes
  `0x680010` = 1 on every hub and sets bits 7:0 of every router's protection configuration and `0xff` to every router's eight reset masks, then runs the same node reset.
- **The kernel's restart** stores its request word to scratch 2 of every node and then calls a routine (`0xc000000000041534`, earlier reading) that writes reset enable 1 and port reset 6, the same two stores.
  Which nodes a reset reaches beyond the issuing hub is unknown (see [Bedrock reset notes](../../devices/bedrock/README.md)).
- **The reset vector** writes local-block scratch 0 (`+0x608000`) to all ones (`0x1fc007d4`) and scratch 1 (`+0x608008`) to zero (`0x1fc007ec`; both re-read). It then reads scratch 2,
  clears bits 43:28 and 2:0, sets bits 2:0 to 7 and writes it back (`0x1fc00804` to `0x1fc00828`; re-read), so bits 63:44 and 27:3 (which carry the kernel's restart-request field
  in bits 27:16) are kept. It reads scratch 2 again at `0x1fc00c2c`; bits 27:16 equal to `0x0ead` with bit 8 set take another path (`0x1fc00f14`), and "*** Skipping diags as requested by kernel"
  (offset `0x70568`) prints when a saved flag is set (earlier reading; that the flag is the one from scratch 2 is inferred).
- **What survives, for a model.** Scratch 2 surviving a node's own reset is a software contract (established that the kernel and PROM rely on it; the hardware property is inferred). Scratch 0 and 1 are
  rewritten by the PROM whatever they held, so their hardware behaviour cannot be told from the PROM (unknown). A peer partition's reset never reaches a hub outside the resetting partition if its fences and
  reset enable 0 block it, so that hub's scratch registers keep their values (inferred: the arrangement is established, the blocking is expected by software and by the Origin 2000 PROM manual). Router scratch
  registers inside the resetting partition: unknown; nothing read needs them to clear or survive.
- **What prints.** The resetting partition prints "Resetting the system..." from the POD `reset`, then its normal boot output: the discovery table with the other partition's hubs marked `SPACE=NON-RESET`,
  "Checking partitioning information", and "Erecting partition fences ... DONE" (strings at `0x7cc28` and `0x7cc90`). The running partition's PROM prints nothing. Its kernel prints nothing from the error
  handler when it has a partition ID, and without one prints "Detected a link reset due to other partition reset NASID n" once per arriving link-reset error that finds reset enable 0
  ([the Bedrock page](../../devices/bedrock/README.md) gives the handler's tests).
