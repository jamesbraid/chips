# SHub 2: how the PROM merges objects in its NUMAlink discovery (geoid compare, TIO, loop-back)

Question. In the SHub 2 PROM's discovery, what makes two objects one for the "Found N objects (...)" count, is a TIO whose geoid matches another chip
counted once, and does the loop-back (the node meeting itself through a TIO or router) get dropped as a duplicate? The mechanism and its SHub 1 form
are on [the SHub 1 page](../../software/firmware/snprom/numalink-object-count.md); the SHub 2 crawl is on [the neighbour page](shub2-numalink-neighbour.md).

Image: `shub2snprom.bin` (snprom 10.54 build 70399, SAL 1.54, sha256 `3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793`), read in a
flat `ia64-linux-gnu-objdump` listing at base `0xff400000` (slots are bundle +0, +6, +c). Nothing was run and no hardware was read; not yet
independently reviewed. **Grades** as on the neighbour page: *established* is read in the listing, *inferred* is reasoned, *unknown* is not settled.

## The code is the SHub 1 code (established)

Compared instruction by instruction in the two listings, with branch and call targets and the global-pointer string offsets ignored:

| SHub 2 | SHub 1 | Result |
|---|---|---|
| `0xff426220` geoid compare (172 instructions) | `0xffa11ab0` | identical |
| `0xff4260f0` module, `0xff426130` slot, `0xff426180` slab, `0xff4261d0` kind accessors | `0xffa11980`, `0xffa119c0`, `0xffa11a10`, `0xffa11a60` | identical |
| `0xff426680` geoid builder (86 instructions) | `0xffa11f10` | identical |
| `0xff44dad0` insert (251 instructions) | `0xffa450e0` | identical except four string pointers |
| `0xff470e40` NL4 router identity method (slot `0x1c0`) | `0xffa67070` | identical |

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
| the local SHub 2, entry 0 | `main` (`0xff42b9c0`) calls `0xff4c9990(2, nasid)` at `0xff42bd2c`, which calls the builder inside | 2 | `0xff4924e0` (system-controller module id, request `0x0003` as on SHub 1), packed `rack << 16 \| type << 8 \| bay` | `0xff492540` | `0xff4925c0` |
| a SHub 2 reached over a port (and the local node on the loop-back) | `0xff469f90` calls `0xff469420`, then the pushed-data reader `0xff4a1310`, then the builder at `0xff46a05c` | 2 | pushed-data word `0x1003_8200` (address from method slot `0x278`, `0xff4a8e80`): rack bits 34:26 and bay bits 25:20 packed with the fixed type 99 by `0xff48efe0` (`rack << 16 \| type << 8 \| bay`, decode at `0xff4a1590`) | bits 38:35 | bits 18:16 |
| a TIO | `0xff46e2c0` calls the builder at `0xff46e3dc` | 4 | the TIO's pushed-data module with its type byte replaced by bits 30:23 of the TIO's `SCRATCH1` word | the TIO's pushed data, bits 38:35 | bits 18:16 |
| an NL4 router | `0xff470e40`, builder at `0xff470f4c` | 3 | the router's `SCRATCH0` bits 31:0 | bits 45:42 | bits 35:32 |

The router's word is made as on SHub 1 (`0xff470670`: three controller requests through the router's mailbox, `0xff4931e0` module id, `0xff4933a0` slot,
`0xff493580` slab; the packing `dep` at `0xff4709bc` and `0xff470a7c` matches `0xffa66bfc` and `0xffa66cbc`), so the router answer on the SHub 1 page applies
unchanged: identity is the router's system-controller answers, nothing in its registers.

## Failed reads give an all-ones geoid (established)

When `0xff4a1310` fails (the pushed-data word's low byte is not `0x6c`, tested at `0xff4a156c`; a never-written `0x1003_8200` reading 0 gives this), the callers print
"shub2_discover: sysctl_get_pushed_data failed" (`tio_discover:` for a TIO) and store -1 in the module word, the slot byte, the slab byte and the
partition byte (`0xff46a0d0` to `0xff46a11c`; for a TIO `0xff46e450` to `0xff46e49c`). The builder then makes module `0xffffffff`, slot 15, slab 15
(which reads as -1), with the object's own kind. Two such objects of the same kind are equal; one of them is equal to a healthy object only if that
object's module word is also all ones.

## The two questions

**A TIO whose geoid matches another chip: counted once?** Only if the other chip is also a TIO. The key includes the kind byte (the compare's fourth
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
  construction; a model that leaves `0x1003_8200` at 0 makes the read fail, the loop-back geoid all ones, and the local entry (healthy) differs: the
  PROM adds the node a second time and prints "Found 3 objects" for a lone SHub 2 and a TIO (inferred as a run result; the code path is established).
- With the controller's answers also failing for the local node (module word -1) the two all-ones geoids would be equal; that is not a state to model.
- The same rule governs every loop-back, through a TIO (route `0x11`) or through a router: the request ends at the node's own vector target, which
  answers with its own chip word, so the same kind-2 geoid is built from `0x1003_8200`. A second SHub 2 node cabled in merges with the first only if
  all four fields agree, so the two nodes of one brick must differ in slab, as on SHub 1
  ([the two-node brick](../../software/firmware/snprom/numalink-neighbours.md#a-second-node-that-runs-its-own-prom-the-two-node-brick)).

**Routers on SHub 2.** Same code as SHub 1: two NL4 routers whose controller answers agree on rack, bay, slot and slab are one object. The numbering a real
4700 or 450 presents is a printed label only ("Slab 0" and "Slab 1" for the 450's two router boards, router boards in slots 10 and 11 of the 4700 IRU,
[altix-4700-iru.md](../../platforms/sn2/altix-4700-iru.md#chassis)); whether the controller reports those in the PROM's answers is inferred, not read.

## Still unread

The four SHub 2 helpers `0xff4931e0`, `0xff4933a0`, `0xff493580`, `0xff493750` and `0xff4924e0` to `0xff4925c0` were matched to their SHub 1 counterparts by
shape and call position, not by re-deriving the request numbers; the neighbour page's open list keeps that item. The ports and the TIO's later use of the
partition byte are as on the neighbour page.
