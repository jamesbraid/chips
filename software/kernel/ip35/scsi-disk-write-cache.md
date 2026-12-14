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
- **Mode pages (linked kernels, re-read).** The disk driver in the linked IRIX 6.5.30 IP35 and IP27 kernels (driver
  text starts at `0xc00000000010a958` in IP35 and `0xc0000000000cfe48` in IP27; offsets below count bytes from that
  first routine and agree in both kernels) was disassembled in full for these points:
  - A six-byte MODE SENSE (opcode `0x1a`, byte 1 zero) for the control page `0x0a` with allocation length 20: the page
    and length are stored over a template at driver offsets `0x4480` and `0x4494`. The reply is read at one byte only,
    byte 3 of the page. Software expectation (disassembly); established for the driver's own handling.
  - The same template for all pages (`0x3f`) with allocation length `0xfe`, issued at disk open (driver offsets `0x4654`
    to `0x467c`). The reply walk steps from page to page and compares each page code, masked to six bits, only with 3;
    from the reply the driver takes the block size and the format page and nothing else, and never examines page
    `0x08`. A program's pass-through MODE SENSE returns the raw reply to the program, which is not the driver examining it.
  - MODE SELECT is built in two places only: pass-through of a program's own request, and one fixed construction of a
    twelve-byte parameter list (four-byte header plus eight-byte block descriptor), which cannot carry a mode page.
    The CDB bytes `15 10 00 00 0c 00` (opcode `0x15`, page-format bit, list length 12) are stored at driver offsets
    `0x4b6c` to `0x4b9c`; the list is filled near `0x4db8`: header byte 3 (block descriptor length) is 8 and the block
    length sits in descriptor bytes 5 to 7. Established for the fixed construction and the two build sites; that no
    other kernel object builds MODE SELECT was not repeated (the opcode byte is too common to scan for).
  - This replaces the page's earlier "inferred, not re-read" grade for the control-page and all-pages requests: those
    two are now read in the linked kernels.
- **Fixed command list.** The driver's fixed commands are TEST UNIT READY, REASSIGN BLOCKS, SEND DIAGNOSTIC, MODE SENSE,
  MODE SELECT, FORMAT, START STOP, READ and WRITE (10), READ CAPACITY (10 and 16) and READ DEFECT DATA. The seven
  six-byte templates in the small-data area start `00`, `07`, `1a`, `15`, `04 18`, `1d 04` and `1b`; the ten-byte table
  holds `28`, `2a`, `25`, `9e 10` (the 16-byte capacity form) and `37`. Neither SYNCHRONIZE CACHE opcode (`0x35`,
  `0x91`) is in either, and no immediate `0x35`, `0x3500`, `0x91` or `0x9100` is loaded anywhere in the driver text.
  Established (disassembly).
- **Whole-kernel scan.** A linear scan of the whole IP35 6.5.30 kernel text, symbolised and unsymbolised code alike,
  for immediate loads of `0x35`, `0x91`, `0x3500` and `0x9100` found 12 loads of `0x35`, 22 of `0x91` and no halfword
  hits. None is stored into a command block as a SCSI opcode. Three `0x35` loads are stored: one is the ATA command byte
  in the kernel's SCSI-to-ATA translation (whose other command immediates are the ATA DMA commands `0xc8`, `0xca` and the
  48-bit forms `0x25`, `0x35`, and which loads neither `0xe7` nor `0xea`, the ATA cache-flush commands); the other two are
  stores into kernel records with no SCSI context. The rest are a call argument or compares and loads in networking,
  synchronisation, interrupt and device-attach code; two of the `0x91` hits compare reply bytes 12 and 13 with `0x91` and
  `0x36`, the positions of sense data's additional code and qualifier. Established for immediate constants in that one
  kernel. Not covered: opcodes held only in data tables or computed (the driver's own tables were read separately,
  above), loadable modules, the IP30 and IP32 kernels, the installer kernels.
- **Base-release driver.** The 6.5 base-release IP30 driver object (from the 6.5 base disc image, SHA-256
  `4a65a698edd5f90fc2a4239bb01b747683aae87c9a6aa51260413afb636603a2`) also has no immediate `0x35` or `0x91`
  construction and one all-pages request at text offset `0x364c`. Established for that object on those two points; an
  earlier reading reported the same for the IP22 and IP27 base-release drivers (reported, not re-read here).
- **Kernels read.** IP35 `unix.IP35` 6.5.30 (release string `6.5.30m`, SHA-256
  `8404e226a649c622ebefe452a234566d74cbb81e802d793f22acdcbab518b9a8`) and IP27 `unix.IP27` 6.5.30 (SHA-256
  `cbdb02ea5d334ecac949a6524a363e6c945f94baf438d41e8d9248eda0377bdf`). The driver offsets above land on the cited
  instruction in both kernels (for example `0x20e8` is the load of `0x2800`; `0x4b9c` is the store of the `0x15` byte).
  The earlier IP30 and IP32 6.5.30 readings of the command templates are reported only: no IP30 or IP32 6.5.30 kernel
  was available to re-read.

## What follows for a disk model

IRIX 6.5 never sends SYNCHRONIZE CACHE, never sets FUA or DPO, and never reads or changes a disk's write-cache-enable bit on its
own. A guest therefore gets no flush barrier from the driver, and what a journalling filesystem is protected by on a write-cached
drive is the drive's cache being off or every acknowledged write being durable. The default that SGI-shipped drives report for the
write-cache-enable bit is **inferred** to be disabled (a posted `fx` listing of an SGI-branded O2 drive reads "Drive buffered writes disabled"; unknown for the
specific Octane, Origin 300 and Fuel parts). A model may report either, and should report enabled only when its acknowledged writes
survive a crash. The `fx` utility is the one IRIX program that writes the caching page, on the user's command only; see
[the SCSI disk drives page](../../../devices/scsi-disks/README.md).

Other guests' flush behaviour against a disk that reports the write-cache-enable bit (software expectation, public
driver files, behaviour only):

- Linux `sd` flushes only a disk that reports WCE=1: `sd_set_flush_flag` sets `BLK_FEAT_WRITE_CACHE` only when the
  disk's WCE is set, and the block layer issues a flush only for a queue with that feature; `sd_shutdown` and the suspend
  path call `sd_sync_cache` only if WCE is set and media is present; `sd_setup_flush_cmnd` builds SYNCHRONIZE CACHE(10)
  or (16). A WCE=0 disk gets no flushes from Linux. Checked against Linux v6.12 `drivers/scsi/sd.c`, `block/blk-flush.c`
  and `include/linux/blkdev.h`.
- NetBSD `sd` sends SYNCHRONIZE CACHE(10) at last close and at shutdown whether or not the disk reports a write cache:
  any write sets `SDF_DIRTY`, and `sd_lastclose` and `sd_shutdown` call `sd_flush` when it is set; `sd_flush` issues
  `SCSI_SYNCHRONIZE_CACHE_10` for a SCSI-2 or later device without the no-sync quirk. Checked against NetBSD
  `sys/dev/scsipi/sd.c` (trunk, 2026-11-01).
- Expected open-time traffic from an IRIX disk driver, for a trace to confirm: one MODE SENSE for page `0x0a`, one for all
  pages (`0x3f`), none for page `0x08`, and no opcode `0x35` or `0x91` across `sync`, an unmount of a written filesystem
  or a clean shutdown. A `0x35` or `0x91` in such a trace would mean a path the scans above did not find.
