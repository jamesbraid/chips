# R3000 Indigo (IP12): board assemblies, parts lists and PROM part numbers

Which assembly revision of the R3000 Indigo board carries which audio gate array, SCSI chip, PROM and interface ASICs, read from SGI's field-service parts database. It settles
what the [IP12 page](README.md#parts-that-vary-between-boards-settled-as-far-as-software-shows) left open (which board gives which audio revision) as far as a parts list can, and it
identifies two held PROM images by checksum.

Labels are **established**, **observed**, **software expectation**, **inferred**, **approximation** and **unknown** per [AGENTS.md](../../AGENTS.md). Tag **[parts list]**: the "Parts Bill Of Maintenance" records for the assemblies named, on the OASIS III
service CD (version 2.1.1, March 1995), a published service disc. A parts list says what an assembly was built with and names parts by description, not by silicon revision; what a part
reports when read (the audio revision key, the SCSI chip revision) is never in it, so every such link is **inferred**. Nothing was measured on a board. IRIX 6.5.7 source was read only for how the SCSI chip revision and audio revision key are read (short-answer section).

## Short answer: what each assembly most likely reports

Question answered: which WD33C93 revision (A or B) and which audio revision (the audio part's revision key, "Iris Audio Processor: revision N" in `hinv`) go with each R3000 Indigo board assembly (030-8044-003 to -006, 030-8118-001, 030-4000/4001)? How each value is read: the SCSI chip reports its revision through the microcode-revision register after a reset; IRIX 6.5.7 source treats a value of 0 to `0xA` as a WD33C93A and `0xB` or above as a WD33C93B, and `hinv` prints the value (A parts read 9; B parts read C or D, **established**, source and published `hinv`). The audio revision is the revision-level key in the audio gate array's register 7, which the DSP copies to the host; IRIX 6.5.7 PROM source notes that official gate arrays have bit 7 of it clear and that the bit floats high when no audio part is present (**established**). Published `hinv` listings show audio revision 3 with the HAL1 part and 10 with AUD1; the mapping from part to number is **inferred**.

| Assembly | SCSI chip reported | Audio revision reported | Grade |
|---|---|---|---|
| 030-8044-003, -006 | WD33C93A, revision 9 (parts-list entry 33C93) | 3 (HAL1) | inferred, from the parts list |
| 030-8044-004, -005 | WD33C93B, revision C or D (entry 9818828) | 10 (AUD1) | inferred |
| 030-8118-001, 030-4000-001 | WD33C93B (entries 9818833 and 33C93B) | 10 (AUD1) | inferred |
| 030-4001-001 | WD33C93B (entry 9818828) | 10 (AUD1) | inferred |

No capture pairs a printed `hinv` with an assembly label, so the table cannot be confirmed, and the published listings include pairings it does not predict (see "What stays unexplained" below). That measurement is the one that would settle the row.

## The assemblies

All rows are [parts list]. "HP1" is the parts list's name for this board; the schematic held for the page above is 032-8044-003, and the parts list names its own schematic as 032-8044-003 for
assembly -003 and 032-8044-004 for -006. The HAL1 entry is a programmed part ("GATE ARRAY ASSY HAL1", 070-8053-003); AUD1 is a bought gate array ("GATE ARRAY AUD1 84 PLCC", 9700847).

| Assembly | Parts-list title | PROM part | Audio gate array | SCSI chip entry | Other |
|---|---|---|---|---|---|
| 030-8044-003 | PCA HP1 33MHZ, rework to -005 | 070-8088-001 (superseded by -002) | HAL1, 070-8053-003 | IC 33C93 (9818008) | PAL 070-8052-001 "HP1 INT2 FIX" |
| 030-8044-004 | PCA HP1 33MHZ, rework to -005 | 070-8088-002 (superseded by -003) | AUD1 | IC CNTRL SCSI INTFC (9818828) | same PAL |
| 030-8044-005 | PCA HP1 33HMZ, no rework note | 070-8088-003, "HP1 EXP CKSM:8653" | AUD1 | 9818828 | same PAL |
| 030-8044-006 | PCA HP1, "not used, replaced by -005" | 070-8088-003 | HAL1, 070-8053-003 | 9818008 | a GAL 16V8 in place of the PAL; own board, artwork and schematic numbers |
| 030-8118-001 | PCA HP1 33HMZ | 070-8088-003 | AUD1 | IC 33C93B (9818833) | |
| 030-4000-001, 030-4001-001 | PCA HP1 with EDLC (8118, 8044) | 070-8088-003 | AUD1 | 33C93B (-4000), 9818828 (-4001) | an EDLC Ethernet gate array |
| 030-8096-001 to -005 | PCA HP2, the R4000 Indigo (IP20) | not listed | AUD1 | 9818828 (-001), 33C93B (-005) | MC1 and DMUX gate arrays |

Every row above lists the INT2 gate array (a PLCC part, 9700813) and "HPC1.5 REV A" (9700839); the R3000 rows add "PIC 1.5, 224 pin PPGA" (9700840), and the R4000 rows an MC instead. The DSP is
one 9018862 "DSP CMOS RAM based 56K, 20 MHz" on every row; oscillators of 22.579, 24.576 and 3.672 MHz appear on the R3000 Indigo rows. **Established** that the lists say this.

Consequences, each stated with its grade:

- **Audio part.** The audio gate array changes from HAL1 to AUD1 between -003 and -004, together with the SCSI chip entry and the PROM part. The R4000 board's every listed revision uses AUD1, and every published `hinv`
  of an R4000 Indigo that prints the audio line shows revision 10 (70 of 70, [the IP12 page](README.md#parts-that-vary-between-boards-settled-as-far-as-software-shows)). So **inferred**: audio revision 10 is the AUD1 part and
  revision 3, which only R3000 boards print, is the HAL1 part of -003 (and the unused -006). The mapping is read from two coincidences, not from a document that names the key.
- **SCSI chip.** The early population (WD33C93A, `hinv` revision 9) matches the -003 and -006 entry "33C93" (9818008); the later populations (WD33C93B revisions C and D) match 9818828 and 9818833. **Inferred**
  from the timing and the part descriptions only: no listing says which silicon revision a part number is.
- **What stays unexplained.** The published pairings of a WD33C93B with audio revision 3 (14 of 62 captures) and of a WD33C93A with audio revision 10 (3 of 62) fit no assembly above. Both lists tell service to rework
  -003 and -004 boards "to -005"; whether a rework swapped one chip and not the other, or whether boards were repaired with spares, is **unknown**.
- **No board in the lists carries the HPC1 of the first generation.** The R3000 and R4000 Indigo boards all list "HPC1.5 REV A"; the plain "HPC1 PGA" (9700822) appears only on the first revision of the 6U VME I/O board
  (030-5024-001), whose later revisions list the 1.5. **Established** for the lists; that a shipped Indigo's HPC is a 1.5 part is **inferred** (a list is not a unit). This contradicts nothing shipped software shows (nothing
  in the 5.3 objects reads the HPC revision bits). A NetBSD boot log that prints "HPC1" without ".5" names the family, not the revision, so it does not settle the part (**inferred**).
- **PROM images by checksum.** The list for -005 gives the checksum of 070-8088-003 as 8653. The 16-bit byte sum of the held Rev C image, 262144 bytes, is `0x8653` (the 32-bit sum is `0xfb8653`). So the held
  "070-8088-xxx" 4.0.1 Rev C of 9 July 1992 **is** 070-8088-003 (**established** by the match; for one image compared against the listed checksum the chance of a coincidence is one in 65536, and the successor order -001, -002, -003 fits the three banner dates). The Rev D image
  in the same collection is named 070-8088-002; the list gives it no checksum (its byte sum is `0x5359`), and its earlier banner date (24 March 1992) fits the supersession order. The 512 KiB image 070-8086-002 is listed on
  the Personal IRIS assemblies below with checksum `49AF412`, and the 32-bit byte sum of the held file is `0x049af412`: **established** identity.
- **The "INT2 fix" PAL.** Assemblies -003 to -005 list a programmed PAL, "070-8052-001, HP1 INT2 FIX", checksum 33B0, beside the INT2 gate array; -006 lists a GAL instead. The R3010 interrupt joins INT2's `INTR0` output in
  a PAL that the schematic draws as U69 ([IP12 page](README.md#interrupts)); that this part is that PAL is **inferred** (the name and the single PAL on the board). Its equations are not in the list.

## The Personal IRIS boards (id bit 15 clear)

The parts lists for assemblies 030-4002 to -4006 ("PCA IP12 with EDLC", "IP12+", "IP12+ELAN", "IP14", "IP14+"; PROM 070-8086-002 on all) list the DSP56001, three 32K x 8 static RAMs, the 22.579 and 24.576 MHz oscillators,
INT2, "HPC1.5 REV A", "PIC 1.5" and an EDLC. They list **no** HAL1 or AUD1 gate array and none of the converter parts the Indigo rows list (the 5336 class A/D converter, the dual D/A converter and the digital filter). **Established** that the lists say so. That these assemblies are the Personal IRIS boards is **inferred** from their names and from the PROM, 070-8086-002, which is the 4D/35 image. That puts a DSP and its memory on the Personal IRIS boards, contrary to [the audio page](audio.md)'s earlier statement that the board has no DSP;
the correction is on that page.

## Still unknown, and what would settle it

- Which silicon revision each SCSI and audio part number is, and so the exact link from assembly to the `hinv` numbers. Route: a `hinv` capture beside the board id word `0x1fbd0000` and the assembly label of the same
  board, or a parts catalogue that gives the revision of 070-8053-003 and 9700847.
- Which boards rework to -005 changed which parts. Route: the rework instruction the -003 list names (002-8044-002), not held.
- What the first 25 MHz revisions of the board carried: the parts database lists only the 33 MHz assemblies. Route: an earlier edition of the database or a board.
- The schematic 032-8044-004 (assembly -006) is not held; whether its audio sheets differ from sheets 29 to 36 of -003 is unknown.
