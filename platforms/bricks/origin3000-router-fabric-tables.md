# Origin 3000 router cabling for 48 to 128 processors, as the preliminary cabling guide prints it

This page lists the router-to-router cables the preliminary System Cabling guide prints for the 48, 64, 80, 96, 112 and 128-processor sizes. The generic router rules, the shipped 2- to 512-processor drawings and the draft-against-drawing comparison are on [the R-brick page](rbrick.md#routed-configurations); the PROM's verdict on each table is on [the MetaRouter page](../ip35/metarouter-route-and-roles.md#accepted-and-rejected-wiring-se-replay).

Labels as in [AGENTS.md](../../AGENTS.md). The sources are published SGI manuals read in an earlier pass and **not re-read for this page**, so the table facts are **inferred** at best (carried from a prior note; not re-read here). They match, link for link, the lists already in `platforms/ip35/replay/metarouter_replay.py`, which were typed from the same guide. The guide is preliminary and marks some of its own tables as needing verification.

- SGI, *System Cabling, SGI 3000 Series Systems*, preliminary classroom version `108-xxxx-PR2` (2000), Tables 2-12 to 2-18 (printed 2-37 to 2-57).
- SGI, *Origin 3000 Series Technical Configuration Owner's Guide*, `007-4311-002`, chapter 5 (printed 55 to 59): drawings only for 2-16, 32, 64, 128, 256 and 512 processors.

## Rules common to every table

- C-bricks cable to a router with 1 m cables from the C-brick LINK connector. In each compute rack the C-bricks at units 10, 13, 16 and 21 go to the router at unit 19 on router ports 2, 3, 4 and 5; the C-bricks at 24, 29, 32 and 35 go to the router at unit 27 on ports 2 to 5.
- Router ports 1, 6, 7 and 8 carry router-to-router links. In every full rack the unit-19 and unit-27 routers are joined by two 1 m cables, port 1 to port 1 and port 6 to port 6. The other links are 2 m or 3 m cables to routers in other racks.
- A router in a complete rack uses all four router-link ports.

`001R19p7 -> 002R19p7 (2)` below means rack 001, router at unit 19, port 7, to rack 002, router at unit 19, port 7, with a 2 m cable. Only inter-rack links are listed.

## Sizes (4 processors per C-brick)

| Size | Table | C-bricks | Routers | Router-link cables |
|---|---|---|---|---|
| 48p | 2-13 | 12: rack 001 full, rack 002 with 4 (to its R19 only) | 3 | 6 |
| 64p | 2-14 | 16 in racks 001-002 | 4 | 8 |
| 80p | 2-15 | 20: racks 001-002 full, 003 with 4 | 5 | 10 |
| 96p | titled Figure 2-15 in the guide | 24 in racks 001-003 | 6 | 12 |
| 112p standard | 2-16 | 28: racks 001-003 full, 004 with 4 | 7 | 14 |
| 112p alternate | 2-17 | 28: racks 001-002 full, 003 with 4, 004 full | 7 | 14 |
| 128p | 2-18 | 32 in racks 001-004 | 8 | 16 |

## Inter-rack links

- **48p.** 001R19p7 -> 002R19p7 (2); 001R19p8 -> 002R19p8 (2); 001R27p7 -> 002R19p1 (2); 001R27p8 -> 002R19p6 (2). Rack 002's only router uses its ports 1 and 6 for rack 001's unit-27 router.
- **64p.** 001R19p7 -> 002R19p7 (2); 001R19p8 -> 002R27p8 (2); 001R27p7 -> 002R27p7 (2); 001R27p8 -> 002R19p8 (2). This agrees with the 64-processor drawing in `007-4311-002` (printed 56): two straight and two crossing links, plus the doubled in-rack links, 8 in all.
- **80p.** 001R19p7 -> 002R19p7 (2); 001R19p8 -> 003R19p8 (3); 001R27p7 -> 002R27p7 (2); 001R27p8 -> 003R19p6 (3); 002R19p8 -> 003R19p7 (2); 002R27p8 -> 003R19p1 (2). The lone router in rack 003 takes four links from three routers.
- **96p.** 001R19p7 -> 002R19p7 (2); 001R27p7 -> 002R27p7 (2); 002R19p8 -> 003R19p7 (2); 002R27p8 -> 003R27p7 (2); 003R19p8 -> 001R19p8 (3); 003R27p8 -> 001R27p8 (3). Two parallel rings of three routers.
- **112p standard.** 001R19p7 -> 002R19p7 (2); 001R19p8 -> 003R19p8 (3); 001R27p7 -> 002R27p7 (2); 001R27p8 -> 003R27p8 (3); 002R19p8 -> 004R19p8 (3); 002R27p8 -> 004R19p6 (3); 003R19p7 -> 004R19p7 (2); 003R27p7 -> 004R19p1 (2).
- **112p alternate.** 001R19p7 -> 002R19p7 (2); 001R19p8 -> 003R19p8 (3); 001R27p7 -> 002R27p7 (2); 001R27p8 -> 003R19p6 (3); 002R19p8 -> 004R19p8 (3); 002R27p8 -> 004R27p8 (3); 003R19p1 -> 004R27p7 (2); 003R19p7 -> 004R19p7 (2).
- **128p.** 001R19p7 -> 002R19p7 (2); 001R19p8 -> 003R19p8 (3); 001R27p7 -> 002R27p7 (2); 001R27p8 -> 003R27p8 (3); 002R19p8 -> 004R19p8 (3); 002R27p8 -> 004R27p8 (3); 003R19p7 -> 004R19p7 (2); 003R27p7 -> 004R27p7 (2). Eight routers in two parallel four-router rings.

The guide's tables from 2-19 (128 processors and up, with unit-38 MetaRouters) are covered on the MetaRouter page and in the R-brick page's draft section.

## Not settled

- The 112p alternate wires the partial rack differently from the standard layout; the guide gives no rule for choosing. Both are printed.
- The guide labels the 48 to 128-processor tables "3600 Series" and does not map that name to the 3400 or 3800; which product ships each size is not graded here. The name appears in no shipped owner's or technical guide ([R-brick page](rbrick.md#preliminary-cabling-draft-inferred)).
- Section 2.3.5 of the guide (I/O interface connections) and the system-controller chapters read only "Information to be provided": no I/O-rack, L1/L2 or Ethernet cable table is published in it.

## Sources

- `108-xxxx-PR2` and `007-4311-002` as above.

A later pass re-read the guide's tables for 48 to 128 processors against extracted text and checked the tables
on pp. 2-33, 2-34, 2-57 and 2-60 against rendered pages. The lists above agree with it, link for link; they are
the draft's content (established as what the draft prints) and not shipped wiring (inferred). The draft's own
rack rule names 160 processors without a table entry, and its 96-processor table breaks the same-port rule
(rack 002 to rack 003 joins port 8 to port 7).
