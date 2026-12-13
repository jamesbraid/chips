# Origin 3000 C-brick

The C-brick is the processor brick of the Origin 3000 family. Its single IP35 board carries
the Bedrock, the processors and the brick's L1 controller. This page records the C-brick facts
that the published SGI manuals state and that the repository did not hold before. It is partial:
the C-brick enclosure, its board and its register behaviour are not covered here. The combined
processor and router brick is in [the Cx-brick notes](cxbrick.md). The Altix 3000 C-brick (3U, two SHub 1 nodes, one internal link
between them, the 3300 and 3700 node) is on [the Altix 3000 page](../sn2/altix-3000.md#short-answers-3300-and-3700-node-chip-internal-channel-router-generation-smallest-cabling).

Each fact carries one label. **Established** means a published manual states it, with the
citation. **Inferred** means reasoned from established facts. **Unknown** means not settled, with
the route that would settle it. The manual citations below were carried from a review of the
published manuals; each was re-read against the retained text of the manual in a later verification pass.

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
([the table](../../questions/ip35-prom-cpu-config-table.md)) has two 500 MHz rows, with Config words `0x549ca985` (8 MiB secondary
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

## L1 USB channel

**Established as printed** (`007-4363-001` p. 21; `007-3938-005` pp. 96-97). A C-brick L1 has one
USB channel. The L1 `network` command points that channel at the external L1 port or at the link
port, over USB or RS-422. With no L2 in the system, a workstation running the L3 software attaches
to the L1 port.

**Established as printed** (`007-4364-003` p. 5). The L1 `usb` command reports the statistics of
the L1-to-L2 link.

**Unknown.** Whether the PROM or IRIX ever reach the L1 over this USB channel, rather than over the
Bedrock UART. Route: a boot transcript or a kernel routine that opens the USB path.
