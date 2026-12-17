# Origin 3000 network router registers as the kernel reaches them

The eight registers the IP35 kernel's router accessors reach by a constant register number: status and revision, port
status and error, protection configuration, port reset mask, global parameters 0 and 1, port error clear and the LED
(`jbus`) register: [registers.md](registers.md). The six UART-register slots at `0x240` to `0x268` that the brick
controller's console routines use are in [registers-extra.md](registers-extra.md) (`jbus1_0` to `jbus1_5`, role inferred
from the routines' names). Offsets are established as accesses made by the shipped routines; names are the public Linux
SN router header's (`include/asm-ia64/sn/router.h`), matched by offset; meanings are inferred. Reset values are unknown
for this chip: [Reset state](../router/behaviour.md#reset-state) gives values only for the Origin 2000 router, and
they carry over to this chip only by inference.

Also called: the IP35 router vector registers, the R-brick router census, `RR_` register numbers.

Router behaviour, not just offsets, is on shared pages: [the Router behaviour page](../router/behaviour.md) for reset
state, routing-table encoding, fences, errors and the PROM's bring-up, and [the Router census](../router/README.md) for
how a vector access reaches each register. This page is the register unit's front page; the rows below send each
question to the page that answers it.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers) |
| reset values | Unknown for this router: the [Router reset state](../router/behaviour.md#reset-state) section holds values for the Origin 2000 router only (IP35: no held source); would be settled by a Router register document or a read of an idle router before firmware writes |
| bring-up sequence | [Router bring-up](../router/behaviour.md#bring-up-as-the-prom-performs-it) |
| interrupts | Unknown: whether the router has an interrupt or error pin toward a Hub; no held software reads one and polling is all that is seen ([Link state](../router/behaviour.md#link-state)); would be settled by an SGI router specification or a capture of a router port error with no poll in flight |
| DMA and descriptor formats | Not applicable: the router forwards packets and holds no descriptors or DMA engine |
| byte order | [Revision, byte order and wiring](../router/behaviour.md#revision-byte-order-and-wiring) |
| error behaviour | [Errors and counters](../router/behaviour.md#errors-and-counters) |
| timing and ordering | [Reset fences](../router/behaviour.md#reset-fences) |
| revision differences | [Port block addressing](../router/README.md#port-block-addressing-established-per-build-the-two-builds-differ) |
| software expectations | [Bring-up as the PROM performs it](../router/behaviour.md#bring-up-as-the-prom-performs-it) |
| pixel formats and arithmetic | Not applicable: the router carries packets, never pixel data |
| algorithms | [Routing-table entries and lookup](../router/behaviour.md#routing-table-entries-and-lookup) |
| errata and driver workarounds | [Parameters](../router/behaviour.md#parameters) |
| board wiring | [Revision, byte order and wiring](../router/behaviour.md#revision-byte-order-and-wiring) and [router_origin2000 boards](../router_origin2000/README.md#boards) |

Checklist: complete
