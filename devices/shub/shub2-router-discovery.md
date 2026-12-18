# SHub 2: NL4 routers in the PROM's discovery (identity, controller mailbox, crawl through a router, outcomes)

Question. When a SHub 2 node's network port leads to NL4 routers (an Altix 4700 IRU has two router boards with two router ASICs each, 007-4823-001 printed pp.47 and 48; the optional dense router module has four boards of one ASIC each and one L1 controller, pp.61 to 66; [the IRU page](../../platforms/sn2/altix-4700-iru.md#routers-and-the-numalink-ports)) and the routers have no system controller behind them, what does the SHub 2 PROM (`shub2snprom.bin`, snprom 10.54 build 70399, SAL 1.54, sha256 `3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793`) read, write and wait for between "Discovering NUMAlink connectivity" and the numbering step, and what does it do when an answer is wrong or never comes? [The neighbour page](shub2-numalink-neighbour.md) covers one TIO cabled straight to the node; [the object-count page](shub2-object-count.md) covers what makes two objects one. This page adds the router class, the router's identity requests, and an outcome table (success, mismatch, timeout) for the three steps discovery is made of: the router identity, the vector engine, and the loop-back crawl.

**Method.** A flat `ia64-linux-gnu-objdump -D -b binary -m ia64 --adjust-vma=0xff400000` listing of the whole image (2,305,563 lines) read through `retools/tools/re-run`; Ghidra decompiles of the router functions were used to find structure, and every address, constant, width and compare quoted here was then read in the listing. The three class tables were dumped from the image (router `0xff5fd188`, TIO `0xff5fd508`; each slot a pointer to an entry/gp pair). Nothing was run and no hardware was read. The controller's reply layouts are from the sysco repository (`software/firmware/l1/sn2-prom-link-1.62.1.md`, commit `07ed0009be8e`); the SHub 1 account of the same router code is [numalink-neighbours.md](../../software/firmware/snprom/numalink-neighbours.md#s2-a-stand-in-nl4-router-on-a-linked-port) (read of a different image: nothing from it is assumed here without a listing address).

**Grades.** As on the neighbour page. *established*: the access, width, value, branch or timeout is read in the listing. *software expectation*: what the PROM needs the hardware to return; no SHub 2, NL4 or TIO specification is held, so no value is a reset value. *inferred*: reasoned, reason given. *approximation*: a stand-in choice that departs from, or is not shown to match, hardware. *unknown*: not settled, with the route that would settle it (last section). Waits are in "units" of the PROM's clock routines `0xff420010` and `0xff420130`; the neighbour page reads them as microseconds (inferred), and the same reading is used here.

## The answer in brief

1. **Identity of a router is three request/reply exchanges through the router's mailbox registers; the responder is inferred to be a controller** (established for the exchange, inferred for the responder; nothing in the router's other registers is used). Each router is asked, through four registers in its own register space, for its module id (request `0x0003`), slot (`0x0013`) and slab (`0x000e`). The object key is rack and bay (from the module id), the slot nibble, the slab nibble and the kind (router = 3). The four routers must differ in at least one of those; the module id's type byte is masked out of the compare.
2. **A router with no controller behind its mailbox is not survivable** (established for the code). If the mailbox registers accept writes and never answer, the PROM waits 3 s, then prints `<geoid>:ERR 8d` when the node record's state word is `0x4c015343` and halts the calling processor either way (section 5). Any status other than -24 is a soft failure: an error reply, a stuck transmitter (-26, `0xff494f60`) or an inactive channel (-27, `0xff494bb6`) give the "failed" prints and the all-ones identity (kind 0, every such router equal to every other, section 4). A router whose `SCRATCH0` already reads non-zero skips the whole sequence (section 4, approximation).
3. **The vector engine is as the neighbour page has it**; the router adds no new vector register. What the router adds is eight more per-port register blocks and the router-side reads below.
4. **The loop-back through a router is the same rule as through a TIO** (route out of router port R returns to the issuer, answered by the issuer's own vector target); its failure outcomes are in section 7.

5. **What the first discovery needs, and who halts on silence** are in sections 8a and 8b: a minimum list for one node and for N nodes, and the decode of the halt branch (all processors of the named node halt when the route is 0; a one-node model reaches it only through a silent L1 or another fatal stop, not through discovery).

## 1. The router class table (established)

Part number selects the table through `0xff423100` (list at `0xff5fd888`): the accept method `0xff4a9540` tests the 16-bit part against 569 = `0x239` (`mov r14=569` at `0xff4a954c`), the name method returns `NL4router` (string at `0xff5d7e50`). Slots the discovery uses:

| Slot | Entry | Does |
|---|---|---|
| `0x168` / `0x170` | `0xff4a9570` / `0xff4a95d0` | read / write `SCRATCH0` = router register `0x1000` (vector, 8 bytes) |
| `0x188` | `0xff470d30` | ports = 8 |
| `0x190` | `0xff470d40` | class = 2 |
| `0x1a0` | `0xff470d50` | arrival port = chip word bits 43:40 minus 1 (`extr.u r8=r33,40,4`, `adds r8=-1,r8`) |
| `0x1a8` | `0xff470d70` | link counters of port n: one 8-byte read at `0x800_0000 + (n << 24) + 0x18a0` (`movl 0x80018a0`, `dep.z r41=r33,24,8`); returns bits 15:0 and bits 47:16 |
| `0x1b0` | default stub `0xff42c5a0` | no port-up test: a router's link flags come from its chip word (section 6) |
| `0x1c0` | `0xff470e40` | identity ("cache_advert"), calls `0xff470670` |
| `0x1c8` | `0xff470ff0` | object set-up from chip word and `SCRATCH0` |
| `0x1d8` | `0xff471a80` | routing-table writer (not read in full, section 8) |
| `0x1f0` | `0xff473ad0` | fence: lock, read-modify-write `0x1003018`, per-port `0x1003020 + 8 i` |
| `0x208` to `0x220`, `0x238`, `0x240` | `0xff4a2d20`, `0xff4a29a0`, `0xff4a30b0`, `0xff4a3930`, `0xff4a3cf0`, `0xff4a3da0` | controller byte and word transfer; the same entries as in the TIO table |
| `0x268` | `0xff4a1060` | controller register index i to router register `0x30 + 8 * (i xor 1)` |

The lock used around identity is `0xff4b3000` (read `0x1038`, one try, bit 0 must read 0; a busy lock returns -9) and `0xff4b3050` (write 0 to `0x1030`), both vector accesses to the router with the issuer's node id. The PROM only tests bit 0 of the read and writes only 0; a plain-storage stand-in that reads bit 0 clear satisfies it but gives no exclusion (whether the read sets the bit is inferred from the name `SCRATCH3_ALIAS`).

## 2. The crawl step toward a router (established; values: software expectation)

The crawl is the neighbour page's `0xff44fd70` / `0xff44e170`. For the router reached out of local port p the route is `p + 1`; every access below is a vector request with that route (the local node's own first nibble selects the port).

| # | Access to the router | Used for | Value the PROM needs |
|---|---|---|---|
| 1 | R register 0 (chip word), once; a failed read is printed and retried once (`0xff44f540`) | part, revision, arrival port, link flags | bits 27:12 = `0x239`; 43:40 = the router port the request entered by (1 to 8); 39:32 = link-up flags of ports 1 to 8; 47:44 = position pins (read inverted: `0xf` gives an ordinary router with no level bits, `0xff470ff0` at `0xff471026` to `0xff4710d6`); no other bit is read |
| 2 | R `0x800_0000 + ((inport - 1) << 24) + 0x18a0`, before and after the extra chip-word reads | link-quality counters of the router end | constant; a rise of more than 50 fails the step with error `0xce` (the TIO and SHub use `0x96`) |
| 3 | extra R register 0: one, two or four more reads when the low two bits of the debug word are 0, 2 or 3 (1 skips the whole check) | link check | the same word each time |

Then the identity (section 4), the insert (section 6), and for every router port whose link flag came out set the crawl runs another step with the route extended by that port number, which is a chip-word read through the router.

## 3. Router first-time set-up (established)

Done once, inside the identity step, only when `SCRATCH0` read 0 (`0xff4702e0`). All are vector writes to the router and must be answered with a type 1 reply, `PIO_ID` `0x7b` and the echoed address ([neighbour page, step 2](shub2-numalink-neighbour.md#step-2-the-vector-engine-established)). Order:

1. W `0x100_1900` = `0x8_8888_8888`; W `0x1010` = 0 (table at `0xff6013b0`, two entries only).
2. R `0x20`; W `0x20` with bits 20:16 and 12:8 cleared (masks `-2031617` and `-7937`).
3. For port n = 0 to 7: R `0x800_0000 + (n << 24) + 0x18d0`; each of its four low bytes gets bits 5:0 cleared and bit 0 set; W back.
4. Credit registers: for i = 0 to 3, W `reg + 8 i` = `0x1_1111_1111` for each of the ten registers `0x200_0010`, `0x30`, `0x50`, `0x70`, `0x90`, `0xb0`, `0xd0`, `0xf0`, `0x120`, `0x140` (offsets `0x200_00xx`; table `0xff601310`).
5. Ten age registers `0x200_0400`, `0x408`, `0x428`, `0x430`, `0x438`, `0x440`, `0x410`, `0x418`, `0x420`, `0x448` (offsets `0x200_0xxx`) := `0x1010_1010` (table `0xff601360`).

A negative result from any of these unlocks and fails the identity step. The SHub 1 router set-up (read in another image) has two more accesses, `0x100_1938` := 1 and a bit-29 read-modify-write of each port's `+0x1840`; the SHub 2 routine has neither (loop count: `cmp4.ltu p9,p8=1,r36` at `0xff47036c`; no `0x1840` immediate in `0xff4702e0` to `0xff470670`).

## 4. Router identity, `0xff470e40` calling `0xff470670` (established)

| # | Access | Detail |
|---|---|---|
| 1 | R `SCRATCH0` (`0x1000`) | non-zero: somebody advertised it; no lock, no set-up, no mailbox, return 0 (`0xff4707d0` to `0xff470800`). Zero: continue |
| 2 | R `0x1038` (lock, no wait) | bit 0 clear: lock taken, mark held. Busy: re-read `SCRATCH0` every 10,000 units of `0xff420130` until it is non-zero or 10,000,000 units have passed (constant `0x989680` at `0xff4707b6`); on expiry print `cache_advert: timed out locking 0x%lx from %I` and carry on as if the lock were held (`0xff470c96` sets the held flag). If `SCRATCH0` then reads non-zero, whether the lock was taken or the wait timed out, the code unlocks (`0xff470840` calling `0xff4b3050`) and returns 0 without set-up |
| 3 | first-time set-up | section 3 |
| 4 | three controller requests, in this order: module id (`0xff4931e0`), slot (`0xff4933a0`), slab (`0xff493580`) | mailbox, section 5. The module id request is `0x0003` and the slot request `0x0013`; the slab request is `0x000e` (`mov r44=3` at `0xff48ea66`, `mov r43=19` at `0xff48ec20`, `mov r41=14` at `0xff48eee6`; the module id helper may send one more `0x000e` for some brick type characters, `0xff48f3d0`) |
| 5 | W `SCRATCH0` | `module id (31:0)` or'd with slot nibble `<< 42`, slab nibble `<< 32`, bits 58 and 39 (`0x0400_0080_0000_0000`); bit 41 added when a global flag set by the slot request's reply (a reply value at or above `0x100`, `0xff48ebb0`) is non-zero. If all three requests failed the word is `0x0400_3c8f_ffff_ffff` (`0x0400_3e8f_ffff_ffff` with bit 41): the module id reads all ones and the slot and slab nibbles read `0xf` |
| 6 | W `0x1030` = 0 | unlock; set bit 1 of byte `+0x2b` of the object ("advertised by this PROM") |

**Failure inside the sequence.** A status below 0 other than -24 for one request prints `cache_advert: sysctl_vec_moduleid_get failed` (or `slot_get`, `slab_get`; strings at `0xff5d62b8`, `0xff5d6288`, `0xff5d6258`) and goes on with the all-ones value. A failure of set-up, the `SCRATCH0` write or the unlock returns negative to the crawl: the router is not added and the step counts as a failed discovery step (section 7).

**What the identity becomes.** After `0xff470670` returns, `0xff470e40` reads `SCRATCH0` back: module id = bits 31:0, slot = bits 45:42, slab = bits 35:32, flag = bit 41. A module id of -1 gives a kind-0 geoid (all-zero, `mov r38=r0` at `0xff470fc0`); otherwise `0xff426680` builds a kind-3 geoid from the three. The tests `slot == 255` and `slab == -1` that sit beside the module test can never be true for a router, because both are 4-bit fields (`extr.u` at `0xff470eb6` and `0xff470ec6`): a router whose slot or slab request failed but whose module id answered keeps kind 3 with slot `0xf` or slab `0xf`. Consequences for four routers (all rated from the compare on the object-count page):

- four routers with distinct (rack, bay, slot, slab): four objects, "4 routers" in the count line;
- two routers with equal rack, bay, slot and slab: one object, the second is only a link;
- four routers whose module id request returns an error reply: kind 0 for all, **one** object (equal to any other failed object);
- routers whose requests are not answered at all: the PROM halts (next section), it does not count them.

**Preset `SCRATCH0` (approximation).** A router whose `SCRATCH0` reads non-zero at the first read skips steps 2 to 6 entirely: no lock access, no set-up writes, no mailbox traffic, `bit 1 of +0x2b` stays clear. The identity is then taken from the preset word as in "what the identity becomes". A stand-in that presets distinct words avoids the mailbox; what the PROM does later to a router it did not advertise itself (numbering, table writer, section 8) was not read.

## 5. The controller mailbox (established for the accesses; the L1's end: inferred)

The requests go through the PROM's frame layer in "vector mode": no node UART, four registers of the router, reached by vector requests with the router's route (`0xff4a3e80` builds the context with the vector-mode flag; the mapping is slot `0x268`, `0xff4a1060`). Same protocol as the SHub 1 image:

| Router register | Index | PROM access | Notes |
|---|---|---|---|
| `0x30` | 1 | R before each 8-byte word it sends (`0xff4a1a60` to `0xff4a1c70`) | bit 0 set means busy: wait 100 units and read again, until 5,000,000 units (`0x4c4b40` at `0xff4a1a96`) have passed since the word began; on expiry the rest of the frame is dropped without an error. The status buffer is preset to 1 before each read and the read's own return value is ignored, so a read that fails (no reply from the router) is treated as busy |
| `0x38` | 0 | W one word | frame bytes, first byte in bits 7:0, `0x7e` fill after the last byte |
| `0x40` | 3 | W 0 once at the start of every request (`0xff4a25d0`, vector write call at `0xff4a26ec`); R to poll; W 0 after taking a word | bit 0 set means a word is waiting |
| `0x48` | 2 | R, only while `0x40` bit 0 is set | reply bytes, first byte in bits 7:0 |

The receive wait is 3,000,000 units after the send (below). Before that the send waits for the transmitter up to 50 tries 500 units apart (`mov r40=50` at `0xff494ea0`, `mov r43=500` at `0xff494ef0`); a transmitter that never frees returns -26 (`0xff494f60`) and the caller sees an ordinary failed request. The handle number is 5 plus the processor's slice, as on SHub 1 (`0xff493dd0`: `extr.u r37=r14,23,3` of `cr.lid` at `0xff493e4c`, then `adds r35=5,r37` at `0xff493e50`); the request frame is `7e 05 0f ff f0 06 00 03 ...` for request `0x0003` (SHub 1 capture shape; the SHub 2 address word `0x0fff_f000 + 6` is passed by `0xff48e9e0`, the header byte itself was not read on SHub 2: **inferred**).

**Replies the PROM accepts** (layout from the sysco page above, established there; the router's own controller values are unknown): `0x0003`: status 0, then two integers, `rack << 6 | bay` and the brick type character; `0x0013`: status 0 then two integers, the first the slot (a single-slot brick of other types answers 0 and the type character, which gives slot 0); `0x000e`: status 0, one integer, the slab. A reply of status -101 to `0x0013` makes the PROM fall back to request `0x0003` (`0xff48ebb0`). The reply frame header must be `0x20 | handle` and the frame check residue valid.

**No reply at all (silence).** The request wrapper `0xff495020` passes the 3,000,000-unit limit (`movl r37=0x2dc6c0` at `0xff495026`) to the worker `0xff494e20`. After that long without a complete reply `0xff494b40` returns -24 (`0xff494b40`, called at `0xff494fcc`), and the worker, on `cmp4.eq p7,p6=-24,r39` at `0xff494ff0`, calls the fatal stop `0xff4e2c30(node, 141)` (`mov r44=141` at `0xff495006`, call at `0xff49500c`) before any caller sees the status. The stop prints `%s:ERR %x` (string `0xff5db130`, print path `0xff4e2d70`) with the local node's geoid and `0x8d` only when the word at node record offset 3760 equals `0x4c015343` (`cmp4.eq` at `0xff4e2ca6`); otherwise it jumps over the print to the tail at `0xff4e2cb0`. Either way it then sets `SCRATCH1` bit 39 (`0xff418d80`), then `0xff4b7b60`: W `0x2000_0000` = `0x0001_0001_0000_0000` (the flush interval and duration fields), R `0x101d_0300` and write it back with bits 26 to 29 cleared, and for the local node and the calling slice `0xff4b7a90` calls `0xff500350`, which clears bit 21 plus the slice in `SCRATCH6` and then makes PAL call 3 once and PAL call 29 forever (PAL_CACHE_INIT and PAL_HALT_LIGHT: indices 3 and 29 in Linux v5.3 `arch/ia64/include/asm/pal.h`; the Itanium Architecture SDM, volume 2, PAL procedures chapter, is the specification). **The calling processor halts at the first unanswered router request** (which processors, section 8b), so the "failed" prints of section 4 are the form of a failed status other than -24, not of silence. The wait before `0xff4b7b60` returns is 300,000 units, or 100 with the simulator marker in CPUID register 2 (`0xff4b7ca0` and `0xff4b7ca6`). Which processors reach the halt call is decoded in section 8b (the branch at `0xff4b7c66` tests the stop's third argument). With the marker the worker `0xff494e20` returns -24 at once (`0xff494e50` to `0xff494e70`), with no wait and no stop. Established for the code; that hardware halts here is the code's reading, not an observation.

## 6. Router insert, `0xff470ff0` (established)

Called by `0xff44dad0` after the geoid compare found the router new, with the chip word and the `SCRATCH0` word.

1. Flags from the position pins (section 2, row 1); id: `SCRATCH0` bit 40 clear gives id `0xffff` and no read; bit 40 set sets bit 0 of `+0x2b` and reads `0x100_3018` (`PROTECTION_CONFIG`), id = bits 21:8.
2. R `0x10` (`GLOBAL_PARM0`); any value, bits 16 + n mark ports flagged in the object.
3. For port n = 0 to 7: W `0x800_0000 + (n << 24) + 0x2208` = 1; R `0x800_0000 + (n << 24) + 0x2200` into the port record. A port is crawled when chip word bit `32 + n` is set and bit 0 of its `0x2200` word is clear (`0xff4712a6` to `0xff4712cc`). The write is made for every port, linked or not.

A negative result from any access returns it to the crawl and the router object is not kept for that step.

## 7. Outcomes: success, mismatch, timeout

| Step | Success | Mismatch | Timeout |
|---|---|---|---|
| **Router identity** | the section 4 sequence; geoid kind 3; "N routers" in the count | module id -1 on error reply: kind 0, merged with every other failed object; equal (rack, bay, slot, slab): merged; a vector reply with the wrong type, `PIO_ID` or address: -3 and the step fails | lock held: 10,000,000 units of re-reads, then carries on as locked; transmit stuck: 5,000,000 units per word, then the frame is dropped; no reply: 3,000,000 units, then `ERR 8d` (when the state word matches) and halt |
| **Vector engine** | reply type 0 (read) or 1 (write), bits 45:35 = `0x1c8` or `0x7b`, bits 34:3 echo the address | status bit 62 (overrun) -2; types 4, 5, 6: -4, -5, -6; anything else -3; the caller prints the message (`Hub got overrun/mismatch rply.`, `Hub NI saw too many link errors.`, `Hub got protection err from rtr.` as the strings at `0xff5d02a0`, `0xff5d0178`, `0xff5d02e0`; which code selects which was not re-read on SHub 2) and the step fails | lock 9: 5,000,000 units, then "breaking vector lock" and carries on; `VEC_PARMS` busy: 1024 reads; `VEC_STATUS` valid: 1024 waits of 100 units; then a retry wait of 1831 units, times four after each attempt (1831, 7324, 29296, 117184, 468736, 1874944, 7499776, about 10 million in all), eight attempts, then -7 (`mov r55=1831` at `0xff41a090` and `0xff41af50`, `mov r14=-7` at `0xff41aa56`) |
| **Loop-back crawl** | the issuer answers its own chip word; its pushed-data word agrees with the controller: dropped as the local object (neighbour and object-count pages) | pushed-data word `0x1003_8200` reads 0 or its low byte is not `0x6c`: kind 0, the node is counted a second time ("Found 3 objects"); rack, bay, slot or slab differ from the controller's answers: counted again; chip-word part not `0x254`, `0x239` or `0x4422`: null class table, a call through address 0 (inferred, not run); link-counter rise above 50: error `0x96` or `0xce`, step fails | each failed step counts; the fourth prints `LLP link was up but could not talk to router.` with error `0x9c` and the stop code is `0x8f` (`0xff44fd70`); a chip-word read that gets no vector reply costs about the ten million units of the vector row, twice (one retry), per step (inferred from the wait table, not run) |

After the crawl the PROM also runs `nl4r_mip_clear` (`0xff468640`, called from `0xff44d500` on the lowest slice whether or not a router exists). It reads and writes back XOR `0x100_0000` the words `0x2_5003_0490` and `0x2_5003_0690` **twice**, once at its start (`0xff46879c`, `0xff4687bc`) and once at its end (`0xff468c7c`, `0xff468c9c`), so plain storage ends with the original value. With a router in the object list it also walks the links that have a router at either end (part `0x239`; further conditions on the object and port flags were not decoded) whose far-side port flag bit 5 is clear, and reads the neighbour's chip word again through that route (`0xff44f540` with check level 1: one read, no counters, `0xff468edc`); a failed read prints `nl4r_mip_clear failed`. A router at the end of a link therefore sees one more register-0 read per linked port after discovery.

## 8. What a stand-in must provide, and what was not read

For one SHub 2 node with a router on its network port, in the order the PROM reaches them (approximation where it says so; nothing here is a hardware reading):

- vector engine at the node's global window as on the neighbour page, answering reads and writes for the router's route; a request out of router port R that comes back is serviced by the issuer's own vector target;
- router register 0 (part `0x239`, `INPORT` = the port the cable is on, link-up flag 32 + n - 1 for each port that should be crawled, pins `0xf` for an ordinary router), `0x800_0000 + n << 24` blocks: `+0x18a0` constant, `+0x2200` bit 0 clear, `+0x2208` writable, `+0x18d0` read/write storage; plain storage for the set-up registers in section 3, `0x10`, `0x20`, `0x100_3018` and `0x1030`; `0x1038` reading bit 0 clear (free) when the PROM tries the lock;
- one of: the mailbox with a controller answering `0x0003`, `0x0013`, `0x000e` per router with distinct (rack, bay, slot, slab), or distinct preset `SCRATCH0` words (approximation, section 4);
- an uncabled router is never touched: with the node's two ports down the crawl does not reach a router and the router's identity is not read.

Not read: the numbering of routers (`0xff455e80`: `RtrRoutes`, fat-tree depth) and the routing-table writer `0xff471a80`. The writer's structure matches the SHub 1 writer (per port: 512 local entries at `+0`, 256 global at `+0x1000`, 8 neighbour entries at `+0x1800`, multicast entries, tables at `0x5000` and `0x6000`, the 16 words at `0x4e80`, `0x4f90`; seen in the decompile only, **inferred**). A model must treat "numbering and distribution through a router" as unread.

## 8a. The minimum for the first discovery to pass

The first discovery is the pass at progress `0x1c` on the master's lowest present slice (`0xff450350`). Steps are in the order the PROM reaches them. Ratings are those of the page that holds the evidence, named in each step; nothing in this section is a hardware reading.

**One node (one SHub 2, four uncabled routers, no TIO):**

1. `0x2_101d_0080` (SCRATCH1) is plain 64-bit storage that keeps what the PROM writes in `main` (bits 55:54 the live port mask, bit 20). Established for the access, software expectation for "plain storage suffices" ([neighbour page](shub2-numalink-neighbour.md#step-1-the-local-nodes-own-network-interface-established)).
2. Both ports test down, by the PROM's own test: `0x2_5000_0000 + 0x2000 p` low nibble not `0xe` (0 is fine) and `+0x48` bit 35 clear. A down port prints a "failed" line and is not an error. Established for offsets and tests, software expectation for the values ([shell page, section 4a](shub2-to-shell.md)).
3. The debug word `0x2_101d_0380` bit 11 may be either value: set prints "*** Skipping NUMAlink discovery" and reads no port, clear walks the list. Established.
4. With no port up the crawl runs no discovery step: no vector engine access, no chip word read, no router or TIO touched, no controller request about a neighbour. The line is "Found 1 objects (1 chipsets, 0 routers, 0 iochipsets)". The four uncabled routers are never read (section 8). Established for the code.
5. The count goes to SCRATCH1 bits 15:0 and bit 22 is set; the wait for peers (300 s limit at `0xff4506e6`) does not run with one object (the loop starts at index 1 and needs a count above 1). Established.
6. `nl4r_mip_clear` (`0xff468640`) reads and writes back `0x2_5003_0490` and `0x2_5003_0690` twice: plain storage. Established.
7. The numbering stage that follows (`0x1d`) needs `0x1006_0f00` stable and gives the node number 0, and the distribution that follows it writes the node's own routing-table block at `0x5002_0000` to `0x5002_9fff` through the global window (route 0; [routing-table page](shub2-ni-routing-tables.md)). Established for the accesses, inferred for the outcome ([shell page, section 4](shub2-to-shell.md)).
8. Not a model answer but a requirement that stays: every system-controller (L1) request must be answered within 3,000,000 units, because a silent one stops the calling processors (section 8b). Established for the code.

**N nodes (SHub 2 nodes, with or without NL4 routers and TIOs between them).** Steps 1 to 3 hold on every node, since each master runs this PROM. Then, per neighbour reached:

1. The local ports that are cabled test up: `+0x00` nibble `0xe`, `+0x48` bit 35 clear, `+0x1040 + 0x10 i` bits 22:16 non-zero (the last is skipped when CPUID register 2 holds the simulator marker). Established for offsets, software expectation for values.
2. The five vector-engine registers answer as the [neighbour page](shub2-numalink-neighbour.md#step-2-the-vector-engine-established) has them, for every route the crawl uses: reply type 0 or 1, the echoed `PIO_ID` and address, a bounded poll. Established for the code, unknown for the hardware.
3. Each router answers its chip word (part `0x239`, arrival port, link flags, pins `0xf`), the set-up registers of section 3, and its identity through section 4: either a controller behind the mailbox answering `0x0003`, `0x0013` and `0x000e` with a distinct (rack, bay, slot, slab) per router, or distinct preset `SCRATCH0` words (approximation). A router with no answer at all halts the processor (section 8b); one that answers with an error is soft and merges all such routers into one object. Established for the code, inferred for the controller as the responder.
4. Each SHub 2 or TIO peer answers its chip word (parts `0x254` and `0x4422`), has SCRATCH1 bit 40 clear in this first crawl (it is not yet numbered), and has module identity answers from the controller that differ from every other object's. Established for the code, software expectation for the values ([object-count page](shub2-object-count.md)).
5. The loop-back out of a router port returns to the issuer and is answered by the issuer's own vector target; the pushed-data word `0x1003_8200` low byte is `0x6c` and the geoid equals the controller's answers for the local node, so the local node is dropped rather than counted twice. Established for the code, inferred for the hardware.
6. The link counters of each crossed link do not rise by more than 50 between reads (error `0xce` for a router, `0x96` for the others). Established.
7. The line then reads "Found N objects" with the true count. Established for the code.
8. Each node publishes its object count in SCRATCH1 bits 15:0 and sets bit 22, and the master waits up to 300 s for the other chipsets. The loop is at `0xff450750` to `0xff45085c`; the test of the peer's flag word (`0xff450830`, mask in `r47`, compare against `r48`) was not decoded, so what counts as "peer done" is unknown.
9. The numbering `0xff455e80` through routers and the router's own table writer `0xff471a80` are unread (section 8; the SHub 2 and TIO writers are on the [routing-table page](shub2-ni-routing-tables.md) and the [neighbour page](shub2-numalink-neighbour.md)), so "the first discovery passes" is only defined here up to step 8.

## 8b. The halt branch at `0xff4b7c66`

The branch is in the stop tail `0xff4b7b60(node, slice, route)`. `cmp.eq p7,p6=0,r34` tests the third argument, the route word the tail passes on to its remote accesses (`0xff41ad30` and `0xff419e80` test the same word and take the plain global-window path when it is 0). Established for the listing.

- Route non-zero (`p6`): fall to `0xff4b7c70`. The processor reads CPUID register 2, waits 300,000 units (100 with the simulator marker `0xaeeeeeee8badbeef`) through `0xff420130` and returns. It never halts.
- Route 0 (`p7`, branch to `0xff4b7cf0`): the tail reads the local node id (`0xff420290`: `0x2_1006_0f00` shifted right 32, sign-extended from 16 bits) and compares it with the first argument. Different: wait and return, as above. Equal: tests the second argument. Non-zero: wait and return. Zero: call `0xff4b7a90(node, own slice)` with the slice from `cr.lid` bits 25:23. That function finds node and slice equal and calls `0xff500350`, which does not return (earlier in this section: PAL call 3 once, PAL call 29 forever).
- So the processors that halt are all processors of the node named by the first argument, each one itself, when the route is 0 and the second argument is 0. A processor on another node, or any processor when the route is not 0, only waits.
- The fatal stop `0xff4e2c30` calls the tail with the node, 0 and 0 (`0xff4e2d3c`), so it always takes the route-0 path and, with the second argument 0, the halt path when the node matches. The first argument at the silence site is the 16-bit word at offset 0 of the request context (`0xff495000`); that this is the local node for an L1 request and the router object's node for a router mailbox request is inferred, not traced. The tail has three direct callers: `0xff4e2d3c`, `0xff4d411c` (third argument 0, second argument taken from a register not traced) and `0xff46b8dc` (loads its third argument from memory; not traced). The fatal stop has seven direct call sites: `0xff4514bc` (code 138), `0xff48294c`, `0xff48796c`, `0xff49500c` (code 141, the silence), `0xff4a07ec`, `0xff4e2c0c`, `0xff4ff4bc`; only the first and fourth were decoded for the code.

**Does a one-node 4700 model (one SHub 2, no routers) reach it?** Not through discovery: with both ports down no router, TIO or neighbour request is made (section 8a). It reaches the halt only through another fatal stop, and the one that needs no discovery is the shared L1 request worker (`0xff494e20`, silence site `0xff49500c`). The conditions the model must meet to stay clear of it:

1. Every L1 request the worker sends gets a complete, check-valid reply frame within 3,000,000 units of the send (the reply header must be `0x20 | handle`), or CPUID register 2 reads `0xaeeeeeee8badbeef`, which makes the worker return -24 before sending anything and skips the stop.
2. The transmitter is free within 50 tries of 500 units; otherwise the status is -26, which is soft and not a stop.
3. No other call site of the fatal stop is reached: any of the seven sites above is an error exit, and each would halt every processor of the node (route 0, node equal to the local node id register, second argument 0). Which error each site reports was not decoded except the two named.
4. If a stop is reached anyway, `0x2_1006_0f00` bits 47:32 equal the node id the stop was given for the node to halt; with a different value the processors only wait 300,000 units and return, and the run continues.

Established for the control flow of the tail and its tests; inferred for the node the silence site passes; unknown for the sites not decoded.

## 9. TIO mailbox registers

The TIO class uses the same transfer entries as the router (`0xff4a2d20`, `0xff4a29a0`, `0xff4a30b0`, `0xff4a3930`) but its slot `0x268` (`0xff4a63d0`) maps controller index i to the TIO register `0x9003_8000 + 0x80 * i` (`dep.z r8=r32,7,25`, `movl r14=0xffffffff90038000`, `zxt4`). So the four identity requests about a TIO's module reach `0x9003_8000` (send data), `0x9003_8080` (send status), `0x9003_8100` (receive data) and `0x9003_8180` (receive status), with the same word protocol and the same 5 s, 3 s and halt rules as the router's. Established (entry and constants); what a TIO answers is the neighbour page's open item.

## 10. Unknown, and what would settle it

- **What the router's controller answers on a real IRU** (rack, bay, slot, slab, type letter) and whether the router board's controller sits behind this mailbox on the 4700 at all. Route: a 4700 boot capture, or the controller firmware for the router board; the sysco repository has the node-side requests only.
- **The header byte and exact address word of the SHub 2 request frame**: read only on SHub 1. Route: `0xff499650` and `0xff4a08d0` (the link layer) in this image.
- **Which reply type selects which message** on SHub 2 (4, 5, 6): `0xff41bd10` and the table at the strings above were not read. Route: read those two functions.
- **Numbering and table distribution through a router** (section 8). Route: `0xff455e80` and `0xff471a80` in this image.
- **Whether hardware halts on a silent router mailbox.** The code does; a real silent mailbox may not look silent. Route: a 4700 capture with a router that has no controller, or none (no software depends on the answer).
- **What the hardware does with later route nibbles** (neighbour page, item 9): as stated there.
- **Which discovery loops change behaviour above four nodes.** Unknown: no instruction read switches at a count of four. The count-dependent places found are the L1 reply to request `0x0010` (at most four nodes and sixteen processors per L1, otherwise status -100, [l1-requests.md](../../software/firmware/snprom/l1-requests.md)), the `SHARING_MODE` thresholds (fewer than 32, 64 and 128 nodes, [shub2.md](shub2.md#2-the-identification-register)), the crawl over the growing object list, the wait for peers (`0xff450750`, from index 1), the tree barrier (children 2i+1 and 2i+2, `0xff44b420`), numbering (`0xff455e80`) and distribution (`0xff467320`). The numbering and barrier loops were not read to their bounds. Route: read those four routines for a node-count comparison, or a capture of a larger system.
