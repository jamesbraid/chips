# IP53 and IP59 processor assemblies: which boards print which processor tuple

## Short answer

Distinct boards. Each SGI part number prints one processor tuple (clock,
secondary-cache size, cache tap and processor revision; one board under an
old PROM prints a different tap, below), the processors are
soldered to the board, and the same part numbers appear in Origin 350,
Onyx 350, Tezro and Onyx 4 hosts. The useful grouping is one IP53 board
**family** (one name per processor count, one PROM and L1 behaviour) with a
closed list of **assemblies**, each a part number and revision carrying its
own tuple and configuration word. No part number prints a combination such as
700 MHz with a `0xa` tap and 4 MB. IP59 is a separate board family by name,
L1 tables and power code, with the same PROM socket masks.

Ratings follow [AGENTS.md](../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown. Codes on this page: **E** established, **I** inferred, **U** unknown. Captures are cited by machine,
command and posting date. Sources: public `hinv` and `l1cmd serial all`
postings (the 2,734-record archive of machine inventories and crawled forum
pages), the held IP35 PROM 6.210 payload (configuration table bytes and byte
searches) and the IRIX 6.5.30 IP35 boot-kernel objects for the PIC and Odyssey
drivers (disassembly with relocations); the Tezro tower guide `007-4564-001`
and rack guide `007-4643-003` were read in their public text extractions.

## Assemblies printed by real boards

Every `IP53_*` and `IP59_*` board line in the archive that prints
together with its CPUs, joined per module (a board line at
`/hw/module/<m>/node`, or the Hub's manufacturing text, and the CPU lines of
the same module). Counts are distinct barcodes whose CPU lines were checked;
more boards of some parts appear without CPU lines (for example the
[Tezro node-board identity page](tezro-node-board-identity.md) lists seven
`030-1869-001` boards). Every module of one part prints the same tuple (E), with
the one exception noted.

| Board | Part | Revisions | Boards | CPU | Cache, clock, tap | CPU revision | Seen in |
|---|---|---|---|---|---|---|---|
| `IP53_4CPU` | `030-1868-001` | C | 12 | 700 MHz | 4 MB, 350 MHz, `0xc` | 2.1 | Origin 350, Onyx 350, Tezro, Onyx 4 host |
| `IP53_4CPU` | `030-1868-002` | A | 1 | 700 MHz | 4 MB, 350 MHz, `0xc` | 2.2 | Onyx 4 host |
| `IP53_4CPU` | `030-1812-002` | C | 1 | 700 MHz | 8 MB, 350 MHz, `0xa` | 2.1 | Onyx 350 |
| `IP53_4CPU` | `030-1956-002` | B, C | 2 | 800 MHz | 4 MB, 400 MHz, `0xa` | 2.2 | Tezro |
| `IP53_4CPU` | `030-1956-003` | A | 1 | 800 MHz | 4 MB, 400 MHz, `0xa` | 2.2 | Onyx 350 |
| `IP53_4CPU` | `030-1959-002` | A, B | 9 | 800 MHz | 8 MB, 400 MHz, `0xa` | 2.2 | Origin 350, Onyx 350, Onyx 4 host |
| `IP53_4CPU` | `030-1959-003` | C | 5 | 800 MHz | 8 MB, 400 MHz, `0xa` | 2.2 | Origin 350, Tezro |
| `IP53_4CPU` | `030-2013-001` | D | 1 | 800 MHz | 8 MB, 400 MHz, `0xa` | 3.0 | Onyx 350 |
| `IP53_2CPU` | `030-1863-001` | D | 1 | 600 MHz | 4 MB, 300 MHz, `0xc` | 2.1 | Onyx 350 |
| `IP53_2CPU` | `030-1869-001` | C, D | 4 | 700 MHz | 4 MB, 350 MHz, `0xc` | 2.1 | Origin 350, Tezro |
| `IP53_2CPU` | `030-2029-001` | D | 1 | 800 MHz | 4 MB, 400 MHz, `0xa` | 3.0 | Origin 350 |
| `IP59_4CPU` | `030-1989-003` | A to D | 9 | 1.0 GHz | 16 MB, 333 MHz, `0x15` | 3.0 | Origin 350, Onyx 350, Tezro |
| `IP59_2CPU` | `030-2059-002` | A (C from an L1 row only) | 1 | 1.0 GHz | 16 MB, 333 MHz, `0x15` | 3.0 | Tezro rack ([IP59](ip59.md#1-identity)) |

Grade: E for every row, for the boards counted. The nine `IP59_4CPU` boards
with CPU lines are in the Tezro `hinv` posted 2009-06-06, the Origin 350
`hinv -vm` posted 2015-10-29, the Tezro `hinv -mv` posted 2019-03-30, the
Onyx 350 `hinv -vvvm` posted 2021-06-19 (two boards, printed as
semicolon-separated manufacturing records) and the Onyx 350 `hinv` posted
2021-07-22 (four); a tenth board appears only in an L1 table posted
2013-04-28. The Onyx 350 posted 2021-06-19 is the node of an Onyx 4 by its
owner's statement, which the [IP59 page](ip59.md) grades inferred, so the
"Seen in" column does not list an Onyx 4 host for IP59. The `IP59_2CPU`
revision C board prints only an L1 `serial all` row with no CPU lines. The
`030-1956-002` revision B row is a Tezro PROM
inventory posted 2004-08-26 that prints four 800 MHz processors and the
board through the Hub's manufacturing text; the others are IRIX `hinv`.
Examples by row: the Origin 350 `hinv -vm` posted 2009-12-12 (four
`030-1868-001` modules); the Onyx 4 host `hinv -vm` posted 2011-06-11
(`030-1868-002`); the Onyx 350 `hinv -vm` posted 2009-11-21 (module `001c02`
is `030-1812-002` beside a `030-1868-001` module, so 4 MB and 8 MB 700 MHz
boards share one system); the Tezro `hinv -vm` posted 2018-12-29
(`030-1956-002` C); the Onyx 350 `hinv` posted 2021-07-22
(`030-1956-003`, `030-2013-001` and four `IP59_4CPU`; the same system's
`hinv -mvv` posted 2021-07-29 prints `030-2013-001` and the four IP59
boards); the Origin 350
`hinv -vm` posted 2014-10-25 (`030-1959-002` B beside `030-1959-003` C); the
Onyx 350 `hinv -vm` posted 2009-06-10 (`030-1863-001`, slices A and C); the
Origin 350 `hinv -vm` posted 2012-06-21 (`030-2029-001`, slices A and C).

The exception: one `030-1868-001` revision C board in a Tezro `hinv -vm`
posted 2014-05-04 prints `Tap 0x1c` (bit 22 set) under PROM 6.172; the other
eleven print `0xc` under 6.210 or 6.211. That the PROM revision explains it is
I; the board's stored word was not read (U).

What the table establishes:

- **One part, one tuple.** No part number prints two clocks or two cache
  sizes (E over the archive).
- **One tuple, several parts.** 800 MHz with 8 MB is printed by
  `030-1959-002`, `030-1959-003` (revision 2.2 processors) and `030-2013-001`
  (revision 3.0); 700 MHz with 4 MB by `030-1868-001` (2.1) and
  `030-1868-002` (2.2). The dash number tracks the processor silicon
  revision as well as the clock and cache (E for the pairs; I that the dash
  number is how SGI recorded the processor lot).
- **The board is shared across products.** `030-1868-001` revision C is in
  Origin 350, Onyx 350, Tezro and Onyx 4 host inventories; `030-1959-002` in
  Origin 350, Onyx 350 and Onyx 4 host ones (E).
- **The processors are not a field option.** The Origin 350 guide says the
  R16000 processors are soldered to the IP53 node board (`007-4566-001`,
  PDF page 141, as cited in the [IP59 page](ip59.md#sources-and-confidence)),
  and dealers list a separate part per clock and cache
  ([IP59 page, part numbers](ip59.md#3a-release-window-ordering-and-part-numbers)).
  An upgrade was a board swap: the Tezro owner posts cited in the
  [Tezro node-board identity page](tezro-node-board-identity.md#two-processor-board-ip53_2cpu-030-1869-001-revision-c)
  move an Origin 350 board into a Tezro (E for the swap).

## What the firmware tells apart

**PROM 6.210 configuration table.** The PROM's fallback table, used only
when no node-EEPROM configuration record is found, has 29 rows of
configuration word, CPU clock and Hub clock, selected by a board-
identification word (IP35 PROM processor configuration,
[C-brick table decode](../../software/firmware/ip35/ip35-prom-cpu-config-table.md)). The rows
carry no board name or part number (E). The rows at the R16000 clocks, decoded
with the field layout in [IP59 section 6.5](ip59.md#65-the-1-ghz-configuration-word-that-prints-speed-333-tap-0x15)
(E, table bytes of the held payload):

| Row | Word | CPU | Cache | Tap | Machine-type byte | Selector |
|---|---|---|---|---|---|---|
| 8 | `0x549cab85` | 600 MHz | 8 MB | `0xa` | 0 | code 0, nibble 3 |
| 13 | `0x541aab85` | 600 MHz | 2 MB | `0xa` | 1 | code 8, nibble 3 |
| 14 | `0x541bab85` | 600 MHz | 4 MB | `0xa` | 1 | code 8, nibble 4 |
| 12, 23 | `0x549bab85` | 600 MHz | 4 MB | `0xa` | 2 | code 4, nibbles 7, 8 |
| 10 | `0x569cad85` | 700 MHz | 8 MB | `0xb` | 0 | code 0, nibble 4 |
| 17 | `0x549bad85` | 700 MHz | 4 MB | `0xa` | 2 | code 4, nibble 9 |
| 18 | `0x549cad85` | 700 MHz | 8 MB | `0xa` | 2 | code 4, nibble 10 |
| 19 | `0x549dad85` | 700 MHz | 16 MB | `0xa` | 2 | code 4, nibble 11 |
| 26 | `0x589bad85` | 700 MHz | 4 MB | `0xc` | 2 | code 4, nibble 3 |
| 11, 15 | `0x569caf85` | 800 MHz | 8 MB | `0xb` | 0 | code 0, nibbles 5, 7, 10 |
| 20 | `0x549baf85` | 800 MHz | 4 MB | `0xa` | 2 | code 4, nibble 12 |
| 21 | `0x549caf85` | 800 MHz | 8 MB | `0xa` | 2 | code 4, nibble 13 |
| 22 | `0x549daf85` | 800 MHz | 16 MB | `0xa` | 2 | code 4, nibble 14 |
| 27 | `0x569baf85` | 800 MHz | 4 MB | `0xb` | 2 | code 4, nibble 1 |
| 28 | `0x569cb185` | 900 MHz | 8 MB | `0xb` | 2 | code 4, nibble 2 |

Row 16 (`0x549dad85`, 700 MHz, 16 MB) is reached by no selector. No row is
1 GHz (E; also in [IP59 section 6.2](ip59.md#62-prom-6210-held-payload)).
"Code" is the high nibble of the board-identification word (0, or 4 for
the `0x4000` class, which adds `0x20` to the low nibble); "machine-type
byte" is the byte the [C-brick page](../../software/firmware/ip35/ip35-prom-cpu-config-table.md)
reads as the compared machine class.

How the printed tuples match the rows (E for the comparison, I for what it
means):

| Printed by real boards | Matching rows | Rows that do not match |
|---|---|---|
| 700 MHz, 4 MB, `Tap 0xc` (`030-1868-00x`, `030-1869-001`) | 26 only | 17 (`0xa`) |
| 700 MHz, 8 MB, `Tap 0xa` (`030-1812-002`) | 18 only | 10 (`0xb`) |
| 800 MHz, 4 MB, `Tap 0xa` (`030-1956-00x`, `030-2029-001`) | 20 | 27 (`0xb`) |
| 800 MHz, 8 MB, `Tap 0xa` (`030-1959-00x`, `030-2013-001`) | 21 | 11, 15 (`0xb`) |
| 600 MHz, 4 MB, `Tap 0xc` (`030-1863-001`) | none | 12, 23 (`0xa`) |
| 1.0 GHz, 16 MB, `Tap 0x15` (IP59) | none | none at 1 GHz |

Every IP53 tuple that has a row matches a machine-type-2 row, never a type-0
row. The table is not a list of IP53 assemblies: the 700 MHz 4 MB `0xa`, 800 MHz 4 MB
`0xb` and 900 MHz 8 MB `0xb` rows match R16000 inventories of IP34 (Fuel)
boards in the archive, not IP53 ones, and the 600 MHz IP53 board matches no
row (I: the table is shared with IP34 and does not list every IP53
assembly). The printed tap and cache come from the stored configuration
word, the node EEPROM's `CpuCfg0Reg` first and this table only as a fallback
([IP59 section 6.6](ip59.md#tap-cache-clock-and-processor-identity)), so the
match shows the factory words share these fields with the rows; it does not
show which source a real board used (U).

**The Config0 reset words carry no board identity.** The reset-mode words
are the low 25 bits of the flash words: `0x009cad85` (700 MHz, 8 MB),
`0x009caf85` (800 MHz, 8 MB), `0x009bad85` (700 MHz, 4 MB) and `0x00edb385`
(1 GHz, 16 MB). They differ only in `SysClkDiv` (6, 7, 9), `SCClkDiv` (3, 5),
`SCSize` (3, 4, 5) and bit 22, and exclude the tap bits 28:25 (E,
arithmetic). None of them occurs in the PROM payload, nor does the 1 GHz
flash word `0x4aedb385` (E, big-endian byte search). They are values derived from the flash words, not
measurements (E, arithmetic; [R16000](../../devices/r16000/README.md)).

**L1 firmware 1.44.0.** The L1 reads the node board's EEPROM product name,
takes IP53 or IP59 from its fourth character and a population of 1, 2 or 4
from the character after `IP5x_`, and reads a power code (PSC) per node that
sets the VCPU nominal ([IP59 section 6.1](ip59.md#61-l1-firmware-1440) and
[L1 VCPU limits](ip59.md#l1-vcpu-limits-and-the-full-environment-table)).
It never reads a part number, a clock or a Config0 word (E, bounded as
recorded there). So the L1 sees a board as generation, population and power
code, not as an assembly.

**PROM socket masks and IRIX.** The six name rows `IP53_4CPU`, `_2CPU`,
`_1CPU` and the `IP59_` equivalents carry masks `0xf`, `0x5`, `0x1` and change
only which sockets are tried; IRIX prints the name, part and revision from
the EEPROM record verbatim (E, [IP59 sections 6.3 and 6.6](ip59.md#63-irix-6530)).
No firmware path read keys anything on a part number (E, bounded).

## One-processor configurations

| Question | Answer | Grade | What would settle it |
|---|---|---|---|
| Does a one-processor IP53 board exist? | The PROM's name table and the IRIX `topology` script carry `IP53_1CPU` with mask `0x1`, the L1 maps the digit `1`, and the Tezro tower guide describes a one-processor workstation ([tower construction](tezro-tower-construction.md#captures)). | E for the firmware names and the guide; I that the board prints `IP53_1CPU` | One `hinv -mv` or `l1cmd serial all` from a one-processor Tezro |
| Its part, revision, clock and cache | No capture. No archive record or crawled page contains `IP53_1CPU`, `IP59_1CPU` or any other `1CPU` name. Of the 48 archive records whose summary line reads `1 <clock> MHZ IP35 Processor` (46 IRIX `hinv` lines at the start of a line, and two PROM-monitor lines `1 600 MHz IP35 Processors`; one more PROM-monitor record printed without the space, `1 500MHz`, is an `IP34` board), 33 print an `IP34` board. Of the other 15, which print no board line, 12 print an `IOC3 parallel port` line, which 32 of 35 `IP34` records print and none of 15 `WS_INT_53` (Tezro) records do; one has an R14000 processor, which no IP53 or IP59 record carries; and the two PROM-monitor records (posted 2021-11-02 and 2023-04-05, one with 512 MB) carry neither marker and are Fuel only by the archive's label. | E for the search and the counts; I that the 15 unlabelled records are Fuel (weakest for the two PROM-monitor records); U for the board itself | The same capture |
| Its L1 identity | The L1 letter follows the interface board's EEPROM name only (`WS_INT_53` gives `9`), and the node generation and population follow the node board's name. A one-processor Tezro therefore answers `9` if its interface board carries `WS_INT_53`, with generation IP53 and population digit `1` stored as `1`. The guide says its interface board is a different, smaller assembly; the L1 has no other workstation name, so a board named otherwise would fall back to the stored setting. | E for the firmware rules ([IP59 6.1](ip59.md#61-l1-firmware-1440), [L1 personalities](../../devices/l1/brick-type-reply.md)); I for the name on the one-processor board | `l1cmd serial all` or the L1 `brick` command on a one-processor Tezro |
| One PIC, no widget 11 | Two PCI-X buses fit one PIC with two heads. | I (bus count, as in [tower construction](tezro-tower-construction.md#captures)) | `hinv -mv` from a one-processor Tezro, or an OpenBSD/Linux boot log listing PIC widgets |
| V12 at widget 12 behind the crossbar at widget 0 | The PROM supports both a widget-0 crossbar walk and a graphics board found directly at widget 0 ([tower construction](tezro-tower-construction.md#captures)). No PROM path read keys I/O layout on the processor count: the `1CPU` names are used only for socket masks and serial lookup ([IP59 6.6](ip59.md#pic-and-widget-order)). IRIX's Odyssey driver, in both its initialisation and its flow-control attach, takes one branch for L1 class 3 (`9`, the Tezro tower) and class 5 (`Q`, the rack-mounted workstation), a fixed graphics flow-control credit instead of the tunable one, and the same branch for one other machine-wide condition; the code read has no processor-count test, so the kernel expects the same graphics attachment on one-, two- and four-processor Tezros. | E for the PROM and kernel paths read (bounded to them); I that the one-processor board puts the V12 at widget 12 behind a crossbar; U for the widget number | `hinv -mv` (graphics location) from a one-processor Tezro with VPro |
| One-processor IP59 (`IP59_1CPU`) | Same firmware rows and mask as `IP53_1CPU`; no capture. | E for the names; U for part, revision and existence as a shipped board | A capture naming `IP59_1CPU` |
| One-processor rack Tezro | The rack guide `007-4643-003` says the first enclosure is available with 1, 2 or 4 R16000 processors (printed p. 28), sets a 512 MB minimum for a one-processor workstation (p. 29), and requires two or four processors for the dual-user option with two graphics boards (p. 134). No capture: the one retained rack Tezro has `IP59_2CPU` boards. That the rack's one-processor board is the tower's is I, and that board is itself unrecorded. | E that the configuration was offered; U for its board | An inventory of a one-processor rack Tezro |

**Only a capture from a real one-processor system can settle the
one-processor rows.** No binary path read distinguishes a one-processor
board, so further reverse engineering of these images cannot supply its part
number or widget layout. The published sources searched do not either: the
tower guide `007-4564-001` describes the one-processor interface board (one
XIO slot and four PCI-X slots on two buses, printed pp. 29 and 38) and says a
one-processor workstation cannot be upgraded with a two- or four-processor
node board (printed p. 43), and the rack guide `007-4643-003` says the
configuration was offered (printed p. 28), but neither names a part; scoped
Library searches of the public roots for `IP53_1CPU`, one-processor Tezro
wording and order codes found nothing more (bounded to those roots and
queries). The smallest observation is one `hinv -mvv` plus `l1cmd serial all` from a
one-processor Tezro (tower or rack) with VPro graphics: it gives the board
name, part, revision, the CPU tuple, the PIC widgets and the graphics
widget. The project's own systems (an Origin 350 and an Octane2) cannot
answer it, so this is a request for a public capture, not a proposed test.

## Unknowns

| Question | What would settle it |
|---|---|
| The full stored configuration word (beyond tap, cache size and cache clock) of any real IP53 assembly | The node EEPROM `CpuCfg0Reg` field, or a flash record, read from that assembly |
| Whether real IP53 boards boot from the EEPROM record or the table fallback | A PROM verbose boot, or the board-identification word, from a real IP53 |
| Why one 700 MHz board prints `Tap 0x1c` under PROM 6.172 | The same board under 6.210, or its EEPROM word |
| Part numbers for one-processor boards | A capture, as above |
| L1 power code per assembly | L1 output that prints the node PSC, per part |

## Sources

- Public `hinv` and L1 postings for Origin 350, Onyx 350, Tezro and Onyx 4 host
  systems, 2004-06-02 to 2024-05-11, cited above by machine, command and date.
- Held IP35 PROM 6.210 payload, SHA-256
  `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`.
- IRIX 6.5.30 IP35 boot-kernel PIC and Odyssey initialisation objects.
- Related pages: [IP59](ip59.md), [C-brick](../bricks/cbrick.md),
  [Tezro node-board identity](tezro-node-board-identity.md),
  [tower construction](tezro-tower-construction.md),
  [L1 registers](../../devices/l1/README.md), [R16000](../../devices/r16000/README.md).
