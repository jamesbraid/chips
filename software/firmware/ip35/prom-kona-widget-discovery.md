# IP35 PROM 6.210: how a graphics widget on a node's crossbar becomes a KLCONFIG graphics board

Question. Does the IP35 PROM need anything beyond widget part 0xc102 and `XG_CONFIG` (widget +0x64) bits 2:0 = 0 to build the KLCONFIG graphics record for an InfiniteReality pipe that sits directly on port 10 of a node's PIC crossbar (part 0xd100), with no I/O brick between and no L1 request for the brick type? On an Onyx 3000 the pipe sits behind an I-brick's Xbridge instead; this page reads the path that serves both.

Method. `promkit unpack` of the 6.5.30 `ip35prom.img` (segment `ip35prom`, SGI Version 6.210, SHA-256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`, load address 0x1fc00000) and `objdump` of the segment. A small script resolved the lui/daddiu pairs that build string addresses (not committed; it prints nothing the listing does not show). Nothing was run. Addresses below are image addresses. Ratings follow [AGENTS.md](../../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown. The kona repository's `devices/xg/README.md` covers the same classifier in the IP27 node PROM and the widget's own registers; its note that the IP35 PROM was not read is what this page fills in.

## Answer

Yes, more is needed, and an I/O brick is not part of it: the PROM never tests for one on this path. Beyond the two stated conditions it needs:

1. link 10 of the crossbar reported alive and present (`0x1fc4f3ec`), and not marked as the host link;
2. the widget to answer an identity read with part 0xc102 and to accept the widget-control read-modify-writes;
3. the L1 type request to be answered, **unless** `0x1fc68ba0` skips it (section 3). The crossbar set-up (`0x1fc4d7a0`) calls `0x1fc68ba0` before the pipe is probed unless the node's local-block word at `0x9000000014000000`, masked with 0xf000, equals 0x8000 or 0x4000. The KONA board build (`0x1fc4acd0`) skips its direct call only for 0x4000, not 0x8000, and its node-level NIC read calls `0x1fc68ba0` again (`0x1fc1daa0`) whatever that word says;
4. a NIC read of the pipe, through the widget's one-wire port at +0x98 or through the node-level reader, chosen by the same test;
5. node memory for the board record.

So "no L1 type request" holds only where `0x1fc68ba0` itself returns 0 without asking: the target node's `0x34000000` word, masked with 0xf000, is 0x8000, 0x4000 or 0xc000, or a cached zero answer is recorded. The local-block word alone does not decide it. What an IP53 compute node reads there is not in the held captures, so it is **unknown**. A pipe on port 10 also needs a hub widget number other than 10 (section 4).

## 1. From the node to the 0xc102 handler (established)

| Step | Where | What it does |
|---|---|---|
| per-node entry | `0x1fc6017c` (callers `0x1fc4f2fc` in the PE-brick set-up, `0x1fc580fc`, `0x1fc609d0`) | Takes a node record (nasid in the halfword at +32) and flags. A guarded read (`0x1fc6b934`, `0x1fc6b99c`) fetches the identity word at +4 of the node's widget 0 (address `0x9200000000000000 + (nasid << 33)`); a failed read prints and returns 0. Part number is bits 27:12. |
| dispatch on widget 0 | `0x1fc60264`-`0x1fc603f8` | 0xd000, 0xd100 and 0 go to the crossbar walker `0x1fc4afbc` (call at `0x1fc6035c`); 0xc002 and 0xd002 go to the bridge handler `0x1fc4b384`; 0xc003 and 0xc013 go to `0x1fc4ab14` (`0x1fc60404`); **0xc102 goes to `0x1fc4adf4`** (`0x1fc603dc`; a pipe that is the node's own widget 0, as on the graphics blade); 0xc110 is the host and returns; any other part ends at a message that is printed only when the flags ask for one. |
| crossbar set-up | `0x1fc4dcd8(nasid)` (callers `0x1fc4e900` and `0x1fc4e9fc`; the host-port page covers it) | For parts 0xd000 and 0xd100 it calls `0x1fc4d65c(nasid, hub number, other port)` (`0x1fc4def0`), see section 4. |
| crossbar walker | `0x1fc4afbc(widget base, flags, record, part)` | For 0xd000 and 0xd100 it builds the crossbar's own board record (`0x1fc4a9b8`, type byte 0x42, NIC labels "MODULEID", "Serial:", "Laser:"); for part 0 the midplane record (`0x1fc4a758`, type 0x41); any other part prints "Unexpected widget part number: 0x%x" and builds nothing. It reads the hub's widget number (`0x1fc53208`, low four bits of the I/O interface's widget-control word, see [the host-port page](prom-host-xio-port.md)), checks the master link (`0x1fc4c440`), records present-but-dead links (`0x1fc4a500`, type byte 0x70) and loops over links 8 to 15 (`0x1fc4bdec`). |
| link usable | `0x1fc4f3ec(xbow base, link)` | True when the link status word (+0x114 + 0x40 x (link & 7)) has bit 31 and the auxiliary word (+0x13c + ...) has bit 5. A present link that is not alive prints "WARNING: xbow_base: 0x%lx link: %d Widget present, but link not alive!" (string `0x1fc885c0`) and is skipped. For part 0xd100 link 15 is accepted whatever either word says (both are read first). |
| link flags | `0x1fc4bdd4(base, link)` | Returns bit 0 of a software word at +0x11c + 0x40 x (link & 7), which the PROM zeroes at `0x1fc4bd64` and later sets. When it is set the walker takes the link's part as 0xc110 (the host) without reading it (`0x1fc4b190`). Otherwise `0x1fc4ea30` -> `0x1fc17354` does a guarded read of the link's widget identity; failure prints "Reading link %X (addr 0x%lx) failed". |
| dispatch per link | `0x1fc4b100`-`0x1fc4b2f4` | Part 0xc102 -> `0x1fc4adf4` (`0x1fc4b2f4`); 0xc013 -> `0x1fc4ab14` (`0x1fc4b224`); 0xc002, 0xd002, 0xd102 -> `0x1fc4b384` (`0x1fc4b1fc`); 0xc104 -> `0x1fc4a068`; others take the generic "New Widget %x connected to HUB." path (`0x1fc4b128`, string `0x1fc87ee8`). |

A pipe on link 10 of the PXBOW therefore needs no brick-specific step in the walker: link 10 is an alive, present, unflagged link whose widget answers 0xc102.

## 2. What the 0xc102 handler does (established)

`0x1fc4adf4(widget base w, part, flags)`:

1. Rewrites widget control at w+0x24: bits 15:12 and 3:0 cleared, bits 3:0 set to bits 27:24 of w (the widget's own number) and 0x3000 ORed in (`0x1fc4ae0c`-`0x1fc4ae30`). Same as the IP27 classifier in the kona repository.
2. Reads w+0x64 and masks bits 2:0 (`0x1fc4ae38`). Value 0 jumps to `0x1fc4afac`, which calls `0x1fc4ab14`; value 1 builds a board named from the NIC "Name" label with type byte 0x69 (`0x1fc4ae7c`-`0x1fc4af2c`; another subsystem on part 0xc102, **inferred** to be the digital-video board the dm2 page of this repository describes); any other value prints "Note: Found gfx widget with unknown subsystem" (string `0x1fc883d8`) and returns 0.

`0x1fc4ab14(w, part, flags)` repeats the control rewrite, then clears bits 31:17 and ORs in bit 26 (`0x1fc4ab30`-`0x1fc4ab94`), and for part 0xc102 tests w+0x64 bits 2:0 again (`0x1fc4ac44`); zero continues at `0x1fc4ad88`, anything else returns 0 with no record. That path:

- picks board type byte 0x51 (the published `KLTYPE_GFX_KONA`) and the name "kona" (string `0x1fc88378`); the same routine gives 0x53 "mgras" for 0xc003 and 0x54 "odsy" for 0xc013, and 0x50 "unknown_gfx" otherwise (strings at `0x1fc88380`, `0x1fc88388`, `0x1fc88390`);
- takes the NIC address as w+0x98;
- reads the 64-bit word at `0x9000000014000000` and masks 0xf000; if it equals 0x4000 it takes the node-level NIC read, else it calls `0x1fc68ba0(nasid)` and takes the one-wire read when that returns 0 and the node-level read otherwise (`0x1fc4ac98`-`0x1fc4acd8`);
- allocates the board record (`0x1fc44d7c`, node memory through `0x1fc54a90`; failure prints "init_klcfg_graphics: Cannot allocate board struct"), stamps type byte 0x50 then 0x51 at +5, structure type 10 at +0, the widget number at +32 and the nasid at +34, copies "kona" to +153, and calls the component allocator `0x1fc58a88` with structure type 10 (the published `KLSTRUCT_GFX`; failure prints "init_klcfg_graphics: Cannot add component. Node %d");
- copies the NIC string into node memory and stores its address in the component at +92 (`0x1fc4ad38`-`0x1fc4ad78`). An empty string does not stop the record; a failed allocation skips the copy. The return values of both NIC reads are ignored (both paths rejoin at `0x1fc4abd4`).

## 3. The NIC read and the L1

- **One-wire read at +0x98 (established for the call chain, unknown for how it ends).** `0x1fc49b84(w + 0x98, buffer)` calls the one-wire string reader `0x1fc2ae88`, which sets up a state machine (`0x1fc2ae60`) and calls `0x1fc2ab98` until it returns non-zero. The widget registers it touches are the ones the kona repository's `devices/xg/README.md` ("The 0x98 one-wire accessor") describes from the IP27 PROM. Whether the loop ends if the widget never answers is **unknown**: the inner wait at `0x1fc2aee0` is bounded (1000 polls of 20 microseconds), the outer loop was not shown to be.
- **Node-level read (established for the call chain, inferred for its L1 use).** `0x1fc62fe8(buffer, nasid, 0x800, 0)` -> `0x1fc42020` -> `0x1fc1da84` -> `0x1fc500a8`. `0x1fc1da84` calls `0x1fc68ba0` and reads the same local-block word, then passes `0x1fc500a8` a mode of 3 (word reads 0x4000), 2 (`0x1fc68ba0` non-zero) or the caller's argument (0). That it reaches the L1 in modes 2 and 3 is inferred from the mode split and the routine names around it, not read to the end.
- **The node test `0x1fc68ba0(nasid)` (established).** It reads the identity word at `(nasid << 33) + 0x9000000034000000` and masks 0xf000; 0x8000, 0x4000 and 0xc000 return 0 (an I/O-class node, no L1 involved). Otherwise it consults a node-local scratch word (`0x9200000001608008`: bit 61 records that the L1 was asked, bit 62 that the answer was non-zero) and, when bit 61 is clear or bit 62 is set, issues the L1 brick-type request (`0x1fc44ba4`, request code 0x0003, described on the host-port page) and maps the answer character ('7' to 1, '8' to 2, '9' to 3, '0' to 4, 'Q' to 5, others 0). A failing request prints a message at `0x1fc68d10`. The immediates are `0x34000000` and `0x14000000`, eight hex digits; the host-port page abbreviates the first to `+0x3400000`.

The brick type the L1 returns never decides whether the board record is built; it only changes which NIC reader runs and, in the crossbar set-up, which branch of `0x1fc4d65c` is taken.

## 4. Why the hub's widget number matters for port 10 (established code, inferred hardware)

The walker treats a link whose software flag (bit 0 at +0x11c) is set as the host (part 0xc110) and never probes it. For a node whose widget 0 is a crossbar of part 0xd000 or 0xd100, `0x1fc4dcd8` calls `0x1fc4d65c(nasid, hub number, other port)` with other port 11 when the hub number is 10 and 10 otherwise (`0x1fc4ded8`-`0x1fc4def4`). `0x1fc4d65c`:

1. tests the other port with `0x1fc4f3ec` (alive and present; `0x1fc4d750`) and leaves the flag unset when it fails (branch `0x1fc4dad8`, not read);
2. if the local-block word at `0x9000000014000000` masked with 0xf000 equals 0x8000 or 0x4000, or `0x1fc68ba0` on the local nasid returns non-zero (`0x1fc4d760`-`0x1fc4d7b0`), ORs 5 (bits 0 and 2, "enabled" and "master") into the flag word of the link numbered by the hub number and prints "%s %d SN[012] master is 0x%x" (string `0x1fc887b8`; `0x1fc4d7e8`-`0x1fc4d7f0`);
3. otherwise reads the node's `0x34000000` word and, for I/O-class nodes, goes on to the I/O-brick branches ("iobrick_type= 0x%x", `0x1fc4d800`-`0x1fc4d8b4`), which do not set the host flag the same way.

So on an IP53 node with the pipe on port 10:

- the pipe's link must be alive and present for the PROM to flag the host link at all, which is the same condition the walker later applies to probe it;
- the hub number must not be 10: with hub number 10 the other port is 11 and link 10 becomes the host link, which the walker never probes as a widget; hub number 11 (the value the host-port page infers for an Onyx 350) leaves port 10 as the other port;
- the node's local-block word and the L1 brick type decide the branch; on a compute node the "SN[012] master" branch needs one of them to say so.

The hub number a real IP53 node reports stays **inferred** (host-port page).

## What is not settled

| Item | What would settle it |
|---|---|
| What an IP53 node's words at `0x9000000014000000` and `0x9000000034000000` (plus `nasid << 33`) read, so whether the PROM asks the L1 for the brick type on this path | a verbose PROM trace of an Origin 350 or Onyx 350 (L1 `debug 0x10d`), or a read of those two words |
| Whether the one-wire read at +0x98 ends when the widget never answers | read `0x1fc2ab98` and its callers `0x1fc2aa04`, `0x1fc2a734` to the end |
| Whether `0x1fc500a8` talks to the L1 in modes 2 and 3 | read `0x1fc500a8` and its callees |
| Meaning of widget-control bit 26, set at `0x1fc4ab94`, and of the 0x3000 field | the XG widget's register documentation (the kona repository's `devices/xg/README.md` names the register `XG_XT_CTRL` at +0x24 and leaves bit 26 open) |
| What the branch at `0x1fc4dad8` does when the other port is not usable | read `0x1fc4dad8` to its end |
| Whether the PROM later requires the board record's name or component fields for the console or graphics install | the install path behind "graphics install: searching for pipe %d" (see [the Onyx 3000 graphics-brick page](../../../platforms/bricks/graphics-topology.md), keyboard section) |
