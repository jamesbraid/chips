# Tezro node-board identity: the L1 board record and the hinv line

The node board a two- or four-processor Tezro carries: the name, part and revision its L1 serves in the node's board record, the line `hinv -mvv` prints for it, and the processor slices that board populates; and what the archive does and does not show for a one-processor board, for the 800 MHz boards and for the Tezro rack.

## The record

The 700 MHz two- and four-processor Tezro node boards print one of two
identities. Both appear in the node's L1 board record (`l1cmd serial all`, the
`NODE` row) and in the `hinv` board line at `/hw/module/001c01/node`. The
Tezro also ships with 800 MHz boards that print other parts (see
[Other IP53 boards in the archive](#other-ip53-boards-in-the-archive)).

| Board | Part | Revision | Processors | Slices populated | Clock, secondary cache | Grade |
|---|---|---|---|---|---|---|
| `IP53_4CPU` | `030-1868-001` | `C` (`hinv` prints `-C`) | 4 | A, B, C, D | 700 MHz, 4 MB | E |
| `IP53_2CPU` | `030-1869-001` | `C` (`hinv` prints `-C`) | 2 | A and C | 700 MHz, 4 MB | E |

The two printed forms of one board differ only in punctuation, and the two must
not be conflated: `hinv` prints `030-1868-001` with hyphens and `rev -C`; the L1
row prints `030_1868_001` with underscores and `C`.

```yaml ip53-node-boards
boards:
  - name: IP53_4CPU
    part: 030-1868-001
    revision: C
    cpus: 4
    slices: [A, B, C, D]
    cpu_mhz: 700
    scache_mb: 4
  - name: IP53_2CPU
    part: 030-1869-001
    revision: C
    cpus: 2
    slices: [A, C]
    cpu_mhz: 700
    scache_mb: 4
# Names with no retained record.
unrecorded_names: [IP53_1CPU]
# Real L1 `NODE` rows, verbatim, from the evidence below.
l1_rows:
  - "NODE        IP53_4CPU       NGA014         030_1868_001          C    00"
  - "NODE        IP53_4CPU       NCG398         030_1868_001          C    00"
  - "NODE        IP53_2CPU       MZY208         030_1869_001          C    00"
```

### Four-processor board (`IP53_4CPU`, `030-1868-001`, revision C)

E. At least six boards with six different barcodes print it, in five postings by
five different owners, all with four 700 MHz R16000 processors (revision 2.1) and a
4 MB secondary cache on slices A to D:

| Record | Posted | What it shows |
|---|---|---|
| Tezro `hinv -mv`, a hardware-inventory tips page | 2021-07-29 | `IP53_4CPU` `030-1868-001` `-C`, barcode `NET662`; `WS_INT_53` interface board; PROM 6.210 |
| Tezro `hinv -vm`, forum thread | 2014-05-04 | same part and revision, barcode `NCG813`; PROM 6.172 |
| Tezro `hinv -vm`, forum thread, an edit of the owner's first post | 2013-02-11 | same, barcode `MZY234`. The owner's own text dates the swap 2013-02-18 and calls it an Origin 350 quad 700 MHz node board moved into the Tezro, so this board is an Origin 350 board running in a Tezro; see below |
| Tezro `hinv -vm`, forum thread | 2012-07-09 | same, barcode `MZH958` |
| Two Tezros, `l1cmd serial all`, forum thread | 2024-05-11 | `NODE  IP53_4CPU  NGA014  030_1868_001  C  00` and `NODE  IP53_4CPU  NCG398  030_1868_001  C  00`; each machine's IRIX `hinv` in the same posting shows four 700 MHz processors and a 4 MB cache |

Further Tezro and Origin 350 records of the same board exist and are not cited
in the table: a Tezro PROM `hinv -m` and `hinv -v` posted 2022-11-19 (`MXM399`, 700 MHz, 4 MB)
and an Origin 350 `hinv -vm` posted 2015-04-21 (`NBB912`).

The same part and revision is also printed by Origin 350 inventories (the
`2U_INT_53` enclosure, 700 MHz, 4 MB): the Origin 350 `hinv -vm` posted
2009-12-12 and the Origin 350 `hinv -mv` posted 2010-10-22 (five boards between
them; one, `MTA291`, appears in both). So `030-1868-001` revision C is one board that the Origin 350 and the
Tezro share (E for the part, revision, clock and cache in both enclosures).

### Two-processor board (`IP53_2CPU`, `030-1869-001`, revision C)

E. Two Tezro towers print it, each with two 700 MHz R16000s (revision 2.1) and
a 4 MB cache on slices **A and C**, not A and B:

| Record | Posted | What it shows |
|---|---|---|
| Tezro `hinv`, forum thread | 2013-02-11 | `IP53_2CPU` `030-1869-001` `-C`, barcode `NER821`; CPUs 0 and 1 on slices A and C |
| Tezro `hinv -vm` and `l1cmd serial all`, wiki page dated | 2017-12-15 | `IP53_2CPU` `030-1869-001` `-C`, barcode `MZY208`, slices A and C; the L1 row reads `NODE  IP53_2CPU  MZY208  030_1869_001  C  00`, the same barcode, so the two outputs describe one board |

The archive holds three more revision C boards of this part: a Tezro `hinv -vm`
posted 2008-12-24 (`NCG143`, slices A and C; its metadata has no machine label, the
`WS_INT_53` interface board marks a Tezro) and two modules of one Origin 350
`hinv -mvvv` posted 2008-12-20 (`MYZ860`, `MYZ859`, slices A and C each; a
`2U_INT_53` enclosure). They agree and are not needed for the grade. Revision D
of the same part (`NGB308`, `NGB292`) also exists, so revision C is a selection
among two observed revisions, not the only one printed (E that both exist). All
three Tezro two-processor records print C, which makes C the revision seen on every Tezro two-processor board.

The slice fact is E from the captures above. It is consistent with the PROM's
presence mask for the two-processor name, `0x5`, and `0xf` for the
four-processor name
([the PROM's one-, two- and four-processor name table](ip59.md#klconfig-records-and-the-124-cpu-table)):
the masks are E from the firmware read there, and reading their bits as slices
A and C is inferred there and here.

The 2013-02-11 thread shows both boards behind identical interface,
graphics and I/O-board barcodes (`NAS082`, `NAT284`, `NGN490`), with memory
8192 MB under the two-processor board and 6144 MB under the four-processor one.
That is one chassis with each node board: the owner's text states the swap
(E for the swap, from the posting; the barcodes confirm the rest of the chassis
is unchanged). The memory difference follows the owner disabling two memory
banks after the swap, not the board. It shows the node board is not selected by
the interface board: the same `WS_INT_53` carried both.

### What the archive does not say about the cache

A later 4-processor inventory in the same thread (the owner's update dated
2014-02-12) shows 700 MHz processors with an **8 MB** cache and no board line,
under the owner's words "Quad R16000 700mhz 8mb Cache nodeboard". So a 700 MHz
four-processor node board with 8 MB exists (E, owner's statement), on a part the
archive does not print (U for the part). Elsewhere in the archive one 700 MHz 8 MB
four-processor board does print its part: `030-1812-002` revision C, in an
Onyx 350 `hinv -vm` posted 2009-11-21, with `Tap 0xa` (E; whether the owner's
board is the same part is U). The 4 MB here is what the cited
`IP53_4CPU` and `IP53_2CPU` records print; it is not a consequence of the name
alone. Both Origin 350 inventories above print 4 MB with the `030-1868-001` part.


## No `IP53_1CPU` line

No retained record names an `IP53_1CPU` board: a case-insensitive search for
`1cpu` over every entry of the hinv archive (2,939 captures)
returns nothing, and the extract of the
archive's IP53 node-board lines has no such line.

That establishes (E) only that no posted inventory or L1 listing shows one. It
does **not** establish that no such board exists: the PROM's product-name table
has an `IP53_1CPU` row with mask `0x1` (E, same table as above), and the Tezro
guide describes a one-processor workstation
([the tower construction page](tezro-tower-construction.md#captures)). A
one-processor Tezro exists (E, the guide), and its board name is probably
`IP53_1CPU` (I: the name is in firmware; no capture prints it with a part). Its part number,
revision, clock and cache are **U**. What would settle it: one `hinv -mv` or
`l1cmd serial all` from a one-processor Tezro. Until then a one-processor
node has no known node-board identity, and `030-1868-001` and `030-1869-001`
must not be assumed for it.

## Other IP53 boards in the archive

The archive prints other parts for IP53 boards, recorded here so the omission above is not mistaken for absence.

| Part | Name | Revisions seen | Clock, cache, tap, CPU revision | Status |
|---|---|---|---|---|
| `030-1956-002` | `IP53_4CPU` | `-B`, `-C` | 800 MHz, 4 MB, `0xa`, 2.2 | established |
| `030-1956-003` | `IP53_4CPU` | `-A` | 800 MHz, 4 MB, `0xa`, 2.2 | established |
| `030-1959-002` | `IP53_4CPU` | `-A`, `-B` | 800 MHz, 8 MB, `0xa`, 2.2 | established |
| `030-1959-003` | `IP53_4CPU` | `-C` | 800 MHz, 8 MB, `0xa`, 2.2 | established |
| `030-2013-001` | `IP53_4CPU` | `-D` | 800 MHz, 8 MB, `0xa`, 3.0 | covered by the Onyx 350 profile |
| `030-2029-001` | `IP53_2CPU` | `-D` | 800 MHz, 4 MB, `0xa`, 3.0, slices A and C | established |
| `030-1868-002` | `IP53_4CPU` | `-A` | 700 MHz, 4 MB, `0xc`, 2.2 | established |
| `030-1812-002` | `IP53_4CPU` | `-C` | 700 MHz, 8 MB, `0xa`, 2.1 | established |
| `030-1863-001` | `IP53_2CPU` | `-D` | 600 MHz, 4 MB, `0xc`, 2.1, slices A and C | established |

The clock, cache, tap and processor-revision column is E
from the archive, one tuple per part; the joins, counts and the systems each
part appears in are in [IP53 and IP59 processor assemblies](processor-assemblies.md#assemblies-printed-by-real-boards).

The 800 MHz rows are E as observations (R16000 revision 2.2, 800 MHz, on
Tezro, Origin 350 and Onyx 350 inventories; `030-1956-002` revision `-C` and
`030-1959-003` revision `-C` are printed by Tezro `hinv -vm` records posted
2010-11-23, 2018-12-29 and 2016-05-27, two with L1 `NODE` rows, and
`030-1956-002` revision `-B` by a Tezro PROM inventory posted 2004-08-26). So the
Tezro prints these parts too.

## The rack and the tower

That the Tezro rack's first enclosure carries the tower's boards is **inferred** (I), not
shown:

- Evidence for: the rack Tezro uses the 2U interface board family
  (`2U_INT_53`), the same family as the Origin 350
  ([IP59 page](ip59.md#klconfig-records-and-the-124-cpu-table)), and the Origin 350
  captures print `030-1868-001` and `030-1869-001` revision C boards (above).
  That a board sits in the Origin 350's 2U enclosure shows the board does not
  need the tower's interface board; it is the only step from there to the rack.
- Evidence against, or missing: every Tezro record cited above has the tower
  `WS_INT_53` interface board; no retained record shows an IP53 board in a
  rack Tezro. The one retained rack Tezro record (posted 2008-09-25) has an L1
  `NODE` row naming an IP59 board, `IP59_2CPU` `030-2059-002`, with 1.0 GHz
  processors ([IP59 page](ip59.md)).

The one retained rack record is two enclosures with two processors each.

What would settle it: an inventory of a rack Tezro with an IP53 node board.

## Sources

- Public inventories listed in the tables above (Tezro and Origin 350 `hinv`
  and `l1cmd serial all` postings, 2004-08-26 to 2024-05-11).
- [IP59 page, firmware name table](ip59.md#klconfig-records-and-the-124-cpu-table)
  and [tower construction page](tezro-tower-construction.md#captures) (related
  pages, cited for the PROM presence masks and the one-processor guide).
- [L1 page](../../devices/l1/README.md) for the board record layout.
