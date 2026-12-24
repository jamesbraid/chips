# More than one node: the Altix 4700 IRU backplane and what the SHub 2 PROM does with peers

Question. A model of an Altix 4700 with several blades has to answer the SHub 2 PROM as the IRU's routers, router controllers and peer SHub 2s would. Which router port does each blade reach, what identity does each router give, and what do the nodes exchange? The discovery crawl, the router accesses and the router mailbox are on [the router-discovery page](../../../devices/shub/shub2-router-discovery.md); the local port test and the vector engine are on [the neighbour page](../../../devices/shub/shub2-numalink-neighbour.md); what makes two objects one is on [the object-count page](numalink-object-count.md).

Sources. The SHub 2 PROM is snprom 10.54 (image sha256 `3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793`), read in an `ia64-linux-gnu-objdump` listing at base `0xff400000`; nothing on this page was run or read from hardware. The wiring comes from the Altix 4700 System User's Guide 007-4823-003 (Figure 3-4, printed p.54) and from the L1 program in IRIX 6.5.30 `l1.bin` for the ARM Linux L1 (L1 1.44.0, program sha256 `b33154e53b00531623db6ff365e80b1c1825bc9427961c59fdc132c24f0c819e`).

Labels: **established** (read in the listing, the L1 program or the guide), **inferred** (reason given), **unknown** (route given).

## The IRU backplane wiring (established)

The IRU has two router boards, in slots 10 and 11, each with two NL4 routers, A and B. The guide's figure draws them as the upper and lower board with lettered ports; the L1's connection tables give the same twenty blade links. Port A to H is port number 1 to 8 in the PROM's chip words and route nibbles ([the router page](../../../devices/router_nl4/README.md)).

- A blade's NI0 goes to the slot 10 board, NI1 to the slot 11 board.
- On each board, port 1 (A) of router A connects to port 1 of router B. The two boards have no link to each other on the backplane.
- Ports 7 and 8 (G, H) of every router go to the IRU's front NUMAlink connectors, eight in all.

| Blade slot | NI0 goes to | at port | NI1 goes to | at port |
|---|---|---|---|---|
| 0 | slot 10, router A | 6 (F) | slot 11, router B | 2 (B) |
| 1 | slot 10, router A | 5 (E) | slot 11, router B | 3 (C) |
| 2 | slot 10, router A | 4 (D) | slot 11, router B | 4 (D) |
| 3 | slot 10, router A | 3 (C) | slot 11, router B | 5 (E) |
| 4 | slot 10, router A | 2 (B) | slot 11, router B | 6 (F) |
| 5 | slot 10, router B | 6 (F) | slot 11, router A | 2 (B) |
| 6 | slot 10, router B | 5 (E) | slot 11, router A | 3 (C) |
| 7 | slot 10, router B | 4 (D) | slot 11, router A | 4 (D) |
| 8 | slot 10, router B | 3 (C) | slot 11, router A | 5 (E) |
| 9 | slot 10, router B | 2 (B) | slot 11, router A | 6 (F) |

The L1 tables are `th191010_slot0_portConn` to `th191010_slot9_portConn`, `th191010_rtru_portConn` (slot 10) and `th191010_rtrl_portConn` (slot 11), with port records in `rtr1010_portCfg` (16 records, router A ports A to H then router B).

## What this means for the crawl

- The PROM holds no table of expected routes or router ids (inferred: the crawl builds its list from chip words and L1 replies, and no compare against a fixed value was seen). A route is a string of nibbles, the first being the local network port plus 1 (NI0 = 1, NI1 = 2), each later one the output port of a router.
- From blade slot 0, route `0x1` reaches slot 10 router A, which reports arrival port 6 in chip-word bits 43:40. Route `0x11` leaves router A by port 1 and reaches router B, arrival port 1. Route `0x611` leaves router B by port 6 and reaches slot 5's NI0 (established from the table and the crawl rule on [the router-discovery page](../../../devices/shub/shub2-router-discovery.md#2-the-crawl-step-toward-a-router-established-values-established)).
- With all ten blades present and nothing cabled outside, every router has ports 1 to 6 up and 7 and 8 down, so chip-word bits 39:32 read `0x3f`. A port to an empty slot reads down (inferred: no far end).

## Router identity on the IRU

The PROM asks each router's controller `0x0003`, `0x0013` and `0x000e` through the router mailbox ([router-discovery page](../../../devices/shub/shub2-router-discovery.md#5-the-controller-mailbox-established-for-the-accesses-the-l1s-end-inferred)). L1 1.44.0 for the IRU (brick type `.`) answers as follows.

| Object | `0x0003` | `0x0013` slot | `0x000e` slab | Label |
|---|---|---|---|---|
| compute blade n | the IRU's rack and bay | n | 0 | established for the slab (one channel per blade), inferred for the slot |
| slot 10 router A, B | same | 10 | 0, 1 | established for the two channels (JTAG ids `0x600`, `0x601`), inferred for which is 0 |
| slot 11 router A, B | same | 11 | 0, 1 | as above |

The four routers therefore have four different geoids and the PROM counts four (established by the rule on [the object-count page](numalink-object-count.md)).

How the L1 gets there (established unless said): each blade's probe registers its channels with `SysComAdd(slot, table, count)`; a compute blade has one (`IP73_SysComCfg`), a router board two (`rtr1010_SysComCfg`). For type `.`, `SysComSetTasknum` numbers a channel `channel * 32 + subchannel % 32`, and `SysComGetSlab` returns the task number shifted right 5, which is the channel index. The `0x0013` case of `L1ReqIRouter` replies status 0, the requester's slot (bits 7:3 of the source word) and a per-blade halfword, or status -106 when the blade's state check fails. That the source slot is the blade slot (10 and 11 for router boards) is inferred from the table index. The halfword's value is unknown; the PROM sets bit 41 in the router's `SCRATCH0` when it is `0x100` or more (`0xff48ebb0`). The text of the `0x0003` reply for type `.` is taken from L1 1.62.1 and inferred for 1.44.0.

To settle the inferred values: watch the router `SCRATCH0` write after the identity calls (`0xff470670`) in a capture from a 4700. Bits 45:42 are the slot and 35:32 the slab.
