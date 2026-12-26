# The SHub 2 PROM variable log (`setenv`, `printenv`, `initlog`)

Where the SHub 2 PROM keeps variables such as `NoACPIIO`, and how to build a flash image that holds one. Image:
`shub2snprom.bin`, snprom 10.54 build 70399, SAL 1.54, sha256
`3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793`, read in an `ia64-linux-gnu-objdump` listing. The SHub 1
form is in [efi-boot.md](efi-boot.md#prom-variables). Grades as in [AGENTS.md](../../../AGENTS.md). The image below was not
booted and is not compared with a real machine's log.

## Where

The log starts at offset 0 of the node's flash window, `0xff00_0000` in the node's MMR window (`0x3_ff00_0000` global for
NASID 0); the PROM image starts at offset `0x40_0000`
([the flash open](../../../devices/shub/shub2.md#the-flash-open-and-the-lbi-byte-registers)). (established)

| Block | Header | Records |
|---|---|---|
| 0 | `0x00000` | `0x00100` to `0x1ffff` |
| 1 | `0x20000` | `0x20100` to `0x3ffff` |

The blocks are **128 KiB** (`0xff4eb880` sets the four bounds; `0xff4eb5b0` reads header `n` at `(base + n) << 17`; the open at
`0xff4ec020` is passed base 0 by `0xff4e6aa0`). SHub 1 uses 64 KiB blocks at `0x0` and `0x10000`. The rest of the format is
the same. (established)

## Header, 28 bytes

| Offset | Size | Contents |
|---|---|---|
| `0x00` | 16 | `0xff` |
| `0x10` | 4 | `0x504c4f49`, little-endian: bytes `49 4f 4c 50` |
| `0x14` | 4 | 1 (version; the open does not test it) |
| `0x18` | 4 | generation |

The open (`0xff4ec020`) accepts a block by the magic alone. With both valid it uses the larger generation (unsigned), block 0 on
a tie. `initlog` writes generation 1 on blank flash (the larger old value plus 1 otherwise, `0xff4ec3d6` to `0xff4ec406`), and
compaction writes the old value plus 1 into the other block (`0xff4ebe40` to `0xff4ebe9c`). (established)

## Record, 64 bytes

| Offset | Contents |
|---|---|
| `0x00` | low nibble: type; high nibble: number of the processor that wrote it |
| `0x01` | name, up to 14 bytes, NUL-terminated if shorter |
| `0x10` | value, up to 47 bytes, NUL-terminated |

Types: `0xf` erased, ends the scan; `0` cancelled; `1` variable; `2` and `3` other kinds (compaction keeps 1 and 2). Records
are 64 bytes apart from block offset `0x100` with no gaps. The terminator is the first erased record. There is no checksum
in the header or in a record. Bytes the strings do not cover stay `0xff` in a record the PROM appends to erased flash
(its copy, `0xff426ea0`, writes one NUL and does not pad). (established: `0xff4eb8f0` builds a record, `0xff4ecd90` and
`0xff4ec920` scan, `0xff4ecb90` finds the free slot; the writer number's source, `cr.lid` bits, is **inferred** to be the
processor)

Updates: the PROM overwrites in place if only 1 bits need clearing, else it sets the old record's type to 0 and appends.
`initlog` erases both blocks and writes the block 0 header. (established for the erase and header; the in-place test is read
in [efi-boot.md](efi-boot.md#prom-variables) for SHub 1 and its SHub 2 counterpart is **inferred**)

## Image holding `NoACPIIO=1`

Fill `0x00000` to `0x3ffff` with `0xff`, then set:

| Offset | Bytes |
|---|---|
| `0x00010` | `49 4f 4c 50` `01 00 00 00` `01 00 00 00` |
| `0x00100` | `01` `4e 6f 41 43 50 49 49 4f 00` (`NoACPIIO`) |
| `0x00110` | `31 00` (`1`) |

Another variable is another 64-byte record of the same shape at `0x140`, `0x180` and so on. The PROM reads `NoACPIIO` for the
local node and treats a value that parses to non-zero as set (`0xff5831cc` to `0xff583210`). (established as a reading of the
code; the image itself is **inferred** to work)

A model that only serves reads is enough for this. `setenv` and `initlog` also need the store path of the flash class in use
([writing the flash](../../../devices/shub/shub2.md#the-flash-open-and-the-lbi-byte-registers)).
