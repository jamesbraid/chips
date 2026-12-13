# IRIX 6.5.30 IP35: what the SCSI disk driver asks of a disk's write cache

What the shipped disk driver does about a drive's volatile write cache, for a SCSI disk model that has to decide what to report.
Evidence: `dksc.o` of IRIX 6.5.30 for IP35 (`usr/cpu/sysgen/IP35boot/dksc.o`, sha256 prefix `acb1f72c`), disassembled as a relocatable
object; offsets are text offsets in that object. Nothing was run.
Grades: **established** (the instruction or table was read), **inferred**, **unknown**.

## What the driver builds

- **Reads and writes** put byte 0 and byte 1 of the command block in one halfword store: `0x2800` READ(10) (`li` at `0x20e8`),
  `0x2a00` WRITE(10) (`0x2114`), `0x8800` READ(16) (`0x2164`) and `0x8a00` WRITE(16) (`0x2160`). Byte 1 is zero, so the forced-unit-access,
  disable-page-out and protect bits are always clear. Established.
- **No cache-sync command.** The object loads no immediate `0x35` or `0x3500` (SYNCHRONIZE CACHE(10)) and no `0x91` or `0x9100`
  (SYNCHRONIZE CACHE(16)); the only halfword command-block immediates it loads are the four above. Established for this object. An
  earlier reading of the linked IP35 kernel found the same absence across the kernel's text and found the IP27 and IP30 base-release
  drivers the same; those were not re-read here (inferred).
- **Mode pages.** An earlier reading of the linked kernel found the driver reads page `0x0a` (control) and the all-pages request
  (`0x3f`), takes only the block size and the format page from the reply, never examines caching page `0x08`, and builds MODE SELECT
  only as a pass-through of a program's request and one fixed twelve-byte parameter list with no page. Inferred here (not re-read).

## What follows for a disk model

IRIX 6.5 never sends SYNCHRONIZE CACHE, never sets FUA or DPO, and never reads or changes a disk's write-cache-enable bit on its
own. A guest therefore gets no flush barrier from the driver, and what a journalling filesystem is protected by on a write-cached
drive is the drive's cache being off or every acknowledged write being durable. The default that SGI-shipped drives report for the
write-cache-enable bit is **inferred** to be disabled (a posted `fx` listing of an SGI-branded O2 drive reads "Drive buffered writes disabled"; unknown for the
specific Octane, Origin 300 and Fuel parts). A model may report either, and should report enabled only when its acknowledged writes
survive a crash. The `fx` utility is the one IRIX program that writes the caching page, on the user's command only; see
[the SCSI disk drives page](../../../devices/scsi-disks/README.md).
