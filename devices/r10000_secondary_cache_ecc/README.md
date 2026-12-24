# R10000 family secondary-cache error detection and delivery

This page covers how the R10000 detects errors in its secondary cache and what it does when one is found: the check matrix for the secondary data array, how a syndrome is classified, the correction and delivery rules, and the CP0 CacheErr fields that describe the error. The constants for the CacheErr fields are in [devices/r10000_secondary_cache_ecc/registers.toml](registers.toml), generated to [devices/r10000_secondary_cache_ecc/registers.md](registers.md). Nothing here was read from silicon or from a running machine.

Also searched as: R10000 L2 ECC, secondary cache ECC, SCCorEn, SysCorErr, SysUncErr, CacheErr, Cache Error exception, scache SBE, single-bit error, syndrome, ECC matrix, SCDataChk, SCTagChk, E7 tag ECC.

The O2 cache page, [platforms/ip32/cpu-cache.md](../../platforms/ip32/cpu-cache.md), already covers which operations write check bits, the SCCorEn read rule, and the Status.DE suppression. This page does not repeat those rules.

## Source and grades

- MIPS, *R10000 Microprocessor User's Manual*, version 2.0, 10 October 1996 (the date on the pages of the `techpubs` Library copy; the copy under `docs/library/cache/sgi-tech` instead prints "Version 2.0 of January 29, 1997" in its running headers, so the two printings differ), publication 007-2490-001. Printed pages 165, 171–172, 176–179, 200–202, 256, 265, 273–277, 281, 332 and 336–337 are cited below. The data matrix is on printed page 178 (Table 9-5) and the tag matrix on printed page 179 (Table 9-6). The page numbers are the printed numbers, not the PDF page indexes (the PDF page is the printed page plus 30).
- NEC, *VR10000 Series 64-/32-bit Microprocessor User's Manual*, fourth edition, March 2001, U10278EJ4V0UM00 ("NEC UM4"), chapter 9 (printed pages 194 to 196). It reprints the same error-protection text and both matrices for a manual that covers the R10000, R12000, R12000A and R12000L.
- IRIX 6.5.7 source tree, the R10000 cache-error handler, the secondary-cache ECC helpers and the R10000 constants header. Facts from it are software expectations: they show what the kernel computes and assumes, not what the chip does. Names are the source's; the explanations are ours.
- MIPS Technologies, *R10000 Errata, Processor Revision 2.3, 2.4 and 2.5*, 18 July 1996 ("R10000 errata"), and *Errata for the MIPS R10000 Microprocessor User's Manual, Version 1.1*, 19 July 1996 ("UM v1.1 errata").

Established means the manual states the fact. Inferred means a reasoned reading of the manual that the manual does not state in those words. Unknown items are listed at the end with what would settle them.

## Check bits for the secondary data array

- The secondary data array stores 128 data bits with nine check bits, ECC[8:0], and an even-parity bit, ECC[9]. Established (printed p. 178).
- For a 128-bit data word `d`, each check bit is the parity of `d` ANDed with a 128-bit mask. The mask for each ECC bit is below. Bit 127 is at the left of each mask. Established (printed p. 178, Table 9-5).
- ECC[9] is the even parity of the 128 data bits. Established (printed p. 178).

| ECC bit | 128-bit data mask | Data ones |
| ---: | --- | ---: |
| 8 | `ff03ffe306ff072162d0b0d000202080` | 53 |
| 7 | `ffff030fff0703b2100848c802909020` | 52 |
| 6 | `83ffff030503ff5c808404c438484850` | 53 |
| 5 | `42808012fcfbfc3ffd6202228504c408` | 52 |
| 4 | `214043ff808084ffff210101ffc20284` | 52 |
| 3 | `10232081444046bffc3fdf3f4c010142` | 52 |
| 2 | `0a12121823202100baffc0a0d0ffffc1` | 53 |
| 1 | `04090944131210084dc0e0ffe0c0ffff` | 52 |
| 0 | `010404200b0d0b4704e0ff60c3ffc0ff` | 53 |

The data-ones column counts the mask alone. The check-bit identity column adds one more, so the manual's printed row totals are 54 or 53. Each of the 128 data columns, read down the nine masks, has three or five ones, as the count printed under each column shows. Established (printed p. 178, Table 9-5). Counting that row, 84 columns have three and 44 have five.

Index Store Data (S) writes one 128-bit quadword: one doubleword comes from CP0 TagHi and TagLo, the other is zero-filled, and ECC[9:0] is stored as given by software from the CP0 ECC register (register 26), while the secondary tag and MRU bit stay intact (R10000 manual v2.0 printed p. 202). Established. The address names the quadword by the physical address and the way by PA[0]; the manual does not say which doubleword the TagHi/TagLo pair fills. The matrix does not establish the guest's byte order for a 128-bit quadword. It also does not establish the hardware's syndrome decoder.

The CP0 ECC register is 10 bits: bit 9 is the quadword parity bit (SP) and bits 8:0 are ECC[8:0]; bits 31:10 read as zero and are ignored on a store. Index Load Data (S) puts the 64-bit doubleword the physical address selects into TagHi (high word) and TagLo (low word) and all ten check bits into ECC, with ECC correction and checking suppressed. Established (printed pp. 201 and 273, Figure 14-23). The [cache page](../r10000_cache/README.md) records evidence that the word order on the refill path is the reverse of the manual's figure. The check bits cover the quadword, so a load of either doubleword is expected to return the same ten bits; the IRIX kernel reads the ECC register after the first doubleword in one routine and after the second in another. Established.

The tag array has seven check bits. Its matrix is in [the tag section below](#check-bits-for-the-secondary-tag-array).

## Syndrome classification

- For a read quadword, XOR its stored ECC[8:0] with the nine parities from the masks above. The result is a nine-bit syndrome. Inferred from the matrix.
- The 128 data columns and the nine identity columns are 137 distinct nonzero values. None of the data columns is a single one-bit value. Inferred from the matrix.
- A syndrome equal to one of the 128 data columns names that data bit. A syndrome equal to one identity column names that check bit. Inferred from the matrix, for one bad protected bit.
- Two bad bits, neither of them ECC[9], give a nonzero syndrome of even weight: the two columns are distinct and each has odd weight, so their sum is even and cannot match a single-bit class. Inferred from the matrix. This is the SECDED property the manual's Table 9-1 names for the data array (printed p. 173).
- ECC[9] is not one of the nine syndrome bits. When one of the two bad bits is ECC[9], the nine-bit syndrome is the other bad bit's column alone, with odd weight, and looks like a single-bit error in that bit. The manual says the parity bit "does not have any logical effect on the processor's ability to either detect or correct errors" (printed p. 176), which makes it a fast pre-check and not part of the code: in correction mode that pair is expected to be corrected as an ordinary single-bit error, and in noncorrection mode it is expected to go unseen, because a real data error flips the parity and the bad ECC[9] flips it back. Established for the manual's sentence, inferred for the two consequences; the hardware decoder itself is not published.
- Three bad bits can match a single-bit column. The manual does not publish the full decoder, so no classification is established beyond one or two bad bits.
- A parity-bit error alone gives a zero nine-bit syndrome with a parity mismatch. In correction mode nothing is expected to be reported, from the manual's "no logical effect" sentence (inferred). In noncorrection mode the mismatch starts the corrector re-read, which finds a zero syndrome. Whether SysCorErr* then fires is not stated. See the unknowns.

## Reset input SCCorEn

- The reset-mode input SysAD[14] is SCCorEn. A value of one sends every secondary data read through the corrector. A value of zero checks the data parity first and sends the read through the corrector only after a parity error. Established (printed p. 165, Table 8-1; pp. 177 and 179).
- With SCCorEn clear, two bad data bits leave the parity even. The parity check does not fire, so the corrector's reread does not run for that error. Inferred from the parity rule above.
- Whether the input is wired on any particular system board, and at what value, is not in the manual. See the unknowns.

## Correction and delivery

- In correction mode, a correctable secondary data error is repaired inline, and the processor asserts SysCorErr* for one SysClk cycle. Established (printed p. 177). In correction mode a secondary-to-primary refill takes two more PClk cycles (same page).
- An uncorrectable secondary data error posts a Cache Error. It records the data-error field (D) and the secondary index (SIdx) in the local CacheErr. Established (printed pp. 177 and 179).
- When the error is posted, the processor copies the local CacheErr to CP0 CacheErr, sets Status.ERL, records the next ungraduated instruction in ErrorEPC and enters the uncached Cache Error vector. The vector is chosen by Status.BEV. Established (printed p. 171, section 9.4; the CacheErr register pages 274 to 276 describe only the fields).
- Status.DE stops future posting and local CacheErr updates. Covered on the O2 cache page.
- While Status.ERL is set, a nested Cache Error delivery is ignored. The processor still detects errors and may post more of them. Established (printed p. 171).
- Index Load Tag and Index Store Tag, like Index Load Data and Index Store Data, suppress uncorrectable-error protection during the diagnostic operation itself. Established (printed p. 172). A test that wants detection must follow the operation with an ordinary cached access. Inferred from the suppression rule.
- A single bad bit is not a valid test for an exception without first classifying its syndrome. Inferred from the classification above.
- Cache Error exceptions are prioritised when several units post at once: instruction cache, data cache, secondary cache, then system interface. Established (printed p. 171). Local CacheErr registers are per unit; a second uncorrectable error while the first is waiting to be taken sets EW in the local register (printed p. 172).

## CP0 CacheErr for a secondary error

- Bits 31:30 are the unit select. For a secondary-cache error they are binary `10`. Established (printed pp. 274–276).
- Bits 27:26 are the D field, uncorrectable secondary data error, written `way1 || way0` in the manual, so one bit per way with way 1 in bit 27 and way 0 in bit 26. Established (printed p. 276, Figure 14-26). The manual does not say which stored value means a bad way; see the unknowns.
- Bits 25:24 are the TA field, uncorrectable tag address array error, also `way1 || way0`. Established (printed p. 276, Figure 14-26). The value encoding is not in the source.
- Bits 22:6 are the secondary block index, SIdx. Its source is PA[22:6] for a 64-byte secondary block or PA[22:7] for a 128-byte block. Established (printed pp. 274–276). The block size of the fitted secondary cache must be known before a test can assert an index value.

The constants for these fields are in [devices/r10000_secondary_cache_ecc/registers.toml](registers.toml).

## Check bits for the secondary tag array

- The secondary tag array stores 26 tag bits with seven ECC bits, ECC[6:0]. Established (printed p. 176 Table 9-4, p. 179).
- Each check bit is the parity of the 26 tag bits ANDed with a mask. Bit 25 is the leftmost column of the printed table. Each mask below is a number with mask bit n selecting tag bit n: write the seven hex digits as a 28-bit value, so the first digit holds bits 27:24, of which only 25:24 are used (its value is 0 to 3), and the last digit holds bits 3:0. The masks, read from Table 9-6 and checked against its printed row totals (11, 13, 11, 11, 13, 12, 14, each counting the check bit's own identity column) and column totals (three ones in every data column, one in every check column). Established (printed p. 179).

| ECC bit | 26-bit tag mask | Tag ones |
| ---: | --- | ---: |
| 6 | `0a8f888` | 10 |
| 5 | `114ff04` | 12 |
| 4 | `2620f42` | 10 |
| 3 | `29184f0` | 10 |
| 2 | `10a40ff` | 12 |
| 1 | `245222f` | 11 |
| 0 | `1ff1111` | 13 |

- Which tag bit sits in which mask column is not printed with the matrix beyond the column numbers. The IRIX kernel builds the 26-bit word as: bits 25:22 are TagHi[3:0] (physical address bits 39:36), bits 21:4 are TagLo[31:14] (physical address bits 35:18), bits 3:2 are the two VIndex bits (TagLo[8:7]) and bits 1:0 are SState (TagLo[11:10]). Established; it agrees with the field widths of the manual's tag register figure (18, 4, 2 and 2 bits, printed p. 281), but the manual does not state the column assignment.
- The ECC field of a secondary tag is TagLo bits 6:0, so a CACHE Index Load Tag (S) returns these bits and an Index Store Tag (S) writes them. Established (printed p. 281, Figure 14-30). Index Store Tag (S) writes every tag field, ECC included, as given, and puts TagHi[31] into the MRU bit (printed p. 196). Hit Writeback Invalidate (S) rewrites the whole tag and generates its ECC (printed p. 200, step 5). Established.
- The IRIX kernel's tag-ECC helper uses these same seven masks in the same order. Established, and an independent transcription check of the table above.
- An uncorrectable tag error posts a Cache Error with the TA field and SIdx set, and the processor asserts SysUncErr* for one SysClk cycle. A correctable tag error is corrected in line and signalled with SysCorErr* for one SysClk cycle. Established (printed p. 179).
- NEC UM4 reprints the same table (printed p. 196, Table 9-6) with identical rows, so the R12000 and R12000A documents give the same matrix. Established that the manual prints it; that the silicon uses it is inferred, because Appendix B and C list no change to it.

## Other facts about the data check bits

- All 128 data columns have an odd number of ones (three or five), so the exclusive-or of the nine check bits equals the exclusive-or of the 128 data bits. The parity bit ECC[9] can therefore be computed from the nine check bits instead of from the data. Inferred (arithmetic on the matrix). The IRIX helper does compute it that way, as the parity of the nine generated check bits. Established.
- In IRIX's use the doubleword at the lower address of an Index Load Data (S) read supplies data bits 127:64 and the next doubleword bits 63:0, so the matrix's left-hand bit 127 is the first doubleword's top bit. Established, big-endian guests. The manual does not say.
- IRIX's data read-back uses the swapped word order. It stores each Index Load Data (S) result as TagLo first, then TagHi, and feeds the 64-bit value `TagLo<<32 | TagHi` to the matrix (bits 127:96 and 95:64 for the first doubleword, 63:32 and 31:0 for the second). The manual's text puts the high word in TagHi. This agrees with the swapped order the [cache page](../r10000_cache/README.md) infers from a PROM that works on silicon. Established for IRIX; inferred for the part, and the matrix column of each TagHi and TagLo bit stays unknown until a capture (see the unknowns).
- IRIX names the failing bit of a single-bit error by comparing the nine-bit syndrome with the 128 data columns and eight of the nine check-bit columns (its table has no entry for the identity column of ECC[8], so that syndrome, `0x100`, finds no bit). Separately it classifies a syndrome of weight 1, 3 or 5 as a single-bit error and any other nonzero syndrome as a multi-bit error. Established; it matches the matrix, where every single-bit column has odd weight.
- Correctable secondary data errors are counted by performance counter 0, event 8 (on the R12000 family any of the four counters can select it: NEC UM4 Table 11-24, printed p. 248), which counts on the cycle after an in-line single-bit correction. Established (printed p. 179 for the counter; printed p. 265, Table 14-18 for event 8; the UM v1.1 errata table of counter events repeats it and says the table reflects silicon revision 3.0 and later). IRIX uses the same event to arm an interrupt on a single-bit error.

## Delivery and vectors

- A secondary-cache error is reported by the Cache Error exception, not by an interrupt line. With Status.BEV clear the vector is `0xa0000100` (or `0xffffffffa0000100` in 64-bit mode); with BEV set it is `0xbfc00300`. Established (printed p. 332, Table 17-1).
- The processor also drives two output pins: SysCorErr* for a corrected error and SysUncErr* for an uncorrectable tag error, each for one SysClk cycle. Where each board routes them is in [Board wiring](#board-wiring): O2 SysCorErr* reaches CRIME; every other board is unknown. Established for the pins (printed pp. 176 to 179).
- CacheErr bit 29 (EW) is set when a second uncorrectable error arrives before the first is taken, and only a reset sequence clears it (printed p. 172); a cold reset clears it (printed p. 336). Bit 28 (EE) is the primary-data tag-on-inconsistent-block flag and the system-interface data-on-exclusive-line flag, and reads zero for a secondary error. Unit select value `11` marks a system-interface error: D in 27:26, then SA, SC and SR (system address, command and response bus errors) in bits 25, 24 and 23, and the block index in 22:6. Established (printed pp. 274 to 277, Figures 14-24 to 14-27). A primary-cache error uses `00` (instruction) or `01` (data).
- Cache errors are imprecise. The processor records the next ungraduated instruction in ErrorEPC, not the faulting access. Established (printed p. 171).

## Reset state

- At a cold reset the processor initialises all internal state, clears pending cache errors, clears CacheErr.EW, sets Status.ERL and Status.BEV, sets the performance-counter Event field to zero and loads Config from the boot mode bits. The secondary arrays themselves have no defined contents. Established (printed pp. 336 to 337; the reset text lists the registers that are defined and says the rest are undefined).
- SCCorEn is sampled with the other mode bits from SysAD[14] and then reads back as Config bit 14 (the SK field). Established (printed pp. 164 to 166, Table 8-1, and the Config register figure; NEC UM4 Table 11-15, p. 230).
- The Cache Error vector is uncached, so the handler bypasses a suspect cache (printed p. 332), and both vectors in Table 17-1 are unmapped addresses, so it needs no TLB. Established.

## Bring-up

- After reset the secondary tag and data arrays hold undefined values with undefined check bits. Software must write every tag with valid ECC (Index Store Tag (S) sets TagLo[6:0]) and write data through Index Store Data (S) with its ECC register, or by ordinary refills, before correction mode can be trusted. Inferred from the reset text and the Index Store descriptions; the O2 and IP35 cache pages record what the PROMs do. See [the O2 cache page](../../platforms/ip32/cpu-cache.md).
- A diagnostic that wants to plant a bad check bit uses Index Store Data (S) with a chosen ECC value, then reads the line through ordinary cached access. Established (printed p. 172: the index operations suppress the check themselves).

## What IRIX does with a secondary-cache error (established)

- The handler first decodes the unit field. For a secondary error with neither way flagged in the D and TA fields it treats the error as unrecoverable.
- For each flagged way it reads the tag with Index Load Tag (S). A line whose state is Invalid is ignored. A tag-array error is unrecoverable. On Origin systems it then recomputes the line's syndromes by reading the data back and, when the line shows at most a single-bit error, calls the error transient and continues. A dirty-exclusive line that is not transient is unrecoverable. Any other line is invalidated with an index writeback-invalidate and execution continues.
- The kernel keeps a per-CPU trace of CacheErr and ErrorEPC values and treats a CPU that exceeds a recoverable-error count as unrecoverable.
- For single-bit errors the kernel can also arm a performance counter on event 8 (the correctable secondary-data event above) and take an interrupt on the first one; on an R12000 revision 3 it then reads the last syndrome from bits 31:23 of performance control 0 ([R12000A variant](../r12000a_variant/README.md)), otherwise it rescans the whole secondary cache for a nonzero syndrome.

## Revision differences

- R12000 and R12000L: NEC UM4 reprints chapter 9 including both matrices unchanged and Appendix B lists no change to secondary-cache error protection. Inferred equal to the R10000. One Appendix B item touches delivery: on the R12000, when a cache error is detected, all instruction graduation is inhibited from the following cycle (B.18, printed p. 353), so fewer instructions graduate between detection and the exception than on the R10000 (inferred).
- R12000A: adds a read-only 9-bit syndrome of the most recent secondary data error in performance control 0 bits 31:23. Established (NEC UM4 Appendix C, printed p. 358). See [the R12000A page](../r12000a_variant/README.md).
- R14000 and R16000: no manual for either is held (the Library was searched under both names and the NEC and MIPS manuals for the R10000 and R12000 family are the latest). IRIX reads the syndrome field on every implementation `0x0f` part, inferred from software for its presence; matrices and delivery are inferred unchanged. Unknown: a published R14000 or R16000 user's manual or a fault-injection capture would settle it.

## Errata and workarounds

- The ten silicon errata of the R10000 errata list for revisions 2.3 to 2.5 do not concern secondary-cache ECC. The closest are the two that concern how an Error completion response is associated with a speculative load, store or prefetch (errata 9 and 10). Established for what that list says. Errata for later revisions are not held, so whether any later erratum touches ECC is unknown.
- The Cache Error handler's choice to treat a clean line as disposable is IRIX policy, not a hardware workaround.

## Board wiring

What the held documents say about where the processor's error signals and the SCCorEn mode bit go on one board. Read for this section: the R10000 manual and NEC UM4 chapter 9 (signal behaviour, as above), and the CRIME 1.5 specification (revision 0.3, 2 June 1997) sections 2.3.15, 5.2 (Figure 5-2), Table 5-5, 8.5 (Table 8-1) and 9.2.15. The section numbers, printed page numbers, table rows and quoted wording below were re-read in the specification PDF on 2026-12-17 and match.

- O2: SysCorErr* is wired to CRIME's CPU_SysCorErr_n input, described as the processor reporting a corrected single-bit error on an internal data path (CRIME 1.5 section 2.3.15, printed p. 2-12; pin list and the processor-to-CRIME connection drawing, Figure 5-2, printed p. 5-4). Established for the specification. The signal asserts for corrected data and tag errors alike (NEC UM4 printed p. 196).
- CRIME turns each assertion into interrupt status bit 30, which feeds processor interrupt level 6 with the other interface errors: memory error (bit 21), CPU interface error (bit 20) and PCI error (bit 7) are all level 6 in the same table (Table 5-5, printed pp. 5-18 to 5-20, and the note above it). Established for the specification. Section 9.2.16 says level 7 for the same grouping, but its list puts the memory error in the level it calls 7 as well, and the specification's revision notes say the levels were renumbered from IP3 to IP7 down to IP2 to IP6. So the two statements describe one group under old and new numbering, and level 6 is the current one. Inferred: reconciling the numbering; no text states it.
- On CRIME 1.1 bit 30 is software interrupt 2, "not used in Crime 1.1" (Table 5-5 note; revision notes of the specification: bit 30 "previously occupied by software interrupt 2"). A model that keeps the earlier meaning of bit 30 is the CRIME 1.1 case (ID register value `0xa1`). Established for the specification. IRIX 6.5.7's CRIME header still names bit 30 software interrupt 2, and its kernel uses only software interrupts 0 and 1 and installs no handler for a corrected-error bit; it counts corrected errors with the performance counter (see below). Established (IRIX source). Which CRIME revisions ship in R10000 or R12000 O2 modules is unknown; a read of the ID register on such a machine would settle it.
- CRIME keeps no counter of these events and expects software to count them (section 9.2.15, printed p. 9-6). Established for the specification.
- SysUncErr* does not appear in the CRIME 1.5 pin list or block diagram. Inferred: the O2 reference design leaves the uncorrectable tag-error output unconnected to CRIME. A processor module could still use it, and none of the held documents says.
- SCCorEn: the CRIME 1.5 mode table (Table 8-1, printed p. 8-5) lists bit 14 with default 0 and the text "secondary cache access always through the corrector", followed by question marks. That text is the reverse of the manual's meaning of a zero (check parity first, correct only after a parity error), and the mode word itself comes from a serial ROM programmed per processor speed (printed pp. 8-2 to 8-5). Established that the specification lists default 0; the meaning is a conflict the specification marks as doubtful, and the word a shipped module carries is unknown.
- Octane, Origin and other boards: the held documents give no schematic or connector pin list for SysCorErr*, SysUncErr* or SysAD[14]. Unknown.

## Unknown, and what would settle it

- **Full syndrome decoder.** The manual gives the matrix and not the decoder, so classification is only established for one or two bad bits. Settled by a decoder published for the part, or a fault-injection capture on a real processor under a stated plan.
- **Parity-bit-only error, and ECC[9] with one other bad bit.** The manual does not say whether SysCorErr* fires when only ECC[9] is wrong in noncorrection mode, or whether ECC[9] plus one other bad bit is corrected (correction mode) or missed (noncorrection mode) as inferred above. Settled by a fault-injection capture through Index Store Data (S) with a chosen ECC value, read back through ordinary cached access with SysCorErr* and CacheErr observed.
- **Word order inside a doubleword.** Whether the matrix's bits 127:96 are TagHi or TagLo of the first Index Load Data (S). IRIX and the IP35 PROM both use TagLo; the manual's figure says TagHi. Settled by a capture on an R12000A: store a quadword with ECC computed for one word order through Index Store Data (S), read it back through a cached access, and compare the syndrome in performance control 0 bits 31:23 with the matrix column of the flipped bit.
- **SCCorEn and the error outputs on a given board.** Which SysAD[14] value each shipped module's reset word carries, where SysUncErr* goes on the O2, and where either error output goes on the Octane, Origin and other boards. The CRIME 1.5 specification, the R10000 manual and NEC UM4 were read for this (see Board wiring) and do not say. Settled by a Config read (bit 14 is SK, the SCCorEn mode bit) from each module, a module schematic, or the Octane and Origin interface specifications.
- **Secondary block size.** The block size of the fitted secondary cache sets which index width the SIdx field carries. Settled by Config bit 13 (SB, from SysAD[13]; 0 is a 16-word block, 1 is 32 words; printed p. 165) read on the system.
- **D and TA bit values.** The manual gives the way layout of the D and TA fields (`way1 || way0`) and not what value marks a failing way or tag condition. Settled by a capture of CacheErr after a known fault.
- **R12000 silicon.** The R12000 documents print the same matrices and list no change, but no capture shows what an R12000 part does. Settled by a fault-injection capture on an R12000 under a stated plan.
- **Later-revision errata.** Errata for R10000 revisions after 2.5 and for the R12000 to R16000 are not held. Settled by those errata lists.
- **Physical capture.** No CacheErr capture from a real part for a secondary error exists in this repository. The manual states the rules, and a capture would show what a part does under a known fault.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [CP0 CacheErr for a secondary error](#cp0-cacheerr-for-a-secondary-error); constants in [registers.md](registers.md) |
| reset values | [Reset state](#reset-state) |
| bring-up sequence | [Bring-up](#bring-up) |
| interrupts | [Delivery and vectors](#delivery-and-vectors) |
| DMA and descriptor formats | Not applicable: this page covers the cache arrays' check bits; the arrays have no bus master and no descriptors |
| byte order | [Other facts about the data check bits](#other-facts-about-the-data-check-bits) |
| error behaviour | [Correction and delivery](#correction-and-delivery) |
| timing and ordering | [Delivery and vectors](#delivery-and-vectors) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [What IRIX does with a secondary-cache error](#what-irix-does-with-a-secondary-cache-error-established) |
| pixel formats and arithmetic | Not applicable: error protection for cache arrays; no pixel data |
| algorithms | [Check bits for the secondary data array](#check-bits-for-the-secondary-data-array) and [Check bits for the secondary tag array](#check-bits-for-the-secondary-tag-array) |
| errata and driver workarounds | [Errata and workarounds](#errata-and-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 3 gaps fixed, 10 hardware-only, 5 model approximations listed below.

- ECC check bits are stored, never generated or checked, so no syndrome is computed. Partial: the full syndrome decoder; ECC[9] with one other bad bit.
- No Cache Error is posted and CacheErr reads zero, so ERL, the vector and the D and SIdx fields never change. Partial: the D and TA bit values.
- Invalidation stores zero tag check bits, where Hit Writeback Invalidate (S) generates them (printed p. 200).
- Cache arrays read zero after reset, where the manual leaves them undefined.
- The syndrome field in performance control 0 bits 31:23 on the R12000A, R14000 and R16000 reads zero. Partial: whether that field holds a value after a real error on the R14000 and R16000.
