# SHub 2: how the PROM merges objects in its NUMAlink discovery (geoid compare, TIO, loop-back)

Question. In the SHub 2 PROM's discovery, what makes two objects one for the "Found N objects (...)" count, is a TIO whose geoid matches another chip
counted once, and does the loop-back (the node meeting itself through a TIO or router) get dropped as a duplicate? The mechanism and its SHub 1 form
are on [the SHub 1 page](../../software/firmware/snprom/numalink-object-count.md); the SHub 2 crawl is on [the neighbour page](shub2-numalink-neighbour.md).

Image: `shub2snprom.bin` (snprom 10.54 build 70399, SAL 1.54, sha256 `3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793`), read in a
flat `ia64-linux-gnu-objdump` listing at base `0xff400000` (slots are bundle +0, +6, +c). Nothing was run and no hardware was read. An independent reviewer re-derived the
comparison, the builders and the failure path from the listings; the corrections are in the commit history. **Grades** as on the neighbour page: *established* is read in the listing, *inferred* is reasoned, *unknown* is not settled.

## The code is the SHub 1 code (established)

Compared instruction by instruction in the two listings (slot text with the bundle templates and `nop`s dropped, branch targets taken relative to the
function start); the only differences are listed:

| SHub 2 | SHub 1 | Result |
|---|---|---|
| `0xff426220` geoid compare (`0x460` bytes) | `0xffa11ab0` | identical |
| `0xff4260f0` module, `0xff426130` slot, `0xff426180` slab, `0xff4261d0` kind accessors | `0xffa11980`, `0xffa119c0`, `0xffa11a10`, `0xffa11a60` | identical |
| `0xff426680` geoid builder (`0x220` bytes) | `0xffa11f10` | identical except the target of its one external call (a 12-byte clear, `0xff427b80` and `0xffa15b80`) |
| `0xff44dad0` insert (`0x4d0` bytes) | `0xffa450e0` | identical except the compare it calls (`0xff426220`), the print routine it calls and one string pointer (`PCFG_SIZE is too small!`) |
| `0xff470e40` NL4 router identity method (slot `0x1c0`) | `0xffa67070` | identical except three call targets: the `SCRATCH0` reader (`0xff470670`, `0xffa668b0`), the builder and a print routine |

So the key, the masks and the counting are those of [the SHub 1 page](../../software/firmware/snprom/numalink-object-count.md#what-one-object-is-established): the
module word ANDed with `0xffffffffffff00ff` (rack and bay compared, type byte not) and compared as 32 bits (the `mov r37=-65281` at `0xff426256`, the
`and`s at `0xff4262d6` and `0xff4262f6`), then slot (unsigned nibble), slab (signed nibble), kind, and for kinds 5 to 7 geoid bytes 8 and 9. An equal
key makes `0xff44dad0` store the existing index and return 0 (`0xff44db96` to `0xff44dbac`) without adding or counting anything. The class counters
are bumped only for a new entry (`0xff44de10`); the class comes from method slot `0x190`, read in the three SHub 2 tables: `0xff469740` (SHub 2,
part `0x254`) returns 1, `0xff470d40` (NL4 router, part `0x239`) returns 2, `0xff46dc40` (TIO, part `0x4422`) returns 3. There is no NL3 table in this
image. Builder layout, from the listing: bytes 0 to 3 module word, byte 4 kind (above 7 becomes 0; 0 returns an all-zero geoid), byte 5 slot in the
high nibble and slab in the low, bytes 8 and 9 the extra fields of kinds 5 to 7; the geoid kind 1 carries only the module word.

## Where each kind's geoid comes from (established)

| Object | Builder call | Kind | Module word | Slot | Slab |
|---|---|---|---|---|---|
| the local SHub 2, entry 0 | `main` (`0xff42b9c0`) calls `0xff4c9990(2, nasid)` at `0xff42bd2c`; that routine is a second builder (it clears 12 bytes, stores the kind and fills the module word, slot at bits 47:44 and slab at bits 43:40 itself, and never calls `0xff426680`) | 2 | `0xff4924e0` (system-controller module id, request `0x0003` as on SHub 1), packed `rack << 16 \| type << 8 \| bay` | `0xff492540` | `0xff4925c0` |
| a SHub 2 reached over a port (and the local node on the loop-back) | `0xff469f90` calls `0xff469420`, then the pushed-data reader `0xff4a1310`, then the builder at `0xff46a05c` | 2 | pushed-data word `0x1003_8200` (address from method slot `0x278`, `0xff4a8e80`): rack bits 34:26 and bay bits 25:20 packed with the fixed type 99 by `0xff48efe0` (`rack << 16 \| type << 8 \| bay`, decode at `0xff4a1590`) | bits 38:35 | bits 18:16 |
| a TIO | `0xff46e2c0` calls the builder at `0xff46e3dc` | 4 | the TIO's pushed-data module with its type byte replaced by bits 30:23 of the TIO's `SCRATCH1` word | the TIO's pushed data, bits 38:35 | bits 18:16 |
| an NL4 router | `0xff470e40`, builder at `0xff470f4c` | 3 | the router's `SCRATCH0` bits 31:0 | bits 45:42 | bits 35:32 |

The router's word is made as on SHub 1 (`0xff470670`: three controller requests through the router's mailbox, `0xff4931e0` module id, `0xff4933a0` slot,
`0xff493580` slab; the packing `dep` at `0xff4709bc` and `0xff470a7c` matches `0xffa66bfc` and `0xffa66cbc`), so the router answer on the SHub 1 page applies
unchanged: identity is the router's system-controller answers, nothing in its registers.

## Failed reads give a kind-0 geoid (established)

When `0xff4a1310` fails (the pushed-data word's low byte is not `0x6c`: extracted at `0xff4a156c`, compared at `0xff4a1570`; a never-written `0x1003_8200` reading 0 gives this),
the callers print "shub2_discover: sysctl_get_pushed_data failed" (`tio_discover:` for a TIO), store -1 in the module word, the slot byte, the slab byte and the
partition byte and **set the kind to 0** (`mov r36=r0` at `0xff46a0d6`, `mov r37=r0` at `0xff46e456`; the stores are `0xff46a0d0` to `0xff46a11c` and, for a TIO,
`0xff46e450` to `0xff46e49c`). The builder given kind 0 returns an all-zero geoid whatever the other arguments, and the compare reads any kind-0 geoid as
module -1, slot 255, slab -1, kind 0. So every failed object is equal to every other failed object, a failed SHub 2 and a failed TIO included, and none is
equal to a healthy object (the compare reads slot 255 for kind 0 and a healthy slot is at most 15, and the kinds differ).

## The two questions

**A TIO whose geoid matches another chip: counted once?** Only if the other chip is also a TIO (or both reads failed, see above). The key includes the kind byte (the compare's fourth
step), and the TIO's kind is 4 (`mov r37=4` at `0xff46e2f0`), the SHub's 2 and the router's 3. So a TIO and a SHub 2 with identical rack, bay, slot and
slab are two objects; two TIOs with identical rack, bay, slot and slab are one, counted once as an iochipset, and the second is only a link. Established
by the compare and the kind constants. Which values a real TIO's controller reports for rack, bay, slot and slab on a Prism or an Altix 4700 is not
read: **unknown**, see [the blade identity text](../../platforms/sn2/altix-4700-discovery.md) ("no source states the slab numbering of the SHub and TIO on an
expansion blade"); a model must give each TIO a distinct tuple unless it wants them merged.

**Is the loop-back dropped as a duplicate (the neighbour page's open item on the local node's geoid)?** Settled from the code, established. The
loop-back reaches `0xff469f90`, which builds a kind-2 geoid from the pushed-data word `0x1003_8200`; the local entry 0 is a kind-2 geoid built by
`0xff4c9990` from the controller's answers. The two are equal, and nothing is added, exactly when the pushed-data word's rack (34:26), bay (25:20),
slot (38:35) and slab (18:16) equal the controller's answers (`0x0003` rack and bay, `0x0013` slot, `0x000e` slab). The type letter (the pushed-data
decode fixes it at 99, `0xff4a159c`) and the partition byte are not compared. Consequences for a model:

- The word and the controller must agree on rack, bay, slot and slab. On SHub 1 the controller writes the word itself at reset (established in the sysco repository); on SHub 2 that is inferred. Where it does, they agree by
  construction; a model that leaves `0x1003_8200` at 0 makes the read fail, the loop-back geoid kind 0, and the local entry (kind 2) differs: the
  PROM adds the node a second time and prints "Found 3 objects" for a lone SHub 2 and a TIO (inferred as a run result; the code path is established).
- With the controller's answers also failing for the local node the two would not obviously become equal (the local builder `0xff4c9990` was not read for a failed reply); that is not a state to model.
- The same rule governs every loop-back, through a TIO (route `0x11`) or through a router: the request ends at the node's own vector target, which
  answers with its own chip word, so the same kind-2 geoid is built from `0x1003_8200`. A second SHub 2 node cabled in merges with the first only if
  all four fields agree, so the two nodes of one brick must differ in slab, as on SHub 1
  ([the two-node brick](../../software/firmware/snprom/numalink-neighbours.md#a-second-node-that-runs-its-own-prom-the-two-node-brick)).

**Routers on SHub 2.** Same code as SHub 1: two NL4 routers whose controller answers agree on rack, bay, slot and slab are one object. The numbering a real
4700 or 450 presents is a printed label only ("Slab 0" and "Slab 1" for the 450's two router boards, router boards in slots 10 and 11 of the 4700 IRU,
[altix-4700-iru.md](../../platforms/sn2/altix-4700-iru.md#chassis)); whether the controller reports those in the PROM's answers is inferred, not read. The router's three requests, their registers and what the PROM does when a router's mailbox answers with an error, with silence, or not at all (a module id of -1 gives kind 0 and merges every failed object; silence halts the processor; the slot and slab tests for 255 and -1 can never fire for a router because both fields are 4 bits) are on [the router discovery page](shub2-router-discovery.md#4-router-identity-0xff470e40-calling-0xff470670-established).

## Still unread

The request numbers of the SHub 2 helpers are read: `0xff4924e0`, `0xff492540` and `0xff4925c0` call `0xff48f3d0`, `0xff48f620` and `0xff48f810`, and `0xff4931e0`,
`0xff4933a0` and `0xff493580` call the same three; those reach `0xff48e9e0` (request 3, `mov r44=3` at `0xff48ea66`), `0xff48ebb0` (`mov r43=19`) and `0xff48ee60` (`mov r41=14`),
the SHub 2 routines of the same frame shape as the SHub 1 `0xffa7ca10`, `0xffa7cbe0` and `0xffa7ce90` (their bodies were not diffed), so module id, slot and slab are requests `0x0003`, `0x0013` and `0x000e` here too (the
SHub 2 helpers differ from the SHub 1 ones in the processor-id field width they read from `cr.lid` and in their call targets only). `0xff493750` was not read. The source of the TIO's `SCRATCH1` word for the type byte (`0xff46e386`) was not traced. The ports and the TIO's later use of the
partition byte are as on the neighbour page.
