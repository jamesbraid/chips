# Ranked worklist of open questions

Written 2026-11-26 from [README.md](README.md) and the question files in this directory. An entry is one bullet of README.md or one question file not already covered by a bullet. Line numbers are of README.md at the commit that added this file; they drift as entries are edited, so search by title.

## Counts

| | Entries |
|---|---:|
| Open entries at the start of the pass (README bullets 204, less one closed record, plus 13 question files) | 216 |
| Settled and deleted in the pass | 4 |
| Settled-unknown in the pass (needs hardware or a document we do not hold; not worked) | 97 |
| Narrowed (part settled, part still open; counted among the remaining) | 6 |
| Remaining open, of which 22 to re-triage first | 115 |

Counts by entry, not by sub-question: a question file such as [shub2-reset-open.md](shub2-reset-open.md) holds a dozen sub-items under one README entry, and the open sub-items are listed in the file itself.

Settled this pass (4): IP30 flash control bit 31 (now in [platforms/ip30/flash.md](../platforms/ip30/flash.md)); Origin 200 device 3 guest marking and the other-releases entry ([platforms/ip27/pci-discovery.md](../platforms/ip27/pci-discovery.md)); Origin 3000 console and boot node ([platforms/ip35/nasid-numbering.md](../platforms/ip35/nasid-numbering.md)). Narrowed (6): Hub PI write-buffer errors, Bedrock block boundaries, HEART refused-access errors, Origin 3000 processor numbering, CRIME unreached registers, Xbow interrupt vector assignment. The Bridge registers-above-0x298 entry gained the IRIX header evidence and stays open. Settled-unknown includes the IOC3 polled-interrupt entry.

## How to read the ranking

Rank is by what an emulator session is likely to need, then by whether the route is software. Within a tier, entries tagged "software now" come before narrowed, untagged and mixed ones, and re-triage entries lead the list. The hint column says where an answer most likely sits:

- IRIX 6.5.7m source: the public tree `references/code/irix-657m-src` (an uninitialised submodule: `git submodule update --init --depth 1 references/code/irix-657m-src`). It holds IP27 (Hub, Origin 200 and 2000), SN1, IP30 (Octane, HEART), IP32 (O2, CRIME, MACE), IP20 and IP22 code. It has no IP35, IOC4, SHub or TIO code.
- Binary reading: the PROM and kernel images under `root/`.
- Library: a manual or capture the Library may hold; check with the Library search first.


## 1. Re-triage first: SHub, TIO, Altix and SN2 entries tagged "missing source" that other pages now partly answer

| # | Entry | Where | State | Hint |
|---:|---|---|---|---|
| 1 | SHub 2: reset path past the memory test, and hardware reset values. | README.md:460 | open, software route | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |
| 2 | SN2 PROM: init path and hardware answers. | README.md:461 | open, software route | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |
| 3 | NUMAlink 4 router: values, encodings and programming. | README.md:464 | open, software route | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |
| 4 | Altix brick identity: type characters, EEPROM and KLCONFIG contents. | README.md:468 | open, software route | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |
| 5 | SN1 IA-64: what the simulator answered for the Bridge during I/O init. | README.md:474 | open, software route | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |
| 6 | Controller host protocol: SHub 2 UART location, FIFO depth, no-argument requests, event frame, L2 routing, L2 baud, the 4700's controller link, address type 2, SAL subchannel mapping. | README.md:479 | open, mixed routes | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |
| 7 | Altix 350 base I/O cards. | README.md:484 | open, mixed routes | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |
| 8 | TIOCP: which product carries one. | README.md:60 | tagged missing source; re-triage | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |
| 9 | SHub: registers the public header does not name. | README.md:456 | tagged missing source; re-triage | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |
| 10 | SHub 1 I/O interface: reset values and the unused registers. | README.md:457 | tagged missing source; re-triage | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |
| 11 | SN2 address map: SHub 2 field values, memory layout and the GET space. | README.md:458 | tagged missing source; re-triage | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |
| 12 | SN2 SAL: PROM behaviour behind each call. | README.md:459 | tagged missing source; re-triage | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |
| 13 | Madison L3 cache-as-RAM: what PAL 520's commands do in silicon. | README.md:462 | tagged missing source; re-triage | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |
| 14 | PAL image authentication: the processor service. | README.md:463 | tagged missing source; re-triage | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |
| 15 | Silicon Graphics Prism: SHub generation, TIOCA wiring, GPU part, PROM. | README.md:466 | tagged missing source; re-triage | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |
| 16 | Altix 4700 and 450: router wiring, expansion-blade bridges, base I/O chips, board codes. | README.md:467 | tagged missing source; re-triage | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |
| 17 | Synergy beyond the interrupt-mask and performance registers. | README.md:472 | tagged missing source; re-triage | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |
| 18 | SN1 IA-64: where the Bedrock UART sits. | README.md:473 | tagged missing source; re-triage | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |
| 19 | SN1 IA-64: did the node ship. | README.md:475 | tagged missing source; re-triage | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |
| 20 | TIOCX and RASC: bitstream-dependent registers. | README.md:480 | tagged missing source; re-triage | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |
| 21 | SHub 1 inbound DMA (II side). | README.md:485 | tagged missing source; re-triage | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |
| 22 | Altix 330 onboard devices. | README.md:493 | tagged missing source; re-triage | stale-looking: re-read the device pages and PROM readings first (other agents added many today), then settle or close |

## 2. Emulator-blocking platforms: Hub, Bedrock, IP35 PROM, Xbow, Bridge, PIC, IOC3, IOC4, Origin 200, 300 and 3000, Altix

| # | Entry | Where | State | Hint |
|---:|---|---|---|---|
| 23 | Bridge and XBridge: registers above 0x298. | README.md:47 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 24 | Bridge and XBridge: the IP27 and I/O-board PROMs. | README.md:57 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 25 | Xbow: the PROMs' large crossbar routines. | README.md:62 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 26 | Xbow: write-error behaviour. | README.md:75 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 27 | Bedrock census: accessor seeds. | README.md:87 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 28 | IP35 reset window. | README.md:106 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 29 | IP35 POD mode and the live Config register. | README.md:117 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 30 | Census scanner faults: the IP35 PROM split. | README.md:120 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 31 | Bedrock PROM window base. | README.md:156 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 32 | Bedrock refused widget read: what the silicon latches. | README.md:157 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 33 | Bedrock protected-region replies. | README.md:170 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 34 | IOC3: why the device swap bit is clear for the IOC3 window while IRIX and Linux offsets mirror each other; parallel-port DMA control bit 29. | README.md:175 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 35 | IOC4: the ATA error line mask and the request-record words around the list. | README.md:178 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 36 | IOC3 and IOC4: reset values and the per-record words. | README.md:179 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 37 | Router scan-chain tunnel (IP35). | README.md:191 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 38 | IP35 PROM size probe: the bank-0 swap guard. | README.md:249 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 39 | IP35 PROM: bits 62 and 61 of local-block scratch 1 (`0x9200000001608008`). | README.md:275 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 40 | Onyx 3000 V-brick: which Crosstalk widget the V12 answers at, whether the Xbridge heads answer on an empty brick, and which type letter and board records its L1 reports. | README.md:288 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 41 | Onyx 3000 graphics console: which keyboard the I-brick PROM binds when both an IOC3 PS/2 path and a USB path could exist. | README.md:291 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 42 | IP35 boot probes: silicon effect of the PI `+0x20` write, the PIC `0x48` link register, and the writer of MD `0x7c0050`. | README.md:294 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 43 | PCI cage Bridge: revision, and the PIC branches of the PIO window helper. | README.md:296 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 44 | DIVO and DIVO-DVC: the on-board MIPS firmware, the LINC and VIP behaviour behind the mailbox, frame-time packets and the Bridge widget identity. | README.md:306 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 45 | Bridge DMA: pages at or above 2 GiB handed out as 32-bit direct-map addresses. | README.md:307 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 46 | Origin 3000 NASIDs: how the calculation numbers several hubs on one router. | README.md:396 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 47 | Origin 3000 NASIDs: inputs to the calculation. | README.md:397 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 48 | Origin 3000 NASIDs: the PROM flag word. | README.md:398 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 49 | Origin 3000 NASIDs: what fills the IP35 node table, and in what order. | README.md:401 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 50 | Origin 3000 NASIDs: scratch 1 in the PROM. | README.md:403 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 51 | Origin 3000 MetaRouter graphs: why the PROM's routes for the draft 128-processor 3800 table contain a cycle. | README.md:404 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 52 | IP35 PROM: where a node that prints nothing is stopped, and how it frames L1 requests. | README.md:411 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 53 | IP35 USB OHCI controllers. | README.md:489 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 54 | Xbow: interrupt vector assignment. | README.md:74 | narrowed | try the IRIX 6.5.7m source first, then the shipped binary |
| 55 | Hub PI write-buffer errors: which fault sets which. | README.md:121 | narrowed | try the IRIX 6.5.7m source first, then the shipped binary |
| 56 | Bedrock block boundaries and indexed families. | README.md:155 | narrowed | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 57 | IP35 board-identification word: class 0xc, bits 11:4, and what a real processor module drives in bits 3:0. | README.md:226 | open | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 58 | IP35 flash configuration block: where a real Fuel's reference record comes from and the checksum rule at +0x34. | README.md:233 | open | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 59 | IP35 network-interface port status: bit 0 and bit 2, and the whole word on a node with no router. | README.md:238 | open | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 60 | IP35 PROM refusal of 256 MB DIMM banks "on IP27 node boards": what selects it on an IP35 board. | README.md:241 | open | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 61 | IP35 PROM: pending bank 0 bits 12 to 17 and the progress doublewords at 0x100000c0. | README.md:254 | open | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 62 | IP35 PROM: what a poll pass costs in time (uncached instruction fetch from the boot window, uncached register load) and the real-time counter's period on hardware. | README.md:260 | open | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 63 | Origin 3000 NASIDs: which PROM routine assigns the processors' virtual ids. | README.md:402 | narrowed | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |

## 3. Graphics and I/O boards of the O2, Octane and Tezro: CRIME, MACE, HEART, V12, DM2, ICE1724

| # | Entry | Where | State | Hint |
|---:|---|---|---|---|
| 64 | CRIME: write-error behaviour. | README.md:81 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 65 | MACE: write- and read-failure behaviour. | README.md:88 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 66 | MACE: blocks reached through run-time pointers. | README.md:96 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 67 | HEART registers no held code reaches. | README.md:128 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 68 | CRIME memory transfer engine: the null register and the tile table formats. | README.md:186 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 69 | RAD register contract in this workspace. | README.md:218 | open, software route | Library manual or capture; no source in the tree |
| 70 | Tezro: the graphics board's revision digit in the base-I/O PROM's diagnostic, and the credit table's consumer. | README.md:273 | open, software route | Library manual or capture; no source in the tree |
| 71 | DMediaPro DM2 (XT-DIGVID): the DMA start routine, the video interrupt service and the remaining GIF registers. | README.md:298 | open, software route | Library manual or capture; no source in the tree |
| 72 | DM2: pixel formats beyond what the guides draw, and Flame's default depth. | README.md:299 | open, software route | Library manual or capture; no source in the tree |
| 73 | XT-HD (XT-DIGVID): Discreet's `XTHD` device, Flame 7.6 OCT2's module choice, and the DM3. | README.md:304 | open, software route | Library manual or capture; no source in the tree |
| 74 | O2 PROM software. | README.md:538 | open, software route | Library manual or capture; no source in the tree |
| 75 | O2 PROM software. | README.md:539 | open, software route | Library manual or capture; no source in the tree |
| 76 | O2 PROM first stage and `post1`. | README.md:540 | open, software route | Library manual or capture; no source in the tree |
| 77 | O2 PROM `firmware` segment. | README.md:541 | open, software route | Library manual or capture; no source in the tree |
| 78 | CRIME: the JUICE field and second-error behaviour. | README.md:86 | narrowed | try the IRIX 6.5.7m source first, then the shipped binary |
| 79 | HEART refused-access errors. | README.md:125 | narrowed | try the IRIX 6.5.7m source first, then the shipped binary |
| 80 | ICE1724 register contract. | README.md:202 | open | Library manual or capture; no source in the tree |
| 81 | Hollywood DSP audio block (devices/hollywood-dsp/README.md). | README.md:217 | open | Library manual or capture; no source in the tree |
| 82 | Cobalt graphics: rendering-engine packets and registers, the display back end's unread blocks, reset values. | README.md:497 | open | Library manual or capture; no source in the tree |

## 4. Indigo family and CPUs

| # | Entry | Where | State | Hint |
|---:|---|---|---|---|
| 83 | Indigo R4000 PROM software. | README.md:542 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 84 | Indigo R4000 MC. | README.md:543 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 85 | Indigo real-time clock. | README.md:544 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 86 | R3000 Indigo PIC1. | README.md:545 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 87 | IP22 PROM environment record count (27 or 28). | README.md:546 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 88 | Crimson (IP17) PROM software. | README.md:547 | open, software route | Library manual or capture; no source in the tree |
| 89 | Everest IO4 PROM monitor 4.21. | README.md:548 | open, software route | Library manual or capture; no source in the tree |
| 90 | Indigo INT2 interrupt controller. | README.md:552 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 91 | Indigo Ethernet and netboot. | README.md:556 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 92 | Indigo WD33C93 SCSI controller. | README.md:557 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 93 | Indigo R4000 GIO bus and board facts. | README.md:558 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 94 | HPC1 peripheral controller. | README.md:562 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 95 | Indigo serial controllers, keyboard and mouse. | README.md:566 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |

## 5. Everything else

| # | Entry | Where | State | Hint |
|---:|---|---|---|---|
| 96 | Model of a PROM's window base. | README.md:104 | open, software route | Library manual or capture; no source in the tree |
| 97 | Harness limits. | README.md:171 | open, software route | Library manual or capture; no source in the tree |
| 98 | OCTANE Digital Video option (driver `srv`): VGI1 window map, interrupt sources, private ioctl numbers, graphics-board DCB boundary. | README.md:305 | open, software route | Library manual or capture; no source in the tree |
| 99 | Visual Workstation firmware and NT software open points. | README.md:515 | open, software route | Library manual or capture; no source in the tree |
| 100 | HAL requirements open points. | README.md:529 | open, software route | Library manual or capture; no source in the tree |
| 101 | Video input and output open points. | README.md:531 | open, software route | Library manual or capture; no source in the tree |
| 102 | Settling tests added in the gap-fill pass. | README.md:280 | open, mixed routes | Library manual or capture; no source in the tree |

## Question files not covered by a README entry

Same ranking rules; each file states its own open items.

| File | Subject | Hint |
|---|---|---|
| [tio-open.md](tio-open.md) | TIO: ITTE use, interrupt delivery, local-block register map, further items | re-triage first: other pages now hold PROM readings for these |
| [uv-open.md](uv-open.md) | UV hubs | re-triage first: other pages now hold PROM readings for these |
| [altix-io-sn2-cross-check.md](altix-io-sn2-cross-check.md) | Altix I/O cross-check | re-triage first: other pages now hold PROM readings for these |
| [ip35-io9-pci-wiring.md](ip35-io9-pci-wiring.md) | IP35 base I/O board: PCI devices and interrupt routing | binary reading (PROM or kernel) |
| [ip35-prom-mp-presence-poll.md](ip35-prom-mp-presence-poll.md) | IP35 PROM: processor presence and waits | binary reading (PROM or kernel) |
| [hub-bedrock-config-write-timing.md](hub-bedrock-config-write-timing.md) | Hub and Bedrock: when a configuration write takes effect | binary reading (PROM or kernel) |
| [runtime-address-decode-changes.md](runtime-address-decode-changes.md) | Hub and Bedrock: what changes address meaning after boot | binary reading (PROM or kernel) |
| [ip27-prom-pair-timing-and-peer-flags.md](ip27-prom-pair-timing-and-peer-flags.md) | IP27 PROM: pair timing, port-reset restart, peer exception flag | binary reading (PROM or kernel) |
| [tezro-ti-bridge.md](tezro-ti-bridge.md) | Tezro: the TI PCI-to-PCI bridge | see the file |
| [tezro-v12-placement.md](tezro-v12-placement.md) | Tezro: where the V12 sits | see the file |
| [tezro-widget-11.md](tezro-widget-11.md) | Tezro: second PIC at widget 0xb | binary reading (PROM or kernel) |
| [v12-nic.md](v12-nic.md) | Odyssey V10/V12 board NIC | see the file |
| [cobalt-graphics-open.md](cobalt-graphics-open.md) | Cobalt graphics (open points) | see the file |

## Settled-unknown: needs hardware or a document we do not hold

Each entry carries a "Settled-unknown 2026-11-26" line naming what would settle it. They are not worked.

| Entry | Where | Needs |
|---|---|---|
| Chip numbering inside the shared Bridge-family accessors: the type 3 part. | README.md:45 | document or source |
| Xbow: what a widget does when its port is link-reset. | README.md:72 | document and hardware |
| CRIME: what the identification register's upper word holds on a CRIME 1.5; where the CPU error status lives on a 1.5. | README.md:79 | hardware |
| MACE: revision strap at `0x310000` bit 4. | README.md:100 | hardware |
| MACE: calendar-clock user RAM stride. | README.md:102 | hardware |
| IP35 PROM: the 1 GHz R16000 configuration word. | README.md:112 | hardware |
| Origin 300 option slots on XBridge head E: INTB to INTD and the slot labels. | README.md:115 | document or source |
| IP27 and IP35: where the processor's reset mode bits come from. | README.md:118 | hardware |
| HEART large PIO window: what the silicon decodes. | README.md:126 | hardware |
| PIC fields and revisions. | README.md:129 | document or source |
| PIC interrupt loss and DMA write granularity. | README.md:131 | document and hardware |
| PIC direct-window lane sense (Device bit 19). | README.md:139 | hardware |
| PIC force register and enable gating. | README.md:148 | hardware |
| Bedrock processor-interface performance registers: fields and reset values. | README.md:164 | hardware |
| Bedrock error status clear: the second-error and read effects. | README.md:166 | hardware |
| Bedrock pending bits 25 to 34: what sets bits 29 to 34. | README.md:168 | hardware |
| IOC3: why interrupts are polled while the top interrupt bits are enabled. | README.md:174 | document or source |
| IOC4: why the word at `0x24` is cleared only from revision 79. | README.md:176 | document or source |
| CRIME rendering engine: field layouts the specification does not print. | README.md:180 | binary |
| DM8 board contents: sub-device ID, EEPROM image, part numbers. | README.md:196 | document or source |
| DM8 converter identities. | README.md:206 | document or source |
| Tezro tower onboard audio chip. | README.md:209 | document or source |
| The SGI "basic audio" PCI option and the release that added `emu_dd`. | README.md:212 | document or source |
| IP22-family audio objects. | README.md:215 | document or source |
| Fuel and Octane support for the DM8; Fuel support for the RAD board. | README.md:221 | document or source |
| USB audio converter for the Fuel (007-4530-001). | README.md:224 | document or source |
| BCM5701 on the IO9: the DMA share of the time from transmit doorbell to receive completion. | README.md:267 | hardware |
| IP35 PROM: the wall-clock length of the L1 request timeout. | README.md:277 | hardware |
| Onyx 3000 N-brick: the widget a G-brick pipe answers at behind an N-brick. | README.md:289 | hardware |
| IP35 network port reset: reach of the local reset. | README.md:292 | hardware |
| DM2: widget revision, XG reset values and the meaning of widget status bit 5. | README.md:300 | hardware |
| DM2: VBOB message set and replies. | README.md:302 | hardware |
| Onyx 3000 G-brick L1: the three conflicting rows of the management tables. | README.md:309 | document or source |
| Onyx 3000 G-brick L1: its identity and its addressing. | README.md:312 | document or source |
| Onyx 3000 G-brick pipes: whether two pipes split across two I/O bricks, and which pipe number the two RM-count statements use. | README.md:315 | hardware |
| Onyx 3000 G-brick pipes: whether an IR3 and an IR4 pipe, or the older InfiniteReality and InfiniteReality2 sets, can share one G-brick or one pipe. | README.md:318 | document or source |
| InfiniteReality4: the RM11 count per pipe, and the pipe's total texture memory. | README.md:321 | document or source |
| N-brick: which G-brick pipe sits on which N-brick pipe connector pair. | README.md:324 | hardware |
| HPC3 Ethernet: the width of the receive descriptor write-back. | README.md:328 | hardware |
| HPC3 Ethernet: the update rule of the receive current descriptor pointer, and why IRIX writes it at initialisation. | README.md:331 | hardware |
| HPC3 Ethernet: the update rules of the transmit pointers at offsets `0x1a000` and `0x1a004`. | README.md:334 | hardware |
| HPC3 Ethernet: the status of a lost frame while the receive channel is stopped, and whether the FIFO drains. | README.md:337 | hardware |
| HPC3 Ethernet: how receive buffer overflow is cleared. | README.md:340 | hardware |
| HPC3 Ethernet: the IRIX 6.5.22 driver. | README.md:343 | binary |
| AIC-7880 (O2 onboard SCSI): the register offsets and bit positions the AIC-7870 book does not give for this chip, and the timing and reset rules that stay open. | README.md:347 | document or source |
| O2 secondary cache block size. | README.md:350 | document or source |
| R10000 alias results. | README.md:352 | document or source |
| R10000 secondary index width. | README.md:354 | document or source |
| R10000 CACHE exception registers. | README.md:356 | document or source |
| R10000 primary I refill way choice. | README.md:358 | document or source |
| R14000 Config write mask. | README.md:360 | document or source |
| R14000 Config bit 24. | README.md:362 | document or source |
| R14000 soft reset preservation. | README.md:364 | hardware |
| R14000 partial LWR upper word. | README.md:366 | document or source |
| R14000 narrow big-endian store lanes. | README.md:368 | hardware |
| R10000 hit after a virtual-index mismatch. | README.md:370 | hardware |
| R10000 secondary doubleword order. | README.md:372 | hardware |
| R10000 primary I tag width. | README.md:374 | document or source |
| R10000 never-written secondary quadword. | README.md:376 | hardware |
| Primary instruction and data independence. | README.md:378 | document or source |
| MACE PCI DMA visibility. | README.md:380 | document or source |
| O2 system ROM: which flash part and wiring each O2 revision uses. | README.md:382 | document or source |
| O2 system ROM: protection and boot-block lock state of a fitted flash. | README.md:384 | document or source |
| O2 system ROM: offset of a programmed image. | README.md:386 | document or source |
| AT29C040A chip erase. | README.md:388 | document or source |
| O2 system ROM: first fetch after reset. | README.md:390 | hardware |
| Origin 300 NUMAlink module: the router chip identity and revision. | README.md:392 | document or source |
| Origin 300 PCI expansion module: the BIC's silicon, slot data width and EEPROM. | README.md:394 | document or source |
| Origin 3000 NASIDs: the discovery table's type codes. | README.md:399 | document or source |
| Origin 3000 MetaRouter graphs: node-number distribution and the global barrier at 128 hubs. | README.md:405 | hardware |
| Origin 3000 router role: the pins behind register `0x50` bits 23:20. | README.md:407 | hardware |
| Origin 3000 416-processor drawing: 204 cables. | README.md:409 | document or source |
| Origin 3900 router cabling: R-brick ports and the half-full sizes. | README.md:412 | document or source |
| Origin 3000 and 3900 I/O racks at the large sizes. | README.md:414 | document or source |
| Origin 200 slots 5 and 7: the chassis position of each PCI device. | README.md:417 | document or source |
| Origin 200 device 4. | README.md:419 | document or source |
| R-brick: whether the stock PROM or IRIX needs an L2 for a routed system. | README.md:424 | binary |
| R-brick: which two ports a six-port brick disables. | README.md:426 | document or source |
| R-brick: the router ASIC register layout on the fitted revision. | README.md:428 | document or source |
| R-brick: whether a warm reset clears the permit bits and masks. | README.md:430 | binary |
| R-brick: which serial-number comparison the stock L1 runs. | README.md:432 | binary |
| R-brick: what the router-type setting changes. | README.md:434 | document or source |
| R-brick: height and the second router in the 8-to-16-processor bundles. | README.md:436 | document or source |
| SEEQ 80C03: the 80C03 data sheet. | README.md:441 | document or source |
| SEEQ 80C03: the encoding of the inter-packet gap register, and whether the transmit command needs `0xf0`. | README.md:444 | hardware |
| Tigon: when bit 20 of the PCI State register shows the host-selected width after reset. | README.md:449 | document or source |
| Tigon: the PCI State register offset. | README.md:451 | document or source |
| Visual Workstation open points. | README.md:505 | document or source |
| Visual Workstation reset values and extents. | README.md:510 | document or source |
| IP35 host crossbar port: what fixes `II_WCR[3:0]`. | README.md:516 | hardware |
| Lithium audio and AD1843 open points. | README.md:521 | document or source |
| HAL follow-on open points. | README.md:526 | document or source |
| Ethernet interrupt control, NT 4.0 pointer and Server service open points. | README.md:533 | document or source |
| Indigo audio: the DSP56001 block and HAL1. | README.md:570 | document or source |
| TPU: instruction semantics, microcode, library and arithmetic. | README.md:575 | document and hardware |
| O2 R5000-family modules: the mode-PROM pad wiring and the software cold reset. | README.md:580 | document or source |
| O2 rear serial ports: line drivers and the 6.5.22 and 6.5.30 drivers. | README.md:582 | document or source |
