# Documents found by the September 2026 search for SN0, SN1 and SHub chip documentation

This page lists the published documents that a search for chip-level documentation of the multi-node SGI parts (Origin 2000 Hub and router, Origin 3000 Bedrock and router, SN1 Synergy, SHub) identified, with what each covers; it is a bibliography and makes no claim beyond it.

Entries are cited by number, title, author and year. The identification came from a prior search note; the documents were not re-opened for this page (carried from a prior note; not re-read here). Documents already cited elsewhere in this repository are skipped: the IP27 PROM Technical Manual `108-0170-001`, the Origin and Onyx2 Programmer's Reference `007-3410-001` and Theory of Operations `007-3439-002`, the Origin 3000 architecture manual `108-0240-002`, the field-diagnostics manuals `108-0263-002`, `108-0264-004` and `108-0286-005`, the Altix driver guide `007-4520`, and the Altix guides listed under [the SN2 manuals](INDEX.md#sgi-manuals-for-the-sn2-machines-altix-and-prism). Linux patent and driver sources are in [the published-sources list](published-sources.md).

A patent states a designer's intent, not a register layout, and the mapping of a patent to a particular chip is stated only where the patent names it; the others are an inference from filing date, owner and inventors.

## Papers and manuals

| Document | What it covers | Notes |
|---|---|---|
| M. Galles, *Spider: A High-Speed Network Interconnect*, IEEE Micro 17(1), 1997 (DOI 10.1109/40.566196) | The SN0 router: six full-duplex ports with 20-bit source-synchronous paths, 128-bit-plus-8-bit-sideband micropackets, 4-bit sequence and acknowledge fields, a 16-bit CRC with go-back-N replay, link-width negotiation at reset, four credited virtual channels, the sideband encoding, the 23-bit routing header, two-level routing tables, vector routing, ageing and arbitration | The primary protocol source for the router link. It gives neither the Hub network-interface messages nor the router's software register offsets or reset values |
| SGI, *SGI SNIA 3000 Series Internal Technical Configuration Manual*, `108-0312-001`, preliminary, 150 pages, 2001 | System configuration and topology of the planned scalable-node IA-64 family (SNIA); block-level chip organisation | A system manual, not an ASIC programming manual. Its copyright page marks it internal and forbids copying: held read-only, cite by number, no transcription |
| SGI, *Linux Device Driver Programmer's Guide: Porting to SGI Altix 3000 Systems*, `007-4520` | Driver-visible physical, PIO, DMA, interrupt, posted-write and ordering model of the SHub systems | Cited elsewhere; listed here because the search ranked it the best public SHub programming source |
| K. Jacobsen, *IA-64 for High Performance Technical Computing*, SGI, 2000 (presentation) | The clearest public topology of two Synergy processor-interface ASICs between four Itanium processors and Bedrock | No Synergy registers or protocol |
| A. van der Steen and R. van der Pas, *Benchmarking the Silicon Graphics Origin2000 System*, Utrecht, 1998 | Independent Hub, router, link, XIO and performance context for the Origin 2000 | Measured behaviour |
| J. Petersohn and K. Schilke, *Experiences with the SGI/Cray Origin 2000 256 Processor System Installed at the NAS Facility of the NASA Ames Research Center*, CUG 1999 | Boot-time router-table construction, hypercube and metarouter layouts, the 8-bit node address, coarse-directory scaling, measured router-hop latency | |
| A. Christie, *Partitioning the Silicon Graphics Origin 2000*, CUG 1998 | Hardware regions, per-segment protection, globally addressable Hub registers; reset propagation follows the link and a router input can fence it where the Hub network interface cannot | |
| R. Anderson, *Partitioning on Origin 3000 and SNIA*, CUG 2001 | The SN1 processor, memory, local-block, I/O and network interface blocks; reset fences in both Hub and router | No register values |
| S. Reinhardt, *High-end SNIA: The Partitioned System as Guidepost*, CUG 2000 | NUMAlink 2 in the Origin 2000 against NUMAlink 3 in the first SN-MIPS and SNIA generation | Architecture and roadmap |
| E. Hook, *Experiences Using the Portable Batch System on Large Origin Systems*, CUG 2001 | Corroborates coarse-mode destination grouping above 128 targets | |
| R. Ciotti, *Towards Scalable 1024 Processor Shared Memory Systems*, CUG 2001 (paper and slides) | Comparison of 1024-processor topologies and router hop counts | Topology and PROM evidence, not an ASIC specification |
| M. Booth, *Cray Research Software Division Report*, CUG Fall 1996 | Architecture history of the merged Cray and SGI scalable-node direction | Contains no Hub, router, CrayLink or bring-up contract |
| T. Tran, *Guide to performing timing analysis on HUB chip using Einstimer*, SGI, 1995 (archived web page) | Hub II, XB, NI and LLP timing work | Engineering page, rights-sensitive; not a functional specification |
| D. Culler, *Scalable CC-NUMA Design Study: SGI Origin 2000*, Berkeley lecture, 1999 | A secondary synthesis of the Origin 2000 design | Carries a link-bandwidth unit that conflicts with other sources |
| P. Berger, *Der neue Applikationsserver Freie Programmierung: CRAY Origin2000 Hochleistungsserver*, TU Wien, 1998 | Independent secondary architecture summary | |
| D. Klopfenstein, *Correlating behavioral cycle time with HDL simulation*, 2004 | First-person account of exercising the ccNUMA protocol with multiple RTL hubs and routers, transactors and busy or transitory directory states | No packet encodings or registers |
| D. Abts and M. Roberts, *Verifying Large-Scale Multiprocessors Using an Abstract Verification Environment*, DAC 1999 | HDL and C verification of the SN1 router; names the SGI internal report *How to Use the KML Language* (J. Keen and J. Michelson), of which no public copy was found | |
| A. Eiriksson and K. McMillan, *Using Formal Verification Analysis Methods on the Critical Path in System Design*, CAV 1995; A. Eiriksson, *Integrating formal verification methods with a conventional project design flow*, DAC 1996 | Formal verification of an SGI directory coherence protocol | |
| A. Eiriksson, *The Formal Design of 1M-Gate ASICs*: the FMCAD 1998 chapter (DOI 10.1007/3-540-49519-3_5) and the expanded journal article of 2000 (DOI 10.1023/A:1008773308108) | Formal design of a 1M-gate ASIC; an independent public survey maps the verified protocol to Origin 200 and Origin 2000 | Two distinct editions with disagreeing gate and proof-obligation counts: do not transfer figures between them. Neither full text is public |
| Plakal, Sorin, Condon and Hill, *Lamport Clocks: Verifying a Directory Cache-Coherence Protocol*, SPAA 1998 | An Origin-inspired directory protocol | Explicitly differs from the machine; not hardware evidence |
| Chaudhuri and Heinrich: *Exploring Virtual Network Selection Algorithms in DSM Cache Coherence Protocols* (2004); *The Impact of Negative Acknowledgments in Shared Memory Scientific Applications* (2004); *SMTp: An Architecture for Next-generation Scalable Multi-threading* (2004); *Integrated Memory Controllers with Parallel Coherence Streams* (2007) | Simulator models derived from Origin and FLASH node controllers | Modified models, not authentic Hub behaviour |
| G. Abandah and E. Davidson, *Origin 2000 Design Enhancements for Communication Intensive Applications*, 1998 | An Origin-like model, distinguishing its unbounded queues from the bounded queues and NACK-and-retry of the real Origin 2000 | Model parameters are not silicon facts |
| L. Zhang, *UVSIM User Manual*, University of Utah report UUCS-03-011, 2003 | Simulator parameters for Origin 3000 and SN2 Hub queues, directory, network interface, DRAM and network timing | Needs independent corroboration |
| M. Chaudhuri, *Parallel Computer Architecture*, lecture 30 (six parts, IIT Kanpur NPTEL) | Origin 2000 coherence teaching material | Derived, not independent hardware evidence |
| G. Abandah, *Reducing Communication Cost in Scalable Shared Memory Systems*, dissertation, University of Michigan, 1998 | A complete Origin-like simulator configuration | Identified only: the payload could not be fetched |

## Patents

All are US patents of SGI inventors unless stated. "Names" says whether the patent itself names the chip.

| Patent | What it covers | Chip association |
|---|---|---|
| US5682479 (Newhall, Galles) | Vector-routed network exploration and connectivity discovery | SN0 router bring-up |
| US5768529 | An 80-bit internal interface serialised onto 20 data lines, source-synchronous differential clocks, sideband virtual-channel information | SN0 link: inferred from date, owner and inventors; the patent does not name Origin |
| US5822381, US5832306 | Clock selection and global-time distribution through a router network; processor-side ACK, NACK, bus error and speculative block delivery | SN0 context |
| US5604866, US5974456 | A transmitter credit count for free receiver space; target ACK and NACK admission with ordered retry | Predecessor mechanisms, no SN0 field values |
| US5710733, US5999437 | The processor-inclusive memory module of the SN0-era architecture | Physical node-module evidence |
| US5909594, US5991824 | Priority bandwidth allocation and simultaneous transfers over a packet-switched router | Packet-router context |
| US5764965 | A synchronisation backbone with router and jumper elements | Product and chip mapping unproven |
| US6055618 (Cray Research) | A non-flow-controlled virtual maintenance channel beside flow-controlled traffic (T3E era) | Not evidence for CrayLink or NUMAlink encodings |
| US6115278 | The eight-DIMM DDR and directory-memory electrical interface with isolation switches and termination | Bedrock: a strong cohort match, not named |
| US6282195, US5784569, US6683876 | XIO packet command fields and ordering; XBow allocated-bandwidth arbitration; the eight-port link controller, buffers, switching matrix and link datapath | XBow and Crosstalk, explicit |
| US6339812 (continuation US6578115) | Absent-processor invalidation | Same family as US6578115, so only the first is held |
| US6487082, US6726505 | Two Hub chips serving four processors; two memory daughter cards per Hub | Physical SHub-board evidence |
| US6487685, US6877029, US6532501, US6546451, US6564277 | Shared ECC hardware; coherence across partitions; allocation of output credits; processor-interface queues and crossbar; remote interrupt forwarding | Bedrock family; SHub where noted in the patent |
| US6529570, US7333516 | Multiple-rate receive synchronisation; synchronous cross-domain transfer | Block mapping not explicit |
| US6604185 | Distribution of address-translation purge requests | Mapping partly inferred |
| US6643764 | Traffic classes, per-class routing tables, a routerless ring and failover | |
| US6674720 | The SN1 router (chip-level) | The best public chip-level router source found |
| US6678798, US6915387 | The node controller's 29 directory states, request and reply commands, payload and supplement fields, protection and error replies, PIO ordering, virtual channels, request buffers, NACK and backoff | Bedrock or SHub, mapped only where the patent says |
| US6681293 | The processor bridge: Itanium-facing and emulated system-bus interfaces, transaction handler, bridge cache, global coherence engine, local registers, address and byte-order conversion, ordering, SN1 cache-line conversion | Strongest public Synergy-functional description; a description, not a register-offset reference |
| US6703908, US7031420, US7248635, US6831924 | Programmable output impedance; adaptive deskew of an 800 Mb/s source-synchronous channel; bidirectional link circuitry | SN1 or NUMAlink association inferred, low to medium confidence |
| US6711636 | A per-transfer byte-swap attribute in the PCI address of a packet-network bridge | Chip association inferred |
| US6718442, US7069306, US6775742, US8635410 | Counted acknowledgement for alias-processor invalidation; nested coherence domains; co-located line data and directory; local and global cache removal, NACK, targeted invalidation, sharer vectors, 29 states and message names | SHub generation inferred; original filing 2001 |
| US6751698 | Bedrock; cites the unpublished *SN1 Programming Manual*, *SN1 Cache Coherence Protocol Specification*, *Link Level Protocol specification* version 3.0 and a Synergy manual | Bedrock |
| US6751705 | A processor bridge converting 64-byte snoop-coherent lines to 128-byte directory-coherent lines, with request and reply channels and ordering | Names SN1; the Synergy label is an inference. Its cross-reference section names *SN1 System Architecture* and two coherence and deferral works, none published |
| US6779072 | A serial packet ring to reach distributed memory-mapped registers inside a large ASIC | Mapping not explicit |
| US6816947, US7007097 | The collapsible memory-request queue and arbitration; the shared-credit rule across read, write and victim buffers | Mapping not explicit |
| US6829683 | A distributed-memory ownership transfer mechanism | Mechanism only |
| US6839856, US6925547, US7500068, US7765454 | Reliable processor-bus capture across SHub bus-master changes; remote address translation at an endpoint SHub; SHub memory and directory organisation, NUMAlink ports; SHub memory buses, X and Y memory domains, checksum and syndrome tables | SHub (US7765454 explicit) |
| US6856950 | The verification environment used on a scalable-multiprocessor packet router of about 1.1 million gates | SN1 router |
| US6915388 (Huffman) | The Origin 2000 directory baseline: a 32-bit sharing vector, then aligned node blocks and grouped invalidations above 32 nodes | Direct; its 26-bit replacement is later work and not attributed to SN0 |
| US6973559 | Eight-port routers, four-processor nodes, clusters, MetaRouters, scalable-hypercube examples | SN1 association inferred |
| US7451278 | Global pointers for scalable parallel applications; its system diagram names Bedrock, NUMAlink, the internal crossbar and a coherent block-transfer engine | Bedrock, explicit; no register or packet contract |
| US6839820, US7464115, US8239566, US8036247, US8407424 | Later memory-access, synchronisation, NACK-fairness, clock and hierarchical-directory mechanisms | No programming contract |
| US9252812 (SGI International) | Later NUMAlink serial encoding | Lineage only; not SN0 or SN1 evidence |

Three earlier attributions were wrong and are not evidence for XBow: US5530814 and US5734334 are generic crossbar patents of another company, and US6628662 is prior art of a third. US7133958 is an unrelated device patent.

## Named in public sources and not found

The IP27 PROM manual lists as internal-access material a *Hub Specification*, a *Hub Programming Manual*, a *CrayLink Interconnect Specification* and a *Lego System Specification*. The Origin and Onyx2 programmer's and theory-of-operations manuals credit an internal *System Specification* and *Cache Coherence Protocol Specification*. US6751698 names the *SN1 Programming Manual*, *SN1 Cache Coherence Protocol Specification*, the *Link Level Protocol specification* version 3.0 and a Synergy design or programming manual; US6751705 names *SN1 System Architecture*, *Maintaining Cache Coherency between a Bus-Based Snoopy Protocol and a Directory-based Protocol* and *Use of Deferral as a Flow Control Mechanism*, and an application 09/652,797, *DRAM Microprocessor Cache with On-Chip Tags* (no published family member found; the file wrapper would settle whether it was published). A CUG 2000 schedule names two papers by G. Galimberti and D. Higgins on SN-MIPS partitions with no payload published; the Reinhardt paper above cites the first under a variant title. The public Linux IA-64 SN sources refer to missing PIO flow-control, IPRBx and IXSS specifications.

These names show that the documents existed; no public copy was found. Routes tried: exact-title and document-number searches, the SGI techpubs mirrors and a listing of about 2,500 archived techpubs PDFs, the CUG proceedings (4,221 files, 579 PDFs), an August 2001 capture of an SGI engineering web site (14,359 member names), Internet Archive exact-phrase metadata searches for eight of the titles, and a search of local mirror roots. Each is a bounded negative; wider archive queries that timed out support no negative claim. Plausible routes not taken: an item inventory from a museum collection of SGI manuals, and the patent office file wrapper for the application above.

## Sources

- Prior search note of September 2026 (carried; not re-opened here). Patents by number; papers by title, venue and year as listed.
