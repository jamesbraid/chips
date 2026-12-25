# R12000A variant: mode fields and the secondary-error syndrome

This page covers what the NEC VR12000A user's manual says differs from the R12000: three boot-mode fields, the HSTL output mode, and a 9-bit syndrome register that the variant puts in CP0 register 25. The constants are in [devices/r12000a_variant/registers.toml](registers.toml), generated to [devices/r12000a_variant/registers.md](registers.md). Nothing here was read from silicon or from a running machine.

Also searched as: R12000, R12000L, R12000A, VR12000, VR12000A, VR12000L, uPD30710, R12K, R12KS, last secondary-cache error syndrome, performance control 0 syndrome, SysClkDiv code 12, divide by 7, HSTL output mode, DSD, delay speculative dirty, Diagnostic register global history, O2 R12000 module, O2+ CPU, Octane2 R12000, IRIX hinv R12000 R12010.

## Source and grades

- NEC, *VR10000 Series 64-/32-bit Microprocessor User's Manual*, fourth edition, March 2001, U10278EJ4V0UM00. Appendix C (printed pages 357 and 358) lists the R12000A differences. Printed page 247 gives the performance control register layout, with a footnote that bits 31:23 are syndrome bits on the R12000A. The page numbers are the printed numbers.

Established means the manual states the fact. Inferred means a reasoned reading that the manual does not state in those words. Unknown items are listed at the end with what would settle them.

The manual's R12000 material covers the R12000 and R12000L together, so a rule about the R12000 is recorded for both unless the text separates them.

## Boot mode fields

The mode word is read at reset. Only its low 25 bits are copied into CP0 Config (printed p. 180). The fields below are read from the mode word, not from a new register.

### SysClkDiv, bits 12:9

- The field is four bits wide, at bits 12:9. Established (Table C-1, printed p. 357).
- The R12000A table defines these codes:

| Code | Divisor, PClk to SysClk | Status |
|---:|---:|---|
| 0000 to 0010 | none | reserved |
| 0011 | 2 | legal |
| 0100 | 2.5 | legal |
| 0101 | 3 | legal |
| 0110 | 3.5 | legal |
| 0111 | 4 | legal |
| 1000 | 4.5 | legal |
| 1001 | 5 | legal |
| 1010 | 5.5 | legal |
| 1011 | 6 | legal |
| 1100 | 7 | legal, new in the R12000A |
| 1101 to 1111 | none | reserved |

  The codes 3 to 11 give the same divisors as the R12000's own table. Established (Table C-1 against Table B-1, printed p. 346). The R10000 formula for the field, PClk = SysClk x (SysClkDiv + 1) / 2, gives the same divisors for codes 3 to 11 (printed p. 172).
- Code 12 is the only code the R12000A adds. Established (Table C-1, which is the list of mode bits changed in the R12000A).
- The R12000 and R12000L list code 1100 as reserved. Established (Table B-1, printed p. 346, which carries a footnote that the code can be set in the R12000A). What the R12000 does with a reserved code is unknown; an emulator that refuses code 12 on a plain R12000 and accepts it on an R12000A is applying the table's wording, an approximation and not a measured behaviour.
- Code 12 gives 7 rather than the 6.5 that a linear step from code 11 would give. The table states 7, so the step is not linear. Established (Table C-1).

### SCClkDiv, bits 21:19

- The field is three bits wide, at bits 21:19. Established (Table C-2, printed p. 357).
- The codes are: 010 = 1.5, 011 = 2, 100 = 2.5, 101 = 3, 111 = 4. The codes 000, 001 and 110 are reserved. Established (Table C-2).
- Code 111 is labelled as added for testing silicon. Established (Table C-2).
- The manual says the selectable PClk to SCClk divisors are the same as the R12000's. Established (Table C-2 note). So no SCClkDiv code is added or removed by the variant.

### HSTL output mode, bits 30:29

- The field is two bits wide, at bits 30:29. Established (Table C-3, printed p. 358).
- Bit 30 gives the HSTL class of the system interface output pins and bit 29 that of the secondary cache interface pins, 0 for HSTL 1 and 1 for HSTL 2. Established (Table 8-1 footnote, printed p. 183). On the R12000 the same bits are ODrainSys (bit 30, push-pull or open drain) and reserved (bit 29). So each code picks an HSTL level for the system interface outputs and one for the secondary cache interface outputs. The codes are 00 = HSTL 1 for both, 01 = HSTL 1 for the system interface and HSTL 2 for the secondary cache, 10 = HSTL 2 for the system interface and HSTL 1 for the secondary cache, 11 = HSTL 2 for both. Established (Table C-3).

## Syndrome register in CP0 register 25

### Layout and access

- The syndrome is nine bits, at bits 31:23 of CP0 register 25, performance control 0. Established (section C.2, printed p. 358; the same text in the performance counter chapter, printed p. 254; footnote to Figure 11-23, printed p. 247).
- The R12000 and R12000L leave these bits unused, and their figure shows them as zero. Established (figure, printed p. 247).
- The bits are read only. A write to the control register does not change them. Established (section C.2).
- The register is not writable by any other means. Established (section C.2).
- Bit 31 of control 0 is not a counter overflow bit. The overflow interrupt is on counter bit 31, and the manual's text on IP[7] refers to the counter (printed p. 247). Inferred: the manual states the counter rule and the syndrome placement separately, not this contrast. Whether the syndrome bit can assert an interrupt is not stated in the manual. Unknown.

### What fills it

- The register captures the syndrome of data coming into the processor from the secondary cache. Established (section C.2).
- It captures on a single or multiple bit error. Established (section C.2).
- It is written for secondary-to-primary refills and for secondary-to-main-memory writebacks. Established (section C.2).
- It is not written for CacheOp reads from the secondary cache. Established (section C.2).
- After a qualifying error it holds that error's syndrome. Established (section C.2: "always contain the syndrome bits generated for the most recent error").
- Error-free traffic does not clear it. Inferred from the "most recent error" wording. The manual does not say it explicitly.
- The manual describes the variant's error indication as a new mechanism for received secondary cache data. Established (section C.3, printed p. 358). The manual gives no check matrix for it, so the syndrome-to-bit map is not in this page.

### Reset state

- At power-up the register is uninitialized. Established (section C.2). The manual gives no value for it, and zero is not a documented reset value. An emulator that reads zero until the first capture is making an assumption, an approximation; software cannot rely on it, and IRIX reads the field only after an error.
- The manual does not say what a reset does to the captured value. Unknown, settled by a capture of the register after each reset kind on a part.

## Part identity

- "R12000" in the NEC manual means the VR12000, VR12000A and VR12000L unless it separates them; "R10000" means the VR10000 and VR10000L. Established (NEC UM4 p. 7).
- The first-edition data sheet (U12703EJ1V0DS00, June 1998) lists one VR12000, the uPD30710RS-300: 599-pin ceramic LGA, 300 MHz maximum internal clock, 150 MHz external, 2.6 V, marked "under development". It does not cover the A or L parts. Established for June 1998 (data sheet pp. 1, 2).
- A differs from the plain R12000 by higher frequency, a 1.9 V core (2.6 V on the R12000), one more SysClkDiv code, the HSTL output modes in mode bits 30:29, the 9-bit syndrome, a plastic BGA package and a JTRST pin that resets the TAP controller. Only the SysClkDiv code and the syndrome are programmer-visible. Established (NEC UM4 pp. 354, 358, Appendix B.21 and C).
- The R12000 is a 0.25 micron redesign of the R10000, with one more instruction-fetch stage, a 2,048-entry branch history table, a 32-entry two-way branch target buffer, a 48-entry active list and a doubled way-prediction table. Reported by a trade-press article ("RISC Fights Back with the Mips R12000", 1998); each item is established by NEC Appendix B.
- Which die an SGI module carries, and whether SGI's "R12000A" letters follow NEC's A part, is unknown per module: SGI's own documents disagree (see [the identity page](../r10000_identity/README.md#what-the-a-parts-are)). The CP0 identity words carry no A flag, so software cannot tell.

## Register map

- The programmer-visible differences from the R10000 are: the Config and mode-word fields (SysClkDiv code range, SCClkDiv codes, DSD at bit 24), the Diagnostic register additions, four performance counters with a 32-event table, and, on the A part only, the syndrome field. Fields are in the sections below and in [registers.md](registers.md). The PRId and FIR words are on [the identity page](../r10000_identity/README.md#identity-word-cp0-prid).
- Config layout is the R10000's: K0 2:0, DN 4:3, CT 5, PE 6, PM 8:7, EC (SysClkDiv) 12:9, SB 13, SK (SCCorEn) 14, BE 15, SS 18:16, SC (SCClkDiv) 21:19, DSD 24, DC 28:26 and IC 31:29. IC and DC are hardwired to binary 011 (32 KB). Established (NEC UM4 pp. 180 to 182, 230).
- LLAddr is a read/write scratch register on the R10000 and, since Appendix B lists no change, on the R12000. Established for the R10000, inferred for the R12000 (NEC UM4 pp. 231, 345).
- Mode bits not copied to Config: SCClkTap 28:25, bit 29 (reserved, or the secondary-cache HSTL class on the A), bit 30 (ODrainSys, or the system-interface HSTL class on the A) and CTM 31. Established (NEC UM4 pp. 180 to 183).

### Diagnostic register additions

The Diagnostic register (CP0 register 22) is "designed for local use and subject to change without notice". The R12000 adds a global-history enable in bits 26:23 (bit 26 set means all eight history bits; otherwise bits 25:23 give a count and zero disables) and a branch-target-cache disable at bit 27, and widens the branch-prediction table index from virtual address bits 11:3 to 13:3. Established (NEC UM4 pp. 235 to 237, 348). The register page is [R10000 family Diagnostic register](../r10000_diagnostic/README.md).

## Reset values

- Config bits 24:0 load from the boot mode word at a power-on or cold reset; IC and DC read 3 and the reserved bits read zero. Established (NEC UM4 pp. 180, 230).
- The syndrome field is uninitialised at power-up (see the syndrome section). A soft reset keeps the general, CP0 and CP1 registers and both caches; a cold reset initialises all internal state and starts with the Reset exception; every logical register must be written before it is read after power-on. Established for the R10000 text; the R12000 appendix lists no change (NEC UM4 pp. 176 to 179).
- The reset text defaults SysClkDiv to divide-by-1 until the mode bits load. Divide-by-1 is a reserved code on the R12000, so the manual's text was not updated; it has no register effect. A manual inconsistency, established that the text says so (NEC UM4 p. 176).

## Bring-up

- The external agent supplies the boot mode bits on SysAD[63:0] during a power-on or cold reset while SysGnt* is asserted, and SysAD[24:0] is written into Config bits 24:0. Established (NEC UM4 p. 180, section 8.5). The cold-reset exception text says instead that Config takes bits "read from the serial input" (NEC UM4 p. 306; R10000 manual printed p. 336). That is the R4400's wording carried over: SGI's comparison of the two parts gives the R10000 mode bits "entered in parallel" and the R4400's "entered serially" (*Differences between R10000 and R4400*, p. 5, `r4000-vs-r10000-diff.ps` in the Library), and the reset sequences drive them on SysAD[63:0] (R10000 manual sections 8.2 and 8.3). Inferred: the processor has no serial mode input. The O2 reference design reads them from a 64-bit serial ROM on the CPU board (CRIME 1.5 pp. 8-2 to 8-5). Which words the O2, Octane2 and Origin boards drive is in [the O2 CPU module page](../../platforms/ip32/cpu-modules.md#the-four-modules-in-one-table) and the platform pages.
- DSD, in the manual's words: with it set, the processor does not set a secondary block's dirty bit until the store is the oldest in the active list, and a store that misses refills the block clean exclusive. Config bit 24 selects it from boot and is read only; Status bit 24 turns it on in kernel mode. Independently of DSD, the R12000 delays a cached noncoherent load until it is the oldest instruction, so that a speculative xkphys access cannot pull in data without coherency checks. Established (NEC UM4 pp. 182, 183, 221, 224, 347).
- Software must put a delay instruction between a performance-control write and the first counter write. Established (NEC UM4 p. 238).
- Linux sets the Diagnostic global-history enable at start-up on the R12000 and R14000 (`arch/mips/kernel/cpu-probe.c` lines 1225 to 1251, see [the Diagnostic page](../r10000_diagnostic/README.md#r14000-and-r16000)); OpenBSD sets Status.DSD on the O2 for implementation 0x0e (`sys/arch/sgi/sgi/ip32_machdep.c:151-156`). Established as driver behaviour; neither shows what the part does with the bit.

## Interrupts

The only interrupt connection is the performance counters: counter bit 31 overflow raises IP7 when the control's interrupt-enable bit is set, and IP7 is shared with Count and Compare. Established (NEC UM4 pp. 238, 247, 250). Bit 31 of control 0, where the syndrome field ends, is not a counter overflow bit (inferred: the manual states the counter rule and the syndrome placement separately); whether the syndrome can assert an interrupt is not stated ([syndrome section](#syndrome-register-in-cp0-register-25)). Cache errors and the secondary ECC behaviour are on the [secondary-cache ECC page](../r10000_secondary_cache_ecc/README.md). A counter's IP7 request is a level: it is cleared by writing 0 to the counter's bit 31, and a Compare write may leave IP7 set while a counter is overflowing. Established for the R10000 text (NEC UM4 p. 325); inferred for the R12000 (Appendix B lists no change to how the request clears).

## Byte order

Config BE (bit 15) selects big-endian operation from the boot mode, and the narrow-store lane rules in the R10000 manual apply unchanged: the difference summaries (NEC UM4 pp. 354, 355 and 358) name no change to store lanes. Established for the R10000 (NEC UM4 p. 181); inferred for the R12000 (absence from the differences list). The R14000 page has the lane table.

## Error behaviour

- When a cache error is detected, all instruction graduation is inhibited from the following cycle, and the exception follows soon after. Established (NEC UM4 Appendix B.18, printed p. 353). The R10000 text has no such rule.
- Error detection and correction are as the [secondary-cache ECC page](../r10000_secondary_cache_ecc/README.md) describes; the A part additionally latches the syndrome of the most recent secondary-data error ([below](#syndrome-register-in-cp0-register-25)).

## Floating-point arithmetic

With FCSR.FS set, an R12000 no longer takes the unimplemented-operation exception for a quiet NaN or denormal input. A denormal input is flushed to zero before the operation and sets Inexact (except where the other operand fixes the result); a quiet NaN input yields the standard quiet NaN rather than the input NaN; Abs, Neg and Compare flush denormals when FS is set, unlike the R10000; FP-to-integer conversion flushes a denormal input and sets Inexact; Mov and conditional move are unaffected; FS clear behaves as the R10000. The rule for a value the operation produces is unchanged from the R10000 whatever FS says: a denormal result takes Unimplemented Operation with FS clear and becomes zero with nothing flagged with FS set ([FPU page](../r10000_fpu/README.md#register-bits)); only inputs differ. Established (NEC UM4 pp. 349, 350). The R10000 case is on [the FPU page](../r10000_fpu/README.md).

## Timing and ordering

- Appendix B lists the structure changes: a branch table of 2,048 two-bit entries with an 8-bit history, a 32-entry two-way branch target cache, an indirect-branch fetch stall of at least five cycles (four on the R10000), a 48-entry active list, two 8-entry banks per issue queue, load and store address calculation in the integer queue, loads issued ahead of unresolved stores with soft-exception recovery, a relaxed primary-data set lock, a 16K-entry way-prediction table, and one more processor clock on every system-interface transaction. These change timing and throughput, not architectural results. Established (NEC UM4 pp. 349 to 354).
- Performance counters count two cycles later than on the R10000. Established (NEC UM4 p. 238).
- Count increments every other PClk cycle. The manual's text says so (NEC UM4 p. 218; R10000 manual section 14.8) and a figure caption on the same page says every cycle. The O2 PROM doubles the Count rate it measures against the CRIME timer to get the processor clock it reports (PROM 4.18, `0x81003314` and `0x81017e1c`), and the O2's R12000 modules print their sold clocks of 270, 300 and 400 MHz ([module table](../../platforms/ip32/cpu-modules.md#the-four-modules-in-one-table)), which a Count running at PClk would double. Inferred for the R12000 and R12000A.
- Cache operations: Index Writeback Invalidate (D) also clears the primary data tag, visible to a following Index Load Tag. Established (NEC UM4 p. 353, B.20). The same text says the state bits are set to zero (invalid). Unknown: whether the other primary data tag fields (state modifier, LRU, way and parity bits; NEC UM4 Figure 11-30, p. 269) change; would be settled by an Index Load Tag read-back on a part. No R12000 cache-op list is held; the R10000's is the starting point. Inferred.

## Clock arithmetic

PClk = SysClk x (SysClkDiv + 1) / 2 for codes 1 to 11 (code 12 gives a divide-by-7 instead of 6.5), and SCClk = SysClk x (SysClkDiv + 1) / (SCClkDiv + 1), that is, PClk divided by (SCClkDiv + 1) / 2 for those codes. The data sheet's example is 50 MHz SysClk, code 7, 200 MHz PClk. At 300 MHz the R12000 SysClk table gives 150, 120, 100, 85.7, 75, 66.0 (arithmetic 66.67), 60, 54.55 and 50 MHz for divisors 2 to 6 in half steps; the R12000A table at 400 MHz adds divisor 7 (57.14 MHz) and gives divisor 6 as 66.67 MHz. SCClk divisors are 1.5, 2, 2.5, 3 and 4 (the manual says the code for 4 was added for testing silicon); at 400 MHz the 1.5 setting is 266.7 MHz, above the 200 MHz secondary SSRAM limit of the 1998 data sheet (whether the A part exceeds that limit is unknown). Established (data sheet p. 33; NEC UM4 pp. 96, 173, 346, 357; the printed 66.00 MHz in Table B-1 is a rounding slip).

## Performance counters

- The R12000 has four counters and four controls (the R10000 has two), one table of 32 events shared by all four, a five-bit event field at bits 9:5 (the R10000's is four bits at 8:5), and opcode bits 2:0 select the register. Event numbers are not the R10000's: event 1 is "decoded instructions". Established (NEC UM4 pp. 238 to 240, 247 to 250). IRIX keeps the old numbering for counter 1 by adding 16 to the event field (established, IRIX source).
- Control extras: bit 14 invert-conditional and bit 13 conditional count on all four, a compare value in bits 12:10, bit 16 open trigger and bit 15 one-shot trigger on control 0, bit 15 L1/L2 select on control 3. A MTC0 to register 25 with opcode bit 3 set arms the data-cache miss-address register, and a following DMFC0 of counter 3 reads a 35-bit address. Established (NEC UM4 pp. 247, 250 to 254). The register page is [R14000 performance counters](../r14000_perf_counters/README.md).
- The R10000 event table reflects silicon revision 3.0 and later; earlier revisions are "documented as silicon errata". R12000 errata are not held. Established that the caveat exists (NEC UM4 p. 239).

## Revision differences

| Item | R12000, R12000L | R12000A |
|---|---|---|
| SysClkDiv codes | 3 to 11 legal (divisors 2 to 6); 1 to 2 and 12 to 15 reserved | adds code 12, divide by 7 |
| SCClkDiv codes | 2 to 5 (1.5 to 3) and 7 (4, "for testing silicon") | same |
| Mode bits 30:29 | reserved or ODrainSys | HSTL level of system and secondary-cache outputs |
| Control 0 bits 31:23 | unused, read zero | read-only syndrome |
| Core voltage, package | 2.6 V, ceramic LGA | 1.9 V, plastic BGA |

Established (NEC UM4 pp. 346, 357, 358). The R10000-to-R12000 differences in the other sections of this page are established the same way. Parts later than the R12000A are on [the R14000 page](../r14000/README.md) and [the identity page](../r10000_identity/README.md#what-the-a-parts-are).

## Further R12000 facts from the NEC manual and a 1997 article

NEC *VR10000 Series User's Manual* U10278EJ4V0UM00 (UM4), printed pages as cited; the press source is second-order but each item matches UM4 Appendix B.

- **Origin.** The R12000 is a 0.25 micron redesign of the R10000 made by NEC and Toshiba, with a 300 MHz target, one extra instruction-fetch stage, a 2,048-entry branch history table, a 32-entry two-way branch target buffer, a 48-entry active list and a doubled secondary way-prediction table; die 13.8 by 14.8 mm (Microprocessor Report, 6 October 1997, "MIPS R12000 to Hit 300 MHz", pp. 1-4; UM4 pp. 345-355). The 1998 NEC data sheet gives 300 MHz as the maximum internal clock and a multiplier "selectable from 2 to 10"; UM4 allows 2 to 6 on the R12000 and 7 on the A part (pp. 181, 346, 357), and SGI shipped 360 and 400 MHz parts, so the later manual governs. Established for what each source states.
- **SysClkDiv codes.** The R10000 allows codes 1 to 7 (divide by 1, 1.5, 2, 2.5, 3, 3.5, 4); the R12000 allows 3 to B (2 to 6 in half steps), code C (7) is legal on the R12000A only, and codes 1 and 2 are reserved on the R12000. The formula PClk = SysClk x (code + 1) / 2 holds for codes 1 to B; code C selects divide-by-7 (UM4 Table C-1) where the formula would give 6.5 (UM4 pp. 181, 346, 357). Established.
- **Pipeline structure (timing only, no architectural change).** 12 predecode slots, a secondary refill that pauses at two points, an 8-bit gshare history, an indirect-branch fetch stall of at least 5 cycles (4 on the R10000), two 8-entry banks per issue queue, address calculation in the integer queue, loads issued ahead of unresolved stores with soft-exception recovery, relaxed data-cache set locking, a 16K-entry way-prediction table, one more CPU clock on every system-interface transaction, graduation inhibited on a cache error (UM4 pp. 349-354, B.5 to B.19). Established. The primary data-cache block is 8 words.
- **Floating point.** The input rules (denormal and quiet-NaN inputs flushed or replaced with FS set) are in [Floating-point arithmetic](#floating-point-arithmetic). For values an operation produces, with FS set signalling NaNs are unchanged and produced denormals and NaNs behave as on the R10000 whatever FS says (UM4 p. 349), the result rule on the FPU page. Established. IRIX sets FS at program start: a new MIPS IV process starts with FS set unless the `fpcsr_fs_bit` kernel tunable (default 1) is 0, and a process that is not MIPS IV starts with it clear; the source applies this on IP32 along with the other R10000-family boards. Established (IRIX 6.5.7 source; the IP32 kernel binary was not re-read).
- **CACHE codes.** The R10000 list in the NEC instruction manual (p. 17) is the starting point: `0x00` Index Invalidate (I), `0x01` Index Writeback Invalidate (D), `0x03` Index Writeback Invalidate (S), `0x13` Hit Invalidate (S), `0x17` Hit Writeback Invalidate (S), Index Load and Store Data, Cache Barrier, and the I and D hit and tag operations. No R12000 list exists in the manuals held; the one stated change is in UM4 p. 353. Established for the R10000, inferred for the R12000.
- **Counters against the R10000.** The R10000 has two counters and two controls, event field bits 8:5 (four bits), events listed per counter, and MTC0 and MFC0 select the register with opcode bits 1:0. The R12000 has four counters and controls, event field bits 9:5, one table of 32 events shared by all four, and opcode bits 2:0. The event numbers differ: R12000 event 1 is "decoded instructions" where the R10000's counter 0 counts issued and counter 1 graduated instructions. Events 28 and 29 reverse the sense of control bit 14 (UM4 pp. 238-240, 247-253). Established.
- **Data-cache miss address.** The 35-bit address read after the miss-address MTC0 has bit 0 zero, bits 31:1 are physical bits 35:5 and bits 51:48 are physical bits 39:36 (UM4 pp. 253-254). Established.

## Software expectations

- IRIX on IP27 and IP35 reads the syndrome from control 0 bits 31:23 when the PRId is `0x0e3x` (R12000 major revision 3, any minor) or the implementation is `0x0f`; older revisions take the CacheErr path or rescan the secondary cache. The IP30 kernel and the IP32 objects contain no such read. Established (the identity page records the binary reading; the IRIX source has the same revision test, `0xe30`).
- IRIX describes one counter set for the R12000 and R14000. Established.
- The O2 PROM 4.18 names implementation `0x0e` `MIPS-R12000` and `0x09` `MIPS-R10000` (name table jump at `0x81003694`, entries `0x810036d0` and `0x810036c0`) and sends both to one cache initialiser, `0x810062b0` ([the firmware start page](../../software/firmware/ip32/prom-firmware-start.md#cpu-family-and-caches-established-r10000-read-in-full)). The first stage sets K0 to 3 on every CPU (`0xbfc0063c`, [the PROM Config writes](../../software/firmware/ip32/prom-r5000.md#where-the-prom-writes-config)). Established.
- The PROM does not follow SB (Config bit 13) consistently in its secondary-cache loops. The first-stage Index Store Tag loop at `0xbfc009c0` steps 128 bytes with SB set and 64 with it clear. The later tag loop at `0xbfc01c80` tests bit 13 of the cache size instead of Config, so it always steps 64. The firmware initialiser stores 64 as the line size with SB clear and, with SB set, the cache size (`0x81006354` to `0x81006380`), which its flush loop at `0x810065dc` then uses as the stride. Established (PROM 4.18 disassembly); not run with SB set.

## Module and board inputs

The processor's mode word is supplied by each module, not by the die. Per-module mode words, the PRId and FIR each O2 and Octane2 module prints, SysClk and SCClk choices and SGI part numbers are in [the O2 CPU module page](../../platforms/ip32/cpu-modules.md#the-four-modules-in-one-table) and [the identity page](../r10000_identity/README.md#r12000-and-r12000a-modules-in-the-o2). No module's Config word has been printed. Interrupt wiring to IP2 to IP6 belongs to the board's interrupt controller: see [the Octane2 pin map](../../platforms/ip30/dual-processor.md#g5-interrupt-fan-out), [CRIME on the O2](../crime/README.md#interrupt-registers-0x10-to-0x28) and [the Bedrock processor interface](../bedrock_pi/README.md#interrupt-banks-and-masks). IP7 is internal to the processor.

## Errata and workarounds

No R12000 or R12000A errata list is held (searched in the Library by title and part number); the R10000 errata for revisions 2.3 to 2.5 describe the R10000 only. Driver workarounds are the Linux Diagnostic global-history enable and OpenBSD's Status.DSD, above. The manual's own caution that the R10000 counter table needs silicon 3.0 is in [Performance counters](#performance-counters).

## Unknown, and what would settle it

- **Syndrome decoder and check matrix for the R12000A secondary data array.** The manual names the syndrome but not the matrix that produces it. Settled by a matrix published for the part, or a fault-injection capture on a real R12000A under a stated plan.
- **Which error sources fill the register beyond refills and writebacks.** The manual names those two paths. Whether other secondary data events fill it is not stated. Settled by the same fault-injection capture.
- **Interrupt effect of syndrome bit 31.** The manual does not say whether bit 31 of control 0 can assert or acknowledge an interrupt. Settled by the manual's signal description or a test on the part.
- **Value after reset, and reset behaviour.** The manual gives only the power-up state. Settled by a capture of the register after each reset kind on a part.
- **R12000 behaviour on SysClkDiv code 12.** The manual lists the code as reserved. What the part does when it is set is not stated. Settled by a boot-mode test on an R12000 part.
- **R14000 and R16000.** This manual does not cover them, and no manual for either is held. The IP27 and IP35 kernels read the field on every implementation `0x0f` part, so software expects it there (established, from the identity page). Whether the silicon has it is unknown; an emulator that gives the field to both parts follows that software expectation, an approximation. Settled by their own manuals or a capture.
- **Physical measurements.** No capture from a real R12000A part exists in this repository for any field here. The manual states the rules, and a capture would show what a part does.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up](#bring-up) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | Not applicable: a processor core; its only bus traffic is the system-interface requests the caches generate, not DMA or descriptors |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | [Floating-point arithmetic](#floating-point-arithmetic) |
| algorithms | [Clock arithmetic](#clock-arithmetic) |
| errata and driver workarounds | [Errata and workarounds](#errata-and-workarounds) |
| board wiring | [Module and board inputs](#module-and-board-inputs) |

Checklist: complete

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 3 gaps fixed, 7 hardware-only, 9 model approximations listed below.

- Code 12 is accepted only on the vr12000a profile; a plain R12000 refuses it, which the manual's table calls reserved.
- Syndrome reads zero until a capture; the model posts no cache error, so it captures nothing outside the qtests.
- The syndrome field is also on the R14000 and R16000, which the page leaves unknown.
- Only event 0 (Cycles) counts; other events hold the value written.
- Counters update with no two-cycle delay, but the page says the R12000 counts two cycles later.
- With FS set the model takes no trap on a denormal input but does not flush it to zero first, unlike the rule in the floating-point section.
- Soft reset clears WatchLo on the R12000, but the page's soft-reset rule keeps CP0 registers (inferred for the R12000).
- Index Writeback Invalidate (D) invalidates the line and clears the tag address but keeps other tag fields, such as LRU; the manual does not say whether they change.
- The O2 model sets Config[24] (DSD) by choice, while [the O2 CPU module page](../../platforms/ip32/cpu-modules.md#dsd-delay-speculative-dirty) rates the module's bit unknown.
