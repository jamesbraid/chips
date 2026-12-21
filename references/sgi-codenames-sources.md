# SGI names: sources and exposure

Where each name on the [SGI names list](sgi-codenames.md) came from, with every source we found it in and how public
each source is (its exposure). It includes names that only the IRIX source tree carries. A name is a fact
here; the surrounding source text is not copied.

Each name has one kind: codename, platform or architecture, product, board or designator, chip or ASIC, bus or interconnect, brick type, software or release, or other nomenclature. The accepted codenames are in the five tables below, from "Systems, boards and IP numbers" to "Software projects and release names". Every other name is under "Other names, by kind", after the L1 brick-type tables. Names the search turned up that are not SGI names are under "Searched and not accepted".

## How to read the tables

**Exposure** says how public the best source for a name is. A name found in several kinds of source gets its most public
exposure, and the other kinds are listed after "also".

- **PUBLIC**: printed by hardware or firmware (a PROM banner, a controller prompt), in a published manual, in public
  code (Linux, OpenBSD, NetBSD, and their SGI ports), on a public web page or in a public Usenet post.
- **SHIPPED**: in a shipped IRIX binary, script or firmware image, with no public document naming it.
- **RESTRICTED**: in the IRIX source tree only. The name is a fact; the text around it is not copied here.
- **UNCLASSIFIED**: the only source is a page in this repository whose own evidence we could not trace to one of the
  three kinds above. These names need a primary source (none of the accepted codenames; see Gaps).
- **SGI document with confidentiality banner**: a published SGI manual that prints an SGI Confidential banner. Cited by document number and page; its text is not copied.

**Mapping** is what the name refers to. A "(?)" before a description marks a mapping that is unsure: one source, a
source that calls itself a draft, or sources that disagree. "mapping unsure" in the exposure column means every row for
that name is unsure. Each disagreement was rechecked against more sources; the result, its grade and what stays open are under
Conflicts and unsure mappings. Nothing was settled by guessing.

**Source forms**, one source per line:

| Form | Meaning |
|---|---|
| `irix-657m-src (KIND, line N)` | the IRIX 6.5.7m source tree; KIND says what sort of file carries the name (file names are not kept) and N is the line that carries the name or the table row that pairs it with a product |
| `irix-6.5.5 (KIND, line N)` | the IRIX 6.5.5 source tree, same convention |
| `irix-media RELEASE:INSTALL-PATH@OFFSET` | a file from the IRIX 6.5 base discs or the 6.5.30 overlay discs, by its install path; OFFSET is the byte offset of the string, absent for a directory name; a text file such as a header is cited as `PATH:LINE` |
| `firmware RELEASE/FILE@OFFSET` | a firmware image shipped with IRIX 6.5.30 (PROMs, L1, L2, MMSC) and the byte offset of the string |
| `prom mirror (mirror.rqsall.com/prom) DIR/FILE@OFFSET` | a PROM image from the public SGI PROM mirror |
| `netbsd-src`, `openbsd-sgi`, `linux`, `linux-sn2`, `linux-mips` `PATH:LINE@REVISION` | public code at that revision |
| `usenet <MESSAGE-ID>` | a Usenet post, with author and date where known |
| `wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805` | the Higher Intellect IP-numbers page, captured revision 9805 |
| `REPO:PATH:LINE@REVISION` | a page of one of our reverse-engineering repositories (chips, sysco, kona, odsy, voyager, cobalt, gr2, gr4, newport, kudzu, stonewire) at the revision cloned for this list |
| `SGI NNN-NNNN-NNN` | a published SGI manual by document number |

## Counts

| Kind | Names |
|---|---:|
| codename | 104 |
| platform or architecture | 14 |
| product | 93 |
| board or designator | 114 |
| chip or ASIC | 87 |
| bus or interconnect | 14 |
| brick type | 44 |
| software or release | 8 |
| other nomenclature | 19 |
| **All names** | **497** |
| IP numbers (separate table on the list) | 58 |
| Searched and not accepted | 22 |

Names that appear in two accepted tables (Eclipse is both a system and a graphics board) are counted once.
By best exposure, over all names and IP numbers: PUBLIC 319, SHIPPED 131, RESTRICTED 49, UNCLASSIFIED 28; 13 brick-type names rest on the L1 brick-type tables. 107 names and 10 IP numbers have only unsure mappings.

## Systems, boards and IP numbers

Products, boards, IP numbers (the number after "IP" is the SGI CPU-board number), Altix and Origin 3000 brick types, and I/O boards.

118 names.

| Codename | What it names | IP or part | Sources | Exposure |
|---|---|---|---|---|
| IP1 | (?) Possibly IRIS 1000- and 2000-series (*) (Motorola 68k) Note: the Wiki marks IP1 as disputed | IP1 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC; mapping unsure |
| IP2 | IRIS 2300T, 2400T, 2500T and 3000-series (Motorola 68020) | IP2 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP4 | 4D/50 and 4D/70 board<br>12 MHz R2000 board (MIB table)<br>4D/50, 4D/70 (R3000) | IP4 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 168)<br>irix-657m-src (SNMP MIB text in the source's test directory, line 5936)<br>irix-657m-src (IRIX machine-type table, line 59) | PUBLIC (also RESTRICTED) |
| IP4.5 | 4D/80, 4D/85 (R3000) | IP4.5 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP5 | 4D/120GTX and 4D/xy0 board variant<br>4D/1x0 (R3000) | IP5 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 173)<br>irix-657m-src (IRIX machine-type table, line 60) | PUBLIC (also RESTRICTED) |
| IP6 | 4D/20 PROM banner "Version 4D1-3.1 Rev C, Jan 10 1989"<br>4D/20 and 4D/25 board<br>20 MHz R3000 Power Series board (MIB table)<br>4D/1x0 (R3000) | IP6 | prom mirror (mirror.rqsall.com/prom) IP6_4D20/ip6prom.BE.bin@179333<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 181)<br>irix-657m-src (SNMP MIB text in the source's test directory, line 5938)<br>irix-657m-src (IRIX machine-type table, line 61) | PUBLIC (also RESTRICTED) |
| IP6.5 | (?) Later model 4D/20, 4D/25 ? (R3000); software IP is IP6 | IP6.5 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC; mapping unsure |
| IP7 | 4D/xy0 board variant<br>4D/220, 240, 280 (R3000); software IP is IP5 | IP7 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 175)<br>irix-657m-src (IRIX machine-type table, line 62) | PUBLIC (also RESTRICTED) |
| IP9 | 4D/xy0 board variant (IP5/7/9 family)<br>4D/210 (R3000) | IP9 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 175) | PUBLIC (also RESTRICTED) |
| IP10 | 4D/25 (R3000); software IP is IP6 | IP10 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP12 | PROM banner "SGI Version 4.0.1 Rev C GR1/GR2/LG1" (4D/35)<br>4D/30 and 4D/35 Indigo R3000 board<br>R3000 processor board for Magnum and Indigo (MIB table)<br>4D/30, 4D/35, SGI Indigo R3000 (R3000) | IP12 | prom mirror (mirror.rqsall.com/prom) IP12_4D35/ip12prom.070-8086-002.bin@213484<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 186)<br>irix-657m-src (SNMP MIB text in the source's test directory, line 5942)<br>irix-657m-src (IRIX machine-type table, line 64) | PUBLIC (also RESTRICTED) |
| IP13 | 4D/3x0 (R3000); software IP is IP7 | IP13 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP15 | PROM set for 4D/420 with option images IP5, IP7, IP9 ("Version 4.0 IP5 OPT")<br>4D/4x0 (R3000); software IP is IP7 | IP15 | prom mirror (mirror.rqsall.com/prom) IP15_4D420/ip15prom.070-040x-008.bin@123180<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP17 | Crimson PROM banner "SGI Version 4.0.3 Rev IP17, Apr 30, 1992"<br>Crimson board<br>IRIS Crimson (4D/510, if you will) (R4000/R4400) | IP17 | prom mirror (mirror.rqsall.com/prom) IP17_Crimson/ip17prom.070-081x-005.bin@287364<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 204)<br>irix-657m-src (IRIX machine-type table, line 69) | PUBLIC (also RESTRICTED) |
| IP19 | Onyx R4K board (EVEREST)<br>R4000 and R4400 multiprocessor (MIB table)<br>SGI Challenge (other than S model), SGI Onyx (R4x00) | IP19 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 213)<br>irix-657m-src (IRIX product build definitions, line 2)<br>irix-657m-src (SNMP MIB text in the source's test directory, line 5945)<br>irix-657m-src (IRIX machine-type table, line 70) | PUBLIC (also RESTRICTED) |
| IP20 | Indigo PROM banner "SGI Version 4.0.5D Rev A IP20"<br>Indigo R4K board<br>50 MHz R4000 Indigo board (MIB table)<br>SGI Indigo R4x00 (R4x00) | IP20 | prom mirror (mirror.rqsall.com/prom) IP20_Indigo/ip20prom.070-8116-004.BE.bin@273588<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 124)<br>irix-657m-src (IRIX product build definitions, line 2)<br>irix-657m-src (SNMP MIB text in the source's test directory, line 5946)<br>irix-657m-src (IRIX machine-type table, line 65) | PUBLIC (also RESTRICTED) |
| IP21 | PowerOnyx R8K board<br>75 and 90 MHz R8000 processor (MIB table)<br>Power Challenge, Power Onyx (R8000) | IP21 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 221)<br>irix-657m-src (IRIX product build definitions, line 2)<br>irix-657m-src (SNMP MIB text in the source's test directory, line 5947)<br>irix-657m-src (IRIX machine-type table, line 71) | PUBLIC (also RESTRICTED) |
| IP22 | Indigo2 PROM banner "SGI Version 5.1 Rev B IP22"<br>Indigo2 and Indy board (Newport, Express, Impact)<br>with EISA bus (MIB table)<br>SGI Indigo2 R4x00 (R4x00) | IP22 | prom mirror (mirror.rqsall.com/prom) IP22_Indigo2/ip22prom.070-8127-002.bin@303632<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 131)<br>irix-657m-src (IRIX product build definitions, line 2)<br>irix-657m-src (SNMP MIB text in the source's test directory, line 5948)<br>irix-657m-src (IRIX machine-type table, line 66) | PUBLIC (also RESTRICTED) |
| IP23 | (?) system type named in two NVRAM headers ("Used only in IP23 systems") and an IO4 comment ("No mapram in IP23"); which board it is is not stated | IP23 | irix-657m-src (Everest NVRAM header, line 238)<br>irix-657m-src (SN NVRAM header, line 301)<br>irix-657m-src (Everest IO4 kernel code, line 219) | RESTRICTED; mapping unsure |
| IP24 | Indy PROM banner "SGI Version 5.3 Rev B10 R4X00/R5000 IP24"<br>Indy board (Newport)<br>SGI Indy R4x00, R5000 (R4x00, R5000); software IP is IP22 | IP24 | prom mirror (mirror.rqsall.com/prom) IP24_Indy/ip24prom.070-9101-011.bin@305892<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src (IRIX product build definitions, line 2)<br>irix-657m-src (IP22 board header, line 21) | PUBLIC (also RESTRICTED) |
| IP25 | (?) Onyx R10K board (SHIVA product)<br>190/195 MHz R10K (MIB table)<br>SGI Challenge R10000, Onyx R10000 (R10000) | IP25 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 214)<br>irix-657m-src (IRIX product build definitions, line 6)<br>irix-657m-src (SNMP MIB text in the source's test directory, line 5949)<br>irix-657m-src (IRIX machine-type table, line 72) | PUBLIC (also RESTRICTED); mapping unsure |
| IP26 | Power Indigo2 PROM banner "SGI Version 6.0.1 Rev A IP26"<br>PROM component identifiers "SGI-IP26" and "MIPS-R8000", adjacent<br>Power Indigo2 and POWER CHALLENGE M system base board with the R8000 (TFP) CPU module; IRIX calls the board Teton<br>Power Indigo2 R8K board (the Wiki writes the codename Teuton)<br>Diskless table: Power Indigo2 Extreme and XZ rows give CPUARCH R8000, CPUBOARD IP26<br>kernel product defs: "IP26 TFP based Indigo2 definitions" | IP26 | prom mirror (mirror.rqsall.com/prom) IP26_Indigo2/ip26prom.070-1361-003.bin@313927<br>prom mirror (mirror.rqsall.com/prom) IP26_Indigo2/ip26prom.070-1361-003.bin@341450<br>SGI 108-0130-001 POWER Indigo2 and POWER CHALLENGE M upgrade guide, ch.1 "IP26 System Base Board"<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 225)<br>irix-657m-src (IRIX product build definitions, line 2)<br>irix-media 6.5-base:usr/include/sys/IP26.h:19<br>irix-657m-src (IRIX machine-type table, line 67) | PUBLIC (also SHIPPED, RESTRICTED) |
| IP27 | SN0 Origin2000 and Onyx2 board (IP27 defs and boot tree)<br>190/195 MHz R10K (MIB table)<br>SGI Origin 2000, SGI Onyx2 (<200MHz) (R10000) | IP27 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-media 6.5-base:usr/cpu/sysgen/IP27boot/kdsp.a<br>irix-657m-src (IRIX product build definitions, line 2)<br>irix-657m-src (SNMP MIB text in the source's test directory, line 5951)<br>irix-657m-src (IRIX machine-type table, line 55) | PUBLIC (also SHIPPED, RESTRICTED) |
| IP28 | Indigo2 R10000 PROM banner "SGI Version 6.2 Rev A IP28"<br>Indigo2 R10K board (aka pacecar)<br>R10K Indigo2 (MIB table)<br>SGI Indigo2 R10000 (R10000) | IP28 | prom mirror (mirror.rqsall.com/prom) IP28_Indigo2/ip28prom.070-1477-001.bin@316260<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 145)<br>irix-657m-src (IP28 kernel notes, line 3)<br>irix-657m-src (SNMP MIB text in the source's test directory, line 5952)<br>irix-657m-src (IRIX machine-type table, line 68) | PUBLIC (also RESTRICTED) |
| IP29 | Origin200 system board<br>Origin200 system board (MIB table)<br>Origin 200 (R10000); software IP is IP27 | IP29 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src (system-support console help text, line 50)<br>irix-657m-src (SNMP MIB text in the source's test directory, line 5953)<br>irix-6.5.5 (SN0 hardware-initialisation header, line 108) | PUBLIC (also RESTRICTED) |
| IP30 | Octane PROM banner "SGI Version 6.5 Rev 4.9 IP30" and board string SGI-IP30<br>Octane board (SpeedRacer)<br>Octane (MIB table)<br>SGI Octane, Octane2 (R1x000) | IP30 | prom mirror (mirror.rqsall.com/prom) IP30_Octane/ip30prom.rev4.9.bin@108112<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 151)<br>irix-657m-src (kernel GIO driver, line 59)<br>irix-657m-src (SNMP MIB text in the source's test directory, line 5954)<br>irix-657m-src (IRIX machine-type table, line 57)<br>irix-6.5.5 (IOC3 Ethernet driver header, line 10) | PUBLIC (also RESTRICTED) |
| IP31 | (?) IP31 (PROM strings) Note: unsure (string only, no product note)<br>Origin 2000, Onyx 2 (>=250MHz) (R1x000); software IP is IP27 | IP31 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>firmware 6.5.30/io6prom.bin<br>irix-657m-src (IP27 PROM configuration header, line 269) | PUBLIC (also SHIPPED, RESTRICTED) |
| IP32 | O2 PROM board string SGI-IP32<br>O2 board (Moosehead)<br>O2 (MIB table)<br>SGI O2, O2+ (R5000, R1x000) | IP32 | prom mirror (mirror.rqsall.com/prom) IP32_O2/ip32prom.rev4.18.bin@338432<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 154)<br>irix-6.5.5 (MACE Ethernet driver header, line 2)<br>irix-657m-src (SNMP MIB text in the source's test directory, line 5955)<br>irix-657m-src (IRIX machine-type table, line 73) | PUBLIC (also RESTRICTED) |
| IP33 | SN1 (BEAST) product defs | IP33 | irix-657m-src (IRIX product build definitions, line 2)<br>irix-657m-src (CPU-type header, line 33) | RESTRICTED |
| IP34 | L1_BRICKTYPE_IP34, brick letter a<br>(?) product board name in IO7 and IP35 PROM strings Note: unsure (no product description)<br>SGI Fuel (R14000); software IP is IP35 | IP34 | linux-sn2:arch/ia64/include/asm/sn/l1.h:20@641358e48ce9<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>firmware 6.5.30/io7prom.bin@990704<br>firmware 6.5.30/ip35prom.img@463579 | PUBLIC (also SHIPPED) |
| IP35 | L1 prints "C (IP35)" for brick type C<br>(?) NetBSD machine type table: "SN1 (?)" for IP35 Note: the comment itself is a question mark<br>board name (SGI-IP35 banner; hinv prints IP35) Note: sure (board name); unsure (product)<br>IP35 boot tree in shipped sysgen<br>SGI Origin 3000, SGI Onyx 3000 (R12000 R14000)<br>C-brick node board FRU "IP35 4CPU TREX (P1)" and its PIMM FRU "IP35 PIMM R12KS 8MB 400MHZ" (the name TREX is the R12000 processor, see TREX)<br>PROM prints the label "SN1  R12KS" when the node's class is not Origin 300, Fuel or IP53 and its processor word matches an R12000S part (see SN1) | IP35 | firmware 6.5.30/l1.bin@398727<br>netbsd-src:sys/arch/sgimips/include/machtype.h:56@07004b2a9dac<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>firmware 6.5.30/io7prom.bin@990144<br>irix-media 6.5.30:usr/cpu/sysgen/IP35boot/acl.a<br>irix-657m-src (`hinv` command source, line 793)<br>irix-657m-src (IRIX machine-type table, line 55)<br>SGI 108-0263-004 Table 2-3 (printed pp.2-19, 2-20)<br>firmware 6.5.30/ip35prom.img@517512 | PUBLIC (also SHIPPED, RESTRICTED) |
| IP37 | (?) L1 prints "C (IP37)" for brick type 3 Note: product not stated by the firmware | IP37 | firmware 6.5.30/l1.bin@398736 | PUBLIC; mapping unsure |
| IP39 | (?) board name in the IO7 PROM board-name list and in the IP35 kernel and symmon lists beside IP45, IP34, IP53 and IP59<br>(?) the shipped topology script folds a hinv board named IP39 to the short name O300 (Origin 300), the same as IP45; no hinv capture held shows an IP39 board | IP39 | firmware 6.5.30/io7prom.bin@990672<br>irix-media 6.5.30:usr/cpu/sysgen/IP35boot/kernel.o@279288<br>irix-media 6.5.30:usr/sbin/topology:70 | SHIPPED; mapping unsure |
| IP41 | L1_BRICKTYPE_IP41, brick letter 5 (Altix 3000 C-brick)<br>L1 prints "C (IP41)" for brick type 5<br>Altix 3000 (Intel ia64)<br>SGI System Controller Software update guide 007-4576-007 (2004) names "SGI Altix 3000 C-bricks" (2 GB DIMM support); 007-4576-003 adds "full support for Altix 3000 systems" | IP41 | linux-sn2:arch/ia64/include/asm/sn/l1.h:17@641358e48ce9<br>firmware 6.5.30/l1.bin@398745<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>SGI 007-4576-007 (L1 Firmware, Added Features)<br>SGI 007-4576-003 (L1 Firmware, Added Features) | PUBLIC |
| IP45 | L1_BRICKTYPE_IP45, brick letter 4 (Origin 300)<br>L1 prints "C (IP45)" for brick type 4<br>SGI Origin 300, SGI Onyx 300 (R12000 R14000); software IP is IP35 | IP45 | linux-sn2:arch/ia64/include/asm/sn/l1.h:16@641358e48ce9<br>firmware 6.5.30/l1.bin@398754<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP53 | node board of the Origin 3900 Cx-brick and of the Chimera systems (Origin 350, Onyx 350, Onyx4, Tezro); software IP is IP35<br>class 0x2 in bits 15:12 of the node identification word (HS_IP53_BITS)<br>SGI Origin 3900, SGI Origin 350, SGI Onyx4, SGI Tezro (R14000 R16000)<br>SGI System Controller Software update guide 007-4576-006 (2004), L1 Firmware, leds: "IP53 nodes in SGI Origin 3900 and SGI Origin 350 bricks" | IP53 | irix-media 6.5.30:usr/include/sys/SN/SN1/IP35.h:140<br>irix-media 6.5.30:usr/include/sys/SN/SN1/bdrkhspecregs_next.h:42<br>SGI 007-4653-001 p.52 (Origin 3900), 007-4572-001 p.3 (Cx-brick), 007-4566-001 p.114 (Origin 350), 007-4564-001 p.26 (Tezro), 007-4632-001 p.54 (Onyx 350)<br>irix-media 6.5.30:usr/sbin/topology:70<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>SGI 007-4576-006 (L1 Firmware, Changed Commands) | PUBLIC (also SHIPPED) |
| IP57 | Altix 350, Altix 3700 Bx2, Prism (Itanium 2) | IP57 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP59 | same node-board family as IP53; L1 module strings "ChiServ IP59" and "ChiWS IP59", PROM product rows IP59_4CPU, IP59_2CPU, IP59_1CPU; software IP is IP35<br>SGI Origin 3900, SGI Origin 350, SGI Onyx4, SGI Tezro (R16000 1 GHz)<br>Note: whether IP59 reports the IP53 class value 0x2 is not settled; no manual names IP59 | IP59 | firmware 6.5.30/l1.bin@2363166<br>irix-media 6.5.30:usr/sbin/topology:70<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC (also SHIPPED) |
| IP63 | (?) L1 prints "C (IP63, 1932 Chassis)" (type \|) | IP63 | firmware 6.5.30/l1.bin@4206895 | PUBLIC; mapping unsure |
| IP67 | (?) L1 prints "C (IP67)" (type M) | IP67 | firmware 6.5.30/l1.bin@4206918 | PUBLIC; mapping unsure |
| IP69 | (?) L1 prints "C (IP69 HACK, 1932 Chassis)" (type $) | IP69 | firmware 6.5.30/l1.bin@9831681 | PUBLIC; mapping unsure |
| IP71 | (?) L1 prints "IP71" (type {); product not stated by the firmware | - | firmware 6.5.30/l1.bin@9802819 | PUBLIC; mapping unsure |
| IP73 | Altix 4700 (Itanium 2) | IP73 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP75 | Altix 4700 (Itanium 2) | IP75 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP81 | Altix 4700 (Itanium 2) | IP81 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP83 | Altix ICE 8200 (Intel Xeon 5200/5400) | IP83 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP85 | Altix ICE 8200 (Intel Xeon 5200/5400) | IP85 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP93 | Altix UV 100, Altix UV 1000 (Intel Xeon 7500/E7) | IP93 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP95 | Altix ICE 8200 (Intel Xeon 5500) | IP95 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP101 | Altix ICE 8400 (Intel Xeon 5500/5600) | IP101 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP103 | Altix ICE 8400 (Intel Xeon 5500/5600) | IP103 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP105 | Altix ICE 8400 (Intel Xeon 5500/5600) | IP105 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP106 | Altix ICE 8400 (AMD Opteron 6100) | IP106 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP110 | Altix ICE 8400 (AMD Opteron 6100) | IP110 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP112 | pre Prism XL prototype (AMD Opteron 6100) | IP112 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP113 | ICE X (Intel Xeon E5) | IP113 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP115 | ICE X (Intel Xeon E5) | IP115 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP119 | ICE X (Intel Xeon E5 + Intel Xeon Phi) | IP119 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| Abacus | (?) L1_BOARDTYPE_ABACUS 0x0700, board code "AB", the FPGA (RASC) blade Note: RASC reading comes from the chips PROM table, not from the header | - | linux-sn2:arch/ia64/include/asm/sn/l1.h:47@641358e48ce9 | PUBLIC; mapping unsure |
| Asterix | SGI-internal codename of the Fuel workstation (IP34 board, IP35-family node, node class 0x4000, IRIX runtime name SN11); Fuel is the retail name<br>IP35 subtype IP35_FUEL in the OpenBSD boot banner<br>PROM cache-test labels "Asterix R14K" and "ASTERIX R14K"; IP35 PROM board-class label for class 0x4000<br>L1 controller source name "Asterix.c" and sensor label "Asterix CPU" on a Fuel<br>kernel string "ASTERIX_PIMM0_scache_data" (one PIMM, one CPU)<br>OpenBSD developer: the codename was Asterix "until marketing settled on the name Fuel" | IP34 | irix-media 6.5.30:usr/include/sys/SN/SN1/IP35.h:126<br>irix-media 6.5.30:usr/include/sys/SN/SN1/bdrkhspecregs_next.h:41<br>openbsd-sgi:sys/arch/sgi/sgi/ip27_machdep.c:178@2df91d80c104<br>firmware 6.5.30/ip35prom.img@517496<br>firmware 6.5.30/l1.bin@1284957<br>usenet <40CF07D9.71CB2D6D@sgi.com> (Bill Henderson, SGI, comp.sys.sgi.hardware, 2004-06-15)<br>irix-media 6.5.30:usr/cpu/sysgen/IP35boot/kernel.o@893345<br>http://miod.online.fr/software/openbsd/stories/sgi1.html<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table) | PUBLIC (also SHIPPED) |
| Athena | (?) L1_BRICKTYPE_ATHENA, brick letter + (an FPGA-port brick with SA and Daytona) Note: no product named by the header<br>(?) L1 prints "Athena" (type +) | - | linux-sn2:arch/ia64/include/asm/sn/l1.h:35@641358e48ce9<br>firmware 6.5.30/l1.bin@4207108 | PUBLIC; mapping unsure |
| BEAST | IPXX product defs with ODSY graphics<br>SN1 product name (IP33) | IP33, IPXX | irix-657m-src (IRIX product build definitions, line 18)<br>irix-657m-src (IRIX product build definitions, line 4) | RESTRICTED |
| Blackjack | Indigo R4000 | IP20 | netbsd-src:sys/arch/sgimips/README.IPn@07004b2a9dac<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Borg | Visual Workstation 540 Note: Product per wiki only; an earlier audit found the 320/540 ambiguity | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Carlsbad | Altix ICE 8200 | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Carlsbad 2 | Altix ICE 8400 | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Carlsbad 3 | ICE X | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Chimera | SGI-internal name of the family of Origin 350, Onyx 350, Onyx4 and Tezro systems (IRIX runtime name SN12); they share the IP53 or IP59 node board with the Origin 3900 Cx-brick but are separate products<br>L1 types: 7 "Chimera Server", 8 "Chimera Blade", 9 "Chimera WS", Q "Rackmount WS", 0 "CGN Voyager"; the Linux header names the graphics type CHI_CG<br>IP35 subtype IP35_O350 (Origin 350) in the OpenBSD boot banner<br>launch press: "SGI launched the Chimera workstation project under the name Tezro"<br>the Wiki lists Chimera for IP53 and IP59 including the Origin 3900, which IRIX's topology script does not (overbroad)<br>SGI System Controller Software update guides use the name for the Origin 350 and Tezro hardware: 007-4576-005 ("Chimera workstation", "Chimera desktop workstation" and, in the same release, "Origin 350 server and Tezro Workstation"), 007-4576-009 ("chimera 2U", "Chimera server", "Origin 350 expansion and server bricks"), 007-4576-006 ("Chimera and Voyager" power-supply fans)<br>L1 brick types by product, see the L1 brick types table | IP35, IP53, IP59 | irix-media 6.5.30:usr/include/sys/SN/SN1/IP35.h:193<br>irix-media 6.5.30:usr/sbin/topology:86<br>firmware 6.5.30/l1.bin@398775<br>linux-sn2:arch/ia64/include/asm/sn/l1.h:29@641358e48ce9<br>openbsd-sgi:sys/arch/sgi/sgi/ip27_machdep.c:175@2df91d80c104<br>http://www.sgistuff.net/hardware/other/ (code-name table: Tezro, Origin 350, Onyx 350)<br>fxguide, 2003-07-14, Tezro launch overview<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table)<br>SGI 007-4576-005, 007-4576-006, 007-4576-009 (L1 Firmware, Bugs Addressed) | PUBLIC (also SHIPPED) |
| CloudBurst | SGI 1400 | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Colgate | (?) Altix ICE 8400 nodeboard (pre Prism XL prototype) | IP112 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC; mapping unsure |
| Crosstown | XIO-over-cable conversion boards Crosstown, KTOWN, Ktown2, Xtown2 Note: the K in KTOWN is unknown | IP27, IP29, IP35 | chips:COVERAGE.md:127@b807987 | UNCLASSIFIED |
| Dakota | Altix ICE X blade | IP113 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| Daytona | (?) L1_BRICKTYPE_DAYTONA, brick letter z Note: no product named by the header<br>(?) L1_BOARDTYPE_DAYTONA 0x0800, board code "AD", the FPGA blade the TIOCX driver names<br>(?) L1 prints "Daytona (1932 Chassis)" (type Z) | - | linux-sn2:arch/ia64/include/asm/sn/l1.h:36@641358e48ce9<br>linux-sn2:arch/ia64/include/asm/sn/l1.h:48@641358e48ce9<br>firmware 6.5.30/l1.bin@4207071 | PUBLIC; mapping unsure |
| Diehard | Power Series single tower | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Diehard 2 | IRIS Crimson single tower | IP17 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Dorado | (?) L1 prints "Dorado" (type L); the identity record is WSINT2_TIOAGP<br>(?) a forum post calls the Prism deskside workstation "Dorado"; the two uses conflict | - | firmware 6.5.30/l1.bin@398868<br>nekonomicon.irixnet.org forum thread 5693, page 4 (post of 2005-04-28) | PUBLIC; mapping unsure |
| Eclipse | Personal IRIS 4D/2x<br>Personal IRIS 4D/2x (IP6 and IP10 boards)<br>IP6 ethernet driver name ec, usenet post says Eclipse driver Note: post quotes the driver source comment | IP6, IP10 | netbsd-src:sys/arch/sgimips/README.IPn@07004b2a9dac<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>usenet <61rg6p$6tc$1@canopus.cc.umanitoba.ca> (Walter Roberson, 1997-10-12) | PUBLIC |
| Eveready | Everest deskside chassis: CHALLENGE L server and Onyx (L) deskside; small status panel with a two-line display, one blower; takes IP19 boards, and the IP21 and IP25 upgrades fit its backplane<br>a chassis name, not a board name: the Wiki IP table attaches it to IP19 | IP19, IP21, IP25 | SGI 108-7039-020 Table 1-1 "CHALLENGE/Onyx Multiname Terms"<br>SGI 108-7047-040 ch.2 ("Onyx (Eveready)")<br>SGI 108-0109-004 ch.2 ("Challenge L (Eveready)")<br>SGI 108-0122-003 ch.1 (IP21 connects to the existing CHALLENGE and Onyx backplanes)<br>irix-657m-src (Everest system-controller firmware source (hardware header), line 103)<br>irix-657m-src (system-controller daemon source, line 62)<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC (also RESTRICTED) |
| Everest | Challenge and Onyx, Power Challenge and Power Onyx platform family Note: Family name, not one product<br>multi-processor platform (IP19 R4K, IP21 R8K, IP25 R10K)<br>EVEREST sysctlr stand tree | IP19, IP21, IP25 | netbsd-src:sys/arch/sgimips/README.IPn@07004b2a9dac<br>irix-657m-src (IRIX product build definitions, line 4)<br>irix-657m-src (Everest kernel code)<br>irix-657m-src (Everest system-controller firmware source) | PUBLIC (also RESTRICTED) |
| Fullhouse | Indigo2 and Challenge M (IP22)<br>IP22 Fullhouse-specific memory controller settings<br>GIO graphics slot entry for the IP22 Fullhouse subtype<br>Indigo2 Fullhouse I/O backplane | IP22 | netbsd-src:sys/arch/sgimips/README.IPn@07004b2a9dac<br>linux:arch/mips/sgi-ip22/ip22-mc.c:153@db2ddb871435<br>netbsd-src:sys/arch/sgimips/gio/gio.c:113@07004b2a9dac<br>usenet <9qp18l$pl00h$1@ID-58178.news.dfncis.de> (2001-10-19)<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table) | PUBLIC |
| Gemini | L1 brick type B, printed "Gemini": the node with a TIO AGP riser, one IP57 node, two TIO ASICs, ImageSync and twelve DIMMs; served by the ARM Linux L1 packages only<br>(?) inferred to be the Silicon Graphics Prism node (AGP slots, twelve DIMMs and ImageSync match the Prism deskside); the name Prism appears in no firmware string<br>Altix ICE X twin blade (IP-115), two Xeon E5 nodes; The Register, 2011-11-14: "called Gemini internally and the IP-115 in the SGI product catalog"<br>the two are unrelated hardware that reuse one word; the L1 brick predates ICE X by about seven years | IP57, IP115 | firmware 6.5.30/l1.bin@398861<br>sysco:software/firmware/l1/arm-brick-identity-1.62.1.md:21@a716f7f<br>sysco:software/firmware/l1/sn2-l1-1.62.1-packages.md:36@a716f7f<br>SGI 007-4772-001 pp.19-21 (Prism deskside)<br>https://www.theregister.com/on-prem/2011/11/14/sgi-to-put-intels-xeon-e5s-in-ice-x-systems/483528<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC (also SHIPPED) |
| GODZILLA | IP30 architecture diagnostic tree (ARCHDIR)<br>(?) scache setting in the IP30 sable key file Note: unsure (setting name only) | IP30 | irix-657m-src (standalone diagnostic build rules, line 136)<br>irix-657m-src (standalone diagnostic source (IP30 diagnostics notes))<br>irix-657m-src (IP30 PROM source (simulator R4000 configuration), line 7) | RESTRICTED |
| Guinness | Indy and Challenge S (IP24)<br>Indy (Guinness) label in the IOC driver<br>Indy and Challenge S | IP24 | netbsd-src:sys/arch/sgimips/README.IPn@07004b2a9dac<br>netbsd-src:sys/arch/sgimips/ioc/ioc.c:126@07004b2a9dac<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table) | PUBLIC |
| Harold | KLCONFIG name for the PCI shoebox I/O board ("PCI SHOE BOX")<br>IP27 PROM message "corresponds to a HAROLD(PCI SHOEBOX) board" | IP27 | linux:arch/mips/include/asm/sn/klconfig.h:363@db2ddb871435<br>firmware 6.5-base/ip27prom.img@834562 | PUBLIC (also SHIPPED) |
| Hollywood | HPC-1 SCSI and control register comments name Hollywood HPC-1 #1 and #2<br>Indigo R3000 (IP12)<br>Indigo R3000; posts say Hollywood was the Indigo | IP12, IP20 | netbsd-src:sys/arch/sgimips/README.IPn@07004b2a9dac<br>usenet <643ie6$dj3o@gazette.engr.sgi.com> (Steve Alexander, 1997-11-09)<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table)<br>irix-657m-src (`sys/hpc1.h`, line 19) | PUBLIC (also RESTRICTED) |
| Hollywood Light | (?) ethernet driver comment: "HPLC (Hollywood light) uses cabletron's addresses"; Hollywood is the Indigo board family, but this comment names no board or IP number Note: single comment, seen in both the 6.5.5 and 6.5.7 trees; the earlier IP20 attribution was not in the source | - | irix-657m-src (EC2 Ethernet driver, line 132)<br>irix-6.5.5 (EC2 Ethernet driver, line 132) | RESTRICTED; mapping unsure |
| Hugh | Visual Workstation 320 | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Jedi | (?) never-produced next generation of the 1600SW flat panel: one Wiki line; no SGI source, shipped file or firmware string names it<br>two unrelated uses of the word: JEDI, the SGI and Lucas Digital/ILM alliance since 1994 (a program, not hardware), and the Cray J90, code-named Jedi during development<br>the 1600SW and its O2 adapter carry the codename 7of9 in IRIX source | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table)<br>SGI SIGGRAPH 2000 press release ("Joint Environment for Digital Imaging (JEDI) alliance ... since its inception in 1994")<br>https://en.wikipedia.org/wiki/Cray_J90 | PUBLIC; mapping unsure |
| Juniper | IRIS 3000 series | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Kcar | midplane of the Onyx2 rack module: the IRIX controller source separates it (MP_KCAR) from the Lego and Kego chassis<br>the board an Origin 3000 or Onyx 3000 L1 identifies a G-brick by (board record KCARL1, source unit Kcar.c); SGI's Scan Tools guide runs "scan_kcar_l1" on a G brick with its GE0, GE1 and KTOWN2 boards ("SN1 KCAR_L1") | IP27, IP35 | irix-657m-src (ELSC system-controller header, line 120)<br>firmware 6.5.30/l1.bin@352249<br>firmware 6.5.30/l1.bin@360396<br>SGI 108-0263-004 section 4.4 (printed p.4-14) | SHIPPED (also RESTRICTED) |
| Kego | the Onyx2 Deskside Workstation (model CMN A015): SN0 chassis with two node slots, one Crossbow, one graphics slot, Base IO and a null router; midplane 030-1066-002 "PCA MIDPLANE KEGO" (assembly 013-1839-001); sibling of Lego<br>IRIX node class 0x50 "Kego node"; the shipped IP27 PROM, kernel and symmon carry "Kego"<br>(?) derivation "Kona plus Lego": the Wiki only<br>Wikipedia says Onyx2 as a whole was codenamed Kego; the SGI sources tie the name to the deskside chassis only | IP27, 030-1066-002 | irix-657m-src (SN0 slot-number header, line 38)<br>irix-657m-src (SN0 kernel slot code, line 88)<br>irix-657m-src (PROM's configuration-library source (Hub assembly routines), line 35)<br>irix-media 6.5.30:usr/cpu/sysgen/IP27boot/kernel.o@307952<br>irix-media 6.5.30:usr/share/Insight/library/SGI_bookshelves/SGI_Admin/books/Onyx2_Desk_OG/sgi_html/ch01.html<br>SGI HMM-408-B Illustrated Parts Catalog p.26 (013-1839-001 "Assy, Midplane Kego")<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC (also SHIPPED, RESTRICTED) |
| Ktown | Onyx2 rack graphics-module board ending a pipe's Crosstown cable (board record KTOWN, part 030-1067-001)<br>Rackmount board joining graphics pipelines to the host<br>(?) KTown and KTown2 differ in connector and XBridge; XTown1 link Note: Origin 3000 era interconnect; not confirmed against a board document | IP27 | SGI 007-3457-005 Onyx2 rack guide pp.22,31 and 007-3439-002 Theory of Operations p.73<br>http://www.sgistuff.net/hardware/graphics/infinitereality.html<br>usenet <3E392983.7060905@brussels.sgi.com> (Alexis Cousein, 2003-01-30) | PUBLIC |
| Ktown2 | G-brick InfiniteReality host interface board | IP35 | SGI 007-4264-002 Onyx 3000 graphics guide | PUBLIC |
| Lego | SGI-internal name for the Origin 2000 system family (SN0: Hub node boards, CrayLink, Crossbow and XIO); the Onyx2 shares the hardware (deskside midplane Kego, rack midplane KCAR)<br>also a platform prefix on hardware built for it: "Lego Multi-Module System Controller", "Lego Entry Level System Controller", "Lego HIPPI-Serial card", "Lego PCI FDDI", "LEGO XTOWN" (board 030-1280-001); no chip or board is named Lego itself<br>contrasted with Speedo (Origin 200) and Speedracer (Octane) in IRIX code<br>(?) IP31 (250 MHz and faster node board) under Lego: the Wiki IP table only<br>the Origin and Onyx2 programmer's reference and deskside owner's guide carry "Lego" in their book source names | IP27, IP31, 030-1280-001 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table)<br>http://www.sgistuff.net/hardware/other/ (code-name table: "Lego Onyx 2 / Origin 2000")<br>irix-657m-src (MMSC flash-update command source, line 6)<br>irix-657m-src (FFSC build notes, line 17)<br>irix-657m-src (ELSC system-controller header, line 4)<br>irix-657m-src (kernel guaranteed-rate I/O code, line 2463)<br>irix-657m-src (BSD networking debug code, line 2052)<br>irix-6.5.5 (HIPPI firmware header, line 21)<br>SGI HMM-408-B Illustrated Parts Catalog p.33 (030-1280-001 "O2K Crosstown B (Xtown) Adapter")<br>SGI 108-0177-001 p.16 (030-1280-001, Origin2000 and Onyx2 VME XIO board)<br>SGI 007-3453-002 and 007-4187-001 (PDF title "Lego.front") | PUBLIC (also RESTRICTED) |
| Lightning | SGI 1200 | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Magnum | Personal IRIS 4D/3x (IP12)<br>Hollywood/Magnum ethernet driver eh Note: Driver-name aside in a post | IP12 | netbsd-src:sys/arch/sgimips/README.IPn@07004b2a9dac<br>usenet <61rg6p$6tc$1@canopus.cc.umanitoba.ca> (Walter Roberson, 1997-10-12)<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table) | PUBLIC |
| MedinaQ | Altix ICE X twin blade | IP119 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| Mojo | Prism XL | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Moosehead | SGI-internal project and chassis name for the whole O2 (IP32): CRIME, MACE, VICE and GBE and the A/V section are parts of it; the graphics name is CRM and the CPU board name IP32<br>also the prefix on its parts: Moosehead MACE, PCI bridge, PS/2 controller, video ports, A/V board, on-board CRIME graphics; none of these is a separate Moosehead board<br>kernel directory MOOSEHEAD for the IP32 kernel; "cg1: Moosehead graphics (CRIME) driver" in the shipped kernel descriptors<br>beer-brand style codename: an SGI engineer's post lists "beers, such as moosehead, or children's toys, such as lego" | IP32 | SGI Hardware Developer Handbook 2.0 (1997-05-30), PDF p.317 (glossary) and p.24 (Table 1-1 "Chassis Names")<br>SGI O2 MACE specification p.7 ("The Moosehead system I/O asic")<br>SGI O2 CRIME specification p.14 and SGI O2 GBE specification p.1<br>irix-media 6.5.30:usr/share/Insight/library/SGI_bookshelves/SGI_EndUser/books/O2_OG/sgi_html/go01.html:78<br>irix-media 6.5-base:var/sysgen/master.d/crime:2<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table)<br>openbsd-sgi:share/man/man4/man4.sgi/intro.4:107@2df91d80c104<br>openbsd-sgi:sys/arch/sgi/dev/mkbc.c:58@2df91d80c104<br>irix-657m-src (IRIX machine-type table, line 132)<br>irix-657m-src (CPU-type header, line 32)<br>irix-657m-src (`sys/invent.h`, line 485)<br>irix-657m-src (IP32 kernel code)<br>irix-6.5.5 (MACE Ethernet driver header, line 2)<br>usenet <8gbvta$fos$1@murrow.corp.sgi.com> (Dale Eckart, SGI, comp.sys.sgi.admin, 2000-05-22)<br>usenet <325A6F6E.41C6@boston.sgi.com> (Omar Stradella, SGI, comp.sys.sgi.apps, 1996-10-08) | PUBLIC (also SHIPPED, RESTRICTED) |
| Opus | (?) L1_BRICKTYPE_OPUS, brick letter o Note: no product named by the header; see Opus TIO<br>(?) L1 prints "Opus" (type O); "Opus TIO" (F) and "Opus IP65" (H) are variants<br>(?) inferred to be the Altix 350 compute module: the 2U board record IPF_2UINT selects type O in the ColdFire packages, and SGI update guide 007-4576-007 lists the bug "OPus war handling by the L1" in the release that removes "all SHUB L1 WAR handling for the SGI Altix 350 bricks"; no text says Opus and Altix 350 in one statement | IP65 | linux-sn2:arch/ia64/include/asm/sn/l1.h:23@641358e48ce9<br>firmware 6.5.30/l1.bin@398856<br>SGI 007-4576-007 (L1 Firmware, Other Changes and Bugs Addressed 906898)<br>sysco:software/firmware/l1/sn2-brick-packages.md@a716f7f | PUBLIC; mapping unsure |
| Pacecar | Power Indigo2 R10000 (IP28)<br>Indigo2 R10000<br>IP28 (aka pacecar) PROM and kernel name<br>IP28 floor test IDE document | IP28 | netbsd-src:sys/arch/sgimips/include/machtype.h:53@07004b2a9dac<br>netbsd-src:sys/arch/sgimips/README.IPn@07004b2a9dac<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table)<br>irix-657m-src (IP28 kernel notes, line 3)<br>irix-657m-src (IP28 kernel board code, line 874)<br>irix-657m-src (standalone diagnostic source (IP28 manufacturing notes)) | PUBLIC (also RESTRICTED) |
| Predator | POWER Series rackmount chassis ("POWER Center"), the MP-bus generation that the Everest rack replaced; holds IP5, IP7, IP9 and IP15 boards; not an Everest chassis and not IP21<br>a chassis name; the Wiki IP table attaches it to IP21<br>(?) the same wiki table also files it with the POWERpath-2 (Everest) boards; unsure, against the SGI manuals above | IP5, IP7, IP9, IP15 | SGI 108-7039-020 ch.4 (Ebus replaces the MP bus in "the Single Tower and POWER Center (Predator)")<br>SGI 108-7040-040 ch.1 ("replacements for the POWER Center (Predator) system")<br>SGI 108-7047-040 ch.3 ("POWER Series (Predator)")<br>irix-657m-src (kernel tools port list, line 2369)<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC (also RESTRICTED) |
| SHIVA | IP25 64-bit kernel product (SHIVA) | IP25 | irix-657m-src (IRIX product build definitions, line 6)<br>irix-657m-src (IRIX product build definitions) (file name only) | RESTRICTED |
| Shoebox | PCI shoebox: the Origin 2000 XIO-to-PCI carrier (KLCONFIG calls it Harold) Note: see Harold<br>IP27 PROM message "corresponds to a HAROLD(PCI SHOEBOX) board"<br>SN0 PCI "Shoebox": the Origin 2000 PCI carrier, three slots 0 to 2<br>hinv recognises a PCI shoebox | IP27 | linux:arch/mips/include/asm/sn/klconfig.h:363@db2ddb871435<br>firmware 6.5-base/ip27prom.img@834562<br>irix-657m-src (kernel PCI expansion driver, line 14)<br>irix-657m-src (`hinv` command source, line 347) | PUBLIC (also SHIPPED, RESTRICTED) |
| Shoehorn | PCI Shoehorn, part prefix 030-1275 (XIO to PCI, one slot)<br>IO6 PROM and IO7 PROM carry the name Shoehorn Note: in the type-name table of the IO7 PROM | IP27, IP29, IP35 | firmware 6.5.30/io7prom.bin@1002784<br>irix-657m-src (SN0 hardware-initialisation header, line 105) | SHIPPED (also RESTRICTED) |
| Speedo | Origin 200 (180 to 270 MHz), IP29 Note: the table cites the Wiki<br>Origin 200 (IP29)<br>Origin 200 (180 MHz), IP29<br>Speedo motherboard variant (IOC3 wiring) Note: the comment says the motherboard IOC3 drives the HUB LED pin, so this is the HUB-based Origin 200 board (IP29), not IP30<br>IOC3 on the speedo motherboard (nic driver note, 6.5.5) Note: the comment says the motherboard IOC3 drives the HUB LED pin, so this is the HUB-based Origin 200 board (IP29), not IP30 | IP29 | origami:docs/component-taxonomy.md:97<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table)<br>irix-6.5.5 (EF Ethernet driver, line 897)<br>irix-6.5.5 (kernel NIC-reader driver, line 1262) | PUBLIC (also RESTRICTED) |
| Speedo2 | IP35 subtype IP35_O300 (Origin 300) in the OpenBSD boot banner<br>IP35 PROM board-class label "Speedo2 R14K" for class 0x8000<br>Origin 300 (IP45) | IP45 | openbsd-sgi:sys/arch/sgi/sgi/ip27_machdep.c:181@2df91d80c104<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table)<br>firmware 6.5.30/ip35prom.img@517480 | PUBLIC (also SHIPPED) |
| Speedracer | Octane (IP30)<br>Octane and Octane2 (IP30)<br>IP30 (SpeedRacer) board name<br>Pro video board<br>IP30 header (6.5.5 tree header comment)<br>Speedracer Pro Video MAKEDEV entry (6.5.5) | IP30 | netbsd-src:sys/arch/sgimips/README.IPn@07004b2a9dac<br>openbsd-sgi:share/man/man4/man4.sgi/intro.4:105@2df91d80c104<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table)<br>irix-657m-src (kernel GIO driver, line 59)<br>irix-657m-src (`sys/invent.h`, line 502)<br>irix-6.5.5 (`sys/RACER/IP30.h`, line 18)<br>irix-6.5.5 (MAKEDEV script, line 671) | PUBLIC (also RESTRICTED) |
| Terminator | Everest rackmount chassis: CHALLENGE XL server and Onyx (XL) rack; large status panel, two blowers plus an aux blower; takes IP19 boards, and the IP21 and IP25 upgrades fit its backplane<br>a chassis name, not a board name: the Wiki IP table attaches it to IP25 and IP19, which the manuals do not support | IP19, IP21, IP25 | SGI 108-7039-020 Table 1-1 "CHALLENGE/Onyx Multiname Terms"<br>SGI 108-7047-040 ch.3 ("Onyx (Terminator)")<br>SGI 108-0109-004 ch.2 ("XL (Terminator)")<br>irix-657m-src (Everest system-controller firmware source (hardware header), line 103)<br>irix-657m-src (Everest system-controller firmware source (interrupt code), line 288)<br>irix-657m-src (system-controller daemon source, line 64)<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC (also RESTRICTED) |
| Terminator 2 | T2: the CHALLENGEvault (Vault XL) disk rack that serves both Everest chassis (Eveready and Terminator) | - | SGI 108-7039-020 Table 1-1 "CHALLENGE/Onyx Multiname Terms" | PUBLIC |
| Teton | SGI spelling of the IP26 CPU module name: the R8000 (TFP) processor card for the Indigo2 chassis, with its own cache-controller ASICs ("the Teton ASICs"); used in the Power Indigo2 and the POWER CHALLENGE M<br>SGI engineer: "most people (here) call the IP26 the teton, or IP26"; "Teton was the r8k Indigo2, and pacecar was the r10k Indigo2"<br>shipped IP26 header registers TETON_BEV and TETON_GERROR; strings "Teton detected GCache parity error!" (ide) and "%s not implemented for teton" (symmon)<br>IRIX product defs, kernel config name, PROM Makefile and ide directory for IP26 use Teton; the shipped IP26 PROM images carry no codename at all<br>NetBSD machine-type table: ("Teton") | IP26 | irix-media 6.5-base:usr/include/sys/IP26.h:277<br>irix-media 6.5-base:usr/stand/ide.CPUBOARD-IP26@741306<br>irix-media 6.5-base:stand/symmon.CPUBOARD-IP26-MODE-64bit@201872<br>usenet <4ssgku$h9i@gazette.engr.sgi.com> (Dave Olson, SGI, comp.sys.sgi.misc, 1996-07-21)<br>usenet <olson.944551456@redtail.bengaltech.com> (Dave Olson, comp.sys.sgi.misc, 1999-12-07)<br>irix-657m-src (kernel build rules, line 47)<br>irix-657m-src (IRIX product build definitions, line 2)<br>irix-657m-src (IP26 PROM source (build rules), line 3)<br>irix-657m-src (IP26 PROM source (TCC design note), line 5)<br>irix-657m-src (IP26 kernel board code, line 541)<br>irix-6.5.5 (kernel address-space system-call code, line 139)<br>netbsd-src:sys/arch/sgimips/include/machtype.h:51@07004b2a9dac | PUBLIC (also SHIPPED, RESTRICTED) |
| Twibble | (?) string in the Visual Workstation 320/540 PROM and NT HAL data, role unexplained; no other source Note: an unexplained node string next to the bare strings Borg and Hugh; Borg and Hugh are the Wiki codenames for the Visual Workstation 540 and 320 | - | chips:software/firmware/visws/firmware.md:49@b807987 | SHIPPED; mapping unsure |
| Twin Tower | Professional Iris and PowerSeries twin tower | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Twister | L1 brick type 6, printed "C (Twister)", source unit Twister.c: the Origin 3900 Cx-brick personality with four IP53 or IP59 nodes and a router<br>(?) that Twister is the Cx-brick and the Origin 3900 is inferred: no source says so in words and no Cx-brick L1 reply or hinv is held<br>IP35 PROM board-class label "Twister" for node class 0x2000, the IP53 class (established by the shipped header); a class label, printed on any IP53 board<br>IP35.h: the IP53 node board "is used in chimera and twister systems"<br>Linux L1_BRICKTYPE_TWISTER, letter 6, commented "IP53 & ROUTER"<br>the topology script reports an IP53 or IP59 node with no extra board as an Origin 3900<br>SGI System Controller Software update guides call Twister a multi-node brick with IP53 nodes: 007-4576-003 (2003): "Improved Twister support, including partitioning and 700-MHz IP53 support", node enable and disable fixed for "the Twister node", partition IDs lost on "Twister bricks" and on I/O bricks connected to them (bugs 875158, 876495); 007-4576-012 bug 932366 "L1 Twister IP53 Node" temperatures. 007-4576-006 puts IP53 nodes in "Origin 3900 and Origin 350 bricks". Inferred, strong: only the Origin 3900 has a multi-node IP53 brick; no SGI text says "Twister is the Origin 3900" in one line, and none says Twister is the Cx-brick | IP53 | firmware 6.5.30/l1.bin@398763<br>firmware 6.5.30/l1.bin@2347646<br>firmware 6.5.30/ip35prom.img@517472<br>irix-media 6.5.30:usr/include/sys/SN/SN1/bdrkhspecregs_next.h:42<br>irix-media 6.5.30:usr/include/sys/SN/SN1/IP35.h:140<br>linux-sn2:arch/ia64/include/asm/sn/l1.h:18@641358e48ce9<br>irix-media 6.5.30:usr/sbin/topology:86<br>SGI 007-4653-001 p.52<br>SGI 007-4576-003 (L1 Firmware: Added Features, Bugs Addressed)<br>SGI 007-4576-006 (L1 Firmware, Changed Commands)<br>SGI 007-4576-012 (L1 Firmware, Bugs Addressed) | PUBLIC (also SHIPPED) |
| Vortix | L1 brick type @, printed "C (Vortix)": the only family with four IP57 nodes, two NL4 router ASICs and eight processors; firmware names VORTIX_L1 and VORTIX_PWR, bitstream l1io_vortix.rbf<br>(?) inferred (strong) to be the Altix 3700 Bx2 CR-brick: SGI's System Controller Software 1.9 notes add "Vortix brick support" in the release whose "fru *" line fully supports "Altix 3700 Bx2 and NUMAlink 4 router bricks"; no document says Vortix and Bx2 in one statement | IP57 | firmware 6.5.30/l1.bin@398931<br>SGI 007-4576-010 (System Controller Software 1.9 update guide, L1 bugs 918654, 921675, 922850)<br>SGI 007-4576-009 (1.8 guide: initial support for the Altix 3000 Bx2 brick and the NUMAlink 4 router brick)<br>SGI 007-4576-011 (1.10 guide: bug 920785, DIMM slot 0 on Vortix)<br>sysco:software/firmware/l1/arm-brick-identity-1.62.1.md@a716f7f | PUBLIC (also SHIPPED) |
| Vulcan | Visual Workstation 230 | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Tollhouse | Altix 4000 series, Altix 450 and 4700; the name appears in an SGI System Controller fan entry | - | SGI 007-4576-024 p.17 (text: "Tollhouse fans are sometimes erroneously reported as 0 rpm")<br>wiki.preterhuman.net/SGI_Altix (code name text) | PUBLIC |
| Ultraviolet | development name of the Altix UV architecture | - | en.wikipedia.org/wiki/SGI_Altix: "Codenamed Ultraviolet during development" | PUBLIC |

## Graphics

Graphics families, board names printed by `gfxinfo` and `hinv`, and shipped graphics directories. "GR" and similar are board names; family names (Express, Newport) are the codenames.

26 names.

| Codename | What it names | IP or part | Sources | Exposure |
|---|---|---|---|---|
| Bali | unreleased graphics architecture hosted on SN0 (Origin 2000 and Onyx2): GFXBOARD=BALI product defs, its own GL command-interface headers (dated 1996-12 to 1997-12) and kernel headers; no driver, inventory id or shipped library<br>the "(aka ?)" in the product defs is an unfilled template slot; Kona is "aka HILO" in its sibling files, Bali has no alias in any source<br>(?) next generation after InfiniteReality, cancelled near tape-out: one anonymous 2024 public comment; plausible against the header dates, not shown by a document | IP27, IP30 | irix-657m-src (IRIX product build definitions, line 4)<br>irix-657m-src (IP30 PROM source (release census), line 270)<br>irix-657m-src (IP30 PROM source (release census), line 1012)<br>https://news.ycombinator.com/item?id=39946277 (comments 39947665 and 39950299) | PUBLIC (also RESTRICTED) |
| BUZZ | (?) VPro and Odyssey graphics, part name in the chips repo Note: Chips page lists it in parentheses only | - | chips:COVERAGE.md:190@b807987 | UNCLASSIFIED; mapping unsure |
| Clover1 | (?) gfx code name for the 4D/50, 4D/60, 4D/70 graphics (B, G) Note: single post that calls itself a first draft<br>SGI engineer on comp.sys.sgi: 4D/[567]0[G] machines are "internally known as Clover 1"<br>4D/50G and 4D/70G graphics<br>graphics device class name (Clover1 graphics) | IP4 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>usenet <1658@odin.SGI.COM> (Mark Callow, SGI, 1989-11-28)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 168)<br>irix-657m-src (`sys/invent.h`, line 306) | PUBLIC (also RESTRICTED) |
| Clover2 | (?) gfx code name for the GT and GTX graphics (4D/70 to 4D/4x0, Crimson) Note: single post that calls itself a first draft<br>4D/50GT, 4D/70GT, GTX graphics (subgroups IP4GT, IP5GT, IP7GT, IP17) | IP4, IP5, IP7, IP9, IP17 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 169) | PUBLIC (also RESTRICTED) |
| Cobalt | Visual Workstation 320 and 540 graphics subsystem | - | chips:devices/README.md:26@b807987 | UNCLASSIFIED |
| Da Vinci | (?) gfx code name for the 24-bit, no-Z option on 4D/20 and 4D/25 Note: single post that calls itself a first draft | IP6 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| Eclipse | (?) gfx code name for the VGR2 / GR1 option (B, G, TG) on 4D/20, 4D/25, 4D/30, 4D/35 Note: single post that calls itself a first draft; the same word names the Personal IRIS 4D/2x system, see the systems table<br>GR1 (Eclipse) graphics board | IP6, IP12 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-657m-src (`sys/invent.h`, line 303) | PUBLIC (also RESTRICTED) |
| Express | (?) gfx code name for the GR2 family (XS, XS24, XSM, XZ, Elan) on 4D/3x, Indigo, Indigo2, Indy, Crimson Note: single post that calls itself a first draft<br>(?) GR2, GR3 and GR4 Express graphics (Indigo, Indigo2, Indy); VME VGR2 variant Note: Family name; sgistuff does not call it a codename<br>GR2 graphics board family<br>graphics option in the machine-to-graphics table (IP12 to IP28 rows)<br>kernel product for EVEREST R8K with EXPRESS (4D2000E defs)<br>video option class member (kaleidoscope video) | IP12, IP17, IP19, IP20, IP21, IP22, IP25, IP26, IP28 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>http://www.sgistuff.net/hardware/graphics/express.html<br>irix-657m-src (`sys/invent.h`, line 313)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 126)<br>irix-657m-src (IRIX product build definitions, line 4)<br>irix-657m-src (`sys/invent.h`, line 492) | PUBLIC (also RESTRICTED) |
| GAMERA | Mardi Gras architecture name for HQ4 | - | irix-657m-src (`sys/invent.h`, line 374) | RESTRICTED |
| HILO | alias of KONA in SN0 defs (also Kona bdset in icrash) | IP27 | irix-657m-src (IRIX product build definitions, line 4)<br>irix-6.5.5 (icrash graphics-information command source, line 85) | RESTRICTED |
| HILO LITE | lite KONA variant on SN0 | IP27 | irix-657m-src (IRIX product build definitions, line 4) | RESTRICTED |
| IGLOO | (?) IrisGL layer directory usr/gfx/arch/IGLOO (libgl.so sits on OpenGL) Note: software layer name | - | irix-media 6.5-base:usr/gfx/arch/IGLOO/libgl.so | SHIPPED; mapping unsure |
| KONA | KLCONFIG graphics class KLTYPE_GFX_KONA, InfiniteReality on IP27<br>XIO graphics widget 0xc102 (InfiniteReality)<br>Linux xtalk widget manufacturer number WIDGET_KONA_MFGR_NUM<br>Usenet answer: "Kona == Infinite Reality (which you can't get in Octanes)"<br>InfiniteReality graphics for Onyx, Onyx2 and Onyx3000 (IR1 to IR4)<br>InfiniteReality, software name kona.a and konal.so<br>InfiniteReality board (table rows IP19, IP21, IP25 map InfiniteReality to KONA)<br>SN0 product defs for KONA graphics<br>shipped gfx directory and IP27 arch dir<br>KONA name in the IO7 PROM graphics list<br>stand graphics directory<br>ucode directory KONA | IP19, IP21, IP25, IP27, IP35 | linux:arch/mips/include/asm/sn/klconfig.h:374@db2ddb871435<br>openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:42@2df91d80c104<br>linux:arch/mips/include/asm/xtalk/xwidget.h:98@db2ddb871435<br>usenet <ca74qb$9o6$1@pump1.york.ac.uk> (Lewis Saunders, comp.sys.sgi.graphics, 2004-06-09)<br>http://www.sgistuff.net/hardware/graphics/infinitereality.html<br>irix-media 6.5-base:usr/gfx/KONA/bin/ireeprom<br>irix-media 6.5-base:usr/gfx/arch/IP27KONA/libGL.so<br>firmware 6.5.30/io7prom.bin@1002648<br>irix-media 6.5-base:usr/gfx/ucode/KONA/arm1.u<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 217)<br>irix-657m-src (IRIX product build definitions, line 4)<br>irix-657m-src (PROM's standalone library source (KONA graphics initialisation))<br>kona:AGENTS.md:9@1b1d2df | PUBLIC (also SHIPPED, RESTRICTED, UNCLASSIFIED) |
| Light | (?) gfx code name for the Indigo Entry option (LG1, LG1MC) Note: single post that calls itself a first draft<br>LG1 graphics board family<br>graphics subgroup on Indigo R4K and Indigo R3000 rows<br>graphics library directory (stand)<br>shipped graphics arch directory IP20LG1MC | IP12, IP17, IP20 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-media 6.5-base:usr/gfx/arch/IP20LG1MC/libgd.so<br>irix-657m-src (`sys/invent.h`, line 312)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 124)<br>irix-657m-src (PROM's standalone library source (LG1 graphics initialisation)) | PUBLIC (also SHIPPED, RESTRICTED) |
| Mardi Gras | Usenet answer: "MardiGras or MGRAS == Impact in all its various forms"<br>Same as MGRAS, Impact graphics<br>Mardi Gras graphics name in the xtalk interface header<br>graphics widget-type name in the IO7 PROM table | IP22, IP28, IP30, IP35, GR4 | usenet <ca74qb$9o6$1@pump1.york.ac.uk> (Lewis Saunders, comp.sys.sgi.graphics, 2004-06-09)<br>firmware 6.5.30/io7prom.bin@1002664<br>irix-657m-src (HQ4 header, line 21)<br>gr4:AGENTS.md:3@433bc0c | PUBLIC (also SHIPPED, RESTRICTED, UNCLASSIFIED) |
| Mirage | name inside the VENICE (RealityEngine family) graphics tree: the default command-processor microcode variant (MIRAGEdefs, 1994-03; shipped fcg_cp.u is built from VENICE/ucode/cp/MIRAGE.O) and the JTAG driver mirage_jtag.c for the Everest-attached (FCG) interface<br>IP19 PROM credit line "The Mirage Graphics Team" (1993), so a graphics project name already during Everest development<br>(?) RealityEngine2, per one community table; not shown by source, which does not separate RealityEngine from RealityEngine2 here<br>configuration lines "node: mirage ... gfxprobe=mirage_probe" are commented out and no such function exists | IP19, IP21, IP25 | irix-media 6.5-base:usr/gfx/ucode/RE/fcg_cp.u@238524<br>irix-657m-src (IO4 PROM source (release census), line 1352)<br>irix-657m-src (PROM's standalone library source (VENICE graphics initialisation), line 1365)<br>irix-657m-src (IP19 PROM source (POD monitor), line 1424)<br>irix-657m-src (IP21 configuration file, line 12)<br>http://www.sgistuff.net/hardware/tables/index.html (code names, graphics) | PUBLIC (also SHIPPED, RESTRICTED) |
| MOTHRA | Mardi Gras architecture code 2 | - | irix-657m-src (`sys/invent.h`, line 375) | RESTRICTED |
| Newport | (?) gfx code name for the XL option (NG1, 8 or 24 bit, soft Z, REX3) on Indy and Indigo2 Note: single post that calls itself a first draft<br>Indy and Indigo2 XL and Extreme graphics (REX3 class)<br>Named in the SGI credits for parts of the graphics code<br>Newport graphics (REX3 based)<br>graphics option on Indigo2 XL and Indy rows<br>product defs for IP24 with Newport<br>stand graphics directory | IP22, IP24 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>linux:CREDITS:974@db2ddb871435<br>irix-657m-src (`sys/invent.h`, line 316)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 134)<br>irix-657m-src (IRIX product build definitions, line 2)<br>irix-657m-src (standalone diagnostic source (Newport tests))<br>chips:COVERAGE.md:95@b807987 | PUBLIC (also RESTRICTED, UNCLASSIFIED) |
| Newpress | (?) gfx code name written "Newpress (Extreme+XL [GU1-Extreme, 32 Z])" on Indigo2 Note: single post that calls itself a first draft; shows NEWPRESS in the restricted table is a real name, not a typo for NEWPORT<br>(?) subgroup tag on the Indigo2 Extreme plus XL row Note: unsure (spelling differs from NEWPORT; may be a typo in the table) | IP22 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 133) | PUBLIC (also RESTRICTED); mapping unsure |
| NEWTON | build and inventory tag for NEWPORT graphics on an IP22 Indy with the R5000 (Triton) CPU: SUBGR=NEWTON in the product defs, INV_NEWTON "Triton SUBGR tagging", shipped as the IP22XGE32 arch built with NEWPORT.IP22.NEWTON<br>not a graphics chip or board on its own; what hardware difference needed a separate build is not known | IP22 | irix-657m-src (`sys/invent.h`, line 369)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 141)<br>irix-657m-src (IRIX product build definitions, line 2)<br>irix-media 6.5-base:usr/gfx/arch/IP22XGE32/libGLcore.so@1205246 | SHIPPED (also RESTRICTED) |
| Odyssey | XIO graphics widget 0xc013<br>OpenBSD driver comment: "SGI VPro (aka Odyssey) Graphics Card"<br>Linux xtalk widget manufacturer number WIDGET_ODYS_MFGR_NUM<br>Usenet answer: "Odyssey == VPro, the Octane 2/Fuel/Tezro boards - V6, V8, V10 and V12"<br>VPro V6 to V12 graphics for Octane2 and IP35 systems (also called odsy)<br>Odyssey graphics product defs (GFXBOARD=ODYSSEY)<br>stand graphics directory odsy_init<br>Odyssey name in the IP30 PROM (odsyReset strings)<br>Odyssey name in the IO7 PROM graphics list | IP27, IP28, IP30, IP35 | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:41@2df91d80c104<br>openbsd-sgi:sys/arch/sgi/xbow/odyssey.c:19@2df91d80c104<br>linux:arch/mips/include/asm/xtalk/xwidget.h:90@db2ddb871435<br>usenet <ca74qb$9o6$1@pump1.york.ac.uk> (Lewis Saunders, comp.sys.sgi.graphics, 2004-06-09)<br>firmware 6.5.30/IP30prom.bin@615824<br>firmware 6.5.30/io7prom.bin@1002680<br>irix-657m-src (IRIX product build definitions, line 10)<br>irix-657m-src (PROM's standalone library source (Odyssey graphics initialisation), line 55)<br>odsy:AGENTS.md:1@23bc3a0 | PUBLIC (also SHIPPED, RESTRICTED, UNCLASSIFIED) |
| Stapuft | (?) gfx code name for the VGX and VGXT/SKY graphics (4D/1x0 to 4D/4x0, Crimson); the seed spelling Starpuft occurs nowhere Note: single post that calls itself a first draft<br>(?) same chart as quoted in a reply Note: single post that calls itself a first draft<br>graphics tag on the VGX and SKY rows | IP5, IP7, IP9, IP17 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>usenet <4k8hu2$p3o@sun168.rz.ruhr-uni-bochum.de> (Lukas Wunner, 1996-04-07, quotes the same chart)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 177) | PUBLIC (also RESTRICTED) |
| STINGRAY | (?) ucode/vfo directory and tools in the shipped gfx tree (cmb files for 1280x1024 tile modes) Note: a graphics board family; no source states which product | - | irix-media 6.5.30:usr/gfx/STINGRAY/bin/cmp_flash | SHIPPED; mapping unsure |
| Ultra | (?) gfx code name for the Extreme option (GU1-Extreme, 32 Z) on Crimson and Indigo2 Note: single post that calls itself a first draft; resolves the restricted-source row that left ULTRA unsure<br>(?) graphics product name next to EXPRESS and NEWPORT in product defs Note: unsure (name appears only in a product-defs comment) | IP17, IP22 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-657m-src (IRIX product build definitions, line 5) | PUBLIC (also RESTRICTED); mapping unsure |
| Venice | (?) gfx code name for the RealityEngine option (REC, RE, REV) Note: single post that calls itself a first draft<br>SGI engineer: "Our Venice machines (marketing buzz words, RealityEngine)"<br>RealityEngine2-class graphics (table pairs VENICE with RealityEngine2)<br>kernel product for EVEREST R8K with VENICE graphics<br>stand graphics library directory | IP5, IP7, IP17, IP19, IP21, IP25 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>usenet <ns5o6r8@fido.asd.sgi.com> (Benjamin Zhu, SGI, 1992-07-28)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 176)<br>irix-657m-src (IRIX product build definitions, line 4)<br>irix-657m-src (PROM's standalone library source (VENICE graphics initialisation)) | PUBLIC (also RESTRICTED) |
| Voyager | SGI name for the Onyx4 UltimateVision graphics system: the ATI FireGL X1 and X2 (R300 and R350) board family, its graphics-board tag VOYAGER, library set IP35VOYAGER and the build tree named voyager<br>L1 prints "CG Voyager" (type V) and "CGN Voyager" (type 0) for the brick that carries those boards (IRIX CGbrick); the Linux header L1_BRICKTYPE_CHI_CG, letter v, is the same type in lower case<br>(?) CG Voyager is the G2-brick (node board disabled) and CGN Voyager the G2N-brick (node board enabled): inferred from the L1 code, the topology script and the Onyx4 guide; an L1 capture from a real G2 or G2N would settle it<br>public Usenet answer: "Ultimate Vision (the ATI FireGL stuff in Onyx4)"<br>unrelated to the Onyx 3000 V-brick | IP35 | firmware 6.5.30/l1.bin@398833<br>linux-sn2:arch/ia64/include/asm/sn/l1.h:29@641358e48ce9<br>irix-media 6.5.30:var/inst/machfile:19<br>irix-media 6.5.30:usr/gfx/VOYAGER/bin/vpm<br>SGI 007-4297-001 p.20<br>SGI 007-4634-002 pp.1-2, 53<br>usenet <mlijp1-cb1.ln1@tankgirl.local.kanera.de> (Timo Kanera, comp.sys.sgi.graphics, 2004-06-09)<br>voyager:AGENTS.md:7@fcaf7d3 | PUBLIC (also SHIPPED) |

## Chips, ASICs and buses

SGI-designed ASICs and the buses they sit on, with the block names that graphics repositories take from software. Third-party parts are left out unless SGI gave them a name.

10 names.

| Codename | What it names | IP or part | Sources | Exposure |
|---|---|---|---|---|
| Arsenic | display back end ASIC of the O2: GBE revision 2 (chip ID 2; the original GBE is ID 1), "Distinguishes between GBE vs. Arsenic"<br>IP32 PROM images readme: "ARSENIC h/w have not been finalized" for the R12000 O2<br>shipped O2 video-format rules carry an Arsenic-specific dot-clock PLL limit<br>Visual Workstation 320 and 540 display back end (display signal, scan-out, HDTV 1080P); a register-for-register match of the GBE with the same identity word 0x666, so one design family with the O2 GBE; the part is GBE revision 2 or later (inferred)<br>Linux documentation: both models "are based around the Cobalt, Lithium, and Arsenic ASICs"<br>Tech Monitor, 1999-01-05: "The Arsenic chip handles generating the display signal for standard monitors and resolutions and the HDTV 1080P standard" | IP32 | irix-657m-src (PROM's standalone library source (CRIME graphics initialisation), line 188)<br>irix-657m-src (IP32 PROM source (image notes), line 37)<br>irix-media 6.5.30:usr/gfx/ucode/vfc/rules/O2_Board.def:142<br>linux:drivers/video/fbdev/Kconfig:456@db2ddb871435<br>linux:include/video/gbe.h:279@db2ddb871435<br>Tech Monitor (Computer Business Review), William Fellows, 1999-01-05, "SGI mixes Lithium, Cobalt, Arsenic in NT workstations" | PUBLIC (also SHIPPED, RESTRICTED) |
| Bedrock | IP35 node controller widget 0xc110<br>SN1 node controller ASIC (Origin 300, Fuel, Origin 350, Origin 3000, Onyx 3000, Altix 3000 SN1)<br>SN1 node controller ASIC (Origin 300, Fuel, Origin 350, Origin 3000, Altix 3000)<br>Bedrock/L1 protocol name in the SN1 L1 driver<br>(?) name in the SN0 PROM flash writer and the L1 command list Note: unsure (a hardware or firmware name, role not stated) | IP27, IP35 | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:80@2df91d80c104<br>linux-mips:arch/ia64/sn/io/sn1/l1.c:14 (repo linux-sn1, revision not recorded)<br>firmware 6.5.30/l1.bin@135649<br>irix-657m-src (SN kernel flash-PROM code, line 809)<br>chips:COVERAGE.md:145@b807987 | PUBLIC (also SHIPPED, RESTRICTED, UNCLASSIFIED) |
| BUZZ | (?) Odyssey graphics ASIC, "a name from the software" Note: the odsy repository treats it as unverified<br>OpenBSD VPro driver: "Initialise Buzz Graphics Engine", Buzz X-Form and Buzz Raster<br>(?) Odyssey board revision names (Buzz Rev A, Rev B) Note: unsure (revision names inside the ODSY class; not confirmed as a chip) | IP30, IP35 | openbsd-sgi:sys/arch/sgi/xbow/odyssey.c:330@2df91d80c104<br>odsy:AGENTS.md:9@23bc3a0<br>irix-657m-src (`sys/invent.h`, line 392)<br>irix-657m-src (`sys/invent.h`, line 393) | PUBLIC (also SHIPPED, RESTRICTED) |
| Cobalt | Visual Workstation 320 and 540 system ASIC (CPU, interrupt controller, timer)<br>Visual Workstation 320 and 540 system ASIC, quoted from the Linux kernel documentation<br>Tech Monitor, 1999-01-05: the Cobalt chipset "optimizes the performance of OpenGL and GDI under NT" and enables dynamic allocation of graphics memory in system memory | - | chips:COVERAGE.md:176@b807987<br>chips:platforms/visws/README.md:99@b807987<br>Tech Monitor (Computer Business Review), William Fellows, 1999-01-05 | PUBLIC (also UNCLASSIFIED) |
| DANG | (?) chip whose revision the Everest "ep" Ethernet and "xpi" FDDI drivers print ("has rev.%c DANG chip"); which board carries it is not stated | IP19, IP21, IP25 | irix-media 6.5-base:usr/cpu/sysgen/IP19boot/if_ep.o@23433<br>irix-media 6.5-base:usr/cpu/sysgen/IP19boot/if_xpi.o@48474 | SHIPPED; mapping unsure |
| Lithium | Visual Workstation 320/540 I/O ASIC (two PCI bridges, audio)<br>Visual Workstation 320 and 540 I/O ASIC, quoted from the Linux kernel documentation<br>Tech Monitor, 1999-01-05, relaying an enthusiast site: a crossbar "router, of sorts, for the bus system" for I/O, networking, video, audio, disk, FireWire and USB, 1.6 Gbps | - | chips:COVERAGE.md:178@b807987<br>chips:platforms/visws/README.md:99@b807987<br>Tech Monitor (Computer Business Review), William Fellows, 1999-01-05 | PUBLIC (also UNCLASSIFIED) |
| PB&J | (?) inferred to be the Odyssey display back end behind the display FIFO Note: inferred only | IP30 | odsy:AGENTS.md:9@23bc3a0 | SHIPPED; mapping unsure |
| Synergy | (?) SN1 IA-64 processor-side ASIC (Altix 3000 SN1) Note: COVERAGE grades it a stub; public evidence is the Linux 2.5 SN1 IA-64 headers; not found in the current public linux-sn2 tree<br>OpenBSD comment: "access the Synergy registers through the remote HUB interface", brick identification on IP35 | IP35, IP41 | openbsd-sgi:sys/arch/sgi/sgi/ip27_machdep.c:168@2df91d80c104<br>chips:COVERAGE.md:146@b807987 | PUBLIC (also UNCLASSIFIED) |
| TREX | the MIPS R12000 processor: early "TREX chips" with a wrong FPU revision, "all trex CPUs" in the R12000 performance-counter code, 270 to 400 MHz TREX and TREX shrink parts in the Octane clock table<br>named on the Origin 3000 node board FRU "PCA IP35 4CPU TREX (P1)" and the C-brick harness "C TREX INT MB", so the name describes the processor population of the board, not a separate board<br>IRIX 6.5.30 release note 858970: "TREX performance counters should be unrestricted on SN1"; the Bedrock processor-interface header calls the processor side "TRex+" (whether that is the R14000 is not stated)<br>US6751698B1 (patent): each Bedrock supports up to four T-Rex+ processors | IP30, IP35 | irix-657m-src (`hinv` command source, line 3240)<br>irix-657m-src (kernel R10000 performance-counter code, line 440)<br>irix-657m-src (IP30 kernel timer code, line 169)<br>irix-media 6.5.30:usr/relnotes/eoe/ch4:8490<br>irix-media 6.5.30:usr/include/sys/SN/SN1/hubpi.h:352<br>SGI 108-0263-004 Table 2-3<br>SGI 108-xxxx-PR2 p.1-4 | SHIPPED (also RESTRICTED) |
| Super-Bedrock | Altix 3000 node ASIC; the Altix manual calls it the heart of the C-brick | - | SGI 007-4579-001 p.105 (text: "The Super-Bedrock ASIC is the heart of the C-brick")<br>en.wikipedia.org/wiki/SGI_Altix | PUBLIC |

## Options and I/O boards

Video, audio, compression, network and bus-adapter options, as IRIX prints them or as drivers and PROMs name them.

6 names.

| Codename | What it names | IP or part | Sources | Exposure |
|---|---|---|---|---|
| 7OF9 | flat panel adapter board and panel | - | irix-657m-src (`sys/invent.h`, line 574)<br>irix-media 6.5.30:sbin/stand/ide.IP32@676409 | SHIPPED (also RESTRICTED) |
| Crosstown | cabled XIO link and its adapters (Origin 200 GIGAchannel adapter, Onyx2 Xtown-to-Ktown cable)<br>(?) Cable from the host crossbar to the Ktown board, 800 MB/s each way Note: Name used in one diagram; mapping to Ktown is the repo's | IP27, IP29 | SGI 007-3708-002 GIGAchannel guide; 007-3457-005<br>kona:README.md:32@1b1d2df<br>SGI HMM-408-B Illustrated Parts Catalog p.33 (030-0846-001 "O2K Crosstown (Xtown) Adapter", 030-1280-001 "O2K Crosstown B (Xtown) Adapter")<br>SGI 108-0177-001 pp.16, 32 (030-1280-001 is the host-side VME XIO board) | PUBLIC (also UNCLASSIFIED) |
| Rainier | (?) the Odyssey kernel driver's "Rainier" register window (RCX registers, board-id register at 0x330) and the shipped inventory header's comment for the PCI graphics-to-video-out option card (DMediaPro DM7 GVO option); that the two are one board is inferred from the name only | IP30, IP35 | irix-media 6.5.30:usr/include/sys/invent.h:371<br>irix-media 6.5.30:usr/cpu/sysgen/IP35boot/odyssey.a (member odsy_rainier.o)<br>odsy:software/kernel/driver-functions.md:324 | SHIPPED; mapping unsure |
| Shoehorn | (?) type name in the IO7 PROM table | IP35 | firmware 6.5.30/io7prom.bin@1002784 | SHIPPED; mapping unsure |
| Snowball | (?) board named in the Origin 350 server (type 7) and Tezro workstation (type 9) L1 device tables; SGI update guides report "Snowball EEPROM errors on CG- and CGN-bricks", a Snowball error "when AGP riser present" and "Snowball detected error when SCSI card at bus 2 slot 3"; role not stated | IP53, IP59 | firmware 6.5.30/l1.bin@2362734<br>sysco:software/firmware/l1/ip53-eeprom-record-tables-1.44.0.md:42@a716f7f<br>SGI 007-4576-005 (bugs 893525, 898998), 007-4576-006 (Other Changes; bug 901808) | PUBLIC; mapping unsure |
| Xtown2 | cables connecting each pipe's Ktown2 interface; the same port is printed Crosstown2 XIO port in 007-4377-001 p.67<br>the Bedrock I/O attachment port is also called XTOWN2 (patent) | IP35 | SGI 007-4264-001 p.20; 007-4377-001 p.67<br>US6751698B1 (patent) | PUBLIC |

## Software projects and release names

IRIX release trees, machine tables and API projects. These are not hardware.

8 names.

| Codename | What it names | IP or part | Sources | Exposure |
|---|---|---|---|---|
| BONSAI | IP32 debugcard (Bonsai debugcard v2.4 base)<br>IRIX release machine table (machtable.BONSAI)<br>build tree name in the Moosehead generated file (isms/bonsai) | IP32 | irix-657m-src (IP32 PROM source (debug-card memory ECC test), line 410)<br>irix-657m-src (IRIX machine-type table, line 24)<br>irix-657m-src (IRIX programming book notes, line 146)<br>irix-657m-src (IP32 kernel VICE copy code, line 28) | RESTRICTED |
| Cypress | the IRIX 4.0 release (COFF era, 1991), its source tree and the machines that ran it; Sherwood was the next release<br>a 1991 post quotes "cypress, aka IRIX 4.0" in an SGI engineer's reply; IRIX 4.0.x is COFF with static shared libraries | - | usenet <88849@sgi.sgi.com> (Vernon Schryver, SGI, 1991-03-05, quoting the poster)<br>usenet <1991Aug22.151818.23561@odin.corp.sgi.com> (SGI ESD Product Marketing, 1991-08-22)<br>irix-657m-src (spell command build file, line 17)<br>irix-657m-src (acceptance-test command source, line 991) | PUBLIC (also RESTRICTED) |
| Fahrenheit | SGI and Microsoft graphics API project of 1997 to 1999 ("Fahrenheit dead?"); public usenet Note: a project name, not hardware | - | usenet <7v1o6k$83hpe@fido.engr.sgi.com> (SGI engineer, 1999) | PUBLIC |
| FICUS | IRIX release machine table (machtable.FICUS) with BONSAI pairing<br>release named in the top port comment (Ficus/Kudzu, IRIX 6.4+) | - | irix-657m-src (IRIX machine-type table, line 32)<br>irix-657m-src (IRIX programming book notes, line 146)<br>irix-657m-src (top command IRIX port, line 20) | RESTRICTED |
| Kudzu | IRIX release (6.5.x), the Kudzu machtable lists the IP35 board; the RE repository kudzu documents IRIX 6.5.22 and 6.5.30 Note: the repository name; the machtable name is IRIX-source only<br>IRIX release machine table (machtable.KUDZU, lists IP35 board)<br>IRIX release note: last release supporting the Indigo2 chassis<br>build flag in the PCI BA driver<br>kudzu release root and ide helper script | IP35 | irix-657m-src (IRIX machine-type table, line 24)<br>irix-657m-src (IRIX machine-type table, line 55)<br>irix-657m-src (Device Driver Programmer's Guide build file, line 176)<br>irix-657m-src (kernel PCI base-address driver, line 39)<br>irix-657m-src (standalone diagnostic Kudzu build script)<br>kudzu:AGENTS.md:3@5771157 | RESTRICTED (also UNCLASSIFIED) |
| OpenGL++ | SGI scene-graph toolkit that was "never finished nor released" (public posts by SGI engineers) | - | usenet <7v1o6k$83hpe@fido.engr.sgi.com> (SGI engineer, 1999) | PUBLIC |
| PULPWOOD | IP32 PROM branch (merged up to debugcard v2.4) Note: sure (a branch name of the IP32 PROM source) | IP32 | irix-657m-src (IP32 PROM source (debug-card UART code), line 351) | RESTRICTED |
| Sherwood | the IRIX 5.0 release (SVR4, ELF, 1993) and its source tree<br>the name stayed on as the build tree and build account name through IRIX 6.5 (RCS check-ins by "sherwood" in the 6.5.7 tree, "sherwood-root" in the Kona ARM1 banner and in the RealityEngine GE ucode banner); a "sherwood-root" string does not date a release | - | usenet <gh4v798@zola.esd.sgi.com> (Aaron Schuman, SGI, 1993-03-08)<br>irix-657m-src (acceptance-test command source, line 9)<br>irix-657m-src (spell command build file, line 18)<br>irix-media 6.5-base:usr/gfx/ucode/KONA/ge11.u@86<br>kona:software/ucode/arm1_functions.md:45@1b1d2df<br>usenet <mdm-0702961248590001@dolphin.mc.duke.edu> (Objectserver and mediad fix thread)<br>http://www.sgistuff.net/hardware/tables/index.html (code names, misc: "Sherwood IRIX 5.0") | PUBLIC (also SHIPPED, RESTRICTED) |

## L1 brick types

The L1 controller prints a name for the brick type it has decided it is. The table gives each letter with the L1 print name and its offset in `l1.bin` (IRIX 6.5.30, L1 1.44.0), the name the IRIX IP35 kernel gives it, the board record name the L1 matches to choose the letter, and the product. Print names are read from the first print table in the file; the letters and board names are from sysco `software/firmware/l1/personalities.md:66,76,91@a716f7f` and were rechecked against the strings. SGI's published L1 guide lists only c, i, p, r, x, n, g and ? (007-3938-005 Table 3-1, printed p.70); the Linux header uses the same letters in lower case. The IRIX host folds some letters before naming them: 4 and A to I, Y to X, E to #, & to N, 0 to V. A letter the host does not name prints as "Unknown" there. A letter with no entry in the L1 print table (A, G, I, N, P, R, T, X) prints as itself.

Ratings follow [AGENTS.md](../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown.

### Origin 3000, Origin 300, Fuel and Chimera letters

| Letter | L1 print name | IRIX host name | Board record the L1 matches | Product | Grade |
|---|---|---|---|---|---|
| C | `C (IP35)` @398727 | Cbrick | IP35 | Origin 3000 and Onyx 3000 C-brick (SGI 007-4311-002) | established |
| I | (prints I) | Ibrick | IBRICK | I-brick, base I/O brick | established |
| = | `IX` @398908 | IXbrick | not read | IX-brick | established as a name |
| P | (prints P) | Pbrick | PBRICK | P-brick, PCI expansion | established |
| # | `PX` @398905 | PXbrick | PXBRICK | PX-brick | established |
| X | (prints X) | Xbrick | XBRICK | X-brick, XIO expansion | established |
| Y | `X2` @398894 | Xbrick | X2PWR, X2BRICK | X2-brick; product not named | established (name); unknown (product) |
| R | (prints R) | Rbrick | ROUTER, RPWR | R-brick, router | established |
| N | (prints N) | Nbrick | NPWR | N-brick, Onyx 3000 routing brick | established |
| & | `P0 N` @398897 | Nbrick | NIPWR | N-brick variant | unknown |
| % | `PE` @398902 | Pbrick | PEBRICK | PE-brick, the PCI expansion module of the Origin 300 (SGI 108-0263-004 section 4.2) | established |
| G | (prints G) | Unknown | KCARL1 | G-brick, InfiniteReality pipes (see Kcar) | established |
| 4 | `C (IP45)` @398754 | Ibrick | IP45 | Origin 300 and Onyx 300 base brick | established |
| A | (prints A) | Ibrick | IP34 | Fuel | established |
| 3 | `C (IP37)` @398736 | Unknown | none | no identity route in any package | unknown |
| 6 | `C (Twister)` @398763 | Unknown | TWPWRIN | Origin 3900 multi-node IP53 brick (Twister) | inferred, strong |
| 7 | `Chimera Server` @398786 | SN12_2U | 2U_INT_53 | Origin 350 server brick; also the compute module of Onyx 350 and Onyx4 hosts | established (board record and Origin 350); inferred (Onyx 350 and Onyx4) |
| 9 | `Chimera WS` @398775 | SN12_WS | WS_INT_53 | Tezro tower workstation | established |
| Q | `Rackmount WS` @398815 | SN12_RWS | none; set by the `make rmws` command | rack-mounted Tezro (SGI: "O350 Rack-Mounted Workstation") | inferred |
| 8 | `Chimera Blade` @398801 | SN12_GB | none; set by a later riser check | graphics blade: the PROM banner "SN12 Graphics Blade." was captured on an Onyx 350 graphics module; no SGI text names it | unknown (unsure) |
| 0 | `CGN Voyager` @398844 | CGbrick (SN12_CGN) | none | Onyx4 graphics brick with its own node board (G2N-brick) | inferred |
| V | `CG Voyager` @398833 | CGbrick | none | Onyx4 graphics brick without a node (G2-brick) | inferred |
| E | `2UPX` @398828 | PXbrick | none | Origin 350 PCI-X expansion brick | inferred |
| T | not in the print table | Unknown | POWERON | name parser accepts T, T1 and T2; role not stated | unknown |

### Altix letters

| Letter | L1 print name | Board record the L1 matches | Product | Grade |
|---|---|---|---|---|
| 5 | `C (IP41)` @398745 | IP41 | Altix 3000 C-brick (SGI 007-4576-007: "Altix 3000 C-bricks") | established |
| O | `Opus` @398856 | IPF_2UINT | Altix 350 compute module | inferred |
| F | `Opus TIO` @398875 | TIO_PCIX_RISER | TIO-based Opus brick; product not stated | unknown |
| H | `Opus IP65` @398884 | not read | SHub 2 board; product not stated | unknown |
| B | `Gemini` @398861 | TIO_AGP_RISER | Silicon Graphics Prism node | inferred |
| L | `Dorado` @398868 | WSINT2_TIOAGP | product not stated; a Prism family member is possible | unknown |
| @ | `C (Vortix)` @398931 | VORTIX_L1, VORTIX_PWR | Altix 3700 Bx2 CR-brick | inferred, strong |
| D | `NL4R` @398942 | NL4_RTR | NUMAlink 4 router brick (SGI 007-4576-009) | established |
| S | `NL4 Snooper` @398947 | SNOOPDOG | NUMAlink 4 snooper; role not stated | unknown |
| J K ^ + Z M \| $ , . } - { | `PA`, `IA`, `TIO Test Card`, `Athena`, `Daytona (1932 Chassis)`, `C (IP67)`, `C (IP63, 1932 Chassis)`, `C (IP69 HACK, 1932 Chassis)`, `1932 Chassis`, `191010 Chassis`, `1955 Chassis`, `Quad Dense Router`, `IP71` | see the rows for each name above | Altix 4700 and Altix 450 blades and chassis | inferred (sysco sn2-brick-packages.md) |
| ? | `Unknown` | none | fallback | established |

M-brick and CR-brick have no letter of their own. SGI's Belgian systems engineer (usenet <3E26B721.5030506@brussels.sgi.com>, January 2003) calls the M-brick a processorless node: an Altix processor brick without its processors, and for the Origin 3900 the same node with memory-only SuperPIMMs. The topology script names an IP53 or IP59 node with no CPUs "M". CR is the Bx2 compute brick (Vortix, above).

## Other names, by kind

Every name that is not an accepted codename and not an IP number, grouped by kind. A row can name several names that share sources. "(?)" before a description marks a mapping that is unsure. Names added from the other tables point at the row that holds their sources.

### Platform or architecture

Platform and architecture names: the SN generations (SN0, SN1, SN2 and the IRIX run-time names SN10 to SN12), build macros and kernel platform tags, and the marketing architecture names. They name a generation of machines or a software platform, not one product.

| Name | What it names | Sources | Exposure |
|---|---|---|---|
| NUMAflex, NUMA 3 | the modular-brick approach of the Origin 300 and 3000 ("NUMAflex modular computing", SGI press 2001) and "the SGI NUMA 3 architecture" built on the Bedrock chip | library cache press/sgi-origin-300-2001.html<br>library cache sn1sn2/origin3000-family-reference-guide.pdf | PUBLIC |
| RACER | IP30 kernel product defs (R10000 MP) and SpeedRacer kernel dir<br>graphics subgroup on Octane rows | irix-657m-src (IRIX product build definitions, line 2)<br>irix-657m-src (IP30 kernel code)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 151)<br>irix-media 6.5.30:sbin/stand/symmon.IP30@219167 | SHIPPED (also RESTRICTED) |
| SN0 | architecture name of the Origin 2000, Onyx2 and Origin 200 machines (IP27, Hub node controller), kind: architecture name; SN0 product defs (R10K with KONA); shipped gfxtopology sets the architecture to SN0 for an Onyx2<br>expanded as Scalable Node 0 in the Origin 2000 programming guide | linux:arch/mips/include/asm/sn/gda.h:24@db2ddb871435<br>SGI 007-3430-003 p.29<br>irix-657m-src (IRIX product build definitions, line 4)<br>irix-media 6.5.30:etc/init.d/sn0start@31<br>irix-media 6.5.30:usr/gfx/gfxtopology:132 | PUBLIC (also SHIPPED, RESTRICTED) |
| SN00 | platform macro and node name for the Origin 200 (Speedo) in IRIX PROM and kernel code ("SN00 without programed nic on mother board"; flash code tests SN00 for "a speedo" with or without an XBOX) | irix-media 6.5.30:usr/cpu/sysgen/IP27boot/io6.o@2008<br>irix-657m-src (IO6 PROM source (flash command), line 1449)<br>irix-657m-src (IO6 PROM source (flash command), line 1452) | SHIPPED (also RESTRICTED) |
| SN0XXL | large IP27 (more than 128p) product defs | irix-657m-src (IRIX product build definitions, line 4) | RESTRICTED |
| SN1 | architecture (platform generation) name, expanded as scalable node one, of the Bedrock machines: Origin 3000, Onyx 3000, Origin 300, Fuel, Origin 350, Onyx 350, Onyx4 and Tezro; also IP33 "BEAST" product defs. The IRIX run-time names SN10 (Origin 300), SN11 (Fuel) and SN12 (Chimera) are its subfamilies. Kind: architecture name<br>shipped gfxtopology script sets the architecture to SN1 for an Onyx 3000 (I, IX, X or N brick) and for an Onyx4 CG brick, and SN0 for an Onyx2<br>L1 start banner "SGI SN1 L1 Controller" in every ColdFire package (Origin 3000, Origin 300, Fuel and Chimera bricks)<br>IP35 PROM label "SN1  R12KS" for the Origin 3000 node class<br>IRIX 6.5.30 release notes: "SN1 80p partitioning problem", "USB keyboard problems on SN1"; the IRIX 6.5.9 note for pcp: "Provide support for SN1"<br>NetBSD names IP33 and IP35 "SN1 (?)"<br>also the Itanium variant of the same node (Bedrock plus Synergy): Linux 2.5 calls it SN1, SNIA or SNI64, board IP35 | irix-media 6.5.30:usr/gfx/gfxtopology:94,121<br>firmware 6.5.30/l1.bin@230748<br>firmware 6.5.30/ip35prom.img@517512<br>irix-media 6.5.30:usr/relnotes/eoe/ch4:5198,5690<br>irix-media 6.5.30:usr/relnotes/pcp_eoe/ch3:218<br>netbsd-src:sys/arch/sgimips/README.IPn:28-29@07004b2a9dac<br>chips:platforms/sn1-ia64/README.md:6@0d2012d1<br>irix-657m-src (IRIX product build definitions, line 2)<br>Cray Research press release, sgidepot.co.uk/craypath.html: code-named "scalable node one" or SN1<br>US6751698B1 (patent): sometimes denoted SN1 | PUBLIC (also SHIPPED, RESTRICTED) |
| SN1 on IA-64 | the Itanium variant of the Origin 3000 node (Bedrock plus Synergy), written SN1, SNIA or SNI64 in Linux 2.5 | chips:platforms/sn1-ia64/README.md:6@0d2012d1 | PUBLIC |
| SN2 | the Altix generation: SHub node controller, Altix 3000 and later (SN1 is the Bedrock generation, SN0 the Hub generation); SGI's own release notes use it for Altix bricks | linux-sn2:arch/ia64/Kconfig:186-193@641358e48ce9<br>openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:62@2df91d80c104<br>SGI 007-4576-009 (Bugs Addressed 915958) | PUBLIC |
| SN10 | IRIX runtime check name for the Speedo2 system (Origin 300); flagged by node class 0x8 | irix-media 6.5.30:usr/include/sys/SN/SN1/IP35.h:111<br>irix-media 6.5.30:usr/include/sys/SN/SN1/bdrkhspecregs_next.h:40 | SHIPPED |
| SN11 | IRIX runtime check name for the Asterix system (Fuel); flagged by node class 0x4; a real Fuel prints "Selecting SN11" at boot | irix-media 6.5.30:usr/include/sys/SN/SN1/IP35.h:126<br>irix-media 6.5.30:usr/include/sys/SN/SN1/bdrkhspecregs_next.h:41<br>http://tingo.homedns.org/oldcomp/sgi_fuel_14k/irix/ | PUBLIC (also SHIPPED) |
| SN12 | IRIX runtime check name for the Chimera systems; types SN12_2U, SN12_GB, SN12_WS, SN12_CGN and SN12_RWS; PROM banners "SN12 2U Server.", "SN12 Graphics Blade.", "SN12 Workstation." | irix-media 6.5.30:usr/include/sys/SN/SN1/IP35.h:193<br>irix-media 6.5.30:usr/include/sys/SN/SN1/IP35.h:226<br>firmware 6.5.30/ip35prom.img@463640 | SHIPPED |
| SN-IA | internal name of the Altix 3000 (Itanium 2) variant of SN (unsure: one secondary source) | en.wikipedia.org/wiki/Silicon_Graphics: "Altix 3000 (internally called SN-IA)" | PUBLIC; mapping unsure |
| SN-MIPS | later name for SN1, the Origin 3000 generation (unsure: one secondary source) | en.wikipedia.org/wiki/Silicon_Graphics: "originally called SN-1 but later SN-MIPS" | PUBLIC; mapping unsure |

### Product

Retail and marketing names, as sold or as hinv prints them. A product that also has a codename is listed under its codename in the accepted tables above.

| Name | What it names | Sources | Exposure |
|---|---|---|---|
| 1600SW | SGI 1600SW flat panel display (7OF9 is its codename) | see the 7OF9 row | SHIPPED (also RESTRICTED) |
| Altix 330 | SGI Altix 330 (SHub 1) | see the SHub 1 row | PUBLIC (also UNCLASSIFIED) |
| Altix 350 | SGI Altix 350 (Itanium 2, IP57) | see "Origin 3000, ..." in the table of other names for this kind | PUBLIC |
| Altix 450 | SGI Altix 450 (SHub 2) | see the SHub 2 row | PUBLIC (also UNCLASSIFIED) |
| Altix 3000 | SGI Altix 3000 (Intel ia64, IP41) | see "Origin 3000, ..." in the table of other names for this kind | PUBLIC |
| Altix 3300 | SGI Altix 3300 | see "Origin 3000, ..." in the table of other names for this kind | PUBLIC |
| Altix 3700 | SGI Altix 3700 | see "Origin 3000, ..." in the table of other names for this kind | PUBLIC |
| Altix 3700 Bx2 | SGI Altix 3700 Bx2, Itanium 2 with SHub 1 and NUMAlink 4 (IP57) | see "Origin 3000, ..." in the table of other names for this kind | PUBLIC |
| Altix 4700 | SGI Altix 4700 (Itanium 2; IP73, IP75, IP81) | see the IP73 row | PUBLIC |
| Altix ICE 8200 | SGI Altix ICE 8200 (Intel Xeon; IP83, IP85, IP95) | see the IP83 row | PUBLIC |
| Altix ICE 8400 | SGI Altix ICE 8400 (Xeon or Opteron; IP101 to IP110) | see the IP101 row | PUBLIC |
| Altix UV | SGI Altix UV 100 and UV 1000 (Intel Xeon; IP93) | see the IP93 row | PUBLIC |
| Cad Duo | (?) XIO and PCI option board with no SGI ASIC of its own | chips:COVERAGE.md:201@b807987 | UNCLASSIFIED; mapping unsure |
| Challenge | SGI Challenge servers (Challenge S, M, L, XL); IP19, IP22, IP24, IP25 | see the IP19 row | PUBLIC (also RESTRICTED) |
| CHALLENGEvault | SGI CHALLENGEvault disk rack (Terminator 2) | see the Terminator 2 row | PUBLIC |
| Cosmo | Cosmo compression board: kernel major number, MAKEDEV entry and hinv line "Cosmo Compression" Note: Cosmo is a GIO compression option board (C-Cube JPEG); the 6.5.5 header says "Cosmo Compression GIO option board"<br>MAKEDEV entry cosmo<br>Cosmo Compression Indy board in public posts<br>hinv line "Cosmo Compression"<br>compression board (COSMO) | usenet <3u2rcs$are@avalon.imaginet.fr> (1995)<br>irix-media 6.5.30/sbin/hinv@52272<br>irix-6.5.5 (device major-number header, line 186)<br>irix-657m-src (MAKEDEV script, line 452)<br>irix-657m-src (standalone diagnostic source (Cosmo compression tests), line 97) | PUBLIC (also SHIPPED, RESTRICTED) |
| Cosmo2 | (?) Cosmo and Cosmo2 video compression boards (C-Cube JPEG with SGI interface ASICs); the audit found nothing<br>cosmo2 (aka impact compression) | irix-657m-src (`sys/invent.h`, line 566)<br>chips:COVERAGE.md:202@b807987 | RESTRICTED (also UNCLASSIFIED) |
| DIVO | hinv line "DIVO Video"<br>DIVO video option | irix-media 6.5.30/sbin/hinv@53672<br>firmware 6.5.30/io7prom.bin@1002752<br>irix-657m-src (`sys/invent.h`, line 501) | SHIPPED (also RESTRICTED) |
| DM2 | DMediaPro XG ASIC and GIF FPGA, XT-DIGVID video option on the Octane2 XIO slot | chips:COVERAGE.md:192@b807987 | UNCLASSIFIED |
| DM3 | DMediaPro video option for Onyx 350, Onyx 3000 and Tezro (XT-HD / XT-DIGVID) | chips:COVERAGE.md:193@b807987 | UNCLASSIFIED |
| DM7 | hinv "DMediaPro DM7 GVO option"<br>(?) SVF image name Note: unsure (file name only) | irix-media 6.5.30/sbin/hinv@58554<br>firmware 6.5.30/dm7.svf | SHIPPED |
| DM8 | PCI audio option (M-Audio Revolution 7.1 on ICE1724) for Octane and IP35 | chips:COVERAGE.md:199@b807987 | UNCLASSIFIED |
| DM10 | hinv "DMediaPro DM10 FW option" | irix-media 6.5.30/sbin/hinv@51378 | SHIPPED |
| Fuel | L1 target-name table lists Fuel<br>retail name of the IP34 workstation; not a codename Note: product name; Asterix is the codename<br>topology script: "Ibrick standard on Fuel"; product name Fuel | firmware 6.5.30/l1.bin@143630<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table: Asterix = Fuel)<br>irix-media 6.5.30:usr/sbin/topology@2514 | PUBLIC (also SHIPPED) |
| Galileo | hinv line "Galileo video"<br>(?) Indigo2 IMPACT video option, SGI ASIC or board unsure<br>Galileo 1.5 video board (video class MGRAS)<br>GALILEO 1.5 register init in IP22 option script<br>video diag directory<br>graphics option note in the machine table (galileo is an option) | irix-media 6.5.30/sbin/hinv@54384<br>irix-657m-src (`sys/invent.h`, line 500)<br>irix-657m-src (standalone diagnostic source (IP22 option tests), line 1898)<br>irix-657m-src (standalone diagnostic source (Galileo video tests))<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 137)<br>chips:COVERAGE.md:197@b807987 | SHIPPED (also RESTRICTED, UNCLASSIFIED) |
| Gigachannel | hinv "Gigachannel unit on" (Origin 200 GIGAchannel adapter) | irix-media 6.5.30:sbin/hinv@65064 | SHIPPED |
| GSN | KLCONFIG classes KLTYPE_GSN_A and KLTYPE_GSN_B, the main and auxiliary GSN (HIPPI-6400) board<br>GSN / HIPPI-6400 XIO adapter | linux:arch/mips/include/asm/sn/klconfig.h:370@db2ddb871435<br>chips:COVERAGE.md:131@b807987 | PUBLIC (also UNCLASSIFIED); mapping unsure |
| HD-DIGVID | hinv "HD-DIGVID High Definition Digital Video" | irix-media 6.5.30/sbin/hinv@53184 | SHIPPED |
| High Impact | hinv prints "High Impact" for the IMPACT graphics board population<br>(?) Impact variant, one GE11 and one RE4 Note: Variant label from a product table; codename status not established | irix-media 6.5.30:sbin/hinv@58920<br>gr4:AGENTS.md:21@433bc0c | SHIPPED (also UNCLASSIFIED) |
| ICE X | SGI ICE X (Intel Xeon E5; IP113, IP115, IP119) | see the IP113 row | PUBLIC |
| ImageSync | hinv line "ImageSync board" | irix-media 6.5.30/sbin/hinv@58496 | SHIPPED |
| IMPACT | SGI Impact Graphics, internal architecture name MGRAS / Mardi Gras, hardware designation GR4<br>Linux xtalk widget manufacturer number WIDGET_IMPCT_MFGR_NUM<br>Indigo2 IMPACT graphics (Mardi Gras based)<br>IMPACT video driver and video section (6.5.5 MAKEDEV) | linux:arch/mips/include/asm/xtalk/xwidget.h:97@db2ddb871435<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 135)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 145)<br>irix-6.5.5 (MAKEDEV script, line 660)<br>gr4:AGENTS.md:3@433bc0c | PUBLIC (also RESTRICTED, UNCLASSIFIED) |
| ImpactSR | graphics widget 0xc003<br>hinv graphics names Solid, High, Maximum, Super Solid, High-AA Impact and "SI/ESI with texture option" Note: Solid Impact, High Impact and Maximum Impact are hinv product strings | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:40@2df91d80c104<br>irix-media 6.5.30/sbin/hinv@59016 | PUBLIC (also SHIPPED) |
| Indigo | SGI Indigo (IP12 R3000, IP20 R4000) | see the IP20 row | PUBLIC (also RESTRICTED) |
| Indigo2 | SGI Indigo2 (IP22, IP28) | see the IP22 row | PUBLIC (also RESTRICTED) |
| IndigoVideo | hinv line "IndigoVideo board" | irix-media 6.5.30/sbin/hinv@52720 | SHIPPED |
| Indy | SGI Indy (IP22, IP24) | see the IP24 row | PUBLIC (also RESTRICTED) |
| IndyComp | hinv line "IndyComp: unit %d" for the Indy compression board | irix-media 6.5.30/sbin/hinv@52232 | SHIPPED |
| InfinitePerformance | Onyx 3000 graphics brick family holding one or two VPro V12 pipes | see the V-brick row | PUBLIC |
| InfiniteReality | hinv "Graphics board: InfiniteReality", IR2, IR2E, IR3, IR4, "Reality" and "SG2" | irix-media 6.5.30/sbin/hinv@58640 | SHIPPED |
| IRIS 2000 series | IRIS 2300T, 2400T and 2500T workstations (IP2) | see the IP2 row | PUBLIC |
| IRIS 3000 series | IRIS 3000 series workstations (Juniper) | see the Juniper row | PUBLIC |
| Iris Audio Processor | hinv "Iris Audio Processor" versions EMU, MAD, RAD, A3, A2, USB | irix-media 6.5.30/sbin/hinv@55160 | SHIPPED |
| IRIS Crimson | IRIS Crimson (IP17); the codename is Diehard 2 | see the IP17 row | PUBLIC (also RESTRICTED) |
| Maximum Impact | hinv prints "Maximum Impact" for the IMPACT graphics board population<br>(?) Impact variant, two GE11 and two RE4 (EMX) Note: Variant label from a product table; codename status not established | irix-media 6.5.30:sbin/hinv@59000<br>gr4:AGENTS.md:22@433bc0c | SHIPPED (also UNCLASSIFIED) |
| O2 | SGI O2 workstation (IP32); the codename is Moosehead | see the IP32 row | PUBLIC (also RESTRICTED) |
| Octane | SGI Octane workstation (IP30); the codename is Speedracer | see the IP30 row | PUBLIC (also RESTRICTED) |
| Octane2 | SGI Octane2 workstation (IP30) | see the IP30 row | PUBLIC (also RESTRICTED) |
| Octane Digital Video | Galileo 1.5 board option for the Octane XIO slot (VGI1 DMA, CC1, CSC, AB, TMI blocks) | chips:COVERAGE.md:196@b807987 | UNCLASSIFIED |
| Octane PCI module | three-slot PCI card cage for Octane and Octane2 | chips:COVERAGE.md:132@b807987 | UNCLASSIFIED |
| Onyx | SGI Onyx (Everest; IP19, IP25) | see the IP19 row | PUBLIC (also RESTRICTED) |
| Onyx2 | SGI Onyx2 (IP27, IP31); shares hardware with the Origin 2000 | see the IP27 row | PUBLIC (also SHIPPED, RESTRICTED) |
| Onyx4 | SGI Onyx4 UltimateVision (Chimera with Voyager graphics) | see "Origin 3000, ..." in the table of other names for this kind | PUBLIC |
| Onyx 300 | SGI Onyx 300 (IP45) | see the IP45 row | PUBLIC |
| Onyx 350 | SGI Onyx 350 (Chimera, IP53 or IP59) | see "Origin 3000, ..." in the table of other names for this kind | PUBLIC |
| Onyx 3000 | SGI Onyx 3000 (IP35) | see "Origin 3000, ..." in the table of other names for this kind | PUBLIC |
| Origin 200 | SGI Origin 200 (IP29); the codename is Speedo | see the IP29 row | PUBLIC (also RESTRICTED) |
| Origin 300 | SGI Origin 300 (IP45); the codename is Speedo2 | see "Origin 3000, ..." in the table of other names for this kind | PUBLIC |
| Origin 350 | SGI Origin 350 (Chimera, IP53 or IP59) | see "Origin 3000, ..." in the table of other names for this kind | PUBLIC |
| Origin 2000 | SGI Origin 2000 (IP27, IP31); the codename is Lego | see the IP27 row | PUBLIC (also SHIPPED, RESTRICTED) |
| Origin 3000 | SGI Origin 3000 family (IP35; Origin 3400 and 3800 models) | see "Origin 3000, ..." in the table of other names for this kind | PUBLIC |
| Origin 3000, 3400, 3800, 3900, 350, 300; Onyx 3000, 350, 4; Tezro; Fuel; Altix 3000, 3300, 3700, 350, 3700 Bx2; Silicon Graphics Prism | the retail names that appear in the L1 and in SGI's release notes; the L1 carries "O3400 series" and "O3800 series" security-readiness commands | firmware 6.5.30/l1.bin@144660<br>firmware 6.5.30/l1.bin@144715<br>SGI 007-4576-003, -006, -007, -009 | PUBLIC |
| Origin 3400 | SGI Origin 3400 (IP35) | see "Origin 3000, ..." in the table of other names for this kind | PUBLIC |
| Origin 3800 | SGI Origin 3800 (IP35) | see "Origin 3000, ..." in the table of other names for this kind | PUBLIC |
| Origin 3900 | SGI Origin 3900 (IP53, Cx-brick) | see "Origin 3000, ..." in the table of other names for this kind | PUBLIC |
| Personal IRIS | Personal IRIS 4D/2x and 4D/3x workstations | see the Eclipse row | PUBLIC |
| Power Challenge | SGI Power Challenge (R8000, IP21) | see the IP21 row | PUBLIC (also RESTRICTED) |
| POWER CHALLENGE M | SGI POWER CHALLENGE M (R8000 on the Indigo2 chassis, IP26) | see the IP26 row | PUBLIC (also SHIPPED, RESTRICTED) |
| Power Indigo2 | SGI Power Indigo2 (R8000, IP26) | see the IP26 row | PUBLIC (also SHIPPED, RESTRICTED) |
| Power Onyx | SGI Power Onyx (R8000, IP21) | see the IP21 row | PUBLIC (also RESTRICTED) |
| Power Series | SGI Power Series 4D multiprocessor machines (Diehard single tower, Twin Tower, Predator rack) | see the Diehard row | PUBLIC |
| Presenter | hinv "Presenter adapter board and display"<br>Indy Presenter adapter and panel | irix-media 6.5.30/sbin/hinv@52056<br>irix-657m-src (`sys/invent.h`, line 570) | SHIPPED (also RESTRICTED) |
| Prism XL | large Silicon Graphics Prism, codename Mojo | see the Mojo row | PUBLIC |
| Professional IRIS | Professional IRIS twin-tower 4D workstations | see the Twin Tower row | PUBLIC |
| RASC | (?) FPGA module glue for Altix 350, 3700 and 4700 (candidate); unsure whether it is the bitstream behind TIOCX<br>(?) SGI RASC User's Guide 007-4718-007 (FPGA module); listed by the chips repository, not read Note: which board the guide covers is not checked | SGI 007-4718-007<br>chips:COVERAGE.md:158@b807987 | PUBLIC (also UNCLASSIFIED); mapping unsure |
| RE | RealityEngine graphics (ucode directory RE, holds the GE10 prom) Note: sure for RealityEngine; unsure that the ucode dir is the same board | irix-media 6.5-base:usr/gfx/ucode/RE/GE10prom.u<br>irix-657m-src (`sys/invent.h`, line 314) | SHIPPED (also RESTRICTED) |
| Reality | (?) hinv "Graphics board: Reality" (RealityEngine on an IR2-class path) | irix-media 6.5.30/sbin/hinv@58768 | SHIPPED; mapping unsure |
| SD-ANAVID | hinv "SD-ANAVID Standard Definition Analog Video" | irix-media 6.5.30/sbin/hinv@53112 | SHIPPED |
| SD-DIGVID | hinv "SD-DIGVID Standard Definition Digital Video" | irix-media 6.5.30/sbin/hinv@53256 | SHIPPED |
| SGI 1200 | SGI 1200 server (Lightning) | see the Lightning row | PUBLIC |
| SGI 1400 | SGI 1400 server (CloudBurst) | see the CloudBurst row | PUBLIC |
| Silicon Graphics Prism | Silicon Graphics Prism (Itanium 2; IP57) | see "Origin 3000, ..." in the table of other names for this kind | PUBLIC |
| Sirius | hinv line "Sirius video"<br>(?) Onyx RE and RE2 video VME board, ASIC or board unsure | irix-media 6.5.30/sbin/hinv@54120<br>chips:COVERAGE.md:198@b807987 | SHIPPED (also UNCLASSIFIED) |
| SkyWriter | (?) SGI market name used with VGXT ("Skywriter and VGXT" launched with a terrain demo); chart lists VGXT/SKY under Stapuft Note: Skywriter is a product name in public posts; its link to the VGXT/SKY board rests on the chart | usenet <3E743774.1040600@inet.hr> (2003-03-16) | PUBLIC; mapping unsure |
| Solid Impact | SGI OCTANE Channel Option guide: Solid IMPACT is an MGRAS population (also written SI)<br>hinv prints "Solid Impact" for the IMPACT graphics board population<br>(?) Lowest Impact variant, one GE11 and one RE4, Indigo2 and Octane Note: Variant label from a product table; codename status not established | SGI 007-3546-001<br>irix-media 6.5.30:sbin/hinv@58904<br>gr4:AGENTS.md:20@433bc0c | PUBLIC (also SHIPPED, UNCLASSIFIED) |
| Starter | (?) market name written "Starter/Light" for the Indigo Entry option (LG1) Note: single post that calls itself a first draft; "Starter Video" is also a MAKEDEV section, see the options table | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| Tezro | topology script variable f="Tezro" for an Origin 350-class node with serial prefix P Note: retail name; the same script prints RackTezro | irix-media 6.5.30:usr/sbin/topology@3605 | SHIPPED |
| UltimateVision | Onyx4 graphics system name (codename Voyager) | see the Voyager row | PUBLIC (also SHIPPED) |
| Visual Workstation 230 | SGI Visual Workstation 230 (Vulcan) | see the Vulcan row | PUBLIC |
| Visual Workstation 320 | SGI Visual Workstation 320 (Hugh) | see the Hugh row | PUBLIC |
| Visual Workstation 540 | SGI Visual Workstation 540 (Borg) | see the Borg row | PUBLIC |
| VPro | VPro / Odyssey graphics family (V6, V8, V10, V12)<br>OpenBSD: "SGI VPro (aka Odyssey) Graphics Card"<br>Usenet answer: "Odyssey == VPro, the Octane 2/Fuel/Tezro boards - V6, V8, V10 and V12" | openbsd-sgi:sys/arch/sgi/xbow/odyssey.c:19@2df91d80c104<br>usenet <ca74qb$9o6$1@pump1.york.ac.uk> (Lewis Saunders, comp.sys.sgi.graphics, 2004-06-09)<br>chips:COVERAGE.md:190@b807987 | PUBLIC (also UNCLASSIFIED) |
| XT-DIGVID | hinv "XT-DIGVID Multi-standard Digital Video" | irix-media 6.5.30/sbin/hinv@53336 | SHIPPED |
| XTHD | KLCONFIG KLTYPE_XTHD, the XT-HDTV video option<br>XIO XT-HDTV video option | linux:arch/mips/include/asm/sn/klconfig.h:401@db2ddb871435<br>irix-657m-src (`sys/invent.h`, line 504) | PUBLIC (also RESTRICTED) |

### Board or designator

Names that hinv, gfxinfo, a PROM table or the L1 print for a board, option, controller or part, and the directory and tag names that go with them. They label parts; they are not project names.

| Name | What it names | Sources | Exposure |
|---|---|---|---|
| BaseIO | Origin 200 and 2000 base I/O board (IOC3 and a third-party ISP1040); the IP30 and IP35 base I/O boards share the name<br>hinv "Origin 200 base I/O, module %s slot %d" | irix-media 6.5.30:sbin/hinv@54848<br>chips:COVERAGE.md:135@b807987 | SHIPPED (also UNCLASSIFIED) |
| CG2 | composite video and genlock board | irix-657m-src (`sys/invent.h`, line 308) | RESTRICTED |
| CMC | CMC Ethernet board | irix-657m-src (`sys/invent.h`, line 418) | RESTRICTED |
| CRM | CRIME subgroup tag; base model of CRIME<br>ucode directory CRM | irix-media 6.5-base:usr/gfx/ucode/CRM/accum.mex<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 154)<br>irix-657m-src (`sys/invent.h`, line 388) | SHIPPED (also RESTRICTED) |
| DCD | O2 dual channel option board | irix-657m-src (`sys/invent.h`, line 573) | RESTRICTED |
| ELSC | IP27 module controller, host-visible side (later L1)<br>MMSC firmware message "Attempt to set ELSC password failed" | firmware 6.5.30/mmscfw.bin@114932<br>chips:COVERAGE.md:130@b807987 | PUBLIC (also UNCLASSIFIED) |
| ev1 | hinv driver tag for Indy and Indigo2 video "(ev1)" | irix-media 6.5.30/sbin/hinv@54080 | SHIPPED |
| EVO | EVO Personal Video option | irix-657m-src (`sys/invent.h`, line 503) | RESTRICTED |
| GR1 | (?) board name printed by gfxinfo for Eclipse G and TG graphics Note: single post that calls itself a first draft<br>alias of ECLIPSE in product defs | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-657m-src (IRIX product build definitions, line 5) | PUBLIC (also RESTRICTED) |
| GR2 | (?) board name printed by gfxinfo for Express XS and XS24 Note: single post that calls itself a first draft<br>hinv "Graphics board: GR2"<br>alias of EXPRESS in product defs<br>ucode directory name (EXPRESS ucode) | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-media 6.5.30/sbin/hinv@59400<br>irix-media 6.5-base:usr/gfx/ucode/GR2/vof/30hz.u<br>irix-657m-src (IRIX product build definitions, line 2)<br>irix-657m-src (IRIX product build definitions, line 5) | PUBLIC (also SHIPPED, RESTRICTED) |
| GR2-Elan | (?) board name printed by gfxinfo for Express Elan Note: single post that calls itself a first draft | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| GR2-XZ | (?) board name printed by gfxinfo for Express XZ Note: single post that calls itself a first draft | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| GR2EV | (?) arch directories IP19GR2EV and IP21GR2EV Note: GR2 on Everest, as the suffix EV suggests; not stated | irix-media 6.5-base:usr/gfx/arch/IP19GR2EV/libGL.so | SHIPPED; mapping unsure |
| GR2SH | (?) arch directory IP25GR2SH Note: SH suffix not explained | irix-media 6.5-base:usr/gfx/arch/IP25GR2SH/libGL.so | SHIPPED; mapping unsure |
| GR3 | hinv "Graphics board: GR3"<br>GR3 board (GR2 bit) | irix-media 6.5.30/sbin/hinv@59328<br>irix-657m-src (`sys/invent.h`, line 349) | SHIPPED (also RESTRICTED) |
| GR3-Elan | (?) board name printed by gfxinfo for Express XZ on Indy and Indigo2 Note: single post that calls itself a first draft | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| GR4 | Mardi Gras graphics (aka GR4) | irix-657m-src (IRIX product build definitions, line 18)<br>irix-657m-src (IRIX product build definitions, line 18) | RESTRICTED |
| GR5 | hinv "Graphics board: GR5"<br>GR3 board with 4 GEs (hinv prints GR5-XZ) | irix-media 6.5.30/sbin/hinv@59352<br>irix-media 6.5-base:usr/gfx/arch/IP30GR5/libGL.so<br>irix-657m-src (`sys/invent.h`, line 352) | SHIPPED (also RESTRICTED) |
| GSNA | (?) GSN type name in the IO7 PROM table | firmware 6.5.30/io7prom.bin@1002768 | SHIPPED; mapping unsure |
| GSNB | (?) GSN type name in the IO7 PROM table | firmware 6.5.30/io7prom.bin@1002776 | SHIPPED; mapping unsure |
| GT | (?) board name printed by gfxinfo for Clover2 GT Note: single post that calls itself a first draft<br>GT graphics device class (INV_GMDEV) | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-657m-src (`sys/invent.h`, line 307) | PUBLIC (also RESTRICTED) |
| GTR | GIO-bus token ring board | irix-657m-src (`sys/invent.h`, line 428) | RESTRICTED |
| GTX | (?) board name printed by gfxinfo for Clover2 GTX Note: single post that calls itself a first draft | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| GU1 | hinv "Graphics board: GU1"<br>GU1 board | irix-media 6.5.30/sbin/hinv@59376<br>irix-657m-src (`sys/invent.h`, line 350) | SHIPPED (also RESTRICTED) |
| GU1-Extreme | (?) board name printed by gfxinfo for Extreme graphics Note: single post that calls itself a first draft | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| HEART_BRIDGE | direct-connect diags directory (heart and bridge) | irix-657m-src (standalone diagnostic source (HEART-to-Bridge tests)) | RESTRICTED |
| HIPPI-Serial | (?) HIO / HIPPI-Serial and FDDI adapters of the Challenge IO4<br>hinv "HIPPI-Serial adapter" | irix-media 6.5.30:sbin/hinv@57096<br>chips:COVERAGE.md:102@b807987 | SHIPPED (also UNCLASSIFIED) |
| ICO | IMPACT channel option board | irix-657m-src (`sys/invent.h`, line 572) | RESTRICTED |
| INTERFACE, IO9, ODYSSEY, RISER, NODE, SNOWBALL, IO DGHTR, PS 1, PS 2 | the EEPROM devices the L1 registers for the Origin 350 server and Tezro tower profiles | sysco:software/firmware/l1/ip53-eeprom-record-tables-1.44.0.md:42-45@a716f7f | SHIPPED |
| IO4 | hinv: "IO4 revision 1", "No working IO4 is present"<br>EVEREST I/O board | irix-media 6.5.30:sbin/hinv@54712<br>irix-657m-src (standalone diagnostic source (IO4 notes))<br>irix-657m-src (Device Driver Programmer's Guide, chapter 6, line 16) | SHIPPED (also RESTRICTED) |
| IO6 | Origin200 IO6 board | linux:arch/mips/include/asm/sn/klconfig.h:725@db2ddb871435<br>firmware 6.5-base/io6prom.img<br>irix-657m-src (Device Driver Programmer's Guide, chapter 6, line 175) | PUBLIC (also SHIPPED, RESTRICTED) |
| IO7 | (?) IO7 PROM for the IP35 I/O board Note: unsure (file name and banner only) | firmware 6.5.30/io7prom.bin | SHIPPED; mapping unsure |
| IO9 | (?) IO9 SVF image Note: unsure (file name only) | firmware 6.5.30/io9.svf | SHIPPED; mapping unsure |
| IO10 | (?) IO board in the SN0 slot map Note: unsure (slot-map label only)<br>(?) IO10 SVF image Note: unsure (file name only) | firmware 6.5.30/io10.svf<br>irix-657m-src (SN0 kernel slot code, line 55) | SHIPPED (also RESTRICTED); mapping unsure |
| IP4G | graphics subgroup tag in the machine table for the IP4 board with CLOVER1 graphics (4D/60G, 4D/70G and 4D/80G); neighbours IP4GT (CLOVER2) and IP5GT (4D/1xxGT) | irix-657m-src (IRIX machine-type table, line 96) | RESTRICTED |
| IP35 4CPU TREX (P1), IP35 PIMM R12KS 8MB 400MHZ, SN1 ROUTER, IO GENERAL P1, IO PCI 12 SLOT, MIDPLANE XIO, GE14-2, GE14-4, GE16-4, ASSY KTOWN2, NULL BOARD | the replaceable parts the Scan Tools guide lists per Origin 3000 brick: C-brick node and PIMM, R-brick router, I-brick I/O, P-brick PCI, X-brick midplane, G-brick GE boards and Ktown2, N-brick null boards | SGI 108-0263-004 Table 2-3 (printed pp.2-19, 2-20) | SHIPPED |
| IP45 4 CPU R14K 500MHZ 2MB, IO8 | the Origin 300 base-module node and its I/O card cage (CARD CAGE ASSY IO8 AND PCI); IO8 names that card cage | SGI 108-0263-004 Table 2-2 (printed p.2-18) | SHIPPED |
| IR | InfiniteReality graphics (INV_IR) | irix-657m-src (`sys/invent.h`, line 318) | RESTRICTED |
| IR2 | InfiniteReality2 graphics | irix-657m-src (`sys/invent.h`, line 320) | RESTRICTED |
| IR2E | InfiniteReality2e graphics | irix-657m-src (`sys/invent.h`, line 322) | RESTRICTED |
| IR3 | InfiniteReality3 graphics | irix-657m-src (`sys/invent.h`, line 324) | RESTRICTED |
| IS2 | (?) SVF image name Note: unsure (file name only) | firmware 6.5.30/is2.svf | SHIPPED; mapping unsure |
| L1 | L1 system controller, host-visible side<br>brick system controller firmware container; prints brick and router messages such as "Brick has been put into Service Mode."<br>L1 system controller firmware Note: sure (controller name) | firmware 6.5.30/l1.bin@157817<br>firmware 6.5.30/l1.bin<br>chips:COVERAGE.md:160@b807987 | PUBLIC (also SHIPPED, UNCLASSIFIED) |
| L2 | (?) L2 controller (Altix 4700 per the controller guide); distinct part unsure<br>banner "SGI L2 Controller ROM 0.01" and "SGI L2 Controller Boot Loader"<br>L2 controller ROM Note: sure (controller name) | firmware 6.5.30/l2.bin@52<br>chips:COVERAGE.md:161@b807987 | PUBLIC (also SHIPPED, UNCLASSIFIED) |
| L3 | (?) L3 controller, named only by an address-type constant<br>(?) L2 recovery text: "Execute the l2recover command on the L3 controller" Note: the L3 controller is named but not described | firmware 6.5.30/l2.bin@23551<br>chips:COVERAGE.md:162@b807987 | PUBLIC (also UNCLASSIFIED); mapping unsure |
| LG1 | (?) board name printed by gfxinfo for Light entry graphics Note: single post that calls itself a first draft<br>hinv "Graphics board: LG1"<br>alias of LIGHT in product defs | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-media 6.5.30/sbin/hinv@59520<br>irix-657m-src (IRIX product build definitions, line 2) | PUBLIC (also SHIPPED, RESTRICTED) |
| LG1MC | (?) board name printed by gfxinfo for Light entry graphics on R4000 Indigo Note: single post that calls itself a first draft | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| Linc | (?) KLCONFIG name for the LINC class of I/O board (DIVO pair uses PCI 10a9:0002 LINC) Note: product not stated by the header | linux:arch/mips/include/asm/sn/klconfig.h:368@db2ddb871435 | PUBLIC; mapping unsure |
| ME | Moosehead internal fast Ethernet interface | irix-6.5.5 (MACE Ethernet driver header, line 2) | RESTRICTED |
| MENET | (?) MENET: KLCONFIG name of the XIO four-port Ethernet board<br>XIO four-port Ethernet option board with no SGI ASIC | linux:arch/mips/include/asm/sn/klconfig.h:360@db2ddb871435<br>chips:COVERAGE.md:201@b807987 | PUBLIC (also UNCLASSIFIED); mapping unsure |
| MG | (?) ucode directory with mgras_ge files Note: unsure (inferred from file names mgras_ge*) | irix-media 6.5-base:usr/gfx/ucode/ge11.bin | SHIPPED; mapping unsure |
| MGRAS | KLCONFIG graphics class KLTYPE_GFX_MGRA, MGRAS graphics on IP27<br>Usenet answer: "MardiGras or MGRAS == Impact in all its various forms, in Indigo2s and Octanes"<br>Impact graphics internal architecture name (Mardi Gras)<br>Mardigras graphics (INV_MGRAS)<br>graphics directory in the shipped gfx tree (usr/gfx/MGRAS/HQ3) | linux:arch/mips/include/asm/sn/klconfig.h:375@db2ddb871435<br>usenet <ca74qb$9o6$1@pump1.york.ac.uk> (Lewis Saunders, comp.sys.sgi.graphics, 2004-06-09)<br>irix-media 6.5-base:usr/gfx/MGRAS/HQ3/ge11dump.HQ3<br>irix-657m-src (`sys/invent.h`, line 317)<br>gr4:AGENTS.md:3@433bc0c | PUBLIC (also SHIPPED, RESTRICTED, UNCLASSIFIED) |
| mgv | hinv driver tag "IMPACT Video (mgv)" | irix-media 6.5.30/sbin/hinv@53728 | SHIPPED |
| MMSC | console prompt "MMSC> " and "Entering MMSC mode" printed by the rack controller firmware<br>MMSC controller firmware Note: sure for the name; unsure for the role | firmware 6.5.30/mmscfw.bin@76904<br>firmware 6.5.30/mmscfw.bin@86098 | PUBLIC (also SHIPPED) |
| MSC | (?) Origin 2000 and Onyx2 module controller (MSC) and rack controller (MMSC) Note: unsure whether MSC is an ASIC or a microcontroller board<br>rack controller messages "<<MSC %c COMING ONLINE>>" and "Entering MSC mode" | firmware 6.5.30/mmscfw.bin@112930<br>chips:COVERAGE.md:129@b807987 | PUBLIC (also UNCLASSIFIED) |
| MSCSI | MSCSI: KLCONFIG name of the XIO four-channel SCSI board<br>XIO four-channel SCSI option board with no SGI ASIC | linux:arch/mips/include/asm/sn/klconfig.h:358@db2ddb871435<br>chips:COVERAGE.md:201@b807987 | PUBLIC (also UNCLASSIFIED) |
| MVP | hinv line "Video: MVP unit"<br>Moosehead video ports (video class MVP) | irix-media 6.5.30/sbin/hinv@53848<br>irix-media 6.5-base:var/sysgen/system/mvp.sm<br>irix-657m-src (`sys/invent.h`, line 497) | SHIPPED (also RESTRICTED) |
| NG1 | (?) board name printed by gfxinfo for Newport XL graphics Note: single post that calls itself a first draft<br>Newport subgroup tag (SUBGR) and shipped ucode directory | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-media 6.5-base:usr/gfx/ucode/NG1/vof/1024x768_60.u<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 134) | PUBLIC (also SHIPPED, RESTRICTED) |
| ODSY | Odyssey graphics class (INV_ODSY)<br>shipped ucode directory ODSY (buzz_xform.bin) | irix-media 6.5.30:usr/gfx/ucode/ODSY/buzz_xform.bin<br>irix-657m-src (`sys/invent.h`, line 323) | SHIPPED (also RESTRICTED) |
| Odyssey L1 Expander | (?) string in the IP35 Odyssey driver object Note: role not stated | irix-media 6.5.30:usr/cpu/sysgen/IP35boot/odyssey.a@322313 | SHIPPED; mapping unsure |
| PBAY | (?) power bay image name Note: unsure (file name only) | firmware 6.5.30/pbay.bin | SHIPPED; mapping unsure |
| PEREGRINE | Interphase/SGI 4211 Peregrine FDDI board | irix-657m-src (`sys/invent.h`, line 425) | RESTRICTED |
| PMUX | PALMUX video with PGR graphics | irix-657m-src (`sys/invent.h`, line 499) | RESTRICTED |
| QUADATM | (?) type name in the IO7 PROM table (ATM) | firmware 6.5.30/io7prom.bin@1002808 | SHIPPED; mapping unsure |
| REC | (?) board name printed by gfxinfo for the Venice RealityEngine board set Note: single post that calls itself a first draft | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| RES | (?) arch directory IP25RES Note: not stated; sibling of REV and RET | irix-media 6.5-base:usr/gfx/arch/IP25RES/libGL.so | SHIPPED; mapping unsure |
| RET | (?) arch directory IP21RET Note: not stated; sibling of REV and RES | irix-media 6.5-base:usr/gfx/arch/IP21RET/libGL.so | SHIPPED; mapping unsure |
| REV | (?) board name printed by gfxinfo for RealityEngine2 / VTX Note: single post that calls itself a first draft<br>(?) arch directory IP19REV (RealityEngine2/VTX on IP19, per the REV board name in the chart) | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-media 6.5-base:usr/gfx/arch/IP19REV/libGL.so | PUBLIC (also SHIPPED); mapping unsure |
| SERVER | (?) arch directory SERVER (no graphics hardware, server-side GL) Note: software layer name | irix-media 6.5.30:usr/gfx/arch/SERVER/libGL.so | SHIPPED; mapping unsure |
| SG2 | hinv "Graphics board: SG2", the inventory graphics type INV_PCIGFX ("SG2 graphics"); printed for the Onyx4 UltimateVision ATI boards (PCI vendor 0x1002, devices 0x4e47 and 0x4e67 in a 2021 Onyx4 hinv) and, by the Prism gfxtopology script, for the Prism graphics boards | irix-media 6.5.30/sbin/hinv@58600<br>irix-media 6.5.30:usr/include/sys/invent.h:370<br>library cache sn1sn2/hinv-onyx4-ip59-4cpu-irixnet-thread2263.html (forums.irixnet.org thread 2263)<br>chips:platforms/sn2/prism.md:406@0d2012d1 | SHIPPED |
| SGC | hinv "DVI Capture: SGC"<br>(?) SVF image name Note: unsure (file name only) | irix-media 6.5.30/sbin/hinv@53040<br>firmware 6.5.30/sgc.svf@13 | SHIPPED |
| SHIPPI | (?) type name in the IO7 PROM table (HIPPI) | firmware 6.5.30/io7prom.bin@1002800 | SHIPPED; mapping unsure |
| SKYWR | subgroup for the SKY graphics row; ucode directory in the boot config | irix-657m-src (Diskless Administration Guide, chapter 4, line 177)<br>irix-657m-src (init script configuration messages, line 108)<br>irix-media 6.5.30:etc/init.d/configmsg@4311 | SHIPPED (also RESTRICTED) |
| SN12WS | topology script board name for the workstation integration board (hinv board name WS_INT_53): an IP53 or IP59 node with it is a Tezro | irix-media 6.5.30:usr/sbin/topology@2615<br>irix-media 6.5.30:usr/sbin/topology:88 | SHIPPED |
| SN122U | topology script board name for the 2U integration board (hinv board name 2U_INT_53): with an IP53 or IP59 node it is an Origin 350 or Onyx 350 (RackTezro when the serial starts P); with no CPU it is an MPX | irix-media 6.5.30:usr/sbin/topology@2638<br>irix-media 6.5.30:usr/sbin/topology:98 | SHIPPED |
| SYSCO | (?) name in the L1 and L2 firmware and the RE root name | firmware 6.5.30/l2.bin@23589<br>firmware 6.5.30/l1.bin@6267764 | SHIPPED; mapping unsure |
| TPU | KLCONFIG class KLTYPE_TPU, Tensor Processing Unit XIO board<br>XIO TPU widget 0xc202<br>TPU name in the IO7 PROM table (SN0 TPU slot naming in the kernel source) Note: sure for the name; unsure for the device | linux:arch/mips/include/asm/sn/klconfig.h:369@db2ddb871435<br>openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:43@2df91d80c104<br>firmware 6.5.30/io7prom.bin@1002760<br>irix-657m-src (kernel TPU driver, line 2211) | PUBLIC (also SHIPPED, RESTRICTED) |
| TRAM | IMPACT Rambus texture RAM option | gr4:AGENTS.md:11@433bc0c | UNCLASSIFIED |
| VCAM | (?) Challenge and Power Challenge option, role unknown | chips:COVERAGE.md:111@b807987 | UNCLASSIFIED; mapping unsure |
| VENICE_GE | VENICE GE10 prom banner strings (VENICE_GE, VENICE_DG) | firmware 6.5-base/GE10prom.u@33268 | SHIPPED |
| VGX | (?) board name printed by gfxinfo for Stapuft VGX and VGXT/SKY Note: single post that calls itself a first draft<br>PowerVision graphics | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-657m-src (`sys/invent.h`, line 310) | PUBLIC (also RESTRICTED) |
| VGXT | PowerVision graphics with IMP5s | irix-657m-src (`sys/invent.h`, line 311) | RESTRICTED |
| VIGRA | ViGRA 110 and 210 audio boards | irix-657m-src (`sys/invent.h`, line 482) | RESTRICTED |
| VINO | hinv line "Vino video"<br>video input board (Indy)<br>IP22 video directory<br>shipped sysgen subsystem vino.sm | irix-media 6.5.30/sbin/hinv@54240<br>irix-media 6.5-base:var/sysgen/system/vino.sm<br>irix-657m-src (`sys/invent.h`, line 514)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 140)<br>irix-657m-src (standalone diagnostic source (VINO video tests)) | SHIPPED (also RESTRICTED) |
| VM2 | Express video memory and Z buffer boards | gr2:AGENTS.md:14@b47e9b4 | UNCLASSIFIED |
| VO2 | Sirius video option | irix-657m-src (`sys/invent.h`, line 494) | RESTRICTED |
| VS2 | MultiChannel video option | irix-657m-src (`sys/invent.h`, line 491)<br>irix-media 6.5.30:usr/sbin/vout@469319 | SHIPPED (also RESTRICTED) |
| VTX | RealityEngine VTX variant | irix-657m-src (`sys/invent.h`, line 315) | RESTRICTED |
| Weirdio | KLCONFIG placeholder for an unrecognised I/O board (class 0 of the I/O boards); a PROM prints WEIRDIO for unknown board types too Note: a catch-all name, not a product; the seed name resolves here<br>PROM name for an unrecognised I/O board type 0x70 in the IP35 PROM board-name table Note: catch-all name | linux:arch/mips/include/asm/sn/klconfig.h:354@db2ddb871435<br>firmware 6.5.30/ip35prom.img@561336 | PUBLIC (also SHIPPED) |
| XBOX | expansion box attached to an Origin 200 (Speedo, SN00): it has its own I/O PROM slots and a system controller, XMSC | irix-657m-src (XIO expansion-box diagnostic source (main code), line 4)<br>irix-657m-src (IO6 PROM source (flash command), line 69) | RESTRICTED |
| XGE | (?) arch directory IP22XGE (Indigo2 Express-class graphics variant) | irix-media 6.5-base:usr/gfx/arch/IP22XGE/libGL.so | SHIPPED; mapping unsure |
| XMSC | system controller of the SN0 XBOX, the expansion box attached to an Origin 200; PROM-tree firmware directory "xbox" for a PIC-class controller, the same design family as ELSC | irix-657m-src (XIO expansion-box diagnostic source (main code), line 4)<br>irix-657m-src (XIO expansion-box diagnostic source (header), line 3) | RESTRICTED |
| XPI | GIO-bus FDDI board | irix-657m-src (`sys/invent.h`, line 427) | RESTRICTED |
| RM10 | InfiniteReality raster manager board: graphics main memory and texture memory | SGI 108-0240-002 p.52 (InfiniteReality board list) | SGI document with confidentiality banner |
| DG5 | InfiniteReality display generator board; turns framebuffer pixels into analog RGB or composite video | SGI 108-0240-002 p.52 | SGI document with confidentiality banner |
| BIC | PE-brick port card for the link to a Speedo2 (Origin 300) brick; expansion not given (unsure) | SGI 108-0263-004 p.61 (scan menu: "Connected to Speedo2 via BIC") | SGI document with confidentiality banner; mapping unsure |
| SDTB | test board in the Origin 300 scan tests, run with SPTBs and loopbacks; expansion not given (unsure) | SGI 108-0263-004 p.57 (text: "tests with SDTBs, SPTBs and loopbacks") | SGI document with confidentiality banner; mapping unsure |
| SPTB | test board in the Origin 300 scan tests, run with SDTBs and loopbacks; expansion not given (unsure) | SGI 108-0263-004 p.57 (text: "tests with SDTBs, SPTBs and loopbacks") | SGI document with confidentiality banner; mapping unsure |

### Chip or ASIC

Plain functional names of chips, ASICs and their blocks, taken from drivers, software and published documents. They are part names, not project names. A chip with its own project name, such as Bedrock, is an accepted codename.

| Name | What it names | Sources | Exposure |
|---|---|---|---|
| AV1 / AV2 | (?) O2 video option chip names; no source found Note: origin of the names unknown | chips:COVERAGE.md:181@b807987 | UNCLASSIFIED; mapping unsure |
| BAU | (?) UV hub sub-block (broadcast assist unit); Linux x86 UV BAU code located, not read | chips:COVERAGE.md:165@b807987 | UNCLASSIFIED; mapping unsure |
| Bridge | PCI bridge widget 0xc002<br>PCI bridge, Crosstalk to PCI<br>bridge ASIC level 1 diags<br>bridge name in the IO7 PROM diag run string | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:49@2df91d80c104<br>firmware 6.5.30/io7prom.bin@1006809<br>irix-657m-src (standalone diagnostic source (Bridge tests))<br>chips:COVERAGE.md:123@b807987 | PUBLIC (also SHIPPED, RESTRICTED, UNCLASSIFIED) |
| Bt445 | Newport DAC<br>Newport RAMDAC | netbsd-src:sys/arch/sgimips/gio/newport.c:478@07004b2a9dac<br>newport:AGENTS.md:12@1496704 | PUBLIC (also UNCLASSIFIED) |
| CC | (?) Everest/Challenge memory-bus ASIC, unexpanded Note: expansion not verified<br>hinv diagnostic text: "CPU doesn't get interrupts from CC", "CC bus tag data test failed" (Everest CPU-side ASIC) Note: expansion of CC is not stated | irix-media 6.5.30:sbin/hinv@67384<br>chips:COVERAGE.md:103@b807987 | SHIPPED (also UNCLASSIFIED) |
| CMAP | Newport palette chips | newport:AGENTS.md:12@1496704 | UNCLASSIFIED |
| CRIME | Moosehead on-board CRIME graphics<br>O2 graphics row (SUBGR CRM)<br>stand graphics directory<br>shipped gfx directory (usr/gfx/CRIME/bin/swapbufd) and IP32CRM arch dir | irix-media 6.5-base:usr/gfx/CRIME/bin/swapbufd<br>irix-media 6.5-base:usr/gfx/arch/IP32CRM/libGL.so<br>irix-657m-src (`sys/invent.h`, line 319)<br>irix-657m-src (Diskless Administration Guide, chapter 4, line 154)<br>irix-657m-src (PROM's standalone library source (CRIME graphics initialisation)) | SHIPPED (also RESTRICTED) |
| Crossbow | XBOW crossbar ASIC for Octane XIO, Origin 2000 and Onyx2; XXBOW and PXBOW are siblings<br>OpenBSD xheart register comment "Crossbow (widget 0) error"<br>XBOW crossbar ASIC for Octane XIO, Origin 2000 and Onyx2 | openbsd-sgi:sys/arch/sgi/xbow/xheartreg.h:59@2df91d80c104<br>chips:COVERAGE.md:122@b807987 | PUBLIC (also UNCLASSIFIED) |
| DCD2 | (?) register block that the Odyssey graphics driver loads along with its timing tables ("odsy_LoadDCD2Regs(): Failed to write to DCD2"); the O2 option board DCD is a different part | irix-media 6.5.30:usr/cpu/sysgen/IP30boot/odyssey.a@77568<br>irix-media 6.5.30:usr/cpu/sysgen/IP35boot/odyssey.a@78576 | SHIPPED; mapping unsure |
| DG | InfiniteReality geometry distributor; the InfiniteReality chips are GE, RM, DG | chips:COVERAGE.md:189@b807987 | UNCLASSIFIED |
| EPC | (?) Everest peripheral controller, role unverified<br>hinv diagnostic text "No EPC chip found on master IO4" | irix-media 6.5.30:sbin/hinv@66704<br>chips:COVERAGE.md:108@b807987 | SHIPPED (also UNCLASSIFIED) |
| FCHIP | EVEREST FCHIP TLB and registers | irix-657m-src (Everest F-chip header, line 70) | RESTRICTED |
| FCI | (?) VMEbus and HIO interface ("F / FCI"), expansions not verified | chips:COVERAGE.md:110@b807987 | UNCLASSIFIED; mapping unsure |
| GBE | O2 display back end | linux:arch/mips/sgi-ip32/crime.c:78@db2ddb871435 | PUBLIC |
| GE4 | (?) Clover2 geometry engine (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| GE7 | (?) Express geometry engine (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only<br>Express geometry engine (the Express chips: GE7, RE3, VC1, XMAP5)<br>Express geometry engines (eight of them) in the GR2 register map | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>netbsd-src:sys/arch/sgimips/gio/grtworeg.h:42@07004b2a9dac<br>chips:COVERAGE.md:187@b807987 | PUBLIC (also UNCLASSIFIED) |
| GE8 | (?) RealityEngine geometry engine (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| GE10 | (?) RealityEngine2 geometry engine (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| GE11 | IMPACT geometry engine<br>IMPACT geometry engine, 480 MFLOPS each (product guide)<br>shipped IMPACT microcode and dump files ge11.bin, ge11_revB.bin, ge11_revB_HQ4.bin, ge11dump.HQ3 and ge11dump.HQ4 | irix-media 6.5-base:usr/gfx/ucode/ge11.bin<br>chips:COVERAGE.md:188@b807987<br>gr4:AGENTS.md:12@433bc0c | SHIPPED (also UNCLASSIFIED) |
| GM2 | (?) Clover2 graphics manager (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| GRU | (?) Altix UV global reference unit driver Note: sub-block of the UV hub; not read by the chips repo | linux:drivers/misc/sgi-gru/gru.h:19@db2ddb871435 | PUBLIC; mapping unsure |
| HAL2 | Indy and Indigo2 audio chip<br>(?) Audio chip of Indy and Indigo2 Note: Part name; codename status not checked | netbsd-src:sys/arch/sgimips/hpc/haltwo.c:97@07004b2a9dac<br>linux:CREDITS:974@db2ddb871435 | PUBLIC |
| Heart | Octane system controller widget 0xc001<br>Octane system controller<br>heart ASIC (IP30 memory and interrupt chip)<br>heart name and version note in the IP30 PROM | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:73@2df91d80c104<br>openbsd-sgi:sys/arch/sgi/xbow/xheart.c:93@2df91d80c104<br>firmware 6.5.30/IP30prom.bin@114993<br>irix-657m-src (HEART header, line 4) | PUBLIC (also SHIPPED, RESTRICTED) |
| Hollywood DSP | Indigo audio block attached to HPC, a 56000-family DSP Note: from shipped 6.5.22 developer headers<br>Audio block attached to HPC, a 56000-family DSP in Indigo R3000 and R4000 | chips:COVERAGE.md:89@b807987 | SHIPPED (also UNCLASSIFIED) |
| HPC1 | Indigo peripheral controller (HPC1 and HPC1.5, IP20 on-board)<br>HPC1 (seeq interface) | openbsd-sgi:sys/arch/sgi/hpc/if_sq.c:428@2df91d80c104<br>irix-657m-src (SEEQ Ethernet header, line 4) | PUBLIC (also RESTRICTED) |
| HPC3 | Indy and Indigo2 peripheral controller (GIO64)<br>HPC3 integrated peripheral chip (IP22 and IP26) | openbsd-sgi:sys/arch/sgi/hpc/hpc.c:150@2df91d80c104<br>irix-657m-src (EC2 Ethernet driver, line 594) | PUBLIC (also RESTRICTED) |
| HQ2 | Express command engine (FIFO, microcode sequencer) Note: names come from software and published documents per the gr2 repository<br>Express command engine: "HQ2 ucode" window in the GR2 register map | netbsd-src:sys/arch/sgimips/gio/grtworeg.h:41@07004b2a9dac<br>gr2:AGENTS.md:14@b47e9b4 | PUBLIC (also UNCLASSIFIED) |
| HQ3 | IMPACT command engine; the IMPACT chips are HQ3, HQ4, GE11, RA, RSS, PP, MGRAS Note: IMPACT programmer guides 007-2917-001, 007-3182-003, 007-3278-001 and 007-3301-001 are listed as the public evidence<br>IMPACT DMA engine HQ3 (the OpenBSD driver does not use it)<br>Mardi Gras architecture code 0 (comment says impact) | openbsd-sgi:sys/arch/sgi/dev/impact.c:34@2df91d80c104<br>irix-media 6.5-base:usr/gfx/MGRAS/HQ3/ge11dump.HQ3<br>irix-657m-src (`sys/invent.h`, line 373)<br>chips:COVERAGE.md:188@b807987 | PUBLIC (also SHIPPED, RESTRICTED, UNCLASSIFIED) |
| HQ4 | IMPACT DMA engine HQ4<br>Mardi Gras architecture code 1 (comment says gamera) | openbsd-sgi:sys/arch/sgi/dev/impact.c:34@2df91d80c104<br>irix-657m-src (`sys/invent.h`, line 374) | PUBLIC (also RESTRICTED) |
| Hub | Origin node controller widget 0xc101<br>hinv prints "Hardware hub space supported"<br>IP27 node controller (core, PI, MD, NI and window sub-units)<br>SN0 hub chip (HUB1_WAR and HUB2 defines) | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:79@2df91d80c104<br>irix-media 6.5.30/sbin/hinv@50208<br>irix-657m-src (IRIX product build definitions, line 18)<br>irix-657m-src (IP27 PROM source (self-test definitions), line 50)<br>chips:COVERAGE.md:120@b807987 | PUBLIC (also SHIPPED, RESTRICTED, UNCLASSIFIED) |
| IA / ID | (?) IO4 board ASICs, roles unverified (not the IP30 IOC4) | chips:COVERAGE.md:107@b807987 | UNCLASSIFIED; mapping unsure |
| IMP3 | (?) Stapuft VGX image processor (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| IMP5 | (?) Stapuft VGXT/SKY image processor (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| INT2 | Indigo, Indigo2, Indy interrupt controller (INT3 on later boards) | openbsd-sgi:sys/arch/sgi/localbus/int.c:33@2df91d80c104 | PUBLIC |
| INT3 | (?) interrupt controller (Indigo2 R10K, IP22 variants) Note: whether INT2 and INT3 are one family is open in the chips repo | openbsd-sgi:sys/arch/sgi/localbus/int.c:33@2df91d80c104 | PUBLIC; mapping unsure |
| IOC1 | (?) IP4 and IP6 I/O controller (IOC1/IOC2 chips) Note: NetBSD comment says "IOC1/IOC2 chips on IP4 and ..."<br>IOC1.2 (aka IOC 2) on IP22 boards | netbsd-src:sys/arch/sgimips/ioc/oioc.c:28@07004b2a9dac<br>irix-657m-src (IP22 kernel board code, line 562) | PUBLIC (also RESTRICTED) |
| IOC2 | IP4 and IP20-family I/O controller (IOC1/IOC2) | openbsd-sgi:sys/arch/sgi/hpc/hpc.c:72@2df91d80c104 | PUBLIC |
| IOC3 | base I/O controller (Octane, Origin 200/2000, Origin 300)<br>IOC3 I/O controller (godzilla IOC3 diags)<br>IOC3 name in the IO7 PROM | openbsd-sgi:sys/arch/sgi/conf/GENERIC-IP30:56@2df91d80c104<br>firmware 6.5.30/io7prom.bin@967362<br>irix-657m-src (standalone diagnostic source (IOC3 tests)) | PUBLIC (also SHIPPED, RESTRICTED) |
| IOC4 | IP35 base I/O controller<br>IOC4 I/O controller | openbsd-sgi:sys/arch/sgi/conf/GENERIC-IP27:69@2df91d80c104<br>firmware 6.5.30/IP30prom.bin@642225<br>firmware 6.5.30/io7prom.bin@971449 | PUBLIC (also SHIPPED) |
| MACE | MACE: the O2's I/O ASIC, "the Moosehead system I/O asic" in its specification; its audio and video block is what OpenBSD calls the "Moosehead A/V Board" | SGI O2 MACE specification p.7<br>openbsd-sgi:sys/arch/sgi/dev/mavbreg.h:20@2df91d80c104 | PUBLIC |
| MC | (?) Indy, Indigo2 and Challenge M memory controller Note: Linux asm/sgi/mc.h names it<br>Linux mc.h: "Definitions for SGI Memory Controller" (Indy and Indigo2) | linux:arch/mips/include/asm/sgi/mc.h:6@db2ddb871435<br>chips:COVERAGE.md:84@b807987 | PUBLIC (also UNCLASSIFIED); mapping unsure |
| MC3 | hinv diagnostic text "A bus error occurred during MC3 config"<br>EVEREST memory controller (MC3 readme) | irix-media 6.5.30:sbin/hinv@66140<br>irix-657m-src (standalone diagnostic source (MC3 notes)) | SHIPPED (also RESTRICTED) |
| PIC | PCI bridge widget 0xd102<br>PCI interface chip, "key components of the IX-brick architecture" Note: not Xbridge, which is a different chip (007-4365-002 p.10) | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:56@2df91d80c104<br>SGI 007-4377-001 p.67 | PUBLIC |
| PP1 | IMPACT pixel processor, two per raster engine on High IMPACT<br>(?) IMPACT register named IMPACTSR_XMAP_PP1SELECT in the OpenBSD driver Note: only a register name; the pixel-processor reading comes from the gr4 repository | openbsd-sgi:sys/arch/sgi/dev/impact.c:338@2df91d80c104<br>gr4:AGENTS.md:13@433bc0c | PUBLIC (also UNCLASSIFIED) |
| PXBow | widget 0xd100 (PXBOW) | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:34@2df91d80c104 | PUBLIC |
| R12KS | the CPU label on the Origin 3000 PIMM FRU and in the PROM label "SN1  R12KS"; the S is not expanded by any source | SGI 108-0263-004 Table 2-3<br>firmware 6.5.30/ip35prom.img@517512 | SHIPPED; mapping unsure |
| RA | (?) IMPACT chip named in the audit; role not identified Note: RA and RSS were not identified by the audit | chips:COVERAGE.md:188@b807987 | UNCLASSIFIED; mapping unsure |
| RAD | RAD PCI chip (audio class)<br>godzilla RAD directory and sgirad PROM driver name | firmware 6.5.30/io7prom.bin@1053536<br>irix-657m-src (`sys/invent.h`, line 486)<br>irix-657m-src (standalone diagnostic source (RAD tests)) | SHIPPED (also RESTRICTED) |
| RAD1 | RAD1 PCI chip (driver directory)<br>stand graphics RAD1 directory | irix-657m-src (kernel RAD1 driver, line 232)<br>irix-657m-src (PROM's standalone library source (RAD1 graphics initialisation)) | RESTRICTED |
| RE3 | (?) Express raster engine (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only<br>Express raster engine<br>Express raster engine registers | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>openbsd-sgi:sys/arch/sgi/gio/grtworeg.h:54@2df91d80c104<br>gr2:AGENTS.md:14@b47e9b4 | PUBLIC (also UNCLASSIFIED) |
| REX | Light (LG1) raster engine ("Light's REX chip") | netbsd-src:sys/arch/sgimips/gio/light.c:41@07004b2a9dac | PUBLIC |
| REX1 | LG1 (Indigo Entry) raster engine | newport:AGENTS.md:11@1496704 | UNCLASSIFIED |
| REX3 | Newport raster engine<br>Newport graphics chip | openbsd-sgi:sys/arch/sgi/gio/newportreg.h:33@2df91d80c104<br>irix-657m-src (standalone diagnostic source (REX3 pattern test), line 57) | PUBLIC (also RESTRICTED) |
| RM | InfiniteReality raster manager | chips:COVERAGE.md:189@b807987 | UNCLASSIFIED |
| RM1 | (?) Clover2 raster manager (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| RM4 | (?) RealityEngine raster manager (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| RM5 | (?) RealityEngine2 raster manager (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| RSS | (?) IMPACT chip named in the audit; role not identified | chips:COVERAGE.md:188@b807987 | UNCLASSIFIED; mapping unsure |
| RV2 | (?) Clover2 raster unit (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| S1 | (?) Challenge SCSI controller (the name S1 is also used for MACE audio and serial DMA channels) | chips:COVERAGE.md:109@b807987 | UNCLASSIFIED; mapping unsure |
| SCIP | hinv "SCIP/WD33C95A" SCSI controller name | irix-media 6.5.30:sbin/hinv@63200 | SHIPPED |
| SHUB | SN2 node controller (SHub 1 and SHub 2)<br>(?) super hub name in the L1 and SN PROM images Note: unsure (name only) | linux-sn2:arch/ia64/sn/kernel/setup.c:688@641358e48ce9<br>firmware 6.5.30/l1.bin@152319<br>firmware snprom-10.54/shub1snprom.bin@1787029<br>firmware snprom-10.54/shub2snprom.bin@1931549 | PUBLIC (also SHIPPED) |
| SHub 1 | SN2 node controller, first generation (Altix 330, 350, 3300, 3700 Bx2, Prism)<br>linux-sn2 comment: "WAR addresses for SHUB 1" | linux-sn2:arch/ia64/sn/kernel/setup.c:688@641358e48ce9<br>chips:COVERAGE.md:151@b807987 | PUBLIC (also UNCLASSIFIED) |
| SHub 2 | SN2 node controller, second generation (Altix 4700, 450)<br>linux-sn2: BTE_SHUB2_ERROR error decoding for SHub 2 | linux-sn2:arch/ia64/include/asm/sn/bte.h:174@641358e48ce9<br>chips:COVERAGE.md:152@b807987 | PUBLIC (also UNCLASSIFIED) |
| SNAC | the IP33 (SN1 prototype) node controller blocks PI, CMD, IO, NI and LB (snacpi, snaccmd, snacio, snacni, snaclb headers, built only for IP33), before Bedrock; that SNAC is the chip name is inferred | irix-657m-src (SN1 SNAC header, line 14) | RESTRICTED; mapping unsure |
| SNC | (?) register block name in the SN1 local-block header ("Reset the SNC"); one comment, no description | irix-657m-src (SN1 SNAC register header, line 43) | RESTRICTED; mapping unsure |
| TCC | TFP cache controller of the R8000: the name exists on IP26, with registers at TCC_BASE ("Base of TCC registers") and a design memo that treats the TCC as one of the Teton ASICs<br>(?) its exact function is inferred from TCC_LINESIZE ("IP26 GCache line size") and a kernel comment that the TCC is an asynchronous boundary to the TFP | irix-media 6.5-base:usr/include/sys/IP26.h:55<br>irix-657m-src (IP26 kernel board code, line 4028)<br>irix-657m-src (IP26 PROM source (TCC design note), line 21)<br>chips:COVERAGE.md:92@b807987 | SHIPPED (also RESTRICTED, UNCLASSIFIED) |
| TE1 | IMPACT texture engine (Texture Engine TE1) | gr4:AGENTS.md:11@433bc0c | UNCLASSIFIED |
| TIO | NUMAlink I/O node ASIC (Altix generation I/O nodes)<br>linux-sn2 TIOCX driver message "Found TIO at nasid" | linux-sn2:arch/ia64/sn/kernel/tiocx.c:512@641358e48ce9<br>chips:COVERAGE.md:153@b807987 | PUBLIC (also UNCLASSIFIED) |
| TIO:CA | TIO AGP bridge widget 0xe020 | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:68@2df91d80c104 | PUBLIC |
| TIO:CP | TIO PCI-X bridge widgets 0xe000 and 0xe010 | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:66@2df91d80c104 | PUBLIC |
| TIOCA | TIO AGP bridge | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:68@2df91d80c104 | PUBLIC |
| TIOCE | TIO PCI Express bridge | linux-sn2:arch/ia64/sn/kernel/io_common.c:529@641358e48ce9 | PUBLIC |
| TIOCP | (?) TIO PCI-X bridge | linux-sn2:arch/ia64/sn/kernel/io_common.c:529@641358e48ce9 | PUBLIC; mapping unsure |
| UV hub | Altix UV hub ("SGI UV architectural definitions")<br>Altix UV hub family UV1 to UV5 | linux:arch/x86/include/asm/uv/uv_hub.h:6@db2ddb871435<br>chips:COVERAGE.md:164@b807987 | PUBLIC (also UNCLASSIFIED) |
| VC1 | Express video timing, cursor and display ID chip<br>Express video controller registers | netbsd-src:sys/arch/sgimips/gio/grtworeg.h:46@07004b2a9dac<br>gr2:AGENTS.md:14@b47e9b4 | PUBLIC (also UNCLASSIFIED) |
| VC2 | Newport video controller | openbsd-sgi:sys/arch/sgi/gio/newportreg.h:184@2df91d80c104 | PUBLIC |
| VICE | O2 video imaging and compression engine | linux:arch/mips/sgi-ip32/crime.c:76@db2ddb871435 | PUBLIC |
| XBOW | Crossbow widget, part 0x0000<br>crossbow ASIC (SN0 xbow.h; shared with SpeedRacer)<br>xbow name in the IP30 PROM<br>xbow name in the IO7 PROM | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:32@2df91d80c104<br>firmware 6.5.30/IP30prom.bin@629168<br>firmware 6.5.30/io7prom.bin@988872<br>irix-657m-src (SN XBow header, line 18)<br>irix-657m-src (standalone diagnostic source (XBow tests)) | PUBLIC (also SHIPPED, RESTRICTED) |
| Xbow ASIC | hinv prints "Xbow ASIC: Revision" | irix-media 6.5.30/sbin/hinv@50296 | SHIPPED |
| XBridge | PCI bridge widget 0xd002<br>Origin 300 I/O bridge<br>Origin 300/3000 I/O bridge<br>(?) XBridge name in L1 firmware Note: unsure (string only) | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:50@2df91d80c104<br>SGI 007-4365-002 p.10<br>firmware 6.5.30/l1.bin@294194<br>chips:COVERAGE.md:141@b807987 | PUBLIC (also SHIPPED, UNCLASSIFIED) |
| XG | (?) InfiniteReality host-interface block (names from the software) Note: a block name, not a retail part | kona:AGENTS.md:13@1b1d2df | SHIPPED; mapping unsure |
| XMAP5 | Express window and colour mapper<br>Express window mapper (five of them) | netbsd-src:sys/arch/sgimips/gio/grtworeg.h:52@07004b2a9dac<br>gr2:AGENTS.md:14@b47e9b4 | PUBLIC (also UNCLASSIFIED) |
| XMAP9 | Newport mode and overlay mapper | openbsd-sgi:sys/arch/sgi/gio/newportreg.h:230@2df91d80c104 | PUBLIC |
| XXBow | widget 0xd000 (XXBOW) | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:33@2df91d80c104 | PUBLIC |
| junkbus | the hub ASIC in the C-brick; also the L1 command and link protocol that replaced the "bedrock" command (the Bedrock link is implied, not stated) | SGI 007-3938-001 p.71 (text: "the word Junkbus refers to the hub ASIC in the C-brick")<br>SGI 007-4364-008 p.10 (command renamed in L1 1.12.3) | PUBLIC; mapping unsure |

### Bus or interconnect

Bus, link and interconnect names.

| Name | What it names | Sources | Exposure |
|---|---|---|---|
| CrayLink | Origin 2000 router ("CrayLink"; the router and metarouter), later called NUMAlink | chips:COVERAGE.md:121@b807987 | UNCLASSIFIED |
| Crosstalk | XIO link protocol, widgets and fabric (also written XTalk)<br>Linux xtalk.h: "platform-independent crosstalk interface, derived from IRIX" | linux:arch/mips/include/asm/xtalk/xtalk.h:6@db2ddb871435<br>chips:COVERAGE.md:126@b807987 | PUBLIC (also UNCLASSIFIED) |
| EBUS | (?) EVEREST EBUS (interrupt bus) Note: unsure (directory name only) | irix-657m-src (standalone diagnostic source (Everest EBus tests)) | RESTRICTED; mapping unsure |
| GIO | GIO and GIO64 bus (Indigo, Indy, Indigo2, Challenge M)<br>SGI GIO bus (IP12 IP20 IP22 IP30 era) | linux:arch/mips/include/asm/sgi/gio.h:6@db2ddb871435<br>irix-657m-src (GIO headers)<br>chips:COVERAGE.md:87@b807987 | PUBLIC (also RESTRICTED, UNCLASSIFIED) |
| HIO | (?) HIO and HIO+ mezzanine bus of the IO4 | chips:COVERAGE.md:102@b807987 | UNCLASSIFIED; mapping unsure |
| NUMAlink 3 | SN1 and Origin 3000 router generation, R-brick router (Origin 3000, Onyx 3000, Altix 3300 and 3700) | chips:COVERAGE.md:148@b807987 | UNCLASSIFIED |
| NUMAlink 4 | (?) Altix 350, 330, 3700 Bx2, 4700 and 450 router (NL4) | firmware 6.5.30/l1.bin@398942<br>chips:COVERAGE.md:149@b807987 | SHIPPED; mapping unsure |
| NUMAlink 5, 6, 7 | (?) UV-generation routers; nothing held | chips:COVERAGE.md:150@b807987 | UNCLASSIFIED; mapping unsure |
| PBUS | Indy and Indigo2 peripheral bus behind HPC3<br>OpenBSD hpcreg.h: HPC3 "DMA registers for PBus" channels 0 to 7 | openbsd-sgi:sys/arch/sgi/hpc/hpcreg.h:89@2df91d80c104<br>chips:COVERAGE.md:88@b807987 | PUBLIC (also UNCLASSIFIED) |
| TIOCX | (?) TIO FPGA-port bus glue (SA, Athena, Daytona boards) Note: a glue layer, not a chip | linux-sn2:arch/ia64/sn/kernel/tiocx.c:23@641358e48ce9 | PUBLIC; mapping unsure |
| XTALK | SGI crosstalk bus (IP27 and IP30) | irix-657m-src (Crosstalk headers) | RESTRICTED |
| Crosstown2 | Origin 3000 cabled XIO link; the Xbridge port that takes it is a Crosstown2 port | SGI 108-0240-002 p.40 (Xbridge text: "receives packets from a Crosstown2 port")<br>en.wikipedia.org/wiki/SGI_Origin_3000 ("Crosstown2 cables") | PUBLIC (also SGI document with confidentiality banner) |
| CrayLink2 | Origin 3000 interconnection network; the Bedrock patent also calls it CrayLink2 | US6751698B1 (patent): "sometimes called CrayLink2"<br>en.wikipedia.org/wiki/Silicon_Graphics ("NUMAlink (originally marketed as CrayLink)") | PUBLIC |
| SN1Net | SN1 router network, and the Bedrock port that attaches to it | US6751698B1 (patent): "an interface to SN1 (SN1Net) Router Network" | PUBLIC |

### Brick type

L1 brick-type labels and brick names. The letter tables under L1 brick types give each letter.

| Name | What it names | Sources | Exposure |
|---|---|---|---|
| 2UPX | L1 prints "2UPX" (type E); the IRIX host folds E to PX. SGI update guides name the same hardware "PX2U brick" (007-4576-005 bug 893529), "2UPX bricks" (007-4576-011 bug 929252), "Origin 350 expansion bricks" (007-4576-009) and "0350 pcix expansion brick" (007-4576-012 bug 933473); inferred that type E is the Origin 350 PCI-X expansion brick | firmware 6.5.30/l1.bin@398828<br>SGI 007-4576-005, 007-4576-009, 007-4576-011, 007-4576-012 (L1 Firmware, Bugs Addressed)<br>irix-media 6.5.30:usr/cpu/sysgen/IP35boot/l1_command.o (letter fold, per sysco personalities.md:91) | PUBLIC; mapping unsure |
| 1932 Chassis | (?) L1 prints "1932 Chassis" (type ,); the IP63 and IP69 C-brick labels carry the same chassis name; product not stated by the firmware | firmware 6.5.30/l1.bin@4206904 | PUBLIC; mapping unsure |
| 1955 Chassis | (?) L1 prints "1955 Chassis" (type }); product not stated by the firmware | firmware 6.5.30/l1.bin@9812017 | PUBLIC; mapping unsure |
| 191010 Chassis | (?) L1 prints "191010 Chassis" (type .); product not stated by the firmware | firmware 6.5.30/l1.bin@9811963 | PUBLIC; mapping unsure |
| C-brick | Origin 3000 and Onyx 3000 compute brick Note: brick letter in the L1 firmware tables | SGI 007-4311-002<br>irix-media 6.5.30:usr/cpu/sysgen/IP35boot/l1_command.o@29048 | PUBLIC (also SHIPPED) |
| CG Voyager | L1 brick type V: Onyx4 graphics brick without a node | see the L1 brick-type table, letter V | see that table |
| CGBRICK | brick type name in the IO7 PROM table; IRIX calls the same brick type CGbrick (the AGP graphics brick of the Onyx4 UltimateVision, which holds the ATI boards) | firmware 6.5.30/io7prom.bin@1002744<br>irix-media 6.5.30:usr/cpu/sysgen/IP35boot/kernel.o@279200<br>irix-media 6.5.30:usr/gfx/gfxtopology:74 | SHIPPED |
| CGN Voyager | L1 brick type 0: Onyx4 graphics brick with its own node board | see the L1 brick-type table, letter 0 | see that table |
| CGNbrick | topology script: an IP53 or IP59 node together with a CGbrick is a CGN node, the graphics brick with its node board enabled (L1 type 0, "CGN Voyager"; retail G2N-brick, inferred) | irix-media 6.5.30:usr/sbin/topology@4426<br>irix-media 6.5.30:usr/sbin/topology:123<br>firmware 6.5.30/l1.bin@398844 | SHIPPED |
| Chimera Blade | L1 brick type 8: graphics blade; no SGI text names it | see the L1 brick-type table, letter 8 | see that table |
| Chimera Server | L1 brick type 7: Origin 350 server brick, also the compute module of Onyx 350 and Onyx4 hosts | see the L1 brick-type table, letter 7 | see that table |
| Chimera WS | L1 brick type 9: Tezro tower workstation | see the L1 brick-type table, letter 9 | see that table |
| CR-brick | Altix 3700 Bx2 compute brick (Vortix); no L1 letter of its own | see the L1 brick-type table, letter CR-brick | see that table |
| Cx-brick | Origin 3900 compute brick, one to four IP53 node boards behind an internal router<br>(?) its L1 personality is type 6, "C (Twister)": four IP53 or IP59 node blocks plus a router | SGI 007-4653-001 pp.46-47<br>SGI 007-4572-001 p.3<br>firmware 6.5.30/l1.bin@398763 | PUBLIC (also SHIPPED) |
| D-brick | Fibre Channel disk enclosure Note: brick letter in the L1 firmware tables | SGI 007-4264-002 p.128 | PUBLIC |
| G2-brick | Onyx4 graphics brick without a node (L1 type V, "CG Voyager") | see the L1 brick-type table, letter V | see that table |
| G2N-brick | Onyx4 graphics brick with its own node board (L1 type 0, "CGN Voyager") | see the L1 brick-type table, letter 0 | see that table |
| G-brick | Onyx 3000 brick holding one or two InfiniteReality pipes | SGI Onyx 3000 graphics guide 007-4264-002 | PUBLIC |
| I-brick | base I/O brick Note: brick letter in the L1 firmware tables<br>(?) brick or widget type name in the IO7 PROM table Note: unsure (name in a list, role not stated) | SGI Origin 3000 System Architecture 108-0240-002<br>firmware 6.5.30/io7prom.bin@993050 | PUBLIC (also SHIPPED) |
| IA | L1_BRICKTYPE_IA, brick letter k | linux-sn2:arch/ia64/include/asm/sn/l1.h:34@641358e48ce9 | PUBLIC |
| IOBRICK_XBOW | (?) IO brick with xbow in the IO7 PROM table | firmware 6.5.30/io7prom.bin@1002632 | SHIPPED; mapping unsure |
| IX-brick | PIC-based I/O brick Note: brick letter in the L1 firmware tables<br>(?) brick type name in the IO7 PROM table | SGI 007-4604-001<br>firmware 6.5.30/io7prom.bin@1002736<br>irix-media 6.5.30:usr/cpu/sysgen/IP35boot/l1_command.o@29056 | PUBLIC (also SHIPPED) |
| M-brick | processorless node: an Altix processor brick without its processors, or the Origin 3900 node with memory-only SuperPIMMs; no L1 letter | see the L1 brick-type table, letter M-brick | see that table |
| Meta router | KLCONFIG KLTYPE_META_ROUTER (the Origin 2000 metarouter)<br>(?) router type name in the IO7 PROM table | linux:arch/mips/include/asm/sn/klconfig.h:381@db2ddb871435<br>firmware 6.5.30/io7prom.bin@1002600 | PUBLIC (also SHIPPED) |
| N-brick | Onyx 3000 routing brick Note: brick letter in the L1 firmware tables<br>(?) brick type name in the IO7 PROM table | SGI N-brick guide 007-4424-001<br>firmware 6.5.30/io7prom.bin@1002712<br>irix-media 6.5.30:usr/cpu/sysgen/IP35boot/l1_command.o@29032 | PUBLIC (also SHIPPED) |
| NL4 Snooper | L1 brick type S: NUMAlink 4 snooper; role not stated | see the L1 brick-type table, letter S | see that table |
| NL4R | (?) L1 prints "NL4R", the NUMAlink 4 router brick, and "NL4 Snooper" | firmware 6.5.30/l1.bin@398942 | PUBLIC; mapping unsure |
| Opus IP65 | L1 brick type H: SHub 2 board; product not stated | see the L1 brick-type table, letter H | see that table |
| Opus TIO | (?) L1_BRICKTYPE_OPUS_TIO, brick letter f | linux-sn2:arch/ia64/include/asm/sn/l1.h:23@641358e48ce9 | PUBLIC; mapping unsure |
| P-brick | PCI expansion brick Note: brick letter in the L1 firmware tables<br>(?) brick type name in the IO7 PROM table | SGI 108-0240-002 pp.2-30 to 2-33<br>firmware 6.5.30/io7prom.bin@1002696<br>irix-media 6.5.30:usr/cpu/sysgen/IP35boot/l1_command.o@29064 | PUBLIC (also SHIPPED) |
| PA | L1_BRICKTYPE_PA, brick letter j | linux-sn2:arch/ia64/include/asm/sn/l1.h:33@641358e48ce9 | PUBLIC |
| PE-brick | Origin 300 PCI expansion module (L1 letter %) | see the L1 brick-type table, letter % | see that table |
| PEBRICK | (?) brick type name in the IO7 PROM table | firmware 6.5.30/io7prom.bin@1002720 | SHIPPED; mapping unsure |
| PX-brick | PIC-based I/O brick with twelve slots Note: brick letter in the L1 firmware tables<br>(?) brick type name in the IO7 PROM table | SGI 007-4605-001<br>firmware 6.5.30/io7prom.bin@1002728<br>irix-media 6.5.30:usr/cpu/sysgen/IP35boot/l1_command.o@29072 | PUBLIC (also SHIPPED) |
| Quad Dense Router | (?) L1 prints "Quad Dense Router" (type -); product not stated by the firmware | firmware 6.5.30/l1.bin@9811906 | PUBLIC; mapping unsure |
| R-brick | Origin 3400/3800 router brick Note: brick letter in the L1 firmware tables | SGI 007-4311-002 pp.36,55<br>irix-media 6.5.30:usr/cpu/sysgen/IP35boot/l1_command.o@29024 | PUBLIC (also SHIPPED) |
| Rackmount WS | L1 prints "Rackmount WS" (type Q), a Chimera-family personality of the same hardware as "Chimera Blade" (IRIX type SN12_RWS); the L1 command "make rmws" turns a ChiBlade into a Rackmounted Workstation (l1.bin@2067199)<br>the topology script names an Origin 350-class node with a serial number starting P "RackTezro"; SGI update guide 007-4576-006 says the pimm command now works on the "O350 Rack-Mounted Workstation"; inferred that type Q is the rack-mounted Tezro (Origin 350 rack-mounted workstation) | firmware 6.5.30/l1.bin@398815<br>firmware 6.5.30/l1.bin@2067206<br>irix-media 6.5.30:usr/include/sys/SN/SN1/IP35.h:231<br>irix-media 6.5.30:usr/sbin/topology:93<br>SGI 007-4576-006 (L1 Firmware, Changed Commands, pimm) | PUBLIC (also SHIPPED) |
| REPEATER_ROUTER | (?) router type name in the IO7 PROM table | firmware 6.5.30/io7prom.bin@1002616 | SHIPPED; mapping unsure |
| SA | (?) L1_BRICKTYPE_SA, brick letter ^ (TIO test card in the controller firmware) | linux-sn2:arch/ia64/include/asm/sn/l1.h:32@641358e48ce9 | PUBLIC; mapping unsure |
| TIO Test Card | (?) L1 prints "TIO Test Card" (type ^), the SA brick letter; product not stated by the firmware | firmware 6.5.30/l1.bin@398917 | PUBLIC; mapping unsure |
| V-brick | Onyx 3000 InfinitePerformance brick holding one or two VPro V12 pipes | SGI Onyx 3000 graphics guide 007-4264-002 | PUBLIC |
| X2-brick | L1 brick type Y, printed "X2"; product not named | see the L1 brick-type table, letter Y | see that table |
| X-brick | XIO expansion brick Note: brick letter in the L1 firmware tables<br>(?) brick type name in the IO7 PROM table | SGI 108-0240-002 pp.2-30 to 2-33<br>firmware 6.5.30/io7prom.bin@1002704<br>irix-media 6.5.30:usr/cpu/sysgen/IP35boot/kernel.o@279160 | PUBLIC (also SHIPPED) |
| SC-brick | Altix compute brick, 3U, two processor nodes of two processors each | SGI 007-4520-007 p.16 (section "Compute/Processor Node (SC-brick)") | PUBLIC |

### Software or release

Software projects and release lines that are not codenames.

| Name | What it names | Sources | Exposure |
|---|---|---|---|
| Cosmo3D | SGI scene-graph toolkit (Cosmo3D/Optimizer), named with OpenGL++ and Inventor | usenet <3810991F.D117157A@ExpertCity.com> (SGI source, 1999) | PUBLIC |
| IRIX | SGI's UNIX operating system | see the Cypress row | PUBLIC (also RESTRICTED) |
| IRIX 4.0 | IRIX release 4.0 (Cypress) | see the Cypress row | PUBLIC (also RESTRICTED) |
| IRIX 5.0 | IRIX release 5.0 (Sherwood) | see the Sherwood row | PUBLIC (also SHIPPED, RESTRICTED) |
| IRIX 6.4 | IRIX release 6.4 (Ficus line) | see the FICUS row | RESTRICTED |
| IRIX 6.5 | IRIX release 6.5 (Kudzu line) | see the Kudzu row | RESTRICTED (also UNCLASSIFIED) |
| IRIX 6.5.22 | IRIX 6.5.22, a 6.5 release read in the kudzu repository | see the Kudzu row | RESTRICTED (also UNCLASSIFIED) |
| IRIX 6.5.30 | IRIX 6.5.30, a 6.5 release read in the kudzu repository and on the overlay discs | see the Kudzu row | RESTRICTED (also UNCLASSIFIED) |

### Other nomenclature

Short names the topology script and the L1 print, initials, and a part label. They are neither products nor parts.

| Name | What it names | Sources | Exposure |
|---|---|---|---|
| ChiServ, ChiWS, ChiBlade, ChiE, RMWS, CG, CGN | the L1's own names for the Chimera types 7, 9, 8, E, Q, V and 0 ("ChiServ Type set" and the like); ChiE is read as the E brick (SGI notes call it "e-bricks"), inferred | firmware 6.5.30/l1.bin@2361645<br>firmware 6.5.30/l1.bin@2361712<br>firmware 6.5.30/l1.bin@2361734<br>firmware 6.5.30/l1.bin@2361775<br>SGI 007-4576-009 (bug 917154) | SHIPPED (also PUBLIC) |
| MPX | (?) topology script name for IP53/59_0CPU plus a 2U brick | irix-media 6.5.30:usr/sbin/topology@3901 | SHIPPED; mapping unsure |
| O3K, O3900, O350, O300, O200, O2K, Fuel, PE, M, MPX, Tezro, RackTezro, CGN | what the shipped topology script prints for a node: IP35 is O3K, IP34 Fuel, IP45 and IP39 O300, IP31 and IP27 O2K, IP29 O200, an IP53 or IP59 node alone is O3900, with WS_INT_53 Tezro, with 2U_INT_53 O350 (RackTezro when the serial starts P), with no CPUs M (MPX with 2U_INT_53), with a CGbrick CGN | irix-media 6.5.30:usr/sbin/topology:70-98,101-102,122-145 | SHIPPED |
| PIXR | the shared power inlet and harness set of the P, I, X and R bricks ("PIXR P1 Inlet L1 to Fans Harness") | SGI 108-xxxx-PR2 p.1-4 | SHIPPED |
| R2300 | 4D/60 (R2300 ?) | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| RackTezro | topology script name for an O350 with serial number prefix P | irix-media 6.5.30:usr/sbin/topology@3766 | SHIPPED |
| Twister.c, ChiServ.c, ChiWS.c, IP5359.c, IP35.c, Kcar.c, NL3R.c, PE.c, Asterix.c | the compiled-in source file names of the ColdFire L1 modules for each brick family (not on the list: file and state names, not nomenclature) | firmware 6.5.30/l1.bin@2347646, @2361831, @2368862, @285520, @360396, @304700, @1265078, @1284957 | SHIPPED |
| TWISTER_UNINITIALIZED, CHIWS_UNINITIALIZED, CHISERV_UNINITIALIZED | the L1's "not yet initialised" state names for the three multi-node and Chimera modules (not on the list: file and state names, not nomenclature) | firmware 6.5.30/l1.bin@384978 | SHIPPED |

## Conflicts and unsure mappings

Each entry below was rechecked against more sources after the first list was made. A conclusion carries a label:
established, inferred or still unresolved. **Observed** and **software expectation** are as in [AGENTS.md](../AGENTS.md), and so are **approximation** and **unknown**. "Open" says what would settle what remains. Entries without a label
(Eclipse, Speedo and IP30, Ultra and Newpress, Hollywood, Ktown) were not rechecked and stand as first recorded.
The tables mark unsure rows with "(?)". Nothing here is settled by preference.

**Asterix, FUEL and SPIKE (IP34).** Established: Asterix is the SGI-internal codename of the Fuel workstation (IP34 board,
IP35-family node, node class 0x4000, IRIX runtime name SN11). Fuel is the retail name, not a codename. The shipped
`IP35.h` (line 126) and `bdrkhspecregs_next.h` (line 41) carry the name and the class bit; OpenBSD labels the same class
value; the IP35 PROM prints "Asterix R14K" for it; the L1 carries the unit name `Asterix.c` and a sensor label "Asterix
CPU", which an SGI engineer's Usenet post also quotes; and the IP35 kernel carries "ASTERIX_PIMM0_scache_data". SPIKE is not
an SGI name: `fuel-ip34-prom-spike-16m.bin` is the stock IP35 PROM 6.210 payload (1,476,264 bytes) followed by 0xFF padding
to 16 MiB, made for a local experiment. It is not an IP34 PROM, and the word appears in no firmware image, IRIX source or
RE repository as a codename. Open: nothing. The kudzu, crime, cobalt, newport and gr2 repositories were not searched for
the word; a hit there would not change the Fuel mapping.

**Teton and Teuton (IP26, Power Indigo2 R8000).** Established: Teton is the SGI spelling. It names the IP26 CPU module (R8000,
TFP) for the Indigo2 chassis, used in the Power Indigo2 and the POWER CHALLENGE M. Sources: IRIX `kcommondefs` and the
`IP26prom` Makefile, the shipped IP26 header (`TETON_BEV`, `TETON_GERROR`), strings in the shipped IP26 `ide` and `symmon`
binaries, and two Usenet posts by an SGI engineer ("most people (here) call the IP26 the teton, or IP26"; "Teton was the r8k
Indigo2"). The shipped IP26 PROM images carry no codename. Teuton occurs in no SGI source and no shipped binary. It entered
NetBSD `README.IPn` in a reformat commit of 2002-05-14, replacing `("Teton")`, which that file had carried since
2000-06-16; `machtype.h` has always said Teton. That Teuton is a slip and not a second name is inferred: the author's reason
is not recorded, and that the Wiki copied NetBSD is also inferred. This is one name with one misspelling, not two products.
The Diskless book line once cited for Teton (`ch04.sgm:226`) does not contain the word; it only maps the Power Indigo2 to
IP26. Open: what Teton abbreviates; no source says.

**IP26 in the MIB table.** Inferred: the `mib.txt` line that describes IP26 as "190/195 MHz R10K" is a copy of the IP25 line,
not a second product. IP26 is the R8000 Power Indigo2 board, established by the product defs (CPUARCH TFP), the Diskless
table, the shipped IP26 header, IP26 kernel objects compiled for `r8000`, the PROM strings "SGI-IP26" and "MIPS-R8000", and
SGI manual 108-0130-001. The MIB gives the same text to three consecutive entries (ip25, ip26, ip27), numbers its entries
differently from the kernel's inventory ids, and no code reads it. An IP28 kernel can run on an IP26-revision base board in
a non-customer pairing, but the board type it then reports is IP28. Who typed the line is not known.

**Eclipse.** The Wiki and NetBSD name the Personal IRIS 4D/2x (IP6, IP10) Eclipse. IRIX source and the 1996 Usenet chart
use Eclipse for the GR1 graphics option (VGR2, G, TG) of 4D/20 to 4D/35. One word, two products; the graphics board
shipped in the Eclipse systems, but no source says that is why they share the name.

**Twister, Chimera, IP53 and IP59.** Established: Twister and Chimera are two different system families that share one node
board; they are not one product with two names. Chimera is IRIX's SN12: the Origin 350, Onyx 350, Onyx4 and Tezro, shown by
five independent sources (the `topology` script, the sgistuff code-name table, 2003 launch press, OpenBSD and the L1 names).
It is a family of L1 types: 7 Server, 8 Blade, 9 WS, Q Rackmount WS, 0 CGN Voyager. Twister is the Origin 3900 Cx-brick:
L1 brick type 6, unit `Twister.c`, four node blocks and a router. That reading is inferred: no source says it in words, and
no Cx-brick hinv or L1 reply is held. The board is shared: the shipped `IP35.h` says the IP53 board "is used in chimera and
twister systems", and `bdrkhspecregs_next.h` makes node class 0x2 the IP53 class (established; this upgrades the earlier
inferred grade). The IP35 PROM's "Twister" label and OpenBSD's "Chimera" comment therefore sit on one class value and label a
system, not a board; the class cannot tell a Cx-brick from a 2U or workstation brick. The Wiki gives IP53 and IP59 as
Chimera including the Origin 3900; it keys by board and is overbroad. The dates fit: the Cx-brick addendum 007-4572-001 is
from 2002 and the Origin 350, Tezro and Origin 3900 guides from 2003. Open: whether IP59 reports class 0x2 (one read of node
register bits 15:12 on an IP59 board, or a PROM trace of the label, would settle it); what the word Twister means (no SGI
text defines it); a Cx-brick hinv or L1 capture would lift Twister = Cx-brick to established. "Twister" is also the National
PHY's twisted-pair loopback port in O2 Ethernet test code; that is a different thing (see the not-accepted table).

**Gemini.** Established: two unrelated products share one word. The L1 brick type B, printed "Gemini", is a node with a TIO AGP
riser, one IP57 node, two TIO ASICs, ImageSync and twelve DIMM slots, served by the ARM Linux L1 packages from IRIX 6.5.27
(late 2004). The Altix ICE X twin blade (IP-115, two Xeon E5 nodes) is "called Gemini internally and the IP-115 in the SGI
product catalog" (The Register, 2011-11-14); ICE X blades use a BMC, not an L1, and arrived about seven years later.
Inferred: the L1 Gemini is the Silicon Graphics Prism node (AGP slots, twelve DIMMs and ImageSync match the Prism deskside);
the name Prism is in no firmware string. Open: a Prism node-board EEPROM or `l1cmd` capture that prints "Gemini", or a Prism
service guide that lists the brick as Gemini; whether the Prism rackmount modules are also type B.

**Lego and Kego.** Established: Lego is SGI's internal name for the Origin 2000 system family (SN0). The other readings are the
platform name used as an adjective: "Lego XTOWN" (board 030-1280-001), "Lego HIPPI-Serial card", "Lego PCI FDDI", "Lego
Multi-Module System Controller". No chip or single board is named Lego. Sources: IRIX source, the figure and book names in the
shipped Origin and Onyx2 manuals, an SGI engineer's post listing "moosehead ... or lego" among past code names, and the
platform contrast with Speedo and Speedracer in the GRIO code. SGI's own parts catalog HMM-408-B and VME option guide
108-0177-001 name both Crosstown boards (030-0846-001 "O2K Crosstown (Xtown) Adapter", 030-1280-001 "O2K Crosstown B (Xtown)
Adapter", the host-side VME XIO board), so neither part number is unknown; the "LEGO XTOWN" silkscreen is read from one
third-party photo of a Rev B board. Kego is established as the Onyx2 Deskside Workstation (model CMN A015): IRIX node class
0x50, a Crossbow table with one graphics slot and two node slots, a null router, midplane 030-1066-002 "PCA MIDPLANE KEGO"
(assembly 013-1839-001). The derivation "Kona plus Lego" is the Wiki's alone (inferred, consistent with the hardware).
Whether the rack Onyx2 is also called Kego is not settled: the rack guide reuses two Kego figure files, but the slot class
and parts catalog name only the deskside. Open: IP31 under Lego rests on the Wiki IP table alone; "Lego Media Board" in dealer
posts has no part number; whether SGI used Lego for the Onyx2 as a whole (inferred from the shared hardware).

**Speedo and IP30.** The Wiki and the component list give Speedo as the Origin 200 (IP29). IRIX 6.5.5 source calls
Speedo a motherboard whose IOC3 drives the HUB LED pin, which makes it a HUB-based IP29 board, not IP30. Speedracer is
IP30.

**Moosehead.** Established: Moosehead is SGI's project and chassis name for the whole O2 (IP32), not the CRIME board or the A/V
board. The Hardware Developer Handbook 2.0 glossary says "Internal name for O2" and its chassis table lists Moosehead with
the graphics name CRM and the CPU board IP32 as separate names; the O2 Owner's Guide calls the machine "the Moosehead
workstation"; the MACE, CRIME, GBE and VICE specifications describe those chips as parts of Moosehead. Every use that looks
like a board name is the name as a prefix ("Moosehead's on-board CRIME graphics", "Moosehead A/V Board", "Moosehead PS/2
Controller"). The linux-mips inventory-header hit is a verbatim copy of the IRIX comment, not a second source. The name
predates mid-1994 (the CRIME specification cites a dated "Moosehead System Architecture"). Open: nothing that bears on the
mapping; whether the optional A/V card ever had a silkscreen name of its own is unchecked.

**Arsenic.** Established: one display back end design carries the name, not two unrelated products. On the O2 it is the second
revision of the GBE (chip ID 2; the original GBE is ID 1). On the Visual Workstation 320 and 540 it is the display back end
at 0xd0000000, a register-for-register match of the GBE with the same identity word (0x666). Inferred: the Visual Workstation
part is GBE revision 2 or later, because the Linux GBE header marks the `config` and `bist` registers "only GBE revision 2
and later" and the Visual Workstation block has both. The Tech Monitor article body (1999-01-05) was read and says Arsenic
"handles generating the display signal". Open: whether the two are the same die or stepping; a read of the low nibble of
`ctrlstat` on a real 320 or 540, or a PROM or NT driver path that tests it, would settle it (a hardware read needs the
repository owner's approval). The O2 video rules compute with a 20 MHz PLL reference where Linux uses 27 MHz for revision 2;
that mismatch is unexplained and touches the O2 side only.

**Terminator, Eveready, Predator.** Established: these are chassis names, not CPU-board names, so a board number does not
select one. Eveready is the Everest deskside chassis (CHALLENGE L, Onyx deskside); Terminator is the Everest rackmount chassis
(CHALLENGE XL, Onyx rack); Terminator 2 or T2 is the CHALLENGEvault disk rack that serves both; Predator is the POWER Series
rackmount chassis ("POWER Center") that the Everest rack replaced, with IP5, IP7, IP9 and IP15 boards. The sources are
SGI manuals 108-7039-020 (the "Multiname Terms" table), 108-7040-040, 108-7047-040 and 108-0109-004, the system-controller
firmware (one image, panel type E or T) and a test-lab machine list that puts IP19 in both Eveready and Terminator chassis.
The IP21 and IP25 upgrades "connect to the existing CHALLENGE and Onyx backplanes", so they sit in both chassis. The Wiki IP
table (IP25 = Terminator, IP21 = Predator) is contradicted; its own code-name table agrees with the manuals. Open: which IP21
or IP25 configuration shipped in which chassis; a Site Preparation Guide configuration table or a price list would settle it.

**Voyager.** Established: one product family under several layers of name. Voyager is SGI's name for the Onyx4 UltimateVision
graphics system: the ATI FireGL X1 and X2 (R300, R350) board family, the IRIX graphics-board tag `VOYAGER` and library set
`IP35VOYAGER`, and the build tree. The L1 prints "CG Voyager" (type V) and "CGN Voyager" (type 0) for the brick that carries
those boards, which IRIX and the PROM call CGbrick; the Linux `L1_BRICKTYPE_CHI_CG` (letter v) is the same type in lower
case (the L1 table matches the Linux header letter for letter; Linux lowercases the reply). A 2004 Usenet answer ties the
name to "Ultimate Vision (the ATI FireGL stuff in Onyx4)"; the "Voyager == No idea" post is from the same thread. Inferred
(strong): CG Voyager is the G2-brick (node board disabled) and CGN Voyager the G2N-brick (node board enabled); "N" is node,
established by the `topology` script, and "CG" is read as Chimera graphics. Unrelated to the Onyx 3000 V-brick. Open: an L1
`brick` capture from a real G2 or G2N; what the node-disabled strap is physically; whether the Prism graphics module reports
type V.

**Vortix.** The L1 `C (Vortix)` type (`@`, bitstream `l1io_vortix.rbf`) is the only family that sets up four IP57 nodes, two
NL4 routers and eight processors. Inferred (strong): it is the Altix 3700 Bx2 CR-brick. SGI's System Controller Software 1.8
notes add "initial support for the SGI Altix 3000 Bx2 brick", the NUMAlink 4 router brick and the IP59 node; the 1.9 notes
add "Vortix brick support" to the FRU utility in the release whose `fru *` line fully supports "Altix 3700 Bx2 and NUMAlink 4
router bricks"; the 1.10 notes fix a lost DIMM slot on Vortix. No document says Vortix and Bx2 in one statement. Open: an L1
`config` or hinv capture from a Bx2 CR-brick printing `C (Vortix)`, or any SGI text that names both; whether the Prism
Extreme's CR-brick reports the same letter.

**Jedi.** Still unresolved. The Wiki's "never produced next generation of the 1600SW" is its only source. No SGI source names
it: not in either IRIX source tree, any shipped kernel, PROM, L1, L2 or MMSC image or the IRIX media, and not in the RE
repositories searched or on the public web. The 1600SW and its O2 adapter carry the codename 7of9 in IRIX source, and the
product SGI shipped after it was the F180 (2001). Two unrelated things carry the word: JEDI, the SGI and Lucas Digital/ILM
alliance since 1994 (a program, not hardware), and the Cray J90 (code-named Jedi during development, announced 1994; seen in
secondary sources only). The Wiki line could be a conflation with one of them (inferred possibility, not evidence). Open: a
primary SGI source (a roadmap, a PROM or driver string, a product brief) that pairs the name with a flat panel.

**Ultra, Newpress and Stapuft (narrowed by public sources).** The restricted source marks ULTRA and NEWPRESS unsure
(NEWPRESS looked like a typo of NEWPORT). A 1996 Usenet chart shows both are real graphics code names: Ultra for Extreme
(GU1-Extreme) and Newpress for Indigo2 Extreme plus XL. The chart is a single post that calls itself a first draft.
Stapuft is the attested spelling of the VGX and VGXT/SKY code name; the seed spelling Starpuft occurs nowhere.

**Bali, Newton and Mirage.** Bali: established as an unreleased graphics architecture hosted on SN0. Its product defs
(`GFXBOARD=BALI`), GL command-interface headers (dated 1996-12 to 1997-12) and kernel headers exist in the IRIX graphics tree;
it has no driver, no inventory id and no shipped library, so no hardware that ran IRIX 6.5 used it. The "(aka ?)" in its
product defs is an unfilled template slot (sibling files fill it, for example Kona "aka HILO"). Reported only: that it was
the cancelled next generation after InfiniteReality, from one anonymous 2024 public comment; plausible against the header
dates, not shown by a document. Newton: established as a build and inventory tag for NEWPORT graphics on an IP22 Indy with
the R5000 (Triton) CPU (`SUBGR=NEWTON`, `INV_NEWTON`, shipped arch `IP22XGE32`); the invent comment and the Diskless table do
not disagree, since one names the CPU and the other the product. It is not a separate graphics chip. Mirage: established
as a name in the VENICE (RealityEngine family) tree: the default command-processor microcode variant, the JTAG driver for the
Everest-attached interface, and a 1993 Everest PROM credit; the configuration lines naming a `mirage_probe` are commented out
and no such function exists. That Mirage is RealityEngine2 is reported by one community table only. Open: Bali's marketing
name and cancellation date (an SGI roadmap or Bali design document would settle them); what hardware difference Newton
encodes (the shipped IP22XGE libraries against IP22NG1 could show it); which RealityEngine generation Mirage is (the
MIRAGEdefs and RAGEdefs files are listed in censuses but not held).

**Hollywood and Hollywood Light.** Hollywood is the Indigo R3000 (IP12) in the Wiki, NetBSD and Usenet; IRIX source also uses
it for the HPC-1 board and a status LED in the Indigo. "Hollywood light" occurs in one Ethernet driver comment; the
product is not stated.

**Ktown, Xtown, Crosstown.** SGI's own manuals disagree: the rack guide 007-3457-005 separates Xtown (compute-module side)
from Ktown (graphics-module side), while 007-3439-002 p.73 calls the XIO-slot board "the Crosstown (KTOWN) conversion
board". Crosstown2 and Xtown2 label the same port in 007-4264-001 and 007-4377-001.

**Sherwood and Cypress.** Established: Cypress is the IRIX 4.0 release (COFF era, 1991) and Sherwood the IRIX 5.0 release (SVR4,
ELF, 1993). A 1991 post quotes "cypress, aka IRIX 4.0" in an SGI engineer's reply, SGI staff discuss "Sherwood" as the release
after 4.0.5 in 1993, and an IRIX build comment sets a Cypress system (COFF) against a Sherwood target (ELF). The name Sherwood
outlived the release as a build tree and account name: check-ins by user `sherwood` appear in the 6.5.7 tree, and the string
`sherwood-root` is in the Kona ARM1 banner and the RealityEngine GE ucode banner. Inferred: the tree name was inherited and
never renamed; no source says so. A `sherwood-root` string is therefore not evidence of IRIX 5.0. Open: nothing for the
release names; why an ELF machine-type label reads "MIPS (Cypress Proto)" is not explained anywhere read.


**SN1, SN10, SN11, SN12 and SN2 (the family names).** Established: SN1 is the platform generation name of the Bedrock machines
(Origin 3000, Onyx 3000, Origin 300, Fuel, Origin 350, Onyx 350, Onyx4, Tezro), SN0 that of the Hub machines (Origin 2000, Onyx2,
Origin 200) and SN2 that of the Altix machines. The shipped `gfxtopology` script sets the architecture to SN1 for an Onyx 3000 and
for an Onyx4 CG brick and to SN0 for an Onyx2; the L1 prints "SGI SN1 L1 Controller" at start in every ColdFire package; the IP35
PROM prints "SN1  R12KS" for the Origin 3000 node class; SGI's IRIX 6.5.30 release notes call faults "on SN1". SN10, SN11 and SN12
are the IRIX run-time names for the Origin 300 (Speedo2), Fuel (Asterix) and Chimera subfamilies inside SN1, selected by node class
bits 15:12 (0x8, 0x4) and by the L1 Chimera type. No source defines the letters "SN". The IP33 "BEAST" product (the SN1 prototype with SNAC blocks) also carries the name. Open: whether SN10 to SN12
appear in any SGI document other than the shipped IP35 header.

**IP39.** Unresolved. The name sits in the IO7 PROM and IP35 kernel board-name lists beside IP45, IP34, IP53 and IP59, and the
shipped topology script maps a hinv board named IP39 to the Origin 300 short name, the same as IP45. The chips page
`devices/crosstalk/host-ends.md` calls IP39 the Onyx 4 board but cites no source, and two held Onyx4 hinv captures show an IP53 or IP59 node
instead (the 2021 Onyx4 capture shows IP59_4CPU). Open: one hinv line from an IP39 board; the topology mapping is a software expectation only.

**The Chimera L1 types by product.** Established: type 9 is the Tezro tower (board record WS_INT_53, 12 of 12 held Tezro hinv
captures; SGI's update guides say "Chimera desktop workstation"); type 7 is the Origin 350 server brick (2U_INT_53; the guides say
"Chimera server" and "Origin 350 expansion and server bricks"); Onyx 350 and Onyx4 compute modules carry the same 2U board. Inferred:
type Q is the rack-mounted Tezro (the L1 command "make rmws" and the guides' "O350 Rack-Mounted Workstation"); type E is the Origin 350
PCI-X expansion brick (the guides' "PX2U", "2UPX" and "0350 pcix expansion brick"); types V and 0 are the Onyx4 CG and CGN graphics bricks,
which the Onyx4 guide calls G2- and G2N-bricks. Unknown: type 8, "Chimera Blade". Its PROM banner "SN12 Graphics Blade." was captured on an
Onyx 350 graphics module, a community page says the Onyx and Tezro graphics machines were the "blades", and a Linux patch names 8 the
Onyx 350, but no SGI text defines it, and the L1's type-3 reply reports a cached 8 as 7 when its subtype routine returns 4 (sysco `brick-request-handlers.md:35`). Open: an L1 `brick` reply from a
graphics-equipped 2U brick.

**Twister, the SGI update guides.** The L1 update guides add independent SGI text to the Twister reading: Twister is a brick with several
IP53 nodes that partitions, whose I/O bricks hang off it (007-4576-003), and IP53 nodes are named in "Origin 3900 and Origin 350 bricks"
(007-4576-006). Only the Origin 3900 has a multi-node IP53 brick, so Twister is the Origin 3900 brick: inferred, strong. Still
open: no text says Twister is the Cx-brick, and none says what the word means.

**Altix 350, Altix 3700 Bx2 and Prism.** No codename was found for the Altix 3000 itself (IP41; the L1 type is just "C (IP41)") or
for the Altix 3700 as a whole. The L1 family names are the only names: Opus (Altix 350, inferred), Vortix (Altix 3700 Bx2 CR-brick,
inferred strong), Gemini (Prism node, inferred), Dorado (unknown). SGI's update guide 007-4576-007 pairs "OPus war handling by the L1"
with "Removed all SHUB L1 WAR handling for the SGI Altix 350 bricks" in one release, the same kind of adjacency as the Vortix evidence.
The wiki's "Mojo" is the Prism XL, one source.

**TREX.** Established: TREX is the MIPS R12000 processor's name (an early batch of TREX chips reported the wrong FPU revision; the
R12000 performance-counter code applies to "all trex CPUs"; the Octane clock table lists TREX and TREX shrink parts). It reaches the
Origin 3000 through the node board FRU name "IP35 4CPU TREX (P1)" and a C-brick harness "C TREX INT MB", so the C-brick node board
has no codename of its own in anything held; the name belongs to its processors. The Bedrock processor-interface header's "TRex+"
is the same family; which part the plus is (R12000A or R14000) is not stated.

## Searched and not accepted as SGI names

Names the search turned up that are not SGI names, or that no source supports. Third-party names and local labels are here too. Each says why. The recheck of the
restricted and unclassified rows moved the first seven rows below here from the accepted tables. It also dropped a
chips-repo row that listed an Everest memory-bus ASIC set (CC, A, D, EPC) whose role its page marks as unverified.

22 names.

| Name | What it names | IP or part | Sources | Exposure |
|---|---|---|---|---|
| EPICURUS | the only use is "report bugs to Epicurus" in the usage text of an IP30 debug tool: a contact, not the name of a product, board or chip | IP30 | irix-657m-src (standalone diagnostic source (IP30 register tool), line 75) | not accepted (RESTRICTED source) |
| SABLE | only a build flag (ifdef SABLE) in the SN0 flash tool and a directory under the IP30 PROM tree; the source does not say what it names | IP30, SN0 | irix-657m-src (flash-update command source for the SN0 Hub flash, line 332)<br>irix-657m-src (IP30 PROM source (simulator configuration)) | not accepted (RESTRICTED source) |
| Clover (serial board) | one serial-driver comment, "Clover ports are misnumbered"; it does not say which board, so it is not tied to the 4D graphics family Clover1 and Clover2 | - | irix-657m-src (kernel CDSIO driver, line 435) | not accepted (RESTRICTED source) |
| IR2LITE | the inventory header comment says "Reality" for this class while the class name says IR2LITE; no source says which board it is | IP25 | irix-657m-src (`sys/invent.h`, line 321) | not accepted (RESTRICTED source) |
| SPIDER | the name came from memory of public Linux router headers; the IRIX 6.5.7 kernel headers under sys/SN, sys/xtalk and ml carry no router chip of that name, and no other source was found | IP27 | none | not accepted |
| PCI shoebox | duplicate of Shoebox, which has better sources; the only source of this row was an audit page we could not trace | IP27 | chips:COVERAGE.md:133@b807987 | not accepted (UNCLASSIFIED source) |
| PCI shoehorn | duplicate of Shoehorn, same reason as PCI shoebox | IP27, IP29 | chips:COVERAGE.md:134@b807987 | not accepted (UNCLASSIFIED source) |
| Cherokee | not an SGI codename: Cherokee International is the maker of the 747 W Octane power supply ("Cherokee PSU") Note: vendor name found by the seed search | IP30 | gr4:references/documents/web-pages/preterhuman-sgi-octane.html:743 | not accepted (PUBLIC source) |
| Flame | Discreet software product on IRIX (framestore Stone+Wire); third party, not an SGI name Note: Discreet Logic product name | - | stonewire:README.md:3@46604d3 | not accepted (PUBLIC source) |
| Inferno | Discreet software product on IRIX; third party, not an SGI name | - | stonewire:README.md:3@46604d3 | not accepted (PUBLIC source) |
| IP3, IP8, IP11 | not board numbers: MIPS Cause-register interrupt-pending bit names (IP3 to IP11, beside SW1 and SW2) in HEART interrupt-level comments and in the kernel exception name table | - | irix-657m-src (HEART header, line 346)<br>irix-media 6.5-base:usr/cpu/sysgen/IP21boot/kernel.o@213160 | not accepted (RESTRICTED source) |
| Shamrock | not found as an SGI name; only an EDID vendor and a zip-code table Note: searched Library public roots, IRIX source 6.5.5 and 6.5.7, firmware and the RE repos | - | netbsd-src:sys/dev/videomode/ediddevs@07004b2a9dac | not accepted (PUBLIC source) |
| Sonic | Sonic HDSP audio driver in Stone+Wire builds; third party, not an SGI name | - | stonewire:README.md:23@46604d3 | not accepted (PUBLIC source) |
| SPIKE | a local label for an exploratory run, not an SGI name: the file is the stock IP35 PROM 6.210 payload padded with 0xFF to 16 MiB for a local experiment, not an IP34 PROM; the string occurs in no firmware image, IRIX source or RE repository as a codename Note: checked IRIX source, the PROM images, the L1, L2 and MMSC images and the RE repositories | IP34 | firmware 6.5.30/fuel-ip34-prom-spike-16m.bin (file name only) | not accepted |
| Starpuft | not found in any source under this spelling; the attested name is Stapuft Note: see Stapuft | - | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> | not accepted (PUBLIC source) |
| Teune | (?) name listed in the audit as not found in any source Note: not confirmed as an SGI part | - | chips:COVERAGE.md:90@b807987 | not accepted (UNCLASSIFIED source) |
| Teuton | misspelling of Teton, the IP26 name: NetBSD README.IPn has written it since 2002-05-14 (it carried ("Teton") from 2000-06-16 until that reformat commit) and the Wiki repeats it; it occurs in no SGI source and no shipped binary, and NetBSD machtype.h has always said Teton. That it is a typo is inferred: the author's reason is not recorded | IP26 | netbsd-src:sys/arch/sgimips/README.IPn:23@07004b2a9dac<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table) | not accepted (PUBLIC source) |
| Twister | homonym: National DP83843 PHY twisted-pair loopback port, used in the O2 ide test comments Note: a PHY feature name, unrelated to the IP53 board name Twister | IP32 | irix-657m-src (standalone diagnostic source (MACE Ethernet test), line 28) | not accepted (RESTRICTED source) |
| Whistler | not found as an SGI name; "Windows codename Whistler" appears in a public post about Windows Note: Microsoft codename | - | usenet <9hq1ao$p6l$1@fcnews.fc.hp.com> | not accepted (PUBLIC source) |
| FireGL | ATI FireGL X1 (R300) and X2 (R350) in the Onyx4 UltimateVision; the Prism uses a FireGL X3. Third-party chip names, ATI product names | - | voyager:README.md:3@fcaf7d3 | not accepted (UNCLASSIFIED source) |
| Prisa | hinv prints "Prisa HIO Dual Fibre Channel" and "Prisa PCI-64 Dual Fibre Channel": a vendor product line named by IRIX, not an SGI name | - | irix-media 6.5.30:sbin/hinv@63008 | not accepted (SHIPPED source) |
| Project Reality | Nintendo project name for the N64; not an SGI product name | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | not accepted (PUBLIC source) |

## What was searched

- **Public sources:** the Higher Intellect IP-numbers page (rev 9805); NetBSD `sys/arch/sgimips` at 07004b2a9dac; OpenBSD
  `sys/arch/sgi` at 2df91d80c104; Linux 7.2-rc7 (db2ddb871435) including `arch/mips/include/asm/sn/klconfig.h`; the linux-sn2 tree
  at 641358e48ce9; linux-mips; comp.sys.sgi Usenet; published SGI manuals by document number.
- **IRIX source:** the public 6.5.7m tree (the product definitions, kernel headers, standalone firmware trees, machine tables, the
  Diskless book and the SNMP MIB) and the 6.5.5 tree for the seed names. The layout was checked against the public
  irix-657m-src repository. Of 217 cited source lines, 209 contain the name; the other 8 are the table row or comment that
  pairs the name with an IP number.
- **Shipped media and firmware:** the install index of the IRIX 6.5 base and 6.5.30 discs (graphics, ucode and sysgen
  directories), `hinv` and `topology` from 6.5.30, the IP27, IP30, IP32, IP34 and IP35 PROMs, the IO6 and IO7 PROMs, L1, L2
  and MMSC firmware, the GE10 PROM, the SN PROMs, and the public SGI PROM mirror (IP6 to IP32 banners).
- **Reverse-engineering repositories** (shallow clones): chips b807987, sysco e0b600d, kudzu 5771157, kona 1b1d2df,
  odsy 23bc3a0, crime 13dc0be, gr2 b47e9b4 and gr4 433bc0c (both the origami-re branch), newport 1496704, cobalt 93b5273,
  voyager fcaf7d3, stonewire 46604d3. Top-level pages (README, AGENTS, COVERAGE, device and platform indexes) and the L1 brick
  tables in sysco and chips, plus a word search for each seed name.
- **Conflict recheck (2026-11-27):** thirteen conflicts were rechecked. It read the shipped IRIX 6.5 base and 6.5.30 media
  (headers, kernel objects, the `topology` script, install tables, Insight books), the L1 and IP35 PROM firmware, the
  IRIX 6.5.5 and 6.5.7 source for each name, SGI parts catalog HMM-408-B and the manuals cited in the rows, the SGI
  Hardware Developer Handbook and O2 chip specifications, Usenet, and a few public web pages fetched live (The Register,
  a Hacker News thread, Wikipedia).
- **Kernel and driver strings:** printable strings of 3,862 shipped kernel and driver objects under
  `usr/cpu/sysgen/IP19boot`, `IP20boot`, `IP21boot`, `IP22boot`, `IP25boot`, `IP26boot`, `IP27boot`, `IP28boot`, `IP30boot`,
  `IP32boot` and `IP35boot` of the IRIX 6.5 base and 6.5.30 media, an IRIX 6.4 Origin, Onyx2 and Octane image, and a few
  patch and miniroot kernels. Candidates were IPnn numbers, upper-case and CamelCase tokens of three to twelve characters
  and words ending in "brick" or "board", minus names already on this page and a stop list of generic words. It produced
  112 distinct candidates in 80 files: 58 generic words and company names, 18 graphics-driver symbols, 9 brick-type strings
  (7 already listed; sources added to those rows), 5 MIPS CPU parts, 4 CPU-board suffix strings, 4 third-party chip parts
  (UART, SCSI, PCI bridge), IndyCam, XVM, IP11, SN00 and 10 unsure. SN00, DANG and DCD2 are added; the rest are rejected
  or left open under Gaps.
- **IRIX source:** the 6.5.7 tree and the 6.5.5 `m` tree, compared with the names already here. It returned 19 new
  candidate names and 140 further source lines for names already listed. IP4G, IP23, SNC and XBOX are added. The others
  are rejected: IP3 and IP8 (interrupt-pending bit names), IP22s (a plural), `ip30` (a lower-case alias), Onyx, Octane,
  Origin and Origin2000 (marketing names), SASH, DMON, SYMMON, CVIEW, GN and GR_SN (program and tool names), SNET (a kernel
  directory with no codename evidence). The source lines that add a machine-table or header citation to IP numbers are
  added to those rows; lines where the number is an interrupt-bit name were dropped. Every added `irix-657m-src` line was
  checked against the tree and carries the name or the fact it is cited for.

## Gaps

- Coverage of the two full searches is described under What was searched. The IRIX source search lists each candidate with a
  path and line, but its method is not recorded, so this page does not claim every file was read; a name that appears only
  in a file that search did not match is still missing. The kernel and driver strings search covers only the objects under
  `usr/cpu/sysgen/*boot` named there. It did not cover the `unix` images outside those trees, the graphics libraries
  (`libgd`, `libGL`), the IRIX books and man pages, or `gfxinfo` (not found at its install path). `hinv` was read for
  hardware names and skipped for disk, tape and SCSI vendor names.
- The RE repositories were read at top level and through the L1 brick tables; their several hundred device and software
  pages were searched for the seed names only. Chip block names in graphics repositories (HQ2, RE3, GE11 and the like) are
  included from their top-level pages; the full per-chip register lists are not. The kudzu, crime, cobalt, newport and gr2
  repositories were not searched for the conflict recheck's names.
- No accepted codename rests only on an untraced audit page: the 26 names that did (AV1 / AV2, BAU, Cad Duo, CMAP, CrayLink, DG, DM2, DM3, DM8, FCI, FireGL, HIO, IA / ID, NUMAlink 3, NUMAlink 5, 6, 7, Octane Digital Video, Octane PCI module, RA, REX1, RM, RSS, S1, TE1, TRAM, VCAM, VM2) are chip, board or product names listed under Other names, by kind.
- Wiki rows for the Altix ICE and UV IP numbers (IP83 to IP119) have the Wiki as their only source.
- Most rows rest on captured copies of the Wiki and sgistuff pages. The sgistuff graphics pages, SGI Depot and the mail
  archives beyond public-inbox hits were not read.
- Left open from the kernel strings search: HIP1, HIP1A, HIP1B and HIP2. HIP1A and HIP1B sit in a table of Everest I/O
  adapter names (beside EPC, Fchip and SCIP) in the IP19, IP21 and IP25 kernels, while `-DHIP1` and `-DHIP2` are build flags
  of the Kona graphics objects and a Kona driver message mentions a "HIP2 graphics fifo". The two readings (an Everest
  adapter, a Kona host-interface variant) conflict, so the names are not accepted. The strings NVRAM, UpdateBoardParams and
  IodsyCheckBoardPointer are generic or symbol names.
- Left open by the IP35 and Altix search: no codename was found for the Altix 3000 (IP41), the Altix 3700 as a whole, the Origin 3000
  C-brick node board or any brick letter itself (C, R, I, IX, P, PX, X, G, M, CR); what SN, Twister, TREX (beyond the R12000), Snowball,
  Rainier and Kcar abbreviate; which product the L1 types 8, 3, F, H, L and the Altix 4700 letters are; and whether the ARM L1 strings
  (compressed in the container) hold names the sysco readings did not list. The sgistuff and wiki code-name tables list Ultraviolet for the
  Altix UV (IP93); it was not added because it is outside the IP35 and Altix 3000 search.
- Seed names with no SGI use found: Whistler (Microsoft), Shamrock (vendor and place names only), Starpuft (the name is
  Stapuft), Cherokee (a power-supply vendor). Twibble occurs only as an unexplained string in the Visual Workstation
  firmware. Synergy is in the chips coverage audit only; it was not found in the SN directories of the public linux-sn2 tree.
  Teuton is a misspelling of Teton (see Conflicts). Abacus, Athena and Daytona are Altix FPGA bricks and boards named in the
  Linux L1 header without a product.
