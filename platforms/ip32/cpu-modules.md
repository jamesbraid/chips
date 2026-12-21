# O2 CPU modules: identity words, clocks, caches and part numbers for the RM5271, RM7000A, R12000 and R12000A modules

Question answered: for each processor module SGI shipped for the O2 after the R5000 and R10000 (the 300 MHz RM5271 module, the 350 MHz RM7000A module, the 270 and 300 MHz R12000 modules and the 400 MHz R12000A module), what do real machines print for the identity words and cache sizes, what clocks and strap codes do the modules use, which SGI part numbers do the modules carry, and which of the conflicts between the vendor manuals, the public drivers and earlier readings does the evidence settle. The part-level pages are [devices/rm5271](../../devices/rm5271/README.md), [devices/rm7000a](../../devices/rm7000a/README.md) and [the O2 section of the R10000-family identity page](../../devices/r10000_identity/README.md#r12000-and-r12000a-modules-in-the-o2). The mode-PROM and reset side of the module is [cpu-module-connector.md](cpu-module-connector.md). What the O2 PROM and the IRIX kernel do with each CPU is [../../software/firmware/ip32/prom-r5000.md](../../software/firmware/ip32/prom-r5000.md) and, in the CRIME workspace, the R5000 kernel page.

No hardware was read for this page. Everything below is a published listing, a public driver, a published manual or a reading of a shipped binary recorded elsewhere in these workspaces.

## Ratings

Each row carries one of six ratings: established, observed, software expectation, inferred, approximation or unknown. The repository's own three labels apply as follows: **established** is established for the document or code it names. **observed** is a read in full of a printed line from a real module, established for the text printed and for nothing the print does not show (a clock is not a strap, a name is not a raw word). **software expectation** is what a public driver or shipped binary does, established for that software and at most inferred for the hardware. **inferred** keeps its meaning. **approximation** is not used on this page. **unknown** keeps its meaning and lists the route that would settle it. Notes by other projects and owners (the 600 MHz article, Usenet user statements) may confirm or contradict a fact and never supply one, so a fact that rests only on one is graded **unknown** and named as a report. A pasted listing or boot print is a published capture and stays **observed**; a statement about a clock, a voltage or a part is not a capture. A number that follows from a report by division is **inferred** from the report and carries the report's own grade, unknown.

A listing never makes a part number observed. A part number from a reseller list, a catalogue or a table is at most inferred, from two or more independent listings; a board label in a photo, or an hinv or FRU print, would be observed.

## Sources

- QED, *RM5271 Microprocessor with External Cache Interface*, document revision 1.3 (February 2000), document number RM5271-DS0012000001. Cited as "RM5271 DS" by page.
- PMC-Sierra, *RM7000A Microprocessor with On-chip Secondary Cache Data Sheet*, PMC-2002227 issue 5 (August 2002). Cited as "RM7000A DS".
- NEC, *VR10000 Series 64-/32-bit Microprocessor User's Manual*, fourth edition, March 2001, U10278EJ4V0UM00 (appendices B and C are the R12000 and R12000A differences). Cited as "NEC UM4".
- SGI, *CRIME 1.5 Specification*, revision 0.3 (2 June 1997), page numbers as printed. Cited as "CRIME 1.5".
- SGI, *O2 R5000 Class CPU Upgrade Installation Instructions*, 007-3998-002, and *O2 R5000 Class and RM7000 Class CPU Upgrade Installation Instructions*, 007-3998-003 (August 2001). *O2 R12000A Upgrade Notice*, 007-4323-001 (2000). *O2+ Workstation Hardware Reference Guide*, 007-4486-001. SGI O2+ data sheets, forms 3104 and 3104a.
- Published `hinv` listings and boot prints, cited by newsgroup or list, date and message identifier. All are posts by owners, not captures made here.
- An owner's article on replacing the processor of a 300 MHz module with a 600 MHz part (SGI Depot, "Upgrading an O2 to 600MHz and beyond", text dated 16 November 2003, page last changed 5 February 2005). Cited as "the 600 MHz article". It is first-hand about the module's board, boot-mode PROM, clock and regulator, and third-party.
- Andrej Bukošek, *SGI O2 - Hardware Collection*, "Processor options" table. The page is undated (copyright 2016-2026). https://bukosek.si/hardware/collection/sgi-o2.html, held as a Library cache copy. Cited as "bukosek O2". It gives families (`030-0993-00x`), not suffixes, and cites no source for its table.
- 4dwm.com part-number catalogue, index rows only, from the Library's disposition table for the missing 4dwm root, records 21 (`030-0993-001`), 22 (`030-0994-001`), 23 (`030-1493-001`), 26 (`030-1733-002`), 27 (`030-1529-003`) and 28 (`030-1529-004`). The catalogue was fetched on 2026-08-14 (the Library's acquisition query ledger has the row for that fetch). Cited as "4dwm index". The part pages for these numbers were not retained, so only the index text is held.
- Public drivers: Linux, OpenBSD (`sys/arch/mips64`, `sys/arch/sgi`) and NetBSD (`sys/arch/mips`). Line numbers are from Linux `db2ddb871435`, OpenBSD `2df91d80c104` and NetBSD `07004b2a9dac`.
- The PROM and kernel readings in [../../software/firmware/ip32/prom-r5000.md](../../software/firmware/ip32/prom-r5000.md) and the CRIME workspace's R5000 kernel page. They are cited for what the shipped IP32 PROM (4.8 and 4.18) and the IRIX 6.5.30 IP32 objects do, not re-read here.

Not held: the RM5200 family and RM7000 family user manuals, any RM5271 or RM7000A errata, a module schematic or strap table, and any raw Config word printed by a running O2. The IRIX hinv for an RM7000A O2 module was not found, only the PROM's own `hinv` for one.

## The four modules in one table

Printed lines are quoted from the cited listing. A raw word that no listing prints is marked as derived and its rating says so.

| | RM5271, 300 MHz | RM7000A, 350 MHz | R12000, 270 and 300 MHz | R12000A, 400 MHz |
|---|---|---|---|---|
| SGI name and part | "RM5200" in marketing, "RM5271" in 007-3998-003 p. 3. SGI part `030-1493-001`, description "300MHZ O2 CPU MODULE, RM5200" (reseller stock list, a second reseller post and an owner's post; the owner quotes a trailing "C"). Bare board fabrication number `034-1451-004` rev A (600 MHz article) | "RM7000A 350 MHz" in the O2+ data sheet (form 3104). `030-1733-00x` in the bukosek O2 table and `030-1733-002` in one 4dwm index row (family inferred from two listings, the bukosek O2 table and the 4dwm index; suffix unknown; see [the part numbers](#part-numbers-and-factory-options-seen)). The 600 MHz article says its 350 MHz donor board carries the same fabrication number as the 300 MHz board | `030-0994-001` "270MHZ R12000 CPU MODULE, O2" and `030-0993-001` "300MHZ R12000 CPU MODULE, O2" (family inferred from three listings: the stock list, the 4dwm index and the bukosek O2 table; `-001` inferred from two: the stock list and the 4dwm index) | `030-1529-004` "400MHZ CPU MODULE FOR O2, 2MB" (family inferred from three listings: the stock list, the 4dwm index and the bukosek O2 table; `-004` inferred from two: the stock list and the 4dwm index; the list names no processor, the 4dwm index says R12000A and the bukosek table says R12000; `-003` has one source). SGI calls the part R12000A in the O2+ data sheet and in notice 007-4323-001 |
| PRId, printed | IRIX hinv `R5000 ... Revision: 10.0` (the kernel rewrites implementation `0x28` to `0x23` before it prints). OpenBSD 4.1-current boot print on an O2: `PMC-Sierra RM52X0 CPU rev 10.0 300 MHz` | PROM hinv `350 Mhz RM7000`. Linux `/proc/cpuinfo` `RM7000 V3.3  FPU V2.0` | IRIX hinv `R12000 ... Revision: 2.3` (270 and 300 MHz), `2.1` (one 300 MHz listing). NetBSD boot print `MIPS R12000 CPU (0xe23) Rev. 2.3` | IRIX hinv `R12000 ... Revision: 3.5` (400, one listing prints 401) |
| PRId, raw | `0x000028a0` low 16 bits, derived from the two prints and the PROM's `PRid<impl>=0x28` message. Bits 31:16 unknown | `0x00002733`, Linux boot print on an RM7000 O2, same owner and same revision string as the 350 MHz listing | `0x00000e23` inferred from the NetBSD print of a 2.3 module, which names no clock. `0x0e21` and `0x0e25` derived from printed revisions | `0x0e35` derived from the printed revision. Raw `0x00000e35` is printed by a 360 MHz R12000 in an Origin 200 |
| FCR0 | `0x000028a0` low 16 bits (OpenBSD `RM52X0 FPC rev 10.0`), IRIX prints `Revision: 10.0` | `0x00002720`, Linux boot print on an RM7000 O2 | `0x00000900` (NetBSD print, 2.3); every listing prints FPU `R12010 ... Revision: 0.0` | `0x00000900` derived (same print on every listing); raw `0x00000900` on the Origin 200 |
| Config words | none printed. IC and DC fields 3 and secondary field 1, derived from IRIX sizes and the kernel formulas | none printed. Sizes imply IC 2, DC 2 (PROM prints 16 and 16 Kbytes) | none printed | none printed |
| SysClock | 100 MHz from a crystal and PLL on the module (600 MHz article). 300 MHz is then times 3: mode bits 7:5 = 1 and bit 20 = 0 | 100 MHz by the same article for the 350 donor board, times 3.5: mode bits 7:5 = 5, bit 20 = 1. Count measured at 175.1 MHz by Linux | 100 MHz at 300 MHz (divisor 3, SysClkDiv code `0101`) by CRIME 1.5 Table 5-2. 270 MHz not listed | 100 MHz (divisor 4, SysClkDiv code `0111`) by CRIME 1.5 Table 5-2 |
| L1 | 32 KB I, 32 KB D, two-way, 32-byte lines | 16 KB I, 16 KB D (PROM hinv) | 32 KB I, 32 KB D, two-way. NetBSD: I line 64 bytes, D line 32 bytes | 32 KB I, 32 KB D |
| L2 | 1 Mbyte external, direct mapped (hinv, at least a dozen distinct posts) | 256 Kbytes on chip, four-way (PROM hinv) | 1 Mbyte, two-way, 64-byte line (NetBSD, from the firmware component tree) | 2 Mbytes (hinv, 5 listings) |
| L3 | none | 1024 Kbytes external (PROM hinv, "Ternary") | none | none |
| TLB | 48 pairs | 48 pairs (Linux cpuinfo) | 64 pairs (NetBSD print) | 64 pairs |
| Earliest PROM | 4.11 (surveyed), earliest listing 4.12 | 4.14 (surveyed) | 4.12 (listings) | 4.14 (earliest dated listing, 2001-12-17); 4.13 and 4.18 also listed |

The per-row ratings, sources and caveats are on the part pages. The rest of this page is the cross-part facts and the conflicts.

## Conflicts and what the evidence supports

### SysClock divisors against the 66.67 MHz O2 clock

Taking the 66.67 MHz CRIME timer rate as the processor's SysClock would need a 4.5 multiplier for a 300 MHz RM5271, a 5.25 multiplier for a 350 MHz RM7000A (not in the listed multipliers), and a 270 MHz R12000 has no legal divisor. The evidence does not support that rate.

- CRIME 1.5 §2.2.2 (p. 2-8) gives 66.67 MHz (and 133 MHz) as the two system clock inputs of CRIME, the clock of its memory, rendering and I/O side. Table 5-2 (p. 5-12) and the text above it list a separate processor bus clock for each processor speed: 87.5 MHz at 175 MHz, 97.5 at 195, 90 at 225, 100 at 250, 100 at 300 and 100 at 400, and treat the crossing between the two domains as a synchroniser delay. Table 8-1 (p. 8-5) lists the SysClkDiv codes 3, 4 and 5 for dividers 2, 2.5 and 3. Rating: **established** for what the specification states (a design table of 1997, not a measurement of a shipped module), **inferred** for the shipped 300 and 400 MHz R12000 modules.
- NEC UM4 Table B-1 (p. 346) and Table C-1 (p. 357): at 300 MHz divisor 3 is 100 MHz (code `0101`), at 400 MHz divisor 4 is 100 MHz (code `0111`). Rating: **established**.
- The 600 MHz article says the module's SysClock is 100 MHz from a crystal and PLL on the CPU board, that mode bits 5, 6, 7 and 20 set the multiplier, and that bits 25 and 12 enable the on-chip secondary and the tertiary cache of the RM7000C that the article fits (bit 25 is reserved on the RM5271). A 600 MHz part at times 6 is 100 MHz. Rating: **unknown** (one first-hand third-party report, no capture).
- A Linux boot on a 350 MHz RM7000 O2 prints BogoMIPS 350.20, so Count ran at 175.1 MHz against the CRIME timer's assumed 66,666,500 Hz (Linux `arch/mips/sgi-ip32/ip32-setup.c:66-74`, `arch/mips/include/asm/ip32/crime.h:96`). 350.2 / 3.5 is 100.06 MHz. Rating: **observed** for the Count rate, **inferred** for the multiplier.
- A Usenet post says the 300 MHz module's secondary cache runs at 100 MHz on the board (comp.sys.sgi.hardware, `hq5Lc.4952$iK.795@newsread2.news.atl.earthlink.net`, 2004-07-20), which equals 300 MHz divided by 3. Rating: **unknown** (one user's statement quoted in a reply, no capture).

So the values the evidence supports are: R12000 300 MHz, divisor 3 (SysClkDiv `0101`), and R12000A 400 MHz, divisor 4 (SysClkDiv `0111`), both **inferred** from SGI's own table and NEC's. For the RM5271 (SysClock 100 MHz, times 3: mode bits 7:5 = `001`, bit 20 = 0) and the RM7000A (SysClock 100 MHz, times 3.5: mode bits 7:5 = `101`, bit 20 = 1) the only evidence is the 600 MHz article and the L2/L3 statement, which are third-party notes: **inferred** from them by division, and unknown in the repository's labels. The Count measurement does not discriminate: 350.2 MHz is also 70 MHz times 5. No module's mode word has been printed. The 4.5 multiplier for the RM5271 and EC code 3 (divisor 2, 200 MHz) for the 400 MHz module are not supported by any source. The 270 MHz R12000 has no table row: 90 MHz at divisor 3 reuses the 225 MHz row's clock, 67.5 MHz at divisor 4 and 77.1 MHz at divisor 3.5 are other readings the NEC table allows. Rating: **unknown**, 90 MHz preferred only by the oscillator the table already uses. What settles it: a raw Config read, or the module's boot PROM image.

The SCClkDiv field is also unwritten by any listing. CRIME 1.5 Table 8-1 recommends code 2 (divisor 1.5). That is 200 MHz at 300 MHz (the VR12000 data sheet's SSRAM limit is 200 MHz) and 266.7 MHz at 400 MHz, so a 400 MHz module probably uses code 3 (200 MHz). **Inferred**.

### RM7000A L1: 16 KB and 16 KB against 32 KB and 32 KB

16 KB and 16 KB, four-way. The PROM's own `hinv` on a 350 MHz RM7000 O2 prints `Primary I-cache size: 16 Kbytes`, `Primary D-cache size: 16 Kbytes`, `Secondary cache size: 256 Kbytes` and `Ternary cache size: 1024 Kbytes` (linux-mips list, 2007-07-01, `4687DCE2.8070302@gentoo.org`). The 600 MHz module's IRIX hinv prints 16 and 16 Kbytes with 256 Kbytes and 1 Mbyte (600 MHz article); that module carries an RM7000C swapped into an RM5271 board, so it corroborates the slot's cache split and is not an RM7000A read. Both data sheets say 16 KB. Where 32 and 32 comes from: the same posts describe the RM5200/300 module as 32K/32K with a 1 MB L2, and the RM7000C as 16K/16K with 256K and a 1 MB L3 (Usenet, comp.sys.sgi.hardware, 2004-07-20, above; the 600 MHz article says the same). So 32/32 is the RM5271 module's figure; that it was carried over to the RM7000A by mistake is a guess about how the earlier matrix went wrong, not something a source shows. Rating: 16 and 16 **observed** for a 350 MHz RM7000 O2 module, **established** for the RM7000A part; 32 and 32 for the RM7000A is refuted for the part and has no source.

### PRId implementation byte 0x09 against 0x0e

0x0e. NEC UM4 p. 229 shows `Imp (0x09)` in the PRId figure, and its text gives 0x09 for the R10000 only. A NetBSD boot of an O2 prints `MIPS R12000 CPU (0xe23) Rev. 2.3 with unknown FPC type (0x900) Rev. 0.0` (NYC*BUG dmesgd record, 2020-01-03). Linux (`arch/mips/include/asm/cpu.h:76`), OpenBSD and NetBSD all define the R12000 implementation as 0x0e. A 360 MHz R12000 in an Origin 200 printed `CPU revision is: 00000e35` and `FPU revision is: 00000900` (linux-mips list, `20050305150227.GA27220@spartan.ac.BrockU.CA`, 2005-03-05). The same print shows the R12000's FCR0 implementation byte stays 0x09, so NEC's 0x09 is right for FCR0 and wrong for PRId. Rating: PRId implementation 0x0e **observed** (O2, revision 2.3), **software expectation** from three drivers, **inferred** for 2.1, 2.5 and 3.5 on an O2. The Origin 200 word is a different machine with the same printed revision, so it supports `0x0e35` for the 400 MHz O2 module but does not make it an O2 read.

### DSD (delay speculative dirty)

NEC UM4 (pp. 181-183, 347) makes DSD a boot-selected mode bit (mode word 24:22 = `100`), read-only in Config[24], plus Status[24] for kernel mode. No listing prints a Config word from an O2 R12000, so no module's mode bit is known. What guests do: OpenBSD sets Status.DSD itself for implementation 0x0e on the O2 (`sys/arch/sgi/sgi/ip32_machdep.c:151-156`, comment "R12K O2s must run with DSD on"; the define is `mips_cpu.h:61`, "Only on R12000"), and its author wrote in April 2007 that R12000 systems "are supposed to run with the DSD bit set all the time" (OpenBSD porting log, part 4). That is a reading of the manual, not a module measurement. The CRIME 1.5 reference mode word (Table 8-1) keeps bits 24:22 reserved and zero, but it predates the R12000. No part of the shipped O2 PROM or kernel readings in these workspaces reads Config[24]. Rating: Status.DSD set by a guest **software expectation**; the module's Config[24] **unknown**. A model that sets Config[24] for the 400 MHz module is making a choice the evidence neither supports nor refutes, so it should be a required input.

### Cause vector bit

Two different parts, two different answers, neither read by an O2 guest.

- RM5271 (RM52xx family): bit 23, **software expectation**. Linux gives the Nevada entry the dedicated-vector option (`arch/mips/kernel/cpu-probe.c:1191-1198`), `set_c0_cause(CAUSEF_IV)` in `arch/mips/kernel/traps.c:2226-2229` and `CAUSEF_IV` is bit 23 (`arch/mips/include/asm/mipsregs.h:569`). The data sheet says the vector enable exists and gives no position.
- RM7000A: bit 24, **established** as the data sheet's Table 11 (RM7000A DS p. 41) lists `BD 31, CE 29:28, W2 26, W1 25, IV 24, IP[15:0] 23:8`. That puts bit 23 inside IP[15:0] on this part, not at IV. The watch bits are unknown: the data sheet's watch text says Cause[25:24], Table 11 puts W2 at 26 and W1 at 25, and the family manual puts the same two bits at 27 and 26 (the [RM7000A page](../../devices/rm7000a/README.md) keeps all three). A Watch trap captured on an RM7000A, with Cause read back, would settle them. Linux does not give the RM7000 entry the option (`cpu-probe.c:1199-1213`), so no Linux evidence applies. NetBSD flags both parts `CPU_MIPS_CAUSE_IV` (`mips/mips_machdep.c:380,389`) but never tests it.
- Whether the IRIX kernel or PROM ever sets either bit on an O2 is not shown here. The reading in the CRIME workspace records the kernel zeroing Cause at start. **Unknown** for use, rated as above for position.

### Other conflicts the evidence settles

- **Secondary sizes on the RM5271** (the data sheet says 512 KB or 2 MB in its text and 512 KB, 1 MB or 2 MB in Table 3). The O2 module carries 1 MB: IRIX hinv prints `Secondary unified instruction/data cache size: 1 Mbyte on Processor 0` in every 300 MHz listing that prints the line (at least a dozen distinct posts, 1999-11 to 2004-05, for example `382CBF54.969C6234@sunny.er.usgs.gov`, `20c7143c.0405121109.7fab4866@posting.google.com`), and the O2+ data sheet 3104a lists "RM5200 300 MHz, 1MB L2 cache". **Observed**. The kernel formula `0x80000 << Config[21:20]` (CRIME workspace, R5000 kernel page) then gives Config[21:20] = 1 on the module, which matches the data sheet's rule that those bits come from mode bits 17:16. **Inferred**.
- **The RM5271 module's PRId**: the PROM's own error text `Not supported CPU type. PRid<impl>=0x28` on an O2 fitted with a 300 MHz module and an old PROM (comp.sys.sgi.hardware, linux-mips list, `46D3ABA1.4070907@gentoo.org`, 2007-08-28) shows implementation byte 0x28 straight from the module. **Observed**. That PROM 4.11 and later accept 0x28 is the PROM survey in [../../software/firmware/ip32/prom-r5000.md](../../software/firmware/ip32/prom-r5000.md); the earliest 300 MHz listing is PROM 4.12 (comp.sys.sgi.admin, 1999-11-13). Consistent.
- **L2 line size on the R12000 modules**: CRIME 1.5 Table 8-1 recommends SCBlkSize 1 (32 words, 128 bytes). NetBSD prints a 64-byte line on a 2.3 module, but takes it from the firmware component tree, so it shows what the PROM reports, not Config bit 13. **Inferred** SB = 0 for the 270 and 300 MHz modules, **unknown** for the 400 MHz module.

## Part numbers and factory options seen

From a reseller's stock list posted to comp.sys.sgi.marketplace on 2004-01-26 (message `a47377f9.0401261309.38ca70ab@posting.google.com`, description strings cut at 30 characters). `030-1493-001` is also in a 2002-07-23 reseller post, an owner's post of 2004-05-16 and the 4dwm index (record 23), so it is **inferred** from four independent listings. The R5000 numbers `030-1039-002`, `030-1102-001` and `030-1276-001` are **inferred** from two: the stock list and the 4dwm index (records 12, 13 and 17). Their families are also in the bukosek table. `030-1605-002` is **inferred** from two: the stock list and the 4dwm index (record 55). The R12000, R12000A and RM7000A numbers are graded in the table below.

| Part | 4dwm index text (record) | bukosek O2 table row | Grade |
|---|---|---|---|
| `030-0994-001` | "IP32 o2 270MHz R12000SC processor module w/1MB Secondary Cache" (22) | 270 MHz, 32/32 KB, 1024 KB, `030-0994-00x` | family inferred (3 listings); `-001` inferred (2: list and index) |
| `030-0993-001` | "IP32 o2 300MHz R12000SC processor module w/1MB Secondary Cache" (21) | 300 MHz, 32/32 KB, 1024 KB, `030-0993-00x` | family inferred (3 listings); `-001` inferred (2: list and index) |
| `030-1529-004` | "IP32 o2 400MHz R12000A processor module w/2MB Secondary Cache" (28) | 400 MHz, 32/32 KB, 2048 KB, `030-1529-00x` | family inferred (3 listings); `-004` inferred (2: list and index) |
| `030-1529-003` | same text as `-004` (27) | same family row | family inferred (3 listings); `-003` **unknown**, one source (index) |
| `030-1733-002` | "IP32 o2 350MHz R7000 processor Module w/256KB On Die Secondary Cache, 1MB Third Level Cache" (26) | RM7000 350 MHz, 32/32 KB, "256 + 1024 L3", `030-1733-00x` | family inferred (2 listings: bukosek table, index); `-002` **unknown**, one source (index) |

The stock list has no `030-1733` number. The bukosek table calls the 400 MHz part R12000 and the 4dwm index calls it R12000A; SGI's data sheet says R12000A.

Independence: the 4dwm index text does not copy the stock list. Its wording differs, it gives the L2 size the list omits, and nothing is cut at 30 characters. The bukosek table has no descriptions to copy, gives L1 and L2 sizes the list lacks, and has an RM7000 row the list does not carry. Neither cites a source, so independence is shown by content, not proven. Dates: the stock list is 2004-01-26, the 4dwm catalogue was fetched 2026-08-14, and the bukosek page is undated with no Library capture date recorded. The family grade follows the rule that two independent listings make a family inferred.

| Part | Description as listed | Module |
|---|---|---|
| `030-1039-002` | O2 CPU MODULE,180MHZ,R5000PC | R5000 180 MHz |
| `030-1102-001` | O2 CPU MODULE, 180MHZ, R5000-S | R5000 180 MHz |
| `030-1276-001` | O2 CPU MODULE, 200MHZ R5000-SC | R5000 200 MHz |
| `030-1493-001` | 300MHZ O2 CPU MODULE, RM5200 | RM5271 300 MHz |
| `030-0994-001` | 270MHZ R12000 CPU MODULE, O2 | R12000 270 MHz |
| `030-0993-001` | 300MHZ R12000 CPU MODULE, O2 | R12000 300 MHz |
| `030-1529-004` | 400MHZ CPU MODULE FOR O2, 2MB | 400 MHz O2 module, R12000A by inference |
| `030-1605-002` | 400MHZ R12000 CPU MODULE FOR O | cut off: O2 or Octane not shown |

The same list names motherboards `013-1486-001`, `013-1486-003` and `013-2197-002` as "O2 R5K" and `013-2128-001`, `013-2128-002` and `013-2562-002` as "R10K/R12K", which fits the R12000 modules sitting on the second motherboard family. It lists no RM7000A module. A reseller post of 2002-07-23 (`Xns92545876EBC21magadogfbgorg@207.172.3.55`) also offers `030-1493-001` as "O2 RM5200 cpu modules, 300 mhz". Two form factors exist for the R5000 modules, L-shaped and rectangular, and the upgrade modules shipped by SGI are L-shaped (007-3998-002 and -003).

Factory options: R12000A needs a replacement CPU support bracket (007-4323-001 p. 1); the RM7000 upgrade needs IRIX 6.5.12 or later installed first (007-3998-003 p. 1); the 300 MHz RM5271 under IRIX 6.3 needs the 6.3 release that includes the R10000 and the 6/99 patch set (007-3998-003). The O2+ data sheet form 3104a offers either an R12000A 400 MHz with 2 MB L2 or an RM5200 300 MHz with 1 MB L2, and form 3104 offers an R12000A or an RM7000A 350 MHz with 256 KB L2 and 1 MB tertiary cache (the two sheets are undated; which is later is not shown). Memory ranges are 512 MB to 1 GB for R12000A systems and 256 MB to 1 GB for the other. **Established** as the sheets' statements.

## O2+ product evidence

Rated established for the documents named, and says nothing about the fitted die revision, ASIC revisions or reset straps of any O2+.

- SGI's press release "SGI Introduces New Value-Rich Silicon Graphics O2+ Visual Workstation", 14 August 2001, lists two processor offerings. One is an RM7000A at 350 MHz with a 256 KiB on-chip L2 and a 1 MiB L3, with 256 MB of memory and an 18 GB disk. The other is a MIPS R12000A at 400 MHz with a 2 MB L2, a starting memory of 512 MB and an 18 GB disk. The same release offers 256 MB to 1 GB of SDRAM across the O2+ line. The 1 GB figure is the expansion ceiling, not a starting configuration.
- *Silicon Graphics O2+ Workstation Hardware Reference Guide*, 007-4486-001, printed pages 3 and 4 (PDF 23 and 24) separate the RM7000-class and R12000-class systems, and printed page 7 (PDF 27) gives the network as 10Base-T and 100Base-T.
- The 400 MHz R12000A O2+ module is therefore the 2 MiB L2 module in the table above. No source states its raw PRId, FCR0 or Config word. Revision byte 0x35 is what every retained 400 MHz O2 hinv listing prints, so the full PRId is inferred and not read.

## Unknown, and what would settle it

| Open item | What settles it |
|---|---|
| The mode word of any module (multiplier, SysClkDiv, SCClkDiv, SB, DSD, endianness, Config[21:20] source bits) | A raw Config print from a running O2 (a Linux boot with a one-line read of CP0 Config, or a PROM CP0 dump), or the contents of the module's boot PROM. The 600 MHz article describes the PROM as a Xilinx XC1765E in an eight-lead package that supplies the stream, which narrows what to ask for. It does not reproduce the stream. |
| PRId bits 31:16 and the RM5271's exact raw FCR0 | A Linux or NetBSD boot print on an RM5200 O2 |
| The RM7000A module's board revision, and the suffix of `030-1733-00x` beyond `-002` | A 4dwm part page for `030-1733-002` (not retained), a second listing for any other suffix, or a photograph with the label legible |
| Whether the speed grades of one O2 CPU class share a physical shape, so a photographed module stands for the unphotographed speeds | No source held gives a module's dimensions or board outline. The only shape fact is that the R5000 upgrade modules come in two form factors, L-shaped and rectangular, with SGI's own upgrade modules L-shaped (007-3998-002 and -003). The 270 and 300 MHz R12000 modules carry different part numbers (`030-0994-001`, `030-0993-001`), which does not show their shape differs or matches. Inferred only: modules of one family share a board because they share a connector ([the connector page](cpu-module-connector.md)). Settled by a dimensioned photograph or an SGI service drawing of each speed grade, or by two photographs of different speeds of one class compared at the same scale |
| The suffix of the 400 MHz `030-1529-003` | A second listing, or its 4dwm part page (not retained) |
| An IRIX hinv line for a 350 MHz RM7000A O2 (name and revisions) | A posted listing |
| The 270 MHz R12000 SysClock | A table row, a raw Config print or the module's PROM |
| Errata for the RM5271, RM7000A and R12000A | The vendor errata sheets, none held |
