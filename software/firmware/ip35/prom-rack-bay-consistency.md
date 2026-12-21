# IP35 PROM: what "L1 provides an inconsistent rack and bay location" compares, and when it runs

This page reads the PROM routine that prints the message `peer_iobrick_type_get: L1 provides an inconsistent rack and bay location`: what it compares, which nodes reach it, and what it does for an I-brick in rack 101 cabled to module 001c10 of an Origin 3800. The separate duplicate rack/bay panic is on [the module-id page](prom-module-ids.md).

Labels as in [AGENTS.md](../../../AGENTS.md). Addresses are of the unpacked `ip35prom` segment of SGI Version 6.210 (sha256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`, load address `0x1fc00000`). Nothing was run.

## Answer

The check compares, for one brick, the rack and bay the PROM used to address the brick's L1 with the rack and bay that L1 returns in its answer to request `0x0003`. It is reached only for a node whose hub-special identity word has bits 15:12 equal to `0xc` (the PE-brick board class that [the module-id page](prom-module-ids.md) also treats separately). It is not reached for a compute-brick node, so it does not run for an I-brick cabled to a C-brick on an Origin 3800. For rack 101 cabled to 001c10 the check is not evaluated: it neither passes nor fails. Grade: **inferred**. The routine and the test in front of it are established; that a real 3800 C-brick never reports `0xc` in those bits is **inferred** from the PROM's own use of that class for PE bricks and from the public OpenBSD board-type constants (class `0x70` for I/O bricks as cited on [the X-brick page](../../../platforms/bricks/xbrick.md)); no capture of a 3800 C-brick's word is held.

## The routine `0x1fc4e6cc` (established)

The message has one reference, at `0x1fc4e810`, inside this routine. Arguments: the L1 client handle, a rack, a bay and a pointer for the brick-type character.

1. It forms the destination `rack << 18 | bay << 12` (`0x1fc4e6fc`, `0x1fc4e704`), the concrete form of an L1 address. The compute-brick path uses the same layout with the rack and bay fields all ones and a top nibble of 4 (attached) or 0 (local).
2. It opens a sub-channel to that destination, sends request `0x0003`, and parses the first integer of the reply. The type character from the reply is stored through the output pointer before any comparison.
3. It unpacks the reply integer as rack `(word >> 6) & 0x3ff` and bay `word & 0x3f` (`0x1fc4e7c4` to `0x1fc4e7dc`) and compares each with the arguments (`bne` at `0x1fc4e7d0`, `beq` at `0x1fc4e7e0`).
4. A mismatch prints the message (`0x1fc4e810`). Match and mismatch both return 0 (`0x1fc4e818`), so the caller goes on with the type the L1 gave. Only a transport or parse failure (negative result) stops it.

So the condition is `reply.rack == given.rack && reply.bay == given.bay`, in 10 and 6 bits. It reads no cabling, no NASID-derived number and no neighbouring brick.

## Where the expected rack and bay come from (established)

Callers of `0x1fc4e6cc`: `0x1fc4ee20` (in the peer I/O-brick type probe, `0x1fc4ecf8`), `0x1fc53e00` (a wrapper at `0x1fc53df0`), `0x1fc576d0` (the per-node module-identity routine, `0x1fc57620`) and `0x1fc62bf0` (the I/O link check, `0x1fc62ae8`). I read the test in front of three of them: a 64-bit read of the node's hub-special word, masked with `0xf000` and compared with `0xc000` (`0x1fc4ed3c`, `0x1fc57638`, `0x1fc62b64`). The wrapper's two callers (`0x1fc573b4`, `0x1fc57610`) were not followed back to such a test.

Every caller takes the expected rack and bay from the routine at `0x1fc57834`: it loads a pointer from a global table, reads a halfword at `pointer + (nasid << 33)`, and splits it as rack `(h >> 6) & 0x3ff` and bay `h & 0x3f`. That halfword is the rack/bay latch of the Origin 300 base I/O board interface. The routine always returns 0, so the `Could not read rack and bay location of PEBrick` line that follows a non-zero return (string at file offset `0x6f5a0`) is dead code in this image. Who writes the latch is **inferred** to be the controller itself at start-up; the check is then a self-consistency test between the L1's serial answer and what the same L1 stored.

## Why a 3800 I-brick never reaches it (established for the routing)

Any identity word other than `0xc000` goes the other way, to `rack-bay-type-attached` (`0x1fc4e494`, called at `0x1fc4ed70`, `0x1fc4ed90`, `0x1fc4edb8`, `0x1fc4ee48`, `0x1fc5e498`, `0x1fc5e4b4` and `0x1fc62b8c`). It sends the same request to a wildcard destination and unpacks rack and bay into the caller's variables with no comparison. The nodes the PROM walks on a 3800 are C-brick hubs; an I-brick has no hub and no NASID, so it is never the NASID argument. Its L1 is reached through the C-brick's attached wildcard, and the rack and bay it reports are accepted as reported. Nothing compares rack 101 with rack 001 across the cable.

## Unknown

- The real identity word of a 3800 C-brick: no capture or trace of the word at hub-special `+0x3400000` of a 3800 is held.
- Whether another PROM check compares racks or topology under a different message, and whether the IRIX kernel applies its own uniqueness check to the multi-rack case; only this one string was followed.

## Sources

- SGI Version 6.210 IP35 CPU PROM, routines named above.
- OpenBSD `sys/arch/sgi` `mnode.h`, as cited on the X-brick page, for board class values (not re-read here).
