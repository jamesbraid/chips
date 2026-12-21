# Origin 3000 C-brick

The C-brick is the processor brick of the Origin 3000 family. Its single IP35 board carries
the Bedrock, the processors and the brick's L1 controller. This page records the C-brick facts
that the published SGI manuals state and that the repository did not hold before. It is partial:
the C-brick enclosure, its board and its register behaviour are not covered here. The combined
processor and router brick is in [the Cx-brick notes](cxbrick.md). The Altix 3000 C-brick (3U, two SHub 1 nodes, one internal link
between them, the 3300 and 3700 node) is on [the Altix 3000 page](../sn2/altix-3000.md#short-answers-3300-and-3700-node-chip-internal-channel-router-generation-smallest-cabling).

Each fact carries one label. **Established** means a published manual states it, with the
citation. **Inferred** means reasoned from established facts. **Unknown** means not settled, with
the route that would settle it. The manual citations below were each checked against the retained text of the published manuals.

## Processor clock options

**Established as printed** (`007-4576-006` p. 17). System Controller Software 1.5 adds L1 firmware
support for "R16KA 700MHz and 800MHz" parts, in a release that also names Origin 3900 and Origin
350 bricks. The release does not name the brick type for that line.

**Established as printed** (`007-4364-008` p. 8, 2002). The L3 1.8 update guide lists, among L1
firmware additions, support for "R16K 600-MHz PIMM boards built as R14KA 600-MHz PIMMs", part
`030-1823-001`. The guide's wording leaves open whether the CPU reports as an R16000 or an
R14000A. The guide does not say the board shipped.

**Inferred.** `030-1823-001` is a PIMM, from its place in the L1 firmware section of that guide.
Whether it is a C-brick PIMM is inferred from the guide's title only.

**Unknown.** Whether an 800 MHz C-brick PIMM shipped, and its part number. Whether the
`030-1823-001` boards are C-brick parts. No retained capture of an R16000 C-brick exists in this
repository. Route: a price list, an upgrade bulletin or a `hinv` naming the part.

**Unknown.** Any 1 GHz C-brick part. No published source shows one in a C-brick, so the
question stays open.

**Software expectation, 500 MHz.** The IP35 PROM 6.210 speed table
([the table](../../software/firmware/ip35/ip35-prom-cpu-config-table.md)) has two 500 MHz rows, with Config words `0x549ca985` (8 MiB secondary
cache, row 3) and `0x549aa985` (2 MiB, rows 7 and 9). The board-register class code that selects each is in that table: low
nibble 1 or 6 for the 8 MiB row, `0x8000` code 1 or 2 and `0x4000` code 4 or 6 for the 2 MiB rows. Which of them a 500 MHz
C-brick PIMM presents, and the `hinv` text a C-brick with that part prints, are **unknown**: no capture of a C-brick with 500 MHz
processors is held (the 500 MHz R14000 captures are an Origin 300 and a Fuel). Settled by a `hinv -v` or a PROM
`cpuinfo` from such a C-brick, or a PIMM part list.

**500 MHz cache size, from SGI documents (established).** The internal technical configuration manual `108-0266-001` (printed
p. 28) and the 2000 data sheet `2774` (PDF p. 4) list two PIMM options for the C-brick, a 400 MHz R12000A and a 500 MHz R14000,
and the configuration manual gives 8 MiB per processor for both. So 8 MiB is the documented size for a 500 MHz C-brick PIMM. The
`Speed 250` and `Tap 0xa` that `hinv` prints for it are **inferred**: the same revision 1.4 part at 500 MHz with 8 MB prints exactly that on
Onyx2-family boards, and no C-brick capture at 500 MHz is held.

**600 MHz PIMM, one capture (established as a software report).** A published `hinv` of one Onyx 3000 lists three C-bricks
(modules `001c07`, `001c10` and `001c13`, boards `030-1604-005` and `-006`) with six PIMMs, `030-1734-001` (one) and `-002` (five). All twelve
processors print `600 MHz R14000`, revision 2.4 (ten) or 2.3 (two), and `Scache: Size 8 MB Speed 300 Mhz  Tap 0xa`. The size is IRIX's reading of
the processor's Config0 field, so it reports what the part presented, not a printed label. The 4 MB `Speed 300` prints at 600 MHz come from
Origin 300 and Fuel boards, never a C-brick board, so cache size follows the board, not the clock. No SGI document lists a 600 MHz C-brick PIMM
with a size; the PROM's 600 MHz 8 MiB row (`0x549cab85`) agrees with the capture but is not independent evidence.

**Mixed speeds, established as printed.** `007-4364-007` p. 7 (L3 Controller 1.7) adds L1 support for mixing the R14K 500 MHz PIMM
`030-1520-002` with the R14Ka 500 MHz PIMM `030-1799-001` in one C-brick; mixed-clock systems are therefore valid.

## L1 USB channel

**Established as printed** (`007-4363-001` p. 21; `007-3938-005` pp. 96-97). A C-brick L1 has one
USB channel. The L1 `network` command points that channel at the external L1 port or at the link
port, over USB or RS-422. With no L2 in the system, a workstation running the L3 software attaches
to the L1 port.

**Established as printed** (`007-4364-003` p. 5). The L1 `usb` command reports the statistics of
the L1-to-L2 link.

**Unknown.** Whether the PROM or IRIX ever reach the L1 over this USB channel, rather than over the
Bedrock UART. Route: a boot transcript or a kernel routine that opens the USB path.

## Selected capture and board parts

Two published `hinv -mv` captures of Origin 3000 systems identify the C-brick boards this page refers to. Both are
observed software reports, not board drawings.

- Origin 3200 capture, posted 2010-06-18 (lines 1-57 and 72-75): two C-bricks, modules `001c04` and `001c07`. Each carries
  IP35 board `030-1604-006` revision `-A` (barcodes `LPM600` at `001c04` and `LPM626` at `001c07`) and two `030-1616-002`
  revision `-G` PIMMs. Each module reports four enabled 400 MHz R12000 processors (CPU and FPU revision 3.5), 8 MiB secondary
  cache per processor, 4096 MiB of enabled memory in eight banks labelled `Bank 0` to `Bank 7`, Hub revision 2 at 200 MHz and
  IP35 PROM revision 6.210. Observed.
- Origin 3400 capture, posted 2009-04-06: five C-bricks with the same processor, cache and Hub reports on IP35 board revision
  `-B`; module `001c07` has 5120 MiB (two 1 GiB banks beside the 512 MiB ones) and prints `Premium` on all eight banks
  (lines 1-34, 39-130 and 154-163). Observed.
- Boards `-A` and `-B` are different fitted revisions; the captures do not say what changed. Unknown.
- Reading of the labels, inferred: the eight bank labels are the manuals' banks 0 to 7, so labels 2n and 2n+1 sit on DIMM pair n
  and the 3200 fit is eight 512 MiB banks on four 1 GiB pairs; the capture names no DIMM position. `Standard` and `Premium`
  bank labels correspond to the manuals' two DIMM types (the premium DIMM carries one extra memory chip for directory memory),
  so the 3200 fit uses standard DIMMs; no document ties the label to that chip. The 5120 MiB module is one 2 GiB pair plus
  three 1 GiB pairs, which the pair rule allows (inferred mapping); the extracted mixed-size table of `108-0266-001`
  (Table 8-1, p. 112) lists 5.0 GiB only as combinations with two 2 GiB pairs, so this exact mix is not shown there.
- A module name is rack (three digits), brick-type letter, slot (two digits): `001c04` is rack 001, C-brick, slot 04 (`007-3938-004`,
  printed p. 46). Established as published naming.
- Unknown: the Bedrock silicon revision on the board and whether `Hub revision 2` is the 4-bit revision field of the local
  block (see the transfer section below), the DIMM positions actually fitted, memory interleave, directory layout and ECC
  behaviour. Would be settled by a revision `-A` board drawing plus a public Bedrock specification checked against a
  matching DIMM and Hub identification capture.

## Compute board and local memory (published)

Established as published product description (`007-4311-002` pp. 3, 22-23, 47; `007-4240-002` pp. 115 and 118-120;
`108-0240-002` pp. 2-4 to 2-9; `108-0266-001` pp. 26-29, 110-112 and 143; the page numbers cited are printed pages).

- One Bedrock ASIC; one or two PIMMs, each with two processors and their secondary cache; eight DIMM positions in up to four
  physical pairs. Directory-based coherence spans C-bricks.
- Processors: R12000 at 360 MHz and R12000A at 400 MHz with 4 or 8 MiB cache on the PIMM (`108-0240-002` p. 2-4); the later
  configuration manual lists two PIMM options, 400 MHz R12000A and 500 MHz R14000, each with 8 MiB per processor
  (`108-0266-001` p. 28). The 400 MHz R12000A in the manuals is a product configuration; the inventories label the same
  processors `R12000` revision 3.5, and the two names are not shown to be one naming scheme.
- Local memory 512 MiB to 8 GiB including directory memory, in up to eight banks. Banks 2n and 2n+1 reside on one DIMM pair, both
  DIMMs of a pair match, pairs may differ in size, and memory grows in whole banks of two DIMMs. DIMMs are 256 MiB (standard),
  512 MiB (standard or premium) and 1 GiB (premium) in `108-0240-002` pp. 2-5 to 2-6; eight 512 MiB banks give 4 GiB. The
  configuration manual says pairs sit at DIMM0/1 (pair 0) to DIMM6/7 (pair 3), pair 0 is filled first (p. 111), pair sizes are
  512 MiB, 1 GiB and 2 GiB, the 2 GiB pair needing the premium directory DIMM (p. 110), and a standard DIMM serves systems up
  to 128 processors while premium adds directory memory beyond that (p. 29).
- Address space: each node owns an 8 GiB slice of physical address space, selected by a 7-bit node index above a 33-bit offset
  (`108-0240-002` pp. 2-8 to 2-9).
- Published revisions disagree and the page records both sides without choosing: minimum memory (512 MiB in the feature lists of
  `108-0266-001` p. 27 and both owner's-guide revisions, 256 MiB in its block diagram p. 26 and the "256 Mbytes to 8 GBytes" range
  in `007-4311-002` p. 23; the 256 MiB is probably one bank, inferred); bank count (four banks in `007-4240-002` pp. 118-119,
  four banks in the motherboard summary but banks 0 to 7 in pairs in `007-4240-001` pp. 112-113, eight banks in `108-0240-002`
  and in `108-0266-001` pp. 29 and 110, but four banks of a pair's size on p. 143); secondary cache (4 or 8 MiB per processor in
  `007-4240-001` p. 112, 4 or 8 MiB on the PIMM in `108-0240-002` p. 2-4, 8 MiB in `007-4240-002` p. 118 and
  `108-0266-001` pp. 26 and 28). The inventory's labels follow the eight-bank count. `108-0266-001`'s DIMM table lists a 256 MiB single DIMM, so a 512 MiB pair is the smallest fitted increment; its p. 143 reads one 512 MiB bank minimum and four 2 GiB banks maximum. The Cx-brick addendum `007-4572-001` Table 1 (p. 3) gives "1 to 8 GB" for the Cx-brick, a further minimum-memory statement.
- Cache clock, inferred: the PROM row for the selected 400 MHz, 8 MiB fit is row 4 (word `0x5414a785`, secondary-cache clock
  divisor field 2, cache size field 4), which fits the inventory's 266 MHz secondary-cache clock under the NEC VR10000/VR12000
  manual's field layout. No inventory records the word or the selector nibble that reaches the row.

## Bedrock, NI and I/O routes (published)

Established as published configuration (`007-4311-002` pp. 3, 23, 47; `007-4240-002` pp. 115-118, 121 and 123-125;
`108-0266-001` pp. 27, 95 and 143-144; `108-xxxx-PR2` Table 2-5 p. 2-29 and Table 2-1 p. 2-19).

- The C-brick has one rear `LINK (NI)` NUMAlink3 connector and one rear `XIO (II)` Crosstown2 connector; the Cx-brick addendum
  `007-4572-001` pp. 1-3 confirms one external NUMAlink and one external XIO port on the C-brick (the Cx-brick itself is a
  different enclosure with IP53 node boards). NI attaches to an R-brick or, in an Origin 3200 without an R-brick, to another
  C-brick. XIO attaches to an I/O brick. Channel ratings: 1.6 GB/s per direction on NUMAlink and 1.2 GB/s on Crosstown2
  (`007-4311-002` pp. 23 and 47; `108-0266-001` p. 27). Product ratings, not a timing contract.
- Origin 3200 placement: first C-brick (global master, node 0) at U04, a second at U07, an I-brick at U14; one or two C-bricks and
  at most two I/O bricks, one of them an I-brick (`108-0266-001` pp. 95 and 143-144). The preliminary cabling guide lists a
  roughly 1 m NUMAlink cable from the rack 001 C-brick at U04 to the one at U07 for 4-, 6- and 8-processor 3200 systems and notes
  the link port is unused with one C-brick (`108-xxxx-PR2` Table 2-5). A single C-brick is sold: the configuration guide
  has a 2-processor bundle and a 4-processor single-C-brick bundle, each with one I-brick and one cable (`007-4311-002`
  section 7.5.1, printed pp. 74-76; Appendix A p. 87 "Minimum of one C-brick (2 processors)"). The module names `001c04` and
  `001c07` read as slots 04 and 07, the published placement.
- The cabling guide is preliminary and inconsistent: Figure 2-4 on the same page labels the two C-bricks it draws at U04 and U07
  as `C10` and `C13`; its copyright page says `108-xxxx-PR1` where the title page says `108-xxxx-PR2`. The cable claim rests on the
  table. `108-0266-001` p. 95 says the first C-brick reaches the I-brick "via a NUMAlink cable" in a chapter about Crosstown2
  cables; the owner's guide and `108-0240-002` p. 2-16 put the I-brick on the XIO (Crosstown2) connector, which this page follows.
- Inferred selected topology: the NI cable between `001c04` and `001c07` matches the published cable, and an XIO cable from
  `001c04` to the I-brick is consistent with the first C-brick being the one attached to it. The inventory names the I-brick
  `xtalk` vertices under `001c04` but records no cable ends and no I-brick slot, so it does not establish either cable on the
  fitted system.
- Unknown: NI/II register maps in this board's wiring, link training, routing, request and reply formats, remote-memory
  addressing, timeout and error behaviour, DMA translation and byte placement, and the path from I-brick interrupts to a CPU.
  A cable inventory or a revision A schematic would identify endpoints; transaction observations would separate local memory,
  remote memory, I/O PIO, I/O DMA and interrupt delivery.

### I/O-rack cabling from the C-brick side

Ratings follow [AGENTS.md](../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown. Codes on this page: **E** established, **I** inferred, **U** unknown. Sources: `007-4240-002` Figure 4-2 (p. 123) and Figure 12-9 (p. 222); preliminary
cabling guide `108-xxxx-PR2` Table 2-1 (p. 2-19) and section 2.3.5 (p. 2-155, which reads only "Information to be provided").

| Fact | Grade | Evidence |
| --- | --- | --- |
| The C-brick's I/O cable uses the right-hand rear connector, `XIO (II)`; the left-hand `LINK (NI)` carries NUMAlink. | E | `007-4240-002` Figures 4-2 and 12-9 (the red cables land on the right-hand connector) |
| One C-brick carries one I/O cable; each I/O brick in the drawing is reached by its own C-brick. | E as an example drawing only | Figure 12-9 |
| Which C-brick carries which I/O brick: in the drawing the P-brick goes to the third C-brick from the top and the I-brick to the bottom C-brick (the eighth C-brick, tenth brick from the top) directly above the power bays. Not a rule, not mappable to rack and bay numbers. | E as an example drawing only; U for any real system | Figure 12-9 |
| Crosstown2 cable runs from the C-brick's `XIO (II)` to XIO 10 or XIO 11 on an I-, P- or X-brick, 2 m, same rack or an adjacent rack within 24 U. | E that the table says so; the table is headed "invalid information, needs updating", so the length and the 24 U limit are unreliable | `108-xxxx-PR2` Table 2-1 |
| The cabling guide's I/O interface section has no table, so no published C-brick to I/O-brick list exists in it. | E (absence) | `108-xxxx-PR2` p. 2-155 |

## L1, power and reset (published)

Established as published description (`007-4240-002` pp. 115-116, 118, 121-125, 288; `007-3938-004` printed pp. 21 and 46-47;
`108-0266-001` p. 27).

- The C-brick's L1 is on the IP35 motherboard: it monitors fans, temperature, voltage and LEDs, reads serial identity EEPROMs,
  drives the front display and serves the serial console. C-to-I L1 communication uses the XIO connection; an Origin 3200
  C-brick can talk to another C-brick's L1 through NI. An L2 is optional and attaches at the C-brick's USB L1 port. The brick has
  one DB9 console port and one L1 USB port (`108-0266-001` p. 27).
- Front reset switch: resets processors and ASICs with memory loss. NMI switch: initiates a reset without memory loss.
- L1 knowledge is limited: a C-brick knows its attached I/O brick and, if another C-brick is attached, that C-brick and its I/O
  brick; the `config` command lists them by module name (`007-3938-004` p. 21). The valid brick-type letters are printed
  lowercase: c, i, p, r, x, n, g and an unknown marker (p. 47). The `007-3938-004` file carries `-003` page footers in its command
  chapter, so a quote from it needs the PDF page as well as the printed page.
- Unknown: L1 firmware and controller revision on the fitted boards, identity records, L2 presence, console selection,
  inter-brick management route, power sequence, reset domains, NMI vector and interrupt mask/acknowledge behaviour. The reply that
  names an attached I/O brick is not mapped to the guide's letters (the five letters the PROM classifies are local board types, see
  [the PROM brick class page](../../software/firmware/ip35/ip35-prom-l1-brick-class.md)). A matching L1 identity and console capture plus a controller
  protocol or revision A service specification would settle the management path.

### Node reset: sources, reach and register survival

Reads of the L1 1.44.0 image for the C-brick (package 0), the stock IP35 PROM 6.210 and the IRIX 6.5.30 IP35 kernel, with the
XBridge pin list for the I-brick side. Ratings follow [AGENTS.md](../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown. Codes on this page: **E** established, **I** inferred, **U** unknown.

| Question | Answer | Grade |
|---|---|---|
| Which L1 source drives which reset line? | The `reset` command, a `reset hold` and release pair, the front-panel reset switch and L1 request `0x2001` all drive one group of three Bedrock-control lines (`BEDROCK CNTL 1` bits 0 and 1, `BEDROCK CNTL 2` bit 0) plus a bit in each processor-module expander. The front NMI switch and the `nmi` command drive `BEDROCK CNTL 1` bit 6 alone. `softreset` drives bit 7 alone. | E |
| Which Bedrock input does each line reach? | No source in hand names it. The group is three inputs, or one input through board logic; the soft-reset and NMI bits are two more. | U |
| Is the group the manual's reset with memory loss? | By the manual's wording and by the front switch driving the group, yes; that it covers the whole Bedrock is not shown. | I |
| Does the C-brick's L1 reset reach the I-brick's XBridge? | No L1 path: the reset body writes only the C-brick's own expanders and publishes notices to peers. By the link, yes: the PROM's early II accesses set bit 8 of II link control (`0x400128`), a warm reset down Crosstown2, unconditionally, even with the link down. Only when the link-up bit is set and the far widget-0 part field reads `0xd000`, `0xd100` or 0 does the PROM first write `0xff` to the far end's widget-0 words `0x84` to `0xbc`. The routine has one caller, on the cold-reset path behind a processor-selection test; other paths were not traced. | E (PROM writes); I (XBridge response) |
| Do Bedrock registers survive a supply cycle? | No retention source exists: the L1 holds reset, then switches the node supplies off in reverse table order, so every node-board register loses its contents; after power-up a register the header calls "not reset" holds an undefined value, not zero. | I |
| Which survive a full reset (the L1 group)? | Unknown for every register; the headers state survivors for a "soft reset" or "reset" without naming the line. | U |

What the processors see after the group (U): the PROM branches on Status bits SR and NMI at its reset vector (both set is the NMI
path, SR alone a soft-reset path that leaves the local-block scratch registers untouched, SR clear the cold path that rewrites them).
Whether the group yields cold or soft entry is not shown. The L1 holds both processor modules in reset through their own expander
bits for the whole hold, which makes a cold entry more likely, but a processor-module line is not the Bedrock's SysReset path (I).

Register survival is on the Bedrock local-block page ([Bedrock LB](../../devices/bedrock_lb/README.md#what-survives-a-reset));
the C-brick-specific additions are:

- Scratch 2 is where the kernel stores its restart request word on every node before it sends `0x2001` or resets the network
  interface; the PROM's cold path reads it and rewrites only bits 2:0 (to 7) and bits 43:28 (to 0). Software expectation: it
  survives the L1 group.
- The scratch-3 lock-break path shows the PROM expects a lock left held by a processor reset mid-hold; consistent with
  survival across a processor-side reset (I), but equally with a crashed holder, so it does not show survival across the L1 group.
  The kernel image has no direct access to scratch 3 or 4 under the two address forms searched (a constant pair and the displacement
  form used for scratch 2; other forms are not excluded). The Itanium port names no user of scratch 4. The Bedrock network
  interface has no scratch registers (the Hub had two, at `0x600100` and `0x600108`); scratch 0 to 4
  are local-block registers at `0x608000` to `0x608020`.

Bedrock reset events, by what drives them:

| Event | Driver | Reaches | Grade |
|---|---|---|---|
| L1 reset group | three expander lines plus processor-module bits | Bedrock inputs U; both processor modules | E for source, U for pins |
| L1 `softreset` bit | one expander line | U; a lighter reset by the L1's own separate command | E source, U reach |
| L1 NMI bit | one expander line, idle high, pulsed low | U; the manual says the NMI switch resets "without losing memory" | E source, I effect |
| Local-block soft-reset register (`0x604018`) | a guest write | the Bedrock with a soft reset (header); no IP35 guest writes it (no literal for it in the kernel image; OpenBSD resets through the network interface) | E header; U for what a soft reset keeps |
| Network-interface port reset (`0x680008`) | a guest write after reset-enable (`0x680010`) is 1 | bit 2 the local Bedrock, bit 1 a warm reset to the link peer, bit 0 a link reset out | E header; the kernel writes enable 1 then port reset 6 (local plus warm) |
| II link control bit 8 (`0x400128`) | PROM cold path behind a processor-selection test (other paths not traced) | a warm reset to the I/O link peer | E write, I effect |

What would settle the open survival rows: a register read at PROM hand-off after each reset kind on a real C-brick, or a Bedrock
specification; neither is held.

## Board identity and the stock PROM

### Does the Origin 300 Bedrock contract transfer?

The Bedrock register contract transfers as an inference; the board around it does not.

- Established: an IP35 C-brick has one Bedrock with two processor interfaces, a memory/directory interface, a network interface, an
  I/O interface, a local block and the crossbar. The II faces an I/O brick over Crosstown2; the NI faces an R-brick or another
  C-brick (`108-0240-002` pp. 2-2 and 2-10 to 2-16).
- Established: every held Origin 3000 inventory reports Hub revision 2 at 200 MHz and IP35 PROM 6.210 on each C-brick (Origin 3400
  capture lines 154-163, Origin 3200 capture lines 72-75). Four physical Origin 300 inventories give the same two reports (the Origin
  300 `hinv -vm` captures posted 2012-09-13 lines 69-72 and 2012-05-21 lines 35-36, the capture posted 2006-09-25 lines 64-65, the
  `hinv -v` capture posted 2010-07-08 lines 31-32). Not every Origin 300 runs 6.210: the `hinv -vm` capture posted 2010-06-12 reports
  Hub revision 2 at 200 MHz with PROM 6.145 (lines 40-41).
- Established: the stored 6.210 payload contains a C-brick branch and C-brick configuration rows. Inferred: C-bricks reporting 6.210
  run this same payload (the inventories give a revision string, not an image hash).
- Inferred: the Bedrock on the C-brick and on the Origin 300 IP45 is the same part at the same revision, so the PI, MD, LB, NI, XB and II
  register positions apply here. Evidence is matching revision reports and one firmware revision carrying both boards' code, not a
  silicon identity read.
- Inferred, with caveat: the public Linux Itanium SN1 header defines Bedrock revision constants 1 (Bedrock 1.0) and 2 (Bedrock 1.1)
  (`bedrock.h` lines 17-21, `linux-history` tag v2.5.40, `7570df54ef8c`) and describes the local block's revision-and-ID register as
  holding a 4-bit revision field (`hublb.h`, `hubio.h`). If `Hub revision 2` is that field, which no source shows, it names Bedrock 1.1
  and not a later part. The header does not relate 1.1 to the name Bedrock II used by the manuals; that mapping stays unknown. The
  same-silicon inference does not depend on this reading, because both boards report revision 2.
- Not transferred: the IP45's onboard XBridge with IO-8 base I/O, its board-identification value, its two-bank memory, its
  two-processor population and its L1 identity.

### Board-identification product code

OpenBSD reads the Hub-special board-identification word through the remote register window and takes bits 15:12 as the product code:
0 C-brick, 2 Origin 350, 4 Fuel, 8 Origin 300 (`sys/arch/sgi/sgi/ip27.h` lines 43-46, `ip27_machdep.c` lines 165-191, commit
`2df91d80c104`). Established consumer requirement: a C-brick reads code 0. The out-of-tree Linux IP35 port at `9f613a321ea0` (`arch/mips/sgi-ip35/ip35-xtalk.c`) has no C-brick-specific code and probes whatever crossbar answers at widget 0 (software expectation). The low bits for a C-brick are unknown.

The stock PROM tests the same field in many places. Its board classification compares the code with 8, 4 and 12; only when none
matches does it ask the local L1 for rack, slot and type (request `0x0003` on the local general address) and map the letters
`7 8 9 0 Q` to classes 1 to 5 and every other letter to 0. Established by disassembly. A C-brick's L1 letter `C` gives class 0
(established). That the five letters are the Origin 350 family's is inferred: no public source names them, that family is the
only other product on this path, and the kernel names a nonzero-class board `IP53`.

### PROM configuration table, C-brick class

The 29-row table and its selector are on the [IP35 CPU config table page](../../software/firmware/ip35/ip35-prom-cpu-config-table.md). For board-identification
product code 0 (the C-brick class): the selector uses the low nibble directly, or bits 7:4 when the low nibble is `0xf`
(`0x1fc1f3d0` to `0x1fc1f418`); nibbles 9, 11, 12, 13 and 15 find no row. Nibble to row: 0 row 2, 1 row 3, 2 row 4, 3 row 8,
4 row 10, 5 row 11, 6 row 3, 7 row 15, 8 row 5, 10 row 15, 14 row 1. Every row gives a 200 MHz Hub. Rows for product code 8 (Origin
300) carry 1 in the byte at `+0x30` of the record, the Fuel rows 2, and the C-brick rows 0; the packaged image's own configuration
block also has 0 there. Inferred: that byte is the machine type the firmware compares, 0 being the C-brick class. The 400 MHz,
8 MiB fit is row 4, reached by nibble 2. Which nibble a physical C-brick of the Origin 3200 fit presents is unknown; a PROM or L1
report of the board-identification word would settle it. The table is read when no EEPROM configuration record is found, from
`0x9000000034000000 + (NASID << 33)` by `0x1fc1f3a0`, selector table at `0x1fd51f20`.

### Board differences from the IP45

| Item | IP45 (Origin 300) | IP35 C-brick | Grade |
|---|---|---|---|
| Board-identification product code | 8 | 0 | established consumer requirement (OpenBSD, stock PROM) |
| I/O on the board | onboard XBridge with the IO-8 base I/O | none; the II port is a rear Crosstown2 connector to an I-, P- or X-brick XBridge port A or B | established (`108-0240-002` pp. 2-16, 2-26 to 2-29; `007-4240-002` pp. 121-125) |
| II link with no I/O brick cabled | always connected to the onboard XBridge | depends on the cable | inferred: link-status bit 13 reads 0 with nothing cabled; unknown on hardware |
| Processors | two or four (`IP45_2CPU`, `IP45_4CPU` boards in the Origin 300 captures posted 2012-05-21 line 2 and 2012-09-13 line 2) | two or four on one or two PIMMs; four in the selected fit | established (p. 2-4; inventories) |
| Memory | two 256 MiB banks | eight banks; eight 512 MiB banks in the selected fit | established (pp. 2-5 to 2-6) |
| NI | to another Origin 300 or an R-brick | to an R-brick or, in an Origin 3200, to the other C-brick | established (p. 2-14) |
| L1 links | USB device port toward an optional L2 | RS-232 console and Hub port, RS-422 over the NUMAlink cable to the other C-brick and over the Crosstown2 cable to the I/O brick, USB to an R-brick | established (`108-0240-002` p. 2-47; `108-0266-001` p. 27 lists the DB9 console and USB L1 ports) |
| Brick serial and key | IP45 EEPROM | brick serial and public key in the brick EEPROM and the L1 NVRAM, both on the IP35 motherboard; system serial in the L1 NVRAM | established (`108-0240-002` pp. 3-1 to 3-2) |
| EEPROM record layout | as the Origin 300 identity records hold | a board information area: manufacturer `CELESTICA`, product name `IP35`, six-character serial, part `030_1604_001`, revision `_F` in the only example found in the `007-3938` manuals (`007-3938-001` printed p. 47, Example 3-18; attributed to a C-brick from the name); PIMM layout not held | established as a manual example; PIMM record unknown |

### What the stock PROM and kernel do on a C-brick identity

Established by disassembly and trace of PROM 6.210 and the IRIX 6.5.30 IP35 kernel (software behaviour, not hardware):

- A module id is 16 bits: type index 15:12, rack 11:6 (class bit 5, then group and number), slot 5:0; a slot of 64 or more or a rack
  class above 1 is refused. The brief form is three rack digits, the letter, two slot digits (`001c04`). The encoding is the same as
  Linux `v2.5.40` `module.h`'s.
- The type table is `crikxdpn%#012345` so `c` is index 0; before lookup `4 A 6 7 8 9 Q 0` fold to `C`, `% # E` to `P` and `= V` to
  `I`. Both binaries are identical; this differs from Linux `v2.5.40` and `v2.6.0`.
- Product codes 8, 4 and 12 skip the local type query; every other code, 0 included, asks the local L1 (`0x0003`). The PROM's
  classifier returns 0 without asking only when Bedrock local-block scratch 1 bit 61 is set and bit 62 is clear; no PROM store that was read sets those bits, so on a cold boot it asks (see [the L1 brick-class page](../../software/firmware/ip35/ip35-prom-l1-brick-class.md)).
- The kernel names the node `module/<id>/node` from the PROM's board-record module field and adds the alias
  `module/<id>/slab/<n>/node` from the L1's rack and slot and the `0x000e` answer; for a C-brick `<n>` is 0 by the L1 contract's
  answer (inferred).
- When an EEPROM record is unreadable the kernel makes up the name `IP35` for the node board (product code 0, class 0) and
  `C_BRICK_SUB` for a C-brick sub-board; the fallback names `C_BRICK_SUB`, `R_BRICK`, `R_BRICK_SUB`, `IO_BRICK` and `IO_BRICK_SUB` are
  also in Linux `v2.5.40` `arch/ia64/sn/io/eeprom.c` lines 728-750.
- The kernel's L1 power query, power-down and power-cycle helpers have no caller. Power-off takes two paths: the text command
  `* pwr d` at halt, and the binary request `0x2005` (task 6) from the PROM-reinitialisation path after an L1 power-off event.
- Early II behaviour with a C-brick identity: the first II accesses after reset (`0x1fc01a60` to `0x1fc01ba0`) clear II errors, write
  the outbound widget-access register, then read link control and status; if bit 13 is set the PROM reads widget 0 at offsets `0xc`
  and `0x4`, accepts part numbers `0xd000`, `0xd100` or 0, writes `0xff` to widget-0 offsets `0x84` to `0xbc`, and sets bit 8 of link
  control either way; the link-status test is at `0x1fc01a94`. The remaining II initialisation (request buffers, translation
  entries, both BTE engines, interrupt and timeout registers) is identical for the C-brick and Origin 300 identity. Product-code
  compare on bits 15:12 at `0x1fc68bb8` sends the PROM down its external-I/O path (asks the L1 for an attached I/O brick instead of
  using base I/O). Inferred: with the link down the PROM skips both local I/O discovery and the brick query; two inputs (XBridge
  present, link bit) changed together in the experiment, so which one controls the query is unsettled. A run with the link down and
  the IO-8 kept would separate them.
- Unknown: what a physical C-brick's II link register reads with no cable and how long link-up takes with an I-brick attached
  (a `Status of local IO` line or register read with and without the XIO cable); the L1 request and reply that report the attached I/O
  brick; the full board-identification word; whether the PROM probes an attached I-brick XBridge at widget 0 the way it probes the IP45
  onboard one.

## 500 MHz R14000 PIMM

| Fact | Grade | Evidence and limit |
|---|---|---|
| The stock PROM selects a 500 MHz, 8 MiB configuration (row 3, word `0x549ca985`, 200 MHz Hub, machine-type byte 0) for a class-0 board when the board-identification low nibble is 1 or 6. Nothing separates nibble 1 from 6; why the table holds both is unknown. | established (table bytes) | [config table](../../software/firmware/ip35/ip35-prom-cpu-config-table.md) |
| A C-brick with 500 MHz R14000 processors and 8 MiB per processor was sold. | established | `108-0266-001` p. 28; L3 Controller 1.7 update guide `007-4364-007` p. 7 adds L1 support for R14Ka 500 MHz PIMM `030-1799-001` and mixing it with R14K 500 MHz PIMM `030-1520-002` in one C-brick |
| A real Origin 3400 ran 24 processors as 500 MHz R14000 beside eight 400 MHz R12000, all with 8 MiB secondary cache. | observed as an owner statement | owner's page "SGI Origin 3400 - Hardware Collection" (bukosek.si, fetched 2026-11-02, no page date): eight C-bricks, two R-bricks, one I-brick, 32 processors; the owner's `hinv` summary prints `Processor 0` to `23: 500 MHZ IP35` with R14000 revision 1.4 and FPU R14010 revision 1.4, and `Processor 24` to `31: 400 MHZ IP35` with R12000 revision 3.5. No board lines: no PIMM part, module name, `Tap` or cache-speed line |
| 500 MHz parts print processor and FPU revision 1.4 on a C-brick. | observed for that one machine | same record. Across the held `hinv` store, the 500 MHz R14000 prints 1.4 on Origin 2000-family boards (42 processor lines in four records), 2.3 on the 500 MHz Fuel and 2.4 on the 500 MHz Origin 300 (both with 2 MB; a 600 MHz Fuel prints 2.4), and 600 MHz C-brick PIMMs print 2.3 and 2.4: revision follows the part, not the clock |
| The 500 MHz PIMMs are the R14K part `030-1520-00x`, not the R14Ka part `030-1799-00x`. | inferred | 1.4 matches the original R14000 stepping the Onyx2 prints; R14Ka-era boards print 2.x. No board line for either is held |
| Secondary cache runs at 250 MHz and prints `Tap 0xa`. | inferred | the same revision 1.4 part at 500 MHz with 8 MB prints `Speed 250 Mhz  Tap 0xa` on Onyx2 boards (26 cache lines in those four records); every held 500 MHz R14000 line prints 250 MHz; Fuel and Origin 300 records with a 500 MHz 2 MB part print `Tap 0xa` in most and `Tap 0x1a` in two, so tap follows the board |
| A mixed-clock Origin 3400 is a valid configuration; each C-brick carries its own processor clock. | established | the owner's machine; the 1.7 guide's mixing support |

Unknown: PIMM part and revision letters, the `Tap` and cache-speed line, which of nibbles 1 and 6 a 500 MHz C-brick presents, and
the memory population of those bricks. A PROM or L1 report of the board word, or `hinv -vm` board lines from a 500 MHz C-brick, would
settle them. The 2000 data sheet `2774` (PDF p. 4) lists the same two PIMM options as `108-0266-001`; it marks the R14000 and its cache
as available in the first quarter of 2001.

## 600 MHz R14000 PIMM

The one captured C-brick with 600 MHz PIMMs prints 8 MB; the 4 MB `Speed 300` prints in the retained store come from Origin 300 and
Fuel boards.

| Fact | Grade | Evidence and limit |
|---|---|---|
| Three C-bricks (modules `001c07`, `001c10`, `001c13` of one Onyx 3000) carry IP35 boards `030-1604-005`/`-006` and six PIMMs, `030-1734-001` (revision `-C`, one) and `030-1734-002` (revision `-B`, five). All twelve processors print `600 MHz R14000`, revision 2.4 (ten) or 2.3 (two), and `Scache: Size 8 MB Speed 300 Mhz  Tap 0xa`. | observed (software report for one machine; the only 600 MHz record with an IP35 board line) | The size is IRIX's reading of Config0, so it reports what the processor presented, not a printed label. Board `030-1604-006` revision `-D` on the PIMM-carrying bricks of the retained store |
| Of 22 retained records with a 600 MHz R14000 and a cache line, 21 print 4 MB (86 cache lines): IP45 boards (6 records, 68 lines), IP34 Fuel boards (13 records, 13 lines) and two records with no board lines (5 lines). The C-brick record is the single 8 MB one (12 lines, 1 record). One further 600 MHz record, an IP53 board with two R16000 processors, prints 4 MB `Speed 300` with `Tap 0xc`. | observed for the retained store | Cache size follows the board, not the clock. |
| A 600 MHz R14000 PIMM with 8 MB was sold for the C-brick. | established for the captured part; no SGI document gives a size | The 1.7 guide `007-4364-007` p. 7 adds "R14Ka 600-MHz" IP35 PIMMs and p. 9 lists bug 839378 "O3K 600MHZ CPUs missing at PROM Bootup after a powercycle"; the 1.8 guide `007-4364-008` pp. 8-9 names `030-1823-001` and gives 4 MB only for Origin 300 power codes and Fuel. `108-0266-001` p. 28 and data sheet `2774` list only the 400 MHz R12000A and 500 MHz R14000. Third-party pages (undated sgistuff table; Wikipedia, which dates the 600 MHz R14000A to February 2002) give 8 MB but cite no SGI source Wikipedia gives 8 MB for the 500 MHz C-brick processor and gives 8 MB for a 600 MHz part only in its Cx-brick text, so it states no 600 MHz C-brick size (secondary source). |
| The PROM's class-0 600 MHz row is 8 MiB: row 8, word `0x549cab85`, nibble 3, machine byte 0. The other 600 MHz rows are not class 0: row 13 `0x541aab85` (2 MiB, byte 1), row 14 `0x541bab85` (4 MiB, byte 1), rows 12 and 23 `0x549bab85` (4 MiB, byte 2). | established (table bytes) | A table row shows what the firmware can configure, not that a part was sold. Agreement with the capture's tuple (600 MHz, 8 MB, `Speed 300`, `Tap 0xa`) is consistency, not independent evidence. A 4 MiB C-brick PIMM would need a word the PROM does not carry for that class |
| The PIMM's processor prints revision 2.3 or 2.4 and is the `030-1734-00x` part, not `030-1823-001`. | established for the captured part; relation of `030-1823-001` unknown | the capture |

What can be claimed: 600 MHz R14000, 8 MiB: cache size established by the capture; flash word established as a PROM row; that the
C-brick board word selects row 8 is inferred. 500 MHz R14000, 8 MiB: cache size established by SGI documents; no C-brick `Scache`
line is held so `Speed 250`/`Tap 0xa` is inferred. A 4 MiB C-brick PIMM at either clock is unseen.

The 600 MHz `030-1823-001` board: established that L1 firmware recognises it as an R14KA at 600 MHz (`007-4364-008` p. 8). Unknown,
each settled by a capture of a board carrying it or an SGI document naming its contents: whether it reports as R16000 or R14000A and
its processor and FPU revision; its secondary-cache size (4 MB for the Fuel and Origin 300 R14KA 600 MHz types on the adjacent guide
page, 8 MB for the captured `030-1734-00x`); the printed `Tap` and Config0 reset word; whether it is a C-brick PIMM at all (inferred:
`030-1823-001` is a PIMM from its place in the L1 firmware section of that guide; the C-brick reading rests on that and the guide's
title) and whether it replaced `030-1734-00x` or sat beside it.

## Mixed processor speeds in one system

Observed, one public user report. A 112-processor partition ran 64 processors at 400 MHz R12000 and 48 at 600 MHz R14000, and the poster
reports the mixed speeds work (Usenet `3F43921C.E4D4EA4@larc.nasa.gov`, comp.sys.sgi.admin, August 2003; one site's report, not checked
on a machine; the poster calls the machine an Origin 3800). In that snapshot the 400 MHz processors print CPU and FPU revision 3.5
(R12000, R12010) and the 600 MHz processors print 2.4 (R14000, R14010), matching the captures above (processors 62 to 65). IRIX `hinv`
prints one block per processor; the command monitor's `hinv` prints the grouped form such as `64 400 MHZ IP35 Processors` (reported, not
checked).

## R14000 C-brick identity words and Config0 (500 and 600 MHz)

Ratings follow [AGENTS.md](../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown. Codes on this page: **E** established, **I** inferred, **U** unknown. Words the model can use for the 500 MHz (revision 1.4) and 600 MHz (revision 2.3 or 2.4)
options. The mode words and PRId prints are also on [the R14000 page](../../devices/r14000/README.md#config-words-at-500-and-600-mhz-in-the-ip35-prom)
and [the identity page](../../devices/r10000_identity/README.md); the new rows here are the reset-read words and the field decode.

| Value | 500 MHz, 8 MiB (rev 1.4) | 600 MHz, 8 MiB (rev 2.4; 2.3 also printed) | Grade and limit |
|---|---|---|---|
| CP0 PRId | `0x00000f14` | `0x00000f24` (`0x00000f23`) | revision byte E printed on IP35; full word E raw for the part revision from Linux prints on an Origin-class 1.4 (`PrId : 00000f14`) and an Octane 2.4 (`00000f24`); no raw read from a C-brick; 2.3 I |
| CP1 FIR | `0x00000900` | `0x00000900` | I for 1.4 and 2.3; E raw only for 2.4 on two Octane processors from a custom Linux kernel whose source is unavailable; revision byte has read zero everywhere seen; none from an IP35 |
| Config0 mode word, low 25 bits | `0x009ca985` | `0x009cab85` | I: the PROM rows (`0x549ca985`, `0x549cab85`) are E; the NEC manual says the processor latches the low 25 bits; no raw Config0 read from a C-brick |
| Config0 as read at reset | `0x6c9ca985` | `0x6c9cab85` | I: the mode word plus hardwired 32 KiB primary-cache fields (IC=DC=3) as for the 2 MiB word `0x6c9aa985` |

Fields (NEC VR10000 Series manual `U10278EJ4V0UM00`, PDF pages 181 and 230; the manual's R10000 and R12000 columns interleave in the
extracted text, and the R10000 divisor column is the one consistent with the clock arithmetic, so the R14000 reading is inferred):
EC SysClkDiv bits 12:9 = 4 (500) or 5 (600), divide by 2.5 and 3 giving the 200 MHz Hub; SC SCClkDiv bits 21:19 = 3, divide by 2, giving
250 and 300 MHz cache clocks matching the printed `Speed 250` and `Speed 300`; SS SCSize bits 18:16 = 4, 8 MiB; SB bit 13 = 1, 32-word
(128-byte) lines; BE bit 15 = 1, big endian; PM PrcReqMax bits 8:7 = 3 (no source beyond the word); K0 bits 2:0 = 5, the initial mode-bit
value, software may rewrite it; DN, CT, PE, SK (bits 4:3, 5, 6, 14) = 0; bits 24:22 = `0b010`: the manual lists bit 24 as
delay-speculative-dirty (R12000) and 23:22 reserved, the word sets bit 23, what bit 23 does is U. The same EC arithmetic holds for every
200 MHz-Hub row of the table (400, 500, 600, 700, 800 MHz give EC 3, 4, 5, 6, 7), which is why the R10000 column is the inferred reading.
Bits 28:25 of the word (`0xa`) are the cache-clock tap, not Config0 bits (Origin 300 reset trace). The tap is `0xa` in these rows and in
every held 500 and 600 MHz IP35 listing except two Fuel and Origin 300 records that print `0x1a`.

What the PROM does with Config0 (software behaviour, established by disassembly of PROM 6.210): at reset entry it writes the flash word to
Config0, reads it back and compares the low 16 bits and then bits 24:16, rejecting on mismatch (measured with the 400 MHz word on a 500 MHz machine), so the
readback must equal the selected row's low half (`0xa985` for 500 MHz, `0xab85` for 600 MHz) and its bits 24:16, which put the clock-divisor fields inside the compare ([the PROM configuration table](../../software/firmware/ip35/ip35-prom-cpu-config-table.md)). Elsewhere four small
routines and one table entry read Config0: three extract the secondary-cache size SS (512 KiB shifted left by SS), the primary-cache
size IC and a third undecoded field; the fourth extracts the endianness bit BE; none isolates SysClkDiv or SCClkDiv. Printed speeds come
from the flash configuration block (CPU Hz at block offset `0x10`, Hub Hz at `0x18`); where the cache speed print comes from is U. The PROM
identity reads are PRId only (CPU-print path passes the unmasked 64-bit CP0 register 15 to a hexadecimal formatter; a separate test keys on
implementation `0x0f` and on `0xe3x`, R12000 3.x). The one CP1 control-register-0 read in the payload is a helper with no direct caller;
no PROM path uses FIR to print or decide.

What IRIX `hinv` does with the words (established from the 6.5.30 `hinv` program, a software rule): the CPU and FPU lines each take a
16-bit value, implementation bits 15:8, major revision 7:4, minor 3:0, printed `major.minor`; bits 31:16 unused. For implementation
`0x0f` a major above two prints as major minus two (`0x50` prints `3.0`); 1.4, 2.3 and 2.4 print as they are. For the FPU line an
implementation byte `0x09` is replaced by the CPU's implementation byte with the revision bits kept, so a raw FIR of `0x0900` prints
`R14010 ... Revision: 0.0` where the inventory takes the raw FIR (the IP30 listings). The IP27 and IP35 kernels fill the FPU entry with the
CPU's PRId word, so those listings print the CPU revision on the FPU line whatever FIR holds. Of 111 retained R14000 CPU lines followed by
an FPU line, the FPU revision differs on four, all IP30 (`0.0`); none of 65 with an IP35 clock line and none of 42 with an IP27 line
differ, which shows the copy, not that FPU hardware carries the CPU revision. `R14010FPC Rev 2.4` is a different program's text: the PROM
monitor's `hinv -v -m` prints it under `Processor A: <clock> MHz R14000 Rev <revision>` (Origin 300 and Fuel captures); the held 6.210 payload
has no `FPC` string and no processor-line format, so its producer, and whether it reads FIR or PRId, is U; it must not be taken as a CP1 value.

Revision follows the part, not the clock, so a model offering several PIMMs keys revision to the PIMM. Do not synthesise `0x0f14` or
`0x0f24` for CP1. An `hinv` printing `R14010` with the CPU revision on the FPU line shows only that the kernel copies PRId; it does not test
FIR. Unknown, and what would settle it: raw Config0, PRId and FIR from a C-brick with these PIMMs (a PROM CP0 dump, or a Linux boot's
`CPU revision is` and `FPU revision is` lines), and the PIMM's mode-bit ROM contents.

## 800 MHz R16000 PIMM (reported, not established)

The 800 MHz R16000 C-brick PIMM is reported by third parties and supported by no SGI document found. SGI's data sheets and product pages
that name an R16000 in the Origin 3000 family name the Cx-brick, not the C-brick. See also [the R16000 page](../../devices/r16000/README.md).

| Fact | Grade | Evidence and limit |
|---|---|---|
| A C-brick with two or four R16000 processors at 800 MHz, 8 MiB cache, was sold. | reported, not established | The undated, unsourced sgistuff Origin 3000 page lists C-brick rows `IP35 / R16000 / 2 or 4 / 800 MHz / 8MB` and, in its history, "2003, October: ... New PIMM upgrade announced with 800MHz CPU"; Wikipedia says the C-brick was updated near the end of its life with 800 MHz processors and cites no SGI document. The same sgistuff table lists a 1 GHz R16000 with 8 MB on the IP35, which no SGI document or capture supports (the 1 GHz boards found are IP59 with 16 MB), so the table is not reliable alone |
| SGI's Origin 3000 data sheet of 10.08.2003 (form `3399`, p. 2) lists "Up to 16 R16000 or R16000A" processors for the Cx-brick and has no C-brick entry; SGI's archived Origin 3000 "Bricks" page of 2004-08-26 offers only the Cx-brick, calling it four times the previous C-brick. | established for what the pages say | the October 2003 "800 MHz" announcement may have been for the Cx-brick's node boards; which brick it meant is unknown |
| The owner's guides `007-4240-002` and `007-4311-002` name no R16000. | established (text search of both) | `007-4311-002` p. 47 describes 400 MHz R12000 PIMMs; `108-0240-002` and `108-0266-001` name R12000, R12000A, R14000 only. Other revisions of `007-4240` and `007-4311`, the Origin 3000 release notes and the IRIX 6.5.2x hardware release notes were not each read: a bounded negative |
| L3 Controller 1.7 guide (`007-4364-007` p. 7, 2002) adds L1 support for recognising new IP35 PIMM types, R14Ka at 500 and 600 MHz, and mixing `030-1520-002` with `030-1799-001` in one C-brick. | established for what the page says | names no R16000 |
| L3 Controller 1.8 guide (`007-4364-008` p. 8, 2002, last revision) adds "R16K 600-MHz PIMM boards built as R14KA 600-MHz PIMMs (P/N 030-1823-001)". | established for what the page says; C-brick attribution inferred | names no brick and no IP35; leaves open whether such a board reports R16000 or R14000A; the next page adds R14KA 600 MHz 4 MB types for Fuel and Origin 300 power codes, so the L1 firmware serves other bricks too. C-brick reading rests on L3 1.4 (`007-4364-004` p. 5, "R14KA 600MHz PIMM"), 1.6 (`007-4364-006` p. 10, "in the Origin 3000 and Origin 300 systems") and the 1.7 row; no 700 or 800 MHz part is listed; it does not say the board shipped |
| System Controller Software 1.5 (`007-4576-006` p. 17, 2002-2003) adds "R16KA 700MHz and 800MHz processors". | established for what the page says; reading it as the IP53 parts is inferred | no brick named; the same release names Origin 3900 and Origin 350 bricks (p. 16) and the 4-second reset gap on "MIPS CPU bricks" that fixes IP53 cache initialisation (p. 18); IP53 boards carry 700 and 800 MHz R16000 so the line needs no C-brick PIMM |
| System Controller Software 1.2 (`007-4576-003` pp. 18, 20) lists "700-MHz IP53 support" and "700-MHz R16K Silicon Graphics Fuel systems", and an L2 fixed bug "r16k nodes not setting correct voltag[e]". | established for what the pages say | R16000 at 700 MHz in L1 firmware for IP53 and Fuel, neither a C-brick |
| No other controller release note (L3 guides `007-4364-003` to `-008`, System Controller guides `007-4576-003` to `-024`) names an R16000 or 800 MHz C-brick PIMM. | established as a bounded negative | extracted text only; a scanned figure or table would be missed |
| No Origin 3000-family capture with an R16000 exists. Every `IP35PIMM` board line in the store is `030-1616-002` (rev `-G`, `-H`; 400 MHz R12000 rev 3.5, 8 MB at 266 MHz, `Tap 0xa`) or `030-1734-001`/`-002` (revs `-C`, `-B`, on IP35 board `030-1604-006` rev `-D`; 600 MHz R14000, 8 MB at 300 MHz, `Tap 0xa`). All 800 MHz R16000 captures come from IP53 and IP34 boards, including PROM listings calling an Origin 350 node "IP35 Node Board". | established for the retained `hinv` store | |
| PIMM part number, revision and processor revision of an 800 MHz C-brick PIMM. | unknown | 400 and 600 MHz PIMMs carry different part numbers so a third is likely (inferred) |
| Cache is 8 MiB per processor. | inferred | sgistuff says 8 MB and every held C-brick PIMM has 8 MB per processor; 800 MHz parts on other boards print 8 MB on IP53 Origin 350 and Onyx 350 node boards and 4 MB on IP34 Fuel and other IP53 boards (Tezro, some Onyx 350), so those do not decide it |
| Cache clock is the processor clock over two (400 MHz) with `Tap 0xa`. | inferred | every 800 MHz R16000 capture with 4 or 8 MB prints `Speed 400 Mhz  Tap 0xa` except one revision 3.0 IP34 board printing `Tap 0xb`; applies only if the C-brick tuned the PIMM as the others did |
| The stock PROM 6.210 has an 800 MHz, 8 MiB row for the C-brick class: rows 11 and 15, word `0x569caf85`, CPU 800,000,000 Hz, Hub 200,000,000 Hz, machine byte 0, reached through low nibbles 5, 7 and 10. Fields (IP59 layout): SysClkDiv 7, SCClkDiv 3 (400 MHz), SCSize 4 (8 MiB), DDR 1, SCClkTap bits 28:25 = `0xb`. The R12000 and R14000 rows of the same table (nibbles 2, 3) match the captured 400 and 600 MHz PIMMs tap and all. | established (table bytes) | |
| Row 11's tap `0xb` differs from the `Tap 0xa` that 800 MHz captures print. `0x549caf85` would print `0xa` and differs from row 11 only in bit 25; the table also holds machine-type-2 (Fuel-class) rows 20 (`0x549baf85`, 4 MiB, tap `0xa`) and 21 (exactly `0x549caf85`, 8 MiB, tap `0xa`). | established as a difference; cause unknown | that the PROM can serve an 800 MHz class-0 board is inferred; that a shipped C-brick PIMM used this row rather than an EEPROM record is unknown |
| Reset-mode word (low 25 bits) for 800 MHz, 8 MiB: `0x009caf85`. | inferred | the low 25 bits of either candidate flash word; equals the value the R16000 page records for the 800 MHz IP53 fit |
| Hub stays 200 MHz with this PIMM. | inferred | every class row gives 200 MHz; 800 MHz captures on other Bedrock boards print `Hub ... 200` |
| CPU and FPU revision. | unknown | 800 MHz R16000 captures print 2.2 on most boards and 3.0 on later Onyx 350 node boards, `R16010` matching; a C-brick PIMM's revision is not held |
| All C-brick systems (Origin 3200, 3400, Onyx 3200, 3400, 3800 family) took the same PIMM. | inferred | one board in all of them; sgistuff (third party) says a system may mix C-bricks of different CPU types; Wikipedia gives 31 March 2004 as end of production for 3200, 3400 and 3800 (sgistuff: 3200 and 3800); no source ties the 800 MHz PIMM to a model |
| "1GHz CPU bricks for the 3000 series" remark on a third-party page. | unknown | ambiguous between C-brick and Cx-brick; no SGI document shows a 1 GHz part in this family |

What would settle the open rows: an `hinv -vm` of a real C-brick with an R16000, or an SGI price list or upgrade bulletin of late 2003
naming the PIMM (controller guides are exhausted); a real C-brick capture for the 8 MiB cache, the printed `Tap`, the reset word and
which system had the part; a node-board read of an Origin 3900 or Cx-brick to show whether the October 2003 announcement was for the
Cx-brick.
