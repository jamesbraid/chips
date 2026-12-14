# Origin 3000 router cabling for 48 to 512 processors, as the preliminary cabling guide prints it

This page lists the router-to-router cables the preliminary System Cabling guide prints for the 48, 64, 80, 96, 112 and 128-processor sizes. The generic router rules, the shipped 2- to 512-processor drawings and the draft-against-drawing comparison are on [the R-brick page](rbrick.md#routed-configurations); the PROM's verdict on each table is on [the MetaRouter page](../ip35/metarouter-route-and-roles.md#accepted-and-rejected-wiring-se-replay).

Labels as in [AGENTS.md](../../AGENTS.md). The sources are published SGI manuals read in an earlier pass and **not re-read for this page**, so the table facts are **inferred** at best (carried from a prior note; not re-read here). They match, link for link, the lists already in `platforms/ip35/replay/metarouter_replay.py`, which were typed from the same guide. The guide is preliminary and marks some of its own tables as needing verification.

- SGI, *System Cabling, SGI 3000 Series Systems*, preliminary classroom version `108-xxxx-PR2` (2000), Tables 2-12 to 2-18 (printed 2-37 to 2-57).
- SGI, *Origin 3000 Series Technical Configuration Owner's Guide*, `007-4311-002`, chapter 5 (printed 55 to 59): drawings only for 2-16, 32, 64, 128, 256 and 512 processors.

## Rules common to every table

- C-bricks cable to a router with 1 m cables from the C-brick LINK connector. In each compute rack the C-bricks at units 10, 13, 16 and 21 go to the router at unit 19 on router ports 2, 3, 4 and 5; the C-bricks at 24, 29, 32 and 35 go to the router at unit 27 on ports 2 to 5.
- Module names follow from rack and unit. In rack 001 the C-bricks are `001c10`, `001c13`, `001c16` and `001c21` on the unit-19 router `001r19`, ports 2 to 5 in that order, and `001c24`, `001c29`, `001c32` and `001c35` on the unit-27 router `001r27`, ports 2 to 5 (inferred: the cabling draft's tables, printed p. 2-37, give shipped positions). The owner's guide figure shows three C-bricks above U27, two between the routers and three below U19, which agrees, as does the 32-processor rack drawn in `007-4311-002` Appendix C, p. 94. A second rack is `002` with the same units.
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

The guide's tables from 2-19 (128 processors and up, with unit-38 MetaRouters) follow below, and on the MetaRouter page and in the R-brick page's draft section.

## Uplink port rule and per-table content, 128 to 512 processors (the preliminary guide's content)

Carried from an earlier reading of the guide, not re-read for this page. Source `108-xxxx-PR2`, Tables 2-19 to 2-31, rack-router rows; cross-read against `007-4311-002` pp. 55 to 59. Graded established as what the guide prints, inferred as shipped wiring.

- Port rule for the uplinks. A unit-19 rack router's port 8 goes to a unit-38 router's port 3 or 4. A unit-27 rack router's port 8 goes to a unit-38 router's port 7 or 8. This holds in all thirteen tables from 128 to 512 processors. The neighbouring-rack cable is on port 7, same unit to same unit, between adjacent racks of a row (001-002, 003-004, 011-012, 013-014 and so on). So from 160 processors the rack routers' port 8 changes from a same-unit link two racks away to an uplink, and ports 1, 6 and 7 keep their roles.
- 256 processors, Table 2-23 (printed p. 2-79). Eight racks (001 to 004 and 011 to 014), 64 C-bricks, 16 rack routers and 4 unit-38 routers in racks 002, 003, 012 and 013: 20 routers and 104 cables (64 C-brick, 16 in-rack, 8 neighbouring-rack, 16 uplinks). No two unit-38 routers are cabled together. Each unit-38 router takes four uplinks from four different rack routers and every rack router has one uplink. Unit-38 router in rack 002: port 3 from 001R19, port 4 from 003R19, port 7 from 013R27, port 8 from 011R27. In rack 003: port 3 from 002R19, port 4 from 004R19, port 7 from 014R27, port 8 from 012R27. In rack 012: port 3 from 013R19, port 4 from 011R19, port 7 from 001R27, port 8 from 003R27. In rack 013: port 3 from 014R19, port 4 from 012R19, port 7 from 002R27, port 8 from 004R27.
- The shipped 256-processor drawing (`007-4311-002` printed p. 58, read at 900 dpi) prints 3, 4, 7 and 8 beside each unit-38 router's ports. Reading which rack router each reaches gives the same sixteen uplinks on the same unit-38 ports as Table 2-23. The drawing prints no port numbers on rack routers; port 7 for the neighbouring rack and port 8 for the uplink are the table's. The reading of long crossing lines is the weakest part (established with that caveat). The PROM's own template (MetaRouter ports 3, 4, 7, 8) matches.
- 128 to 224 processors (Tables 2-19 to 2-22) are the irregular ones. Table 2-19 (128 processors, 3800) has racks 002, 003, 012, 013, 20 router cables, and uplinks to the four unit-38 routers in the counts 3, 1, 2 and 2, so one has a single link; it disagrees with the shipped 128-processor drawing (8 routers, 48 cables) and with its own figure. Table 2-20 (160) has five racks (001, 002, 003, 012, 013), 14 routers and 62 cables; Tables 2-21 (192) and 2-22 (224) fill the unit-38 routers progressively. Table 2-21 also cables the neighbouring-rack link between racks 012 and 013 across units (012R19p7 to 013R27p7 and 012R27p7 to 013R19p7), against its own same-unit rule. Router and cable counts differ from the shipped drawings at 128, 160, 192 and 224 processors, so these four tables are not graded as shipped wiring.
- 288 to 384 processors (Tables 2-24 to 2-27) keep the 256-processor wiring. 288 processors (rack 005 added, 9 racks, 72 C-bricks, 24 routers, 118 cables) adds unit-38 routers in racks 004 and 014, each joined to the unit-38 router of the rack two places before it (002 to 004, 012 to 014) by port 1 to port 1, 2 m; rack 005's routers uplink to them (005R19p8 to 004R38p4, 005R27p8 to 014R38p8). 320 (rack 015 added) adds port 2 to port 2 on the same joins. 352 (rack 006 added) adds unit-38 routers in racks 005 and 015, joined to those in 003 and 013 by port 1; 384 (rack 016 added) adds port 2 to port 2. This is the guide's MetaRouter-to-MetaRouter rule (ports 1 to 1, 2 to 2, 5 to 5, 6 to 6).
- 416 to 512 processors (Tables 2-28 to 2-31). At 416 and 448 the unit-38 routers in racks 004 and 014 take their cables from two MetaRouters each (002 and 006, 012 and 016) in the MetaRouter-to-repeat-router pattern, and 003 to 005 and 013 to 015 stay MetaRouter-to-MetaRouter; from 480 the unit-38 routers in racks 005 and 015 also take the repeat pattern. The MetaRouter-to-repeat-router cables use the guide's pairs: MetaRouter port 1 to repeat-router ports 8 and 4, port 2 to ports 1 and 5, port 5 to ports 2 and 6, port 6 to ports 3 and 7 (the 416 table uses ports 1, 2 and 5 only, from 448 port 6 as well). Table 2-31 (512 processors, printed p. 2-145): 16 racks, 128 C-bricks, 12 unit-38 routers, 32 uplinks (four into each of eight MetaRouters), 32 in-rack, 16 neighbouring-rack and 32 unit-38-to-unit-38 cables (2 m). Which unit-38 routers are repeat routers is inferred (the tables do not label routers); see the MetaRouter page.
- Odd rows in small tables. Table 2-5 lists a C-brick at unit 4 cabled to one at unit 7 (the Origin 3200 pair, a C-to-C link) and Tables 2-6 and 2-7 list a C-brick at unit 7 cabled to the unit-19 router; these are not the unit-10-to-35 rack pattern and are not read as rack wiring. Table 2-31 has exactly 128 C-brick rows, no duplicates and no strays.
- No 512-processor drawing with ports is held; the 512-processor figure in `007-4311-002` (printed p. 59) is a legible diagram but no cable detail was taken from it, and the layout figure on printed p. 97 has no unit scale. The two sources were not compared above 256 processors.

## What the PROM's number walk accepts and rejects on the 256-processor wiring (software expectation, replay)

Replay of the shipped 256-processor drawing's table (16 rack routers, four unit-38 routers as above, one hub per C-brick on ports 2 to 5 of each rack router, master hub on router 001R19), far-end port byte 1-based. The table is hand built, not PROM discovery output.

- With the four unit-38 routers carrying the MetaRouter role (router-type nibble `0xe`) the walk accepts the wiring: all 20 routers and all 64 hubs numbered, no cabling error, no uniqueness failure. Rack routers take 0, 4, 8, 12, 16, 20, 24, 28 (racks 001 to 004) and 32, 36 to 60 (racks 011 to 014), all distinct; hubs 0 to 63; the MetaRouters take 0, 4, 8, 12 and are outside the uniqueness set. The PROM prints "fat_tree router n, depth = 1" four times and builds the depth-1 port template. Which rack takes which number depends on where the walk enters (011R19 is 52, 011R27 is 48). The four neighbours of one MetaRouter have equal low 4 bits and different next two bits (4, 20, 36, 52 for the unit-38 router in rack 012).
- The walk crosses a MetaRouter with a local-bit count of 4, a static value in the PROM data: the routine that would compute it exits silently for 64 hubs (hub bits B = 6; with meta bits M taken as 2, B - M = 4 is above 3, and an M of 0 would also exit silently; M is inferred, because the loop that sums it was read only in outline, see [the MetaRouter page](../ip35/metarouter-route-and-roles.md)), so no "nasid_nlocal_bits" line prints and ftdepth stays 0, and the calculation still uses the stored 4, which equals B - M = 4 (inferred that a real boot sees the shipped data value, since nothing else stores it).
- The walk is a loose test: it enforces the role flag, ports 3, 4, 7 and 8 as the meta ports, that every router reachable from the master gets a number and that no two ordinary routers get the same number. It does not check that the wiring is a regular fat tree or that a MetaRouter's four ports reach four different groups.
- Rejected by the walk: the unit-38 routers as ordinary routers (nibble `0xf`: "express links are not supported in >128p systems" and "corresponding ports must connect to the same module", no router numbered); the unit-38 routers as repeat routers (nibble `0xc`, both flag bits; 13 of 20 routers unnumbered, duplicate numbers); every router already numbered 83 ("Configuration Error: please check NUMAlink cabling."); one MetaRouter taking both routers of racks 001 and 002 ("unsupported express link"; why one MetaRouter into two routers of one group counts as express was not read through); no neighbouring-rack cables (10 of 20 routers numbered, a split graph, not a verdict on the wiring).
- Accepted although the drawing does not draw it: any of the 24 orderings of ports 3, 4, 7, 8 of a unit-38 router; two MetaRouters reaching only unit-19 routers and the others only unit-27 routers; three MetaRouters instead of four; one MetaRouter reaching mixed units; neighbouring-rack cables on port 8 with uplinks on port 7 (swapped); a different master. So the PROM does not discriminate which rack-router port carries the neighbouring-rack cable and which the uplink; the guide's port 7 and port 8 are inferred for shipped systems (the guide states it, the PROM does not check it).
- Unknown: whether a four-MetaRouter system needs the MetaRouters in racks 002, 003, 012 and 013 for L1 or module-id rules (the walk reads no module id or rack); the repeat-router case above 256 processors with real repeater wiring.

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
