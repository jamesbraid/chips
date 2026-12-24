# Origin 2000 network router (CrayLink)

Also called: the Origin 2000 CrayLink router, `ROUTER-IR1`, the Origin 2000 and Onyx2 module router, router board
`030-0841`.

The router chip is a six-port CrayLink switch (the part SGI's paper calls Spider) that joins the Hubs of an Origin 2000 or
Onyx2 module and, through cables, other modules. Its register offsets and widths are
in [devices/router_origin2000/registers.md](registers.md), generated from
[devices/router_origin2000/registers.toml](registers.toml). Field layouts and reset
values are not in any public source. The reset values the IRIX PROM's register table gives (a firmware table, established, not a hardware read) are in [register-map.md](register-map.md); `registers.md` lists none because its census has no reset source. The three names in `registers.toml`'s alias list (port histogram, port parameters, port reset mask) are per-port registers at `+0x10`, `+0x0` and `+0x18` of each port block; the census table keys them by the same offsets as the global registers, so it carries no separate per-port rows, and the one-wire master is the `0x38` row. The layouts the IRIX software uses are in
[register-map.md](register-map.md), which also has the routing-table encoding, the fences, the PROM's access
sequence and the board record. The link layer is
in [the crosstalk link page](../crosstalk/README.md), which covers the 128-bit micropacket and its
LLP rows for the router network.

This page keeps the public facts about the router that the register contract does not
carry: how it is built, what a message looks like, what the histogram selectors count,
and which boards carry it. Each fact has a grade and a source. Grades follow the
chips vocabulary: established, inferred, unknown. **Established** are as in [AGENTS.md](../../AGENTS.md).

## Ports, routing and messages

| Fact | Grade | Source |
|---|---|---|
| Six ports. Each port has a source-synchronous physical interface, link protocol logic, a receiver and a sender. The receiver can present a message straight to the crossbar when its queue is empty and the output is free. | established | 007-3439-002 Router sections, printed pp. 80-83 (Figure 3-3); Galles 1997 |
| A message is one header micropacket, then zero or more data micropackets. A tail bit marks the last one. | established | Galles 1997 |
| A micropacket is 128 data bits plus 8 sideband bits. The sideband carries the virtual-channel tag and link credits. | established | Galles 1997 |
| The header carries a 9-bit destination ID, a 4-bit direction, an 8-bit age and 2 bits of congestion control: 23 bits in all. The paper's prose reserves 23 bits and says the remaining header bits function as data. | established | Galles 1997, printed p. 36 (PDF p. 3), Figure 4 and "Message format" |
| Direction 0 is reserved for the chip's own administration block. Data messages use directions 1 to 6. | established | Galles 1997 |
| The destination ID is the node number. It is placed in address bits 40:32. Its upper 5 bits select the meta domain and its lower 4 bits the local node. | established | public IP27 PROM manual, remote addressing |
| Four virtual channels per port, credit-based flow control per channel, 256-byte receive buffers per channel per port. | established | Galles 1997 |
| Each port keeps linked lists, one per output port per virtual channel, so a blocked head does not hold up traffic for other outputs. | established | Galles 1997 |
| Ordinary age runs 0 to 239. Ages 240 to 255 are sixteen high-priority levels. Age advances at a programmable rate and the arbiter favours the oldest traffic. | established | Galles 1997 |
| A tail-timeout timer fabricates a tail and flags an error when a channel stalls mid-message. A deadlock timer resets a port that stays full with no progress. | established | Galles 1997 |
| Routing is adaptive: messages for one destination may take different paths. | unknown | 007-3439-002, printed p. 80 (PDF p. 94) |
| Routing is static: software programs tables that fix one path per pair of endpoints, and may reprogram them. | unknown | Galles 1997, printed p. 36 (PDF p. 3) |
| The paper says the direction names the exit port. How a table entry encodes that direction is not settled by any public source. The IRIX PROM and kernel write a turn count relative to the entry port (exit port minus entry port, modulo 6), which resolves to the exit port the paper names ([register-map.md](register-map.md#routing-table-entry-encoding-and-lookup)). | unknown for the chip; established for what firmware writes | Galles 1997; IRIX PROM and kernel |

The two routing rows conflict. The paper's header prose adds that the low bit of the congestion-control field lets a
message adapt between two virtual channels, choosing the least-used one at each port, and that this can deliver messages
out of order (Galles 1997, printed p. 36). That is adaptivity among channels on a table-fixed path; inferred, not stated by
any source, to be what the manual's "different paths" refers to. Settling the conflict needs a Router register document,
or a console observation of two messages to one destination taking different paths.

The 23-bit routing and control field above is not in doubt. Separately, the paper's header figure (Figure 4) labels a
42-bit data field beside those fields, while the prose says all remaining header bits function as data. How many data
bits a header micropacket carries is unknown: no held source reconciles the figure with the prose. A message-layer
description of the header micropacket (a Router register document or the Hub network-interface message format) would settle it.

## Sources

| Short name | Full reference |
|---|---|
| Galles 1997 | M. Galles, *Spider: A High-Speed Network Interconnect*, IEEE Micro 17(1), January/February 1997, DOI 10.1109/40.566196. Spider is the SN0 router chip. Page numbers are printed pages (printed p. 36 is PDF p. 3). |
| Prestor's thesis | U. Prestor, *Evaluating the Memory Performance of a ccNUMA System*, thesis, 5 September 2001. |
| 007-3439-002 | SGI, *Origin and Onyx2 Theory of Operations*, 007-3439-002. |
| HMM-408-B | SGI parts catalogue, document HMM-408-B, p. 29 for the Router boards. |
| IP27 PROM manual | SGI, *Origin200/2000 IP27 PROM Technical Reference*, 108-0170-001. |

## Histogram selectors

Each port has a histogram of four buckets. A port selector picks what the buckets count. Prestor's thesis gives these definitions (printed p. 81, PDF p. 82, Table 5.4), in the order link utilisation, DAMQ, age, without selector numbers. The selector numbers come from the public Linux SN header `router.h` (linux-2.5.40, lines 352 to 354: `RPPARM_HISTSEL_AGE` 0, `_UTIL` 1, `_DAMQ` 2).

| Selector | Bucket 0 | Bucket 1 | Bucket 2 | Bucket 3 |
|---|---|---|---|---|
| 0, message age | age 0 to 63 | age 64 to 127 | age 128 to 191 | age 192 to 255 |
| 1, link utilisation | a received micropacket bypassed queued arbitration | a micropacket was received | a micropacket was sent | one tick of a 50 MHz timebase |
| 2, DAMQ virtual channel | no entries occupied | 1 to 7 entries | 8 to 14 entries | 15 entries |

The thesis defines a bypass as a received micropacket that finds its queue empty and
its crossbar output uncontended. These definitions are established by the thesis.

The thesis does not say which event samples message age or DAMQ occupancy, and no other held source does: the IRIX
kernel header only marks selectors 0 and 2 as experimental and the kernel uses selector 1. Those two selectors have
defined buckets but no known sampling event, so their progression is unknown. A Router register document, or a read of
a live router's histogram under each selector with a known traffic pattern, would settle it.

## Boards

| Fact | Grade | Source |
|---|---|---|
| Part `030-0841-002` is a Router board ("PCA Origin 2000 Router 8P" in the catalogue); IP27 is the machine it is used with by inference from the catalogue's "for use with IP31" note on the next part. The chip has six ports (Galles 1997; the register map has six port blocks), so "8P" is not a port count. What it abbreviates is unknown: the catalogue does not define it, and a later hardware guide only calls the IP31-capable `030-0841-003` board an "8P12 router" (HMQ-380-C, "IP31 Compatibility with IP27 Boards"). A catalogue legend or board data sheet would settle it. | established for the part and name, unknown for "8P" | SGI parts catalogue HMM-408-B, p. 29; Origin 2000 hardware guide HMQ-380-C |
| Part `030-0841-003` is the later Router board specified for IP31 machines. | established | SGI parts catalogue HMM-408-B, p. 29 |
| The board's one-wire record name is `ROUTER-IR1`. `hinv -m` prints the hyphen on `030-0841-002`. One capture shows revision G. | established | one `hinv -m` capture of an IP31 Origin 2000 with two `030-0841-002` Routers, comp.sys.sgi.hardware, 4 December 2001 |
| On `030-0841-003` the record reads `ROUTER_IR1`, revisions B, C or D, group `0xff`, capability `0xffffffff`, variety `0xff`. | established | three public rack captures: Origin 2400 (posted 2007-11-08 and 2016-11-20) and Onyx2 (posted 2007-12-03) |

The board's one-wire part holds the fixed-offset board record. IRIX lists it at
`/hw/module/M/slot/rN/router`.

## What is unknown

- Whether routing is adaptive or static (see above).
- How many data bits a header micropacket carries (the paper's figure labels 42, its prose says all bits beyond the 23
  routing bits; see above). The 23-bit routing and control field itself is established.
- Which event samples message age and DAMQ occupancy for the histogram selectors 0 and 2.
- The revision value a production part reports in its status word.
- Which external Router ports a specific four-node module uses. Internal ports and the
  Hub and BaseIO widgets are fixed. External cables and optional I/O need a published
  installation procedure, public schematics, or a firmware inventory from a known
  enclosure and board revision.

## Behaviour checklist

This page holds board facts and the public message-layer facts. Register behaviour is in
[the Router behaviour page](../router/behaviour.md); the register offsets are in [registers.md](registers.md).

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers) and [register-map.md](register-map.md#register-map) |
| reset values | [Router reset state](../router/behaviour.md#reset-state) |
| bring-up sequence | [Router bring-up](../router/behaviour.md#bring-up-as-the-prom-performs-it) |
| interrupts | Unknown: whether the router has an interrupt or error pin toward a Hub; no held software reads one and polling is all that is seen ([Link state](../router/behaviour.md#link-state)); would be settled by an SGI router specification or a capture of a router port error with no poll in flight |
| DMA and descriptor formats | Not applicable: messages are one header micropacket and zero or more data micropackets ([Ports, routing and messages](#ports-routing-and-messages)); there are no descriptors or DMA engine |
| byte order | [Router revision, byte order and wiring](../router/behaviour.md#revision-byte-order-and-wiring) |
| error behaviour | [Router errors and counters](../router/behaviour.md#errors-and-counters) and the tail-timeout and deadlock timers in [Ports, routing and messages](#ports-routing-and-messages) |
| timing and ordering | [Ports, routing and messages](#ports-routing-and-messages) (ages, virtual channels, credits) and [Histogram selectors](#histogram-selectors) |
| revision differences | [Boards](#boards) (the 002 and 003 board records) and [What is unknown](#what-is-unknown) for the production revision value |
| software expectations | [Programming sequence as the PROM performs it](register-map.md#programming-sequence-as-the-prom-performs-it) and [Router bring-up](../router/behaviour.md#bring-up-as-the-prom-performs-it) |
| pixel formats and arithmetic | Not applicable: the router carries packets, never pixel data |
| algorithms | [Histogram selectors](#histogram-selectors) and [Routing-table entries and lookup](../router/behaviour.md#routing-table-entries-and-lookup) |
| errata and driver workarounds | [Router parameters](../router/behaviour.md#parameters) (the PROM's power-fail workaround) |
| board wiring | [Boards](#boards) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 5 gaps fixed, 3 hardware-only, 21 model approximations listed below. Partial: whether real R1 and R2 boards read straps 0xf and 0xe.

- Routing is static: the model forwards only by guest-written tables; adaptive routing is not modelled (page: unknown).
- Revision field reads 1 in the status register; the production part's value is unknown (page: unknown).
- Force-local and meta-identifier-valid both clear: the model refuses every lookup (page: meta-valid effect unknown).
- Unwritten routing-table entries read as zero and refuse lookups; the chip's reset contents are unknown (page: undefined).
- Reply-source field is always zero; the chip's value is unknown (page: unknown).
- Exchange is modelled as conditional on scratch 1 holding zero; the page leaves conditional or unconditional open.
- A link reset completes at once with no timing; the real duration is unknown (page: unknown).
- An unconnected port after a link reset reads reset-failed set; the page leaves which reading holds open.
- A forced eight-bit bit takes effect only at the next link reset (page: timing unknown).
- Reset permits and port reset masks are stored but never consulted (page: whether fences apply to link resets is unknown).
- Retry and sequence counters never move, so the retry-limit shutdown never happens; a link reset changes no counter (page: unknown).
- Histogram bucket 3 keeps ticking while a link is down (page: unknown).
- Histogram buckets 0 to 2 never count, and selectors 0 and 2 are refused (page: sampling event unknown).
- Histogram halving on overflow is all four buckets at once; zero clears all, a nonzero write clears its set bits (page: rounding, order and write rules unknown).
- The bad-direction bit is never latched; vector nybbles 0 or above 6 and directions 6 to 15 are refused with no answer (page: triggers unknown).
- A vector to an unmapped address gets no answer (page: response unknown).
- No interrupt line to the Hub; error state is seen only by polling (page: interrupt pin unknown).
- One-wire accepts only equal divider phases at 44, 47 or 49 and four standard slots; the family byte is 0x0b (page: unequal phases unverified, family byte not stated).
- BIST ready reads 1 as soon as reset ends; the delay is unknown (page: unknown).
- Ages, virtual channels, credits and DAMQ are not modelled; a message is forwarded at once (page: the timing facts are established but unmodelled).
- Chip-input straps read 15 for R1 and 14 for R2; the strap values on real boards are unknown (page: inferred).
