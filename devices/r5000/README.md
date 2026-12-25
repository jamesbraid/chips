# R5000: NEC VR5000 processor contract

This page covers the MIPS R5000 processor line as the NEC VR5000 and VR5000A user's manual and the MIPS overview describe it: the identity words, the reset entries, the Config, Status, PageMask, LLAddr and FCR31 fields, the caches and their CACHE operations, and what is unknown. The constants are in [devices/r5000_identity/registers.toml](../r5000_identity/registers.toml) and [devices/r5000_cp0/registers.toml](../r5000_cp0/registers.toml), generated to [devices/r5000_identity/registers.md](../r5000_identity/registers.md) and [devices/r5000_cp0/registers.md](../r5000_cp0/registers.md).

Also searched as: R5000, VR5000, VR5000A, uPD30500, uPD30500A, IDT79R5000, NEC VR5000, PRId implementation `0x23`, PRId `0x00002321`, FCR0 `0x00002310`, O2 R5000 180 MHz, SS and SC Config bits, boot-mode stream, ModeIn, VccOk.

This is the processor's interface, not an SGI board's. Nothing here was read from silicon or from a running machine. The observed identity words come from one public `hinv` capture of an O2 and are graded inferred.

## Sources and grades

- NEC, *VR5000/VR5000A 64-/32-bit Microprocessor User's Manual*, U11761EJ6V0UM00, sixth edition, April 2001. It covers the µPD30500 and µPD30500A. Page numbers below are from that edition. Its facts are established for those parts. Whether a given SGI assembly carries one of them is not established. A legible part marking or a primary fitment record would settle that.
- MIPS Technologies, *MIPS R5000 Microprocessor Technical Backgrounder*, an undated 13-page overview. Its pages 1 to 9 agree with the manual on the core, cache, TLB, ISA and clock interface facts on this page.
- *MIPS IV Instruction Set*, revision 3.2, SGI 007-2597-001, September 1995. Only its identity was checked. Per-instruction rounding and exception cases are not taken from it.
- NEC, *VR5000, VR10000 64-bit Microprocessor Instruction User's Manual*, U12754EJ1V0UMJ1, first edition, August 2000. Used only for the MIPS IV instruction list and each instruction's listed exceptions.
- One public `hinv` capture of an O2 (R5000 180 MHz): `CPU: MIPS R5000 Processor Chip Revision: 2.1` and `FPU: ... Revision: 1.0`. It prints revision numbers only, so the full PRId and FCR0 words are composed with the manual's implementation byte and graded inferred. Usenet owner reports cited without message identifiers could not be found and are not relied on.

The QED RM5271 on the O2's 300 MHz module is on [its own page](../rm5271/README.md). Nothing here carries to it unless that page says so: the QED data sheet gives no CP0 layouts and points to a family manual that is not held.

Facts in this page are the manual's or the overview's unless marked otherwise. An inferred grade means a reported value, not a manual statement.

## Identity

- PRId is CP0 register 15. Its implementation byte, bits 15:8, is `0x23` in the manual. Established. The revision byte is bits 7:0, a major nibble and a minor nibble. Established. The manual reserves bits 31:16. Established.
- The O2 `hinv` capture gives chip revision 2.1 and FPU revision 1.0, which with the implementation byte `0x23` compose to PRId `0x00002321` and FCR0 `0x00002310`. Inferred. FCR0 is the read-only floating-point identity register. The capture does not give its field layout, so none is taken from it. This is one capture, not a promise for every part.
- The manual's revision numbers do not identify die changes. Unknown: the silicon errata publication the manual's history refers to has not been located, so the observed revision's errata status is open.

## Address space, ISA and clocks

- The ISA is MIPS IV, with MIPS I to III compatibility (manual section 6.2.2, printed page 104) and 64-bit integer registers. Established (manual).
- The physical address space is 36 bits. Extended user addressing covers 40 bits. With extended addressing off, the 32-bit segment and privilege view applies. Privileged and unmapped segment encodings follow the manual's chapter 6, not a blanket mask. Established (manual).
- The manual's feature list gives a 200 MHz core for the µPD30500-200 (250 MHz for the 30500A-250) and an external bus up to 100 MHz (printed page 2). Established (manual). That is the processor's interface limit, not an O2 bus clock.
- The overview says multiprocessor hooks exist (eight external signals), but the first production version lacks that support (page 7, "Scaleable for Multiple Processors"). Established for the overview only; the NEC manual does not mention it.
- The manual's EC field gives processor-to-system divisors of codes 0 to 6 as 2 to 8. The overview describes multipliers of 2, 3 and 4. The manual's Table 6-12 (printed p. 130) lists all seven codes explicitly, so the divisors 2 to 8 are established for the NEC part; the overview is an older, shorter description that stops at 4 and contradicts nothing. What the board's strap puts in the stream for a given clock ratio is a separate matter and is not in either source.

## Joint TLB

- The TLB has 48 entries, each mapping an even and an odd page. Established (overview and manual).
- Page sizes run from 4 KiB to 16 MiB in factors of four. The PageMask field is bits 24:13, and its legal values are in the table below. Established (manual page 126, Table 6-9). The manual leaves other field patterns undefined.

| Page size | PageMask field value |
|---|---|
| 4 KiB | `0x00000000` |
| 16 KiB | `0x00006000` |
| 64 KiB | `0x0001e000` |
| 256 KiB | `0x0007e000` |
| 1 MiB | `0x001fe000` |
| 4 MiB | `0x007fe000` |
| 16 MiB | `0x01ffe000` |

- Cold reset sets Wired to zero and Random to 47, the top of the 48-entry range. Established (manual pages 161–163).

The other TLB-related registers (manual printed pp. 119-125 and 140-141), established. Reserved bits read zero and must be written zero.

| Register | 32-bit mode | 64-bit mode |
|---|---|---|
| Index (0) | P bit 31 (set when the last TLBP failed), bits 30:6 zero, Index 5:0 | same |
| Random (1) | read-only, bits 31:6 zero, Random 5:0, from Wired up to 47 | same |
| EntryLo0 (2), EntryLo1 (3) | bits 31:30 zero, PFN 29:6, C 5:3, D 2, V 1, G 0 | bits 63:30 zero, then the same fields |
| Context (4) | PTEBase 31:23, BadVPN2 22:4, bits 3:0 zero | PTEBase 63:23, BadVPN2 22:4, bits 3:0 zero |
| BadVAddr (8) | read-only, 32-bit address | read-only, 64-bit address |
| XContext (20) | not used | PTEBase 63:33, R 32:31 (virtual address bits 63:62), BadVPN2 30:4 (virtual address bits 39:13), bits 3:0 zero |
| EntryHi (10) | VPN2 31:13, bits 12:8 zero, ASID 7:0 | R 63:62, fill 61:40, VPN2 39:13, bits 12:8 zero, ASID 7:0 |

- Random also reloads to 47 when Wired is written (manual p. 125).
- Context BadVPN2 holds bits 31:13 of the failing address, loaded by hardware on a TLB refill, invalid or modified exception. PTEBase is software's.
- BadVAddr is loaded by TLB refill, TLB invalid, TLB modified and address error exceptions, not by a bus error.
- EntryLo C field (Table 6-6, printed p. 123): 0 cacheable non-coherent write-through, no write allocate; 1 the same with write allocate; 2 uncached; 3 cacheable non-coherent; 4 to 7 reserved.
- The manual has no Watch register pair: its CP0 register figure (Figure 6-7, printed p. 118) lacks registers 18 and 19 and the text never mentions Watch. Inferred from that absence, so whether the part implements them is unknown. The O2 PROM writes zero to both and never reads them on an R5000 (see [the PROM page](../../software/firmware/ip32/prom-r5000.md#watch-registers-on-the-r5000-route)).

## Reset entries

- **Cold reset** starts at `0xffffffffbfc00000`, an unmapped, uncached address. It sets ERL and BEV and clears SR. Wired and Random are set as above. Other values are undefined, except the Config fields the manual loads from the boot mode stream. Established (manual pages 161–163).
- **Soft reset** uses the same vector. It saves the restart address in ErrorEPC and sets ERL, BEV and SR. Other register contents are kept. The cache and bus state machines reset, and cache and memory contents become undefined. Established (manual pages 162–163).
- **NMI** uses the same vector and the same ErrorEPC and Status changes as soft reset. It keeps register contents, and cache and memory state too. Established (manual pages 162–163). The shared vector does not make an NMI a cold reset.
- A soft reset or NMI changes Status by ORing in ERL, BEV and SR, which is `0x00500004`. No other Status bit changes. Bit 19 is reserved in the manual, which gives it no NMI meaning. Established.
- A warm entry keeps Config, the general registers, HI and LO, the floating-point registers and FCR31, EPC and Cause, LLAddr, and the TLB. Established as the manual's register retention rule.
- The reset values of Config K0 (bits 2:0) and SE (bit 12) are undefined in the manual. So are Status bits that no reset entry sets. Established as undefined. Software must write them before relying on them. The PageMask value after reset is not stated either. An emulator has to pick values for all of these, and a pick is inferred, not a hardware reset value. The manual's own reset pseudo-code (Figure 7-13, printed p. 155) lists a Config word whose fields do not fit 32 bits and do not match the Config figure, so it is not used here.

## Config

The manual's Config fields, with bits and meaning. Each field is in [devices/r5000_cp0/registers.md](../r5000_cp0/registers.md).

| Bits | Field | Meaning in the manual |
|---|---|---|
| 30:28 | EC | Processor-to-system divisor. Codes 0 to 6 give 2 to 8. Code 7 is reserved. |
| 27:24 | EP | Writeback data timing pattern, codes 0 to 8. Not a CPU frequency field. |
| 23:22 | SB | Secondary block size. Code 1 is eight words, 32 bytes. Other codes are reserved for this part. |
| 21:20 | SS | Secondary cache size. Codes 0, 1 and 2 are 512 KiB, 1 MiB and 2 MiB. Code 3 is unresolved, see below. |
| 19:18 | EW | System bus width. Code 0 is the 64-bit SysAD bus. |
| 17 | SC | Zero means a secondary cache is present, one means absent. |
| 16 | | Format bit, one. |
| 15 | BE | Memory endianness, selected at reset. |
| 14 | EM | Parity mode. The manual requires one for this part. |
| 13 | EB | Sub-block ordering. The manual requires one for this part. |
| 12 | SE | Software secondary cache enable. Reset value undefined. |
| 11:9 | IC | Primary instruction cache size. Code 3 is 32 KiB. |
| 8:6 | DC | Primary data cache size. Code 3 is 32 KiB. |
| 5 | IB | One for a 32-byte primary instruction line. |
| 4 | DB | One for a 32-byte primary data line. |
| 2:0 | K0 | kseg0 cache algorithm. Software controlled. Reset value undefined. |

- The mode word maps its secondary-presence bit to SC and its two size bits to SS. Established (manual pages 296–297).
- Bits 31 and 3 read as zero in the manual's diagram. The prose calls bits 3:0 software controlled, yet the same paragraph lists bits 11:3 as hardware-set and read-only, and the diagram gives only K0 bits 2:0. So the manual states both for bit 3. Unknown: whether bit 3 is software writable; a write-then-read of Config bit 3 on a part would settle it.
- There is no Config1 register on this part: the manual's CP0 register figure (Figure 6-7, printed p. 118) has Config only, at register 16, with no select field. Config1 is a later architecture register. Inferred from the figure.
- SS code 3 reads "None" in the manual's Config table (Table 6-12, printed p. 130: 00 512 KB, 01 1 MB, 10 2 MB, 11 None), and the mode word leaves that code reserved. So code 3 means no secondary cache as the Config table has it (established for the table); what the part does when the stream asks for it is unknown and settled by a processor whose stream sets SS to 3. Codes 0 to 2 are not affected. The IRIX size formula under [Software expectations](#software-expectations) would read code 3 with SC clear as 4 MiB, a size the manual never gives.

## Status

- Implemented fields, with their bits: XX 31, CU2:0 30:28, FR 26, RE 25, BEV 22, SR 20, CE 17, DE 16, IM7:0 15:8, KX 7, SX 6, UX 5, KSU 4:3, ERL 2, EXL 1, IE 0. Their union is `0xf653ffff`. Bits 27, 24:23, 21 and 19:18 are reserved. Established (manual pages 143–146, Tables 7-3 and 7-4).
- **XX** is the user-mode MIPS IV enable (Table 6-1, printed page 103; section 6.2.3, page 104; Table 7-3, page 144). Page 104 adds that in kernel mode all instructions are always valid, so XX does not disable MIPS IV there. Established.
- The MIPS IV additions are the ones in the manual's Table 3-3 (printed pp. 65-66): BC1F, BC1T, BC1FL and BC1TL and C.cond.fmt with a condition code, LWXC1, LDXC1, SWXC1 and SDXC1, MADD, MSUB, NMADD and NMSUB, MOVF, MOVT, MOVN and MOVZ with their .fmt forms, RECIP and RSQRT, and PREF and PREFX (no-ops on this part, footnote a). Established.
- With XX clear in user mode, a MIPS IV floating-point instruction raises the Unimplemented Operation exception: Cause E set in FCR31, the FPE exception code, and the kernel emulates the instruction (manual section 9.4.6, printed p. 212, and section 7.3.17). Established. The IDT errata (items 2 and 6) say the same for LWXC1, LDXC1, SWXC1 and SDXC1.
- Order against translation: on the first IDT silicon those four indexed accesses could raise TLB and address errors before the refusal, and the errata fix that in revision 2. So the refusal comes first on revision 2 and later of the IDT part (established for that part). The NEC manual does not say, so it is unknown for the NEC part.
- The manual does not say what XX clear does to the integer MIPS IV instructions (MOVN, MOVZ, MOVF, MOVT). The NEC instruction manual lists Reserved Instruction among their exceptions (MOVN, printed p. 135), which is the plain reading of a refusal (inferred). A user-mode MOVN with XX clear, run on a part, would settle it.
- IM1 and IM0 are the software interrupts. IM7 to IM2 are the six external inputs. Established.

## WAIT

WAIT enters standby mode (COP0 instruction, function `0x20`; manual printed p. 84, chapter 18 pp. 303-304). Established. It takes a Coprocessor Unusable exception when CP0 is not usable. If the SysAD bus is idle when WAIT finishes its last pipeline stage, the pipeline clock stops; otherwise WAIT is a no-op. Any of `Int*[5:0]`, `NMI*`, `Reset*`, `ExtRqst*`, `ColdReset*` or the internal timer interrupt ends standby, and the manual attaches no condition on Status IE or IM to that wake-up, so a masked interrupt still wakes the processor. Established as the manual's text; the masked case is the plain reading (inferred). Standby is not a state software can read.

## Cause, EPC, Count and Compare layouts

Established (manual printed pp. 142-149).

- **Cause (13):** BD bit 31 (exception in a branch delay slot), CE bits 29:28 (coprocessor number on a Coprocessor Unusable exception), IP7:IP0 bits 15:8, ExcCode bits 6:2, every other bit zero. Only IP1:IP0 are writable, as the software interrupt requests. ExcCode: 0 Int, 1 Mod, 2 TLBL, 3 TLBS, 4 AdEL, 5 AdES, 6 IBE, 7 DBE, 8 Sys, 9 Bp, 10 RI, 11 CpU, 12 Ov, 13 Tr, 15 FPE; 14 and 16 to 31 are reserved.
- **EPC (14):** read/write, holds the restart address, or the preceding branch or jump when BD is set. The processor does not write EPC while Status EXL is set. 32 or 64 bits wide with the addressing mode.
- **Count (9)** and **Compare (11):** 32-bit. Compare is write-only in normal use (readable for diagnostics), and a write clears the timer interrupt (see Count and Compare below).

## ErrorEPC

ErrorEPC is the restart address. For an interrupted instruction in a delay slot it is the preceding branch or jump, not the delay-slot instruction. The register has no separate delay flag. Established (manual page 154).

## Count and Compare

- Count and Compare are 32-bit. Count advances independently of instruction retirement. The reset selection permits either the full or the half maximum issue rate. Half is the stated default. Established (manual reset selection).
- When Count equals Compare, Cause IP7 is set. Writing Compare clears the timer interrupt. Established.
- The reset selection does not say which rate an O2 uses. Unknown for the O2.

## LLAddr

LLAddr is a 32-bit read/write diagnostic register. It holds physical address bits 35:4 of the most recent LL read, so the field is that address shifted right four bits. Established (manual page 132, Figure 6-17). It is not a cache-line or reservation granule selection. The manual's own restriction list says a load-linked that hits the data TLB leaves the virtual address there instead (Appendix F, printed p. 321, established), so the physical reading holds only for loads that miss the data TLB. See [Revision differences and errata](#revision-differences-and-errata).

## FCR31 and the FPU

- FCR31 fields: CC7 to CC1 at 31:25, FS 24, CC0 23, reserved 22:18, Cause 17:12, Enables 11:7, Flags 6:2, RM 1:0. Established (manual pages 188–189, Figures 8-4 and 8-5). The implemented fields together are `0xff83ffff`; bits 22:18 are reserved.
- The FPU has single and double IEEE operations, FR-dependent register views, rounding control, condition codes, flags, enables and causes. Established (manual chapters 8 and 9).
- FS: with FS set and the underflow and invalid-operation enables clear, a denormalised result is flushed instead of raising Unimplemented Operation; the flushed value is zero or the minimum normalised value, chosen by rounding mode (manual Table 8-4). A MADD, MSUB, NMADD or NMSUB whose intermediate multiply result is denormalised raises Unimplemented Operation whatever FS says. The flushed values and the multiply-add rule are established (manual Table 8-4 and the FS subsection, printed p. 190). That the underflow and invalid-operation enables are the ones that govern the flush is inferred from Table 8-3, see [the Unknown list](#unknown-and-what-would-settle-it).
- An Unimplemented Operation sets Cause bit E in FCR31 and uses the common vector with the FPE exception code; the manual tells the kernel to emulate the instruction. Established (manual sections 7.3.17 and 9.4.6).
- Conditions the manual lists for Unimplemented Operation, established as its list (manual section 9.4.6, printed pp. 211-212; the trap cannot be disabled and the operands are left unchanged):
  - a denormalised or quiet NaN operand of a computational or convert instruction (compares and moves do not trap);
  - a denormalised result, or underflow, when the underflow or inexact enable is set or FS is clear;
  - a reserved opcode, an unimplemented format, or an operation invalid for its format such as CVT.S.S;
  - MADD, MSUB, NMADD or NMSUB whose multiply part overflows, underflows or is denormalised;
  - CEIL.L, CVT.L, FLOOR.L, ROUND.L or TRUNC.L with an output above 2^53-1 or below -2^53;
  - CEIL.W, CVT.W, FLOOR.W, ROUND.W or TRUNC.W with an output above 2^31-1 or below -2^31;
  - CVT.D or CVT.S from a 64-bit integer above 2^52-1 or below -2^52;
  - a MIPS IV floating-point instruction with XX clear in user mode.
  The manual calls use of the exception for these conditions optional. The FS text in chapter 8 (Table 8-3 and the FS subsection, printed pp. 189-190) names the underflow and "illegal" (invalid-operation) enables, while section 9.4.5 (printed p. 211) names underflow and inexact. Both passages were re-read: 9.4.5 is the architecture's generic underflow text (it speaks of what the MIPS architecture requires), and Table 8-3 is the one written for the VR5000, so Table 8-3 is the likelier rule (inferred), but neither passage resolves the other. Unknown which holds, settled by a flushed-denormal test with each enable set. Unknown too: rounding of results that do not trap, which needs the instruction pages of the FPU chapters read one by one.

## Caches

- Primary instruction and data caches: 32 KiB each, two-way, 32-byte lines, 512 sets each. Established (manual and overview).
- Both primary caches are indexed with a virtual address and checked with a physical tag. A primary tag holds physical address bits 35:12 as `PTag` (24 bits), with even parity over the tag and a two-bit `PState`. Each 64-bit data doubleword carries 8 even-parity bits (`DataP`). The data cache can run write-back or write-through. Established (VR5000/VR5000A manual U11761EJ6V0UM, printed pp. 228 and 229, Figures 12-3 and 12-4). This differs from the R10000 in line size (the R10000's instruction lines are 64 bytes, [R10000 cache page](../../platforms/ip32/cpu-cache.md#primary-caches)), so R10000 line, index and secondary rules do not carry over to an R5000 module.
- The optional external secondary cache is direct-mapped, has an 8-word (32-byte) line and is 512 KiB, 1 MiB or 2 MiB. It is described as indexed with a virtual address and checked with a physical tag. Its tag word holds `VIdx` (the virtual index of the associated primary line, virtual address bits 14:12), a 3-bit `SState` and `STag` (physical address bits 35:17); each doubleword carries 8 even-parity bits. Established (printed p. 230, Figure 12-5). The "virtually indexed" wording is one side of the physical-versus-virtual index question in the Unknown bullet below; the tag layout does not settle it.
- Primary Index operations take the set from virtual address bits 13:5 and the way from bit 14. Established (manual pages 72–74).
- The secondary cache is direct-mapped, with 32-byte lines and the sizes in the Config table above. Established (manual).
- The NEC manual describes only a write-through secondary cache: chapter 13 calls it "a unified, write-through secondary cache" (printed p. 231), and a secondary write is a block write to both the cache and the external agent (section 16.1.2, printed p. 285). Established for the VR5000. The MIPS overview ("Secondary Cache Support", page 7) says the secondary interface supports both write-through and write-back transfer protocols. That describes the MIPS part, so a write-back secondary is not established for the VR5000.
- The CACHE table includes primary index invalidate and writeback-invalidate, index load and store of the tag, create-dirty-exclusive, hit invalidate and writeback, instruction fill, secondary flash invalidate, secondary tag operations, and a 128-line page invalidate. Established (manual CACHE table, printed pp. 72-74).
- The 128-line page invalidate covers 4 KiB, 128 lines of 32 bytes, and needs alignment. Established.
- Secondary Index Store Tag takes its tag from the effective address. The primary tag operations do not. Established (manual CACHE table).
- Unsupported combinations, uncached operands and absent-secondary operations are undefined in the manual. Unknown in every case.
- Unknown: whether the secondary index uses physical or virtual address bits. The CACHE instruction text (printed pp. 72-73) builds a secondary block index from physical address bits, and CacheErr SIDX is a physical address. Section 12.3 (printed p. 230) calls the cache indexed with a virtual address. Each secondary tag stores `VIdx`, bits 14:12 of the virtual address of the associated primary line, which favours a physical secondary index (inferred, not stated). The pin table says only that `ScLine[15:0]` carries the line index (Table 2-3, printed p. 47). The public Linux cache driver treats it as physically indexed (the comment in `r5k_dma_cache_inv_sc`, `arch/mips/mm/sc-r5k.c`, Linux commit `db2ddb871435`), established as the driver's statement. A test with two virtual aliases of one physical line, differing above the page offset, would settle it.

## Boot-mode stream

The processor reads a 256-bit serial stream on `ModeIn` after `VccOk` rises (NEC manual, printed pp. 219-221, Table 10-1). Established for the VR5000 and VR5000A. Selecting a reserved value gives undefined behaviour and every reserved bit must be zero, except bits 20, 33 and 37, which the table says must be set on older VR5000 revisions.

| Stream bits | Field | Values |
|---|---|---|
| 0 | reserved | zero |
| 4:1 | write-back data pattern | codes 0 to 8: `DDDD`, `DDxDDx`, `DDxxDDxx`, `DxDxDxDx`, `DDxxxDDxxx`, `DDxxxxDDxxxx`, `DxxDxxDxxDxx`, `DDxxxxxxDDxxxxxx`, `DxxxDxxxDxxxDxxx`; 9 to 15 reserved |
| 7:5 | PClock to SysClock multiplier | codes 0 to 6 give 2 to 8; 7 reserved. Ignored when bit 38 is set |
| 8 | byte order | 0 little, 1 big; ORed with the `BigEndian` pin |
| 10:9 | non-block writes | 0 R4000-compatible, 1 reserved, 2 pipelined, 3 write-reissue |
| 11 | timer interrupt on Int*[5] | 0 timer interrupt enabled, 1 disabled |
| 12 | secondary cache | 0 disabled, 1 enabled |
| 14:13 | output drive strength | `10` 100%, `11` 83%, `00` 67%, `01` 50% |
| 15 | secondary SRAM protocol | 0 pipelined, 1 burst |
| 17:16 | secondary cache size | 0 512 KiB, 1 1 MiB, 2 2 MiB, 3 reserved |
| 18 | Count update rate | 0 half PClock, 1 full PClock |
| 20, 33 | reserved | zero, but must be set on VR5000 revision 2.41 or lower |
| 37 | reserved | zero, but must be set on VR5000 revision 2.x or lower |
| 38 | 2.5 multiplier (VR5000A only) | 1 enables it; must be zero on the VR5000 |
| 19, 21:32, 34:36, 39:255 | reserved | zero |

The manual contradicts itself on the secondary-cache bits. Table 10-1 makes stream bit 12 the secondary-cache enable and bit 15 the SRAM protocol, while section 16.7 (printed pp. 296-297) says the Config SC bit shows stream bit 15 and gives the size bits as 17:16 appearing in Config 21:20. Unknown which is right; a hardware read of Config against a known stream, or the manual's errata, would settle it.

Bit 18 is the Count-rate selector the [Count and Compare](#count-and-compare) section mentions: the default of half rate is stream bit 18 clear. Which value an O2 module streams is not known (see [the O2 module pages](../../platforms/ip32/cpu-modules.md)).

## Reset signals and sequence

Established (NEC manual, printed pp. 214-218).

- `VccOk` high means the supply has been in range for more than 100 ms. Its assertion starts the stream read. The first `ModeClock` rising edge comes 256 SysClock cycles later, and each bit is presented after a rising edge.
- Power-on reset: `ColdReset*` is asserted when `VccOk` rises and held for at least 64K SysClock cycles; it may be released once the stream has been read. `Reset*` is then released, after being held at least 64 cycles, to let the processor run. `VccOk` rising while `ColdReset*` is deasserted gives undefined behaviour.
- Cold reset repeats that sequence with stable power: `VccOk` is dropped for at least 64 cycles and raised again. It starts the Reset exception.
- Warm reset is `Reset*` alone, synchronous with SysClock and held at least 64 cycles. It does not read the stream and starts a Soft Reset exception.
- A power-on, cold or warm reset resets every internal state machine. A warm reset keeps register state, but the cache state is only as good as whether a cache-miss sequence was interrupted.

How an O2 module drives these pins is on [the O2 reset-path pages](../../platforms/ip32/cpu-module-connector.md#short-answers).

## Byte order

- Config BE (bit 15) is the stream's bit 8 ORed with the `BigEndian` pin. Established (Table 10-1; manual Config description).
- Status RE (bit 25) reverses user-mode endianness; kernel and supervisor mode use the reset-selected order. Established (manual Status description).
- The manual says software cannot change the system-interface endianness. What an O2 does is on [the O2 byte-order page](../../platforms/ip32/reset-byte-order.md#2-r5000-rm52xx-and-rm7000-crime-11-era).

## Interrupts and the Interrupt register

Established (NEC manual, chapter 17, printed pp. 298-302).

- Six hardware interrupts `Int*[5:0]`, one NMI, an internal timer interrupt and two software interrupts. The pins are latched on the rising edge of SysClock.
- An external write request with `SysAD[6:4]` = 0 writes the Interrupt register, which is not readable from outside. `SysAD[22:16]` are the write enables for its seven bits and `SysAD[6:0]` the values.
- Interrupt register bits 4:0 are ORed with `Int*[4:0]` and read as Cause bits 14:10 (IP6 to IP2). Bit 5 is ORed with `Int*[5]`, then multiplexed with the timer interrupt, and reads as Cause bit 15 (IP7).
- NMI is bit 6 of the Interrupt register ORed with the inverted `NMI*`. Only the falling edge of the latched signal raises it. If a pipeline-cancelling event (cache error, bus error) lands after NMI handling starts, the NMI is cancelled and only the other event is handled; software must deassert and reassert `NMI*` to get it again. The manual lists this as a processor restriction.
- Cause IP7 to IP0 are ANDed with Status IM7 to IM0, ORed together and ANDed with Status IE to give the interrupt.

Which board signal feeds each `Int*` pin on the O2 is on [the O2 CPU module pages](../../platforms/ip32/cpu-modules.md).

## Error behaviour

Established for the VR5000 (NEC manual, printed pp. 151-154, 167-168).

- **CacheErr** (CP0 register 27) is read-only and is loaded on a Cache Error exception. Bits: ER 31 (0 instruction, 1 data reference), EC 30 (0 primary; 1 reserved), ED 29 (data field error), ET 28 (tag field error), EE 26 (error on the SysAD bus), EB 25 (a data error in addition to the instruction error; the data cache must be flushed after the fix), EI 24 (error while filling primary on a store miss), SIDX 21:3 (physical address bits 21:3 of the reference), PIDX 1:0 (virtual address bits 13:12 of the doubleword). Bits 27, 23, 22 and 2 are zero. Bit 2 never reports virtual address bit 14 on this part, so it always reads zero (manual Appendix F).
- **ECC** (CP0 register 26) holds eight parity bits loaded by Index Load Tag. They are written into the primary data cache on stores when Status CE is set, and substituted for computed instruction parity by the CACHE Fill operation. For data, ECC[0] to ECC[7] are the even parity of the bytes of the doubleword from least to most significant. For instructions, ECC[0] and ECC[1] are the parity of the low and high word.
- **Cache Error exception**: raised by a parity error in either primary cache or by a secondary cache error; maskable by Status DE. The processor sets ERL, saves the restart address in ErrorEPC and vectors to `0xffffffffa0000100` when BEV is 0 or `0xffffffffbfc00300` when BEV is 1. The manual's servicing advice: log every error, invalidate the block with CACHE, overwrite the data through a miss and return with ERET; other errors are likely fatal.
- **Bus Error exception**: raised by board circuitry for a cache-miss refill, uncached reference or unbuffered write, synchronously; a bus error on a buffered write must be reported through the interrupt mechanism instead. The common vector is used, with ExcCode IBE or DBE. The bad physical address is not saved in BadVAddr. A read response whose data identifier flags the data as erroneous causes the bus error.
- **Parity only.** The processor checks parity on data passing between the system interface and the primary caches and has no corrector; an error raises the Cache Error exception and software handles it. It does not check data of external writes, and a data-identifier bit (`SysCmd[4]`) can suppress the check of read-response data. The command-bus parity bit `SysCmdP` is not functional on this part. Established (printed pp. 278-280).
- **Floating-point exception** uses the common vector with the FPE code; the Control/Status register says why. An Unimplemented Operation (E) is expected to be emulated by the kernel.

Parity-mode detail (EM bit 14 requiring one on this part) is under [Config](#config). Which error the O2 board turns into a bus error is on [the O2 CPU module pages](../../platforms/ip32/cpu-modules.md).

## Timing and ordering

- Count advances regardless of retirement; the rate is stream bit 18 (see [Boot-mode stream](#boot-mode-stream)). The manual's hazard list adds that when bit 18 is clear, an instruction that writes Count must be followed by at least two integer instructions before one that reads it. Established (printed p. 308).
- Other instruction hazards, each needing at least two integer instructions between the pair: a write to PageMask, EntryHi, EntryLo0, EntryLo1 or Random before TLBWR; a write to those registers or Index before TLBWI; a write to Index or the TLB before TLBR; a write to PageMask, EntryHi or the TLB before TLBP; a write to EPC, ErrorEPC or Status before ERET. Two instructions before a DIV, DIVU, DDIV, DDIVU, MULT, MULTU, DMULT or DMULTU must not read HI or LO. Behaviour is undefined for any of these. Established (NEC manual chapter 20, printed pp. 307-308).
- A branch or jump in another branch's delay slot is illegal (architecture).
- After a K0 write, OpenBSD keeps five instructions clear of kseg0 on RM52xx. That is a driver's rule, established, and the NEC manual does not state it.
- A reset or warm entry preserves the TLB and registers as listed under [Reset entries](#reset-entries).

## Revision differences and errata

- The manual's Appendix D lists VR5000 against VR5000A: 150/180/200 MHz against 250/266 MHz, multipliers 2 to 8 against 2 to 8 with 2.5 at a 100 MHz SysClock, a 3.3 V supply against a 2.4 to 2.6 V core, and a 223-pin PGA or 272-pin BGA against 272-pin BGA. Established (printed p. 318).
- **Restrictions in the NEC manual (Appendix F, printed pp. 321-322), established for the VR5000:** a load-linked that hits the data TLB leaves the virtual address in LLAddr, not the physical address (this conflicts with the LLAddr description above, so the description holds only for loads that miss the data TLB); CacheErr bit 2 reads zero; the NMI cancellation described under [Interrupts](#interrupts-and-the-interrupt-register); and an LL or LLD to a 64-bit kernel `xkphys` address issues an uncached read, so a dirty line is ignored and the program must write the line back first (`CACHE Hit_Writeback_D` then `LL`).
- **IDT79R5000 errata, revision 1.2, July 1996, pp. 1-2.** Established for the IDT part; each item below was checked against the errata sheet. Whether the NEC part has the same errata is unknown, and the errata does not say whether its "Rev 2" is PRId major revision 2.
  - Items 1 and 5: a load-linked that hits the data TLB leaves the virtual address in LLAddr. Not to be fixed. This is the same restriction as the NEC manual's first.
  - Item 4: at the last instruction of a page, a load or store whose target has a matching invalid JTLB entry and whose next page is unmapped takes a TLB refill instead of an invalid exception. Workaround: probe for a matching entry in the refill handler and treat a hit as an invalid exception. Fixed in Rev 2.
  - Items 2 and 6: with MIPS IV disabled in user mode, indexed floating-point loads and stores can raise TLB and address errors although they are refused with the unimplemented exception. Fixed in Rev 2.
  - Items 3 and 7: CacheErr bit 2 always reads zero. Not fixed.
  - Item 8: the integer multiplier needs stream bit 37 set. Fixed in Rev 2 of the IDT part. The NEC part is a different chip, and the stream table above says bit 37 must be set on revision 2.x or lower of it, so the NEC table governs for the NEC part.
  - Item 9: with an instruction-cache miss pending, an external write on SysAD can give false instruction-tag parity errors or a hang. Item 10: after a bus error on an uncached reference with the secondary cache enabled, the next secondary access does its tag lookup wrongly. Both fixed in Rev 2.
  - Item 11: long-integer to floating-point conversion fails to trap for some magnitudes above 2^52. Fixed in Rev 2.
- The observed O2 part has PRId revision 2.1, so a revision-1.x-only workaround does not apply to it by the IRIX test described below.

## Software expectations

- **IRIX kernel (6.5.7 source, read for this page; established).** The kernel treats implementation `0x23` as the R5000 line, and sizes the secondary cache from Config as 512 KiB shifted left by SS when SC is clear, no secondary cache when SC is set. It carries two R5000 workarounds. One emulates the long-integer to floating-point conversions in software through the reserved-instruction trap, and runs only when PRId shows implementation `0x23` and major revision 1, so it matches the IDT item 11 revision split. The other is a user TLB-refill handler that executes a TLB probe before writing the entry and falls back to the general exception path when the probe finds a match, so a handler that would otherwise write a duplicate entry does not. The kernel's generic start-up enables that handler for `0x23` unconditionally. The probe matches the mechanism of the IDT item 4 workaround (probe in the refill handler, treat a hit as an invalid exception); the source builds that handler under a flag named for a BadVAddr work-around and never names the IDT erratum, and the IDT sheet does not mention BadVAddr, so that it is the item 4 fix remains an inference.
- **O2 PROM:** see [the PROM's use of Config](../../software/firmware/ip32/prom-r5000.md#where-the-prom-writes-config). It forces K0 to 3, clears SE before cache work, and treats Count as half the pipeline clock.
- **Public drivers (established):** Linux and OpenBSD read the Config fields at the positions in the table above, size the primary caches as 4 KiB shifted left by IC and DC, and the secondary as 512 KiB shifted left by SS (`arch/mips/mm/c-r4k.c`, `sc-r5k.c`; `cache_r5k.c`).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Config](#config), [Status](#status), [Joint TLB](#joint-tlb), [LLAddr](#lladdr), [FCR31 and the FPU](#fcr31-and-the-fpu) and the constants in [devices/r5000_cp0/registers.md](../r5000_cp0/registers.md) |
| reset values | [Reset entries](#reset-entries). The Config K0 and SE reset values and unset Status bits are undefined in the manual |
| bring-up sequence | [Reset signals and sequence](#reset-signals-and-sequence) and [Boot-mode stream](#boot-mode-stream); the O2 PROM side is [the PROM's use of Config](../../software/firmware/ip32/prom-r5000.md#where-the-prom-writes-config) |
| interrupts | [Interrupts and the Interrupt register](#interrupts-and-the-interrupt-register) |
| DMA and descriptor formats | Not applicable: the processor has no DMA engine and no descriptors. Its only inbound path is the external write to the Interrupt register, under Interrupts |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences and errata](#revision-differences-and-errata) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | [FCR31 and the FPU](#fcr31-and-the-fpu): rounding mode, flush-to-zero and which operations raise Unimplemented Operation. There are no pixel formats |
| algorithms | [Joint TLB](#joint-tlb) (Random replacement, Wired entries) and [Error behaviour](#error-behaviour) (byte parity on the primary caches) |
| errata and driver workarounds | [Revision differences and errata](#revision-differences-and-errata) |
| board wiring | Unknown: which O2 module nets feed ModeIn, BigEndian, VccOk and Int*[5:0]; would be settled by an R5000 module schematic or a CRIME 1.1 specification (see [the connector page](../../platforms/ip32/cpu-module-connector.md)) |

Checklist: complete

## Unknown, and what would settle it

- **Which NEC part an SGI assembly carries.** A legible part marking or a primary fitment record. The manual covers the µPD30500 and µPD30500A only.
- **Silicon errata for the observed revision.** The NEC manual's Appendix F restrictions are on this page. The separate silicon errata the manual's history refers to were not located, and the IDT errata cover another vendor's part. Settled by that errata publication with a revision map to PRId.
- **Secondary index addressing.** The manual's own pages disagree and the Linux driver assumes physical. Settled by a test with two virtual aliases of one physical line, or by a documented capture of an index operation on a known address.
- **Config bit 3 and the K0 field.** Settled by the manual's own correction or a reviewed diagram.
- **What the part does when the stream sets SS to 3.** The Config table gives "None"; the stream table reserves the code. Settled by a part whose stream asks for it. The O2 PROM treats SS codes above 2 as no secondary cache, inferred from software from [the PROM page](../../software/firmware/ip32/prom-r5000.md#where-the-prom-reads-config-on-the-r5000-route).
- **What XX clear does to the integer MIPS IV instructions, and the order of refusal against translation on the NEC part.** The floating-point case is answered under Status. Settled by a user-mode test on a part.
- **Rounding of FP results that do not trap, and which enable the FS flush honours.** The trapping cases are listed under FCR31 and the FPU. Settled by the manual's per-instruction pages and a flushed-denormal test on a part.
- **Per-instruction MIPS IV conformance beyond the exception rules above.** Settled by the manual's per-instruction pages read one by one, or by running a MIPS IV instruction test on a part.
- **Reset values of K0, SE and the Status bits that no reset entry sets.** Undefined in the manual. Settled only by a raw read after cold reset, before firmware runs, on a part with a known marking.
- **Cache diagnostic operations and secondary-cache error behaviour.** CacheErr, ECC and the Cache Error exception are under [Error behaviour](#error-behaviour). The behaviour of the diagnostic CACHE operations on a real part, and what the secondary cache does on a parity error, are not covered. Settled by a diagnostic capture on a part, or by the secondary-cache chapters of the manual read in full.
- **Which Count rate an O2 uses.** The rate is stream bit 18 and is not in Config. The O2 PROM and IRIX assume half rate (established, see [Software expectations](#software-expectations)). Settled by a measured Count against a known clock, or the module's stream.
- **Which secondary-cache stream bits the manual means.** Table 10-1 and section 16.7 disagree, see [Boot-mode stream](#boot-mode-stream).
- **The O2 module's EC and EP straps.** The manual defines both fields; no held source gives this module's values. The module's boot-mode stream would settle them, and none was captured.
- **The O2 board's pin wiring** (`ModeIn`, `BigEndian`, `VccOk`, the `Int*` sources). Settled by an R5000 module schematic or a CRIME 1.1 specification; neither is held.

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 7 gaps fixed, 10 hardware-only, 12 model approximations listed below.

- K0 reset value set to 2 (uncached) by the QEMU R5000 definition; the page says undefined. Partial: K0 reset value, settled only by a raw read after cold reset on a part.
- SE reset value 0 in the QEMU model; the page says undefined. Partial: SE reset value, same route.
- Config bit 3 is read-only zero in the model; the page says unknown whether it is writable. Partial: whether Config bit 3 is software writable, settled by a write-then-read on a part.
- The model keeps a Config1 register as metadata (FP, WR and MMU fields); the page infers the part has none from the manual's CP0 figure.
- WatchLo and WatchHi keep writes with no watch exception; the page says whether the part implements them is unknown. Partial: whether the part implements WatchLo and WatchHi.
- Count runs at half PClock on the O2 model; the page says the O2's rate is unknown. Partial: the O2 module's Count rate, settled by a measured Count against a known clock.
- EC 0 and EP 0 are the O2 module's straps in the model, chosen with no source; the page says the module values are unknown. Partial: the O2 module's EC and EP, settled by its boot-mode stream.
- SS fixed at code 1 (1 MiB) with the secondary cache present, with no stream read; the page gives no O2 secondary size. Partial: the O2 module's secondary-size stream bits.
- LLAddr holds the physical address after an LL that hits the data TLB; the Appendix F restriction, which the page grades established, says the virtual address.
- MIPS IV floating-point operations with XX clear in user mode raise Reserved Instruction, not Unimplemented Operation with the FPE code; this contradicts the Status section.
- Other MIPS IV instructions with XX clear in user mode raise Reserved Instruction; the page leaves the integer MOVN, MOVZ, MOVF and MOVT case unknown. Partial: integer MOVN and MOVZ with XX clear on a part.
- The boot-mode stream is not read: EC and EP are caller properties, BE follows the machine's byte order, SS, SC and the Count rate are fixed in the CPU definition, and the secondary cache is a boundary with no tags or index operations. Partial: secondary index addressing and secondary CACHE operations, settled by a test with virtual aliases on a part.
