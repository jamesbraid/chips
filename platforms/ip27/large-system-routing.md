# Origin 2000 and Origin 3000 large-system routing

How an Origin 2000 above 64 processors is wired, how the PROM tells a MetaRouter from a Router and numbers the nodes,
how module numbers are chosen and what the Star Router changes.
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

## 256 and 512 processors

| Fact | Label | Source |
| --- | --- | --- |
| A MetaRouter board has four front connectors and two midplane connections. Up to 128 processors the MetaRouter boards are not joined to each other; from 256 processors they are joined into hypercubes, one hypercube per module Router position. | established | Petersohn p. 3 |
| At 256 processors there are eight 32-processor cubes. Each Router position joins the same position of all eight cubes through a three-dimensional hypercube of eight MetaRouter boards, 64 boards in all. The hypercubes are not joined to each other. | established | Petersohn p. 3; Ciotti slides p. 14 |
| 512 processors is two such halves, each MetaRouter board cabled to its counterpart in the other half. | established as the drawing shows it | Ciotti slides p. 14 |
| These sizes need a separate "XXL" PROM and kernel. | established | Petersohn p. 3 |
| Which port of which board takes each cable at 256 and 512 processors | unknown | 108-0191-001 (MetaRouter maintenance guide, not held), a cabling table for these sizes, or a `topology` listing with ports from such a system |

The PROM assigns a meta-router cube dimension to each MetaRouter port that leads to another MetaRouter, so it takes the
cabling from discovery and holds no port table for it (established, IRIX 6.5.7 IP27 PROM sources).

## Telling a MetaRouter from a Router

| Fact | Label | Source |
| --- | --- | --- |
| Router status register bits 11:8 are the board's chip inputs. Bit 11 clear means MetaRouter. | established | IP27 PROM 6.156, 0x1fc22a3c to 0x1fc22a6c; IRIX 6.5.7 sources |
| On a MetaRouter the value `v` of those bits, 0 to 7, gives the slot as R(8 - v): R8 = 0, R6 = 2, R4 = 4, R2 = 6. On a module's Router board 14 means slot 2 and 15 slot 1. | established in source; not read in a binary | IRIX 6.5.7 PROM and kernel sources |
| IRIX names MetaRouter boards with the hardware graph edge `meta_router`. When any is present it lengthens Hub and processor-interface timeouts and turns Router bypass off. | established in source; the strings are in the 6.5.30 `IP27/unix` | IRIX 6.5.7 kernel sources |

## Node numbers and tables with MetaRouters

Numbering and table writing up to the MetaRouter are in
[the routing tables page](../../software/firmware/ip27/prom-routing-tables.md). With more than 16 Hubs the upper bits
of a node number (the meta identifier) select an entry of the 32-entry meta table and the low four bits an entry of
the 16-entry local table. The rules below are established from the IRIX 6.5.7 IP27 PROM sources; PROM 6.156 carries the
matching messages, and the addresses are where they are used, not a full reading of the code.

| Rule | PROM 6.156 |
| --- | --- |
| The walk is breadth first from the master's Router and finishes the cube Routers it has queued before it takes a MetaRouter. A MetaRouter takes the meta identifier of the Router it is entered from. | 0x1fc20564 to 0x1fc20584 |
| At 128 processors each MetaRouter port is a cube number: the Routers beyond it take the MetaRouter's meta identifier plus that number. Ports are numbered 6 down to 1, ports whose cube already has identifiers first. | as above |
| Two Routers that are not MetaRouters may not end up with the same identifier; the PROM asks for the CrayLink cabling to be checked. | as above |
| A Router may have only one MetaRouter link, and a MetaRouter may have no node boards. | 0x1fc2167c, 0x1fc21350 |
| Express links are refused above 32 processors. | 0x1fc21620 |
| A Router uses its local table for every destination when its force-local bit is set; the PROM sets it on a Router linked to one with a different meta identifier. | register write on the routing tables page |
| A route inside one cube does not pass through a MetaRouter. A route to another cube goes by the nearest MetaRouter link, and parallel paths are shared out by destination Hub number. | source only |
| With more than 64 Hubs the Router age and tail-timeout limits are raised and bypass is turned off. | register `0x18` on the routing tables page |

## Coarse mode and regions

| Fact | Label | Source |
| --- | --- | --- |
| The PROM selects coarse mode when any node number, after the `NASIDOffset` value is added, is 64 or more. | established | IP27 PROM 6.156, 0x1fc51db8 to 0x1fc51df0 |
| It clears bit 17 of `NI_STATUS_REV_ID` on every Hub. A region is then 8 nodes instead of 1, and there are 64 regions. | established | [node numbers](node-ids-and-assignment.md) |
| Coarse mode requires each 32-processor cube to hold complete groups of 8 consecutive node numbers, with no headless node. | established in source; the message is in PROM 6.156 (string 0x1fc607a8) | IRIX 6.5.7 PROM sources |
| Any node number above 15 requires premium directory memory on every node, or the PROM stops. | established in source; the message is in PROM 6.156 | IRIX 6.5.7 PROM sources |
| IRIX reads the region size once at boot and takes a region number as the node number, or the node number divided by 8. | established | [runtime address decode](../../devices/hub/runtime-address-decode-changes.md) |

## Origin 3000

The MetaRouter and repeat Router roles, their route calculation and size limits are on
[the IP35 MetaRouter page](../ip35/metarouter-route-and-roles.md). Nothing in this page's Origin 2000 rules carries over.

## Module numbers

| Fact | Label | Source |
| --- | --- | --- |
| A module number is a byte, 1 to 255, kept by the module system controller (MSC) and set from the MSC or the PROM monitor. 0 means unassigned. | established | IRIX 6.5.7 PROM and kernel sources |
| The PROM prints it in decimal (`Module number is %d`, 0x1fc6a010), and IRIX names the module `/hw/module/<decimal>`. | established | IP27 PROM 6.156; IRIX 6.5.7 kernel sources |
| The multimodule system controller reads and shows module numbers in hexadecimal, 1 to FF. | established | HMQ pp. 148-149 |
| Numbers need not follow rack position. HMQ's nine-rack numbering gives rack `r` the numbers 2r-1 and 2r, so its hexadecimal `12` is module 18. | established | HMQ p. 287 |
| The IO6 PROM gives an unassigned module the next number above the highest and resets. On duplicates it offers to renumber from 1. | established in source | IRIX 6.5.7 IO6 PROM sources |
| A MetaRouter board's module number is computed, not read from an MSC. Up to 64 Hubs it is 99 for a board attached to an odd-numbered module and 98 for an even one. Above 64 Hubs it is 99 - 4 * ((m - 1) / 20) - ((m - 1) mod 4), for attached module `m`. So the MetaRouter rack's 9 and 10 in HMQ Figure 106 and the 98 and 99 that IRIX shows are not in conflict. | established | IP27 PROM 6.156, 0x1fc3bc70 to 0x1fc3bd1c; MDK guide p. 5-15 |

## Star Router

The Star Router carries no Router ASIC. With a Router in R1, its ports 5 and 4 reach node boards 1 and 2, port 6
reaches node board 3 over the midplane and port 3 reaches node board 4 through a jumper to the Star's one connector
(established, *IP27 PROM Technical Reference*, 108-0170-001, section 6.2.2; section 6.2.3 gives the mirrored placement).
The install guide pairs it only with a Router board, and says a deskside so fitted cannot be cabled to other modules
(established, install guide section 3.7.6.2 and Figure 4-10).

| Fact | Label | Source |
| --- | --- | --- |
| The PROM calls a Router a star when a Hub is on port 1, 2, 3 or 6. | established | IP27 PROM 6.156, 0x1fc3d3c4 to 0x1fc3d424 |
| On a star, module-number voting takes the Hubs on ports 1, 2, 3 and 6 as well as 4 and 5; otherwise it follows port 6 to the second Router. | established in source | IRIX 6.5.7 PROM sources |
| More than two node boards on one Router is accepted only in a system with at most two Routers. | established in source | IRIX 6.5.7 PROM sources |
| A Router with three or four Hubs takes four node numbers, so linked Routers differ by 4 instead of 2. | inferred from the same sources | |
| What a real Hub answers to the PROM's two-hop partner probe on this wiring | unknown | see [the routing tables page](../../software/firmware/ip27/prom-routing-tables.md) |
