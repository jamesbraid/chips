# Tezro: tower and rack guide facts, captured populations, the rack second enclosure and the graphics route

The tower and rack guides fix slot counts, memory limits, connector roles and the second rack enclosure's role, and published captures give four observed Tezro populations, but nothing published places the rack's second-enclosure node, its PCI host or its VPro route.

This page extends [product-configurations.md](product-configurations.md) (processor and memory choices, interface-board slot counts, TI bridge and ICE1724 sightings, VPro board numbers), [tezro-widgets.md](../ip35/tezro-widgets.md), [the option connector map](../ip35/pic-option-connector-map.md) and the questions [tezro-io-topology.md](../../questions/tezro-io-topology.md), [tezro-ti-bridge.md](../../questions/tezro-ti-bridge.md) and [tezro-v12-placement.md](../../questions/tezro-v12-placement.md). It repeats none of them. Open items are in [questions/tezro-rack-second-enclosure.md](../../questions/tezro-rack-second-enclosure.md). Grades follow [AGENTS.md](../../AGENTS.md); page numbers are the guides' printed pages.

## Guide facts not yet recorded

| Item | Statement | Grade |
|---|---|---|
| Tower processors and cache | One, two or four R16000 processors, 64 KiB on-chip plus 4 MB external cache (007-4564-001 p. 27) | established |
| Tower IO9 | PCI bus 1, slot 1 (p. 31) | established |
| Tower connectors | Two serial DB-9 ports, a console DB-9 and a USB-B "L1" diagnostic port, labelled `IOIOI 1`, `IOIOI 2`, `CONSOLE` and `L1 PORT` in Figure 2-7 (pp. 32-33). The USB-B is a diagnostic port, not a USB host port. The I/O daughtercard "extension of the IO9" carries the two PS/2 ports (p. 32) | established |
| Tower VPro | A 128 MB VPro board (p. 35). On two- and four-processor boards PCI bus 4, slot 2 shares a chassis opening with the second XIO position (pp. 38-39); a mechanical constraint only | established |
| Rack first enclosure | One, two or four R16000 processors, 64 KiB on-chip plus 4 MB external cache, 8 GiB maximum in one enclosure (007-4643-003 pp. 21, 28). Eight DIMM sockets in four pairs on the system node board; DIMMs go in pairs and pair 1 (slots 0 and 1) must be populated (pp. 28-30). Each enclosure carries two, four, six or eight DIMMs; slot pairs 0-1, 2-3, 4-5 and 6-7 map to the matching bank pairs (p. 57) | established |
| Rack second enclosure | No processors. Two enclosures raise the system maximum to 16 GiB, add four PCI/PCI-X slots, and give "four buses and seven available slots" (pp. 21, 28). The guide labels its slots `bus 1, slot 1`, `bus 1, slot 2`, `bus 2, slot 1`, `bus 2, slot 2`, the same labels as the first enclosure's (pp. 24-25). It has no serial daughtercard, and its USB-B L1 port is unused (p. 25). The sole IO9 is in the first enclosure; the system is limited to one (pp. 25, 30) | established |
| Enclosure link | A system-interconnect cable joins the enclosures; a green LED shows the link up. Rate 1.6 GB/s each way, 3.2 GB/s full duplex (pp. 24, 27). Figure 2-3 labels the rear connector `NUMALINK` (p. 26). Figure 2-4 draws the first enclosure's Bedrock between memory/directory and the NUMAlink connection, and draws one PIC on the first enclosure's PCI path; it draws no endpoint in the second enclosure (p. 27) | established |
| Rack control | A console DB-9 per enclosure connects to its L1 controller (pp. 24-25). The reset switch resets the system and loses memory; the NMI switch resets without losing memory (p. 23) | established |
| Rack VPro | The VPro board connects to the back of the PCI riser, and a riser is in each enclosure (p. 32). The second enclosure may hold an optional graphics or digital-media board (p. 25) | established |
| Offline diagnostics | The tower guide limits its diagnostics to Tezro workstations (007-4564-001 pp. 115-118); the rack guide has troubleshooting but no offline-diagnostics chapter (007-4643-003 pp. 79-81) | established |

The tower guide says "three buses" on p. 29 and four on p. 38 for the same board; the page-38 figure lists four, which is taken (also in the connector map).

## Observed populations

Each row is one published machine; no row stands for a product.

| Capture | Prints | Grade |
|---|---|---|
| Deskside, 700 MHz, 4 CPU (IRIX `hinv -mv`, 2021, a "Quad CPU, V12 Tezro") | IP53_4CPU `030-1868-001` rev C; four 700 MHz R16000 rev 2.1 with R16010 FPU rev 2.1, 4 MiB L2 at 350 MHz, tap 0xc; Bedrock rev 2 at 200 MHz; 4 GiB in six banks of 1024, 1024 and four of 512 MiB; `WS_INT_53` `030-1881-007` rev A at widgets 0xb and 0xf; IO9 `030-1771-005` rev A at widget 0xf `pci-x/0/1/ioc4`; V12 `ODY128B1_2` `030-1884-002` rev D at widget 12; serial devices tty3 to tty6, with no mapping to the physical ports. A second published listing (thread 3746, PROM `hinv -v`) prints the same board part numbers, processors and memory total | observed |
| 800 MHz, 4 CPU (IRIX `hinv -vm`, 2018) | IP53_4CPU `030-1956-002` rev C; four 800 MHz R16000 rev 2.2, 4 MB secondary cache each; Hub rev 2; `WS_INT_53` `030-1881-007` rev A; IO9 `030-1771-005` rev A under widget 15; memory printed as 8192 MiB in total while module `001c01` prints 4096 MiB (the capture disagrees with itself; chassis not named) | observed |
| Deskside, 1 GHz, 4 CPU (verbose PROM boot and `hinv -v -m`, 2022) | PROM 6.210 built 02:33:51 PM Aug 26 2004; four R16000 rev 3.0 at 1 GHz, 16 MiB L2 at 333 MHz, tap 0x15, banner field `f50` on each; 4 GiB in eight 512 MiB banks; Bedrock rev 2; Bridge rev 3 at widgets 11 and 15 and a crossbar rev 3 on a C-brick; UART A tested at `0x920000000f200380` | observed |
| Rack workstation joined to a separate server over NUMAlink (public forum, IRIX `hinv`) | modules `001c01` and `001c02`, four R16000 rev 3.0 at 1 GHz with 16 MiB caches reported in all, 2 GiB per module (4 GiB), IO9 `030-1771-005` rev B, IOC4 serial ports tty3 to tty10. The owner's context says the rack is joined to a Chimera server; the two modules are not the two enclosures of one Tezro | observed; assignment unknown |
| Rack Tezro PROM and `hinv` (public gist) | One hub, no routers, no other nodes found; module `001c01`, Bedrock rev 2, NASID 0, four 800 MHz R16000, 4096 MiB. A single-enclosure control: no peer enclosure was present | observed |
| Owner-modified rack expansion enclosure (public forum, 2021) | The owner says the enclosure came with no CPUs and no IO9 or disk backplane, and that he added RAM, an IO9 and a disk backplane and joined it to an Onyx 350 prototype node; an L1 setting makes it present as a "Chimera Blade". The inventory reports four 1 GHz IP35 CPUs and 12 GB in all with no module or NASID line for the enclosure | owner statement; inventory not mapped to the enclosure |

**Which part an 800 MHz four-processor node board is.** The part follows the secondary-cache size, so there is no single answer. In published `hinv -vm` records of IP53_4CPU boards with their CPU lines, 800 MHz with 4 MB is printed by `030-1956-002` (revisions B and C; Tezro records, one a PROM inventory posted 2004-08-26 and one `hinv` posted 2018-12-29) and by `030-1956-003` revision A (Onyx 350, posted 2021-07-22). 800 MHz with 8 MB and processor revision 2.2 is printed by `030-1959-002` revisions A and B (Origin 350, Onyx 350 and Onyx 4 host records) and by `030-1959-003` revision C (an Origin 350 record posted 2014-10-25, where it sits beside a `030-1959-002` revision B board, and, per the archive summary, a Tezro record that was not re-read here). A 3.0-revision 8 MB part is `030-2013-001` revision D. One part number prints one clock and cache tuple in every record counted (**established** for those records, one to twelve boards per part; **inferred** that the dash number tracks the processor silicon lot). A Tezro that prints 4 MB is therefore a `030-1956-00x` board and one that prints 8 MB a `030-1959-00x` board. The statement that `030-1959-003` appears in no capture is wrong. Which of the two a given 800 MHz Tezro carries is **unknown** without its `hinv -vm`.

**What the photographs of that enclosure show** (public album, 2021): the rear connector is labelled `NUMAlink`. The cover-off photograph shows a printed layout card reading `IP53 Node Board` with `Bedrock`, CPU A to D and memory banks 0 to 7. That is **established** as text on the card; it is not a readable chip marking or an assembly label, and the card does not show that a Bedrock die is fitted to this CPU-less board. Stickers on the separate IO9 (`030-1771-006` rev A) and on a 2U interface board (`030-1909-008` rev B) are readable. The latter number is also printed for a V12 on [the Onyx 350 page](onyx350-fitment.md); one reading is wrong or the number is shared. The owner added boards, so none of this identifies the stock enclosure.

**Memory-only nodes in firmware formats.** The public Linux IP35 tree reads a node board's memory-bank records and its CPU records separately (`slot_psize_compute` in `ip27-memory.c`; `do_cpumask` in `ip27-smp.c`), and OpenBSD's `sginode.c` handles them in separate cases, with module and NASID in the board record. The format can therefore describe a node with memory and no CPU (inferred as a software-format reading, at the pinned revisions `9f613a321ea03fb91bd9947cca7dda2888ccb447` and `2df91d80c104636deeef8124252ddd5951b55fbf`; carried from a prior note, not re-read here). That the Tezro PROM emits such a node is **unknown**; PROM 6.210 prints "initializing CPU-less nodes" in the Onyx4 boot (see [onyx4-fitment.md](onyx4-fitment.md)), which shows the PROM has such a path, not that a rack enclosure uses it.

## The graphics route: deskside XIO against rack riser

The deskside capture lists the V12 as a crossbar widget (widget 12), and [tezro-v12-placement.md](../../questions/tezro-v12-placement.md) reads the PROM's widget-12 path. The rack guide draws VPro on the PCI riser (p. 32). No document reconciles the two. They may describe different assemblies (the rack's VPro rides the riser's graphics slot, as the Origin 350 guide places a V12 slot on the back of the riser, 007-4566-001 p. 120, per the connector map; **inferred** by analogy), or a path the guide's diagram hides. A matching widget number in a rack capture would give only software-visible identity, not a physical port. For the deskside, no document gives the crossbar part; the port behind widget 12 is crossbar port 12 (the kernel and the PROM use one number for both), the V12 interrupt target and address come from the kernel's allocator, and no credit write was seen in the Odyssey attach and interrupt set-up (the PROM's table has 4). Reconciliation (inferred): the rack's "PCI riser" carries the PIC and a separate XIO connector for the VPro, as the Onyx 350 riser does (there a V12 is listed at `xtalk/12`, observed), so the rack VPro is widget 12 as well; no rack capture shows it. [graphics-widget-attach.md](../ip35/graphics-widget-attach.md) has the evidence and the attach arithmetic.

The IRIX 6.5.30 IP35 kernel's Odyssey attach reads the widget identity at run time and does not hard-code widget 12 ([v12-nic.md](../../questions/v12-nic.md) has the attach readings); no fixed credit seed or Hub destination for the V12 was found in the kernel listing or the PROM (carried from a prior note; a text search of the PROM is inconclusive for unnamed code).

## IO9 population as the PROM scan prints it (1 GHz deskside, widget 0xf head 0)

| Label printed by the PROM configuration scan | Part | "PCI Revision" printed |
|---|---|---|
| Device 1 | IOC4 `10a9:100a` | `400053`; the IOC4 diagnostic later prints revision 83 (0x53) |
| Device 2 | TI bridge `104c:ac28` | `40001` |
| Device 3 | QLogic `1077:1216` | `6` |
| Device 4 | Broadcom BCM570X `14e4:1645` | `15` |

Observed. The scan prints no function number. The low byte of the IOC4 value equals its diagnostic revision, so the low byte of the field is read as the revision ID, which would make the bridge's revision 0x01, a value neither TI manual lists (inferred; one device settles the decode, and `40001` is otherwise undecoded).

**What the two TI manuals say** (carried from a prior note; not re-read here, so inferred). *PCI2050 Data Manual*, SCPS053B (2003): IDs `104c:ac28`, revision ID default `00h`, class `060400h`, header type `01h`, command `0000h`, primary status `0290h`, secondary status `0280h`, BAR0 and BAR1 zero, primary bus number `00h`, interrupt pin `00h`, bridge control `0000h`, 66 MHz capability hard-wired off (PDF pp. 40-45, 48-49, 52-56). *PCI2050B Data Manual*, SCPS076G (October 2013): single function, the same IDs and defaults, revision `02h`, and the 66 MHz status bit follows the `CONFIG66` strap; extension registers at `40h` to `FFh` (chip control at `40h`, arbiter control, GPIO, secondary clock, power management, CompactPCI hot-swap), capability pointers at `DCh` and `E4h`. The same IDs serve both parts, so the captures cannot say which is fitted. The earlier [tezro-ti-bridge.md](../../questions/tezro-ti-bridge.md) already records the identity, class, single-function and interrupt-pin statements of the 2003 manual.

## Sources

- SGI, *Tezro Visual Workstation Hardware User's Guide: Tower Configuration*, 007-4564-001, printed pp. 27-39, 115-118.
- SGI, *Tezro Visual Workstation Hardware User's Guide: Rackmount Configuration*, 007-4643-003, printed pp. 21-32, 57, 79-81.
- SGI, *Silicon Graphics Tezro Visual Workstation* product sheet 3487.
- Texas Instruments, *PCI2050 PCI-to-PCI Bridge Data Manual*, SCPS053B (2003); *PCI2050B*, SCPS076G (October 2013).
- Published captures on three public forums and one public gist (threads 785, 3613, 2752, 3746 and 16719032; gist 7788109) and an owner's photograph album.
- Linux IP35 tree and OpenBSD SGI tree at the revisions named above (carried).
