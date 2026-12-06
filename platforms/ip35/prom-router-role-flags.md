# IP35 PROM: how the router role bits are stored, read back and printed, and what the L1 `router` command reports

This page records where the Origin 3000 PROM keeps a router's repeater and MetaRouter flags after discovery, which one wins when both are set, and the matching L1 reply text; the register decode itself is in [MetaRouter routes and roles](metarouter-route-and-roles.md#role-values-e-for-the-prom-i-for-the-pins).

Labels as in [AGENTS.md](../../AGENTS.md). Addresses are of the unpacked `ip35prom` segment of SGI Version 6.210 (sha256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`, load address `0x1fc00000`). L1 addresses are of the MIPS 2MB package (container index 2) of the 1.44.0 L1 firmware, loaded at `0xffe00000`.

## Does the nibble `0xc` set both flags? Yes

| Nibble in register `0x50` bits 23:20 | Bits 21:20 | Flag bits stored (1, 0) | L1 name for the value | Class the PROM prints |
|---|---|---|---|---|
| `0xf` | `11` | 0, 0 | ordinary | the third branch, `Adding HUBless rtr NIC` |
| `0xe` | `10` | 0, 1 | meta | `Adding meta router NIC` |
| `0xc` | `00` | 1, 1 | repeater | `Adding repeater router NIC` (bit 1 wins) |

Established for the PROM decode; the table's first column is the register as the PROM sees it. That the L1's value is what the register carries is **inferred**: the three values the L1 accepts fit the decode exactly, and no instruction that carries the L1 value to the register is known ([question](../../questions/ip35-router-role-nibble-path.md)).

## Storing the flags (established)

`discover_router` (`0x1fc264f0`, named by its own debug strings) vector-reads router register `0x50` into a stack slot (`li a2,80` at `0x1fc265a8`, through the read wrapper at `0x1fc5875c`). `0x1fc265d4` to `0x1fc265f8` shift the value right by 20, keep four bits, invert them (`nor`) and keep the low two. The result is ORed into the halfword at offset `0x26` of the router's 1 KiB record (`lhu` at `0x1fc265ec`, `sh` at `0x1fc26604`). Bits 23:22 are read and dropped. The routine then reads register `0x108` (stored in a halfword at `+0xc2`) and register `0x10` (`0x1fc26748`). A separate ORI of `4` into the same halfword at `0x1fc26774` is conditional on bit 63 of an earlier 64-bit read in the same routine and is not a role bit.

## Reading the flags back (established)

The routine at `0x1fc5a204` walks the record table for the routers of one module and prints one line per router. It loads the halfword at `+0x26` (`0x1fc5a2dc`) and tests, in this order:

1. Bits 14:12 non-zero, when a global word is set (`0x1fc5a2e0` to `0x1fc5a2e8`): the `Adding ft router NIC` line (fat-tree class).
2. Bit 1 (`andi 2`, `0x1fc5a2ec`): `Adding repeater router NIC`, class adder at `0x1fc5236c`.
3. Bit 0 (`andi 1`, `0x1fc5a3c8`): `Adding meta router NIC`, adder at `0x1fc52208`.
4. Neither: `Adding HUBless rtr NIC` (`0x1fc5a3f8`).

The four format strings are at file offsets `0x7ebe0` (ft), `0x7ec00` (repeater), `0x7ec28` (meta) and `0x7ec48` (HUBless); the routine addresses each as an offset from one base, which fixes the branch-to-string pairing. Bit 1 is tested first, so `0xc` is a repeater, never a meta router. Nothing in `discover_router` sets bits 14:12; where they come from is unknown.

The routine at `0x1fc52e98` also tests bits 0 and 1 (`0x1fc52f58` to `0x1fc52f68`), while it builds a sorted list of each router's neighbours. A router with both bits set branches straight to the add-to-list path (`0x1fc52efc`). An earlier note read this test as "a both-bit router is skipped as a MetaRouter peer"; the instructions do not show a skip for that case. What the list is for was not traced: **unknown**.

## What the L1 reports (established)

The L1 keeps the router type as stored setting `0x3c` (read through the settings getter at `0xffe7a420`). The `router` command's report routine (`0xffe1f7fa`, MIPS 2MB package) maps it: `0xc` to `repeater`, `0xe` to `meta`, `0xf` to `ordinary`, printed as `%s: router type is %s` (strings from `0xffe2bcda`); any other value prints `router type is unknown (0x%02x)`. The name before the colon is chosen from stored setting `0x3d`: 2 gives `3400 Series`, 3 gives `3800 Series`, 1 `UNDECIDED`, 0 `NEW`, anything else `INVALID`. A setter message `router type changed, effective on power up or reset` exists in the same string block; the setter's code and keyword table were not read here. The reset-release use of the nibble is on [the R-brick page](../bricks/rbrick.md#shipped-firmware-and-kernel-readings-inferred).

## Sources

- SGI Version 6.210 IP35 CPU PROM, segment `ip35prom`, routines named above.
- L1 firmware 1.44.0 (IRIX 6.5.30 `l1.bin`, sha256 `c355c542554a41b23b69dca4c201c566e8352e8f9fb870d2365c74cdd8ab0c0f`), MIPS 2MB package.
- Public `router.h` of the SGI ia64 Linux patch, as cited on the MetaRouter page, for the register name.
