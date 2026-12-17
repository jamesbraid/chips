# Origin 200: the ARCHIVE Python tape drive and what IRIX does with each product string

Question answered: is the tape product string `Python 25601` (ARCHIVE Python DDS-1, a 4 mm DAT) a real Origin 200 tape option, or a stand-in for the
`Python 02779-XXX` drive that a real Origin 200 listing records? Also covers the ARCHIVE "Python" DDS drives (DAT, 4 mm tape, DDS-1 and DDS-2) and
the IRIX tape-driver tables (`tpsc`, the `tps` device names) that classify them.

## Short answer

| Fact | Rating |
|---|---|
| A published Origin 200 hardware inventory (`hinv -mvvv`) lists the tape as `peripheral SCSI TAPE, ID 5, ARCHIVE Python 02779-XXX` on the second on-board SCSI adapter (pci id 1), beside a CD-ROM at ID 6. The system disk on the first adapter is listed as `SGI IBM  DCHS04Y`. | observed (that machine) |
| `Python 25601` is **not** the drive in that listing. It is a different ARCHIVE Python model, the one IRIX classifies as DDS-1. The two strings differ at the eighth character, so the 02779 drive is a different model, not a revision of 25601 (the DDS-2 string `Python 01931` differs at the ninth). | established |
| No source held states which tape options SGI offered on the Origin 200, so whether a 25601 was ever sold or fitted in one is **unknown**. It would be settled by an Origin 200 price list or option list, or another machine's inventory showing it. A model that presents `Python 25601` is substituting a drive IRIX recognises for the one the machine recorded, not reproducing the recorded one. | unknown (option); established (substitution) |
| `-XXX` is part of the product field. The INQUIRY product field is 16 bytes, and `Python 02779-XXX` is exactly 16 characters. IRIX's own `mt status` example prints the same shape with a four-character revision after it (`ARCHIVE: Python 25601-XXX` followed by `2.63`). | established |

The listing concatenates the INQUIRY vendor field (8 bytes) and product field (16 bytes), each space-padded, so `ARCHIVE Python 02779-XXX` decodes to vendor `ARCHIVE ` (seven letters and one trailing space) and product `Python 02779-XXX`. The standard INQUIRY response also carries a 4-byte product revision level after them; the listing does not show it, and IRIX compares only the vendor and product fields (the drive table has a vendor length and a product length per entry and no revision), so the real drive's revision is **unknown**. An `mt status` listing from that drive would settle it. **established** for the field layout and for IRIX's comparison (6.5.7 tape driver and its table).

## Where the drive sits on the Origin 200

The published Origin 200 `hinv -mvvv` listing, in full for the BaseIO board, is:

(paste as an indented block; the outer fence here would otherwise break)

        BASEIO IO Board, Module 1, Slot MotherBoard
            ASIC BRIDGE Rev 4, (widget 8)
            adapter PCI-SCSI Rev 5, (pci id 0)
                peripheral SCSI DISK, ID 1, SGI IBM  DCHS04Y
            adapter PCI-SCSI Rev 5, (pci id 1)
                peripheral SCSI TAPE, ID 5, ARCHIVE Python 02779-XXX
                peripheral SCSI CDROM, ID 6, TOSHIBA CD-ROM XM-5701TA
            adapter IOC3 Rev 1, (pci id 2)

**observed** (that machine). The tape is a peer of the system disk on the SCSI fabric: the disk is at ID 1 on the first adapter (pci id 0), the tape at ID 5 and the CD-ROM at ID 6 on the second (pci id 1).

The Origin 200 Owner's Guide (007-3708-002) says each module has two internal SCSI channels (Table 1-2, printed p. 17): channel 0 is Fast-20 SCSI-II, 16-bit wide, 20 MHz, 40 MB/s, serving the 3.5-inch drives; channel 1 is Fast SCSI-II, 8-bit narrow, 10 MHz, 10 MB/s, serving the 5.25-inch bay. The 5.25-inch drives are controlled by channel 1 and their IDs are set by jumpers on the drives (printed p. 14). **established** for the guide's statements. That the second adapter in the listing (pci id 1) is channel 1 is **inferred**: the listing shows the tape and CD-ROM, both 5.25-inch peripherals, on it. That the drive is full-height or half-height is not stated.

The command contract a tape driver needs from any sequential-access target is on [the tape target page](../../devices/scsi-tapes/README.md).

## What the IRIX tape tables recognise

Evidence: IRIX 6.5.7 source (the tape driver's identification routine and its drive table, and the standalone tape table), and the drive-table configuration file shipped in the 6.5-base and 6.5.30 media, which holds the same entries.

- **Kernel table.** The driver walks its table comparing the INQUIRY vendor field for the entry's vendor length (7 for ARCHIVE) and the product field for the entry's product length (12 for the Python entries). The ARCHIVE DAT entries are exactly two: `Python 25601` (marked DDS-1) and `Python 01931` (marked DDS-2; this one alone adds the compression flag, and uses mode page `0x0f` for compression control). Other DAT entries are SEAGATE `DAT    06240`, HP `C5683A`, SONY `SDT-9000` (DDS-3), `SDT-10000` and `SDT-11000` (DDS-4). Established, read in the 6.5.7 source and in the 6.5-base and 6.5.30 configuration files.
- **No match means the generic type.** A drive that matches nothing gets the generic entry: a 512-byte block size and only the "space to end of data" capability, no variable-length blocks, no filemark-set, no partitions, no audio mode. `Python 02779-XXX` matches nothing in the kernel table (against `Python 25601` the compare fails at the eighth product character, "0" against "2"; against `Python 01931` it fails at the ninth, "2" against "1"), so a stock kernel treats it as an unknown tape. Established for the table; that the driver then refuses the extended-status request that `oltape` makes was observed on a 6.5.30 guest and is not re-derived here (observed).
- **What a recognised ARCHIVE Python DDS-1 entry enables.** The entry's capability flags are backspace by file and by record, append, setmarks, partitions, position preview, synchronise, space to end of data, check-ready, variable-length blocks, settable block size, suppress-incorrect-length, audio mode, seek, and any-type change. Its default block size is 512 bytes and its maximum transfer is 512 times 512 bytes (256 KiB). **established**, read in the 6.5.7 drive table; the DDS-2 entry differs by the compression flag. The generic entry has none of these.
- **IRIX identifies a drive only when the INQUIRY additional-length byte is non-zero.** **observed** on a 6.5.30 guest by a clean-room reader; not re-derived from source here.
- **Standalone code differs.** The standalone tape table used by the standalone shell and install tools matches ARCHIVE `Python` on only its first six characters, so any ARCHIVE Python drive, including 02779-XXX, is treated as a DAT there. Established, 6.5.7 source.
- The 6.5.7 and 6.5.30 tables hold no entry for any ARCHIVE Python above DDS-2, so the real 02779 drive's DDS generation is **unknown** from these sources. It would be settled by that drive's maker's data sheet or an `mt status` listing from it.

## What a model should present

If the aim is to reproduce the recorded machine, present vendor `ARCHIVE ` and product `Python 02779-XXX` and accept that a stock kernel then treats the drive as a generic tape with a 512-byte block size. If the aim is full DAT behaviour under IRIX, present `Python 25601` (DDS-1) or `Python 01931` (DDS-2) and record it as a substitution, as above. Software expectation for the guest; the recorded drive's real command set remains unknown.

## Unknowns

| Unknown | What would settle it |
|---|---|
| The recorded drive's DDS generation (no table entry above DDS-2) and its 4-byte INQUIRY revision | The maker's data sheet or an `mt status` listing from that drive |
| The default and supported block sizes and the default density code the Origin 200's drive reports through READ BLOCK LIMITS and the MODE SENSE block descriptor | A capture from that drive, or its data sheet |
| Which mode pages IRIX's tools read beyond the block descriptor (the data-compression page `0x0f` and the device-configuration page are the usual ones) and what value they expect | The IRIX tape tools' behaviour against a drive, or a bus capture |
| Which of the DAT profile's features (partitions, setmarks, audio mode) `oltape` and `mt` actually use | The same |

Two earlier unknowns are answered on [the sequential-access page](../../devices/scsi-tapes/README.md). The IRIX tape driver issues PREVENT/ALLOW MEDIUM REMOVAL
only when the drive's table entry carries the prevent flag, which the ARCHIVE Python DDS-1 and DDS-2 entries do and the generic entry for an unrecognised drive does not, and
issues READ POSITION to SCSI-2 and later drives ([which opcodes IRIX issues](../../devices/scsi-tapes/README.md#which-opcodes-irix-issues); software expectation, read in the IRIX 6.5.7 driver). The sense keys and
codes it accepts for filemark, end-of-data and end-of-medium are in [what IRIX accepts](../../devices/scsi-tapes/README.md#what-irix-accepts) (6.5.7 driver; the 6.5.30 kernel was not compared). So a
drive presented as `Python 02779-XXX` under the generic entry is never sent PREVENT/ALLOW.
