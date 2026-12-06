# SN2: the IA-64 Altix and Prism machines

SN2 is SGI's name, in the Linux platform code, for the NUMAflex generation that pairs Intel Itanium 2 processors
with the SHub node chip and ran Linux only. This directory holds one page per machine. The chips are the SHub (node
controller and crossbar), the PIC and TIO families (PCI-X, PCIe and AGP bridges), the IOC4 on the base I/O card, and
the NUMAlink routers. No SHub, TIO or router register map is held yet, so these pages record topology, population and
what software sees, not registers.

Grades follow [AGENTS.md](../../AGENTS.md): **established** (stated by SGI's Linux platform code at v5.3, or by a cited
manual page), **inferred** (reasoned, reasoning given) and **unknown** (with the route that would settle it). Linux
source is cited as `v5.3:path`. Manuals are cited by number and printed page; [the source index](../../references/documents/INDEX.md)
lists each with what was read. Nothing here comes from IRIX: Altix and Prism ran Linux.

## Machines

| Machine | Guide read | Node enclosure | Interconnect as the guide names it | Page |
|---|---|---|---|---|
| Altix 350 | 007-4660-001 (2004), 007-4660-002 | 2U base compute, CPU expansion and CMPX modules, IP57 node board | "NUMAlink" in -001, NUMAlink-4 in -002; 3.2 GB/s each direction | [altix-350.md](altix-350.md) ; base I/O cards: [altix-350-base-io.md](altix-350-base-io.md) |
| Altix 330 | 007-4790-001 (2005) | 1U compute module | NUMAlink-4, one port | [altix-330.md](altix-330.md) ; onboard devices: [altix-330-onboard-devices.md](altix-330-onboard-devices.md) |
| Altix 3300, 3700 | 007-4579-001 (2003) | C-brick, 3U, two nodes | "NUMA 3"; R-brick routers on the 3700, "no routers" on the 3300 (p.77) | [altix-3000.md](altix-3000.md) |
| Altix 3700 Bx2 | 007-4377-002 (2004) | CR-brick, 4U, up to four nodes and two routers | NUMAlink-4 | [altix-3700-bx2.md](altix-3700-bx2.md) |
| Altix 4700, Altix 450 | 007-4823-001 (2006), 007-4857-001 (-001 to -003) | blades in a 10U or 5U IRU | NUMAlink 4 | [altix-4700.md](altix-4700.md), [IRU](altix-4700-iru.md), [discovery](altix-4700-discovery.md), [I/O chain in the SHub 2 PROM](altix-4700-io-chain.md); the 450 against the 4700: [altix-450.md](altix-450.md) |
| Silicon Graphics Prism | 007-4772-001 | deskside node board | not read | [prism-deskside.md](prism-deskside.md), [graphics](graphics-attachment.md) |

The rackmount and scalable Prism guides (007-4701, 007-4774) were only partly read, and the Altix 450 guide's body was read for the node, blade, router and topology facts on [altix-450.md](altix-450.md); the
machine pages say where. What each brick and module contains is on [bricks.md](bricks.md), and how the PROM and Linux name and find them is on
[brick-identity.md](brick-identity.md).
The Altix 3000 IX- and PX-brick are on [the Origin 3000 brick pages](../bricks/ixbrick.md), which already cite the
Altix guide.

The boot path of the Altix 350 from processor reset to multi-user, mapped against the reverse-engineered pages with a gap list, is
[boot-path.md](boot-path.md). The KLCONFIG graph the PROM builds and Linux reads is [klconfig.md](klconfig.md). The console interrupt as the 2.6.5, 2.6.18 and 3.2 kernels take it is [linux-console-interrupt.md](linux-console-interrupt.md).

## Which chip where

**SHub, generation 1 or 2.** The Linux kernel does not infer the generation from the product. At boot it asks the
PROM through a system-abstraction-layer call and keeps the answer per CPU (`v5.3:arch/ia64/sn/kernel/setup.c`,
`ia64_sn_get_sn_info` returning the `shub2` flag; `is_shub1()` and `is_shub2()` select register sets and workarounds
at lines 195 to 225 and 681 to 695; the call is at line 594). The register header names the first generation's registers with an `SH1_`
prefix (`v5.3:arch/ia64/include/asm/sn/shub_mmr.h`). Established: both generations exist and one kernel runs on both.
The manuals rarely name the generation:

| Machine | SHub generation | Grade and source |
|---|---|---|
| Altix 4700 | 2 | established: the L1 guide calls the compute blades C1 and C2 "SHub 2.x based" (007-3938-005 p.50) |
| Altix 330 | 1 (SHub 1.2) | established: the figure label "SHub 1.2 ASIC" (007-4790-001 Figure 3-4, printed p.76); `README.snprom` lists the 330 for the SHub 1 image; the guide itself gives no generation. See [altix-330.md](altix-330.md) |
| Altix 3300, 3700 | 1 | established that SGI's `README.snprom` lists them for the SHub 1 image and not the SHub 2 one; the SHub 2 image refuses XIO, which the C-brick uses; see [altix-3000.md](altix-3000.md#shub-generation) |
| Altix 350 | 1 | established as the same README assignment (SHub 1 image); the 350 manuals do not name the generation |
| Altix 450 | 2 | established: the guide's compute-blade figures are labelled "SHub 2.0 ASIC" and "SHUB 2" (007-4857-003 Figure 3-5, p.73; 007-4857-001 Figure 6-10, p.118); SGI's `README.snprom` agrees (SHub 2 image). See [altix-450.md](altix-450.md) |
| Altix 3700 Bx2 | 1 (SHub 1.2) | established: the guide's CR-brick block diagram labels the four nodes "SHUB 1.2" (007-4377-002 Figure 3-3, printed pp.50 and 68); `README.snprom` lists the Bx2 for the SHub 1 image; the Linux SHub 2 series of 1 December 2004 (message `20041201203852.GA26131@sgi.com`) calls SHub 2 a future chipset. That "1.2" is revision field 3 is inferred (see [altix-3700-bx2.md](altix-3700-bx2.md)) |

The 350 and 330 guides list the same SHub blocks: a crossbar (XN), a processor interface
(PI), a memory and directory interface (MD), two network interfaces (NI), an I/O interface (II) and a local block
(LB) (007-4660-001 p.104; 007-4790-001 p.79). That is the first generation's block list or both; it does not tell
them apart. The 3000 guide calls the same chip the "Super-Bedrock ASIC" (007-4579-001 p.81) and the Bx2 and later
guides "Super-Hub (SHub)". Established that the guides use both names for the node chip of the machine they describe;
inferred that they mean the one part, from the identical role and the 4700 guide's single "SHub" name.

**PIC or TIO for I/O.** PIC is the PCI-X bridge also used by the Origin 3000 IX- and PX-bricks. TIO is a separate chip
family, with bridge variants for PCI-X (TIOCP), PCIe (TIOCE), AGP (TIOCA) and a Crosstalk-extension carrier
(TIOCX) (`v5.3:arch/ia64/include/asm/sn/tiocp.h`, `tioce.h`, `tioca.h`, `tiocx.h`); the kernel treats a TIO as its own
node with its own NASID (`v5.3:arch/ia64/sn/kernel/setup.c` line 706, node types `KLTYPE_SNIA` and `KLTYPE_TIO`).

| Machine | I/O bridge | Grade and source |
|---|---|---|
| Altix 350, 330 | PIC, on the PCI riser or board, behind an XIO link from the SHub | established for the 350: "PCI riser card provides ... PIC ASIC" (007-4660-001 p.105) and the logic diagram on p.99 |
| Altix 3000, Bx2 IX- and PX-brick | PIC, three per brick | established: the IX-brick Addendum's block diagram is titled "Three PIC ASICs" and labels each "PIC ASIC" (007-4604-001 p.4), and the PX-brick Addendum draws the same three (007-4605-001 p.3). The Altix driver guide's figure (007-4520-006 p.19) calls them "PCI-X Host Bridge Adapter" and never says PIC, so the Altix guide alone would give only inferred. See [IX-brick](../bricks/ixbrick.md) |
| Altix 4700 PCIe and PCI-X expansion blades | TIO bridges | inferred: the blade list has PCIe and PCI-X blades (007-4823-001 p.53; 007-3938-005 p.51) and the controller's board codes `IC`, `ID`, `IE` (PCIe 2-slot, PCI-X 3-slot, PCI-X plus PCIe 4-slot) in `v5.3:arch/ia64/include/asm/sn/l1.h`; no manual here names the bridge chip |
| Prism deskside | AGP slots, PCI-X buses | established for the slots (007-4772-001 pp.19, 27); inferred TIOCA for AGP from the chip's name and function |

**IOC4.** The IO9 base I/O card of the Altix 350 and the 3000 family carries an IOC4 for the IDE channel to the DVD-ROM, the
NVRAM and the time-of-day clock (007-4660-001 p.104; 007-4520-006 p.18 lists serial ports, PS/2 ports and real-time
interrupt ports too). The later Altix 350 and the IX-brick generation also use the **IO10** card, a SATA variant: the
Linux IOC4 driver names IO9, IO10 and PCI-RT as the three IOC4 card variants (Linux history tree, drivers/misc/ioc4.c,
`ioc4_variant`), with a QLogic SCSI controller on IO9 and a Vitesse VSC 7174 SATA controller on IO10 (007-4660-002
pp.72, 112 to 114 for the guide side). The IOC4 driver is not in v5.3. The IOC4, QLogic ISP12160 and Vitesse VSC7174 facts taken from it are `established`: `drivers/misc/ioc4.c` is SGI-written Linux code for these machines, which the evidence order now counts as SGI's Linux platform code (sgi-retools c50bfeb). The guides do not name these chips.

**NUMAlink 3 versus 4.** The guides disagree with the usual naming and with each other, so take the table as what
each says, not as a clean split:

- The 3000 guide describes a "third-generation NUMAflex" called NUMA 3 and then says its two nodes are joined by a
  "6.4-GB/s NUMAlink 4 channel" (007-4579-001 p.81). Established as printed; unresolved which is meant.
- The Bx2 and 4700 guides call themselves "fourth-generation NUMAflex" and NUMAlink-4 (007-4377-002 p.49;
  007-4823-001 p.47). The 330 and 450 guides name NUMAlink-4 (007-4790-001 p.57; 007-4857-001 p.64).
- The 350 guide says only "NUMAlink" in the first revision and "NUMAlink-4" in the second, 3.2 GB/s each direction per port (007-4660-001 pp.109, 112; 007-4660-002 pp.66, 69). The driver guide
  gives the SC-brick two "6.4-GB/s (each direction)" NUMAlink channels (007-4520-006 p.17), a different unit from the
  350 figure. Unresolved: whether either guide quotes per direction or both directions.

**Controller.** Every machine has an L1 in the node or IRU and, except the 4700, an optional or required L2; the
kernel reaches them through the PROM, not through registers. The host side is written up in the sysco repository
(`software/firmware/l1/sn2-controller-host-protocol.md`), which also says which L1 firmware packages serve these bricks.
The UART, framing and message layout are in [devices/l1/host-link.md](../../devices/l1/host-link.md); the L2 and L3 are
in [devices/l2/](../../devices/l2/README.md) and [devices/l3/](../../devices/l3/README.md).

## What a Linux guest sees

Established from Linux v5.3: the console is a PROM-mediated serial port, `ttySG0`, driven by SAL console calls and
the shared vector `SGI_UART_VECTOR` (0xe9) (`v5.3:drivers/tty/serial/sn_console.c` lines 59 to 60, 706 to 715;
`v5.3:arch/ia64/include/asm/sn/intr.h` line 15). The platform reserves vectors 0x30 to 0x38 for XPC activation,
I/O interface error, Crosstalk error, PCI-ASIC error, ACPI SCI, TIOCA error, TIO error, TIOCX error and the SHub
timer, and 0xe7 for XPC notify; device vectors run 0x3c to 0xe6 (`v5.3:arch/ia64/include/asm/sn/intr.h` lines 18 to 30).
The node physical address map is [address-map.md](address-map.md) and the SAL calls the kernel makes are in
[../../software/sal/](../../software/sal/README.md).

## Review

Independent review, 2026-11-14, by a reviewer who did not write these pages. Reviewed chips revision 15a5a4e (pages as of 54d699c, db2c26d, 939a0d4; manual index 60a97bd).

Checks:
- Machine table rows against each guide's cited pages (-001 pp.69, 71, 109, 112; -002 pp.66, 69; 007-4790-001 p.57; 007-4579-001 p.81; 007-4377-002 p.49; 007-4823-001 pp.47, 53; 007-4857-001 p.64; 007-4772-001 pp.19 to 27): all match.
- "SHub 2.x based" for the Altix 4700: 007-3938-005 p.50 table 2-1 prints it for blade types C1 and C2 only. Matches; the grade `established` for the 4700 compute blades is fair, and the table correctly leaves other machines `unknown`.
- Super-Bedrock (007-4579-001 p.81) against Super Hub (007-4377-002 p.49, 007-4823-001 p.47, 007-4660-002 p.68, 007-4790-001 p.57): as stated. The 3000's "NUMAlink 4" for the internal C-brick channel is printed on p.81 as quoted.
- Linux v5.3 claims: `ia64_sn_get_sn_info` at `arch/ia64/sn/kernel/setup.c` line 594 and the TIO/SNIA node test at line 706 confirmed; `intr.h` vector list (0x30 to 0x38, 0xe7, 0x3c to 0xe6, `SGI_UART_VECTOR` 0xe9) confirmed; `ttySG0` at `sn_console.c` lines 59 to 60 confirmed. The `is_shub1()`/`is_shub2()` line ranges were not re-counted.
- IOC4 variants: the function is `ioc4_variant` in the Linux history tree (line 225 comment) and the same text exists at v4.14 `drivers/misc/ioc4.c` lines 224 to 264; slot 3 detection of QLogic ISP12160 (IO9) and Vitesse VSC7174 (IO10) confirmed.
- No copied manual text beyond short quoted phrases; no internal names or paths. One leftover process phrase ("stream B cross-checks it") was removed.

Findings:
1. Grade finding (not edited, owner to decide): the grading rule in the shared tooling's evidence order puts SGI's Linux platform code (`arch/ia64/sn/`, `arch/ia64/include/asm/sn/`) first. `drivers/misc/ioc4.c` is outside those trees, so facts taken only from it (an IOC4 on the IO10, the Vitesse VSC 7174 on the IO10, the QLogic ISP 12160 on the IO9) sit at the public-driver step and are `inferred` until IRIX or platform source confirms them, not `established`.
2. The 3000 table in this README and in altix-3000.md says PIC is `established` on the IX- and PX-brick from the driver guide's figure; that figure (007-4520-006 p.19) labels three "PCI-X Host Bridge Adapter" blocks and never says PIC. The PIC identification comes from the chips repository's own IX-brick page, so on this page it is `inferred` (not edited).
3. Not verified: the linux-ia64 list message `20041201203852.GA26131@sgi.com` dating the SHub 2 patch series (no mail archive was searched); the 007-3938-005 revision log (the record-of-revision page has no extractable text).

Cleared scope: the machine table, the SHub-generation table and the PIC/TIO table as to the quoted pages and Linux paths; the "What a Linux guest sees" section. Not cleared: the grades listed in findings 1 and 2, and the Bx2 "probably 2" inference (timing only, correctly marked inferred).

Manual index (`references/documents/INDEX.md`, 60a97bd): number, revision and printed-page ranges of the entries for 007-4660-001 and -002, 007-4374-001, 007-4790-001, 007-4579-001, 007-4377-002, 007-4823-001, 007-4857-001, 007-4772-001, 007-4520-006 and 007-3938-005 agree with the pages read; titles confirmed for 007-4374-001 ("SGI IO10 PCI Option for Altix 350") and 007-3938-005 (cover). Copyright years confirmed for 007-4660-001 (2004), -002 (2005) and 007-4790-001 (2005). Dates given for 007-4377-002 (November 2004), 007-4823-001 (March 2006) and 007-3938-005 (April 2006) were not re-confirmed from a cover or revision page. The library holds 007-3938-005 under a different shelf directory than the 4000-series guides; the index does not give paths, so no correction is needed.

Findings addressed in 9995be1; renewed review needed for the changed claims.

### Renewed review

Renewed review of the changed claims only, 2026-11-14, by a reviewer who wrote none of them. Reviewed chips commit f5ab671 (contains 1d4f24f and 9995be1). Grading rule: sgi-retools `tools/README-analysis.md` "Evidence order" at c50bfeb. Checked against the printed pages in our holdings (SGI printed manuals); PDF page = printed page plus the offset noted per document. 

**Checked.**
- IOC4, ISP12160, VSC7174 graded established: `drivers/misc/ioc4.c` (Linux history tree, copyright Silicon Graphics, Inc. 2005-2006) is named in the Evidence order paragraph at c50bfeb among the SGI-written Linux files that count wherever they live, so the grade follows the rule. Old finding 1 is settled.
- PIC on the IX- and PX-brick: 007-4604-001 p.4 is Figure 2, "Block Diagram of Three PIC ASICs (IX-brick)", with three blocks labelled "PIC ASIC"; 007-4605-001 p.3 is Figure 2, "Block Diagram of PX-brick", with the same three "PIC ASIC" blocks. The citation and the established grade are right. The PX figure's title does not say "three PIC ASICs"; the text says "draws the same three", which is accurate.
- Linux v5.3 files cited earlier were not re-checked beyond the ones above.

**Findings.** None.

**Cleared:** the IOC4-family grade (old finding 1) and the PIC grade (old finding 2). The other Not-cleared items of the first review (the unverified mailing-list date and the revision log) were out of scope here and remain open.
