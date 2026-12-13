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

## What the IRIX tape tables recognise

Evidence: IRIX 6.5.7 source (the tape driver's identification routine and its drive table, and the standalone tape table), and the drive-table configuration file shipped in the 6.5-base and 6.5.30 media, which holds the same entries.

- **Kernel table.** The driver walks its table comparing the INQUIRY vendor field for the entry's vendor length (7 for ARCHIVE) and the product field for the entry's product length (12 for the Python entries). The ARCHIVE DAT entries are exactly two: `Python 25601` (marked DDS-1) and `Python 01931` (marked DDS-2; this one alone adds the compression flag, and uses mode page `0x0f` for compression control). Other DAT entries are SEAGATE `DAT    06240`, HP `C5683A`, SONY `SDT-9000` (DDS-3), `SDT-10000` and `SDT-11000` (DDS-4). Established, read in the 6.5.7 source and in the 6.5-base and 6.5.30 configuration files.
- **No match means the generic type.** A drive that matches nothing gets the generic entry: a 512-byte block size and only the "space to end of data" capability, no variable-length blocks, no filemark-set, no partitions, no audio mode. `Python 02779-XXX` matches nothing in the kernel table (the compare fails at the eighth product character, "0" against "2" or "0" against "1" at the third digit), so a stock kernel treats it as an unknown tape. Established for the table; that the driver then refuses the extended-status request that `oltape` makes was observed on a 6.5.30 guest and is not re-derived here (observed).
- **Standalone code differs.** The standalone tape table used by the standalone shell and install tools matches ARCHIVE `Python` on only its first six characters, so any ARCHIVE Python drive, including 02779-XXX, is treated as a DAT there. Established, 6.5.7 source.
- The 6.5.7 and 6.5.30 tables hold no entry for any ARCHIVE Python above DDS-2, so the real 02779 drive's DDS generation is **unknown** from these sources. It would be settled by that drive's maker's data sheet or an `mt status` listing from it.

## What a model should present

If the aim is to reproduce the recorded machine, present vendor `ARCHIVE ` and product `Python 02779-XXX` and accept that a stock kernel then treats the drive as a generic tape with a 512-byte block size. If the aim is full DAT behaviour under IRIX, present `Python 25601` (DDS-1) or `Python 01931` (DDS-2) and record it as a substitution, as above. Software expectation for the guest; the recorded drive's real command set remains unknown.
