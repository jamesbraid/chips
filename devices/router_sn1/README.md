# SN1 network router: port block, local routing table and remote reset mask

Port-relative positions from the public Linux v2.5.0 SN router header: the port block base, the 128-entry local routing
table, the global and meta table positions and the remote reset mask. Positions are the header's (established as header
positions); what the hardware does with a table value is not stated by the header.

Also called: the SN1 router header map, `RR_LOCAL_TABLE`, `RR_RESET_MASK`, router port block.

Router behaviour, not just offsets, is on shared pages: [the Router behaviour page](../router/behaviour.md) for reset
state, routing-table encoding, fences, errors and the PROM's bring-up, and [the Router census](../router/README.md) for
how a vector access reaches each register. This page is the register unit's front page; the rows below send each
question to the page that answers it.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers) |
| reset values | [registers.md](registers.md#registers), where the SN1 resets are unknown ([the per-link reset masks](#per-link-reset-masks-power-up-value) carry an inferred `0xff`); the [Router reset state](../router/behaviour.md#reset-state) defaults are the IP27 router's and are not shown to transfer |
| bring-up sequence | [Reads during discovery](#reads-during-discovery-established) and [Writes during router setup](#writes-during-router-setup-established), from the IP35 PROM; the [shared bring-up](../router/behaviour.md#bring-up-as-the-prom-performs-it) is the IP27 PROM's |
| interrupts | Unknown: whether the router has an interrupt or error pin toward a Hub; no held software reads one and polling is all that is seen ([Link state](../router/behaviour.md#link-state)); would be settled by an SGI router specification or a capture of a router port error with no poll in flight |
| DMA and descriptor formats | Not applicable: the router forwards packets and holds no descriptors or DMA engine |
| byte order | [Revision, byte order and wiring](../router/behaviour.md#revision-byte-order-and-wiring) |
| error behaviour | [Errors and counters](../router/behaviour.md#errors-and-counters) |
| timing and ordering | [Reads during discovery](#reads-during-discovery-established) and [Writes during router setup](#writes-during-router-setup-established) give the order; no latency is held |
| revision differences | [Port block addressing](../router/README.md#port-block-addressing-established-per-build-the-two-builds-differ) |
| software expectations | [What the PROM and kernel do with this router](#what-the-prom-and-the-kernel-do-with-this-router) |
| pixel formats and arithmetic | Not applicable: the router carries packets, never pixel data |
| algorithms | [What a table entry holds](../../platforms/ip35/metarouter-route-and-roles.md#what-a-table-entry-holds-and-how-it-is-used-established) for the IP35 PROM's fill; [Routing-table entries and lookup](../router/behaviour.md#routing-table-entries-and-lookup) is the IP27 rule (modulo 6), not SN1's |
| errata and driver workarounds | [Parameters](../router/behaviour.md#parameters), an IP27 reading; no SN1 workaround is held |
| board wiring | Unknown: no held source maps the module's eight connectors to register links 1 to 8; the [router_origin2000 boards](../router_origin2000/README.md#boards) are the Origin 2000 chip's; would be settled by a wiring table for the NUMAlink module or a PROM log from a cabled module that names its ports |

Checklist: complete

## What the PROM and the kernel do with this router

Sources: disassembly of the IP35 PROM 6.210 payload (SHA-256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`) and of the IRIX 6.5.30 IP35 kernel image (SHA-256 `8404e226a649c622ebefe452a234566d74cbb81e802d793f22acdcbab518b9a8`, held as `6.5.30/miniroot/unix.IP35`), plus the public Linux history `v2.5.0` (`381ab1f538162eb985c9244aa7d56e54315881ab`) `include/asm-ia64/sn/sn1/router.h` for names and offsets. A PROM address is `0xc00000001fc` plus the payload offset, given as the low 32 bits. Everything read from the images is established; none of it is a measurement of a router. The header names and offsets used below (status, error, protection configuration, JBus control, scratch, barrier, reset mask, routing tables) were also checked against the pinned `linux-2.4.37` and `linux-2.5.40` copies of `include/asm-ia64/sn/router.h`, which agree with each other on them; that copy is one line off the v2.5.0 line numbers quoted here, so the v2.5.0 file itself was not re-read. Link `L` runs 1 to 8 and `P(L) = (((L + 1) & 0xe) << 15) | (((L + 1) & 1) << 11)`. Every routine read accesses router registers as whole 64-bit words through the vector read and write helpers (PROM `0x1fc5875c`, `0x1fc58714`; kernel `0xc0000000000427ec`, `0xc00000000004281c`); the helpers' own transfer width was not read, so the 64-bit width itself is established. The router lock, reset masks and protection configuration order are on [the Router behaviour page](../router/behaviour.md#reset-fences).

### Reads during discovery (established)

Discovery reads each router by vector route, in this order, after the identity step below:

| Read | Offset | Use |
|---|---|---|
| 1 | `0x600000` (status alias) | Bits 27:12 are the chip identifier: `0x3017` takes the router path, `0x3012` the node (Bedrock) path; anything else prints `discover_object: unknown chip ID, path=..., status=...` and drops the object. |
| 2 | `0x50` (`RR_JBUS_CONTROL`) | Bits 21:20 (inside the position field, bits 23:20) are inverted and kept as the router's two position bits; bits 23:22 are not used. |
| 3 | `0x108` (scratch 1) | The low 16 bits are kept as the module identifier. |
| 4 | `P(L)+0x8`, `L` = 1 to 8 | Each link error word is stored (the read loop spans `0x1fc26684` to `0x1fc266bc`, links 1 to 8; established, PROM 6.210); nothing on the boot path tests it. |
| 5 | `0x10` (protection configuration) | Used to mark ports to fence. A failed read prints `discover_router: vector_read failed path = ...` and the register is treated as zero. |

A failed read 2, 3 or 4 prints `discover_router: could not read 0x... error reg: <text>` and the routine fails; the table entry is allocated and partly filled before those reads, so whether it still counts in "Found N objects" is unknown. Link state comes from the status word of read 1. The word tested for bit 63 and bits 62:56 is scratch 0 read before the others: bit 63 (the booted flag) sets a flag, bits 62:56 feed the router's local identifier and its low 16 bits are the key that matches the router to an existing table entry.

**Identity caching.** The first step reads scratch 0 (`0x100`) and stops if its low 48 bits are nonzero (mask `0x0000ffffffffffff` built at `0x1fc257b8`, test at `0x1fc257e4` to `0x1fc257e8`; IP35 PROM 6.210, instructions read). If they are zero it takes the router lock (read `0x518`), rereads `0x100`, writes `0x108` with its low 16 bits replaced by the module identifier, reads and writes `0x28` (global parameters 1) with bits 11:8 (age rate) set to 7 and the rest as read, gets the router's number from its L1 (see below), ORs that number into scratch 0 and keeps the old bits 63:48 (the earlier "without bit 63" reading is not in the instructions), and releases the lock by writing 0 to `0x118`. A failed NIC read prints `Warning: Unable to read router NIC ... using random number.`

The skip test covers the low 48 bits, not the low 16, so a router whose cached number sits in bits 47:0 is never re-identified. The number written back comes from `0x1fc24ef0`, which sends a request to the router's L1, converts the reply string to a 64-bit number and stores it through its third argument (the failure message calls it the router NIC; the R-brick page reads it as the L1 serial). `0x1fc25a08` to `0x1fc25a2c` ORs that whole value into scratch 0 over a mask that keeps only the old bits 63:48, so a value wider than 48 bits spills into bits 63:48 (established for the instructions; the conversion routine `0x1fc42e30` was not read).

**Link state.** A port is up when status bit `35 + 2L` is set. The reset-failed bit `34 + 2L` is not tested by discovery or by the route-programming helper, so link code 3 (not used) counts as up like code 2, and codes 0 (went down) and 1 (reset failed) look the same to the PROM. These are the only two sites that test link bits: inferred, from a search of the listing for the shift idiom. Down ports print nothing during discovery and are marked as fence candidates; up ports are followed by reading the neighbour's status through the port. The discovery-table dump prints `UP` or `DN` and `FE` or `NF` per port, and `Not connected` when there is no neighbour. What a real router returns for a cabled, an uncabled and a failed port is unknown.

### Error and status registers as the code needs them

Offsets and fields are the public header's, and the SHub 1 PROM's [NUMAlink 3 register table](../router_nl3/README.md) for the same part number repeats the field positions. The header gives no reset value and no width exception for any register here, so every reset below is unknown unless stated.

| Offset | Register | Fields | What the PROM and kernel require |
|---|---|---|---|
| `0x0` (alias `0x600000`) | status and revision | 55:52 ingress port; two bits per link at `34+2L` with the up flag at `35+2L` (0 went down, 1 reset failed, 2 up, 3 not used); 35:32 local errors (32 tail error, 33 bad vector, 34 stuck bit, 35 single-bit error); 31:28 chip revision; 27:12 chip identifier; 11:1 manufacturer | The `rstat` command and the kernel probe both reject a destination whose bits 27:12 are not `0x3017` (compare at `0x1fc16914`). Both treat codes 2 and 3 as up; the kernel probe tells code 0 from code 1, the PROM does not. |
| `P(L)+0x8` | link error status | 38 power not applied from source; 37 output port deadlocked; 36 warm reset received; 35 link reset received; 34 sender shut down at the retry limit; 33 receiver FIFO overflow; 32 packet for an illegal port; 31:28 deadlock timeout bits; 27:24 receiver tail timeout bits; 23:16 retry count; 15:8 check-bit error count; 7:0 sequence-number error count | Counts must not rise by themselves: the link diagnostic marks a link bad when a count rises by 6 or more across 64 scratch reads (compares at `0x1fc253ac`, `0x1fc254c4`, `0x1fc2559c`, `0x1fc255b8`). |
| `P(L)+0x88` | error read-and-clear alias | same fields | `rstat` reads this alias, not `+0x8` (`0x1fc16a14`); kernel port initialisation reads it once per link and discards the value (`0xc000000000042f6c`). That a read clears is inferred from the command's help text ("Dmp/clr") and the header's "Read/clear errors"; whether every field clears or only the counts is unknown. |
| `P(L)+0x20`, `+0x28` | histograms 0 and 1 | two 32-bit buckets per word, bucket n in word n>>1, high half for odd n | `rstat` reads then writes 0 to both (`0x1fc16a34`, `0x1fc16a54`, `0x1fc16b04`, `0x1fc16b20`); kernel port initialisation writes 0 (`0xc000000000042f4c`, `0xc000000000042f5c`). A write of 0 must leave both reading 0. |
| `P(L)+0x30`, `+0x38` | histogram clear aliases | | Not accessed by any routine read. |
| `P(L)+0x0` | port parameters | 20 histogram enable; 19:18 histogram select (0 age, 1 utilisation, 2 queue) | Kernel port initialisation clears bits 19:18, sets bits 20 and 18 (utilisation) and writes it back (`0xc000000000042f10` to `0xc000000000042f38`); the rest must read back what was written. |
| `0x100` to `0x120` | scratch 0 to 4 | 64, 64, 64, 1, 1 bits; aliases `0x500` to `0x520` | The PROM uses scratch 3's alias `0x518` as a lock. |
| `0x8`, `P(L)+0x10` | port reset, channel test | | Not accessed by any routine read; the header's positions are in the table under "Header registers no PROM or kernel routine touches". |

Only the routines named here were checked for these registers; the whole PROM and kernel were not searched for other users.

**Revision value (inferred).** Status bits 31:28 carry the chip revision (public header). The IP27 router, a different chip, keeps its revision in bits 7:4 ([router behaviour](../router/behaviour.md#revision-byte-order-and-wiring)), so that is no evidence for this field; no IP35 routine read shows the kernel reading 31:28. A published Origin 300 inventory (Nekochan forum archive thread 16727514, re-read) prints `ROUTER in Module 001c12/Slot 0: Revision 1: Active Ports [1,4,5,7,8]` and, in a later listing of the same module, `[1,4,5,6,7,8]`, so 1 is the value software reports for the fitted router (established). The port list is consistent with the kernel building its active ports from the up flags of the status word (established for the print; inferred for the path); which physical cable is which port is unknown. That is a label the inventory tool prints, not a silicon revision, and no document names the ASIC revision. Other values are unknown; a router specification, or a status read from another router, would settle them.

**Counter decode.** The PROM's decoder of a link error word matches the header: seven flags (bits 38 to 32), two four-bit timeout fields, retry count, check-bit count and sequence-number count. It prints a line for each non-zero field and runs only from the error dump after an exception or diagnostic failure, not from normal discovery, which reads and stores the eight words without comparing them.

**Link-error diagnostic (not run at boot).** The routine at `0x1fc25088` is called from discovery at `0x1fc266f8`; it returns at once in mode 2, which is the mode on the observed model boot path (inferred). In other modes, per router link it reads the status (bits 55:52 are the ingress link) and that link's error word keeping the check-bit count, reads the neighbour's counters (a node neighbour's port-error register, or a router neighbour's error word for the facing link), reads scratch 0 sixty-four times through the link, rereads both counts and marks the link bad if either rose by 6 or more. It therefore needs idle counters that do not rise and a plain error-word read with no side effect. A failure passes fault code `0xce` to the fault reporter (`0x1fc253e4`, `0x1fc254fc`, `0x1fc25510`, `0x1fc2561c`), then discovery prints `*** SHOWED ERRORS:` (`0x1fc26704`) and `From port %d on /hw/router/module/%M` and `To port %d on /hw/router/module/%M`. Discovery stores each link's `+0x8` word 16 bytes apart in the router's table entry (`0x1fc26684` to `0x1fc266bc`). Two debug lines, "saving error info" and "running diags", print only when a flag word is set; where it comes from is unknown. The fault-text table has "Rtr saw too many link errors." and "Reset propagation error." (payload offsets `0x86ed8`, `0x86dd8`); which fault code selects which is unknown.

### Per-link reset masks: power-up value

`P(L)+0x18` (remote reset mask, bits 7:0 one per link) and the protection configuration `0x10` bits 7:0 (reset-OK per link) are described with the fences on the Router behaviour page. The header names "all eight bits" `RRM_RESETOK_ALL` with value `0xff` (line 634, through `ALL_PORTS` at line 47) and gives no reset value.

- The PROM's `reset all` command, after the operator confirms "This will reset ALL partitions" (`0x1fc38c8c`), visits every entry of its discovery table. For a hub it writes 1 to `0x680010` (`0x1fc38d90` to `0x1fc38da8`); for a router it reads `0x10`, writes it back with bits 7:0 all set, then writes each of the eight masks with the whole word `0xff` (`0x1fc38db4` to `0x1fc38e30`), and only then prints "Resetting the system..." and runs the node reset. Established; the hardware's acceptance of `0xff` is inferred.
- The same command without `all` goes straight to "Resetting the system..." (`0x1fc38d6c`) and the node reset routine at `0x1fc642b8` (reset enable 1, then `0x6` to port reset): a partition reset touches no router register from the PROM.
- The kernel's router initialisation (fence routine `0xc00000000004314c`, called at `0xc000000000043864`) reads `0x10`, builds its port mask from the status up flags (`0xc000000000043810` to `0xc000000000043830`), clears the bit of each absent link in `0x10`, and for each present link reads its `+0x18`, clears the bits of absent links and writes it back. It never sets a bit. So a present link's own bit must already be set when the kernel reads it: on a system the PROM did not partition, by the power-up value or by a writer not found here (the only writers found are the PROM's partition fence loop and `reset all`).
- The Origin200/2000 IP27 PROM Technical Reference (`108-0170-001`, printed pp. 4-27 and 4-12) says that at power-up there are no partitions and a reset propagates through the whole CrayLink network, with reset barriers put in later. The Origin 2000 router is a different chip, so this supports the inference below only by family resemblance.
- The fence mask `0xe1` printed by the stock PROM on a model of an Origin 3400 is explained equally by a power-up `0x10` of `0xff` with discovery marking the four uncabled ports, and by a power-up of 0 corrected by the boundary pass: it does not discriminate.

Power-up value of `P(L)+0x18` and of `0x10` bits 7:0: unknown; inferred `0xff` for connected links. The state after the PROM's fence and clear passes does not depend on it. A model that resets them to zero contradicts the inference, which stays harmless only while the router model does not use these bits to decide whether a reset passes.

### Link-counter output

Three consumers print link counters; none prints at an ordinary boot.

**The PROM's `rstat VEC` command (established).** Help text "Dmp/clr rtr stat: rstat VEC" is at payload offset `0x75bb8` (command name at `0x75bb0`, table entry at `0x13f798`); a published Origin 350 console capture lists the same line in its POD command listing, and the Origin200/2000 PROM Technical Reference (printed p. 4-20) describes the command for the Origin 2000. No capture of its output is held. The routine at `0x1fc16b64` prints "Not implemented on IP34 platform" when bits 15:12 of a board identification word equal 4, otherwise it calls the worker at `0x1fc168d4`; that the table entry reaches this routine is inferred (the table's index scheme was not decoded). The worker:

1. Reads register 0 of the addressed device (`0x1fc168fc`); a negative result prints "Network vector read error: <text>" and stops.
2. If bits 27:12 are not `0x3017`, prints "Destination must be a router." and stops.
3. Prints "Router local status: 0x%lx" with status bits 35:32 alone (0 to `0xf`).
4. Prints the heading `Port llp Oflw bdDir dedTO tailTO retry cb_err sn_err  Bkt3  Bkt2  Bkt1  Bkt0`.
5. For each link 1 to 8, down links included, reads `+0x88`, `+0x20`, `+0x28` in that order (`0x1fc16a14`, `0x1fc16a34`, `0x1fc16a54`); any failed read prints the vector read error and stops. It prints one line (format at payload offset `0x893c0`), then writes 0 to `+0x20` and `+0x28` (`0x1fc16b04`, `0x1fc16b20`).

The line shows the port number, `llp` (the two-bit link status code, one hex digit), `Oflw` (error bit 33), `bdDir` (bit 32, the illegal-port flag), `dedTO` (bits 31:28), `tailTO` (bits 27:24), `retry` (23:16, decimal), `cb_err` (15:8), `sn_err` (7:0), then the four histogram buckets in hex, bucket 3 first (the high half of histogram 1; bucket 0 is the low half of histogram 0). Error bits 38 to 34 are not printed. Reading `+0x88` makes the command report and clear the counts; a router returning zero there prints a table of zeros and no failure.

**The PROM's router error dump (established apart from addresses).** The decoder at `0x1fc06ee0` prints numbered lines for each flag and non-zero field: "1: Port %d: Power not applied from source", "2: ... Output port deadlocked", "3: ... Received warm reset", "4: ... Received link reset", "5: ... Sender shutdown after reaching max-retry limit", "6: ... Receiver FIFO overflow", "7: ... Received packet for illegal port", "8: ... Deadlock timeout bits = 0x%x", "9: ... Receiver tail timeout bits = 0x%x", "10: ... Retry count = %d", "11: ... Checkbit error count = %d", "12: ... Sequence number error count = %d". The routine at `0x1fc0a64c` (called from `0x1fc1205c`) calls it at `0x1fc0a81c` after "ROUTER signalled following errors." (`0x1fc0a70c`), once per non-zero saved link word, preceded by "ROUTER Port %d: Error status register : 0x%lx". A saved word with its top bit set is reported as "ROUTER port %d: Vector read error : %s". The words come from a saved copy in memory, eight per router; which routine saves them was not traced.

**The IRIX 6.5.30 kernel (established).**
- Router state print (`0xc000000000043e5c`, worker `0xc000000000043c64`): reached only from the fatal NUMAlink error path (`0xc000000000058f84`, `0xc000000000058fd0`). It prints "ROUTER ERROR STATE:", reads register 0, prints status bits 32 to 35 as "24: Local tail error", "25: Bad vector", "26: Stuck bit", "27: Single bit error", then per link in the port mask "Port %d LINK FAILED" (code 0), "Port %d LINK DIDN'T COME OUT OF RESET" (code 1) or "%d: Port %d Link working" (codes 2 and 3). It reads each present link's `+0x8` and prints the same twelve lines as the PROM, after masking the word to bits 33:0 (`0xc000000000043e28`), so flags 1 to 5 are never printed here.
- Saved-error show (`0xc00000000005775c`, called from `0xc000000000054444`): prints "ROUTER signalled following errors.", then per link with a non-zero saved word "ROUTER Port %d: Error status register : 0x%lx" and the decoder on the unmasked word; a negative saved word prints "ROUTER port %d: Vector read error : %s".
- Port initialisation (`0xc000000000042edc`, called for all eight links at `0xc000000000043834`, then the fence routine): per link, enable utilisation histograms, write 0 to both histograms, read `+0x88` once. It is the kernel's only clear of the counts. A user device routine reselects the histogram and captures statistics (`0xc000000000042220`, `0xc000000000042268`), reading the four buckets per link and deriving ratios against bucket 3 (inferred, divisions at `0xc000000000042ae0` to `0xc000000000042b10`); whether a user tool prints them was not checked.
- Probe messages to the boot log: "Probe encountered bad link at vec 0x%x ; continuing...", "could not read router id at vec 0x%x", "Link %d at vec 0x%x rtr nic 0x%x went down during probing", a failed protection-configuration read, "Local router probe failed" and "Failed Router Link Summary" (`0xc000000000051598` to `0xc000000000051c88`). The per-port classifier (`0xc000000000051374`) reads `0x10` and the status word and calls a link up when its up flag is set, up and fenced when the link's reset-OK bit in `0x10` is also clear, "reset failed" when the up flag is clear and the reset-failed flag is set, and "failed after reset" otherwise. The kernel therefore tells link code 0 from code 1 and reads `0x10` as the fence state. The condition for printing the summary was not traced.

**More code sites for the link-counter output (established; PROM 6.210 addresses are low 32 bits, kernel addresses are in the IRIX 6.5.30 IP35 image).**

| Site | Address |
|---|---|
| `rstat`: "Network vector read error" | `0x1fc16b58` |
| `rstat`: "Destination must be a router." | `0x1fc16940` |
| `rstat`: "Router local status" and the column heading | `0x1fc16984`, `0x1fc169a4` |
| `rstat`: the per-link row | `0x1fc16af0` |
| `rstat`: call to the worker | `0x1fc16bf8` |
| Error dump: per-link saved-word lines | `0x1fc0a784` to `0x1fc0a804` |
| Error dump: saved word with top bit set ("Vector read error") | `0x1fc0a840` to `0x1fc0a858` |
| Discovery routine that calls the link diagnostic | `0x1fc264f0` |
| Discovery debug lines "saving error info" and "running diags" | `0x1fc26670`, `0x1fc266d4` |
| Discovery's read of each link's `+0x8` | `0x1fc266a4` |
| "From port" and "To port" lines after "*** SHOWED ERRORS:" | `0x1fc26728`, `0x1fc26738` |
| Kernel: "ROUTER ERROR STATE:" | `0xc000000000043d80` |
| Kernel state print: read of `+0x8`, and its mask to bits 33:0 | `0xc000000000043e10`, `0xc000000000043e30` |
| Kernel decoder and its per-router worker | `0xc0000000000573a0`, `0xc000000000057590` |
| Kernel saved-error show: decoder call on the unmasked word | `0xc000000000057824` |
| Kernel probe: protection-configuration read failure | `0xc00000000005145c` |
| Kernel probe: "could not read router id" | `0xc0000000000515d0` |
| Kernel probe: "went down during probing" | `0xc000000000051744` |
| Kernel probe: "Failed Router Link Summary" | `0xc000000000051ae8` |

What a real router returns in these words on a healthy, idle link: unknown; no hardware capture of any of this output is held.

### Writes during router setup (established)

After discovery the PROM programs each router through a vector-write helper; a failure prints `Vector write error: ...` and aborts the distribution. None of the writes is read back or compared.

| Order | Offset | Value |
|---|---|---|
| 1 | `0x518` read, then `0x100` | Router lock, then a read of scratch 0 |
| 2 | `0x100` | Scratch 0 with bit 63 set and bits 62:56 set to the router's local identifier; other bits from the earlier read ANDed with a PROM global mask that was not resolved |
| 3 | `0x118` | 0, releasing the lock |
| 4 | `0x10` | Read, then write with bits 11:8 (meta identifier) and bit 12 (force-local) replaced |
| 5 | `P(L)+0x200+8e`, `e` = 0 to 127, `L` = 1 to 8 | One word per entry and link, a 4-bit value from the PROM's table (0 to 7, or `0xf` for unset) |
| 6 | `P(L)+0x100+8i`, `i` = 0 to 15, `L` = 1 to 8 | One word per meta entry and link, same 4-bit form |

The table values are whole 4-bit words, not the header's eight three-bit fields, and the PROM never reads them back. Its fill writes only 0 to 7 and the unset marker `0xf` ([what a table entry holds](../../platforms/ip35/metarouter-route-and-roles.md#what-a-table-entry-holds-and-how-it-is-used-established)), so bit 3 is set only in that marker. The NUMAlink 3 register table names bit 3 the virtual-channel bit; what the silicon does with it is not settled.

### Messages when links are down (PROM 6.210; text established, triggers as noted)

| Condition | Printed |
|---|---|
| A port reads up but the neighbour's status read fails | `discover_object: vector read 0x<route> LRI failed: <error>`; the PROM rereads, and if that fails prints `discover_object: vector re-read 0x<route> LRI failed: <error>` then `Discovery encountered bad link; continuing...` (`0x1fc26d40`, `0x1fc26d78`, `0x1fc2707c`). A successful reread prints nothing more. |
| Local discovery entry skipped | `*** Skipping NUMAlink discovery` (a second skip path, trigger not traced) |
| Node link up but router not answering | `LLP link was up but could not talk to router.` (`0x1fc588e0`; trigger not traced) |
| Port reads down | nothing |
| Local node's own link down | `*** Local network link down`; discovery is skipped, returning success. The test is the node-side link bit. |
| Node link down at hub initialisation | `Local hub NUMAlink is down.` (`0x1fc588b8`; trigger is the node side) |
| Cabling check finds paired ports whose up flags disagree | `*** Configuration Note at module <id>, port <n>:` then `missing cable or link down.` (`0x1fc24238`; the exact pairing rule is inferred) |
| Route programming by the operator command on a down port | `Router path 0x... link N is down.` then `Vector op failed: ...` (`0x1fc279b8`, `0x1fc27984`) |
| Rediscovery finds a changed network | `*** A link may have gone down. Rediscovering network.` (`0x1fc5f318`; trigger not traced) |

Other code sites: "unknown chip ID" `0x1fc26fd0`, "Found %d objects" `0x1fc58870`, "Port %d connection" `0x1fc5e240`, "Not connected" `0x1fc28c40`. The skip lines "*** Local network link down" and "*** Skipping NUMAlink discovery" have no code site found.

No real PROM console capture of a router with a down link is held. A 2021 forum post of a verbose trace from one Origin 300 prints `Local hub NUMAlink is down` and `Port 1 connection: Not connected` with no router; a 2012 post of two Origin 300 bricks through a router shows `Found 3 objects (2 hubs, 1 routers)`.

### Unknowns and what would settle them

| Unknown | What would settle it |
|---|---|
| Which base-module-only port (1, 6, 7 or 8) an installer occupies first in an Origin 300 NUMAlink-module rack with fewer than eight base modules. The rack's U-position table and the rule that the global master is the lowest base module (007-4498-002) do not state an installation order | A published installation procedure, or a posted PROM or L1 log from a partially populated rack naming its occupied ports |
| Reset value, access width and write behavior of every register above | A register document for the fitted router revision, or a dump from a real router before partition setup |
| Link code of an uncabled port and of a port that failed reset | A status read from a real router with an unplugged cable |
| Counter reset value, whether the error word counts while idle, the alias's clear effect | `rstat` output from a real router, or the router specification |
| Whether a `+0x88` read clears every field or only the counts; whether `+0x8` has a read side effect | `rstat` run twice on a real router with an injected error between |
| Which fault code `0xce` selects in the fault-text table, and which routine saves the words the error dump prints | Tracing the fault reporter and the saver in the linked IP35 kernel (`IP35/unix` is held in the reference root; the trace is not done) |
| The kernel's condition for "Failed Router Link Summary"; whether a user tool prints the histogram ratios | Tracing the kernel's probe in the linked IP35 kernel (`IP35/unix`, held; not traced) and finding the user-level statistics tool in an installed IRIX tree |
| Whether the `rstat` table entry reaches the routine at `0x1fc16b64` | Decoding the table's index scheme from the PROM's command-table entries (the entry at `0x13f798` is the starting point) |
| Whether table values above 7 occur | Partly answered from the PROM side: the PROM's table fill stores (exit port - entry port) mod 8, so it writes only 0 to 7, with `0xf` as the unset marker, and it selects the table by comparing destination >> 7 with the router's own number >> 7 (local table when equal or when force-local is set, else global entry destination >> 7); see [what a table entry holds](../../platforms/ip35/metarouter-route-and-roles.md#what-a-table-entry-holds-and-how-it-is-used-established). What the router silicon does with a value above 7 or how it indexes is still unknown; a real router table dump would settle it. |
| What the PROM prints for a down router link on real hardware | A PROM console capture with an unplugged cable |
| What a real router reads in status bits 11:0; the sMDK diagnostic requires `0x049` ([chip ID](#chip-id)) | A status read of a real router |

Mail archive searches for router port, link and `rstat` text, and searches for the fence and link-diagnostic lines, found no hardware transcript; the one real-hardware trace of a router command is the help line in the Origin 350 POD listing.

### What the public header's field layout implies

The header defines eight three-bit routing-table fields per entry, at bits 0-2, 4-6, up to 28-30 (a four-bit stride, `sn1/router.h` lines 45-47 and 640-641). Fields 4 to 8 lie above bit 11, which the router diagnostic requires to read zero ([table entry width](#width-of-a-routing-table-entry)), so this part does not store them (inferred). Reading a written word back proves only that the word was kept, not that it changes a route. Linux defines clockwise turn arithmetic, but neither it nor the router patent states how a table entry is selected for a destination, how a destination maps, whether the global table is consulted, or the fitted ASIC's port encoding: unknown. The PROM writes whole 4-bit values rather than three-bit fields (above), so the header's field split is not what the stock firmware writes.

### Header registers no PROM or kernel routine touches, and what the sMDK router diagnostic expects

Positions and fields below are the public Linux v2.5.0 header (`include/asm-ia64/sn/sn1/router.h`, commit `381ab1f538162eb985c9244aa7d56e54315881ab`), read again for this page. `registers.toml` grades them established, meaning only "the header states it"; the rating column below says what the header text amounts to for the router, which is established until a router document or readback confirms it. What the fitted Origin 300 router does with them is not given by the header.

| Register | Header layout | Rating |
|---|---|---|
| `0x8` port reset | bit 0 local reset, bit L (1 to 8) resets link L, bit 9 warm reset. This is the eight-port SN1 layout. The six-port Origin 2000 router's table puts warm reset at bit 7 and links at bits 6:1 ([router page](../router/README.md#ip27-roles-from-the-vector-register-table)); the two chips differ. | established (public Linux header positions); effect unknown |
| `0x10` protection configuration | bits 7:0 reset-allowed for link L at bit L-1, bits 11:8 meta identifier, bit 12 force local, bit 13 directory-compare disable. Nothing above bit 13 is named. | established (public Linux header positions); writable bits and reset unknown |
| `0x18`, `0x20`, `0x28` | global port definition, global parameters 0 and 1, with field layouts in the header | established (public Linux header positions) |
| `0x38`, `0x40`, `0x48`, `0x50` | debug address select (data 25:10, address 9:0; what the data bits read is unknown, nothing held reads the register), local-block to L2 (data 31:0, valid bit 32), L2 to local-block (data 31:0, parity 32, valid 33), JBus control (position bits 23:20, read strobe 19:16, hold 15:8, set-hold 7:0) | established (public Linux header positions) |
| `0x240` to `0x278` | `RR_JBUS1(d)`, eight slots at stride 8. The header's UART code (`arch/ia64/sn/io/l1.c`, with `uart16550.h`) uses them as 16550 register numbers. | established for the offsets; role inferred from the code |
| `0x8000` to `0x80f8` | barrier configuration, one word per context, 32 contexts: bit 27 transmit, 26 valid, 25:24 sequence, 23:18 leaf state, 17:14 parent port, 13:6 child ports, 5:0 leaf count. No PROM or kernel routine read accesses it, so what stock software writes (whether bits 27 and 26 are ever set) is unknown; a barrier-using guest, or the router specification, would settle it | established (public Linux header positions) |
| per-link `+0x10` | `RR_CHANNEL_TEST` (header comment "Port LLP chan test"). The header gives the address expression and no field macros, reset value or access rule; the Linux v2.5.0 tree has no other definition for it. Nothing held accesses it, so its layout is unknown; the router specification, or a read of a real router's link block (physical read, owner approval), would settle it | established for the offset (public Linux header position); layout unknown |
| per-link `+0x8` and `+0x88` | `RR_STATUS_ERROR` and `RR_ERROR_CLEAR` ("Read/clear errors"); the header gives neither a write effect | unknown (write effect) |

US 6,085,303 describes a router barrier with 32 contexts and active fan-in and completion in an SN1 embodiment. It does not say which router the Origin 300 module carries (inferred match, established for the context count).

**What the sMDK router register diagnostic (`rtrb`) expects.** The table readback masks are read from its code in [Table entry width and the chip ID](#table-entry-width-and-the-chip-id). The rest is established, derived on the emulator from the diagnostic's own error reports, not a hardware read: protection configuration (`0x10`) must read back `0x3fff` after all ones. A vector write of zero to a link's `STATUS_ERROR` (`0x10008`) and of 1 (local reset) to `0x8` must be accepted. After the local reset the diagnostic expects `GLOBAL_PARMS0` (`0x20`) to read `0x01d7ff3ff01ff7e1`. An independent reading of the diagnostic shows this word is built from fixed values in this sMDK release, not from state saved earlier, and every set bit of it lies inside a header field of `GLOBAL_PARMS0`. Fields: arbitration 7, fairness enable 1, local grant timeout `0x7ff`, max retry `0x3ff`, urgent wrap 1, deadlock timeout `0xf`, urgent value `0xf`, local urgent timeout 3, tail value `0xf`, bypass enable 1, the rest 0.

Unknown: whether the fitted router reads back that protection mask or resets `GLOBAL_PARMS0` to that word; would be settled by a read of an idle fitted router before partition setup, or by the router's programming specification.

## Table entry width and the chip ID

### Width of a routing-table entry

A local-table entry holds bits 11:0 and a global-table entry bits 3:0; the bits above read zero. That is what SGI's
router field diagnostic requires of an R-brick router (established for the diagnostic; inferred for the silicon, since no
register specification or hardware readback is held).

The diagnostic is `rtrb` from the sMDK field diagnostics, sha256 `3dced17f...` (two held sMDK sets carry the same
file; addresses are its virtual addresses). It prints "This test requires a system with Router bricks", and SGI's
*sMDK-based Field Diagnostics for SGI Origin 300 System and SGI 3000 Family* (`108-0264-004`, printed p. 2-26) lists it
for the SGI 3000 series as a write and read test of the router's local-block registers and lookup tables.

- It makes 150 patterns (`0x100052c8`): all ones, zero, each of the 64 single bits set, each of the 64 single bits
  clear, and 20 more. So each bit above 11 is written alone and with others.
- For each pattern it writes the whole 64-bit word to all 128 local entries of all eight link blocks, reads them back
  unmasked (`0x10000e54`) and requires the read word to equal `pattern & 0xfff` (`0x100043ac` to `0x100043b4`). A
  mismatch is reported as "Router LOCAL_TABLE register for port ... failed".
- It does the same with the 16 global entries and `pattern & 0xf` (`0x100047c0` to `0x100047c8`, read helper
  `0x100010b8`).
- It applies the same masks again when it compares the restored entries (`0x100044e4`, `0x10004610`, `0x100048f8`,
  `0x10004a24`). The entry addresses come from the array at `0x1000e5f8` (`0x10100` and `0x10200` for link 1).

A router that kept any higher bit would fail the test. The masks are the same as the slots in the
[NUMAlink 3 register table](../router_nl3/README.md) of the SHub 1 PROM, an independent binary: three 4-bit slots in a
local entry and one in a global entry. The PROM writes of [Writes during router setup](#writes-during-router-setup-established)
fit in bits 3:0 and are never read back, so they say nothing about width. The public header's three-bit fields up to bit
30 do not describe this part's storage (inferred). Whether a write above the slots is discarded or stored and never
returned cannot be told apart by software.

The diagnostic was written for the R-brick. Applying the masks to the Origin 300 NUMAlink module's router, or to an
Altix 3000 router with the same part number, is inferred; no readback from either is held.

### Chip ID

An Origin 3000 R-brick router reports part `0x3017` in bits 27:12 of register 0 (inferred for the silicon; established
as what the software requires).

- `rtrb` requires the whole status word to be `0x13017049`, with the arrival port added in bits 55:52 and the link
  bits from bit 34 up (built at `0x100037d4`, compared at `0x10003a30`): revision 1, part `0x3017`, bits 11:0 `0x049`.
- IP35 PROM 6.210 discovery takes the router path only for `0x3017`, and drops a part that is neither that nor the
  node's `0x3012` ([reads during discovery](#reads-during-discovery-established)); its `rstat` command (`0x1fc16914`)
  and the IRIX 6.5.30 kernel refuse any other part too.
- A public `hinv -vm` listing of a 20-processor Origin 3400 shows its routers in the hardware graph
  ([R-brick page](../../platforms/bricks/rbrick.md)), which the kernel builds only for a part it accepts.

No register 0 value read from a real R-brick is held. One would make this established.

## Cold read

Last read at 5fc579d8 on 2026-12-25: 3 gaps fixed, 16 hardware-only, 16 model approximations listed below.

- Protection configuration `0x10`: the model resets it to 0 and keeps all 64 bits (diagnostic profile keeps 13:0). Partial: reset value and writable bits above 13.
- Remote reset mask `+0x18`: the model resets it to 0 and keeps bits 7:0, where this page infers 0xff for connected links; the model's warm-reset forwarding reads it. Partial: power-up value and bits 63:8.
- Uncabled port: the diagnostic profile reads reset-failed (bit 34+2L), the ordinary profile reads zero. Partial: link code of an uncabled port.
- Status bits 11:0 read `0x049` in the diagnostic profile, as the router diagnostic requires, and zero in the ordinary profile. Partial: what a fitted router reads there.
- Revision field reads 1 (bit 28) and other values are refused. Partial: whether other revisions exist.
- Link error word `+0x8` and clear alias `+0x88` read zero, and histograms read zero and count nothing. Partial: healthy idle error word and what a read of `+0x8` or `+0x88` clears.
- Port reset `0x8`: a write of 1 (diagnostic profile) clears protection, bus control, global port definition, global parameters, scratch, barrier images and diagnostic words; every other write, including link resets and warm-reset bit 9, is refused, as is any write in the ordinary profile. Partial: which registers a local reset clears, and the effect of the link-reset bits and bit 9.
- `GLOBAL_PARMS0` reads 0 after a local reset, where the sMDK expectation recorded above is 0x01d7ff3ff01ff7e1. Partial: whether the fitted router resets to that word.
- Route table entries: the diagnostic profile keeps all 64 bits and the ordinary profile keeps bits 3:0, so both store bit 3. [Table entry width](#table-entry-width-and-the-chip-id) calls for bits 11:0 local and 3:0 global. Partial: how the silicon decodes bit 3.
- Route lookup takes the next turn from the low 3 bits of the local-table word indexed by destination, read on the ingress link. Partial: how the silicon indexes its tables.
- Debug address `0x38`: in the diagnostic profile reads return bits 25:10 as ones. Partial: what the data bits read.
- Barrier images: the ordinary profile refuses writes setting bits 63:26, so the valid and transmit bits cannot be written; the diagnostic profile keeps all 64. Partial: whether stock software sets bits 27 and 26.
- Channel test `+0x10`: the diagnostic profile keeps bit 54 and bits 27:0. Partial: the register layout.
- Warm reset: an accepted reset keeps every register, and forwarding uses the working mask direction. Partial: whether an accepted reset clears permits, masks, tables or scratch, and the mask direction.
- Global port definition `0x18` and global parameters `0x20`, `0x28` are stored with no effect; in the ordinary profile `0x18` reads zero and refuses writes. Partial: whether any of them changes routing or reset.
- Port parameters keep bits 29:0 only. Partial: whether bits 63:30 store anything.
