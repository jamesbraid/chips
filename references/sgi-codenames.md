# SGI internal codenames

Every SGI codename for a system, board, IP number, chip, graphics family, option and software project that we have
found, with every source we found it in and a rating for how public that source is. It includes names that only the
IRIX source tree carries. A name is a fact here; the surrounding source text is not copied.

420 distinct names (57 of them IP numbers). Counts by category are in the table below.
Names that appear in two categories (Eclipse is both a system and a graphics board) are counted in each.

## How to read the tables

**Rating** says how public the best source for a name is. A name found in several kinds of source gets its most public
rating, and the other kinds are listed after "also".

- **PUBLIC**: printed by hardware or firmware (a PROM banner, a controller prompt), in a published manual, in public
  code (Linux, OpenBSD, NetBSD, and their SGI ports), on a public web page or in a public Usenet post.
- **SHIPPED**: in a shipped IRIX binary, script or firmware image, with no public document naming it.
- **RESTRICTED**: in the IRIX source tree only. The name is a fact; the text around it is not copied here.
- **UNCLASSIFIED**: the only source is a page in this repository whose own evidence we could not trace to one of the
  three kinds above. These names need a primary source (30 names, listed under Gaps).

**Mapping** is what the name refers to. A "(?)" before a description marks a mapping that is unsure: one source, a
source that calls itself a draft, or sources that disagree. "mapping unsure" in the rating column means every row for
that name is unsure. Disagreements and unresolved readings are collected under Conflicts and unsure mappings, and the
mapping is left open there; none was settled by guessing.

**Source forms**, one source per line:

| Form | Meaning |
|---|---|
| `irix-657m-src:PATH:LINE` | the IRIX 6.5.7m source tree; LINE is the line that carries the name or the table row that pairs it with a product |
| `irix-6.5.5:PATH:LINE` | the IRIX 6.5.5 source tree, same convention |
| `irix-media RELEASE:INSTALL-PATH@OFFSET` | a file from the IRIX 6.5 base discs or the 6.5.30 overlay discs, by its install path; OFFSET is the byte offset of the string, absent for a directory name |
| `firmware RELEASE/FILE@OFFSET` | a firmware image shipped with IRIX 6.5.30 (PROMs, L1, L2, MMSC) and the byte offset of the string |
| `prom mirror (mirror.rqsall.com/prom) DIR/FILE@OFFSET` | a PROM image from the public SGI PROM mirror |
| `netbsd-src`, `openbsd-sgi`, `linux`, `linux-sn2`, `linux-mips` `PATH:LINE@REVISION` | public code at that revision |
| `usenet <MESSAGE-ID>` | a Usenet post, with author and date where known |
| `wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805` | the Higher Intellect IP-numbers page, captured revision 9805 |
| `REPO:PATH:LINE@REVISION` | a page of one of our reverse-engineering repositories (chips, sysco, kona, odsy, voyager, cobalt, gr2, gr4, newport, kudzu, stonewire) at the revision cloned for this list |
| `SGI NNN-NNNN-NNN` | a published SGI manual by document number |

## Counts

| Category | Distinct codenames |
|---|---:|
| Systems, boards and IP numbers | 166 |
| Graphics | 77 |
| Chips, ASICs and buses | 104 |
| Options and I/O boards | 65 |
| Controllers and firmware images | 9 |
| Software projects and release names | 11 |
| **All accepted names** | **420** |
| Searched and not accepted | 10 |

By best rating: PUBLIC 258, SHIPPED 84, RESTRICTED 48, UNCLASSIFIED 30.
118 names have only unsure mappings.


## Systems, boards and IP numbers

Products, boards, IP numbers (the number after "IP" is the SGI CPU-board number), Altix and Origin 3000 brick types, and I/O boards.

166 codenames.

| Codename | What it names | IP or part | Sources | Rating |
|---|---|---|---|---|
| IP1 | (?) Possibly IRIS 1000- and 2000-series (*) (Motorola 68k) Note: the Wiki marks IP1 as disputed | IP1 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC; mapping unsure |
| IP2 | IRIS 2300T, 2400T, 2500T and 3000-series (Motorola 68020) | IP2 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP4 | 4D/50 and 4D/70 board<br>12 MHz R2000 board (MIB table)<br>4D/50, 4D/70 (R3000) | IP4 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:168<br>irix-657m-src:irix/cmd/snmp/test/ucd_apps_3.5/mibs/mib.txt:5936 | PUBLIC (also RESTRICTED) |
| IP4.5 | 4D/80, 4D/85 (R3000) | IP4.5 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| R2300 | 4D/60 (R2300 ?) | R2300 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP5 | 4D/120GTX and 4D/xy0 board variant<br>4D/1x0 (R3000) | IP5 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:173 | PUBLIC (also RESTRICTED) |
| IP6 | 4D/20 PROM banner "Version 4D1-3.1 Rev C, Jan 10 1989"<br>4D/20 and 4D/25 board<br>20 MHz R3000 Power Series board (MIB table)<br>4D/1x0 (R3000) | IP6 | prom mirror (mirror.rqsall.com/prom) IP6_4D20/ip6prom.BE.bin@179333<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:181<br>irix-657m-src:irix/cmd/snmp/test/ucd_apps_3.5/mibs/mib.txt:5938 | PUBLIC (also RESTRICTED) |
| IP6.5 | (?) Later model 4D/20, 4D/25 ? (R3000); software IP is IP6 | IP6.5 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC; mapping unsure |
| IP7 | 4D/xy0 board variant<br>4D/220, 240, 280 (R3000); software IP is IP5 | IP7 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:175 | PUBLIC (also RESTRICTED) |
| IP9 | 4D/xy0 board variant (IP5/7/9 family)<br>4D/210 (R3000) | IP9 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:175 | PUBLIC (also RESTRICTED) |
| IP10 | 4D/25 (R3000); software IP is IP6 | IP10 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP12 | PROM banner "SGI Version 4.0.1 Rev C GR1/GR2/LG1" (4D/35)<br>4D/30 and 4D/35 Indigo R3000 board<br>R3000 processor board for Magnum and Indigo (MIB table)<br>4D/30, 4D/35, SGI Indigo R3000 (R3000) | IP12 | prom mirror (mirror.rqsall.com/prom) IP12_4D35/ip12prom.070-8086-002.bin@213484<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:186<br>irix-657m-src:irix/cmd/snmp/test/ucd_apps_3.5/mibs/mib.txt:5942 | PUBLIC (also RESTRICTED) |
| IP13 | 4D/3x0 (R3000); software IP is IP7 | IP13 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP15 | PROM set for 4D/420 with option images IP5, IP7, IP9 ("Version 4.0 IP5 OPT")<br>4D/4x0 (R3000); software IP is IP7 | IP15 | prom mirror (mirror.rqsall.com/prom) IP15_4D420/ip15prom.070-040x-008.bin@123180<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP17 | Crimson PROM banner "SGI Version 4.0.3 Rev IP17, Apr 30, 1992"<br>Crimson board<br>IRIS Crimson (4D/510, if you will) (R4000/R4400) | IP17 | prom mirror (mirror.rqsall.com/prom) IP17_Crimson/ip17prom.070-081x-005.bin@287364<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:204 | PUBLIC (also RESTRICTED) |
| IP19 | Onyx R4K board (EVEREST)<br>R4000 and R4400 multiprocessor (MIB table)<br>SGI Challenge (other than S model), SGI Onyx (R4x00) | IP19 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:213<br>irix-657m-src:irix/include/make/4D1000Edefs:2<br>irix-657m-src:irix/cmd/snmp/test/ucd_apps_3.5/mibs/mib.txt:5945 | PUBLIC (also RESTRICTED) |
| IP20 | Indigo PROM banner "SGI Version 4.0.5D Rev A IP20"<br>Indigo R4K board<br>50 MHz R4000 Indigo board (MIB table)<br>SGI Indigo R4x00 (R4x00) | IP20 | prom mirror (mirror.rqsall.com/prom) IP20_Indigo/ip20prom.070-8116-004.BE.bin@273588<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:124<br>irix-657m-src:irix/include/make/4D40defs:2<br>irix-657m-src:irix/cmd/snmp/test/ucd_apps_3.5/mibs/mib.txt:5946 | PUBLIC (also RESTRICTED) |
| IP21 | PowerOnyx R8K board<br>75 and 90 MHz R8000 processor (MIB table)<br>Power Challenge, Power Onyx (R8000) | IP21 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:221<br>irix-657m-src:irix/include/make/4D2000Edefs:2<br>irix-657m-src:irix/cmd/snmp/test/ucd_apps_3.5/mibs/mib.txt:5947 | PUBLIC (also RESTRICTED) |
| IP22 | Indigo2 PROM banner "SGI Version 5.1 Rev B IP22"<br>Indigo2 and Indy board (Newport, Express, Impact)<br>with EISA bus (MIB table)<br>SGI Indigo2 R4x00 (R4x00) | IP22 | prom mirror (mirror.rqsall.com/prom) IP22_Indigo2/ip22prom.070-8127-002.bin@303632<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:131<br>irix-657m-src:irix/include/make/4DACE1defs:2<br>irix-657m-src:irix/cmd/snmp/test/ucd_apps_3.5/mibs/mib.txt:5948 | PUBLIC (also RESTRICTED) |
| IP24 | Indy PROM banner "SGI Version 5.3 Rev B10 R4X00/R5000 IP24"<br>Indy board (Newport)<br>SGI Indy R4x00, R5000 (R4x00, R5000); software IP is IP22 | IP24 | prom mirror (mirror.rqsall.com/prom) IP24_Indy/ip24prom.070-9101-011.bin@305892<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src:irix/include/make/4DCTdefs:2 | PUBLIC (also RESTRICTED) |
| IP25 | (?) Onyx R10K board (SHIVA product)<br>190/195 MHz R10K (MIB table)<br>SGI Challenge R10000, Onyx R10000 (R10000) | IP25 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:214<br>irix-657m-src:irix/include/make/T5_EVCELLONLYdefs:6<br>irix-657m-src:irix/cmd/snmp/test/ucd_apps_3.5/mibs/mib.txt:5949 | PUBLIC (also RESTRICTED); mapping unsure |
| IP26 | Power Indigo2 PROM banner "SGI Version 6.0.1 Rev A IP26"<br>Power Indigo2 R8K board (Teton)<br>190/195 MHz R10K (MIB table)<br>Power Indigo2 (R8000) | IP26 | prom mirror (mirror.rqsall.com/prom) IP26_Indigo2/ip26prom.070-1361-003.bin@313927<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:226<br>irix-657m-src:stand/arcs/IP26prom/Makefile:3<br>irix-657m-src:irix/cmd/snmp/test/ucd_apps_3.5/mibs/mib.txt:5950 | PUBLIC (also RESTRICTED) |
| IP27 | SN0 Origin2000 and Onyx2 board (IP27 defs and boot tree)<br>190/195 MHz R10K (MIB table)<br>SGI Origin 2000, SGI Onyx2 (<200MHz) (R10000) | IP27 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-media 6.5-base:usr/cpu/sysgen/IP27boot/kdsp.a<br>irix-657m-src:irix/include/make/SN0defs:2<br>irix-657m-src:irix/cmd/snmp/test/ucd_apps_3.5/mibs/mib.txt:5951 | PUBLIC (also SHIPPED, RESTRICTED) |
| IP28 | Indigo2 R10000 PROM banner "SGI Version 6.2 Rev A IP28"<br>Indigo2 R10K board (aka pacecar)<br>R10K Indigo2 (MIB table)<br>SGI Indigo2 R10000 (R10000) | IP28 | prom mirror (mirror.rqsall.com/prom) IP28_Indigo2/ip28prom.070-1477-001.bin@316260<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:145<br>irix-657m-src:irix/kern/ml/LOCORE/README.IP28:3<br>irix-657m-src:irix/cmd/snmp/test/ucd_apps_3.5/mibs/mib.txt:5952 | PUBLIC (also RESTRICTED) |
| IP29 | Origin200 system board<br>Origin200 system board (MIB table)<br>Origin 200 (R10000); software IP is IP27 | IP29 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src:eoe/cmd/sss/console/plugins/plugin_datafiles/help_contents.html:50<br>irix-657m-src:irix/cmd/snmp/test/ucd_apps_3.5/mibs/mib.txt:5953 | PUBLIC (also RESTRICTED) |
| IP30 | Octane PROM banner "SGI Version 6.5 Rev 4.9 IP30" and board string SGI-IP30<br>Octane board (SpeedRacer)<br>Octane (MIB table)<br>SGI Octane, Octane2 (R1x000) | IP30 | prom mirror (mirror.rqsall.com/prom) IP30_Octane/ip30prom.rev4.9.bin@108112<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:151<br>irix-657m-src:irix/kern/io/gioio.c:59<br>irix-657m-src:irix/cmd/snmp/test/ucd_apps_3.5/mibs/mib.txt:5954 | PUBLIC (also RESTRICTED) |
| IP31 | (?) IP31 (PROM strings) Note: unsure (string only, no product note)<br>Origin 2000, Onyx 2 (>=250MHz) (R1x000); software IP is IP27 | IP31 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>firmware 6.5.30/io6prom.bin | PUBLIC (also SHIPPED) |
| IP32 | O2 PROM board string SGI-IP32<br>O2 board (Moosehead)<br>O2 (MIB table)<br>SGI O2, O2+ (R5000, R1x000) | IP32 | prom mirror (mirror.rqsall.com/prom) IP32_O2/ip32prom.rev4.18.bin@338432<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:154<br>irix-6.5.5:6.5.5/f/irix/kern/bsd/sys/if_me.h:2<br>irix-657m-src:irix/cmd/snmp/test/ucd_apps_3.5/mibs/mib.txt:5955 | PUBLIC (also RESTRICTED) |
| IP33 | SN1 (BEAST) product defs | IP33 | irix-657m-src:irix/include/make/SN1defs:2 | RESTRICTED |
| IP34 | L1_BRICKTYPE_IP34, brick letter a<br>(?) product board name in IO7 and IP35 PROM strings Note: unsure (no product description)<br>SGI Fuel (R14000); software IP is IP35 | IP34 | linux-sn2:arch/ia64/include/asm/sn/l1.h:20@641358e48ce9<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>firmware 6.5.30/io7prom.bin@990704<br>firmware 6.5.30/ip35prom.img@463579 | PUBLIC (also SHIPPED) |
| IP35 | L1 prints "C (IP35)" for brick type C<br>(?) NetBSD machine type table: "SN1 (?)" for IP35 Note: the comment itself is a question mark<br>board name (SGI-IP35 banner; hinv prints IP35) Note: sure (board name); unsure (product)<br>IP35 boot tree in shipped sysgen<br>SGI Origin 3000, SGI Onyx 3000 (R12000 R14000) | IP35 | firmware 6.5.30/l1.bin@398727<br>netbsd-src:sys/arch/sgimips/include/machtype.h:56@07004b2a9dac<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>firmware 6.5.30/io7prom.bin@990144<br>irix-media 6.5.30:usr/cpu/sysgen/IP35boot/acl.a<br>irix-657m-src:irix/cmd/hinv/hinv.c:793 | PUBLIC (also SHIPPED, RESTRICTED) |
| IP37 | (?) L1 prints "C (IP37)" for brick type 3 Note: product not stated by the firmware | IP37 | firmware 6.5.30/l1.bin@398736 | PUBLIC; mapping unsure |
| IP39 | (?) board name in IO7 PROM strings | IP39 | firmware 6.5.30/io7prom.bin@990672 | SHIPPED; mapping unsure |
| IP41 | L1_BRICKTYPE_IP41, brick letter 5 (Altix 3000 C-brick)<br>L1 prints "C (IP41)" for brick type 5<br>Altix 3000 (Intel ia64) | IP41 | linux-sn2:arch/ia64/include/asm/sn/l1.h:17@641358e48ce9<br>firmware 6.5.30/l1.bin@398745<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP45 | L1_BRICKTYPE_IP45, brick letter 4 (Origin 300)<br>L1 prints "C (IP45)" for brick type 4<br>SGI Origin 300, SGI Onyx 300 (R12000 R14000); software IP is IP35 | IP45 | linux-sn2:arch/ia64/include/asm/sn/l1.h:16@641358e48ce9<br>firmware 6.5.30/l1.bin@398754<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP53 | SGI Origin 3900, SGI Origin 350, SGI Onyx4, SGI Tezro (R14000 R16000); software IP is IP35 | IP53 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP57 | Altix 350, Altix 3700 Bx2, Prism (Itanium 2) | IP57 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| IP59 | SGI Origin 3900, SGI Origin 350, SGI Onyx4, SGI Tezro (R16000 1 GHz); software IP is IP35 | IP59 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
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
| 191010 Chassis | (?) L1 prints "191010 Chassis" (type .); product not stated by the firmware | - | firmware 6.5.30/l1.bin@9811963 | PUBLIC; mapping unsure |
| 1932 Chassis | (?) L1 prints "1932 Chassis" (type ,); the IP63 and IP69 C-brick labels carry the same chassis name; product not stated by the firmware | - | firmware 6.5.30/l1.bin@4206904 | PUBLIC; mapping unsure |
| 1955 Chassis | (?) L1 prints "1955 Chassis" (type }); product not stated by the firmware | - | firmware 6.5.30/l1.bin@9812017 | PUBLIC; mapping unsure |
| 2UPX | (?) L1 prints "2UPX" (type E) Note: product unnamed | - | firmware 6.5.30/l1.bin@398828 | PUBLIC; mapping unsure |
| Abacus | (?) L1_BOARDTYPE_ABACUS 0x0700, board code "AB", the FPGA (RASC) blade Note: RASC reading comes from the chips PROM table, not from the header | - | linux-sn2:arch/ia64/include/asm/sn/l1.h:47@641358e48ce9 | PUBLIC; mapping unsure |
| Asterix | IP35 subtype IP35_FUEL (Fuel) in the OpenBSD boot banner Note: OpenBSD agrees with the Wiki: Asterix is the Fuel<br>PROM banner "Asterix R14K" and "ASTERIX R14K" in the IP34 PROM image Note: the file name carries the words fuel and spike; neither is inside the image as a codename<br>IP35 PROM (6.211) board-class label "Asterix R14K" for class 0x4000<br>source file name "Asterix.c" inside the L1 controller firmware<br>Fuel | IP34 | openbsd-sgi:sys/arch/sgi/sgi/ip27_machdep.c:178@2df91d80c104<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table)<br>firmware 6.5.30/fuel-ip34-prom-spike-16m.bin@513400<br>firmware 6.5.30/ip35prom.img@517496<br>firmware 6.5.30/l1.bin@1284957 | PUBLIC (also SHIPPED) |
| Athena | (?) L1_BRICKTYPE_ATHENA, brick letter + (an FPGA-port brick with SA and Daytona) Note: no product named by the header<br>(?) L1 prints "Athena" (type +) | - | linux-sn2:arch/ia64/include/asm/sn/l1.h:35@641358e48ce9<br>firmware 6.5.30/l1.bin@4207108 | PUBLIC; mapping unsure |
| BaseIO | Origin 200 and 2000 base I/O board (IOC3 and a third-party ISP1040); the IP30 and IP35 base I/O boards share the name<br>hinv "Origin 200 base I/O, module %s slot %d" | IP27, IP29 | irix-media 6.5.30:sbin/hinv@54848<br>chips:COVERAGE.md:135@b807987 | SHIPPED (also UNCLASSIFIED) |
| BEAST | IPXX product defs with ODSY graphics<br>SN1 product name (IP33) | IP33, IPXX | irix-657m-src:irix/include/make/4DODSYdefs:18<br>irix-657m-src:irix/include/make/SN1defs:4 | RESTRICTED |
| Blackjack | Indigo R4000 | IP20 | netbsd-src:sys/arch/sgimips/README.IPn@07004b2a9dac<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Borg | Visual Workstation 540 Note: Product per wiki only; prior pass found 320/540 ambiguity | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| C-brick | Origin 3000 and Onyx 3000 compute brick Note: brick letter in the L1 firmware tables | IP35 | SGI 007-4311-002 | PUBLIC |
| Carlsbad | Altix ICE 8200 | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Carlsbad 2 | Altix ICE 8400 | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Carlsbad 3 | ICE X | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| CGBRICK | (?) brick type name in the IO7 PROM table | IP35 | firmware 6.5.30/io7prom.bin@1002744 | SHIPPED; mapping unsure |
| CGNbrick | (?) topology script: any IP53/59 node with a CGbrick is a CGNbrick | IP53, IP59 | irix-media 6.5.30:usr/sbin/topology@4426 | SHIPPED; mapping unsure |
| Chimera | IP35 subtype IP35_O350 (Origin 350) in the OpenBSD boot banner Note: the Wiki and OpenBSD agree on Chimera; OpenBSD says Origin 350, the Wiki says Tezro and Origin 3900 too<br>L1 prints "Chimera WS", "Chimera Server" and "Chimera Blade" for brick types 9, 7, 8<br>Tezro (Origin 3900, Origin 350, Onyx4 class) | IP35, IP53, IP59 | openbsd-sgi:sys/arch/sgi/sgi/ip27_machdep.c:175@2df91d80c104<br>firmware 6.5.30/l1.bin@385828<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table) | PUBLIC |
| CloudBurst | SGI 1400 | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Colgate | (?) Altix ICE 8400 nodeboard (pre Prism XL prototype) | IP112 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC; mapping unsure |
| Crosstown | XIO-over-cable conversion boards Crosstown, KTOWN, Ktown2, Xtown2 Note: the K in KTOWN is unknown | IP27, IP29, IP35 | chips:COVERAGE.md:127@b807987 | UNCLASSIFIED |
| Cx-brick | Origin 3900 compute brick, one to four IP53 node boards behind an internal router | IP53 | SGI 007-4653-001 pp.46-47 | PUBLIC |
| D-brick | Fibre Channel disk enclosure Note: brick letter in the L1 firmware tables | IP35 | SGI 007-4264-002 p.128 | PUBLIC |
| Dakota | Altix ICE X blade | IP113 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| Daytona | (?) L1_BRICKTYPE_DAYTONA, brick letter z Note: no product named by the header<br>(?) L1_BOARDTYPE_DAYTONA 0x0800, board code "AD", the FPGA blade the TIOCX driver names<br>(?) L1 prints "Daytona (1932 Chassis)" (type Z) | - | linux-sn2:arch/ia64/include/asm/sn/l1.h:36@641358e48ce9<br>linux-sn2:arch/ia64/include/asm/sn/l1.h:48@641358e48ce9<br>firmware 6.5.30/l1.bin@4207071 | PUBLIC; mapping unsure |
| Diehard | Power Series single tower | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Diehard 2 | IRIS Crimson single tower | IP17 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Dorado | (?) L1 prints "Dorado" (type L); the identity record is WSINT2_TIOAGP | - | firmware 6.5.30/l1.bin@398868 | PUBLIC; mapping unsure |
| Eclipse | Personal IRIS 4D/2x<br>Personal IRIS 4D/2x (IP6 and IP10 boards)<br>IP6 ethernet driver name ec, usenet post says Eclipse driver Note: post quotes the driver source comment | IP6, IP10 | netbsd-src:sys/arch/sgimips/README.IPn@07004b2a9dac<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table)<br>usenet <61rg6p$6tc$1@canopus.cc.umanitoba.ca> (Walter Roberson, 1997-10-12) | PUBLIC |
| EPICURUS | (?) IP30 debug tool report contact name Note: unsure (a contact or team name, purpose not stated) | IP30 | irix-657m-src:stand/arcs/ide/IP30/debugtool/regs.c:75 | RESTRICTED; mapping unsure |
| Eveready | Challenge L/XL and Onyx deskside (IP19 family) | IP19 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table) | PUBLIC |
| Everest | Challenge and Onyx, Power Challenge and Power Onyx platform family Note: Family name, not one product<br>multi-processor platform (IP19 R4K, IP21 R8K, IP25 R10K)<br>EVEREST sysctlr stand tree | IP19, IP21, IP25 | netbsd-src:sys/arch/sgimips/README.IPn@07004b2a9dac<br>irix-657m-src:irix/include/make/4D1000Edefs:4<br>irix-657m-src:irix/kern/ml/EVEREST<br>irix-657m-src:stand/arcs/everest_sysctlr | PUBLIC (also RESTRICTED) |
| Fuel | L1 target-name table lists Fuel<br>retail name of the IP34 workstation; not a codename Note: product name; Asterix is the codename<br>topology script: "Ibrick standard on Fuel"; product name Fuel | IP34 | firmware 6.5.30/l1.bin@143630<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table: Asterix = Fuel)<br>irix-media 6.5.30:usr/sbin/topology@2514 | PUBLIC (also SHIPPED) |
| Fullhouse | Indigo2 and Challenge M (IP22)<br>IP22 Fullhouse-specific memory controller settings<br>GIO graphics slot entry for the IP22 Fullhouse subtype<br>Indigo2 Fullhouse I/O backplane | IP22 | netbsd-src:sys/arch/sgimips/README.IPn@07004b2a9dac<br>linux:arch/mips/sgi-ip22/ip22-mc.c:153@db2ddb871435<br>netbsd-src:sys/arch/sgimips/gio/gio.c:113@07004b2a9dac<br>usenet <9qp18l$pl00h$1@ID-58178.news.dfncis.de> (2001-10-19)<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table) | PUBLIC |
| G-brick | Onyx 3000 brick holding one or two InfiniteReality pipes | IP35 | SGI Onyx 3000 graphics guide 007-4264-002 | PUBLIC |
| Gemini | (?) L1 prints "Gemini" (type B), an SN2 brick with one IP57 node<br>Altix ICE X twin blade | IP115 | firmware 6.5.30/l1.bin@398861<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| GODZILLA | IP30 architecture diagnostic tree (ARCHDIR)<br>(?) scache setting in the IP30 sable key file Note: unsure (setting name only) | IP30 | irix-657m-src:stand/arcs/ide/Makefile.mgv:136<br>irix-657m-src:stand/arcs/ide/godzilla/README<br>irix-657m-src:stand/arcs/IP30prom/sable/sable.r4k.key:7 | RESTRICTED |
| Guinness | Indy and Challenge S (IP24)<br>Indy (Guinness) label in the IOC driver<br>Indy and Challenge S | IP24 | netbsd-src:sys/arch/sgimips/README.IPn@07004b2a9dac<br>netbsd-src:sys/arch/sgimips/ioc/ioc.c:126@07004b2a9dac<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table) | PUBLIC |
| Harold | KLCONFIG name for the PCI shoebox I/O board ("PCI SHOE BOX")<br>IP27 PROM message "corresponds to a HAROLD(PCI SHOEBOX) board" | IP27 | linux:arch/mips/include/asm/sn/klconfig.h:363@db2ddb871435<br>firmware 6.5-base/ip27prom.img@834562 | PUBLIC (also SHIPPED) |
| Hollywood | HPC-1 SCSI and control register comments name Hollywood HPC-1 #1 and #2<br>Indigo R3000 (IP12)<br>Indigo R3000; posts say Hollywood was the Indigo | IP12, IP20 | netbsd-src:sys/arch/sgimips/README.IPn@07004b2a9dac<br>usenet <643ie6$dj3o@gazette.engr.sgi.com> (Steve Alexander, 1997-11-09)<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table)<br>irix-657m-src:irix/kern/sys/hpc1.h:19 | PUBLIC (also RESTRICTED) |
| Hollywood Light | (?) ethernet driver comment: "HPLC (Hollywood light) uses cabletron's addresses" Note: single comment; seen in both the 6.5.5 and 6.5.7 trees; product (the Indigo light variant) not stated<br>(?) same comment in the 6.5.5 tree | IP20 | irix-657m-src:irix/kern/bsd/mips/if_ec2.c:132<br>irix-6.5.5:6.5.5/f/irix/kern/bsd/mips/if_ec2.c:132 | RESTRICTED; mapping unsure |
| Hugh | Visual Workstation 320 | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| I-brick | base I/O brick Note: brick letter in the L1 firmware tables<br>(?) brick or widget type name in the IO7 PROM table Note: unsure (name in a list, role not stated) | IP35 | SGI Origin 3000 System Architecture 108-0240-002<br>firmware 6.5.30/io7prom.bin@993050 | PUBLIC (also SHIPPED) |
| IA | L1_BRICKTYPE_IA, brick letter k | - | linux-sn2:arch/ia64/include/asm/sn/l1.h:34@641358e48ce9 | PUBLIC |
| IO10 | (?) IO board in the SN0 slot map Note: unsure (slot-map label only)<br>(?) IO10 SVF image Note: unsure (file name only) | IP27 | firmware 6.5.30/io10.svf<br>irix-657m-src:irix/kern/ml/SN/SN0/slots.c:55 | SHIPPED (also RESTRICTED); mapping unsure |
| IO4 | hinv: "IO4 revision 1", "No working IO4 is present"<br>EVEREST I/O board | IP19, IP21, IP25 | irix-media 6.5.30:sbin/hinv@54712<br>irix-657m-src:stand/arcs/ide/doc/everest/io4.README<br>irix-657m-src:eoe/books/DevDriver_PG/06-ei.sgm:16 | SHIPPED (also RESTRICTED) |
| IO6 | Origin200 IO6 board | IP29 | linux:arch/mips/include/asm/sn/klconfig.h:725@db2ddb871435<br>firmware 6.5-base/io6prom.img<br>irix-657m-src:eoe/books/DevDriver_PG/06-ei.sgm:175 | PUBLIC (also SHIPPED, RESTRICTED) |
| IO7 | (?) IO7 PROM for the IP35 I/O board Note: unsure (file name and banner only) | IP35 | firmware 6.5.30/io7prom.bin | SHIPPED; mapping unsure |
| IO9 | (?) IO9 SVF image Note: unsure (file name only) | - | firmware 6.5.30/io9.svf | SHIPPED; mapping unsure |
| IOBRICK_XBOW | (?) IO brick with xbow in the IO7 PROM table | IP35 | firmware 6.5.30/io7prom.bin@1002632 | SHIPPED; mapping unsure |
| IX-brick | PIC-based I/O brick Note: brick letter in the L1 firmware tables<br>(?) brick type name in the IO7 PROM table | IP35 | SGI 007-4604-001<br>firmware 6.5.30/io7prom.bin@1002736 | PUBLIC (also SHIPPED) |
| Jedi | (?) Never-produced next generation of the 1600SW flat panel Note: Single wiki line; no second source found | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC; mapping unsure |
| Juniper | IRIS 3000 series | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Kego | (?) Onyx2, Kona plus Lego, on midplane 030-1066-00x Note: Single wiki line | 030-1066-00x | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC; mapping unsure |
| Ktown | Onyx2 rack graphics-module board ending a pipe's Crosstown cable (board record KTOWN, part 030-1067-001)<br>Rackmount board joining graphics pipelines to the host<br>(?) KTown and KTown2 differ in connector and XBridge; XTown1 link Note: Origin 3000 era interconnect; not confirmed against a board document | IP27 | SGI 007-3457-005 Onyx2 rack guide pp.22,31 and 007-3439-002 Theory of Operations p.73<br>http://www.sgistuff.net/hardware/graphics/infinitereality.html<br>usenet <3E392983.7060905@brussels.sgi.com> (Alexis Cousein, 2003-01-30) | PUBLIC |
| Ktown2 | G-brick InfiniteReality host interface board | IP35 | SGI 007-4264-002 Onyx 3000 graphics guide | PUBLIC |
| Lego | (?) XTOWN board 030-1280-001 for Origin 2000 and Onyx2 XIO; no SGI ASIC named Lego is known Note: Wiki says Lego is the Origin 2000 / Onyx2 system, see the systems table<br>Origin 2000 and Onyx2 (IP27, IP31)<br>(?) XTOWN board, XIO option for Origin 2000 and Onyx2 Note: Chips repo says no SGI ASIC named Lego is known<br>(?) Lego.front file name in SGI FrameMaker book sources Note: Filename only; product not stated<br>platform named with speedo and speedracer (lego is the IP27 family, speedo IP29, speedracer IP30) in the GRIO code note (6.5.5) Note: the note lists three platforms; lego is the Origin 2000 family (IP27), not IP30<br>cycle-count comment (180 MHz LEGO or SPEEDO) (6.5.5) Note: the note lists three platforms; lego is the Origin 2000 family (IP27), not IP30<br>HIPPI-serial card (Roadrunner firmware target, 6.5.5) Note: sure (named card) | IP27, IP31, 030-1280-001 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table)<br>origami:docs/library/techpubs.md:42<br>irix-6.5.5:6.5.5/m/irix/kern/io/grio/grio_sub.c:2463<br>irix-6.5.5:6.5.5/f/irix/kern/bsd/misc/bsdidbg.c:2053<br>irix-6.5.5:6.5.5/f/hippi/firm/rr/rr.h:21<br>chips:COVERAGE.md:128@b807987 | PUBLIC (also RESTRICTED, UNCLASSIFIED) |
| Lightning | SGI 1200 | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| MACE | MACE A/V board of the O2 (Moosehead) | - | openbsd-sgi:sys/arch/sgi/dev/mavbreg.h:20@2df91d80c104 | PUBLIC |
| Magnum | Personal IRIS 4D/3x (IP12)<br>Hollywood/Magnum ethernet driver eh Note: Driver-name aside in a post | IP12 | netbsd-src:sys/arch/sgimips/README.IPn@07004b2a9dac<br>usenet <61rg6p$6tc$1@canopus.cc.umanitoba.ca> (Walter Roberson, 1997-10-12)<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table) | PUBLIC |
| MedinaQ | Altix ICE X twin blade | IP119 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table) | PUBLIC |
| Meta router | KLCONFIG KLTYPE_META_ROUTER (the Origin 2000 metarouter)<br>(?) router type name in the IO7 PROM table | IP27, IP35 | linux:arch/mips/include/asm/sn/klconfig.h:381@db2ddb871435<br>firmware 6.5.30/io7prom.bin@1002600 | PUBLIC (also SHIPPED) |
| Mojo | Prism XL | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Moosehead | O2 (IP32)<br>PS/2 controller driver (mkbc) on the O2<br>IP32 (O2) product name<br>IP32 Moosehead MACE Ethernet driver (6.5.5 header)<br>kernel directory for IP32<br>AD1843 audio codec on IP32 baseboard | IP32 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table)<br>openbsd-sgi:sys/arch/sgi/dev/mkbc.c:58@2df91d80c104<br>irix-657m-src:irix/kern/bsd/sys/if_ecf.h:10<br>irix-6.5.5:6.5.5/f/irix/kern/bsd/sys/if_me.h:2<br>irix-657m-src:irix/kern/ml/MOOSEHEAD<br>irix-657m-src:irix/kern/sys/invent.h:485 | PUBLIC (also RESTRICTED) |
| MPX | (?) topology script name for IP53/59_0CPU plus a 2U brick | IP53, IP59 | irix-media 6.5.30:usr/sbin/topology@3901 | SHIPPED; mapping unsure |
| N-brick | Onyx 3000 routing brick Note: brick letter in the L1 firmware tables<br>(?) brick type name in the IO7 PROM table | IP35 | SGI N-brick guide 007-4424-001<br>firmware 6.5.30/io7prom.bin@1002712 | PUBLIC (also SHIPPED) |
| NL4R | (?) L1 prints "NL4R", the NUMAlink 4 router brick, and "NL4 Snooper" | - | firmware 6.5.30/l1.bin@398942 | PUBLIC; mapping unsure |
| Opus | (?) L1_BRICKTYPE_OPUS, brick letter o Note: no product named by the header; see Opus TIO<br>(?) L1 prints "Opus" (type O); "Opus TIO" (F) and "Opus IP65" (H) are variants | IP65 | linux-sn2:arch/ia64/include/asm/sn/l1.h:23@641358e48ce9<br>firmware 6.5.30/l1.bin@398856 | PUBLIC; mapping unsure |
| Opus TIO | (?) L1_BRICKTYPE_OPUS_TIO, brick letter f | - | linux-sn2:arch/ia64/include/asm/sn/l1.h:23@641358e48ce9 | PUBLIC; mapping unsure |
| P-brick | PCI expansion brick Note: brick letter in the L1 firmware tables<br>(?) brick type name in the IO7 PROM table | IP35 | SGI 108-0240-002 pp.2-30 to 2-33<br>firmware 6.5.30/io7prom.bin@1002696 | PUBLIC (also SHIPPED) |
| PA | L1_BRICKTYPE_PA, brick letter j | - | linux-sn2:arch/ia64/include/asm/sn/l1.h:33@641358e48ce9 | PUBLIC |
| Pacecar | Power Indigo2 R10000 (IP28)<br>Indigo2 R10000<br>IP28 (aka pacecar) PROM and kernel name<br>IP28 floor test IDE document | IP28 | netbsd-src:sys/arch/sgimips/include/machtype.h:53@07004b2a9dac<br>netbsd-src:sys/arch/sgimips/README.IPn@07004b2a9dac<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table)<br>irix-657m-src:irix/kern/ml/LOCORE/README.IP28:3<br>irix-657m-src:irix/kern/ml/IP28.c:874<br>irix-657m-src:stand/arcs/ide/doc/mfg/floor_pacecar_ide | PUBLIC (also RESTRICTED) |
| PCI shoebox | Origin 2000 PCI carrier assembly; see Harold and Shoebox Note: KLCONFIG calls the same board Harold | IP27 | chips:COVERAGE.md:133@b807987 | UNCLASSIFIED |
| PCI shoehorn | single-slot XIO-to-PCI board 030-1275; see Shoehorn | IP27, IP29 | chips:COVERAGE.md:134@b807987 | UNCLASSIFIED |
| PEBRICK | (?) brick type name in the IO7 PROM table | IP35 | firmware 6.5.30/io7prom.bin@1002720 | SHIPPED; mapping unsure |
| Predator | Power Series rack, Power-path2 boards on IP21 | IP21 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table) | PUBLIC |
| PX-brick | PIC-based I/O brick with twelve slots Note: brick letter in the L1 firmware tables<br>(?) brick type name in the IO7 PROM table | IP35 | SGI 007-4605-001<br>firmware 6.5.30/io7prom.bin@1002728 | PUBLIC (also SHIPPED) |
| Quad Dense Router | (?) L1 prints "Quad Dense Router" (type -); product not stated by the firmware | - | firmware 6.5.30/l1.bin@9811906 | PUBLIC; mapping unsure |
| R-brick | Origin 3400/3800 router brick Note: brick letter in the L1 firmware tables | IP35 | SGI 007-4311-002 pp.36,55 | PUBLIC |
| RACER | IP30 kernel product defs (R10000 MP) and SpeedRacer kernel dir<br>graphics subgroup on Octane rows | IP30 | irix-657m-src:irix/include/make/RACERdefs:2<br>irix-657m-src:irix/kern/ml/RACER<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:151<br>irix-media 6.5.30:sbin/stand/symmon.IP30@219167 | SHIPPED (also RESTRICTED) |
| Rackmount WS | (?) L1 prints "Rackmount WS" (type Q), a Chimera-family workstation brick Note: product unnamed | - | firmware 6.5.30/l1.bin@398815 | PUBLIC; mapping unsure |
| RackTezro | topology script name for an O350 with serial number prefix P | IP53, IP59 | irix-media 6.5.30:usr/sbin/topology@3766 | SHIPPED |
| REPEATER_ROUTER | (?) router type name in the IO7 PROM table | IP35 | firmware 6.5.30/io7prom.bin@1002616 | SHIPPED; mapping unsure |
| SA | (?) L1_BRICKTYPE_SA, brick letter ^ (TIO test card in the controller firmware) | - | linux-sn2:arch/ia64/include/asm/sn/l1.h:32@641358e48ce9 | PUBLIC; mapping unsure |
| SHIVA | IP25 64-bit kernel product (SHIVA) | IP25 | irix-657m-src:irix/include/make/T5_EVCELLONLYdefs:6<br>irix-657m-src:irix/include/make/SHIVAEdefs (file name only) | RESTRICTED |
| Shoebox | PCI shoebox: the Origin 2000 XIO-to-PCI carrier (KLCONFIG calls it Harold) Note: see Harold<br>IP27 PROM message "corresponds to a HAROLD(PCI SHOEBOX) board"<br>SN0 PCI "Shoebox": the Origin 2000 PCI carrier, three slots 0 to 2<br>hinv recognises a PCI shoebox | IP27 | linux:arch/mips/include/asm/sn/klconfig.h:363@db2ddb871435<br>firmware 6.5-base/ip27prom.img@834562<br>irix-657m-src:irix/kern/io/pciiox.c:14<br>irix-657m-src:irix/cmd/hinv/hinv.c:347 | PUBLIC (also SHIPPED, RESTRICTED) |
| Shoehorn | PCI Shoehorn, part prefix 030-1275 (XIO to PCI, one slot)<br>IO6 PROM and IO7 PROM carry the name Shoehorn Note: in the type-name table of the IO7 PROM | IP27, IP29, IP35 | firmware 6.5.30/io7prom.bin@1002784<br>irix-657m-src:irix/kern/sys/SN/SN0/klhwinit.h:105 | SHIPPED (also RESTRICTED) |
| SN0 | SN0 product defs (R10K with KONA) | IP27 | linux:arch/mips/include/asm/sn/gda.h:24@db2ddb871435<br>irix-657m-src:irix/include/make/SN0defs:4<br>irix-media 6.5.30:etc/init.d/sn0start@31 | PUBLIC (also SHIPPED, RESTRICTED) |
| SN0XXL | large IP27 (more than 128p) product defs | IP27 | irix-657m-src:irix/include/make/SN0XXLdefs:4 | RESTRICTED |
| SN1 | SN1 product defs (IP33 multi-processor) | IP33 | irix-657m-src:irix/include/make/SN1defs:2 | RESTRICTED |
| SN122U | (?) topology script board name "SN122U", IP53/59 with no CPU plus 2U gives MPX | IP53, IP59 | irix-media 6.5.30:usr/sbin/topology@2638 | SHIPPED; mapping unsure |
| SN12WS | (?) topology script board name for an IP53/59 workstation board ("SN12WS") Note: meaning of SN12 not stated; likely SN1 generation 2 | IP53, IP59 | irix-media 6.5.30:usr/sbin/topology@2615 | SHIPPED; mapping unsure |
| Speedo | Origin 200 (180 to 270 MHz), IP29 Note: the table cites the Wiki<br>Origin 200 (IP29)<br>Origin 200 (180 MHz), IP29<br>Speedo motherboard variant (IOC3 wiring) Note: the comment says the motherboard IOC3 drives the HUB LED pin, so this is the HUB-based Origin 200 board (IP29), not IP30<br>IOC3 on the speedo motherboard (nic driver note, 6.5.5) Note: the comment says the motherboard IOC3 drives the HUB LED pin, so this is the HUB-based Origin 200 board (IP29), not IP30 | IP29 | origami:docs/component-taxonomy.md:97<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table)<br>irix-6.5.5:6.5.5/f/irix/kern/bsd/mips/if_ef.c:897<br>irix-6.5.5:6.5.5/f/irix/kern/io/nic.c:1262 | PUBLIC (also RESTRICTED) |
| Speedo2 | IP35 subtype IP35_O300 (Origin 300) in the OpenBSD boot banner<br>IP35 PROM board-class label "Speedo2 R14K" for class 0x8000<br>Origin 300 (IP45) | IP45 | openbsd-sgi:sys/arch/sgi/sgi/ip27_machdep.c:181@2df91d80c104<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table)<br>firmware 6.5.30/ip35prom.img@517480 | PUBLIC (also SHIPPED) |
| Speedracer | Octane (IP30)<br>Octane and Octane2 (IP30)<br>IP30 (SpeedRacer) board name<br>Pro video board<br>IP30 header (6.5.5 tree header comment)<br>Speedracer Pro Video MAKEDEV entry (6.5.5) | IP30 | netbsd-src:sys/arch/sgimips/README.IPn@07004b2a9dac<br>openbsd-sgi:share/man/man4/man4.sgi/intro.4:105@2df91d80c104<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table)<br>irix-657m-src:irix/kern/io/gioio.c:59<br>irix-657m-src:irix/kern/sys/invent.h:502<br>irix-6.5.5:6.5.5/f/root/usr/include/sys/RACER/IP30.h:18<br>irix-6.5.5:6.5.5/f/eoe/cmd/dev/MAKEDEV:671 | PUBLIC (also RESTRICTED) |
| Terminator | Challenge and Onyx rack, Power-path2 boards (IP25) | IP25 | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table) | PUBLIC |
| Teton | IP26 (Power Indigo2 R8000) cache and DMA comments in the kernel: "Teton only currently supports a 2MB secondary cache" Note: IRIX source spells the IP26 name Teton; the Wiki and NetBSD README.IPn spell it Teuton, NetBSD machtype.h Teton; one name, two spellings, unresolved which SGI meant<br>IP26 Power Indigo2 R8K, written ("Teton") in the NetBSD machine-type table Note: NetBSD README.IPn and the Wiki spell the same IP26 name Teuton; two spellings, unresolved which SGI used<br>IP26 Indigo2 PROM and kernel config name<br>IP26 (Teton) note on ECC memory<br>IP26 stand ide directory | IP26 | netbsd-src:sys/arch/sgimips/include/machtype.h:51@07004b2a9dac<br>irix-657m-src:irix/kern/ml/IP26.c:541<br>irix-657m-src:irix/kern/kcommondefs:47<br>irix-657m-src:stand/arcs/IP26prom/Makefile:3<br>irix-6.5.5:6.5.5/f/irix/kern/os/as_scalls.c:139<br>irix-657m-src:stand/arcs/ide/IP26/teton | PUBLIC (also RESTRICTED) |
| Teuton | Power Indigo2 R8000 (IP26)<br>Power Indigo2 | IP26 | netbsd-src:sys/arch/sgimips/README.IPn@07004b2a9dac<br>wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (IP table, code names table) | PUBLIC |
| Tezro | topology script variable f="Tezro" for an Origin 350-class node with serial prefix P Note: retail name; the same script prints RackTezro | IP53, IP59 | irix-media 6.5.30:usr/sbin/topology@3605 | SHIPPED |
| TIO Test Card | (?) L1 prints "TIO Test Card" (type ^), the SA brick letter; product not stated by the firmware | - | firmware 6.5.30/l1.bin@398917 | PUBLIC; mapping unsure |
| Twibble | (?) string in the Visual Workstation 320/540 PROM and NT HAL data, role unexplained; no other source Note: an unexplained node string next to the bare strings Borg and Hugh; Borg and Hugh are the Wiki codenames for the Visual Workstation 540 and 320 | - | chips:software/visws/firmware.md:49@b807987 | SHIPPED; mapping unsure |
| Twin Tower | Professional Iris and PowerSeries twin tower | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Twister | (?) L1_BRICKTYPE_TWISTER, brick letter 6, commented "IP53 & ROUTER" Note: the Wiki gives IP53 as Chimera; both names label IP53 boards in different sources<br>(?) L1 prints "C (Twister)" for brick type 6 (Cx-brick personality, module literal Twister.c) Note: the product (Origin 3900 Cx-brick vs Origin 350) is stated by the datasheets, not by the string<br>(?) IP35 PROM board-class label "Twister" for class 0x2000 Note: class 0x2000 is inferred to be the Origin 350 / IP53 value; no capture shows the raw word | IP53 | linux-sn2:arch/ia64/include/asm/sn/l1.h:18@641358e48ce9<br>firmware 6.5.30/l1.bin@398763<br>firmware 6.5.30/ip35prom.img@517472 | PUBLIC (also SHIPPED); mapping unsure |
| V-brick | Onyx 3000 InfinitePerformance brick holding one or two VPro V12 pipes | IP35 | SGI Onyx 3000 graphics guide 007-4264-002 | PUBLIC |
| Vortix | (?) L1 prints "C (Vortix)" for brick type @, the four-IP57-node family (inferred: the Altix 3700 Bx2 CR-brick) Note: the Bx2 identification is inferred from the node count; no L1 record from a CR-brick is held | IP57 | firmware 6.5.30/l1.bin@398931 | PUBLIC; mapping unsure |
| Vulcan | Visual Workstation 230 | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| Weirdio | KLCONFIG placeholder for an unrecognised I/O board (class 0 of the I/O boards); a PROM prints WEIRDIO for unknown board types too Note: a catch-all name, not a product; the seed name resolves here<br>PROM name for an unrecognised I/O board type 0x70 in the IP35 PROM board-name table Note: catch-all name | IP27, IP35 | linux:arch/mips/include/asm/sn/klconfig.h:354@db2ddb871435<br>firmware 6.5.30/ip35prom.img@561336 | PUBLIC (also SHIPPED) |
| X-brick | XIO expansion brick Note: brick letter in the L1 firmware tables<br>(?) brick type name in the IO7 PROM table | IP35 | SGI 108-0240-002 pp.2-30 to 2-33<br>firmware 6.5.30/io7prom.bin@1002704 | PUBLIC (also SHIPPED) |

## Graphics

Graphics families, board names printed by `gfxinfo` and `hinv`, and shipped graphics directories. "GR" and similar are board names; family names (Express, Newport) are the codenames.

77 codenames.

| Codename | What it names | IP or part | Sources | Rating |
|---|---|---|---|---|
| Bali | (?) GFXBOARD= BALI, "SN0 with BALI (aka ?) graphics" in product defs; header directory gfx/include/BALI in the 6.5.5 census Note: the comment itself leaves the alias unknown; no public or shipped source names it<br>(?) census of IP30 PROM tree lists gfx/include/BALI headers (bali_context_if.h, bali_gl_if.h)<br>(?) graphics on SN0 (comment says aka ?) Note: unsure (the comment itself leaves the alias unknown) | IP27, IP30 | irix-657m-src:irix/include/make/SN0Bdefs:4<br>irix-657m-src:stand/arcs/IP30prom/Released/census:270 | RESTRICTED; mapping unsure |
| BUZZ | (?) VPro and Odyssey graphics, part name in the chips repo Note: Chips page lists it in parentheses only | - | chips:COVERAGE.md:190@b807987 | UNCLASSIFIED; mapping unsure |
| Clover1 | (?) gfx code name for the 4D/50, 4D/60, 4D/70 graphics (B, G) Note: single post that calls itself a first draft<br>SGI engineer on comp.sys.sgi: 4D/[567]0[G] machines are "internally known as Clover 1"<br>4D/50G and 4D/70G graphics<br>graphics device class name (Clover1 graphics) | IP4 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>usenet <1658@odin.SGI.COM> (Mark Callow, SGI, 1989-11-28)<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:168<br>irix-657m-src:irix/kern/sys/invent.h:306 | PUBLIC (also RESTRICTED) |
| Clover2 | (?) gfx code name for the GT and GTX graphics (4D/70 to 4D/4x0, Crimson) Note: single post that calls itself a first draft<br>4D/50GT, 4D/70GT, GTX graphics (subgroups IP4GT, IP5GT, IP7GT, IP17) | IP4, IP5, IP7, IP9, IP17 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:169 | PUBLIC (also RESTRICTED) |
| Cobalt | Visual Workstation 320 and 540 graphics subsystem | - | chips:devices/README.md:26@b807987 | UNCLASSIFIED |
| CRIME | Moosehead on-board CRIME graphics<br>O2 graphics row (SUBGR CRM)<br>stand graphics directory<br>shipped gfx directory (usr/gfx/CRIME/bin/swapbufd) and IP32CRM arch dir | IP32 | irix-media 6.5-base:usr/gfx/CRIME/bin/swapbufd<br>irix-media 6.5-base:usr/gfx/arch/IP32CRM/libGL.so<br>irix-657m-src:irix/kern/sys/invent.h:319<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:154<br>irix-657m-src:stand/arcs/lib/libsk/graphics/CRIME | SHIPPED (also RESTRICTED) |
| CRM | CRIME subgroup tag; base model of CRIME<br>ucode directory CRM | IP32 | irix-media 6.5-base:usr/gfx/ucode/CRM/accum.mex<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:154<br>irix-657m-src:irix/kern/sys/invent.h:388 | SHIPPED (also RESTRICTED) |
| Da Vinci | (?) gfx code name for the 24-bit, no-Z option on 4D/20 and 4D/25 Note: single post that calls itself a first draft | IP6 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| Eclipse | (?) gfx code name for the VGR2 / GR1 option (B, G, TG) on 4D/20, 4D/25, 4D/30, 4D/35 Note: single post that calls itself a first draft; the same word names the Personal IRIS 4D/2x system, see the systems table<br>GR1 (Eclipse) graphics board | IP6, IP12 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-657m-src:irix/kern/sys/invent.h:303 | PUBLIC (also RESTRICTED) |
| Express | (?) gfx code name for the GR2 family (XS, XS24, XSM, XZ, Elan) on 4D/3x, Indigo, Indigo2, Indy, Crimson Note: single post that calls itself a first draft<br>(?) GR2, GR3 and GR4 Express graphics (Indigo, Indigo2, Indy); VME VGR2 variant Note: Family name; sgistuff does not call it a codename<br>GR2 graphics board family<br>graphics option in the machine-to-graphics table (IP12 to IP28 rows)<br>kernel product for EVEREST R8K with EXPRESS (4D2000E defs)<br>video option class member (kaleidoscope video) | IP12, IP17, IP19, IP20, IP21, IP22, IP25, IP26, IP28 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>http://www.sgistuff.net/hardware/graphics/express.html<br>irix-657m-src:irix/kern/sys/invent.h:313<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:126<br>irix-657m-src:irix/include/make/4D2000Edefs:4<br>irix-657m-src:irix/kern/sys/invent.h:492 | PUBLIC (also RESTRICTED) |
| FireGL | ATI FireGL X1 (R300) and X2 (R350) in the Onyx4 UltimateVision; the Prism uses a FireGL X3 Note: third-party chip names; ATI product names | IP35 | voyager:README.md:3@fcaf7d3 | UNCLASSIFIED |
| GAMERA | Mardi Gras architecture name for HQ4 | - | irix-657m-src:irix/kern/sys/invent.h:374 | RESTRICTED |
| GR1 | (?) board name printed by gfxinfo for Eclipse G and TG graphics Note: single post that calls itself a first draft<br>alias of ECLIPSE in product defs | IP6, IP12 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-657m-src:irix/include/make/4D40defs:5 | PUBLIC (also RESTRICTED) |
| GR2 | (?) board name printed by gfxinfo for Express XS and XS24 Note: single post that calls itself a first draft<br>hinv "Graphics board: GR2"<br>alias of EXPRESS in product defs<br>ucode directory name (EXPRESS ucode) | IP20 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-media 6.5.30/sbin/hinv@59400<br>irix-media 6.5-base:usr/gfx/ucode/GR2/vof/30hz.u<br>irix-657m-src:irix/include/make/4D40Edefs:2<br>irix-657m-src:irix/include/make/4DACENEXdefs:5 | PUBLIC (also SHIPPED, RESTRICTED) |
| GR2-Elan | (?) board name printed by gfxinfo for Express Elan Note: single post that calls itself a first draft | - | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| GR2-XZ | (?) board name printed by gfxinfo for Express XZ Note: single post that calls itself a first draft | - | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| GR2EV | (?) arch directories IP19GR2EV and IP21GR2EV Note: GR2 on Everest, as the suffix EV suggests; not stated | IP19, IP21 | irix-media 6.5-base:usr/gfx/arch/IP19GR2EV/libGL.so | SHIPPED; mapping unsure |
| GR2SH | (?) arch directory IP25GR2SH Note: SH suffix not explained | IP25 | irix-media 6.5-base:usr/gfx/arch/IP25GR2SH/libGL.so | SHIPPED; mapping unsure |
| GR3 | hinv "Graphics board: GR3"<br>GR3 board (GR2 bit) | - | irix-media 6.5.30/sbin/hinv@59328<br>irix-657m-src:irix/kern/sys/invent.h:349 | SHIPPED (also RESTRICTED) |
| GR3-Elan | (?) board name printed by gfxinfo for Express XZ on Indy and Indigo2 Note: single post that calls itself a first draft | - | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| GR4 | Mardi Gras graphics (aka GR4) | IP22, IP28 | irix-657m-src:irix/include/make/4DMGdefs:18<br>irix-657m-src:irix/include/make/T5I2defs:18 | RESTRICTED |
| GR5 | hinv "Graphics board: GR5"<br>GR3 board with 4 GEs (hinv prints GR5-XZ) | IP27, IP30 | irix-media 6.5.30/sbin/hinv@59352<br>irix-media 6.5-base:usr/gfx/arch/IP30GR5/libGL.so<br>irix-657m-src:irix/kern/sys/invent.h:352 | SHIPPED (also RESTRICTED) |
| GT | (?) board name printed by gfxinfo for Clover2 GT Note: single post that calls itself a first draft<br>GT graphics device class (INV_GMDEV) | - | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-657m-src:irix/kern/sys/invent.h:307 | PUBLIC (also RESTRICTED) |
| GTX | (?) board name printed by gfxinfo for Clover2 GTX Note: single post that calls itself a first draft | - | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| GU1 | hinv "Graphics board: GU1"<br>GU1 board | - | irix-media 6.5.30/sbin/hinv@59376<br>irix-657m-src:irix/kern/sys/invent.h:350 | SHIPPED (also RESTRICTED) |
| GU1-Extreme | (?) board name printed by gfxinfo for Extreme graphics Note: single post that calls itself a first draft | - | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| High Impact | hinv prints "High Impact" for the IMPACT graphics board population<br>(?) Impact variant, one GE11 and one RE4 Note: Variant label from a product table; codename status not established | IP28, IP30, GR4 | irix-media 6.5.30:sbin/hinv@58920<br>gr4:AGENTS.md:21@433bc0c | SHIPPED (also UNCLASSIFIED) |
| HILO | alias of KONA in SN0 defs (also Kona bdset in icrash) | IP27 | irix-657m-src:irix/include/make/SN0Kdefs:4<br>irix-6.5.5:6.5.5/f/irix/cmd/icrash/cmds/cmd_gfxinfo.c:85 | RESTRICTED |
| HILO LITE | lite KONA variant on SN0 | IP27 | irix-657m-src:irix/include/make/SN0KLdefs:4 | RESTRICTED |
| IGLOO | (?) IrisGL layer directory usr/gfx/arch/IGLOO (libgl.so sits on OpenGL) Note: software layer name | - | irix-media 6.5-base:usr/gfx/arch/IGLOO/libgl.so | SHIPPED; mapping unsure |
| IMPACT | SGI Impact Graphics, internal architecture name MGRAS / Mardi Gras, hardware designation GR4<br>Linux xtalk widget manufacturer number WIDGET_IMPCT_MFGR_NUM<br>Indigo2 IMPACT graphics (Mardi Gras based)<br>IMPACT video driver and video section (6.5.5 MAKEDEV) | IP22, IP27, IP28, IP30 | linux:arch/mips/include/asm/xtalk/xwidget.h:97@db2ddb871435<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:135<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:145<br>irix-6.5.5:6.5.5/f/eoe/cmd/dev/MAKEDEV:660<br>gr4:AGENTS.md:3@433bc0c | PUBLIC (also RESTRICTED, UNCLASSIFIED) |
| ImpactSR | graphics widget 0xc003<br>hinv graphics names Solid, High, Maximum, Super Solid, High-AA Impact and "SI/ESI with texture option" Note: Solid Impact, High Impact and Maximum Impact are hinv product strings | - | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:40@2df91d80c104<br>irix-media 6.5.30/sbin/hinv@59016 | PUBLIC (also SHIPPED) |
| InfiniteReality | hinv "Graphics board: InfiniteReality", IR2, IR2E, IR3, IR4, "Reality" and "SG2" | - | irix-media 6.5.30/sbin/hinv@58640 | SHIPPED |
| IR | InfiniteReality graphics (INV_IR) | IP19, IP21, IP25 | irix-657m-src:irix/kern/sys/invent.h:318 | RESTRICTED |
| IR2 | InfiniteReality2 graphics | IP19, IP21, IP25 | irix-657m-src:irix/kern/sys/invent.h:320 | RESTRICTED |
| IR2E | InfiniteReality2e graphics | IP25 | irix-657m-src:irix/kern/sys/invent.h:322 | RESTRICTED |
| IR2LITE | (?) graphics class labelled Reality Note: unsure (comment says Reality, class name says IR2LITE) | IP25 | irix-657m-src:irix/kern/sys/invent.h:321 | RESTRICTED; mapping unsure |
| IR3 | InfiniteReality3 graphics | - | irix-657m-src:irix/kern/sys/invent.h:324 | RESTRICTED |
| KONA | KLCONFIG graphics class KLTYPE_GFX_KONA, InfiniteReality on IP27<br>XIO graphics widget 0xc102 (InfiniteReality)<br>Linux xtalk widget manufacturer number WIDGET_KONA_MFGR_NUM<br>Usenet answer: "Kona == Infinite Reality (which you can't get in Octanes)"<br>InfiniteReality graphics for Onyx, Onyx2 and Onyx3000 (IR1 to IR4)<br>InfiniteReality, software name kona.a and konal.so<br>InfiniteReality board (table rows IP19, IP21, IP25 map InfiniteReality to KONA)<br>SN0 product defs for KONA graphics<br>shipped gfx directory and IP27 arch dir<br>KONA name in the IO7 PROM graphics list<br>stand graphics directory<br>ucode directory KONA | IP19, IP21, IP25, IP27, IP35 | linux:arch/mips/include/asm/sn/klconfig.h:374@db2ddb871435<br>openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:42@2df91d80c104<br>linux:arch/mips/include/asm/xtalk/xwidget.h:98@db2ddb871435<br>usenet <ca74qb$9o6$1@pump1.york.ac.uk> (Lewis Saunders, comp.sys.sgi.graphics, 2004-06-09)<br>http://www.sgistuff.net/hardware/graphics/infinitereality.html<br>irix-media 6.5-base:usr/gfx/KONA/bin/ireeprom<br>irix-media 6.5-base:usr/gfx/arch/IP27KONA/libGL.so<br>firmware 6.5.30/io7prom.bin@1002648<br>irix-media 6.5-base:usr/gfx/ucode/KONA/arm1.u<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:217<br>irix-657m-src:irix/include/make/SN0Kdefs:4<br>irix-657m-src:stand/arcs/lib/libsk/graphics/KONA<br>kona:AGENTS.md:9@1b1d2df | PUBLIC (also SHIPPED, RESTRICTED, UNCLASSIFIED) |
| LG1 | (?) board name printed by gfxinfo for Light entry graphics Note: single post that calls itself a first draft<br>hinv "Graphics board: LG1"<br>alias of LIGHT in product defs | IP20 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-media 6.5.30/sbin/hinv@59520<br>irix-657m-src:irix/include/make/4D40Ldefs:2 | PUBLIC (also SHIPPED, RESTRICTED) |
| LG1MC | (?) board name printed by gfxinfo for Light entry graphics on R4000 Indigo Note: single post that calls itself a first draft | - | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| Light | (?) gfx code name for the Indigo Entry option (LG1, LG1MC) Note: single post that calls itself a first draft<br>LG1 graphics board family<br>graphics subgroup on Indigo R4K and Indigo R3000 rows<br>graphics library directory (stand)<br>shipped graphics arch directory IP20LG1MC | IP12, IP17, IP20 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-media 6.5-base:usr/gfx/arch/IP20LG1MC/libgd.so<br>irix-657m-src:irix/kern/sys/invent.h:312<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:124<br>irix-657m-src:stand/arcs/lib/libsk/graphics/LIGHT | PUBLIC (also SHIPPED, RESTRICTED) |
| Mardi Gras | Usenet answer: "MardiGras or MGRAS == Impact in all its various forms"<br>Same as MGRAS, Impact graphics<br>Mardi Gras graphics name in the xtalk interface header<br>graphics widget-type name in the IO7 PROM table | IP22, IP28, IP30, IP35, GR4 | usenet <ca74qb$9o6$1@pump1.york.ac.uk> (Lewis Saunders, comp.sys.sgi.graphics, 2004-06-09)<br>firmware 6.5.30/io7prom.bin@1002664<br>irix-657m-src:irix/kern/sys/xtalk/hq4.h:21<br>gr4:AGENTS.md:3@433bc0c | PUBLIC (also SHIPPED, RESTRICTED, UNCLASSIFIED) |
| Maximum Impact | hinv prints "Maximum Impact" for the IMPACT graphics board population<br>(?) Impact variant, two GE11 and two RE4 (EMX) Note: Variant label from a product table; codename status not established | IP28, IP30, GR4 | irix-media 6.5.30:sbin/hinv@59000<br>gr4:AGENTS.md:22@433bc0c | SHIPPED (also UNCLASSIFIED) |
| MG | (?) ucode directory with mgras_ge files Note: unsure (inferred from file names mgras_ge*) | - | irix-media 6.5-base:usr/gfx/ucode/ge11.bin | SHIPPED; mapping unsure |
| MGRAS | KLCONFIG graphics class KLTYPE_GFX_MGRA, MGRAS graphics on IP27<br>Usenet answer: "MardiGras or MGRAS == Impact in all its various forms, in Indigo2s and Octanes"<br>Impact graphics internal architecture name (Mardi Gras)<br>Mardigras graphics (INV_MGRAS)<br>graphics directory in the shipped gfx tree (usr/gfx/MGRAS/HQ3) | IP22, IP27, IP28, IP30, GR4 | linux:arch/mips/include/asm/sn/klconfig.h:375@db2ddb871435<br>usenet <ca74qb$9o6$1@pump1.york.ac.uk> (Lewis Saunders, comp.sys.sgi.graphics, 2004-06-09)<br>irix-media 6.5-base:usr/gfx/MGRAS/HQ3/ge11dump.HQ3<br>irix-657m-src:irix/kern/sys/invent.h:317<br>gr4:AGENTS.md:3@433bc0c | PUBLIC (also SHIPPED, RESTRICTED, UNCLASSIFIED) |
| Mirage | (?) graphics node name in the IP27 PROM configuration (gfxprobe=mirage_probe) and a JTAG driver in the VENICE graphics library Note: a graphics team credit in the IP19 PROM names "The Mirage Graphics Team"<br>(?) IP19 PROM credit line "The Mirage Graphics Team" Note: the VENICE (RealityEngine) JTAG driver is named mirage_jtag, so Mirage is probably the RealityEngine pipe; not stated<br>(?) VENICE graphics library file "mirage_jtag.c" | IP19, IP21, IP25, IP27 | irix-657m-src:stand/arcs/lib/cfg/IP27conf.cf:24<br>irix-657m-src:stand/arcs/IP19prom/pod.c:1424<br>irix-657m-src:stand/arcs/lib/libsk/graphics/VENICE/promlib.c:1365 | RESTRICTED; mapping unsure |
| MOTHRA | Mardi Gras architecture code 2 | - | irix-657m-src:irix/kern/sys/invent.h:375 | RESTRICTED |
| Newport | (?) gfx code name for the XL option (NG1, 8 or 24 bit, soft Z, REX3) on Indy and Indigo2 Note: single post that calls itself a first draft<br>Indy and Indigo2 XL and Extreme graphics (REX3 class)<br>Named in the SGI credits for parts of the graphics code<br>Newport graphics (REX3 based)<br>graphics option on Indigo2 XL and Indy rows<br>product defs for IP24 with Newport<br>stand graphics directory | IP22, IP24 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>linux:CREDITS:974@db2ddb871435<br>irix-657m-src:irix/kern/sys/invent.h:316<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:134<br>irix-657m-src:irix/include/make/4DCTdefs:2<br>irix-657m-src:stand/arcs/ide/fforward/graphics/NEWPORT<br>chips:COVERAGE.md:95@b807987 | PUBLIC (also RESTRICTED, UNCLASSIFIED) |
| Newpress | (?) gfx code name written "Newpress (Extreme+XL [GU1-Extreme, 32 Z])" on Indigo2 Note: single post that calls itself a first draft; shows NEWPRESS in the restricted table is a real name, not a typo for NEWPORT<br>(?) subgroup tag on the Indigo2 Extreme plus XL row Note: unsure (spelling differs from NEWPORT; may be a typo in the table) | IP22 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:133 | PUBLIC (also RESTRICTED); mapping unsure |
| NEWTON | (?) subgroup tag for Newport on the Indy R5000 row; invent comment says Triton SUBGR tagging Note: unsure (invent comment and table disagree on the scope) | IP22 | irix-657m-src:irix/kern/sys/invent.h:369<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:141 | RESTRICTED; mapping unsure |
| NG1 | (?) board name printed by gfxinfo for Newport XL graphics Note: single post that calls itself a first draft<br>Newport subgroup tag (SUBGR) and shipped ucode directory | IP22 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-media 6.5-base:usr/gfx/ucode/NG1/vof/1024x768_60.u<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:134 | PUBLIC (also SHIPPED, RESTRICTED) |
| ODSY | Odyssey graphics class (INV_ODSY)<br>shipped ucode directory ODSY (buzz_xform.bin) | IP28, IP30, IPXX | irix-media 6.5.30:usr/gfx/ucode/ODSY/buzz_xform.bin<br>irix-657m-src:irix/kern/sys/invent.h:323 | SHIPPED (also RESTRICTED) |
| Odyssey | XIO graphics widget 0xc013<br>OpenBSD driver comment: "SGI VPro (aka Odyssey) Graphics Card"<br>Linux xtalk widget manufacturer number WIDGET_ODYS_MFGR_NUM<br>Usenet answer: "Odyssey == VPro, the Octane 2/Fuel/Tezro boards - V6, V8, V10 and V12"<br>VPro V6 to V12 graphics for Octane2 and IP35 systems (also called odsy)<br>Odyssey graphics product defs (GFXBOARD=ODYSSEY)<br>stand graphics directory odsy_init<br>Odyssey name in the IP30 PROM (odsyReset strings)<br>Odyssey name in the IO7 PROM graphics list | IP27, IP28, IP30, IP35 | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:41@2df91d80c104<br>openbsd-sgi:sys/arch/sgi/xbow/odyssey.c:19@2df91d80c104<br>linux:arch/mips/include/asm/xtalk/xwidget.h:90@db2ddb871435<br>usenet <ca74qb$9o6$1@pump1.york.ac.uk> (Lewis Saunders, comp.sys.sgi.graphics, 2004-06-09)<br>firmware 6.5.30/IP30prom.bin@615824<br>firmware 6.5.30/io7prom.bin@1002680<br>irix-657m-src:irix/include/make/ODYSSEYSIM28defs:10<br>irix-657m-src:stand/arcs/lib/libsk/graphics/ODYSSEY/odsy_init.c:55<br>odsy:AGENTS.md:1@23bc3a0 | PUBLIC (also SHIPPED, RESTRICTED, UNCLASSIFIED) |
| RE | RealityEngine graphics (ucode directory RE, holds the GE10 prom) Note: sure for RealityEngine; unsure that the ucode dir is the same board | - | irix-media 6.5-base:usr/gfx/ucode/RE/GE10prom.u<br>irix-657m-src:irix/kern/sys/invent.h:314 | SHIPPED (also RESTRICTED) |
| Reality | (?) hinv "Graphics board: Reality" (RealityEngine on an IR2-class path) | - | irix-media 6.5.30/sbin/hinv@58768 | SHIPPED; mapping unsure |
| REC | (?) board name printed by gfxinfo for the Venice RealityEngine board set Note: single post that calls itself a first draft | - | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| RES | (?) arch directory IP25RES Note: not stated; sibling of REV and RET | IP25 | irix-media 6.5-base:usr/gfx/arch/IP25RES/libGL.so | SHIPPED; mapping unsure |
| RET | (?) arch directory IP21RET Note: not stated; sibling of REV and RES | IP21 | irix-media 6.5-base:usr/gfx/arch/IP21RET/libGL.so | SHIPPED; mapping unsure |
| REV | (?) board name printed by gfxinfo for RealityEngine2 / VTX Note: single post that calls itself a first draft<br>(?) arch directory IP19REV (RealityEngine2/VTX on IP19, per the REV board name in the chart) | IP19 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-media 6.5-base:usr/gfx/arch/IP19REV/libGL.so | PUBLIC (also SHIPPED); mapping unsure |
| SERVER | (?) arch directory SERVER (no graphics hardware, server-side GL) Note: software layer name | - | irix-media 6.5.30:usr/gfx/arch/SERVER/libGL.so | SHIPPED; mapping unsure |
| SG2 | (?) hinv "Graphics board: SG2" Note: no source says which board this is | - | irix-media 6.5.30/sbin/hinv@58600 | SHIPPED; mapping unsure |
| SKYWR | subgroup for the SKY graphics row; ucode directory in the boot config | IP5, IP7, IP9 | irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:177<br>irix-657m-src:eoe/cmd/initpkg/init.d/configmsg:108<br>irix-media 6.5.30:etc/init.d/configmsg@4311 | SHIPPED (also RESTRICTED) |
| SkyWriter | (?) SGI market name used with VGXT ("Skywriter and VGXT" launched with a terrain demo); chart lists VGXT/SKY under Stapuft Note: Skywriter is a product name in public posts; its link to the VGXT/SKY board rests on the chart | IP7, IP17 | usenet <3E743774.1040600@inet.hr> (2003-03-16) | PUBLIC; mapping unsure |
| Solid Impact | SGI OCTANE Channel Option guide: Solid IMPACT is an MGRAS population (also written SI)<br>hinv prints "Solid Impact" for the IMPACT graphics board population<br>(?) Lowest Impact variant, one GE11 and one RE4, Indigo2 and Octane Note: Variant label from a product table; codename status not established | IP28, IP30, GR4 | SGI 007-3546-001<br>irix-media 6.5.30:sbin/hinv@58904<br>gr4:AGENTS.md:20@433bc0c | PUBLIC (also SHIPPED, UNCLASSIFIED) |
| Stapuft | (?) gfx code name for the VGX and VGXT/SKY graphics (4D/1x0 to 4D/4x0, Crimson); the seed spelling Starpuft occurs nowhere Note: single post that calls itself a first draft<br>(?) same chart as quoted in a reply Note: single post that calls itself a first draft<br>graphics tag on the VGX and SKY rows | IP5, IP7, IP9, IP17 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>usenet <4k8hu2$p3o@sun168.rz.ruhr-uni-bochum.de> (Lukas Wunner, 1996-04-07, quotes the same chart)<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:177 | PUBLIC (also RESTRICTED) |
| Starter | (?) market name written "Starter/Light" for the Indigo Entry option (LG1) Note: single post that calls itself a first draft; "Starter Video" is also a MAKEDEV section, see the options table | IP12, IP20 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| STINGRAY | (?) ucode/vfo directory and tools in the shipped gfx tree (cmb files for 1280x1024 tile modes) Note: a graphics board family; no source states which product | - | irix-media 6.5.30:usr/gfx/STINGRAY/bin/cmp_flash | SHIPPED; mapping unsure |
| Ultra | (?) gfx code name for the Extreme option (GU1-Extreme, 32 Z) on Crimson and Indigo2 Note: single post that calls itself a first draft; resolves the restricted-source row that left ULTRA unsure<br>(?) graphics product name next to EXPRESS and NEWPORT in product defs Note: unsure (name appears only in a product-defs comment) | IP17, IP22 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-657m-src:irix/include/make/4DACENEXdefs:5 | PUBLIC (also RESTRICTED); mapping unsure |
| Venice | (?) gfx code name for the RealityEngine option (REC, RE, REV) Note: single post that calls itself a first draft<br>SGI engineer: "Our Venice machines (marketing buzz words, RealityEngine)"<br>RealityEngine2-class graphics (table pairs VENICE with RealityEngine2)<br>kernel product for EVEREST R8K with VENICE graphics<br>stand graphics library directory | IP5, IP7, IP17, IP19, IP21, IP25 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>usenet <ns5o6r8@fido.asd.sgi.com> (Benjamin Zhu, SGI, 1992-07-28)<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:176<br>irix-657m-src:irix/include/make/4D2000Vdefs:4<br>irix-657m-src:stand/arcs/lib/libsk/graphics/VENICE | PUBLIC (also RESTRICTED) |
| VENICE_GE | VENICE GE10 prom banner strings (VENICE_GE, VENICE_DG) | family, RE | firmware 6.5-base/GE10prom.u@33268 | SHIPPED |
| VGX | (?) board name printed by gfxinfo for Stapuft VGX and VGXT/SKY Note: single post that calls itself a first draft<br>PowerVision graphics | IP5, IP7, IP9, IP17 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>irix-657m-src:irix/kern/sys/invent.h:310 | PUBLIC (also RESTRICTED) |
| VGXT | PowerVision graphics with IMP5s | IP17 | irix-657m-src:irix/kern/sys/invent.h:311 | RESTRICTED |
| Voyager | (?) L1_BRICKTYPE_CHI_CG, brick letter v (Chimera CG graphics brick); the L1 firmware prints the same letter as CG Voyager Note: the Linux name is CHI_CG, letter v; the L1 firmware prints CG Voyager for letter V, the same letter modulo case; the link is not proven<br>(?) L1 prints "CG Voyager" (type V) and "CGN Voyager" (type 0), a CG graphics brick Note: host kernel folds both to CGbrick; which retail product a CG Voyager is stays open<br>shipped gfx tree usr/gfx/VOYAGER and arch IP35VOYAGER (ATI FireGL X1/X2, Onyx4 UltimateVision) Note: voyager repo: "VOYAGER is SGI's name for the board"; a Usenet answer said "Voyager == No idea"<br>ATI R300 and R350 board in the Onyx4 UltimateVision (FireGL X1 and X2); graphics-board tag VOYAGER, library set IP35VOYAGER<br>(?) same thread: "Voyager == No idea" Note: a public answer that does not know the mapping | IP35 | linux-sn2:arch/ia64/include/asm/sn/l1.h:29@641358e48ce9<br>firmware 6.5.30/l1.bin@398833<br>usenet <ca74qb$9o6$1@pump1.york.ac.uk> (Lewis Saunders, comp.sys.sgi.graphics, 2004-06-09)<br>irix-media 6.5.30:usr/gfx/VOYAGER/bin/vpm<br>voyager:AGENTS.md:7@fcaf7d3 | PUBLIC (also SHIPPED) |
| VPro | VPro / Odyssey graphics family (V6, V8, V10, V12)<br>OpenBSD: "SGI VPro (aka Odyssey) Graphics Card"<br>Usenet answer: "Odyssey == VPro, the Octane 2/Fuel/Tezro boards - V6, V8, V10 and V12" | IP30, IP35 | openbsd-sgi:sys/arch/sgi/xbow/odyssey.c:19@2df91d80c104<br>usenet <ca74qb$9o6$1@pump1.york.ac.uk> (Lewis Saunders, comp.sys.sgi.graphics, 2004-06-09)<br>chips:COVERAGE.md:190@b807987 | PUBLIC (also UNCLASSIFIED) |
| VTX | RealityEngine VTX variant | - | irix-657m-src:irix/kern/sys/invent.h:315 | RESTRICTED |
| XGE | (?) arch directory IP22XGE (Indigo2 Express-class graphics variant) | IP22 | irix-media 6.5-base:usr/gfx/arch/IP22XGE/libGL.so | SHIPPED; mapping unsure |

## Chips, ASICs and buses

SGI-designed ASICs and the buses they sit on, with the block names that graphics repositories take from software. Third-party parts are left out unless SGI gave them a name.

104 codenames.

| Codename | What it names | IP or part | Sources | Rating |
|---|---|---|---|---|
| Arsenic | GBE revision 2 chip name: "Distinguishes between GBE vs. Arsenic", ASIC ID 1 for GBE, 2 for Arsenic Note: Arsenic is the O2 GBE revision 2 name in IRIX source; the Visual Workstation uses the same word for its display back end (see Cobalt repo)<br>IP32 PROM images readme: "ARSENIC h/w have not been finalized"<br>Visual Workstation 320/540 display back end (timing, scan-out, palette, gamma, cursor) Note: quotes the Linux kernel documentation: both models "are based around the Cobalt, Lithium, and Arsenic ASICs"<br>(?) Name in a 1999 cached article title Note: Nothing else found in this pass | IP32 | Tech Monitor 1999 article on SGI Lithium, Cobalt and Arsenic (title only; body not read)<br>irix-657m-src:stand/arcs/lib/libsk/graphics/CRIME/crm_init.c:188<br>irix-657m-src:stand/arcs/IP32prom/images/README:37<br>chips:platforms/visws/README.md:99@b807987 | PUBLIC (also RESTRICTED, UNCLASSIFIED) |
| AV1 / AV2 | (?) O2 video option chip names; no source found Note: origin of the names unknown | IP32 | chips:COVERAGE.md:181@b807987 | UNCLASSIFIED; mapping unsure |
| BAU | (?) UV hub sub-block (broadcast assist unit); Linux x86 UV BAU code located, not read | IP93 | chips:COVERAGE.md:165@b807987 | UNCLASSIFIED; mapping unsure |
| Bedrock | IP35 node controller widget 0xc110<br>SN1 node controller ASIC (Origin 300, Fuel, Origin 350, Origin 3000, Onyx 3000, Altix 3000 SN1)<br>SN1 node controller ASIC (Origin 300, Fuel, Origin 350, Origin 3000, Altix 3000)<br>Bedrock/L1 protocol name in the SN1 L1 driver<br>(?) name in the SN0 PROM flash writer and the L1 command list Note: unsure (a hardware or firmware name, role not stated) | IP27, IP35 | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:80@2df91d80c104<br>linux-mips:arch/ia64/sn/io/sn1/l1.c:14 (repo linux-sn1, revision not recorded)<br>firmware 6.5.30/l1.bin@135649<br>irix-657m-src:irix/kern/ml/SN/fprom.c:809<br>chips:COVERAGE.md:145@b807987 | PUBLIC (also SHIPPED, RESTRICTED, UNCLASSIFIED) |
| Bridge | PCI bridge widget 0xc002<br>PCI bridge, Crosstalk to PCI<br>bridge ASIC level 1 diags<br>bridge name in the IO7 PROM diag run string | IP27, IP30, IP35 | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:49@2df91d80c104<br>firmware 6.5.30/io7prom.bin@1006809<br>irix-657m-src:stand/arcs/ide/godzilla/bridge<br>chips:COVERAGE.md:123@b807987 | PUBLIC (also SHIPPED, RESTRICTED, UNCLASSIFIED) |
| Bt445 | Newport DAC<br>Newport RAMDAC | IP22, IP24 | netbsd-src:sys/arch/sgimips/gio/newport.c:478@07004b2a9dac<br>newport:AGENTS.md:12@1496704 | PUBLIC (also UNCLASSIFIED) |
| BUZZ | (?) Odyssey graphics ASIC, "a name from the software" Note: the odsy repository treats it as unverified<br>OpenBSD VPro driver: "Initialise Buzz Graphics Engine", Buzz X-Form and Buzz Raster<br>(?) Odyssey board revision names (Buzz Rev A, Rev B) Note: unsure (revision names inside the ODSY class; not confirmed as a chip) | IP30, IP35 | openbsd-sgi:sys/arch/sgi/xbow/odyssey.c:330@2df91d80c104<br>odsy:AGENTS.md:9@23bc3a0<br>irix-657m-src:irix/kern/sys/invent.h:392<br>irix-657m-src:irix/kern/sys/invent.h:393 | PUBLIC (also SHIPPED, RESTRICTED) |
| CC | (?) Everest/Challenge memory-bus ASIC, unexpanded Note: expansion not verified<br>hinv diagnostic text: "CPU doesn't get interrupts from CC", "CC bus tag data test failed" (Everest CPU-side ASIC) Note: expansion of CC is not stated | IP19, IP21, IP25 | irix-media 6.5.30:sbin/hinv@67384<br>chips:COVERAGE.md:103@b807987 | SHIPPED (also UNCLASSIFIED) |
| CMAP | Newport palette chips | IP22 | newport:AGENTS.md:12@1496704 | UNCLASSIFIED |
| Cobalt | Visual Workstation 320 and 540 system ASIC (CPU, interrupt controller, timer)<br>Visual Workstation 320 and 540 system ASIC, quoted from the Linux kernel documentation<br>(?) Name in a 1999 cached article title | - | Tech Monitor 1999 article on SGI Lithium, Cobalt and Arsenic (title only; body not read)<br>chips:COVERAGE.md:176@b807987<br>chips:platforms/visws/README.md:99@b807987 | PUBLIC (also UNCLASSIFIED) |
| CrayLink | Origin 2000 router ("CrayLink"; the router and metarouter), later called NUMAlink | IP27 | chips:COVERAGE.md:121@b807987 | UNCLASSIFIED |
| CRIME | O2 memory controller and graphics engine | IP32 | linux:arch/mips/sgi-ip32/crime.c:40@db2ddb871435 | PUBLIC |
| Crossbow | XBOW crossbar ASIC for Octane XIO, Origin 2000 and Onyx2; XXBOW and PXBOW are siblings<br>OpenBSD xheart register comment "Crossbow (widget 0) error"<br>XBOW crossbar ASIC for Octane XIO, Origin 2000 and Onyx2 | IP27, IP30 | openbsd-sgi:sys/arch/sgi/xbow/xheartreg.h:59@2df91d80c104<br>chips:COVERAGE.md:122@b807987 | PUBLIC (also UNCLASSIFIED) |
| Crosstalk | XIO link protocol, widgets and fabric (also written XTalk)<br>Linux xtalk.h: "platform-independent crosstalk interface, derived from IRIX" | IP27, IP29, IP30, IP35 | linux:arch/mips/include/asm/xtalk/xtalk.h:6@db2ddb871435<br>chips:COVERAGE.md:126@b807987 | PUBLIC (also UNCLASSIFIED) |
| DG | InfiniteReality geometry distributor; the InfiniteReality chips are GE, RM, DG | IP27 | chips:COVERAGE.md:189@b807987 | UNCLASSIFIED |
| EBUS | (?) EVEREST EBUS (interrupt bus) Note: unsure (directory name only) | IP19, IP21, IP25 | irix-657m-src:stand/arcs/ide/EVEREST/ebus | RESTRICTED; mapping unsure |
| EPC | (?) Everest peripheral controller, role unverified<br>hinv diagnostic text "No EPC chip found on master IO4" | IP19, IP21, IP25 | irix-media 6.5.30:sbin/hinv@66704<br>chips:COVERAGE.md:108@b807987 | SHIPPED (also UNCLASSIFIED) |
| Everest | (?) Everest memory-bus ASIC set (CC, A, D, EPC); role "from the brief", unverified Note: the chips repo marks the expansions unverified<br>(?) Everest memory-bus ASIC set (CC, A, D, EPC) Note: Role taken from the brief in the chips repo; that page marks it unverified | IP19, IP21, IP25 | chips:COVERAGE.md:103@b807987 | UNCLASSIFIED; mapping unsure |
| FCHIP | EVEREST FCHIP TLB and registers | IP19, IP21, IP25 | irix-657m-src:irix/kern/sys/EVEREST/fchip.h:70 | RESTRICTED |
| FCI | (?) VMEbus and HIO interface ("F / FCI"), expansions not verified | IP19, IP21, IP25 | chips:COVERAGE.md:110@b807987 | UNCLASSIFIED; mapping unsure |
| GBE | O2 display back end | IP32 | linux:arch/mips/sgi-ip32/crime.c:78@db2ddb871435 | PUBLIC |
| GE10 | (?) RealityEngine2 geometry engine (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only | - | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| GE11 | IMPACT geometry engine<br>IMPACT geometry engine, 480 MFLOPS each (product guide)<br>shipped IMPACT microcode and dump files ge11.bin, ge11_revB.bin, ge11_revB_HQ4.bin, ge11dump.HQ3 and ge11dump.HQ4 | IP22, IP28, IP30 | irix-media 6.5-base:usr/gfx/ucode/ge11.bin<br>chips:COVERAGE.md:188@b807987<br>gr4:AGENTS.md:12@433bc0c | SHIPPED (also UNCLASSIFIED) |
| GE4 | (?) Clover2 geometry engine (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only | - | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| GE7 | (?) Express geometry engine (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only<br>Express geometry engine (the Express chips: GE7, RE3, VC1, XMAP5)<br>Express geometry engines (eight of them) in the GR2 register map | IP20, IP22 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>netbsd-src:sys/arch/sgimips/gio/grtworeg.h:42@07004b2a9dac<br>chips:COVERAGE.md:187@b807987 | PUBLIC (also UNCLASSIFIED) |
| GE8 | (?) RealityEngine geometry engine (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only | - | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| GIO | GIO and GIO64 bus (Indigo, Indy, Indigo2, Challenge M)<br>SGI GIO bus (IP12 IP20 IP22 IP30 era) | IP12, IP20, IP22, IP30 | linux:arch/mips/include/asm/sgi/gio.h:6@db2ddb871435<br>irix-657m-src:irix/kern/sys/GIO<br>chips:COVERAGE.md:87@b807987 | PUBLIC (also RESTRICTED, UNCLASSIFIED) |
| GM2 | (?) Clover2 graphics manager (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only | - | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| GRU | (?) Altix UV global reference unit driver Note: sub-block of the UV hub; not read by the chips repo | IP93 | linux:drivers/misc/sgi-gru/gru.h:19@db2ddb871435 | PUBLIC; mapping unsure |
| HAL2 | Indy and Indigo2 audio chip<br>(?) Audio chip of Indy and Indigo2 Note: Part name; codename status not checked | IP22, IP24 | netbsd-src:sys/arch/sgimips/hpc/haltwo.c:97@07004b2a9dac<br>linux:CREDITS:974@db2ddb871435 | PUBLIC |
| Heart | Octane system controller widget 0xc001<br>Octane system controller<br>heart ASIC (IP30 memory and interrupt chip)<br>heart name and version note in the IP30 PROM | IP30 | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:73@2df91d80c104<br>openbsd-sgi:sys/arch/sgi/xbow/xheart.c:93@2df91d80c104<br>firmware 6.5.30/IP30prom.bin@114993<br>irix-657m-src:irix/kern/sys/RACER/heart.h:4 | PUBLIC (also SHIPPED, RESTRICTED) |
| HEART_BRIDGE | direct-connect diags directory (heart and bridge) | IP30 | irix-657m-src:stand/arcs/ide/godzilla/heart_bridge | RESTRICTED |
| HIO | (?) HIO and HIO+ mezzanine bus of the IO4 | IP19, IP21, IP25 | chips:COVERAGE.md:102@b807987 | UNCLASSIFIED; mapping unsure |
| Hollywood DSP | Indigo audio block attached to HPC, a 56000-family DSP Note: from shipped 6.5.22 developer headers<br>Audio block attached to HPC, a 56000-family DSP in Indigo R3000 and R4000 | IP12, IP20 | chips:COVERAGE.md:89@b807987 | SHIPPED (also UNCLASSIFIED) |
| HPC1 | Indigo peripheral controller (HPC1 and HPC1.5, IP20 on-board)<br>HPC1 (seeq interface) | IP12, IP20, IP22 | openbsd-sgi:sys/arch/sgi/hpc/if_sq.c:428@2df91d80c104<br>irix-657m-src:irix/kern/bsd/misc/seeq.h:4 | PUBLIC (also RESTRICTED) |
| HPC3 | Indy and Indigo2 peripheral controller (GIO64)<br>HPC3 integrated peripheral chip (IP22 and IP26) | IP22, IP24, IP26, IP28 | openbsd-sgi:sys/arch/sgi/hpc/hpc.c:150@2df91d80c104<br>irix-657m-src:irix/kern/bsd/mips/if_ec2.c:594 | PUBLIC (also RESTRICTED) |
| HQ2 | Express command engine (FIFO, microcode sequencer) Note: names come from software and published documents per the gr2 repository<br>Express command engine: "HQ2 ucode" window in the GR2 register map | IP20, IP22 | netbsd-src:sys/arch/sgimips/gio/grtworeg.h:41@07004b2a9dac<br>gr2:AGENTS.md:14@b47e9b4 | PUBLIC (also UNCLASSIFIED) |
| HQ3 | IMPACT command engine; the IMPACT chips are HQ3, HQ4, GE11, RA, RSS, PP, MGRAS Note: IMPACT programmer guides 007-2917-001, 007-3182-003, 007-3278-001 and 007-3301-001 are listed as the public evidence<br>IMPACT DMA engine HQ3 (the OpenBSD driver does not use it)<br>Mardi Gras architecture code 0 (comment says impact) | IP22, IP28, IP30 | openbsd-sgi:sys/arch/sgi/dev/impact.c:34@2df91d80c104<br>irix-media 6.5-base:usr/gfx/MGRAS/HQ3/ge11dump.HQ3<br>irix-657m-src:irix/kern/sys/invent.h:373<br>chips:COVERAGE.md:188@b807987 | PUBLIC (also SHIPPED, RESTRICTED, UNCLASSIFIED) |
| HQ4 | IMPACT DMA engine HQ4<br>Mardi Gras architecture code 1 (comment says gamera) | IP28, IP30 | openbsd-sgi:sys/arch/sgi/dev/impact.c:34@2df91d80c104<br>irix-657m-src:irix/kern/sys/invent.h:374 | PUBLIC (also RESTRICTED) |
| Hub | Origin node controller widget 0xc101<br>hinv prints "Hardware hub space supported"<br>IP27 node controller (core, PI, MD, NI and window sub-units)<br>SN0 hub chip (HUB1_WAR and HUB2 defines) | IP27, IP29 | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:79@2df91d80c104<br>irix-media 6.5.30/sbin/hinv@50208<br>irix-657m-src:irix/include/make/SN01Sdefs:18<br>irix-657m-src:stand/arcs/IP27prom/bist.h:50<br>chips:COVERAGE.md:120@b807987 | PUBLIC (also SHIPPED, RESTRICTED, UNCLASSIFIED) |
| IA | hinv diagnostic text "IA chip register test failed" (IO4 ASIC) | IP19, IP21, IP25 | irix-media 6.5.30:sbin/hinv@66856 | SHIPPED |
| IA / ID | (?) IO4 board ASICs, roles unverified (not the IP30 IOC4) | IP19, IP21, IP25 | chips:COVERAGE.md:107@b807987 | UNCLASSIFIED; mapping unsure |
| IMP3 | (?) Stapuft VGX image processor (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only | - | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| IMP5 | (?) Stapuft VGXT/SKY image processor (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only | - | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| INT2 | Indigo, Indigo2, Indy interrupt controller (INT3 on later boards) | IP20, IP22 | openbsd-sgi:sys/arch/sgi/localbus/int.c:33@2df91d80c104 | PUBLIC |
| INT3 | (?) interrupt controller (Indigo2 R10K, IP22 variants) Note: whether INT2 and INT3 are one family is open in the chips repo | IP22, IP24 | openbsd-sgi:sys/arch/sgi/localbus/int.c:33@2df91d80c104 | PUBLIC; mapping unsure |
| IOC1 | (?) IP4 and IP6 I/O controller (IOC1/IOC2 chips) Note: NetBSD comment says "IOC1/IOC2 chips on IP4 and ..."<br>IOC1.2 (aka IOC 2) on IP22 boards | IP6, IP10, IP12, IP22 | netbsd-src:sys/arch/sgimips/ioc/oioc.c:28@07004b2a9dac<br>irix-657m-src:irix/kern/ml/IP22.c:562 | PUBLIC (also RESTRICTED) |
| IOC2 | IP4 and IP20-family I/O controller (IOC1/IOC2) | IP20, IP22 | openbsd-sgi:sys/arch/sgi/hpc/hpc.c:72@2df91d80c104 | PUBLIC |
| IOC3 | base I/O controller (Octane, Origin 200/2000, Origin 300)<br>IOC3 I/O controller (godzilla IOC3 diags)<br>IOC3 name in the IO7 PROM | IP27, IP30, IP32, IP35 | openbsd-sgi:sys/arch/sgi/conf/GENERIC-IP30:56@2df91d80c104<br>firmware 6.5.30/io7prom.bin@967362<br>irix-657m-src:stand/arcs/ide/godzilla/ioc3 | PUBLIC (also SHIPPED, RESTRICTED) |
| IOC4 | IP35 base I/O controller<br>IOC4 I/O controller | IP30, IP35 | openbsd-sgi:sys/arch/sgi/conf/GENERIC-IP27:69@2df91d80c104<br>firmware 6.5.30/IP30prom.bin@642225<br>firmware 6.5.30/io7prom.bin@971449 | PUBLIC (also SHIPPED) |
| Lithium | Visual Workstation 320/540 I/O ASIC (two PCI bridges, audio)<br>Visual Workstation 320 and 540 I/O ASIC, quoted from the Linux kernel documentation<br>Visual Workstation 320 and 540 I/O ASIC (two PCI bridges, audio)<br>(?) Name in a 1999 cached article title | - | Tech Monitor 1999 article on SGI Lithium, Cobalt and Arsenic (title only; body not read)<br>chips:COVERAGE.md:178@b807987<br>chips:platforms/visws/README.md:99@b807987 | PUBLIC (also UNCLASSIFIED) |
| MACE | O2 I/O ASIC<br>IP32 MACE Ethernet ASIC<br>mace_ec ide directory<br>mace_ec.c name in IP32 PROM | IP32 | linux:arch/mips/sgi-ip32/crime.c:82@db2ddb871435<br>firmware 6.5-base/ip32prom.image@338208<br>irix-657m-src:irix/kern/bsd/mips/Makefile:48<br>irix-657m-src:stand/arcs/ide/IP32/mace<br>chips:COVERAGE.md:172@b807987 | PUBLIC (also SHIPPED, RESTRICTED, UNCLASSIFIED) |
| MC | (?) Indy, Indigo2 and Challenge M memory controller Note: Linux asm/sgi/mc.h names it<br>Linux mc.h: "Definitions for SGI Memory Controller" (Indy and Indigo2) | IP22, IP24 | linux:arch/mips/include/asm/sgi/mc.h:6@db2ddb871435<br>chips:COVERAGE.md:84@b807987 | PUBLIC (also UNCLASSIFIED); mapping unsure |
| MC3 | hinv diagnostic text "A bus error occurred during MC3 config"<br>EVEREST memory controller (MC3 readme) | IP19, IP21, IP25 | irix-media 6.5.30:sbin/hinv@66140<br>irix-657m-src:stand/arcs/ide/doc/everest/mc3.README | SHIPPED (also RESTRICTED) |
| Moosehead | (?) CRIME graphics board name in an inventory header Note: A comment on the CRIME class define; ia64 header, mapping not checked further | - | linux-mips:include/asm-ia64/sn/invent.h:324 (repo linux-2.4-mips, revision not recorded) | PUBLIC; mapping unsure |
| NUMAlink 3 | SN1 and Origin 3000 router generation, R-brick router (Origin 3000, Onyx 3000, Altix 3300 and 3700) | IP35 | chips:COVERAGE.md:148@b807987 | UNCLASSIFIED |
| NUMAlink 4 | (?) Altix 350, 330, 3700 Bx2, 4700 and 450 router (NL4) | IP57 | firmware 6.5.30/l1.bin@398942<br>chips:COVERAGE.md:149@b807987 | SHIPPED; mapping unsure |
| NUMAlink 5, 6, 7 | (?) UV-generation routers; nothing held | IP93 | chips:COVERAGE.md:150@b807987 | UNCLASSIFIED; mapping unsure |
| PB&J | (?) inferred to be the Odyssey display back end behind the display FIFO Note: inferred only | IP30 | odsy:AGENTS.md:9@23bc3a0 | SHIPPED; mapping unsure |
| PBUS | Indy and Indigo2 peripheral bus behind HPC3<br>OpenBSD hpcreg.h: HPC3 "DMA registers for PBus" channels 0 to 7 | IP22, IP24 | openbsd-sgi:sys/arch/sgi/hpc/hpcreg.h:89@2df91d80c104<br>chips:COVERAGE.md:88@b807987 | PUBLIC (also UNCLASSIFIED) |
| PIC | PCI bridge widget 0xd102<br>PCI interface chip, "key components of the IX-brick architecture" Note: not Xbridge, which is a different chip (007-4365-002 p.10) | IP35 | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:56@2df91d80c104<br>SGI 007-4377-001 p.67 | PUBLIC |
| PP1 | IMPACT pixel processor, two per raster engine on High IMPACT<br>(?) IMPACT register named IMPACTSR_XMAP_PP1SELECT in the OpenBSD driver Note: only a register name; the pixel-processor reading comes from the gr4 repository | IP22, IP30 | openbsd-sgi:sys/arch/sgi/dev/impact.c:338@2df91d80c104<br>gr4:AGENTS.md:13@433bc0c | PUBLIC (also UNCLASSIFIED) |
| PXBow | widget 0xd100 (PXBOW) | - | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:34@2df91d80c104 | PUBLIC |
| RA | (?) IMPACT chip named in the audit; role not identified Note: RA and RSS were not identified by the audit | IP22, IP28, IP30 | chips:COVERAGE.md:188@b807987 | UNCLASSIFIED; mapping unsure |
| RAD | RAD PCI chip (audio class)<br>godzilla RAD directory and sgirad PROM driver name | IP30, IP32, IP35 | firmware 6.5.30/io7prom.bin@1053536<br>irix-657m-src:irix/kern/sys/invent.h:486<br>irix-657m-src:stand/arcs/ide/godzilla/rad | SHIPPED (also RESTRICTED) |
| RAD1 | RAD1 PCI chip (driver directory)<br>stand graphics RAD1 directory | IP22, IP25, IP27, IP30, IP32 | irix-657m-src:irix/kern/io/rad1/rad1drv.c:232<br>irix-657m-src:stand/arcs/lib/libsk/graphics/RAD1 | RESTRICTED |
| RE3 | (?) Express raster engine (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only<br>Express raster engine<br>Express raster engine registers | IP20, IP22 | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft)<br>openbsd-sgi:sys/arch/sgi/gio/grtworeg.h:54@2df91d80c104<br>gr2:AGENTS.md:14@b47e9b4 | PUBLIC (also UNCLASSIFIED) |
| REX | Light (LG1) raster engine ("Light's REX chip") | IP12, IP20 | netbsd-src:sys/arch/sgimips/gio/light.c:41@07004b2a9dac | PUBLIC |
| REX1 | LG1 (Indigo Entry) raster engine | IP20 | newport:AGENTS.md:11@1496704 | UNCLASSIFIED |
| REX3 | Newport raster engine<br>Newport graphics chip | IP22, IP24, REX3 | openbsd-sgi:sys/arch/sgi/gio/newportreg.h:33@2df91d80c104<br>irix-657m-src:stand/arcs/ide/fforward/graphics/NEWPORT/rex3patterns.c:57 | PUBLIC (also RESTRICTED) |
| RM | InfiniteReality raster manager | IP27 | chips:COVERAGE.md:189@b807987 | UNCLASSIFIED |
| RM1 | (?) Clover2 raster manager (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only | - | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| RM4 | (?) RealityEngine raster manager (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only | - | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| RM5 | (?) RealityEngine2 raster manager (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only | - | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| RSS | (?) IMPACT chip named in the audit; role not identified | IP22, IP28, IP30 | chips:COVERAGE.md:188@b807987 | UNCLASSIFIED; mapping unsure |
| RV2 | (?) Clover2 raster unit (named in the graphics chart) Note: single post that calls itself a first draft; role from the chart only | - | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> (Walter Roberson, comp.sys.sgi.hardware, 1996-04-07; he calls it a first draft) | PUBLIC; mapping unsure |
| S1 | (?) Challenge SCSI controller (the name S1 is also used for MACE audio and serial DMA channels) | IP19, IP21, IP25 | chips:COVERAGE.md:109@b807987 | UNCLASSIFIED; mapping unsure |
| SHUB | SN2 node controller (SHub 1 and SHub 2)<br>(?) super hub name in the L1 and SN PROM images Note: unsure (name only) | IP27, IP35, IP41 | linux-sn2:arch/ia64/sn/kernel/setup.c:688@641358e48ce9<br>firmware 6.5.30/l1.bin@152319<br>firmware snprom-10.54/shub1snprom.bin@1787029<br>firmware snprom-10.54/shub2snprom.bin@1931549 | PUBLIC (also SHIPPED) |
| SHub 1 | SN2 node controller, first generation (Altix 330, 350, 3300, 3700 Bx2, Prism)<br>linux-sn2 comment: "WAR addresses for SHUB 1" | IP41, IP57 | linux-sn2:arch/ia64/sn/kernel/setup.c:688@641358e48ce9<br>chips:COVERAGE.md:151@b807987 | PUBLIC (also UNCLASSIFIED) |
| SHub 2 | SN2 node controller, second generation (Altix 4700, 450)<br>linux-sn2: BTE_SHUB2_ERROR error decoding for SHub 2 | IP73, IP75, IP81 | linux-sn2:arch/ia64/include/asm/sn/bte.h:174@641358e48ce9<br>chips:COVERAGE.md:152@b807987 | PUBLIC (also UNCLASSIFIED) |
| SPIDER | (?) Origin 2000 router ASIC, name from recall of public Linux router headers Note: not checked against any header | IP27 | chips:COVERAGE.md:119@b807987 | UNCLASSIFIED; mapping unsure |
| Synergy | (?) SN1 IA-64 processor-side ASIC (Altix 3000 SN1) Note: COVERAGE grades it a stub; public evidence is the Linux 2.5 SN1 IA-64 headers; not found in the current public linux-sn2 tree<br>OpenBSD comment: "access the Synergy registers through the remote HUB interface", brick identification on IP35 | IP35, IP41 | openbsd-sgi:sys/arch/sgi/sgi/ip27_machdep.c:168@2df91d80c104<br>chips:COVERAGE.md:146@b807987 | PUBLIC (also UNCLASSIFIED) |
| TCC | (?) TFP cache controller of the R8000, existence from recall Note: the audit found no source | IP21, IP26 | chips:COVERAGE.md:92@b807987 | UNCLASSIFIED; mapping unsure |
| TE1 | IMPACT texture engine (Texture Engine TE1) | IP22 | gr4:AGENTS.md:11@433bc0c | UNCLASSIFIED |
| TIO | NUMAlink I/O node ASIC (Altix generation I/O nodes)<br>linux-sn2 TIOCX driver message "Found TIO at nasid" | IP57 | linux-sn2:arch/ia64/sn/kernel/tiocx.c:512@641358e48ce9<br>chips:COVERAGE.md:153@b807987 | PUBLIC (also UNCLASSIFIED) |
| TIO:CA | TIO AGP bridge widget 0xe020 | - | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:68@2df91d80c104 | PUBLIC |
| TIO:CP | TIO PCI-X bridge widgets 0xe000 and 0xe010 | - | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:66@2df91d80c104 | PUBLIC |
| TIOCA | TIO AGP bridge | - | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:68@2df91d80c104 | PUBLIC |
| TIOCE | TIO PCI Express bridge | IP57 | linux-sn2:arch/ia64/sn/kernel/io_common.c:529@641358e48ce9 | PUBLIC |
| TIOCP | (?) TIO PCI-X bridge | IP57 | linux-sn2:arch/ia64/sn/kernel/io_common.c:529@641358e48ce9 | PUBLIC; mapping unsure |
| TIOCX | (?) TIO FPGA-port bus glue (SA, Athena, Daytona boards) Note: a glue layer, not a chip | - | linux-sn2:arch/ia64/sn/kernel/tiocx.c:23@641358e48ce9 | PUBLIC; mapping unsure |
| UV hub | Altix UV hub ("SGI UV architectural definitions")<br>Altix UV hub family UV1 to UV5 | IP93 | linux:arch/x86/include/asm/uv/uv_hub.h:6@db2ddb871435<br>chips:COVERAGE.md:164@b807987 | PUBLIC (also UNCLASSIFIED) |
| VC1 | Express video timing, cursor and display ID chip<br>Express video controller registers | IP20, IP22 | netbsd-src:sys/arch/sgimips/gio/grtworeg.h:46@07004b2a9dac<br>gr2:AGENTS.md:14@b47e9b4 | PUBLIC (also UNCLASSIFIED) |
| VC2 | Newport video controller | IP22, IP24 | openbsd-sgi:sys/arch/sgi/gio/newportreg.h:184@2df91d80c104 | PUBLIC |
| VICE | O2 video imaging and compression engine | IP32 | linux:arch/mips/sgi-ip32/crime.c:76@db2ddb871435 | PUBLIC |
| VM2 | Express video memory and Z buffer boards | IP20 | gr2:AGENTS.md:14@b47e9b4 | UNCLASSIFIED |
| XBOW | Crossbow widget, part 0x0000<br>crossbow ASIC (SN0 xbow.h; shared with SpeedRacer)<br>xbow name in the IP30 PROM<br>xbow name in the IO7 PROM | IP27, IP30, IP35 | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:32@2df91d80c104<br>firmware 6.5.30/IP30prom.bin@629168<br>firmware 6.5.30/io7prom.bin@988872<br>irix-657m-src:irix/kern/sys/SN/xbow.h:18<br>irix-657m-src:stand/arcs/ide/godzilla/xbow | PUBLIC (also SHIPPED, RESTRICTED) |
| Xbow ASIC | hinv prints "Xbow ASIC: Revision" | - | irix-media 6.5.30/sbin/hinv@50296 | SHIPPED |
| XBridge | PCI bridge widget 0xd002<br>Origin 300 I/O bridge<br>Origin 300/3000 I/O bridge<br>(?) XBridge name in L1 firmware Note: unsure (string only) | IP30, IP35, IP45 | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:50@2df91d80c104<br>SGI 007-4365-002 p.10<br>firmware 6.5.30/l1.bin@294194<br>chips:COVERAGE.md:141@b807987 | PUBLIC (also SHIPPED, UNCLASSIFIED) |
| XG | (?) InfiniteReality host-interface block (names from the software) Note: a block name, not a retail part | IP27 | kona:AGENTS.md:13@1b1d2df | SHIPPED; mapping unsure |
| XMAP5 | Express window and colour mapper<br>Express window mapper (five of them) | IP20, IP22 | netbsd-src:sys/arch/sgimips/gio/grtworeg.h:52@07004b2a9dac<br>gr2:AGENTS.md:14@b47e9b4 | PUBLIC (also UNCLASSIFIED) |
| XMAP9 | Newport mode and overlay mapper | IP22, IP24 | openbsd-sgi:sys/arch/sgi/gio/newportreg.h:230@2df91d80c104 | PUBLIC |
| XTALK | SGI crosstalk bus (IP27 and IP30) | IP27, IP30 | irix-657m-src:irix/kern/sys/xtalk | RESTRICTED |
| XXBow | widget 0xd000 (XXBOW) | - | openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:33@2df91d80c104 | PUBLIC |

## Options and I/O boards

Video, audio, compression, network and bus-adapter options, as IRIX prints them or as drivers and PROMs name them.

65 codenames.

| Codename | What it names | IP or part | Sources | Rating |
|---|---|---|---|---|
| 7OF9 | flat panel adapter board and panel | - | irix-657m-src:irix/kern/sys/invent.h:574<br>irix-media 6.5.30:sbin/stand/ide.IP32@676409 | SHIPPED (also RESTRICTED) |
| Cad Duo | (?) XIO and PCI option board with no SGI ASIC of its own | IP27, IP30 | chips:COVERAGE.md:201@b807987 | UNCLASSIFIED; mapping unsure |
| CG2 | composite video and genlock board | - | irix-657m-src:irix/kern/sys/invent.h:308 | RESTRICTED |
| Clover | (?) serial driver note: "Clover ports are misnumbered" (cdsio), a board name unrelated to the 4D graphics Clover Note: homonym: Clover1/Clover2 name 4D/50..GTX graphics; this use is for a serial board | - | irix-657m-src:irix/kern/io/cdsio.c:435 | RESTRICTED; mapping unsure |
| CMC | CMC Ethernet board | - | irix-657m-src:irix/kern/sys/invent.h:418 | RESTRICTED |
| Cosmo | Cosmo compression board: kernel major number, MAKEDEV entry and hinv line "Cosmo Compression" Note: Cosmo is a GIO compression option board (C-Cube JPEG); the 6.5.5 header says "Cosmo Compression GIO option board"<br>MAKEDEV entry cosmo<br>Cosmo Compression Indy board in public posts<br>hinv line "Cosmo Compression"<br>compression board (COSMO) | IP22, IP32 | usenet <3u2rcs$are@avalon.imaginet.fr> (1995)<br>irix-media 6.5.30/sbin/hinv@52272<br>irix-6.5.5:6.5.5/f/irix/kern/sys/major.h:186<br>irix-657m-src:eoe/cmd/dev/MAKEDEV:452<br>irix-657m-src:stand/arcs/ide/isddevices/compression/COSMO/cosmo_misc.c:97 | PUBLIC (also SHIPPED, RESTRICTED) |
| Cosmo2 | (?) Cosmo and Cosmo2 video compression boards (C-Cube JPEG with SGI interface ASICs); the audit found nothing<br>cosmo2 (aka impact compression) | IP22, IP27, IP30 | irix-657m-src:irix/kern/sys/invent.h:566<br>chips:COVERAGE.md:202@b807987 | RESTRICTED (also UNCLASSIFIED) |
| Crosstown | cabled XIO link and its adapters (Origin 200 GIGAchannel adapter, Onyx2 Xtown-to-Ktown cable)<br>(?) Cable from the host crossbar to the Ktown board, 800 MB/s each way Note: Name used in one diagram; mapping to Ktown is the repo's | IP27, IP29 | SGI 007-3708-002 GIGAchannel guide; 007-3457-005<br>kona:README.md:32@1b1d2df | PUBLIC (also UNCLASSIFIED) |
| DCD | O2 dual channel option board | IP32 | irix-657m-src:irix/kern/sys/invent.h:573 | RESTRICTED |
| DIVO | hinv line "DIVO Video"<br>DIVO video option | IP35 | irix-media 6.5.30/sbin/hinv@53672<br>firmware 6.5.30/io7prom.bin@1002752<br>irix-657m-src:irix/kern/sys/invent.h:501 | SHIPPED (also RESTRICTED) |
| DM10 | hinv "DMediaPro DM10 FW option" | - | irix-media 6.5.30/sbin/hinv@51378 | SHIPPED |
| DM2 | DMediaPro XG ASIC and GIF FPGA, XT-DIGVID video option on the Octane2 XIO slot | IP30 | chips:COVERAGE.md:192@b807987 | UNCLASSIFIED |
| DM3 | DMediaPro video option for Onyx 350, Onyx 3000 and Tezro (XT-HD / XT-DIGVID) | IP35 | chips:COVERAGE.md:193@b807987 | UNCLASSIFIED |
| DM7 | hinv "DMediaPro DM7 GVO option"<br>(?) SVF image name Note: unsure (file name only) | - | irix-media 6.5.30/sbin/hinv@58554<br>firmware 6.5.30/dm7.svf | SHIPPED |
| DM8 | PCI audio option (M-Audio Revolution 7.1 on ICE1724) for Octane and IP35 | IP30, IP35 | chips:COVERAGE.md:199@b807987 | UNCLASSIFIED |
| ev1 | hinv driver tag for Indy and Indigo2 video "(ev1)" | - | irix-media 6.5.30/sbin/hinv@54080 | SHIPPED |
| EVO | EVO Personal Video option | - | irix-657m-src:irix/kern/sys/invent.h:503 | RESTRICTED |
| Galileo | hinv line "Galileo video"<br>(?) Indigo2 IMPACT video option, SGI ASIC or board unsure<br>Galileo 1.5 video board (video class MGRAS)<br>GALILEO 1.5 register init in IP22 option script<br>video diag directory<br>graphics option note in the machine table (galileo is an option) | IP22, IP28, IP30 | irix-media 6.5.30/sbin/hinv@54384<br>irix-657m-src:irix/kern/sys/invent.h:500<br>irix-657m-src:stand/arcs/ide/IP22/ip22option:1898<br>irix-657m-src:stand/arcs/ide/isddevices/video/GALILEO<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:137<br>chips:COVERAGE.md:197@b807987 | SHIPPED (also RESTRICTED, UNCLASSIFIED) |
| Gigachannel | hinv "Gigachannel unit on" (Origin 200 GIGAchannel adapter) | IP29 | irix-media 6.5.30:sbin/hinv@65064 | SHIPPED |
| GSN | KLCONFIG classes KLTYPE_GSN_A and KLTYPE_GSN_B, the main and auxiliary GSN (HIPPI-6400) board<br>GSN / HIPPI-6400 XIO adapter | IP27 | linux:arch/mips/include/asm/sn/klconfig.h:370@db2ddb871435<br>chips:COVERAGE.md:131@b807987 | PUBLIC (also UNCLASSIFIED); mapping unsure |
| GSNA | (?) GSN type name in the IO7 PROM table | IP35 | firmware 6.5.30/io7prom.bin@1002768 | SHIPPED; mapping unsure |
| GSNB | (?) GSN type name in the IO7 PROM table | IP35 | firmware 6.5.30/io7prom.bin@1002776 | SHIPPED; mapping unsure |
| GTR | GIO-bus token ring board | - | irix-657m-src:irix/kern/sys/invent.h:428 | RESTRICTED |
| HD-DIGVID | hinv "HD-DIGVID High Definition Digital Video" | - | irix-media 6.5.30/sbin/hinv@53184 | SHIPPED |
| HIPPI-Serial | (?) HIO / HIPPI-Serial and FDDI adapters of the Challenge IO4<br>hinv "HIPPI-Serial adapter" | IP19, IP21, IP25, IP27 | irix-media 6.5.30:sbin/hinv@57096<br>chips:COVERAGE.md:102@b807987 | SHIPPED (also UNCLASSIFIED) |
| ICO | IMPACT channel option board | IP28 | irix-657m-src:irix/kern/sys/invent.h:572 | RESTRICTED |
| ImageSync | hinv line "ImageSync board" | - | irix-media 6.5.30/sbin/hinv@58496 | SHIPPED |
| IndigoVideo | hinv line "IndigoVideo board" | - | irix-media 6.5.30/sbin/hinv@52720 | SHIPPED |
| IndyComp | hinv line "IndyComp: unit %d" for the Indy compression board | - | irix-media 6.5.30/sbin/hinv@52232 | SHIPPED |
| Iris Audio Processor | hinv "Iris Audio Processor" versions EMU, MAD, RAD, A3, A2, USB | - | irix-media 6.5.30/sbin/hinv@55160 | SHIPPED |
| Linc | (?) KLCONFIG name for the LINC class of I/O board (DIVO pair uses PCI 10a9:0002 LINC) Note: product not stated by the header | IP27 | linux:arch/mips/include/asm/sn/klconfig.h:368@db2ddb871435 | PUBLIC; mapping unsure |
| ME | Moosehead internal fast Ethernet interface | IP32 | irix-6.5.5:6.5.5/f/irix/kern/bsd/sys/if_me.h:2 | RESTRICTED |
| MENET | (?) MENET: KLCONFIG name of the XIO four-port Ethernet board<br>XIO four-port Ethernet option board with no SGI ASIC | IP27 | linux:arch/mips/include/asm/sn/klconfig.h:360@db2ddb871435<br>chips:COVERAGE.md:201@b807987 | PUBLIC (also UNCLASSIFIED); mapping unsure |
| mgv | hinv driver tag "IMPACT Video (mgv)" | - | irix-media 6.5.30/sbin/hinv@53728 | SHIPPED |
| MSCSI | MSCSI: KLCONFIG name of the XIO four-channel SCSI board<br>XIO four-channel SCSI option board with no SGI ASIC | IP27 | linux:arch/mips/include/asm/sn/klconfig.h:358@db2ddb871435<br>chips:COVERAGE.md:201@b807987 | PUBLIC (also UNCLASSIFIED) |
| MVP | hinv line "Video: MVP unit"<br>Moosehead video ports (video class MVP) | IP32 | irix-media 6.5.30/sbin/hinv@53848<br>irix-media 6.5-base:var/sysgen/system/mvp.sm<br>irix-657m-src:irix/kern/sys/invent.h:497 | SHIPPED (also RESTRICTED) |
| Octane Digital Video | Galileo 1.5 board option for the Octane XIO slot (VGI1 DMA, CC1, CSC, AB, TMI blocks) | IP30 | chips:COVERAGE.md:196@b807987 | UNCLASSIFIED |
| Octane PCI module | three-slot PCI card cage for Octane and Octane2 | IP30 | chips:COVERAGE.md:132@b807987 | UNCLASSIFIED |
| Odyssey L1 Expander | (?) string in the IP35 Odyssey driver object Note: role not stated | IP35 | irix-media 6.5.30:usr/cpu/sysgen/IP35boot/odyssey.a@322313 | SHIPPED; mapping unsure |
| PEREGRINE | Interphase/SGI 4211 Peregrine FDDI board | - | irix-657m-src:irix/kern/sys/invent.h:425 | RESTRICTED |
| PMUX | PALMUX video with PGR graphics | - | irix-657m-src:irix/kern/sys/invent.h:499 | RESTRICTED |
| Presenter | hinv "Presenter adapter board and display"<br>Indy Presenter adapter and panel | IP22 | irix-media 6.5.30/sbin/hinv@52056<br>irix-657m-src:irix/kern/sys/invent.h:570 | SHIPPED (also RESTRICTED) |
| Prisa | hinv "Prisa HIO Dual Fibre Channel" and "Prisa PCI-64 Dual Fibre Channel" Note: vendor product line named by IRIX | IP19, IP21, IP25 | irix-media 6.5.30:sbin/hinv@63008 | SHIPPED |
| QUADATM | (?) type name in the IO7 PROM table (ATM) | IP35 | firmware 6.5.30/io7prom.bin@1002808 | SHIPPED; mapping unsure |
| RASC | (?) FPGA module glue for Altix 350, 3700 and 4700 (candidate); unsure whether it is the bitstream behind TIOCX<br>(?) SGI RASC User's Guide 007-4718-007 (FPGA module); listed by the chips repository, not read Note: which board the guide covers is not checked | IP57, IP73 | SGI 007-4718-007<br>chips:COVERAGE.md:158@b807987 | PUBLIC (also UNCLASSIFIED); mapping unsure |
| SCIP | hinv "SCIP/WD33C95A" SCSI controller name | IP19, IP21, IP25 | irix-media 6.5.30:sbin/hinv@63200 | SHIPPED |
| SD-ANAVID | hinv "SD-ANAVID Standard Definition Analog Video" | - | irix-media 6.5.30/sbin/hinv@53112 | SHIPPED |
| SD-DIGVID | hinv "SD-DIGVID Standard Definition Digital Video" | - | irix-media 6.5.30/sbin/hinv@53256 | SHIPPED |
| SGC | hinv "DVI Capture: SGC"<br>(?) SVF image name Note: unsure (file name only) | - | irix-media 6.5.30/sbin/hinv@53040<br>firmware 6.5.30/sgc.svf@13 | SHIPPED |
| SHIPPI | (?) type name in the IO7 PROM table (HIPPI) | IP35 | firmware 6.5.30/io7prom.bin@1002800 | SHIPPED; mapping unsure |
| Shoehorn | (?) type name in the IO7 PROM table | IP35 | firmware 6.5.30/io7prom.bin@1002784 | SHIPPED; mapping unsure |
| Sirius | hinv line "Sirius video"<br>(?) Onyx RE and RE2 video VME board, ASIC or board unsure | IP19, IP21 | irix-media 6.5.30/sbin/hinv@54120<br>chips:COVERAGE.md:198@b807987 | SHIPPED (also UNCLASSIFIED) |
| Starter | (?) MAKEDEV section "Starter Video" (IndigoVideo / Indy video) Note: likely the Starter/Light entry video; not stated | - | irix-657m-src:eoe/cmd/dev/MAKEDEV:629 | RESTRICTED; mapping unsure |
| TPU | KLCONFIG class KLTYPE_TPU, Tensor Processing Unit XIO board<br>XIO TPU widget 0xc202<br>TPU name in the IO7 PROM table (SN0 TPU slot naming in the kernel source) Note: sure for the name; unsure for the device | IP27, IP35 | linux:arch/mips/include/asm/sn/klconfig.h:369@db2ddb871435<br>openbsd-sgi:sys/arch/sgi/xbow/xbowdevs:43@2df91d80c104<br>firmware 6.5.30/io7prom.bin@1002760<br>irix-657m-src:irix/kern/io/tpu.c:2211 | PUBLIC (also SHIPPED, RESTRICTED) |
| TRAM | IMPACT Rambus texture RAM option | IP22 | gr4:AGENTS.md:11@433bc0c | UNCLASSIFIED |
| VCAM | (?) Challenge and Power Challenge option, role unknown | IP19, IP21 | chips:COVERAGE.md:111@b807987 | UNCLASSIFIED; mapping unsure |
| VICE | hinv line "Vice:"<br>video imaging and compression engine (O2)<br>shipped sysgen subsystem vice.sm | IP32 | irix-media 6.5.30/sbin/hinv@52128<br>irix-media 6.5-base:var/sysgen/system/vice.sm<br>irix-657m-src:irix/kern/sys/invent.h:567<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:154 | SHIPPED (also RESTRICTED) |
| VIGRA | ViGRA 110 and 210 audio boards | - | irix-657m-src:irix/kern/sys/invent.h:482 | RESTRICTED |
| VINO | hinv line "Vino video"<br>video input board (Indy)<br>IP22 video directory<br>shipped sysgen subsystem vino.sm | IP22, IP24 | irix-media 6.5.30/sbin/hinv@54240<br>irix-media 6.5-base:var/sysgen/system/vino.sm<br>irix-657m-src:irix/kern/sys/invent.h:514<br>irix-657m-src:eoe/books/Diskless_AG/ch04.sgm:140<br>irix-657m-src:stand/arcs/ide/IP22/video/VINO | SHIPPED (also RESTRICTED) |
| VO2 | Sirius video option | - | irix-657m-src:irix/kern/sys/invent.h:494 | RESTRICTED |
| VS2 | MultiChannel video option | - | irix-657m-src:irix/kern/sys/invent.h:491<br>irix-media 6.5.30:usr/sbin/vout@469319 | SHIPPED (also RESTRICTED) |
| XPI | GIO-bus FDDI board | - | irix-657m-src:irix/kern/sys/invent.h:427 | RESTRICTED |
| XT-DIGVID | hinv "XT-DIGVID Multi-standard Digital Video" | - | irix-media 6.5.30/sbin/hinv@53336 | SHIPPED |
| XTHD | KLCONFIG KLTYPE_XTHD, the XT-HDTV video option<br>XIO XT-HDTV video option | IP27 | linux:arch/mips/include/asm/sn/klconfig.h:401@db2ddb871435<br>irix-657m-src:irix/kern/sys/invent.h:504 | PUBLIC (also RESTRICTED) |
| Xtown2 | cables connecting each pipe's Ktown2 interface; the same port is printed Crosstown2 XIO port in 007-4377-001 p.67 | IP35 | SGI 007-4264-001 p.20; 007-4377-001 p.67 | PUBLIC |

## Controllers and firmware images

System controllers and the firmware that carries them.

9 codenames.

| Codename | What it names | IP or part | Sources | Rating |
|---|---|---|---|---|
| ELSC | IP27 module controller, host-visible side (later L1)<br>MMSC firmware message "Attempt to set ELSC password failed" | IP27, IP29 | firmware 6.5.30/mmscfw.bin@114932<br>chips:COVERAGE.md:130@b807987 | PUBLIC (also UNCLASSIFIED) |
| IS2 | (?) SVF image name Note: unsure (file name only) | - | firmware 6.5.30/is2.svf | SHIPPED; mapping unsure |
| L1 | L1 system controller, host-visible side<br>brick system controller firmware container; prints brick and router messages such as "Brick has been put into Service Mode."<br>L1 system controller firmware Note: sure (controller name) | IP27, IP35, IP41 | firmware 6.5.30/l1.bin@157817<br>firmware 6.5.30/l1.bin<br>chips:COVERAGE.md:160@b807987 | PUBLIC (also SHIPPED, UNCLASSIFIED) |
| L2 | (?) L2 controller (Altix 4700 per the controller guide); distinct part unsure<br>banner "SGI L2 Controller ROM 0.01" and "SGI L2 Controller Boot Loader"<br>L2 controller ROM Note: sure (controller name) | IP27, IP35, IP73 | firmware 6.5.30/l2.bin@52<br>chips:COVERAGE.md:161@b807987 | PUBLIC (also SHIPPED, UNCLASSIFIED) |
| L3 | (?) L3 controller, named only by an address-type constant<br>(?) L2 recovery text: "Execute the l2recover command on the L3 controller" Note: the L3 controller is named but not described | - | firmware 6.5.30/l2.bin@23551<br>chips:COVERAGE.md:162@b807987 | PUBLIC (also UNCLASSIFIED); mapping unsure |
| MMSC | console prompt "MMSC> " and "Entering MMSC mode" printed by the rack controller firmware<br>MMSC controller firmware Note: sure for the name; unsure for the role | IP27, IP35 | firmware 6.5.30/mmscfw.bin@76904<br>firmware 6.5.30/mmscfw.bin@86098 | PUBLIC (also SHIPPED) |
| MSC | (?) Origin 2000 and Onyx2 module controller (MSC) and rack controller (MMSC) Note: unsure whether MSC is an ASIC or a microcontroller board<br>rack controller messages "<<MSC %c COMING ONLINE>>" and "Entering MSC mode" | IP27 | firmware 6.5.30/mmscfw.bin@112930<br>chips:COVERAGE.md:129@b807987 | PUBLIC (also UNCLASSIFIED) |
| PBAY | (?) power bay image name Note: unsure (file name only) | - | firmware 6.5.30/pbay.bin | SHIPPED; mapping unsure |
| SYSCO | (?) name in the L1 and L2 firmware and the RE root name | IP27, IP35 | firmware 6.5.30/l2.bin@23589<br>firmware 6.5.30/l1.bin@6267764 | SHIPPED; mapping unsure |

## Software projects and release names

IRIX release trees, machine tables and API projects. These are not hardware.

11 codenames.

| Codename | What it names | IP or part | Sources | Rating |
|---|---|---|---|---|
| BONSAI | IP32 debugcard (Bonsai debugcard v2.4 base)<br>IRIX release machine table (machtable.BONSAI)<br>build tree name in the Moosehead generated file (isms/bonsai) | IP32 | irix-657m-src:stand/arcs/IP32prom/debugcard/diags/mem_ECCtst14.c:410<br>irix-657m-src:irix/cmd/mkmachfile/machtable.BONSAI:24<br>irix-657m-src:eoe/books/T_IRIX_Prog/README:146<br>irix-657m-src:irix/kern/ml/MOOSEHEAD/vice_copy.c:28 | RESTRICTED |
| Cosmo3D | SGI scene-graph toolkit (Cosmo3D/Optimizer), named with OpenGL++ and Inventor | - | usenet <3810991F.D117157A@ExpertCity.com> (SGI source, 1999) | PUBLIC |
| Cypress | (?) IRIX release / host name: "building on a Cypress system", "compile under cypress as well as sherwood" | - | irix-657m-src:eoe/cmd/mountcd/iso_types.h:21 | RESTRICTED; mapping unsure |
| Fahrenheit | SGI and Microsoft graphics API project of 1997 to 1999 ("Fahrenheit dead?"); public usenet Note: a project name, not hardware | - | usenet <7v1o6k$83hpe@fido.engr.sgi.com> (SGI engineer, 1999) | PUBLIC |
| FICUS | IRIX release machine table (machtable.FICUS) with BONSAI pairing<br>release named in the top port comment (Ficus/Kudzu, IRIX 6.4+) | - | irix-657m-src:irix/cmd/mkmachfile/machtable.FICUS:32<br>irix-657m-src:eoe/books/T_IRIX_Prog/README:146<br>irix-657m-src:eoe/cmd/top/top-3.4/machine/m_irix.c:20 | RESTRICTED |
| Kudzu | IRIX release (6.5.x), the Kudzu machtable lists the IP35 board; the RE repository kudzu documents IRIX 6.5.22 and 6.5.30 Note: the repository name; the machtable name is IRIX-source only<br>IRIX release machine table (machtable.KUDZU, lists IP35 board)<br>IRIX release note: last release supporting the Indigo2 chassis<br>build flag in the PCI BA driver<br>kudzu release root and ide helper script | IP35 | irix-657m-src:irix/cmd/mkmachfile/machtable.KUDZU:24<br>irix-657m-src:irix/cmd/mkmachfile/machtable.KUDZU:55<br>irix-657m-src:eoe/books/DevDriver_PG/Makefile:176<br>irix-657m-src:irix/kern/io/lio/pciba.c:39<br>irix-657m-src:stand/arcs/ide/do_kudzu<br>kudzu:AGENTS.md:3@5771157 | RESTRICTED (also UNCLASSIFIED) |
| OpenGL++ | SGI scene-graph toolkit that was "never finished nor released" (public posts by SGI engineers) | - | usenet <7v1o6k$83hpe@fido.engr.sgi.com> (SGI engineer, 1999) | PUBLIC |
| Project Reality | Nintendo N64 project Note: Not an SGI product name | - | wiki.preterhuman.net/IP_Numbers(Module_and_system_names) rev 9805 (code names table) | PUBLIC |
| PULPWOOD | IP32 PROM branch (merged up to debugcard v2.4) Note: sure (a branch name of the IP32 PROM source) | IP32 | irix-657m-src:stand/arcs/IP32prom/lib/DBCuartio.c:351 | RESTRICTED |
| SABLE | (?) config name (ifdef SABLE) in SN0 flash tool and IP30 PROM sable dir Note: unsure (the ifdef does not say what SABLE is) | IP30, SN0 | irix-657m-src:irix/cmd/flashio/fprom_sn0.c:332<br>irix-657m-src:stand/arcs/IP30prom/sable | RESTRICTED; mapping unsure |
| Sherwood | (?) IRIX release / build tree name: "the target system will be a Sherwood"; RCS paths use /proj/irix6.5f; also the build tree name printed by Kona firmware Note: which IRIX release Sherwood names is not stated; Cypress is its build-host peer<br>Kona ARM1 microcode prints its build tree name "sherwood-root" in its start-up banner<br>a console log shows the RealityEngine GE ucode banner "(sherwood-root 9410312055" Note: public post that shows the shipped banner; the date string 9410312055 suggests an October 1994 build | - | usenet <mdm-0702961248590001@dolphin.mc.duke.edu> (Objectserver and mediad fix thread)<br>kona:software/ucode/arm1_functions.md:45@1b1d2df<br>irix-6.5.5:6.5.5/f/eoe/cmd/spell/Makefile:19 | PUBLIC (also SHIPPED, RESTRICTED) |

## Conflicts and unsure mappings

These are the places where sources disagree, a name has more than one meaning, or the mapping rests on one source. The
tables mark the same rows with "(?)". Nothing here is settled by preference.

**Asterix, FUEL and SPIKE (IP34).** Asterix is the codename of the Fuel (IP34). Sources: the Wiki's code-name table;
OpenBSD names the IP35 subtype `IP35_FUEL` "Asterix" in `sys/arch/sgi/sgi/ip27_machdep.c`; the IP34 PROM image and the
IP35 PROM both carry the strings `Asterix R14K` and `ASTERIX R14K`; the L1 firmware carries the file name `Asterix.c`.
FUEL is the retail name, not a codename. SPIKE occurs only in the file name of a local IP34 PROM dump
(`fuel-ip34-prom-spike-16m.bin`). It is not inside the image, not in IRIX source, not in the L1, L2 or MMSC images, and
not in any of the reverse-engineering repositories, so it is not accepted as an SGI codename. Open: whether "spike" named a
sample board or the machine the dump came from.

**Teton and Teuton (IP26, Power Indigo2 R8000).** NetBSD `machtype.h` writes `("Teton")`; NetBSD `README.IPn` and the Wiki
write Teuton. IRIX source uses Teton (kernel config name, PROM Makefile, comments). Both spellings are attested; which is
the SGI spelling is open. The kernel comments say "Teton only currently supports a 2MB secondary cache".

**Eclipse.** The Wiki and NetBSD name the Personal IRIS 4D/2x (IP6, IP10) Eclipse. IRIX source and the 1996 Usenet chart
use Eclipse for the GR1 graphics option (VGR2, G, TG) of 4D/20 to 4D/35. One word, two products; the graphics board
shipped in the Eclipse systems, but no source says that is why they share the name.

**Twister, Chimera and IP53.** The L1 firmware prints `C (Twister)` for brick type 6 and the IP35 PROM labels board class
0x2000 `Twister`. The Linux L1 header comments `L1_BRICKTYPE_TWISTER` "IP53 & ROUTER". The Wiki gives IP53 and IP59 as
Chimera (Tezro, Origin 3900, Origin 350, Onyx4), and OpenBSD names the Origin 350 subtype Chimera. The L1 firmware also
prints `Chimera WS`, `Chimera Server` and `Chimera Blade`. Which of Twister and Chimera is the board, the brick or the
product is open. "Twister" is also the name of the National PHY's twisted-pair loopback port, which IRIX's O2 Ethernet
test comments mention; that is not a codename.

**Gemini.** The Wiki's IP115 Altix ICE X twin blade is Gemini. The L1 firmware prints `Gemini` for an SN2 brick type
(letter B) with one IP57 node. Same word, different products.

**Lego.** The Wiki: Origin 2000 and Onyx2 (IP27, IP31). The chips repository: the XTOWN board 030-1280-001 (and it finds
no ASIC named Lego). IRIX 6.5.5 source: a HIPPI-Serial card firmware target ("the Lego HIPPI-Serial card") and a platform
named with speedo and speedracer in cycle-count comments (180 MHz LEGO). The techpubs file name `Lego.front` carries the
name too. The platform reading is the best supported; the board and card uses are unresolved.

**Speedo and IP30.** The Wiki and the component list give Speedo as the Origin 200 (IP29). IRIX 6.5.5 source calls
Speedo a motherboard whose IOC3 drives the HUB LED pin, which makes it a HUB-based IP29 board, not IP30. Speedracer is
IP30.

**Moosehead.** The Wiki, NetBSD and IRIX: the O2 (IP32). An ia64 inventory header in an old linux-mips tree comments the
CRIME class "Moosehead", and OpenBSD's `mavbreg.h` calls the O2 audio/video board "Moosehead". Whether Moosehead names the
system, the CRIME board or the A/V board is open.

**Arsenic.** The Linux kernel documentation and the 1999 trade press name Arsenic as an ASIC of the Visual Workstation
320 and 540 (the display back end). IRIX O2 diagnostics use Arsenic for revision 2 of the O2's display back end (GBE).
Two products use one name.

**Terminator, Eveready, Predator.** The Wiki's IP table lists IP19 as "Ever ready / Terminator" and IP25 as Terminator;
its code-name table gives Terminator as the Challenge/Onyx rack and Eveready as the deskside. Which Everest board carries
Terminator is open.

**IP26 in the MIB table.** `mib.txt` (IRIX source) describes IP26 as "190/195 MHz R10K", the same text as IP25 and IP27.
Every other source (Diskless table, PROM, Wiki, NetBSD) says IP26 is the R8000 Power Indigo2. The MIB line is probably a
copy error; it is recorded, not used.

**Voyager.** A 2004 Usenet answer says "Voyager == No idea". The L1 firmware prints `CG Voyager` and `CGN Voyager` (a
CG graphics brick), the shipped graphics tree has `usr/gfx/VOYAGER` and the arch `IP35VOYAGER`, and the voyager
repository documents the ATI R300/R350 board of the Onyx4 UltimateVision under that tag. The Linux L1 header calls brick
letter v `CHI_CG`; the firmware's V is the same letter modulo case. The link between the brick name and the board is
inferred.

**Vortix.** The L1 `C (Vortix)` type is the only family with four IP57 nodes. The sysco and chips repositories read it as
the Altix 3700 Bx2 CR-brick, from the node count and a user's guide figure; no firmware string says Bx2.

**Single-source Wiki entries.** Jedi (never-produced next generation of the 1600SW) and Kego (Onyx2, "Kona plus Lego",
midplane 030-1066-00x) have one source each. IP1 is marked disputed by the Wiki. IP6.5 and R2300 are queried there.

**Ultra, Newpress and Stapuft (narrowed by public sources).** The restricted source marks ULTRA and NEWPRESS unsure
(NEWPRESS looked like a typo of NEWPORT). A 1996 Usenet chart shows both are real graphics code names: Ultra for Extreme
(GU1-Extreme) and Newpress for Indigo2 Extreme plus XL. The chart is a single post that calls itself a first draft.
Stapuft is the attested spelling of the VGX and VGXT/SKY code name; the seed spelling Starpuft occurs nowhere.

**Bali, Newton and Mirage.** BALI is a graphics board on SN0 whose alias the product-definition comment
leaves as "(aka ?)". NEWTON is a subgroup tag on the Indy R5000 row. Mirage appears as the IP19 PROM's graphics team credit,
a node name in the IP27 configuration and a JTAG driver file for the VENICE (RealityEngine) library; it probably names
the RealityEngine pipe but no source says so.

**Hollywood and Hollywood Light.** Hollywood is the Indigo R3000 (IP12) in the Wiki, NetBSD and Usenet; IRIX source also uses
it for the HPC-1 board and a status LED in the Indigo. "Hollywood light" occurs in one Ethernet driver comment; the
product is not stated.

**Ktown, Xtown, Crosstown.** SGI's own manuals disagree: the rack guide 007-3457-005 separates Xtown (compute-module side)
from Ktown (graphics-module side), while 007-3439-002 p.73 calls the XIO-slot board "the Crosstown (KTOWN) conversion
board". Crosstown2 and Xtown2 label the same port in 007-4264-001 and 007-4377-001.

**Sherwood and Cypress.** IRIX build comments name the build hosts and release trees "Cypress" and "Sherwood", and the Kona
ARM microcode and a 1994 RealityEngine GE banner in a public post both print a `sherwood-root` build tree string. Which IRIX release each names is not
stated anywhere we found.


## Searched and not accepted as SGI codenames

Names the search turned up that are not SGI codenames, or that no source supports. Each says why.

10 codenames.

| Codename | What it names | IP or part | Sources | Rating |
|---|---|---|---|---|
| Cherokee | not an SGI codename: Cherokee International is the maker of the 747 W Octane power supply ("Cherokee PSU") Note: vendor name found by the seed search | IP30 | gr4:references/documents/web-pages/preterhuman-sgi-octane.html:743 | not accepted (PUBLIC source) |
| Flame | Discreet software product on IRIX (framestore Stone+Wire); third party, not an SGI name Note: Discreet Logic product name | - | stonewire:README.md:3@46604d3 | not accepted (PUBLIC source) |
| Inferno | Discreet software product on IRIX; third party, not an SGI name | - | stonewire:README.md:3@46604d3 | not accepted (PUBLIC source) |
| Shamrock | not found as an SGI name; only an EDID vendor and a zip-code table Note: searched Library public roots, IRIX source 6.5.5 and 6.5.7, firmware and the RE repos | - | netbsd-src:sys/dev/videomode/ediddevs@07004b2a9dac | not accepted (PUBLIC source) |
| Sonic | Sonic HDSP audio driver in Stone+Wire builds; third party, not an SGI name | - | stonewire:README.md:23@46604d3 | not accepted (PUBLIC source) |
| SPIKE | (?) appears only as a word in the file name of a local IP34 PROM dump; no source calls it a codename Note: not an SGI codename on current evidence; checked IRIX source, the PROM images, the L1 images and all RE repositories | IP34 | firmware 6.5.30/fuel-ip34-prom-spike-16m.bin (file name only) | not accepted |
| Starpuft | not found in any source under this spelling; the attested name is Stapuft Note: see Stapuft | - | usenet <4k84dq$vj@canopus.cc.umanitoba.ca> | not accepted (PUBLIC source) |
| Teune | (?) name listed in the audit as not found in any source Note: not confirmed as an SGI part | - | chips:COVERAGE.md:90@b807987 | not accepted (UNCLASSIFIED source) |
| Twister | homonym: National DP83843 PHY twisted-pair loopback port, used in the O2 ide test comments Note: a PHY feature name, unrelated to the IP53 board name Twister | IP32 | irix-657m-src:stand/arcs/ide/IP32/mace/enet.c:28 | not accepted (RESTRICTED source) |
| Whistler | not found as an SGI name; "Windows codename Whistler" appears in a public post about Windows Note: Microsoft codename | - | usenet <9hq1ao$p6l$1@fcnews.fc.hp.com> | not accepted (PUBLIC source) |

## What was searched

- **Public sources:** the Higher Intellect IP-numbers page (rev 9805); NetBSD `sys/arch/sgimips` at 07004b2a9dac; OpenBSD
  `sys/arch/sgi` at 2df91d80c104; Linux 7.2-rc7 (db2ddb871435) including `arch/mips/include/asm/sn/klconfig.h`; the linux-sn2 tree
  at 641358e48ce9; linux-mips; comp.sys.sgi Usenet; published SGI manuals by document number.
- **IRIX source:** the public 6.5.7m tree (the product definitions, kernel headers, stand/arcs trees, machine tables, the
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

## Gaps

- The IRIX source was not read in full. Names that appear only in comments of files not opened are missing. The 6.5.5
  tree was searched for the seed names and the earlier targeted list only.
- The shipped kernels (`unix` and the `IP*boot` objects) were searched for known names, not dumped for every candidate
  string. `topology` was read for names; `gfxinfo` was not found at its install path and was not read. `hinv` was read for
  hardware names and skipped for disk, tape and SCSI vendor names.
- The RE repositories were read at top level and through the L1 brick tables; their several hundred device and software pages
  were searched for the seed names only. Chip block names in graphics repositories (HQ2, RE3, GE11 and the like) are
  included from their top-level pages; the full per-chip register lists are not.
- 30 names are UNCLASSIFIED because the only source is an audit page whose basis we could not trace: AV1 / AV2, BAU, Cad Duo, CMAP, CrayLink, DG, DM2, DM3, DM8, FCI, FireGL, HIO, IA / ID, NUMAlink 3, NUMAlink 5, 6, 7, Octane Digital Video, Octane PCI module, PCI shoebox, PCI shoehorn, RA, REX1, RM, RSS, S1, SPIDER, TCC, TE1, TRAM, VCAM, VM2.
- Wiki rows for the Altix ICE and UV IP numbers (IP83 to IP119) have the Wiki as their only source.
- No live web fetch was made for this list. The Wiki and sgistuff pages are the captured copies. The sgistuff graphics
  pages, SGI Depot, the 1999 Tech Monitor article body and the mail archives beyond public-inbox hits were not read. The
  Library has only the article title for Cobalt, Lithium and Arsenic.
- Seed names with no SGI use found: Whistler (Microsoft), Shamrock (vendor and place names only), Starpuft (the name is
  Stapuft), Cherokee (a power-supply vendor). Twibble occurs only as an unexplained string in the Visual Workstation firmware.
  Synergy is in the chips coverage audit only; it was not found in the SN directories of the public linux-sn2 tree. Teton is the IRIX spelling of Teuton.
  Abacus, Athena and Daytona are Altix FPGA bricks and boards named in the Linux L1 header without a product.
