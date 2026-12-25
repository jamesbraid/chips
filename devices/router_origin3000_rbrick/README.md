# Origin 3000 R-brick router registers outside the census

Router register fields and link addresses that shipped firmware and the kernel use but the census of the router's vector
accesses does not give: the status word's link-state fields, the protection configuration, the position pins, scratch 3
and its set-if-zero alias, and the per-link error and reset-mask registers for links 1 to 8. Each register item is read from shipped code or the public Linux router header and none is measured on hardware; the arrival-port field is graded established and the rest inferred or unknown. The constants
at the end of the register unit come from published manuals and carry their own ratings.

Also called: the R-brick router vector space, `RBRICK_ROUTER` registers, router part `0x3017`.

Router behaviour, not just offsets, is on shared pages: [the Router behaviour page](../router/behaviour.md) for reset
state, routing-table encoding, fences, errors and the PROM's bring-up, and [the Router census](../router/README.md) for
how a vector access reaches each register. This page is the register unit's front page; the rows below send each
question to the page that answers it.

## Open: minimal cabling

Which R-brick port a minimal Origin 3000 set of one C-brick, one R-brick and one I-brick cables the C-brick to is unknown. 007-4311-002 limits a C-brick to R-brick ports 2 to 5 (established, p. 36). The preliminary cabling guide's smallest routed table, 8 processors on an Origin 3400, puts the C-brick at U07 on port 2 and the one at U10 on port 3 of the R-brick at U19 (inferred; 108-xxxx-PR2 p. 2-30); it shows no single-C-brick router system, and its Table 1-4 destination column contradicts the rest. A verbose Origin 3000 PROM boot naming the populated port for a minimal configuration would settle it.

## Routing-table shape

The architecture manual describes a 16-entry local table and a 32-entry remote table (`ROUTER_LOCAL_TABLE_ENTRIES`,
`ROUTER_REMOTE_TABLE_ENTRIES`). The public header and the IP35 PROM instead use 128 local and 16 global entries per link
([the SN1 router page](../router_sn1/README.md), [the PROM's table fill](../../platforms/ip35/metarouter-route-and-roles.md)).
The PROM shows what it programs, not what the silicon decodes. A register specification or a readback of entries 16 to
127 on a real R-brick router would settle it.

## Repeat-router position flags

If the L1 type nibble reaches position bits 23:20 in order (inferred), a repeat router (`0xc`) reads bits 21:20 as `00`,
and discovery, which inverts them, sets both its MetaRouter and repeat-router flags. The PROM expects both on a repeat
router (established by replay, [the MetaRouter page](../../platforms/ip35/metarouter-route-and-roles.md#repeat-routers-at-416-to-512-processors)).
The pin order is unknown; a read of `0x50` on a real repeat router would settle it.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers) |
| reset values | Unknown for this router. [Router reset state](../router/behaviour.md#reset-state) holds values for the Origin 2000 router only and does not cover the position pins (bits 23:20 of the JBus control register `0x50`). The chip's own reset value of these bits is unknown, because they are driven from outside it. The brick controller (L1 1.44.0) writes the upper four bits of the router control expander to `0xf` at its cold start and, at every reset release, rewrites them with the stored router type (`0xf` ordinary, the default; `0xe` metarouter; `0xc` repeat router) before releasing the chip; the reset-hold writes leave those bits alone (established, disassembly; [R-brick page](../../platforms/bricks/rbrick.md#power-and-reset-in-the-stock-l1-firmware-reading)). So whatever the pins carry when firmware first reads `0x50` is the type nibble, which is the board's value and not a chip reset value; that the nibble reaches bits 23:20 in that order is inferred from the shared four-bit width. A router register document, a board pin list, or a read of `0x50` with the type set to each of the three values would settle the wiring |
| bring-up sequence | [Router bring-up](../router/behaviour.md#bring-up-as-the-prom-performs-it) |
| interrupts | Unknown: whether the router has an interrupt or error pin toward a Hub; no held software reads one and polling is all that is seen ([Link state](../router/behaviour.md#link-state)); would be settled by an SGI router specification or a capture of a router port error with no poll in flight |
| DMA and descriptor formats | Not applicable: the router forwards packets and holds no descriptors or DMA engine |
| byte order | [Revision, byte order and wiring](../router/behaviour.md#revision-byte-order-and-wiring) |
| error behaviour | [Errors and counters](../router/behaviour.md#errors-and-counters) |
| timing and ordering | [Reset fences](../router/behaviour.md#reset-fences) |
| revision differences | Unknown for this router. The revision field is bits 31:28 in the public SN1 header (inferred). The [SN1 router page](../router_sn1/README.md) found no IP35 routine reading it, while the [R-brick page](../../platforms/bricks/rbrick.md#shipped-firmware-and-kernel-readings-inferred) says the kernel takes the revision from those bits (inferred). The shared [behaviour page](../router/behaviour.md#revision-byte-order-and-wiring) gives bits 7:4, which the [SN1 router page](../router_sn1/README.md) says is the IP27 router's. The build split is in [Port block addressing](../router/README.md#port-block-addressing-established-per-build-the-two-builds-differ) |
| software expectations | [Bring-up as the PROM performs it](../router/behaviour.md#bring-up-as-the-prom-performs-it) |
| pixel formats and arithmetic | Not applicable: the router carries packets, never pixel data |
| algorithms | [Routing-table entries and lookup](../router/behaviour.md#routing-table-entries-and-lookup) |
| errata and driver workarounds | [Parameters](../router/behaviour.md#parameters) |
| board wiring | [Revision, byte order and wiring](../router/behaviour.md#revision-byte-order-and-wiring) and [router_origin2000 boards](../router_origin2000/README.md#boards) |

Checklist: complete

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 4 gaps fixed, 8 hardware-only, 9 model approximations listed below.

- Reset values: the model cold-zeroes every stored register, where this page says unknown. Partial: silicon reset values of `0x10`, `0x18`, `0x50`, `0x118` and the error and reset-mask words.
- Position `0x50`: the model accepts writes and drives only bits 21:20 from the role nibble; the page gives access `r` and the pins as 23:20. Partial: whether bits 23:22 carry the nibble and whether `0x50` is writable.
- Protection `0x10`: the ordinary profile keeps all 64 bits; the page names bits 13:0 only. Partial: bits 63:14 and the reset value.
- Status bits 6:0: the diagnostic profile (used by the routed machine topologies) reads `0x49`; the page leaves bits 11:0 unknown. Partial: what bits 11:1 and 0 read on silicon.
- Uncabled port: the diagnostic profile sets reset-failed bit `34+2L`; the ordinary profile reads zero. Partial: the link code of an uncabled port.
- Route tables: the model keeps 128 local and 16 global entries, 4 bits wide in the ordinary profile and 64 in the diagnostic one; the page leaves the shape unknown. Partial: how the silicon sizes and indexes its tables.
- Error and histogram words read zero and count nothing. Partial: whether an idle router's counters read zero and what a read of `+0x8` or `+0x88` clears.
- Remote reset mask `+0x18`: cold-zeroed, where the SN1 page infers `0xff` for connected links. Partial: the power-up value.
- Revision: the model fixes revision at 1 and refuses other values, where the page leaves revision unknown beyond the inventory label. Partial: whether other revisions exist.
