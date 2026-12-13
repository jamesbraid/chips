# How the SAL 5.04 PROM counts and merges objects in its NUMAlink discovery

Question. The PROM prints "Found N objects (X chipsets, Y routers, Z iochipsets) in NNN usec" after its neighbour crawl. What makes two
things one object, which of an object's identities does the PROM read, and where does a router's come from? The crawl itself is in
[boot-sequence.md](boot-sequence.md#numalink-discovery-with-a-linked-port-the-neighbour-crawl-sal-504) and what a stand-in neighbour must answer is in
[numalink-neighbours.md](numalink-neighbours.md); this page is the identity rule. The SHub 2 image runs the same code, see
[the SHub 2 page](../../../devices/shub/shub2-object-count.md).

Image: `shub1snprom.bin` (snprom 10.54, SAL 5.04, sha256 `51ccf9ad830b85ee6c88d6d73d2512322a86454e63db51c57454679283a34617`), read in a flat
`ia64-linux-gnu-objdump` listing at base `0xffa00000` (slots are bundle +0, +6, +c). Nothing was run for this page and no hardware was read. An independent reviewer re-derived
the insert, the compare, the counters, the router path and the SHub 2 comparison from the listings; the corrections are in the commit history. **Grades.** *established*: read in the listing. *inferred*: reasoned, reason given. *unknown*: not settled.

Observation that prompted it (an emulator run, so inferred only for what hardware does): a model of a four-node machine with two NL4 routers,
whose two router controllers answered every identity request identically, printed "Found 5 objects (4 chipsets, 1 routers, 0 iochipsets)"; two
nodes with no router printed "Found 2 objects (2 chipsets, 0 routers, 0 iochipsets)". The reading below predicts both.

**Answer for a TIO whose geoid matches another chip (SAL 5.04, established; the compare `0xffa11ab0` was re-read in the listing: module word with the type byte masked out at `0xffa11b66` and `0xffa11b86`, then slot `0xffa119c0`, slab `0xffa11a10`, kind `0xffa11a60`, in that order, each returning on the first difference).** The PROM counts it once: sameness is the geoid key (kind, rack, bay, slot and slab; not the type byte, NASID, route or chip word), so a TIO and a SHub with equal rack, bay, slot and slab never merge because their kinds differ (SHub node 2, TIO I/O controller 4), while two TIOs with equal keys merge. **Unknown:** whether the Prism 4.65 image (snprom 10.15) dedupes the same way. That image is not in the workspace; it would be settled by reading its object-insert and compare routines (the 4.65 `tio_init` is at `0xffaadfd0`, [Prism page](../../../platforms/sn2/prism.md#sal-465-against-sal-504-ghidra-read-2026-11-22)).

## What one object is (established)

**Where objects are added.** `0xffa47290` (the crawl) adds the local node with `0xffa450e0` (call at `0xffa4753c`) and then walks the entry list
(72-byte entries, entry n at configuration record `+ 72 * n`, fields at `+48` to `+120`; the loop re-reads the entry count each pass,
`0xffa47706`, so entries added during the crawl are crawled too). For each linked port `0xffa45780` (the per-neighbour step) reads the far chip's identification word, calls the chip class's
identity method (slot `0x1c0`) to fill a temporary object whose 12-byte geoid sits at `+8`, and only then calls `0xffa450e0` to add it (call at
`0xffa45acc`). Nothing else in the step decides sameness: there is no test on the route, the serial, the NIC, the port or the chip word.

**The insert, `0xffa450e0`.** It walks the list (head index at record `+12`; next index, geoid and class at `+88`, `+56`/`+64` and `+90` from the entry's `record + 72 * n`) and calls
the three-way compare `0xffa11ab0` against each entry (call at `0xffa4517c`). A result of 0 stores the existing entry's index and returns 0 without
adding anything (`0xffa451a6` to `0xffa451bc`); a negative result inserts the new object in front of that entry; a positive one goes to the next
entry. Only a new entry is counted: its class comes from method slot `0x190` (`0xffa5d5c0` SHub returns 1, `0xffa642b0` NL3 router and
`0xffa66f80` NL4 router return 2, `0xffa61250` TIO returns 3), stored at entry `+90`, and the counter at `record + 20 + 4 * class` is incremented
(`0xffa45420`). The print at `0xffa47780` (string `0xffbb0e40`) shows the total at record `+16` and the class counters at `+24`, `+28` and `+32`
as chipsets, routers and iochipsets. So the figures count distinct geoids, not distinct chips.

**The compare key, `0xffa11ab0`.** The geoid is 12 bytes passed in two registers (8 and 4 bytes; the compare spills both to its frame): bytes 0 to 3 the module word, byte 4 the kind, byte 5 the slot
(high nibble) and slab (low nibble), bytes 8 and 9 extra fields for CPU, memory and PCI-card kinds. The compare checks, in order, and returns on
the first difference:

| # | Field | Accessor | Rule |
|---|---|---|---|
| 1 | module word, bytes 0 to 3 (`rack << 16 \| type << 8 \| bay`) | `0xffa11980` (-1 if the kind byte is 0) | both words ANDed with `0xffffffffffff00ff` (`mov r37=-65281`, `0xffa11ae6`, `and` at `0xffa11b66` and `0xffa11b86`), then compared as 32-bit values: rack and bay are compared, the type byte (bits 15:8) is not |
| 2 | slot, geoid bits 47:44 | `0xffa119c0` (255 if kind 0) | unsigned byte |
| 3 | slab, geoid bits 43:40 | `0xffa11a10` (-1 if kind 0) | signed 4-bit field |
| 4 | kind, byte 4 | `0xffa11a60` | unsigned byte |
| 5 | for kind 5, 6 or 7 only (`0xffa11d9c` on) | geoid bytes 8 and 9 | kind 5: byte 8, then byte 9 low nibble; kind 6: byte 8 only; kind 7: bytes 8 and 9. Kinds 1 to 4 end at row 4 |

The kind values are the Linux geoid types: 1 module, 2 node, 3 router, 4 I/O controller (a TIO), 5 to 7 card, CPU, memory. The PROM builds a router's
geoid with kind 3 (`0xffa67170`) and a TIO's with kind 4. The partition byte (`record +5` of the object), the NASID, the route, the serial and the
chip word are **not** in the key.

**Consequence.** Two objects of the same kind with equal rack, bay, slot and slab are one object. For routers this means two NL4 routers whose
identity requests return the same rack, bay, slot and slab are merged into one, whatever their serials, chip words, routes or port numbering. A
node and a TIO never merge, even with equal rack, bay, slot and slab, because the kinds differ (the table above, row 4). Inferred side effects of a
merge, from the call order: the second router has already been advertised and set up by its identity method (its `SCRATCH0` written, the
first-time set-up writes done, see [S2](numalink-neighbours.md#s2-a-stand-in-nl4-router-on-a-linked-port)) before the insert, but it never gets an
entry, so it receives no routing tables and no link record, and the ports behind it are not crawled through it.

## Where a router's identity comes from (established)

Not from the router ASIC's registers and not from a serial. The NL4 router's identity method is slot `0x1c0` of the table at `0xffbd8318`,
`0xffa67070`:

1. It calls `0xffa668b0`, which vector-reads router register `0x1000` (`SCRATCH0`) through `0xffa94a10` (the address `0x4000001000` is in the
   `movl` at `0xffa94a36`). A non-zero first read is taken as already advertised and used as it is.
2. A zero first read takes the router's lock (`0xffa9a6f0`) and reads `SCRATCH0` a second time ([S2 rows 3 and 4](numalink-neighbours.md#s2-a-stand-in-nl4-router-on-a-linked-port));
   a non-zero second read releases the lock and is used as it is. Only if it is still zero does the PROM advertise the router itself and ask the router's
   system controller three questions through the router's mailbox registers (`0x30`, `0x38`, `0x40`, `0x48`, [described here](numalink-neighbours.md#the-routers-l1-mailbox-s2-row-6)):

   | Helper | L1 request | Packed into `SCRATCH0` |
   |---|---|---|
   | `0xffa80dd0` module id | `0x0003`: rack and bay (`rack << 6 \| bay`) and the brick type letter, folded by `0xffa7d510` and packed by `0xffa7d010` | bits 31:0, `rack << 16 \| type << 8 \| bay` |
   | `0xffa80f90` slot | `0x0013`, first integer | bits 45:42 (low 4 bits), at `0xffa66bfc` |
   | `0xffa81170` slab | `0x000e` | bits 35:32 (low 4 bits), at `0xffa66cbc` |

   plus constant bits 58 and 39, and bit 41 when `0xffaac160` is non-zero; the word is written back to `SCRATCH0`.
3. `0xffa67070` then reads module, slot and slab out of that word and calls the geoid builder `0xffa11f10(3, module, slot, slab)` (`0xffa6717c`); the 12
   bytes go to the temporary object at `+8`. A module word of -1 (a failed module reply) builds a kind-0 geoid, and all kind-0 geoids compare equal.

The router chip's register 0 supplies only the part number (`0x239`), the arrival port (`INPORT`) and `POSITION`; no register read in the crawl returns
a serial or a NIC. The NIC of a board is asked for later, in the hardware-configuration build ("init_klcfg_hub: Could not retrieve EEPROM info"), not
during discovery.

**What a model must change to get two routers.** The object that answers the router's `0x0003`, `0x0013` and `0x000e` requests (the router's system
controller, as each router sees it through its mailbox) must return a different rack, bay, slot or slab for each router. The type letter does not
count and the serial does not matter. Seeding `SCRATCH0` differently per router would also give distinct geoids, but a non-zero first read makes the
PROM treat the router as advertised and skip its own set-up for it, so it is a different run.

**What hardware presents.** Not read from any hardware or any held capture: **unknown**. What is held:

- The Altix 3700 Bx2 CR-brick holds both NL4 routers and one L1 (guide 007-4377-002, p.72 and Figure 5-2 name them router A and router B;
  [altix-3700-bx2.md](../../../platforms/sn2/altix-3700-bx2.md)). That both routers then answer the same rack and bay, so that only the slab or slot
  answers can tell the two apart, is **inferred** (the module id is a brick property, [brick-identity.md](../../../platforms/sn2/brick-identity.md#the-module-id);
  no capture shows what the L1 answers to a router's request). That the L1 answers slab 0 for router A and 1 for router B follows the node convention (a C-brick's second node answers slab 1,
  [numalink-neighbours.md](numalink-neighbours.md#a-second-node-that-runs-its-own-prom-the-two-node-brick)) but is **inferred**, not read.
- An R-brick holds one router and has its own L1 ([bricks.md](../../../platforms/sn2/bricks.md)); two R-bricks differ by bay, which is the lowest
  rack unit the brick occupies ([brick-identity.md](../../../platforms/sn2/brick-identity.md#the-module-id)). Established for the module-id rule,
  inferred for the PROM's answer.
- The Altix 450 guide labels its two router boards "Slab 0" and "Slab 1", and the 4700 IRU's router boards are slots 10 and 11
  ([altix-4700-iru.md](../../../platforms/sn2/altix-4700-iru.md#chassis)), printed labels; that the L1 reports them in the PROM's slab and slot answers is
  inferred. These are SHub 2 generation machines; the Bx2 is SHub 1.

**Not traced.** What the later stages do with two routers that differ only in slab (the router board records the hardware-configuration build keys by
geoid, `0xffaa98c0`) was not read, so whether such a pair goes through board walk and routing programming cleanly is not established here.

## Questions answered

| # | Question | Answer | Grade |
|---|---|---|---|
| 1 | How does discovery classify and count an object, and does it dedupe? | By geoid: module word (rack and bay), slot, slab, kind, with the compare and masks above. It dedupes: an equal key adds nothing and returns the existing index. The class (`0x190`) gives chipset, router or iochipset. | established |
| 1 | Would two routers with equal module, slot and slab but different serials merge? | Yes. | established |
| 2 | Which identity does the PROM read for a router, and from where? | The router's system controller, three requests through the router's mailbox registers: `0x0003`, `0x0013`, `0x000e`. Not the router's registers, not a serial. | established |
| 2 | Is a NL4 router's slot and geoid read from an L1 reply, from the router ASIC's own NUMAlink read, or computed from the port or position? | From the L1 replies only: request `0x0003` gives the module word (rack and bay and brick type, bits 31:0), `0x0013` the slot (low 4 bits, bits 45:42) and `0x000e` the slab (low 4 bits, bits 35:32), asked through the router's mailbox (`0xffa80dd0`, `0xffa80f90`, `0xffa81170`). The ASIC's register-0 read supplies only the part number, the arrival port and `POSITION`, which choose the chip class and the router's role. Nothing is computed from the port number or the link's position. A non-zero `SCRATCH0` read first replaces all three requests. The SHub 2 image runs the same code. | established |
| 2 | What real hardware presents for two routers in one brick | Not documented. Equal rack and bay inside a CR-brick is inferred from the one L1; the slab and slot values are unknown, slab 0 and 1 inferred. | unknown, inferred |
