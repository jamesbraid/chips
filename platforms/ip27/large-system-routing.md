# Origin 2000 and Origin 3000 large-system routing

How an Origin 2000 above 64 processors is wired, how its routers are told apart and how module numbers are chosen.
The Origin 3000 MetaRouter is on [the PROM page](../ip35/metarouter-route-and-roles.md); the Origin 2000 module's own
node numbering is on [node numbers](node-ids-and-assignment.md). Labels follow [AGENTS.md](../../AGENTS.md).

## Sources

- SGI, *Origin and Onyx2 Hardware Quick Reference*, HMQ-380-C ("HMQ").
- SGI, *CrayLink Interconnect Addendum*, 108-0174-001 ("addendum").
- SGI, *Origin2000 and Onyx2 Deskside and Rackmount Installation Instructions*, 108-0155-003 ("install guide").
- SGI, *Origin200/2000 and Onyx2 MDK-Based Field Diagnostics*, 108-0162-003 ("MDK guide").
- J. Petersohn and others, "Experiences with a 256 processor Origin 2000", Cray User Group 1999.
- R. Ciotti, J. Taft and J. Petersohn, "Early experiences with the 512p Origin2000", Cray User Group 2000, slides.

## The Cray Router chassis is the MetaRouter rack (65 to 128 processors)

| Fact | Label | Source |
| --- | --- | --- |
| The install guide's "Cray Router" chassis, used from 65 to 128 processors, is the rack it also draws as the MetaRouter. | established | install guide pp. 3-51, 4-3 (Figure 4-2) |
| A 128-processor system is nine racks: eight hold two modules each and rack 5, in the middle, holds the MetaRouter. | established | HMQ p. 287, Figure 106 |
| The MetaRouter rack has two chassis, one above the other, each with four router boards in slots R2, R4, R6 and R8. | established | HMQ pp. 87 and 288, Figures 36 and 108 |
| A MetaRouter board carries one Router ASIC, the six-port part. Ports 6, 1, 2 and 3 are front-panel connectors labelled Link 6, 1, 2 and 3; ports 4 and 5 go to the chassis midplane. A link number is the port number, on this board and on a module's Router board. | established | HMQ p. 225 |
| In a 128-processor system the midplane connections of ports 4 and 5 are used for clock distribution and to read the midplane's serial-number part. No traffic is routed over them, so the eight MetaRouter boards are not connected to each other. | established for the use; no routed traffic is inferred from it and the paper's "the metarouters are not interconnected" | HMQ p. 225; Petersohn p. 3 |

## Module router ports in this wiring

A module has two Router boards, R1 and R2.

| Router port | Connector | Goes to | Label |
| --- | --- | --- | --- |
| 1 | Link 1 | the same Router board letter of the other module in the rack | established (addendum p. 6-37) |
| 2 | Link 2 | its MetaRouter board | established (HMQ p. 91) |
| 3 | Link 3 | the same module position of the other rack of its cube | established for 32 processors (addendum p. 6-37); inferred for the cubes of 128 processors |
| 4, 5 | midplane | node boards | established on [node numbers](node-ids-and-assignment.md) and the addendum's board layout |
| 6 | midplane | the other Router board of the module | inferred: a capture lists R1 ports 4, 5, 6 and R2 port 6 alone with two node boards |

## Cubes

The eight compute racks form four 32-processor cubes: A is racks 1 and 2, B racks 3 and 4, C racks 6 and 7, D racks
8 and 9 (established, HMQ p. 287). Rack r holds module 2r (upper) and module 2r-1 (lower) (established, HMQ pp. 91-92 and
287). Module numbers are decimal here; Figure 106 prints them in hexadecimal.

The eight Routers of a cube are joined over ports 1, 3 and 6. The MDK guide's vector list from a 128-processor system
reaches the eight MetaRouter boards through all eight combinations of ports 1, 3 and 6, each followed by port 2
(established as a printed example, MDK guide p. 5-13).

Cabling inside one cube, with `u` the even module and `l` the odd module of a rack. The module lists are A: 2, 1, 4, 3;
B: 6, 5, 8, 7; C: 12, 11, 14, 13; D: 16, 15, 18, 17 (upper and lower of the first rack, then of the second).

| End A | End B |
| --- | --- |
| module 2, Router R1, link 1 | module 1, Router R1, link 1 |
| module 4, Router R1, link 1 | module 3, Router R1, link 1 |
| module 2, Router R1, link 3 | module 4, Router R1, link 3 |
| module 1, Router R1, link 3 | module 3, Router R1, link 3 |
| module 2, Router R2, link 1 | module 1, Router R2, link 1 |
| module 4, Router R2, link 1 | module 3, Router R2, link 1 |
| module 2, Router R2, link 3 | module 4, Router R2, link 3 |
| module 1, Router R2, link 3 | module 3, Router R2, link 3 |
| module 6, Router R1, link 1 | module 5, Router R1, link 1 |
| module 8, Router R1, link 1 | module 7, Router R1, link 1 |
| module 6, Router R1, link 3 | module 8, Router R1, link 3 |
| module 5, Router R1, link 3 | module 7, Router R1, link 3 |
| module 6, Router R2, link 1 | module 5, Router R2, link 1 |
| module 8, Router R2, link 1 | module 7, Router R2, link 1 |
| module 6, Router R2, link 3 | module 8, Router R2, link 3 |
| module 5, Router R2, link 3 | module 7, Router R2, link 3 |
| module 12, Router R1, link 1 | module 11, Router R1, link 1 |
| module 14, Router R1, link 1 | module 13, Router R1, link 1 |
| module 12, Router R1, link 3 | module 14, Router R1, link 3 |
| module 11, Router R1, link 3 | module 13, Router R1, link 3 |
| module 12, Router R2, link 1 | module 11, Router R2, link 1 |
| module 14, Router R2, link 1 | module 13, Router R2, link 1 |
| module 12, Router R2, link 3 | module 14, Router R2, link 3 |
| module 11, Router R2, link 3 | module 13, Router R2, link 3 |
| module 16, Router R1, link 1 | module 15, Router R1, link 1 |
| module 18, Router R1, link 1 | module 17, Router R1, link 1 |
| module 16, Router R1, link 3 | module 18, Router R1, link 3 |
| module 15, Router R1, link 3 | module 17, Router R1, link 3 |
| module 16, Router R2, link 1 | module 15, Router R2, link 1 |
| module 18, Router R2, link 1 | module 17, Router R2, link 1 |
| module 16, Router R2, link 3 | module 18, Router R2, link 3 |
| module 15, Router R2, link 3 | module 17, Router R2, link 3 |

These 32 rows are inferred: they are the addendum's 32-processor cabling without Xpress links (p. 6-46) applied to each
cube. A 128-processor cabling drawing that shows the cables inside the racks would settle them.

## MetaRouter cabling, 128 processors

All 32 rows are established (HMQ pp. 91-92, Table 33). Each MetaRouter board takes one cable from each cube: link 1 to
cube A, link 6 to B, link 2 to C, link 3 to D. Table 33 lists the same MetaRouter boards and links for the upper modules
and for the lower modules with equal cable lengths; that the upper chassis takes the upper modules is inferred from it.

| End A | End B |
| --- | --- |
| module 2, Router R1, link 2 | MetaRouter upper chassis, board R2, link 1 |
| module 6, Router R1, link 2 | MetaRouter upper chassis, board R2, link 6 |
| module 12, Router R1, link 2 | MetaRouter upper chassis, board R2, link 2 |
| module 16, Router R1, link 2 | MetaRouter upper chassis, board R2, link 3 |
| module 2, Router R2, link 2 | MetaRouter upper chassis, board R4, link 1 |
| module 6, Router R2, link 2 | MetaRouter upper chassis, board R4, link 6 |
| module 12, Router R2, link 2 | MetaRouter upper chassis, board R4, link 2 |
| module 16, Router R2, link 2 | MetaRouter upper chassis, board R4, link 3 |
| module 4, Router R1, link 2 | MetaRouter upper chassis, board R6, link 1 |
| module 8, Router R1, link 2 | MetaRouter upper chassis, board R6, link 6 |
| module 14, Router R1, link 2 | MetaRouter upper chassis, board R6, link 2 |
| module 18, Router R1, link 2 | MetaRouter upper chassis, board R6, link 3 |
| module 4, Router R2, link 2 | MetaRouter upper chassis, board R8, link 1 |
| module 8, Router R2, link 2 | MetaRouter upper chassis, board R8, link 6 |
| module 14, Router R2, link 2 | MetaRouter upper chassis, board R8, link 2 |
| module 18, Router R2, link 2 | MetaRouter upper chassis, board R8, link 3 |
| module 1, Router R1, link 2 | MetaRouter lower chassis, board R2, link 1 |
| module 5, Router R1, link 2 | MetaRouter lower chassis, board R2, link 6 |
| module 11, Router R1, link 2 | MetaRouter lower chassis, board R2, link 2 |
| module 15, Router R1, link 2 | MetaRouter lower chassis, board R2, link 3 |
| module 1, Router R2, link 2 | MetaRouter lower chassis, board R4, link 1 |
| module 5, Router R2, link 2 | MetaRouter lower chassis, board R4, link 6 |
| module 11, Router R2, link 2 | MetaRouter lower chassis, board R4, link 2 |
| module 15, Router R2, link 2 | MetaRouter lower chassis, board R4, link 3 |
| module 3, Router R1, link 2 | MetaRouter lower chassis, board R6, link 1 |
| module 7, Router R1, link 2 | MetaRouter lower chassis, board R6, link 6 |
| module 13, Router R1, link 2 | MetaRouter lower chassis, board R6, link 2 |
| module 17, Router R1, link 2 | MetaRouter lower chassis, board R6, link 3 |
| module 3, Router R2, link 2 | MetaRouter lower chassis, board R8, link 1 |
| module 7, Router R2, link 2 | MetaRouter lower chassis, board R8, link 6 |
| module 13, Router R2, link 2 | MetaRouter lower chassis, board R8, link 2 |
| module 17, Router R2, link 2 | MetaRouter lower chassis, board R8, link 3 |

## Not settled for 65 to 128 processors

| Question | Label | What would settle it |
| --- | --- | --- |
| Which chassis takes the upper modules | inferred above | a maintenance drawing of the MetaRouter rack that names the chassis (108-0191-001, not held) |
| Cabling and MetaRouter boards for 72 to 120 processors | unknown | 108-0191-001, or the cabling section of an install guide that covers partial MetaRouter systems |
| The figure titles that pair "Routers R1 and R3" with MetaRouter boards R6 and R8 (HMQ pp. 89-90) do not match Table 33's reading of them as racks or boards; Table 33 is used here because it is complete and regular | unknown | 108-0191-001 |
| The MetaRouter chassis' module numbers: HMQ Figure 106 shows 9 and 10, the MDK guide says they should read 98 and 99 (p. 5-15) | unknown | the module-number handling of the IP27 PROM and the system controller, for a MetaRouter chassis |
