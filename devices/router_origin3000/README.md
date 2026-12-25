# Origin 3000 network router registers as the kernel reaches them

The eight registers the IP35 kernel's router accessors reach by a constant register number: status and revision, port
status and error, protection configuration, port reset mask, global parameters 0 and 1, port error clear and the LED
(`jbus`) register: [registers.md](registers.md). The six UART-register slots at `0x240` to `0x268` that the brick
controller's console routines use are in [registers-extra.md](registers-extra.md) (`jbus1_0` to `jbus1_5`, role inferred
from the routines' names). Offsets are established as accesses made by the shipped routines; names are the public Linux
SN router header's (`include/asm-ia64/sn/router.h`), matched by offset; meanings are inferred. Reset values are unknown
for this chip: [Reset state](../router/behaviour.md#reset-state) gives values only for the Origin 2000 router, and
they carry over to this chip only by inference. The field positions of every register of part `0x3017`, from the SHub 1
PROM's table, are on [the NUMAlink 3 router page](../router_nl3/README.md).

Also called: the IP35 router vector registers, the R-brick router census, `RR_` register numbers.

Router behaviour, not just offsets, is on shared pages: [the Router behaviour page](../router/behaviour.md) for reset
state, routing-table encoding, fences, errors and the PROM's bring-up, and [the Router census](../router/README.md) for
how a vector access reaches each register. This page is the register unit's front page; the rows below send each
question to the page that answers it.

## Port blocks

The census table in [registers.md](registers.md#registers) lists offsets flat, but three of its eight rows are per-port
registers, and the IP35 kernel reaches each one at a port base. The register number for port `p` (1 to 8) is
`((p+1) & 0xe) << 15 | ((p+1) & 1) << 11`, OR-ed with the offset (`router_port_init`, read in full, established;
[router/README.md](../router/README.md#port-block-addressing-established-per-build-the-two-builds-differ)).
Per port, the kernel reaches:

- `+0x0`: port parameters, read and written (not in `registers.md`).
- `+0x8`: status and error, read (the flat `port_status_error` row at `0x8` is this register, not a chip-wide one).
- `+0x18`: reset mask, read and written (the flat `port_reset_mask` row).
- `+0x20` and `+0x28`: histogram 0 and 1, written with zero. They share offsets with the chip-wide
  `global_parms0` and `global_parms1` rows, which the kernel also reaches.
- `+0x88`: error clear, read once.

Chip-wide `0x8` is not the status register: it is port reset, with bit 0 the local block, bit `L` link `L` (1 to 8)
and bit 9 a warm reset of the chip's ports (field names from the [NUMAlink 3 table](../router_nl3/registers.md#register-port_reset),
matching the public SN1 header). No routine read accesses it, and its effect on this chip is unknown.

Chip-wide `0x10` holds a reset permit for link `L` at bit `L-1` (bits 7:0), the meta identifier in bits 11:8,
force-local in bit 12 and directory-compare disable in bit 13
([fields](../router_nl3/registers.md#register-protection_config), established for the positions, inferred for the roles).

A local routing-table entry reads back bits 11:0 and a global entry bits 3:0
([table entry width](../router_sn1/README.md#width-of-a-routing-table-entry)).

## Status word

The IP35 kernel's global status read (`router_init`, read in full) gives these fields, established as the offsets and
field positions the code uses; their meanings are inferred from the header names:

- Chip id in bits 27:12, compared with `0x3017` (`12311`).
- Input port in bits 55:52, which the kernel stores. The IP35 PROM 6.210 takes the arrival port from the same bits
  (`0x1fc25144`).
- Link-working bit for port `p` at bit `35 + 2p` and reset-failed bit at `34 + 2p`.
- Revision in bits 31:28: the inventory builder (`get_router_invent_info`, `kernel.o` `0x24c8`) copies them into the
  router's inventory record. The name comes from the public header and the printed `Revision 1`
  ([router_sn1](../router_sn1/README.md#error-and-status-registers-as-the-code-needs-them)).

The Origin 2000 router's PROM takes the arrival port from bits 48:46 and the revision from bits 7:4
([behaviour.md](../router/behaviour.md#bring-up-as-the-prom-performs-it)). Neither position applies to this chip.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers), with the per-port offsets in [Port blocks](#port-blocks) |
| reset values | Unknown for this router: the [Router reset state](../router/behaviour.md#reset-state) section holds values for the Origin 2000 router only (IP35: no held source); would be settled by a Router register document or a read of an idle router before firmware writes |
| bring-up sequence | [Router bring-up](../router/behaviour.md#bring-up-as-the-prom-performs-it). That section reads the Origin 2000 PROM: its 16 local and 32 meta entries are the six-port chip's split, and this chip's tables are 128 local and 16 meta ([routing tables](../router/README.md#routing-tables-and-remote-reset-mask-public-header-only)) |
| interrupts | Unknown: whether the router has an interrupt or error pin toward a Hub; no held software reads one and polling is all that is seen ([Link state](../router/behaviour.md#link-state)); would be settled by an SGI router specification or a capture of a router port error with no poll in flight |
| DMA and descriptor formats | Not applicable: the router forwards packets and holds no descriptors or DMA engine |
| byte order | [Revision, byte order and wiring](../router/behaviour.md#revision-byte-order-and-wiring) |
| error behaviour | [Error and status registers](../router_sn1/README.md#error-and-status-registers-as-the-code-needs-them); [Errors and counters](../router/behaviour.md#errors-and-counters) reads the Origin 2000 chip |
| timing and ordering | [Reset fences](../router/behaviour.md#reset-fences) |
| revision differences | [Port block addressing](../router/README.md#port-block-addressing-established-per-build-the-two-builds-differ) |
| software expectations | [Bring-up as the PROM performs it](../router/behaviour.md#bring-up-as-the-prom-performs-it) |
| pixel formats and arithmetic | Not applicable: the router carries packets, never pixel data |
| algorithms | [What a table entry holds](../../platforms/ip35/metarouter-route-and-roles.md#what-a-table-entry-holds-and-how-it-is-used-established): turns are modulo 8. The [lookup rule](../router/behaviour.md#routing-table-entries-and-lookup) on the Router behaviour page is the six-port chip's (modulo 6) |
| errata and driver workarounds | [Parameters](../router/behaviour.md#parameters) |
| board wiring | [R-brick NUMAlink 3 ports](../../platforms/bricks/rbrick.md#numalink-3-ports): rear connectors A to H are numbered 1 to 8, with C-bricks on 2 to 5. Whether those numbers are the chip's link numbers is unknown there; a PROM boot or router probe naming the ports of a known cabling would settle it |

Checklist: complete

## Cold read

Last read at 5fc579d8 on 2026-12-25: 5 gaps fixed, 4 hardware-only, 19 model approximations listed below.

- Cold reset zeroes every register, table and image; the page calls every IP35 reset value unknown.
- Protection configuration keeps all 64 bits (ordinary profile) or bits 13:0 (diagnostic), and the warm-reset gate reads bit L-1 for links 1 to 8; the IP27 fence section gives bits 5:0, and the IP35 code uses bits 7:0.
- Global parameters 0 and 1 are stored with no effect; the kernel's bypass, age and tail-timeout edits do nothing.
- Chip-level `0x8` is a port reset (writing 1 in the diagnostic profile only); the page's status-read reading of that offset is the port's `+0x8`.
- Status revision is fixed at 1 in bits 31:28, the field the IP35 kernel reads; a published Origin 300 inventory prints 1, but the silicon revision and other values are unknown.
- Arrival port is written as 1 to 8 at bits 55:52, where the IP35 PROM and kernel read it, and as 0 for a direct memory-region access; how the silicon fills the field is unmeasured.
- Diagnostic profile sets link bit `34+2p` for an unconnected port and bits 6:0 to `0x49`; the page leaves the unconnected-port reading unknown.
- No interrupt is raised toward a Hub; the page leaves whether the chip has an interrupt or error pin unknown.
- Routing turn arithmetic is modulo 8 over eight ports, as the IP35 PROM's table fill computes it ([MetaRouter page](../../platforms/ip35/metarouter-route-and-roles.md)); the silicon's decode is inferred.
- Table entries keep bits 3:0 (ordinary profile) or all 64 bits (diagnostic), where the router diagnostic requires bits 11:0 to read back in a local entry and bits 3:0 in a global one.
- The local table lookup reads bits 2:0 of each entry in the ingress link's bank, the first of the three slots the NUMAlink 3 table names. Partial: how the silicon picks a slot is unknown.
- The global (meta) table is stored and never read in routing; the page's lookup rule takes the meta table for remote destinations.
- Warm reset takes the first reading of the per-port mask direction; the page leaves the direction open.
- An accepted warm reset keeps every register; the page leaves whether it clears permits or masks open.
- Per-port status (`+0x8`) and error clear (`+0x88`) read zero, so no port error is ever reported; the kernel's per-port read is established by census.
- Histograms `+0x20` and `+0x28` read zero and count nothing; the IP35 kernel writes them to zero at port setup, and the PROM's `rstat` command reads them.
- Remote reset mask stores bits 7:0 and resets to zero; bits 63:8 and the power-up value are unknown ([router_sn1](../router_sn1/README.md#per-link-reset-masks-power-up-value) infers `0xff` for connected links).
- Power loss or reset hold refuses every access and clears all state; what a real held chip keeps is unknown. Partial: whether any register survives a held reset is unsettled.
- Unlisted offsets are refused; the page does not say what an unmapped vector gets back on this chip.
