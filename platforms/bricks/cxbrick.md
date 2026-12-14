# Origin 3000 Cx-brick

The Cx-brick is the combined processor and router brick of the Origin 3000 and Onyx 3000
families. This page records what the published SGI documents say about it: its board
composition, the node boards and memory, the memory-only node, the router board, the XIO
connectors, and how the brick is named. It is a product and topology reference, not a
register contract. No retained capture of a Cx-brick (an `hinv`, a boot summary or an L1
transcript) exists in the sources this repository holds, so every wiring and numbering
detail below is either printed in a manual or marked unknown.

Each fact carries one of four labels, as in the rest of this repository. **Established**
means a published document, a shipped binary or a public driver states it, with the
citation. **Inferred** means reasoned from established facts. **Unknown** means not settled,
with the route that would settle it.

## Sources

- **Cx-brick Addendum**, `007-4572-001`, 2002, printed pp. 1 to 15. Product composition,
  node boards, memory, router, XIO and cabling. Cited as `007-4572-001 p. N`.
- **Partitioning Guide for Systems That Contain Cx-bricks**, `007-4426-001`, April 2003.
  Module identity, partitions and the L1. Cited as `007-4426-001 p. N`.
- **SGI Origin 3000** datasheet, form `3399` (10.08.2003), page 2, the Cx-brick block.
  Ratings only, with no wiring. Cited as `3399 p. 2`.
- **SGI Origin 3900 Server User's Guide**, `007-4653-001`, October 2003, the Cx-brick
  chapter and the system-control chapter. Cited as `007-4653-001 p. N`. It is the only
  published manual written for a Cx-brick system as a whole.
- **IP35 PROM 6.210** (built 26 Aug 2004), SHA-256
  `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`, and the **IRIX 6.5.30**
  IP35 kernel. Read by disassembly. Cited by PROM address where a routine is named.
- **Linux 5.3** `arch/ia64/include/asm/sn/l1.h`, a public header (the `references/code/linux-5.3`
  pin; the file was moved there from `include/asm-ia64/sn/l1.h`).

## Composition

**Established** (`007-4572-001` pp. 1, 3). The Cx-brick is equivalent to four C-bricks and one
R-brick. It holds one to four IP53 node boards, one router board and one power entry module.
It needs IRIX 6.5.18 or later (p. 2).

**Established** (`007-4572-001` p. 3, Table 1). Ratings of the Cx-brick:

| Item | Cx-brick |
| --- | --- |
| Processors | 0 to 16 |
| Processor boards | up to 4 IP53 node boards |
| Memory | 1 to 32 GB |
| DIMMs | 8 per node board |
| NUMAlink 3 ports | 4 internal, 4 external |
| XIO ports | 4 internal, 4 external |

**Established** (`3399 p. 2`). Up to 16 processors and 32 GB, ECC SDRAM with memory kits of
1 GB and 2 GB, a "5-port crossbar per node board" as the memory controller, a "maximum
12.8 GB/sec aggregate memory bandwidth", an "8 port" router, and processors "R16000 or
R16000A". The datasheet does not say how the bandwidth figure is derived, or what the five
crossbar ports connect.

**Established** (`007-4653-001` p. 46, Table 2-1). The smallest Origin 3900 server is one
Cx-brick with up to 16 processors and no R-brick. Its size table needs no R-brick for up to four
Cx-bricks (pp. 46 to 47).

**Established** (`007-4653-001` p. 52). One node board "is equal to one C-brick" in the Origin 3900 guide's own comparison, which is the
basis for the model-side choice of product code 0 on a node board; it does not say the Bedrock is the C-brick's part. The guide's
comparison table gives XIO ports "1 to 4 external (1 per IP53 node board)" where the addendum gives "4 internal, 4 external".

**Established** (`3399` p. 2, 10.08.2003). Beyond the ratings in the table: ECC SDRAM, memory kits of 1 GB and 2 GB, a "5-port crossbar
per node board" as the memory controller, a "maximum 12.8 GB/sec aggregate memory bandwidth" and an "8 port" router. The sheet does not say
how the bandwidth is derived or what the five crossbar ports join.

**Established** (comparison columns of `007-4572-001` Table 1, p. 3, for orientation): processors C-brick 2 or 4, R-brick none; processor
boards C-brick 2 PIMMs; memory C-brick 1 to 8 GB (the C-brick page records the published 512 MiB lower bound); DIMMs 8 per C-brick; NUMAlink 3
ports C-brick 1 external, R-brick 8 external; XIO ports C-brick 1 external.

## IP53 node board

**Established** (`007-4572-001` pp. 3 to 4, 13). There are two kinds of node board:

- a four-processor board with 8 MB of L2 per processor and up to eight DIMMs;
- a zero-processor board with no L2 cache and up to eight DIMMs, which serves as a memory node.

A brick may mix the two kinds.

**Established** (`007-4572-001` pp. 3 to 4). Each board carries one Bedrock ASIC, zero or four
processors (labelled A to D), one L2 cache per processor, two MegArray connectors to the router
board (one XIO, one NUMAlink 3) and up to eight DIMMs. The block diagram also shows a "System
control" element beside the Bedrock. The text does not describe it.

**Established** (`007-4572-001` pp. 3 to 4). Processors come in fours. A node board has no
two-processor form.

**Established** (`007-4653-001` p. 64). The four processors on one board run at one speed, and the
guide says the boards in one brick may carry processors of different speeds. The addendum's rule,
"Processor speed must be the same for each IP53 node board" (`007-4572-001` p. 13), is read per
board, not per brick, so the two published statements agree (settled below).

**Established** (`3399 p. 2`). The processor family is R16000 or R16000A. The datasheet gives
no clock, and the addendum says only that the brick "supports MIPS processors" (p. 2).

**Established as printed** (`007-4576-006` p. 17). System Controller Software 1.5 lists L1 firmware
support for "R16KA 700MHz and 800MHz" parts. The release also names Origin 3900 and Origin 350
bricks but gives no brick type for that line, so it does not establish a clock for the Cx-brick.

**Unknown.** The processor clock; which of the two parts a given board carries; whether the two
parts can be mixed in one brick; the processor revision. Route: a Cx-brick `hinv` or the ordering
guide for the matching IRIX release. The C-brick clock options and their part numbers are in
[the C-brick notes](cbrick.md).

**Memory.** Established (`007-4572-001` p. 4, Table 2, and p. 13):

- Local memory is 1 to 8 GB per node board, including directory memory.
- DIMMs are DDR SDRAM in 512 MB and 1 GB sizes, added in pairs. The first pair occupies DIMM
  slots 0 and 1. The two DIMMs of a pair match; different pairs may differ.
- The memory kits are 1 GB (512 MB DIMMs) and 2 GB (1 GB DIMMs). The board uses Origin 3000
  series DIMMs.

**Unknown.** What the five crossbar ports per node board are. Also whether the DIMM positions
map to the eight software `Bank` labels that an inventory prints. The addendum's bank-pair
wording (p. 13) hints at a link, but no source establishes it. Route: a board description of
the Cx node, or an inventory of a brick with a known partial DIMM population.

**Established** (`007-4653-001` p. 64, and `007-4572-001` p. 13). The four processors on one IP53 node board must run at one speed; the
node boards within one brick may carry processors of different speeds. This settles an apparent conflict inside the published text: the
addendum's rule "Processor speed must be the same for each IP53 node board" (p. 13) is read per board, not per brick. An earlier reading
that took it as one speed across the brick is superseded.

**Established** (`007-4572-001` pp. 3-4, 13). Local memory is 1 to 8 GB per node board including directory memory. DIMMs are DDR SDRAM in
512 MB and 1 GB sizes, added in pairs; the first pair goes in DIMM slots 0 and 1; the two DIMMs of a pair match and different pairs may
differ. The memory kits are "premium integrated directory memory" kits: 1 GB (512 MB DIMMs) and 2 GB (1 GB DIMMs) (Table 2, p. 4). The
board takes Origin 3000 series DIMMs.

**Established** (`3399` p. 2). The processor family named for the Cx-brick is R16000 or R16000A, no clock. The 2002 addendum says only
"supports MIPS processors" (p. 2), so the two documents do not conflict (the datasheet is a year later). The datasheet's trademark
footnote also names the R14000A but its Cx-brick block does not list it. `108-0240-002` p. 2-4 (December 2000) names the R12000 at 360 MHz
and R12000A at 400 MHz "and their successors" for the Origin 3000 series; it predates the Cx-brick.

**Unknown.** The five crossbar ports per node board. The 2003 datasheet's "5-port crossbar" is a memory-controller rating; the Bedrock
crossbar in `108-0240-002` p. 2-11 is described as an 8-input, 6-output crossbar joining the hub interfaces. The two phrases come from
different documents and revisions and may count the same unit differently or name different parts of the node. A Cx node board
description or block diagram of its Bedrock revision would settle it.

**Unknown, with the inference spelt out.** Whether DIMM positions map to the software `Bank` labels an inventory prints. `108-0240-002`
p. 2-5 and Figure 2-3 give that document's own numbering for a C-brick compute node (banks 0 to 7, two banks per DIMM pair, "banks 0 and 1
reside on DIMM 0 and DIMM 1"). The manual never mentions inventory output, so reading its bank numbers as the inventory's `Bank` labels
rests on a shared name; that link is inferred for the C-brick as well as for the Cx node board. For the Cx node board the addendum names
slots 0 and 1 for the first pair, prints no bank labels, and its sentence "The two DIMMs that compose a bank pair must be the same size"
(`007-4572-001` p. 13) uses the same term as `108-0240-002` p. 2-6, which supports the inference without establishing it. An inventory of
a brick with a known partial DIMM population would settle it.

**Unknown.** The node board's part number and revision (no inventory reports one), the processor clock, whether a board carries R16000 or
R16000A, whether the two can be mixed, and the revision.

## Memory-only nodes

**Established** (`007-4572-001` pp. 4, 13; `007-4653-001` pp. 47, 58, 64). A zero-processor node
is a supported product. Four zero-processor boards form a "memory-only Cx-brick". Such a brick
must connect directly, through ports A and F, to another Cx-brick that has at least four
processors, and the server rules require that pairing. Its NMI switch is not used.

**Established** (`007-4572-001` p. 4, p. 6 Figure 2). A zero-processor node still has a Bedrock, a
NUMAlink 3 connection to the router and an XIO connection.

**Inferred.** A memory-only node is a full NUMAlink node whose memory and directory are homed
locally, with no processors. The basis is the Bedrock, NUMAlink and XIO connections above.
The stock IP35 PROM has a numbering path for a hub with no processor (software expectation: PROM 6.210 disassembly, see [Bedrock local block](../../devices/bedrock_lb/README.md) and [Bedrock network interface](../../devices/bedrock_ni/README.md); it was not executed on a one-node boot). That shows the firmware anticipates such hubs, not that a memory-only Cx-brick boots.

**Unknown.** Whether the stock PROM, the kernel and the L1 treat a Bedrock with memory and no
processors as a normal node. Route: a `hinv` or console capture of a memory-only Cx-brick.

**Unknown.** Whether the external XIO port of a memory-only node is cabled in practice. The
addendum does not exclude it. The Origin 3900 guide counts XIO ports by board, not by compute
board: "the number of available XIO ports is equivalent to the number of IP53 node boards"
(`007-4653-001` p. 64). That leans towards the port being usable, but does not say so.

### What the PROM prints for a node with no processors

Read by disassembly of the IP35 PROM 6.210 payload (SHA-256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`); nested
image addresses carry the `0xc000000013000000` base, plain-segment addresses `0xc00000001fc...`. Software behaviour, not hardware.

**Where the code is (established).** The payload's plain part holds early and discovery code. A gzip member at payload offset `0x8bbb0`
(656,023 bytes, a 656,005-byte deflate stream) inflates to a 1,468,990-byte big-endian MIPS64 ELF with one load segment at
`0xc000000013000000` (file offset 0, entry `0xc000000013000140`). It carries the banner `BASEIO PROM Monitor %s (%s%s)` (`0x130ecfb0`) and
the build string `built 02:30:38 PM Aug 26, 2004` (`0x130f188b`), so it is the monitor the console shows after `Loading BASEIO prom`.
The summary text and its code are in that image; the plain part has none of the strings, so a raw search of the payload for
`ALL DIAGS PASSED` misses and is not evidence of absence.

**What the summary reads (established).** One routine, `0xc0000000130d6af0` to `0xc0000000130d7e60`, prints the header (`0x130f23e8`),
the CONFIG counters, `DIAG RESULTS:` (`0x130f2590`, print at `0x130d7478`) and then one of two bodies: `NO DIAGS WERE RUN!` (`0x130f25a0`)
when the low four bits of its argument are 2, otherwise the findings or, with none, `ALL DIAGS PASSED.` (`0x130f27c8`, print at
`0x130d7ec8`). It walks the global data area's node table and, for each NASID, reads the node's board records and components and keeps a
flag byte per NASID. A board whose flags have bit 2 set is skipped before any counting.

| Flag | Set when | Line printed |
|---|---|---|
| `0x01` | the node board's flags (`+0x09`) have enabled clear or failed set | `NODE BOARD disabled`, with a reason from the board's diagnostic result |
| `0x02` to `0x10` | a processor component has enabled clear or failed set; the bit is `2 << physical id` | `CPU %c disabled` |
| `0x20` | a memory component is disabled or failed, or the PROM environment holds a memory-disable mask for the NASID (inferred) | `MEMBANK(S) %s disabled` (inferred: only when the mask yields a bank list) |
| `0x40` | a router board on the node is disabled or failed | `ROUTER disabled` |
| `0x80` | the hub component's diagnostic result (common record `+0x04`) is not zero | none |

The `0x80` flag is set at `0x130d6cb8` from the hub component's result and acted on at `0x130d764c` to `0x130d7668`, where the routine
looks the component up again, ignores the answer and records "something was reported". A second loop over I/O boards (`0x130d7a38`) adds
the `IO link bad` and per-controller lines.

**Why `DIAG RESULTS:` can be followed by nothing (established).** Every nonzero flag sets a register that means "something was reported"
(`0x130d7508`, `0x130d7664`, `0x130d76e0`), including flag `0x80`, which prints nothing. The final test at `0x130d7d28` prints
`ALL DIAGS PASSED.` only if that register is still zero. A hub with a nonzero diagnostic result therefore yields `DIAG RESULTS:` with an
empty body; any nonzero hub result suppresses the all-clear, and `0x9b` is not skipped as "not tested" (the PROM seeds memory components
with a different unset marker, `0xfe`, "Diagnostic value unset."). Inferred: a memory flag with no bank list does the same. A byte search of
the plain and inflated images finds no `HUB IO` and no `IO down` string and no text describing a hub diagnostic failure (checked for this
proposal against the payload with the SHA-256 above; `NODE BOARD`, `MEMBANK`, `ROUTER`, `CPU %c`, `IO link bad` and `Reason:` are present).
This is why the shared-library rule of the 6.5.7 standalone sources (a `HUB IO down` line for any hub whose result is nonzero) does not
describe PROM 6.210; see Conflicts in the review notes and the correction on the KLCONFIG diagnostic-values page.

**What a node with no processors contributes (established).** The summary counts it as a node when its board flags are enabled, counts its
memory, finds no processor component and sets no flag. A node whose records are all clear adds nothing, so having no processor does not
by itself make the body empty. A missing node board record is not silent: it prints `WARNING: Could not find brd_ptr for nasid = %d`
(`0x130f2428`).

**Who writes a processorless hub's diagnostic result (established).** The value is derived from a register, not a constant. For a hub
without a processor the master's setup loop (function at `0xc00000001fc578ec`) builds the node's board (`0x1fc60424`: board type `0x11`,
hub, memory), then runs the I/O link probe (`0x1fc671ec`). When the probe returns zero or less it calls `0x1fc600d0` with the NASID (call at
`0x1fc58208`). That routine reads the node's I/O interface link status at `0x9200000001c00128 + (NASID << 33)`, the remote form of hub offset
`0x400128` (link control and status, see [the Bedrock I/O interface](../../devices/bedrock_ii/README.md)). Bits 13:12 equal to 0 or 1 store
`0x9b` in the hub's diagnostic result; 2 or 3 store 0. The PROM's text for `0x9b` is "Hub chip's llp interface is down." The probe itself
(`0x1fc62ae8`) reads the same word and, with bit 13 clear, prints `hubii_link_good: No I/O brick attached to module %M.` and returns zero.
The routine has a second caller (`0x1fc61fd8`), the one that runs for NASID 0. A result of 0 needs bit 13 set; any word with bit 13 clear
gives `0x9b`. The strings are at outer offset `0x85228` (the no-I/O-brick line) and nested offsets `0x10fe38` and `0x10de20`.

**Answer for a memory-only node.** The empty body is what this PROM prints for a processorless node whose I/O interface reads link down. It
is not a missing record or flag. Inferred: a real memory-only board with no I/O brick cabled reads bit 13 clear (see the link-status entry
on the I/O interface page), so the same code would print the same empty body. Unknown: that real link status value, and which PROM test
skips the `0x1fc600d0` call for a node that has processors (so whether a compute C-brick with no I/O brick cabled takes this path). A real
boot summary of a memory-only Cx-brick, or a read of its link status word under a plan that names each register's side effects, would
settle both. With bit 13 set the probe goes on to ask the attached brick for its type and to read widget 0 and returns good only if they
answer, so a link-up memory board also needs an I/O brick behind it.

No real capture shows either outcome: a scoped Library search over the documents, TechPubs, IRIX mirror and extract, Usenet and Linux-MIPS
roots for `DIAG RESULTS`, `ALL DIAGS PASSED`, `Headless`, `No I/O brick attached` and `hubii_link_good` found no transcript of a
memory-only or headless node. The real boot summaries held (a one-node Tezro, a six-node Origin 350, an eight-node Onyx4, a two-brick
Origin 300) all end `ALL DIAGS PASSED.` and every node in them has processors.

## Router board and NUMAlink

**Router port numbers, in short.** External connectors A, F, G and H are router ports 1, 6, 7 and 8 (the labels read "NUMAlink 1 Port A", "6 Port F", "7 Port G", "8 Port H"; the R-brick's B, C, D and E are ports 2, 3, 4 and 5).
The four node boards, which are the "NUMAlink to C" links, sit on the internal ports 2 to 5. A goes to A and F to F of the partner Cx-brick; G and H go to R-bricks. Grades and sources are in
[the cabling page](origin3900-cabling.md#1-connector-numbers-are-router-port-numbers): the label-to-port equivalence is established for the R-brick and inferred for the Cx-brick; the internal ports 2 to 5 are inferred from where the PROM looks for hubs; which node board uses which of them is unknown.

**Established** (`007-4572-001` pp. 4 to 5, 11). The router board has one router ASIC, which the
addendum calls "same ASIC as used in the R-brick". It has four internal NUMAlink 3 links, one to
each node board through its MegArray connector, with internal link LEDs numbered 0 to 3.

**Established** (`007-4572-001` pp. 4 to 5, 11). The four external NUMAlink 3 connectors are labelled,
left to right, NUMAlink 1 Port A, NUMAlink 8 Port H, NUMAlink 7 Port G and NUMAlink 6 Port F.

**Established** (`007-4572-001` p. 11, p. 4). Ports A and F both cable to one neighbouring Cx-brick.
In a router-based configuration, ports G and H each connect to a separate R-brick.

**Established** (`007-4653-001` p. 60). In a system of four Cx-bricks, all four NUMAlink ports
connect to Cx-bricks. So G and H do not always go to R-bricks. The figures in
`007-4426-001` (Figure 2-1, p. 18, and Figure 2-3, p. 20) draw two parallel links between paired
Cx routers and four Cx-bricks joined without an R-brick. The figures do not label the ports.

**Established** (`007-4572-001` p. 12, Table 4). The NUMAlink link rate is 1.6 GB/s each direction
(3.2 GB/s full duplex). This is a product rating, not a timing contract.

**Established** (`3399 p. 2`). The Cx-brick router is an "8 port" router. This matches the eight differential NUMAlink 3 ports of the R-brick (`108-0240-002` p. 2-19, a December 2000 statement about the R-brick), whose router is an arbiter with a crossbar between ports; it does not say the Cx-brick ASIC is the same silicon revision.

**Established** (`007-4572-001` pp. 4 to 5, 11). A 48 V to 2.5 V converter on the router board
feeds the router ASIC.

**Inferred.** The connector labels number the external links 1, 8, 7 and 6, which leaves 2 to 5
for the node-facing links. The assignment itself is a guess from the labels.

**Unknown.** Which router link each node board uses, and whether node *n* uses link *n*+2 or some
other fixed order. Route: a router register dump or routing table from a real Cx-brick. Also
unknown: which of the two parallel links is port A and which is port F; which of G and H a
Cx-to-Cx link uses when no R-brick is present; and whether the Cx router silicon revision matches
the R-brick's. "Same ASIC" is established, the revision is not. The router's register layout is
on the [router unit page](../../devices/router_origin3000/registers.md), but nothing here shows that the Cx
router is that revision.

**Established** (`007-4653-001` p. 46, Table 2-1, and pp. 46-47). The smallest Origin 3900 server is one Cx-brick with up to 16 processors
and no R-brick; the size table needs no R-brick up to four Cx-bricks. An unpartitioned whole system can therefore be a single Cx-brick.

**Inferred, software expectation.** The L1 1.44.0 port-record table (read from the image; it writes no port number) lists the eight router
ports in table order as `PORT A`, `INT N1`, `INT N2`, `INT N0`, `INT N3`, `PORT F`, `PORT G`, `PORT H`, with masks `1 << (k mod 8)` for
entry k. If table position is router port, node board 1 sits on router port 2, board 2 on port 3, board 0 on port 4 and board 3 on port 5.
That order matches the NASID order the guide's figure prints (board 1, 2, 0, 3 taking *n* to *n*+3), which supports reading it as the
node-to-port order, but the image never states a port number. Which node board uses which internal port is otherwise unknown. Settled
by a router register dump or routing table from a real Cx-brick.

## XIO connectors

**Established** (`007-4572-001` pp. 4 to 5, 10, 12, 14). There are four external XIO (Crosstown2)
connectors, labelled left to right XIO 2, XIO 1, XIO 3 and XIO 0. Each corresponds to one node
board: XIO 0 to node 0, XIO 1 to node 1, XIO 2 to node 2 and XIO 3 to node 3. The rear panel also
labels the node boards N0 to N3 and NODE 0 to NODE 3.

**Established** (`007-4572-001` pp. 4 to 5, 10). Each node board's XIO MegArray connector reaches
the router board. The router board has two internal XIO connectors, each to a separate XIO
jumper board with two external XIO connectors.

**Established** (`007-4572-001` p. 12). The XIO port rate is 1.2 GB/s each direction (2.4 GB/s
full duplex).

**Established** (`007-4653-001` pp. 52, 54, 64). The Origin 3900 comparison table gives "1 to 4
external (1 per IP53 node board)" XIO ports, where the addendum gives four internal and four
external. The router board "transfers I/O and system control signals between I/O devices and the
IP53 node boards via XIO ports" (p. 52).

**Established** (`007-4572-001` pp. 2, 14). A Cx-brick attaches up to four I/O bricks. The
addendum lists I-, P-, X-, N-, IX- and PX-bricks as compatible, and names G-bricks and V-bricks as
graphics attachments.

**Inferred.** The XIO path crosses the router board's connectors only as cabling. The router ASIC
is a NUMAlink device, and the block diagram draws the XIO lines apart from it (`007-4572-001`
Figure 2, p. 6).

**Inferred.** No node board has an onboard I/O ASIC. The block diagram shows none and the addendum
describes none, so this rests on silence.

**Unknown.** How two internal jumper connectors carry four node XIO links. The text says two
connectors, and Table 1 says four internal XIO ports. Route: a photograph or schematic of a real
Cx-brick.

**Unknown.** Which Bedrock XIO widget numbers appear on each node. No Cx-brick source assigns them.
Route: a console `hinv` of an I-brick behind a Cx-brick, with the widget path printed.

## Module identity and node names

**Established** (`007-4426-001` pp. 3, 4, 6, 12, 18; `007-4572-001` pp. 5, 10). The Cx-brick has one L1 controller, on the router board, with
one front display, one DB-9 console connector and one USB L1 port on the power entry module. During boot each Cx-brick is assigned a module
ID unique to that brick, which its L1 keeps together with a partition ID. All Cx-bricks in one partition share the partition ID (1 to 63; 0
means unpartitioned). The console of the lowest-numbered Cx-brick in a partition is the partition console. An I/O brick joins the partition
of the Cx-brick it attaches to, and an I/O brick attached to two Cx-bricks needs both in one partition. A standalone partition includes at
least one Cx-brick (multiples of two Cx-bricks for system sizes greater than four), one I- or IX-brick, a root disk and one console
connection. Table 1-1 (p. 6) lists partitions of one Cx-brick and Figure 2-1 (p. 18) draws one Cx-brick with all four IP53 boards on its own
router, so a single-Cx-brick standalone partition is established. The guide covers Origin 3900 and Onyx 3900 systems (p. xi).

**Inferred.** The L1 and the module ID and partition ID it stores belong to the brick: up to four
Bedrock nodes share one L1. It differs from the C-brick, whose L1 sits on its single IP35 board, and
from the Origin 350, where one IP53 board is the whole module. The module ids the IP35 PROM puts in
its node board records are a different thing: it forms one per node board, with consecutive bay
numbers, and its duplicate-position check compares them per node board (see
[the PROM module-id page](../ip35/prom-module-ids.md)).

**Established** (`007-4653-001` pp. 21, 134, 144). A Cx-brick name carries the type letter `c`, the
same letter as a C-brick. The example `001c07` is a Cx-brick in rack 001, slot 07. The slot is the
lowest rack unit the brick occupies. A brick with no rack and slot set prints `---c--`.

**Established** (`007-4653-001` p. 62, Figure 3-5). The four boards of one brick take consecutive
NASIDs in a fixed order that is not the board order. Board 1 is NASID *n*, board 2 is *n*+1, board
0 is *n*+2 and board 3 is *n*+3. The figure prints the same values against the rear XIO
connectors: XIO-2 is *n*+1, XIO-1 is *n*, XIO-3 is *n*+3 and XIO-0 is *n*+2. So board 0, the L1's
default console node, is not the lowest NASID.

**Unknown.** The NASID base *n*, and the order when fewer than four boards are fitted. The Origin 300 evidence shows that NASIDs there come from discovery, not from the module number (three captures that disagree on pairs; see [Bedrock local block](../../devices/bedrock_lb/README.md)). Route: a
PROM trace over a multi-node brick, checked against a real capture. The PROM's NASID calculation and
what IRIX does with the numbers are in [origin3000-nasid-numbering.md](../ip35/nasid-numbering.md).

**Unknown.** How the PROM names a node inside a module, and what a real Cx-brick L1 answers for
its node and router links. The Origin 350 and Origin 300 inventories print one node per module,
such as `001c01`, and nothing retained shows how the four Cx nodes appear in `hinv`, `klconfig`
or the module-and-slot path. Route: a Cx-brick inventory with the `slab` paths.

### Slots, board records and IP59

- **How many module or slot numbers a Cx-brick occupies.** One brick takes one rack slot (its lowest rack unit, above), but
  the IP35 PROM forms one module id per node board: bays *b* to *b* + 3 for node positions 0 to 3, and *b* for the router,
  letter `r`. Its duplicate rack-and-bay check compares only the 16-bit module id (rack, bay, type packed) of the type
  `0x11` board record of each NASID, so four bays count as four ids and a Cx-brick whose bays overlap another brick's is
  refused ([module-id page](../ip35/prom-module-ids.md)). Established for the PROM; the controller's own numbering is the
  inferred item below.
- **KLCONFIG board type.** Every IP35 node board record the PROM builds, IP53 and IP59 alike, gets board type `0x11` (class
  CPU `0x10` plus type 1) at record offset 5; the same constant is the SN0 node board type in the IRIX source headers
  (`KLTYPE_IP27`). Established (both record constructors in PROM 6.210 store it). No field of the record depends on the
  IP59 name.
- **IP59 against IP53.** In the six-row node-board name table (names `IP53_4CPU`, `IP53_2CPU`, `IP53_1CPU`, then
  `IP59_*`, socket masks `0x0f`, `0x05`, `0x01`) the IP59 rows differ from the IP53 rows only by the name string
  ([the name-table question](../../platforms/ip35/ip35-prom-cpu-config-table.md)). The users of the table were not traced.
- **Does anything tie IP59 to a Cx-brick?** The Cx-brick addendum and the kernel's fallback name for an unreadable board
  EEPROM both say `IP53`, never `IP59`. The only thing found that does tie them is the IRIX `topology` script, which reads
  the node board names `IP53` and `IP59` alike and calls a node whose only board is one of those, with no interface board,
  an Origin 3900. Nothing in the PROM or the kernel was found that names a Cx-brick for IP59 (bounded search; the controller
  firmware was not read). Inferred that IP59 is a faster Cx-brick node board.

### Search for a Cx-brick capture and the router board's L1 wiring

Searched 2026-11-02; recorded so the question is not asked again.

| Question | Result | Grade |
|---|---|---|
| Does any retained `hinv` record show a Cx-brick? | No. The two retained extracts (387 and 458 records, mostly the same posts) each hold about 70 records with node-board `Location` lines, and none names more than one node board under one module name, which a Cx-brick with up to four IP53 boards would. The IP53 and IP59 records are Origin 350, Onyx 350, Onyx 4 and Tezro systems, one board per module. No record reads `Origin 3900`. | established for the retained store |
| Does any public Usenet post show a Cx-brick inventory? | No. `Cx-brick` and `CX brick` occur once, in a 2002 post that remarks only on the name (message `aqofp8$bgq$1@wnnews.sci.kun.nl`); `Cx bricks` occurs in two 2002-2003 `comp.sys.sgi.hardware` threads (2002-12-25, 2003-05-05): one calls them "16 processor Cx bricks for O3K" and priced too high, the other says a Cx brick holds 16 processors (R16k-700) in 4U, 128 to a rack. Both agree with the 16-processor brick and give no module name, board, L1 or inventory line. The one Origin 3900 post with detail is a 2004 performance question (64 processors, IRIX 6.5.24f) that quotes `pcp-pmie` messages naming CPUs `1.9.c` and `1.17.a` (message `95650bb5.0409241242.2494be10@posting.google.com`) and gives no module, board or L1 data. | established for the searched roots |
| Is a Cx-brick's L1 wired to its node boards in a published guide? | Only at the level above: one L1 on the router board, one console connector and one USB L1 port on the power entry module (`007-4426-001` p. 12; `007-4572-001` pp. 5, 10), and every brick except the storage modules has an L1 (`007-4653-001` p. 103). No guide gives the node-board or XIO side of that L1, its serial lines to the four boards, or its link to the router ASIC. L1 1.44.0 firmware gives the outputs it drives (per-node reset and power-sequence groups, four separate 12 V enable bits, a node-scoped reset); where each output goes on the boards is unknown. | established for what the guides say and for the firmware's outputs; wiring unknown |
| An SGI-address remark of 2003-07-31 (`3F28CEBB.5080501@brussels.sgi.com`) says the Origin 350 processor module "uses a small SuperPIMM for processors and memory, the same form factor as in the Origin 3900". | A vendor statement that the Origin 3900 node board and the Origin 350 board share a processor-and-memory module form factor; silent on L1 and router. | established for what it says; consistent with, not proof of, the IP53 transfer |

A posted Origin 3900 `hinv -vm`, a Cx-brick L1 `brick`, `version` and `eeprom` capture, or a labelled schematic of the router board would
settle module and router identity, the L1 type character, router port order and NASID order. Reading the L1 firmware settles what the
fitted firmware answers and drives, not how the board is wired. The earlier scan of `007-3938-004` and release notes `007-4016-018` and
`-022` found no `Cx-brick` or `IP53` text, but the L1 guides do carry "SGI Origin 3900" lines.

### What transfers from the Origin 350 IP53

The Origin 350 guide `007-4566-001` gives shared IP53 capacity: four processor slots, eight DIMM slots, 512 MiB and 1 GiB DIMMs, 1 to 8 GB.

| Item | Transfers? | Basis |
|---|---|---|
| Four-slot, eight-DIMM node capacity | yes, established | both manuals give eight DIMMs and processors in fours |
| 512 MB and 1 GB DIMMs, pair rules, 1 to 8 GB | yes, established | same figures in `007-4572-001` pp. 4, 13; first-pair rule agrees |
| 8 MiB L2 per processor | yes, established | both give 8 MB |
| Bedrock as the node ASIC | inferred | both name Bedrock; the Origin 350 inventory prints Bedrock revision 2 at 200 MHz; the Cx revision is unknown, so revision and widget inputs do not transfer |
| Zero- or four-processor population | no | Origin 350 guide gives two or four; Cx has no two-processor board and allows zero |
| R16000 family | partly, established for the family only | `3399` p. 2 lists R16000 or R16000A for the Cx-brick; part, clock and reset mode unknown for Cx |
| Reset mode and clock | no | no Cx evidence gives either |
| IO9, PIC and widget 15 | no | these belong to the Origin 350 module; Cx node boards expose XIO to external bricks and describe no onboard I/O |
| Platform subtype `0x2001` | no | selects Origin 350 (subtype 2) in public driver tables; the Cx value is unknown |
| Board part and revision (`030-1868-001`, `030-2013-001`) | no | Origin 350 and Onyx 350 captures; the Cx board part is unknown |
| NUMAlink 3 cabled to nothing | no | a Cx node has a fixed internal link to a router |
| Node reset, boot flash, L1 identity records | partly, inferred | the IP53 records exist for Origin 350; whether Cx uses the same boot and node-board EEPROM layout is unknown |

Same IP number does not prove same board: an IP53 label appears on both products, the retained Origin 350 and Onyx 350 captures print
`IP53_4CPU` boards with several part numbers, and the Cx addendum prints no part number. Treat them as one chip family and two board designs
until a Cx board record says otherwise. The Origin 350 captures that put four `IP53_4CPU` boards behind one router are four separate
modules (`001c01` to `001c04`), not one brick. The IP35 board in the C-brick is a different board again (two PIMMs, one router port, no
internal router).

### Brick type letter 6 in the PROM and kernel

**Established** (public header). Linux 5.3 `arch/ia64/include/asm/sn/l1.h`, line 18, defines
`L1_BRICKTYPE_TWISTER` as `0x36` (letter `6`) with the comment "IP53 & ROUTER".

**Established** (IP35 PROM 6.210 and 6.211, read in full; see
[the PROM module-id page](../ip35/prom-module-ids.md)). When the controller answers the type letter
`6`, the PROM also sends request `0x000e`, adds the low two bits of the answer's magnitude to the bay, with the answer's sign reapplied, turns
an answer of 4 into the letter `R` and folds `6` to `c`. This restores what an earlier version said
and a later pass withdrew for want of the request routine.

**Established** (IRIX 6.5.30 IP35 kernel, string table and the kernel's module and slab naming routines). The kernel's hardware-graph format
`module/%M/slab/%d/%s` is present (checked for this proposal in `unix.IP35`; the names `elsc_module_slab_get` and `elsc_slab_get` are also in
its symbol strings). The rule the reading derives from the code: a node's vertex is `module/<id>/node` with `<id>` from the PROM's board
record, and the alias `module/<id>/slab/<n>/node` takes `<id>` from the L1 without the letter-`6` slot adjustment and `<n>` from the L1's
`0x000e` answer. Software expectation. The earlier statement on this page that the strings do not occur is wrong for the 6.5.30 kernel.

**Software expectation** (derived from these rules and the Linux letter `0x36` "IP53 & ROUTER"). A Cx-brick L1 that answers letter `6` and the
brick's own slot on every board link, with `0x000e` equal to the board position 0 to 3 on a board link and 4 through the router's L1 window,
gives a brick at slot 7 the boards `001c07` to `001c10` and a router `001r07`, and the kernel adds `001c07/slab/0/node` to
`001c07/slab/3/node`. That fits the guide's `001c07` example and a newsgroup post's processors `1.9.c` and `1.17.a`. It does not say which
board takes which position, or how that relates to the guide's NASID order. Inferred. A Cx-brick L1 transcript or a real `hinv -v` with its
`slab` paths would settle both.

**Established** (both PROM 6.210 and the kernel). Product code 0 and 2 behave alike on the classification path, which fits the model
observation that board words `0x0001` and `0x2001` gave the same discovery (observation stays in Origami). An unreadable board record would
be named `IP35`, not `IP53`.

**Established** (IP35 PROM 6.210, in the brick-class question page). The letter `6` is not one of
the five letters `7`, `8`, `9`, `0` and `Q`. Those set a nonzero board class in the PROM's
classifier, so IP53 boards that answer `6` take the IP35 path. The classifier table is in
[the IP35 PROM brick-class question](../ip35/ip35-prom-l1-brick-class.md).

**Inferred** (controller side from the sysco repository, marked unverified there; the PROM's sum
is established). The controller answers positions 0 to 3 for the four node boards and 4 for the
router, with the same rack and bay on every port. The PROM's sum gives the nodes bays *b* to *b* + 3 and the router bay *b* with the letter `r`: for a
brick at unit 7, boards `001c07` to `001c10` and a router `001r07`. That restores the earlier
inference.

**Unknown.** What a real Cx-brick controller sends on the wire. Route: an L1 transcript from a real
Cx-brick.

### What the stock PROM needs from a multi-node brick

Software expectation, from running PROM 6.210 against a modelled brick (the PROM behaviour is firmware; the brick was synthetic):

- The PROM identifies a hub by the serial its L1 returns and a module by rack and slot. When one L1 answered the brick's rack, slot and serial
  identically for all four boards, every node found only itself and the router ("Found 2 objects (1 hubs, 1 routers)"); once the serials
  differed it stopped with "Modules with duplicate rack/bay positions detected". A real Cx-brick therefore has to present a distinct
  serial and slot per node board to this PROM (or a different PROM runs on it), consistent with the PROM forming one module id per node
  board (see [the PROM module-id page](../ip35/prom-module-ids.md)).
- The PROM reads the router's identity through the router's L1 window (a UART window); without anything behind it the PROM reports
  `cache_router_nic: timed out locking`.
- Slot numbering inside a brick: the only lead is the 2004 syslog's processors `1.9.c` and `1.17.a`. Slots 9 and 17 are not the slots the guides give Cx-bricks (7, 11, 15), which would fit nodes taking slot numbers inside their brick, but one line from an unknown layout does not show it. Unknown.
- The Origin 350 inventories report PROM revision 6.210 on IP53 boards, and no PROM image specific to the Cx-brick is known; the Cx node board is an
  IP53 with a Bedrock, so the same payload is expected (inferred).

## What is not settled

These are the open items the sections above name, with the capture or document that would settle
each:

- Processor clock, part and revision for each board. Route: a Cx-brick `hinv`, or the ordering
  guide for the matching IRIX release.
- The five crossbar ports per node board, and the Bank label of each DIMM. Route: a node board
  description or an inventory with a partial DIMM population.
- The router link used by each node, its port order and the router silicon revision. Route: a
  router register dump or routing table from a real Cx-brick.
- The XIO widget numbers, the two-jumper-to-four-link arrangement and whether a memory-only node's
  XIO port is cabled. Route: an I-brick `hinv` behind a Cx-brick, and a board photograph or
  schematic.
- The real link status of a memory-only node, and its boot summary. Route: a real capture.
- The NASID base, the node names and the L1 answers for the node and router links. Route: a Cx-brick
  `hinv -v` with its `slab` paths and an L1 transcript.
