# AIC-7880 register map: what the AIC-7870 book leaves open or contradicts

Question. Which facts of the AIC-7880 register map ([registers.md](../devices/aic7880/registers.md)) cannot be settled from the
held AIC-7870 data book and the public drivers? The map is complete for the book's registers; the entries below are the
items it records as unknown or as a conflict. Every register fact is inferred for the AIC-7880, as
[the chip page](../devices/aic7880/README.md#complete-register-map) explains.

Status: **unknown** for everything below.

- **Conflicts inside the book.** Each is recorded in the register's `doc`, with the reading chosen.
  - The queue-out FIFO read by the host: the host register table (PDF 61) prints 0x9c, the description (PDF 149), the SCB table (PDF 63) and the bit summary (PDF 68) print 0x9d. The map uses 0x9d, as the public Linux register file does. Route: an AIC-7880 book, or a read of the chip.
  - The PCI `STATUS` reset value: the register table gives the low byte 00, the bit list gives `TFBTBC` as 1 (0x0200 or 0x0280). No reset value is recorded. Route: a configuration read of an O2 controller after reset, or an AIC-7880 book.
  - The `SBLKCTL` reset value: the table prints `0` with a footnote on `WIDEPS#`; the bit list resets bits 7:6 to 1. No reset value is recorded. Route: the O2's `WIDEPS#` strap (a schematic), or a measured read.
  - `MAXLAT`: the description's bit diagram (PDF 126) shows bit 27 as zero, the summary diagram (PDF 67) as one, the table and the description text say 8. The map records 8. `SELTIMER`: the description and table say read only, the bit summary box says R/W; the map records read only. `DSLATTIME`: the table says read only, the description lets `HADDLDSEL` be written; the map records read/write with the upper bits read only. `EXROMCTL`: the description prints the writable bits as 31-15, the diagram as 31-16; the map records 31:16.
  - The `QINFIFO` reset: the table gives 00, the bit definitions give x. No reset value is recorded.
- **`STIMESEL` value 0.** The book prints `256 s` (checked on the page image) where the other three values are milliseconds; the public Linux driver and Adaptec's IRIX interface header give 256 ms, the reading used (inferred). Route: a timing measurement on an AIC-7880, or the AIC-7880 book.
- **Differences from the AIC-7870 that the map cannot show.** The Ultra rate values in `SCSIRATE` (the Linux rate table pairs values 0, 1 and 2 with `FAST20`; established only); the input clock of the O2 controller; the revision value (the book gives 0x01, an O2 console capture reports 0x00); the registers at 0x1a and 0x1b that the Linux file names for other chips and the book calls spare; whether `SCBRAMSEL` (`DEVCONFIG` bit 7) does anything. Route: an AIC-7880 data book, or a measured capture from the O2 chip with a stated test.
- **The device ID the O2 chips report.** The public ID table and the shipped IRIX driver's registration name 0x8078 (and 0x8178) for the AIC-7880; no capture of the O2's configuration header is held. Route: a configuration read of an O2 controller, under a stated read-only plan.
- **The SCB definition.** The book's SCB layout page is not in the held copy, and the SCB contents are firmware convention. The map has a byte window only. Route: the full book, or the sequencer program the IRIX driver loads.
- **`INTCODE` values and the sequencer program.** Firmware convention. Not a chip property.
- **Instruction opcodes 0x6 and 0x7** (`BMOV` and `MVI16` in the public assembler) and any form the assembler does not define: whether the AIC-7880 executes them. The Linux download code never sends either to a chip with the AIC-7880's feature set. Route: the AIC-7880 book, or the IRIX hardware interface module's program.
- **The rest of the hardware interface module.** The initialisation, reset, delay and enqueue paths are written up on [the chip page](../devices/aic7880/README.md#what-the-shipped-drivers-do). The IRIX bus reset and the reselection path of the sequencer program are written up too. The completion side (`PH_ScbCompleted`, `Ph_EnableNextScbArray`) and the rest of the sequencer program are not yet read. Route: read those routines in full and record the offsets and the order of the accesses.
- **Registers the book lists with an unknown reset (`xx`)**: `SCSISIGI`, `SCSIDATL`, `SCSIDATH`, `SCSIBUSL`, `SCSIBUSH`, `SEQRAM`, `FUNCTION1`, `DFDAT`. Route: an AIC-7880 book or a measured read.
- **Which of the book's fixed-zero bits the AIC-7880 keeps** (for example `DFCNTRL` bit 7, `SXFRCTL0` bit 0, the `ERROR` bits 1:0, which the Linux file names `ILLSADDR` and `ILLHADDR` for another chip, and `DEVSTATUS` bit 4, which Linux names `REXTVALID` for Ultra parts). Route: an AIC-7880 book.
