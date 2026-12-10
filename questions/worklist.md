# Ranked worklist of open questions

Written 2026-11-26 from [README.md](README.md) and the question files in this directory. An entry is one bullet of README.md or one question file not already covered by a bullet. Line numbers are of README.md at the commit that added this file; they drift as entries are edited, so search by title.

## Counts

| | Entries |
|---|---:|
| Open entries at the start of pass 1 | 216 |
| Pass 1 result: settled and deleted / settled-unknown / remaining open | 4 / 97 / 115 |
| Pass 2 (2026-11-27): settled | 8 |
| Pass 2: reopened from settled-unknown | 6 |
| Pass 2: moved to settled-unknown by the re-triage | 11 |
| Pass 2: new narrowed entry (NASID router weight table) | 1 |
| Settled-unknown after pass 2 | 100 |
| Remaining open after pass 2, of which 11 re-triaged and kept | 105 |
| Pass 3 (2026-11-26): settled-unknown table entries audited | 89 |
| Pass 3: reopened to open, with a route | 17 |
| Pass 3: confirmed unknown (audit line added) | 64 |
| Pass 3: unsure | 8 |
| Settled-unknown after pass 3 (72 table rows, of which 8 unsure, plus 11 re-triaged) | 83 |
| Pass 4 (2026-11-27, binary reads): settled and deleted | 3 |
| Pass 4: moved to settled-unknown (the L1 half read in each case) | 5 |
| Pass 4: narrowed and kept open | 4 |
| Settled-unknown after pass 4 | 88 |
| Remaining open after pass 4 (105 after pass 2, plus 17 reopened by the audit, less 3 settled and 5 moved) | 114 |

Pass 2 reading: the six NASID entries (rows 46 to 50 and 63) and two settled-unknown entries (the discovery table's type codes, the Tigon PCI State offset) are settled; the R-brick L1 entries (five) and the AIC-7880 entry are reopened with a held binary or public driver as the route; the scratch 1 entry (row 39) is narrowed. Pass 1 text follows for the unchanged rows.

Pass 4 reading (2026-11-27): the bank-0 swap guard, the 256 MB code and the R-brick serial comparison are settled; the board-identification word, the poll timing and three R-brick hardware halves (the ASIC's port enable, the warm-reset effect, the router-type pins) are settled-unknown after the binary reads; the pending bank bits, the L2 need of a routed system, the SHub 2 reset path (SAL_A vector walk and the callers of `0xff491b90` settled, the processors' export weight narrowed) and the NASID router weight table (a 9 x 9 word table that no PROM instruction writes) are narrowed. One earlier claim was withdrawn: the reset-window page's "bank 0 is at least 512 MB" rested on a misread string reference ([ip35-reset-window.md](ip35-reset-window.md)).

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
| 1 | SHub 2: reset path past the memory test, and hardware reset values. | README.md:460 | narrowed 2026-11-27 (pass 4) | SAL_A vector walk and the callers of `0xff491b90` settled; `0xff4fc2a0` is a presence mask, the export weight word's writer is open |
| 2 | SN2 PROM: init path and hardware answers. | README.md:461 | re-triaged 2026-11-27 | still open; stages read, SAL_B on the SHub 1 images remains |
| 3 | NUMAlink 4 router: values, encodings and programming. | README.md:464 | re-triaged 2026-11-27 | still open (software now) |
| 4 | Altix brick identity: type characters, EEPROM and KLCONFIG contents. | README.md:468 | re-triaged 2026-11-27 | still open (software now) |
| 5 | SN1 IA-64: what the simulator answered for the Bridge during I/O init. | README.md:474 | re-triaged 2026-11-27 | still open (software now) |
| 6 | Controller host protocol: SHub 2 UART location, FIFO depth, no-argument requests, event frame, L2 routing, L2 baud, the 4700's controller link, address type 2, SAL subchannel mapping. | README.md:479 | re-triaged 2026-11-27 | still open (mixed) |
| 7 | Altix 350 base I/O cards. | README.md:484 | re-triaged 2026-11-27 | still open (mixed) |
| 8 | TIOCP: which product carries one. | README.md:60 | settled-unknown 2026-11-27 (re-triage) | needs a document or hardware; not worked |
| 9 | SHub: registers the public header does not name. | README.md:456 | re-triaged 2026-11-27 | narrowed: names settled; reset values and roles are settled-unknown |
| 10 | SHub 1 I/O interface: reset values and the unused registers. | README.md:457 | re-triaged 2026-11-27 | narrowed: reset values and roles need a specification; PROM sub-items stay |
| 11 | SN2 address map: SHub 2 field values, memory layout and the GET space. | README.md:458 | re-triaged 2026-11-27 | narrowed: formula read; V is hardware; GET space has no software |
| 12 | SN2 SAL: PROM behaviour behind each call. | README.md:459 | re-triaged 2026-11-27 | still open (software now, not missing source) |
| 13 | Madison L3 cache-as-RAM: what PAL 520's commands do in silicon. | README.md:462 | settled-unknown 2026-11-27 (re-triage) | needs a document or hardware; not worked |
| 14 | PAL image authentication: the processor service. | README.md:463 | settled-unknown 2026-11-27 (re-triage) | needs a document or hardware; not worked |
| 15 | Silicon Graphics Prism: SHub generation, TIOCA wiring, GPU part, PROM. | README.md:466 | settled-unknown 2026-11-27 (re-triage) | needs a document or hardware; not worked |
| 16 | Altix 4700 and 450: router wiring, expansion-blade bridges, base I/O chips, board codes. | README.md:467 | settled-unknown 2026-11-27 (re-triage) | needs a document or hardware; not worked |
| 17 | Synergy beyond the interrupt-mask and performance registers. | README.md:472 | settled-unknown 2026-11-27 (re-triage) | needs a document or hardware; not worked |
| 18 | SN1 IA-64: where the Bedrock UART sits. | README.md:473 | settled-unknown 2026-11-27 (re-triage) | needs a document or hardware; not worked |
| 19 | SN1 IA-64: did the node ship. | README.md:475 | settled-unknown 2026-11-27 (re-triage) | needs a document or hardware; not worked |
| 20 | TIOCX and RASC: bitstream-dependent registers. | README.md:480 | settled-unknown 2026-11-27 (re-triage) | needs a document or hardware; not worked |
| 21 | SHub 1 inbound DMA (II side). | README.md:485 | settled-unknown 2026-11-27 (re-triage) | needs a document or hardware; not worked |
| 22 | Altix 330 onboard devices. | README.md:493 | settled-unknown 2026-11-27 (re-triage) | needs a document or hardware; not worked |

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
| 38 | ~~IP35 PROM size probe: the bank-0 swap guard.~~ | README.md:249 | settled 2026-11-27 | questions/ip35-prom-memory-bank-config.md item 3 (guard: bank byte 0 zero or bank 0 in the disabled list, then the first of banks 1 to 3 that is nonzero and not disabled) |
| 39 | IP35 PROM: bits 62 and 61 of local-block scratch 1 (`0x9200000001608008`). | README.md:275 | narrowed 2026-11-27 | mask resolved; bits 62:61 have no PROM writer; next is a hardware read |
| 40 | Onyx 3000 V-brick: which Crosstalk widget the V12 answers at, whether the Xbridge heads answer on an empty brick, and which type letter and board records its L1 reports. | README.md:288 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 41 | Onyx 3000 graphics console: which keyboard the I-brick PROM binds when both an IOC3 PS/2 path and a USB path could exist. | README.md:291 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 42 | IP35 boot probes: silicon effect of the PI `+0x20` write, the PIC `0x48` link register, and the writer of MD `0x7c0050`. | README.md:294 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 43 | PCI cage Bridge: revision, and the PIC branches of the PIO window helper. | README.md:296 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 44 | DIVO and DIVO-DVC: the on-board MIPS firmware, the LINC and VIP behaviour behind the mailbox, frame-time packets and the Bridge widget identity. | README.md:306 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 45 | Bridge DMA: pages at or above 2 GiB handed out as 32-bit direct-map addresses. | README.md:307 | open, software route | try the IRIX 6.5.7m source first, then the shipped binary |
| 46 | ~~Origin 3000 NASIDs: how the calculation numbers several hubs on one router.~~ | README.md:396 | settled 2026-11-27 | platforms/ip35/nasid-numbering.md (hub index, router numbering) |
| 47 | ~~Origin 3000 NASIDs: inputs to the calculation.~~ | README.md:397 | settled 2026-11-27 | platforms/ip35/nasid-numbering.md (inputs) |
| 48 | ~~Origin 3000 NASIDs: the PROM flag word.~~ | README.md:398 | settled 2026-11-27 | platforms/ip35/nasid-numbering.md (flag word is FP register f0, bit 53 = DIP switch 0x20) |
| 49 | ~~Origin 3000 NASIDs: what fills the IP35 node table, and in what order.~~ | README.md:401 | settled 2026-11-27 | platforms/ip35/nasid-numbering.md (filled by the base I/O PROM, master first) |
| 50 | ~~Origin 3000 NASIDs: scratch 1 in the PROM.~~ | README.md:403 | settled 2026-11-27 | platforms/ip35/nasid-numbering.md (low 12 bits of scratch 1, by vector write) |
| 51 | Origin 3000 MetaRouter graphs: why the PROM's routes for the draft 128-processor 3800 table contain a cycle. | README.md:404 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 52 | IP35 PROM: where a node that prints nothing is stopped, and how it frames L1 requests. | README.md:411 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 53 | IP35 USB OHCI controllers. | README.md:489 | open, software route | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 54 | Xbow: interrupt vector assignment. | README.md:74 | narrowed | try the IRIX 6.5.7m source first, then the shipped binary |
| 55 | Hub PI write-buffer errors: which fault sets which. | README.md:121 | narrowed | try the IRIX 6.5.7m source first, then the shipped binary |
| 56 | Bedrock block boundaries and indexed families. | README.md:155 | narrowed | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 57 | IP35 board-identification word: class 0xc, bits 11:4, and what a real processor module drives in bits 3:0. | README.md:226 | settled-unknown 2026-11-27 (pass 4) | PROM re-surveyed (56 loads, all mask bits 15:12); needs a document or a raw read |
| 58 | IP35 flash configuration block: where a real Fuel's reference record comes from and the checksum rule at +0x34. | README.md:233 | open | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 59 | IP35 network-interface port status: bit 0 and bit 2, and the whole word on a node with no router. | README.md:238 | open | binary reading (PROM or kernel, Ghidra or objdump); the 6.5.7m tree is IP27/SN1 only |
| 60 | ~~IP35 PROM refusal of 256 MB DIMM banks "on IP27 node boards": what selects it on an IP35 board.~~ | README.md:241 | settled 2026-11-27 | questions/ip35-prom-memory-bank-config.md item 6 (the text is code 0x2f of the shared code table; no site found raises it, inferred; the public IP27 PROM used a 180 or 195 MHz clock test the IP35 image lacks) |
| 61 | IP35 PROM: pending bank 0 bits 12 to 17 and the progress doublewords at 0x100000c0. | README.md:254 | narrowed 2026-11-27 (pass 4) | the wait loop, its helpers and the 0xc0/0xff progress codes are read; the setter and the bits' meaning are open |
| 62 | IP35 PROM: what a poll pass costs in time (uncached instruction fetch from the boot window, uncached register load) and the real-time counter's period on hardware. | README.md:260 | settled-unknown 2026-11-27 (pass 4) | PROM strings and routines re-checked; no calibration in any binary; needs hardware |
| 63 | ~~Origin 3000 NASIDs: which PROM routine assigns the processors' virtual ids.~~ | README.md:402 | settled 2026-11-27 | platforms/ip35/nasid-numbering.md (virtual ids from the base I/O PROM) |
| 63a | Origin 3000 NASIDs: the router weight table. | README.md:397 | narrowed 2026-11-27 (pass 4) | a 9 x 9 word table at `0x1fd686b0`, weight in bits 15:8; no PROM instruction stores into it; what loads that memory is open |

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

Each entry carries a "Settled-unknown 2026-11-26" (or 2026-11-27, from the re-triage) line naming what would settle it. They are not worked.

| Entry | Where | Needs |
|---|---|---|
| Chip numbering inside the shared Bridge-family accessors: the type 3 part. | README.md:45 | document or source audited 2026-11-26: searched SN2 and mainline Linux trees for PCI IDs 0xe000 and 0xe010 (none for a PIC or Bridge part), IRIX 6.5.30 headers sys/PCI, sys/xtalk and sys/SN (only Hub constants), the held Bridge and Crossbow specifications, and the Library for a PIC or Bridge overview. |
| Xbow: what a widget does when its port is link-reset. | README.md:72 | document and hardware audited 2026-11-26: searched the Library for the Crosstalk interface specification (only the Crossbow specification, already held), and the held Crossbow specification for link-reset text (Crossbow side only). |
| CRIME: what the identification register's upper word holds on a CRIME 1.5; where the CPU error status lives on a 1.5. | README.md:79 | hardware audited 2026-11-26: searched the held CRIME 1.5 specification (CPU error status at 0x4048) and the IRIX 6.5.7m source for the 0x48 and 0x4048 offsets (no 1.5 readback). |
| MACE: revision strap at `0x310000` bit 4. | README.md:100 | hardware audited 2026-11-26: searched the held MACE specification for 0x310000 (absent; its revision code sits in the video header). |
| MACE: calendar-clock user RAM stride. | README.md:102 | hardware audited 2026-11-26: searched the held MACE specification calendar-clock section (no read of the user RAM on a part). |
| IP35 PROM: the 1 GHz R16000 configuration word. | README.md:112 | hardware audited 2026-11-26: searched the Library for the R16000 1 GHz processor (no PROM word, manual or capture names a 1 GHz configuration word). |
| Origin 300 option slots on XBridge head E: INTB to INTD and the slot labels. | README.md:115 | document or source audited 2026-11-26: searched the Library for Origin 300 NUMAlink and option-module documents (only the Origin 3000 future-work note and a PROM update thread). |
| HEART large PIO window: what the silicon decodes. | README.md:126 | hardware audited 2026-11-26: searched the Library for HEART window documentation (the Bridge ASIC specification rev 4.0 gives the widget space map, not the HEART decode). |
| PIC fields and revisions. | README.md:129 | document or source audited 2026-11-26: searched the Library for PIC and Altix bridge specifications (none held). |
| PIC interrupt loss and DMA write granularity. | README.md:131 | document and hardware audited 2026-11-26: searched the Library for PIC interrupt-packet and DMA specifications (none held). |
| PIC direct-window lane sense (Device bit 19). | README.md:139 | hardware audited 2026-11-26: searched the Library for PIC specifications (none held). |
| PIC force register and enable gating. | README.md:148 | hardware audited 2026-11-26: searched the Library for PIC specifications (none held). |
| Bedrock processor-interface performance registers: fields and reset values. | README.md:164 | hardware audited 2026-11-26: searched the Library for Bedrock and SHub register specifications (hits are our own datasheets and a source map, no vendor specification). |
| Bedrock error status clear: the second-error and read effects. | README.md:166 | hardware audited 2026-11-26: searched the Library for Bedrock and SHub register specifications (hits are our own datasheets and a source map, no vendor specification). |
| Bedrock pending bits 25 to 34: what sets bits 29 to 34. | README.md:168 | hardware audited 2026-11-26: searched the Library for Bedrock and SHub register specifications (hits are our own datasheets and a source map, no vendor specification). |
| IOC4: why the word at `0x24` is cleared only from revision 79. | README.md:176 | document or source audited 2026-11-26: searched the SN2 Linux tree's IOC4 documentation (no 0x24 or revision-79 text), the Linux IOC4 serial driver (minimum firmware revision 62 only), the IRIX 6.5.7m source for IOC4 revision checks (none), and the Library for IOC4 revision (our IOC3 datasheet only). |
| CRIME rendering engine: field layouts the specification does not print. | README.md:180 | binary UNSURE 2026-11-26: IRIX 6.5.30 library file names hold no CRIME renderer; the contents of the shipped binaries were not searched and the Library was not searched for this entry. |
| DM8 board contents: sub-device ID, EEPROM image, part numbers. | README.md:196 | document or source audited 2026-11-26: searched the Library for DM8 and digital-media audio terms (the Digital Media Programming Guide and our Tezro datasheet; no board parts list). |
| DM8 converter identities. | README.md:206 | document or source audited 2026-11-26: searched the Library for DM8 and digital-media audio terms (no board photograph or converter datasheet among the hits). |
| Tezro tower onboard audio chip. | README.md:209 | document or source audited 2026-11-26: searched the Library for DM8 and digital-media audio terms (no tower hinv or daughtercard photograph among the hits). |
| The SGI "basic audio" PCI option and the release that added `emu_dd`. | README.md:212 | document or source audited 2026-11-26: searched IRIX 6.5.7m for basic-audio and emu_dd (none); the held IRIX 6.5.30 media has emu_dd only in the IP35 boot set; the overlays between 6.5.23 and 6.5.29 are not held, so the release that added it cannot be pinned. |
| IP22-family audio objects. | README.md:215 | document or source UNSURE 2026-11-26: the IRIX 6.5.30 IP22 boot set was searched for audio object names (none found by name); the dmedia package's IP22 object directory was not located. |
| Fuel and Octane support for the DM8; Fuel support for the RAD board. | README.md:221 | document or source audited 2026-11-26: searched the Library for DM8 and Fuel support (digital-media guide and our datasheets only; no hinv or support list). |
| USB audio converter for the Fuel (007-4530-001). | README.md:224 | document or source UNSURE 2026-11-26: the Fuel USB digital audio converter quick start guide (007-4530-001), which the entry names, is published; it was not read for descriptor data. |
| BCM5701 on the IO9: the DMA share of the time from transmit doorbell to receive completion. | README.md:267 | hardware audited 2026-11-26: searched the Library for Broadcom and Tigon networking documents (our bcm570x datasheet only; no DMA timing). |
| Onyx 3000 N-brick: the widget a G-brick pipe answers at behind an N-brick. | README.md:289 | hardware audited 2026-11-26: searched the Library for Onyx 3000 bricks and N-brick hinv listings (none held). |
| IP35 network port reset: reach of the local reset. | README.md:292 | hardware audited 2026-11-26: searched the Library for Bedrock specifications (none held). |
| DM2: widget revision, XG reset values and the meaning of widget status bit 5. | README.md:300 | hardware audited 2026-11-26: searched the Library for DM2 and VBOB board documents (only the graphics discovery note). |
| DM2: VBOB message set and replies. | README.md:302 | hardware audited 2026-11-26: searched the Library for DM2 and VBOB board documents (only the graphics discovery note). |
| Onyx 3000 G-brick L1: the three conflicting rows of the management tables. | README.md:309 | document or source audited 2026-11-26: searched the Library for 108-0241-001 (no hit); the held neighbours, 108-0240-002 (Origin 3000 system architecture) and a Linux networking guide, are not the System Controllers manual. |
| Onyx 3000 G-brick L1: its identity and its addressing. | README.md:312 | document or source audited 2026-11-26: searched the Library for 108-0241-001 (no hit); the held neighbours are not the System Controllers manual. |
| Onyx 3000 G-brick pipes: whether two pipes split across two I/O bricks, and which pipe number the two RM-count statements use. | README.md:315 | hardware audited 2026-11-26: searched the Library for InfiniteReality and G-brick pipe documents (only our graphics notes). |
| Onyx 3000 G-brick pipes: whether an IR3 and an IR4 pipe, or the older InfiniteReality and InfiniteReality2 sets, can share one G-brick or one pipe. | README.md:318 | document or source audited 2026-11-26: searched the Library for InfiniteReality and G-brick pipe documents (only our graphics notes). |
| InfiniteReality4: the RM11 count per pipe, and the pipe's total texture memory. | README.md:321 | document or source audited 2026-11-26: searched the Library for InfiniteReality and G-brick pipe documents (only our graphics notes). |
| N-brick: which G-brick pipe sits on which N-brick pipe connector pair. | README.md:324 | hardware audited 2026-11-26: searched the Library for N-brick cabling (none held). |
| HPC3 Ethernet: the width of the receive descriptor write-back. | README.md:328 | hardware audited 2026-11-26: searched the Library for HPC3 Ethernet (only our notes and an OpenBSD boot log; public drivers show software expectations, not the chip rule). |
| HPC3 Ethernet: the update rule of the receive current descriptor pointer, and why IRIX writes it at initialisation. | README.md:331 | hardware audited 2026-11-26: searched the Library for HPC3 Ethernet (only our notes and an OpenBSD boot log; public drivers show software expectations, not the chip rule). |
| HPC3 Ethernet: the update rules of the transmit pointers at offsets `0x1a000` and `0x1a004`. | README.md:334 | hardware audited 2026-11-26: searched the Library for HPC3 Ethernet (only our notes and an OpenBSD boot log; public drivers show software expectations, not the chip rule). |
| HPC3 Ethernet: the status of a lost frame while the receive channel is stopped, and whether the FIFO drains. | README.md:337 | hardware audited 2026-11-26: searched the Library for HPC3 Ethernet (only our notes and an OpenBSD boot log; public drivers show software expectations, not the chip rule). |
| HPC3 Ethernet: how receive buffer overflow is cleared. | README.md:340 | hardware audited 2026-11-26: searched the Library for HPC3 Ethernet (only our notes and an OpenBSD boot log; public drivers show software expectations, not the chip rule). |
| HPC3 Ethernet: the IRIX 6.5.22 driver. | README.md:343 | binary UNSURE 2026-11-26: the IRIX 6.5-base and 6.5.30 IP22 and IP32 boot sets are held, but the 6.5.22 overlay is not; the IP32 boot set has an object named mhpckm.o that was not identified as the enet driver. |
| O2 secondary cache block size. | README.md:350 | document or source audited 2026-11-26: searched the Library for R10000 secondary-cache documents (the R10000 user manual is cited by a machine file but not held). |
| R10000 alias results. | README.md:352 | document or source audited 2026-11-26: searched the Library for the R10000 user manual (not held; cited only by a machine file). |
| R10000 secondary index width. | README.md:354 | document or source audited 2026-11-26: searched the Library for the R10000 user manual (not held; cited only by a machine file). |
| R10000 CACHE exception registers. | README.md:356 | document or source audited 2026-11-26: searched the Library for the R10000 user manual (not held; cited only by a machine file). |
| R10000 primary I refill way choice. | README.md:358 | document or source audited 2026-11-26: searched the Library for the R10000 user manual (not held; cited only by a machine file). |
| R14000 Config write mask. | README.md:360 | document or source UNSURE 2026-11-26: the IRIX 6.5.7m IP30 PROM source mentions R14000 and was not read for Config bits; the R14000 manual is not held. |
| R14000 Config bit 24. | README.md:362 | document or source UNSURE 2026-11-26: the IRIX 6.5.7m IP30 PROM source mentions R14000 and was not read for Config bits; the R14000 manual is not held. |
| R14000 soft reset preservation. | README.md:364 | hardware audited 2026-11-26: searched the Library for R14000 documents (none held; hardware only). |
| R14000 partial LWR upper word. | README.md:366 | document or source UNSURE 2026-11-26: the IRIX 6.5.7m IP30 PROM source mentions R14000 and was not read for Config bits; the R14000 manual is not held. |
| R14000 narrow big-endian store lanes. | README.md:368 | hardware audited 2026-11-26: searched the Library for R14000 documents (none held; hardware only). |
| R10000 hit after a virtual-index mismatch. | README.md:370 | hardware audited 2026-11-26: searched the Library for the R10000 user manual (not held). |
| R10000 secondary doubleword order. | README.md:372 | hardware audited 2026-11-26: searched the Library for the R10000 user manual (not held). |
| R10000 primary I tag width. | README.md:374 | document or source audited 2026-11-26: searched the Library for the R10000 user manual (not held). |
| R10000 never-written secondary quadword. | README.md:376 | hardware audited 2026-11-26: searched the Library for the R10000 user manual (not held). |
| Primary instruction and data independence. | README.md:378 | document or source audited 2026-11-26: searched the Library for the R10000 user manual (not held). |
| O2 system ROM: which flash part and wiring each O2 revision uses. | README.md:382 | document or source audited 2026-11-26: searched the Library for AT29C040A and O2 PROM documents (only our own O2 PROM datasheet and a stub). |
| O2 system ROM: protection and boot-block lock state of a fitted flash. | README.md:384 | document or source audited 2026-11-26: searched the Library for AT29C040A and O2 PROM documents (only our own O2 PROM datasheet and a stub). |
| O2 system ROM: offset of a programmed image. | README.md:386 | document or source audited 2026-11-26: searched the Library for AT29C040A and O2 PROM documents (only our own O2 PROM datasheet and a stub). |
| AT29C040A chip erase. | README.md:388 | document or source audited 2026-11-26: searched the Library for AT29C040A (no Atmel datasheet held). |
| O2 system ROM: first fetch after reset. | README.md:390 | hardware audited 2026-11-26: searched the Library for R10000 and O2 reset documents (none held; hardware only). |
| Origin 300 NUMAlink module: the router chip identity and revision. | README.md:392 | document or source audited 2026-11-26: searched the Library for Origin 300 NUMAlink module documents (none held). |
| Origin 300 PCI expansion module: the BIC's silicon, slot data width and EEPROM. | README.md:394 | document or source audited 2026-11-26: searched the Library for Origin 300 PCI expansion documents (none held). |
| Origin 3000 MetaRouter graphs: node-number distribution and the global barrier at 128 hubs. | README.md:405 | hardware audited 2026-11-26: searched the Library for MetaRouter and Origin 3000 barrier documents (only our router notes and a large shared-memory slide set). |
| Origin 3000 router role: the pins behind register `0x50` bits 23:20. | README.md:407 | hardware audited 2026-11-26: searched the Library for MetaRouter and router documents (none held). |
| R-brick: the router ASIC register layout on the fitted revision. | README.md:428 | document or source audited 2026-11-26: searched the Library for Origin 3000 router documents (our router notes only; no register specification). |
| R-brick: height and the second router in the 8-to-16-processor bundles. | README.md:436 | document or source audited 2026-11-26: searched the Library for Origin 3000 router documents (our router notes only; no register specification). |
| SEEQ 80C03: the 80C03 data sheet. | README.md:441 | document or source audited 2026-11-26: searched the Library for 80C03 (no datasheet; an OpenBSD port write-up only). |
| Tigon: when bit 20 of the PCI State register shows the host-selected width after reset. | README.md:449 | document or source audited 2026-11-26: searched the Library for Tigon documents (the only Tigon hit is the Broadcom Tigon3 driver, a different chip). |
| Ethernet interrupt control, NT 4.0 pointer and Server service open points. | README.md:533 | document or source audited 2026-11-26: searched the Library for Intel 8255x documents (none held; boot log and PCI ID list only); public drivers show software expectations, not chip behaviour. |
| Indigo audio: the DSP56001 block and HAL1. | README.md:570 | document or source UNSURE 2026-11-26: the Digital Media Programming Guide (007-1799-040) matches the DSP56001 search; it was not read. The HAL1 search returned nothing. |
| O2 R5000-family modules: the mode-PROM pad wiring and the software cold reset. | README.md:580 | document or source audited 2026-11-26: searched the Library for CRIME 1.1 specification (none held); the module schematic is not held. |
## Reopened by the 2026-11-27 audit

| Entry | Where | Route |
|---|---|---|
| R-brick: whether the stock PROM or IRIX needs an L2 for a routed system | README.md | narrowed 2026-11-27: the L1 half is read (power only from the console or a USB host); the PROM and IRIX half is open |
| R-brick: which two ports a six-port brick disables | README.md | answered for the L1 (records 6 and 7, a fixed loop); the ASIC half is settled-unknown 2026-11-27 |
| R-brick: whether a warm reset clears the permit bits and masks | README.md | settled-unknown 2026-11-27: the L1 writes only expander outputs; the chip's reaction needs a document |
| R-brick: which serial-number comparison the stock L1 runs | README.md | ~~settled 2026-11-27~~: the reference-string check; platforms/bricks/rbrick.md |
| R-brick: what the router-type setting changes | README.md | settled-unknown 2026-11-27: the nibble reaches `ROUTER CONTROL` bits 7:4 at reset release; the chip inputs need a document |
| AIC-7880: register offsets and bit positions | README.md | public `aic7xxx.reg` in the Library for the family; `HADDLDSEL` settled (inferred), `STCNT` and the rest open |

## Reopened by the 2026-11-26 audit

Each entry below was settled-unknown and now has a route the audit found in a source we hold. Its README entry still carries the settled-unknown tag; the route here is what the next session starts from.

| Entry | Where | Route |
|---|---|---|
| IP27 and IP35: where the processor's reset mode bits come from. | README.md:118 | IP27 PROM technical reference, 108-0170-001. Read its mode-bit and flash-start sections for the IP27 half only; the IP35 half needs a Hub or Bedrock specification. |
| IOC3: why interrupts are polled while the top interrupt bits are enabled. | README.md:174 | IRIX 6.5.7m source, the kernel IOC3 driver (ioc3_poll and its poll-state flags). Read the comments and call site for the real-time interrupt defect. |
| IP35 PROM: the wall-clock length of the L1 request timeout. | README.md:277 | held IP35 PROM image (the firmware set, ip35prom.img). Trace the stores to the clock-ratio register the entry names, as its own condition requires. |
| MACE PCI DMA visibility. | README.md:380 | MACE specification held in the RE root: section 1.2 (DMA ring buffers) and section 2.3.6 (DMA descriptors), for the buffering and translation rules. |
| Origin 3000 416-processor drawing: 204 cables. | README.md:409 | Origin 3000 internal technical configuration, document 108-0266-001. Check for cable counts and the 416-processor layout. |
| Origin 3900 router cabling: R-brick ports and the half-full sizes. | README.md:412 | Origin 3000 internal technical configuration, document 108-0266-001. Check for 3900 router cabling and half-full sizes. |
| Origin 3000 and 3900 I/O racks at the large sizes. | README.md:414 | Origin 3000 internal technical configuration, document 108-0266-001. Check for I/O rack rules at the large sizes. |
| Origin 200 slots 5 and 7: the chassis position of each PCI device. | README.md:417 | Origin 200 Owner's Guide (maintenance and diagnostics chapters). Check for the slot and device layout. |
| Origin 200 device 4. | README.md:419 | Origin 200 Owner's Guide (maintenance and diagnostics chapters). Check for the device 4 probe. |
| SEEQ 80C03: the encoding of the inter-packet gap register, and whether the transmit command needs `0xf0`. | README.md:444 | OpenBSD sys/dev/ic/seeq8003reg.h: TXCMD_ENABLE_C (0xf0, 80C03 mode) and the inter-packet-gap field. Settles the 0xf0 enable and the register encoding; the wire capture stays hardware. |
| Visual Workstation open points. | README.md:505 | Linux history tree: arch/x86/kernel/visws_quirks.c, arch/x86/include/asm/visws/cobalt.h, arch/x86/include/asm/visws/lithium.h, Documentation/sgi-visws.txt. Software expectations for the bus-0, timer, board-type and PCI-map items. |
| Visual Workstation reset values and extents. | README.md:510 | Linux history tree: arch/x86/include/asm/visws/cobalt.h and lithium.h for register extents. Reset values stay hardware. |
| IP35 host crossbar port: what fixes `II_WCR[3:0]`. | README.md:516 | SN2 SAL images held in the RE root (SAL 10.54 and 10.40, shub1snprom.bin), which name II_WCR. Find the writer and what sets bits 3:0. |
| Lithium audio and AD1843 open points. | README.md:521 | Linux history tree: sound/oss/vwsnd.c and Documentation/sound/oss/vwsnd (Lithium audio); AD1843 datasheet (1996 revision). |
| HAL follow-on open points. | README.md:526 | Linux history tree: arch/x86/kernel/visws_quirks.c and cobalt.h for the Cobalt in-service and entry-29 items. The Windows HAL points are not answered by this tree. |
| TPU: instruction semantics, microcode, library and arithmetic. | README.md:575 | IRIX 6.5.30 headers sys/tpureg.h and sys/tpuerrno.h, and the IRIX 6.5.7m source (TPU references, 97 token hits). Read for instruction and library definitions. |
| O2 rear serial ports: line drivers and the 6.5.22 and 6.5.30 drivers. | README.md:582 | IRIX 6.5.30 IP32 boot set, object tserialio.o (serial I/O). The 6.5.22 driver is not held; the line-driver half needs the schematic. |
