# IP27 base I/O PROM: how it picks, loads and refuses a program, and why it has no os_type

Question answered: on an Origin 200, Origin 2000 or Onyx2, does the stock PROM carry an operating-system type (an `os_type` variable or any
table that names IRIX against another OS), which variables choose the program it starts, and what does the loader accept. A Windows NT port
that wants a "non-IRIX loader" needs the second and third answers; the first is a negative.

Ratings: the repository labels (**established**, **observed**, **software expectation**, **inferred**, **approximation**, **unknown**; [AGENTS.md](../../../AGENTS.md)) with the emulator manual-page rating
beside each in brackets. A fact read from a shipped binary is established here and a *software expectation* there. Nothing was run and no
hardware was read. Sources: the unpacked `io6prom` segment (SGI Version 6.156, built 11:26:28 AM Nov 18, 2003, from its own version string;
load `0x11c00000`, flat file offset = address - `0x11c00000`), the unpacked `ip27prom` payload (6.156, built 11:27:56 AM Nov 18, 2003; load `0x1fc00000`),
the unpacked `ip35prom` payload, the IP27 `unix`, `sash64` and `sash.ARCS`; the public Linux `block/partitions/sgi.c` and `arch/mips/include/asm/sn/kldir.h`
(Linux db2ddb87). Unpack with `retools/tools/prom/promkit unpack`.

## Short answers

| Question | Answer | Rating |
|---|---|---|
| Does any stock PROM or kernel store or check an `os_type`? | No. The word is in none of the three PROM payloads, `unix`, `sash64` or `sash.ARCS` (below). The base I/O monitor's variable table has 42 rows and none names an OS kind. | established [software expectation] for the images listed; other PROM builds not read |
| How does the stock monitor choose what to start? | Only by four path variables (`SystemPartition`, `OSLoadPartition`, `OSLoader`, `OSLoadFilename`), `OSLoadOptions` and the `AutoLoad` flag, or by a `boot -f FILE` command. There is no per-OS record. | established [software expectation] for the variable table and the reads; the call chain from `AutoLoad` to the loader was not traced |
| What will the loader start? | A 64-bit ELF executable (class 2, type 2), or a relocatable ELF64 (type 1). A 32-bit ELF, a non-ELF file (including ECOFF and PE) and a dynamic ELF (type 3) are refused. | established [software expectation] |
| Does it check the byte order of the program? | No. The ELF data-encoding byte is never read, and the "opposite endian" refusal in `Execute` tests a flag that nothing in the image sets. A little-endian ELF64 is refused by accident of the type field, not by a byte-order test. | established [software expectation]; "nothing sets it" is bounded by an address search of the whole image |
| Where does a request to run a different OS live? | Nowhere in stock firmware. NVRAM offset `0x467` is the table's `nogui` row and no row carries a byte-order request. | established [software expectation] for the table |

## The search, with its controls

Strings searched case-insensitively for a standalone `os_type` or `ostype` (not preceded by a letter or digit):

| Image | `os_type` hits | Positive control in the same image |
|---|---|---|
| `io6prom` segment (773,406 bytes) | 0 | `OSLoadPartition`, `AutoLoad` and the other table names found |
| `ip27prom` payload (908,752 bytes) | 0 | `Segment %s not found.`, `Transferring contents of BASEIO PROM to memory` found |
| `ip35prom` payload (1,476,264 bytes) | 0 | image read; no OS-variable strings in this payload (the base I/O monitor of the IP35 family is another image) |
| IP27 `unix` | 0 | `ios_type` (2 hits, an unrelated I/O-subsystem name) |
| `sash64`, `sash.ARCS` | 0 | none needed: these are the stand-alone shell, not the monitor |

Earlier searches of the repositories found no `os_type` for the same reason: the name is not in any shipped IRIX or PROM image. It belongs to
a port's own firmware design, not to SGI's.

## The variable table

The base I/O monitor keeps its ARCS variables in the Timekeeper NVRAM ([PROM environment](prom-environment.md)). The rows come from a table in the
image.

| Fact | Value | Rating |
|---|---|---|
| Table address | `0x11ca7e28` (file offset `0xa7e28`) | established [software expectation] |
| Row stride and layout | 48 bytes: name, a 32-byte NUL-padded field at +0; pointer to the default string at +32 (an 8-byte pointer with `0xc000000000000000` in the top half); NVRAM offset at +40 (32 bits); field length at +44 (32 bits) | established [software expectation] |
| Row count | 42, then a zero row at `0x11ca8608` | established [software expectation] |
| Order of the first rows | `OSLoadOptions`, `AutoLoad`, `dbgtty`, `root`, `swap`, `dumpdev`, `tg0mode`, `fastmem`, `nonstop`, `rbaud`, `SystemPartition`, `OSLoadPartition`, `OSLoader`, `OSLoadFilename`, `AltOSPath`, `TimeZone`, `console` ... `netpasswd_key` | established [software expectation] |
| Offsets and lengths | every row's offset, length and default agree with the layout table in [PROM environment](prom-environment.md) | established [software expectation] |
| `AltOSPath` | NVRAM offset `0x477`, 50 bytes, default empty. Where the monitor uses it was not traced. | established (row); unknown (use) |
| Offset `0x467` | the `nogui` row, length 1. No row for a byte-order request. | established [software expectation] |

The zero row is followed at once by pointer data of another table (`0x11ca8638`), so a 43rd row cannot be appended in place. The table's highest offset is `tg0mode`
(`0x3905`, 32 bytes, ending at `0x3925`); offsets `0x3925` to `0x7fca` have no row.

## How the monitor picks a program

- The routine at `0x11c7391c` reads the four path variables by name (`SystemPartition` string at `0x11c95048`, `OSLoadPartition` at `0x11c950b0`,
  `OSLoader` at `0x11c959a8`, `OSLoadFilename` at `0x11c959b8`) and takes the "not set" path at `0x11c73a00` if any is missing. It then compares a
  word it read from the device with `0x0be5a941` at `0x11c73a6c`, which is the SGI disk volume-header magic that Linux names `SGI_LABEL_MAGIC`. Established
  [software expectation] for the reads and the compare; the label meaning is inferred from Linux.
- The names are also read at `0x11c0ce6c` (`SystemPartition`) and `0x11c0cef0` (`OSLoadPartition`) by a routine that copies a path string and rewrites separators (`;` becomes `/` followed by a space; the byte test
  at `0x11c0cf08` to `0x11c0cf14`). The messages `No SystemPartition set`, `SystemPartition is not set correctly`, `No OSLoadPartition set` and `OSLoadPartition is not set correctly` sit at `0x11c95058` to `0x11c950f0`.
- `boot [-f FILE] [-n] [ARGS]` loads and executes a named file (help text at `0x11c890b8`). `AutoLoad` is a one-letter flag, `NoAutoLoad` the
  run-time override that the console-open failure path sets ([prom-console-input.md](prom-console-input.md)).
- The strings `OSLoadOptions=auto` (`0x11ca1830`, used at `0x11c75b98`) and `OSLoadOptions=mini` (`0x11c94ed0`) exist; what sets them was not traced.

Not traced: the call chain from `AutoLoad` or `boot` to the loader below, how `OSLoader` and `OSLoadFilename` are joined into the path, and what `AltOSPath` does.
Unknown; the route is to follow the callers of the loader (`0x11c0cfb0`).

## What the loader accepts

`loadbin` (`0x11c0cfb0`, read in full to the dispatch):

1. Clears the doubleword at `0x11ec7b70` (`sd zero` at `0x11c0d00c`). Prints "enter loadbin %s" when the word at `0x11cbd678` is non-zero (a debug switch; its setter was not traced).
2. Opens the file (`0x11c6c714`), retrying while the error is 5 and fewer than five tries have passed (the tape-wait path, "Waiting for the tape to become available...").
3. Reads exactly 5 bytes (the length test at `0x11c0d138` compares the count with 5; any other count prints "Problem reading file magic id, err %d cnt %d.").
4. Requires bytes 0 to 3 to be `7f 45 4c 46` (`0x11c0d1d8` to `0x11c0d214`). Anything else closes the file and returns 15 (`0x11c0d258`).
5. Reads byte 4 (the ELF class): 2 goes to `loadelf64` (`0x11c0c9d4`); 1 prints "Can't boot 32 bit ELF" and returns 15; any other value prints "unknown ELF class %d." and returns 15.
6. `loadelf64` reads the ELF header with big-endian field reads (halfword at +16 for the type, +54 and +56 for the table counts). Type 2 (executable) goes to the segment loader `0x11c0c268`; type 1
   (relocatable) goes to the relocatable loader (`0x11c0b474`, message "loading Elf64 relocatable"); type 3 prints "cannot load a dynamic elf binary ..." and fails; any other type fails at `0x11c0cd68`.

Consequences, all established [software expectation] unless marked:

- ECOFF, COFF and PE images are not accepted by this loader. The Indy-era PROM's multi-format loader is not carried over.
- The data-encoding byte (byte 5) is never read. A little-endian ELF64 has its type at bytes 16 and 17 as `02 00`, which the big-endian halfword read sees as `0x0200`: no branch matches and the load
  fails at `0x11c0cd68`. That is by instruction reading (inferred), not an observed run.
- A program for the stock monitor must be a big-endian ELF64 executable. The only part of the file the loader reads before the type decision is the first five bytes.

## The "opposite endian" refusal is unreachable

`Execute` (`0x11c69b94`) loads a doubleword from `0x11ec7b70` at `0x11c69cc8`. When it is non-zero the routine prints "WARNING: file loaded but not executed: opposite endian"
(`0x11c95640`, referenced at `0x11c69cf0`) and returns 0 without invoking the program. When it is zero it goes on to the invoke routine (`0x11c3e28c`).

The doubleword is cleared by `loadbin` (`0x11c0d00c`) and by nothing else. A search of the whole image found no other store, no other address formation of
`0x11ec7b70` (as a literal, as the base `0x11ec4d20` plus `11856`, or as `daddiu ...,11856`), and no 64-bit literal-pool entry for it. So in this build the refusal cannot fire.
Established [software expectation], bounded by that search: a writer that built the address in a way the three forms miss is not excluded. The same message exists in the
Indy-era PROMs, where the flag is set by their loader ([IP20 PROM software](../ip20/prom-software.md), [IP22 reset byte order](../../../platforms/ip22/reset-byte-order.md)).

## What this means for a little-endian build

- A byte-order switch needs a little-endian monitor as well as a little-endian CPU PROM: nothing in the stock loader or `Execute` recognises byte order, and the loader reads headers big-endian.
  This agrees with [dual boot](../../../platforms/ip27/dual-boot.md), "Two more binaries per build".
- A big-endian half that starts a non-IRIX loader does it with the four path variables and a big-endian ELF64 executable. No stock field distinguishes that loader from `sash`.
- A byte-order or OS-type request has no stock home. NVRAM offsets between the end of `tg0mode` (`0x3925`) and the stored-partition byte (`0x7fcb`) have no table row and lie inside the
  checksummed range (`0x0e` to `0x7fd0`, [PROM environment](prom-environment.md)), so a byte stored there needs the checksum byte updated. Whether IRIX or the monitor writes to that span outside the table is unknown.

## Unknowns and the smallest test

| Unknown | Smallest test | Hardware |
|---|---|---|
| Caller chain from `AutoLoad` and `boot` to `loadbin`; use of `AltOSPath` | read the callers of `0x11c0cfb0` and `0x11c69b94` in this image | no |
| Whether the IO6 PROM of other builds sets the flag at the `Execute` check | disassemble the other builds, if held, and search for the same store | no |
| Whether the IP35 base I/O monitor (the IO9 image) has the same table and loader | unpack and search that image the same way (not held in this root) | no |
