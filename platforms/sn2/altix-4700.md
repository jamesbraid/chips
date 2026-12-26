# Altix 4700 and Altix 450

Both machines are built from blades in an "individual rack unit" (IRU) with routers on a backplane, instead of bricks
joined by cables. The 4700 uses a 10U IRU, the 450 a 5U one. This page records what the guides print. It holds no
register facts.

Sources: SGI, *SGI Altix 4700 System User's Guide*, `007-4823-001` (March 2006), printed pages; SGI, *SGI Altix 450
System User's Guide*, `007-4857-001`; SGI, *SGI L1 and L2 Controller Software User's Guide*, `007-3938-005` (April 2006);
Linux v5.3. Grades: see [the SN2 README](README.md). Read: 4700 contents and pp.44 to 47, 53 to 55, 87, 116; 450
contents and pp.64, 66; the L1 guide's blade table. Revisions 002 and 003 of the 4700 guide and revisions 002 and 003
of the 450 guide were not read.

## Altix 4700

Established (007-4823-001):

- The IRU is 10U and holds up to ten single-wide blades, or two double-wide and eight single-wide, and **four
  routers**; each router has two ports brought out to external NUMAlink 4 connectors. A 42U rack holds up to four IRUs
  and a 2U space for an optional router. A rack has up to 64 processors; one image goes to 512, with at least one IA
  blade (base I/O) for every 512 cores (pp.44, 46, 53).
- A processor node is a SHub and one or two Itanium processors on a front-side bus; the SHub is a crossbar between the
  processors, memory and the network interface (p.47).
- Blades (p.53): compute/memory (two sockets, 4, 8 or 12 DIMMs), memory-only (4, 8 or 12 DIMMs), PCI-X expansion (three
  slots, double wide), PCIe expansion (two cards), PCIe plus PCI-X (two and two), and the **IA blade**, the double-wide
  base I/O blade with one or two disks, a DVD, two low-profile PCI slots, two Ethernet ports, one SAS/SATA II port and
  four USB ports.
- Rack power is 20.6 kW (p.116). PCI Express is described as "available as an option" and not necessarily at launch
  (p.53, p.87).
- There is no hardware L2: the L2 is an application that controls several L1s and talks to other L2s (007-3938-005
  p.3). L1 operation, L1 firmware upgrade and blade identification have 4700-specific sections (contents).
- The controller's blade types: C1 (one processor, "SHub 2.x based"), C2 (two processors, "SHub 2.x based"), M2 (memory
  only), IA (base I/O), I2E (PCIe or graphics expansion), I3X (three-slot PCI-X, hot-pluggable), I4E (four-slot
  double-height PCI-X, PCIe or graphics), RC (FPGA compute) (007-3938-005 pp.50 to 51; the table prints "14E", an
  evident misprint of I4E).

Inferred (SUSE YES certification bulletin 124841, 15 Apr 2009, SLES 11 for Itanium): a certified Altix 4700 at BIOS/uEFI
1.54 lists six LSI SAS1064 adapters (driver `mptsas`) and five Silicon Image SiI 0680 IDE adapters (`pata_sil680`). It is
a vendor listing of one configuration, not a bill of materials for other 4700s.

## Altix 450

Established (007-4857-001): the IRU is 5U and holds five blades with two internal routers; four IRUs go in a rack, up
to 76 cores per rack. The system is NUMAlink 4, a processor node is a SHub and one or two processors (pp.64, 66). The
contents list a "System Controller Network" and L1 and L2 power control (Chapter 2). Not read: the blade list, the
node details.

The 450's node chip is SHub 2, from its guide's own figure labels, and its compute, memory and I/O blades share the
L1 guide's blade-type table with the 4700; the comparison is on [altix-450.md](altix-450.md). Whether the two machines
ship identical blades is still inferred (the shared graphics option guide `007-4954-001` was not read).

## Chips

| Chip | Grade and source |
|---|---|
| SHub generation 2 on the compute blades | established for the 4700 (007-3938-005 p.50) |
| NUMAlink 4 router ASIC, four per 4700 IRU, two per 450 IRU | established as a part; registers not held |
| TIO PCI-X and PCIe bridges on the expansion blades | inferred (README) |
| IA blade chips | SAS1068, BCM5704S, SiI 0680 ([what the blade carries](../../software/firmware/snprom/io-discovery.md#what-the-base-io-blade-ia2-carries), with labels); no IOC4 expected (inferred) |

## Short answers

- **Processor and L3 sizes.** The 4700 guides (007-4823-001, -002, -003) name no processor model or cache size. An SGI slide deck gives Madison 9M, with Montecito and Montvale "as available", at 1.6 or 1.66 GHz with 6 or 9 MB; details and the source on [the CPU lookup page](../../devices/shub/shub2-cpu-lookup.md#the-shub-1-image-for-comparison-established). Vendor statement.
- **DIMMs.** The guides name no DIMM part or DDR generation; the PROM's DIMM probe and the SPD bytes it reads are on [the memory-controller page](../../devices/shub/shub2-memctl-init.md#short-answers).
- **Address and node-number questions** (NASID width, election, flash byte) are answered on [the SHub 2 page](../../devices/shub/shub2.md#short-answers-shub-2-altix-4700-and-450-shub2snprom-1054).

## Reported from a real machine, and the scan lists

The blade-to-router wiring of both IRUs is inferred from [SGI's scan link lists](altix-450.md#the-scan-link-lists). The base I/O
blade's list and netlist put a TIO on it (`bio2043_001_pci.cmp`: a TIO, a bridge, a BCM5704C, a SATA part and two PCI
slots; inferred for that board).

The QEMU `sgi-origami` commits 76a5eccf0dce, 0455e23a74d1 and a6473eb99f59 report an `lspci` of a real 4700, the contributor's unpublished reads (not held here):
an LSI SAS1068 revision 1 (device `1000:0054`, subsystem `1000:1000`), a BCM5704 with SGI's IA-blade subsystem
(`0x801a`), revision `0x10`, INTA on port 0 and INTB on port 1, and an IBM PCI-X bridge with an NEC USB controller and a
SiI 0680 behind it. That the three sit at devices 1 to 3 is inferred by those commits. The six SAS1064 adapters of the
[certification listing](#altix-4700) are another configuration or another name for the part; neither source settles which.

## Open

- Where the IA blade's chips sit behind its bridges, and its USB controller ([what is known](../../software/firmware/snprom/io-discovery.md#what-the-base-io-blade-ia2-carries)).
- Which blades carry a TIO. The kernel gives each TIO its own node number and NASID (established, [discovery](altix-4700-discovery.md#the-configuration-graph)); which blade holds one is unknown, see [the open questions](../../questions/altix-4700-open.md).

Further pages: [the IRU, blades and routers](altix-4700-iru.md), [how Linux discovers them](altix-4700-discovery.md), and [graphics attachment](graphics-attachment.md).

## Source checks

Checked against 007-4823-001, matching: p.44 (10U IRU, ten single-wide or two double-wide plus eight single-wide blades, four routers each with two external NUMAlink 4 ports, 42U rack, 64 processors per rack, 512 maximum, one IA blade per 512 cores); p.46 and p.47 (fourth-generation NUMAflex, NUMAlink 4, SHub and one or two processors per node); p.53 (rack holds four IRUs plus a 2U router space; blade list including the IA blade; PCI Express "may not be immediately available"); p.87 (PCIe "will be available as an option"); p.116 (20.6 kW per rack).

007-4857-001 pp.64 and 66 (five blades, two internal routers, 5U, four IRUs in a rack, 76 cores, NUMAlink 4, Super-Hub with one or two processors) match.

"SHub 2.x based" for C1 and C2, and the blade list with the misprinted "14E", match 007-3938-005 pp.50 to 51. The claim covers the 4700 compute blades only, and the page limits it that way. The SHub 2 grade rests on that controller guide statement, a published manual, not on Linux platform code. The page states that the generation is the 4700 blades' only.

The IA blade is "double-wide" on p.53 and "double-height" in the L1 guide (p.51). The page uses the first.

Open:

- The L2-as-application statement (p.3 of the L1 guide) was not re-read.
- The 450's SHub generation is unknown; the page leaves it so.
