# PROM environment stores compared: where each family keeps `console`, how it writes, and what is unknown

Question. Are the default console and the write path the same on every SGI MIPS machine, and do the power-on defaults after a dead battery or erased store differ? This page compares the family pages and adds nothing they do not hold; each row links its source. Grades are the family pages' own ([AGENTS.md](../../AGENTS.md)).

| Family | Store | Integrity rule | Default `console` | Write order | On a bad store |
|---|---|---|---|---|---|
| Indigo2 and Indy (IP22, IP24) | 93CS56 serial EEPROM on the HPC3 | rotating XOR checksum in byte 0 (seed `0xa5`, revision byte 1 must be `8`), written last | `g` | word by word in place, checksum last; the EEPROM erases on write | prints the bad-checksum message and writes the defaults ([IP22](ip22/prom-environment.md)); it compares once, where IRIX software compares twice |
| Origin 200, Origin 2000, Onyx2 (IP27) | 32 KiB timekeeper NVRAM on the base I/O board (IO6 PROM), plus a flash log in each node for the node PROM's own keys | rotating XOR, seed `0xa5`, byte `0x4bc`, over `0x0e` to `0x7fd0`; layout revision byte `0x0e` must be `4` | table default `d`, but an empty field creates no variable and the PROM then treats `console` as `g` | byte by byte ascending in place, checksum last | tests the checksum twice, then rewrites every table row with its default ([IP27](ip27/prom-environment.md)) |
| Origin 300 and 350, Fuel, Tezro, Origin 3200, Onyx 3000 (IP35, IP34) | the same 32 KiB layout on the base I/O NVRAM (IOC3 or IOC4 at base `+0x80000`), plus the CPU PROM's flash log | the same rule and offsets as IP27 | `d`, or `g` (see the page) | the same in-place copy and checksum last, also written to the mirrors | the same rewrite ([IP35](ip35/prom-environment.md)) |
| Octane and Octane2 (IP30) | DS1687 NVRAM (register offset plus `0x0e`) plus a flash PDS | rotating XOR, seed `0xa5`, offsets 2 to 241, byte 1; revision 7 | `g` | in place, byte by byte, data first and checksum last; no journal | tries layouts 2 to 6 and converts, otherwise reinitialises ([IP30](ip30/prom-environment.md)) |
| O2 (IP32) | one segment of the boot flash at `0xbfc04000` (`SHDR` header) | header word sum and body word sum, each zero | `g` | the whole segment each time, header checksum then body checksum last; the AT29C040A erases and programs a 256-byte sector per cycle | a segment with a bad header or body sum is not found and the PROM starts from its defaults ([IP32](ip32/prom-environment.md)) |

## What is the same on every family

- The checksum is written last, so an interrupted `setenv` leaves a stale checksum that the next boot treats as a bad store (established for the writes read; inferred for the interruption itself on every part).
- On IP22, IP27, IP30 and IP35 the writer copies the variable's full field length from the value pointer and does not stop at the terminating NUL; bytes after the NUL come from whatever follows the string in memory. A writer that stores `d` and a NUL is valid everywhere. For a typed `setenv console d` the second byte is a stale buffer byte on IP27, IP30 and IP35 (the neighbour of the typed word in a token buffer), while the IP22 field is two bytes and the page's example stores `64 00`; the reset and reinitialise passes copy from the default string. A model should store NUL.
- A variable whose default is empty is not written when an IP22 store is reinitialised. The IP27 and IP35 pages say the reinitialise rewrites every table row with its default; an empty default there leaves the field empty.

## What differs

- Where `console` lives: the base I/O board's NVRAM on IP27 and IP35, the machine's own NVRAM on IP22 and IP30, the boot flash on IP32. On IP27 and IP35 the CPU PROM never reads it; only the base I/O PROM does.
- The default is `g` except where the table says `d`; an empty field on IP27 still resolves to `g`.
- The checksum algorithm and offsets: IP27 and IP35 share one (`0x4bc`, `0xa5` seed, `0x046f` skipped); IP30 uses the same seed over a different span; IP22 and IP32 use their own.
- IP30 converts older layouts before giving up; the others reinitialise.

## Unknown across families

- The power-on state after a dead cell or an erased part, and whether a blank part reads as zeros or ones, is not established for IP27, IP30 or IP35 (the page unknowns list it); IP22's store is an EEPROM and holds its contents without a cell.
- Who writes the diagnostics byte at offset 0 on IP30, and the first-stage PROM image there (read from source only).
- Interrupted-write behaviour on the real AT29C040A (IP32): the part's datasheet is contradictory on omitted bytes.
- `resetenv` on IP22 (not decoded), whether its reinitialise writes the Ethernet address, and how its netaddr is stored.
- Which byte follows `d` in a captured `setenv console d` on real hardware (stale buffer contents on every NVRAM family): a captured serial session with a store dump settles it.
