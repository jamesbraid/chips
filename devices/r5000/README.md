# R5000: NEC VR5000 processor contract

This page covers the MIPS R5000 processor line as the NEC VR5000 and VR5000A user's manual and the MIPS overview describe it: the identity words, the reset entries, the Config, Status, PageMask, LLAddr and FCR31 fields, the caches and their CACHE operations, and what is unknown. The constants are in [devices/r5000_identity/registers.toml](../r5000_identity/registers.toml) and [devices/r5000_cp0/registers.toml](../r5000_cp0/registers.toml), generated to [devices/r5000_identity/registers.md](../r5000_identity/registers.md) and [devices/r5000_cp0/registers.md](../r5000_cp0/registers.md).

Also searched as: R5000, VR5000, VR5000A, uPD30500, uPD30500A, IDT79R5000, NEC VR5000, PRId implementation `0x23`, PRId `0x00002321`, FCR0 `0x00002310`, O2 R5000 180 MHz, SS and SC Config bits, boot-mode stream, ModeIn, VccOk.

This is the processor's interface, not an SGI board's. Nothing here was read from silicon or from a running machine. The observed identity words come from one public `hinv` capture of an O2 and are graded inferred.

## Sources and grades

- NEC, *VR5000/VR5000A 64-/32-bit Microprocessor User's Manual*, U11761EJ6V0UM00, sixth edition, April 2001. It covers the µPD30500 and µPD30500A. Page numbers below are from that edition. Its facts are established for those parts. Whether a given SGI assembly carries one of them is not established. A legible part marking or a primary fitment record would settle that.
- MIPS Technologies, *MIPS R5000 Microprocessor Technical Backgrounder*, an undated 13-page overview. Its pages 1 to 9 agree with the manual on the core, cache, TLB, ISA and clock interface facts on this page.
- *MIPS IV Instruction Set*, revision 3.2, SGI 007-2597-001, September 1995. Only its identity was checked. Per-instruction rounding and exception cases are not taken from it.
- One public `hinv` capture of an O2 (R5000 180 MHz): `CPU: MIPS R5000 Processor Chip Revision: 2.1` and `FPU: ... Revision: 1.0`. It prints revision numbers only, so the full PRId and FCR0 words are composed with the manual's implementation byte and graded inferred. The earlier text cited Usenet owner reports with no message identifiers; those could not be found and are not relied on.

Facts in this page are the manual's or the overview's unless marked otherwise. An inferred grade means a reported value, not a manual statement.

## Identity

- PRId is CP0 register 15. Its implementation byte, bits 15:8, is `0x23` in the manual. Established. The revision byte is bits 7:0, a major nibble and a minor nibble. Established. The manual reserves bits 31:16. Established.
- The O2 `hinv` capture gives chip revision 2.1 and FPU revision 1.0, which with the implementation byte `0x23` compose to PRId `0x00002321` and FCR0 `0x00002310`. Inferred. FCR0 is the read-only floating-point identity register. The capture does not give its field layout, so none is taken from it. This is one capture, not a promise for every part.
- The manual's revision numbers do not identify die changes. Unknown: the silicon errata publication the manual's history refers to has not been located, so the observed revision's errata status is open.

## Address space, ISA and clocks

- The ISA is MIPS IV, with MIPS I to III compatibility (manual section 6.2.2, printed page 104) and 64-bit integer registers. Established (manual).
- The physical address space is 36 bits. Extended user addressing covers 40 bits. With extended addressing off, the 32-bit segment and privilege view applies. Privileged and unmapped segment encodings follow the manual's chapter 6, not a blanket mask. Established (manual).
- The manual's feature list gives a 200 MHz core for the µPD30500-200 (250 MHz for the 30500A-250) and an external bus up to 100 MHz (printed page 2). Established (manual). That is the processor's interface limit, not an O2 bus clock.
- The overview says multiprocessor hooks exist, but the first production version lacks that support. Overview only; the overview could not be located in our holdings for this verification, so this is unverified.
- The manual's EC field gives processor-to-system divisors of codes 0 to 6 as 2 to 8. The overview describes multipliers of 2, 3 and 4. The two sources do not agree on the later ratios, so only the manual's table is recorded as its own claim. Unknown for ratios above 4 until a source settles them.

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

## Reset entries

- **Cold reset** starts at `0xffffffffbfc00000`, an unmapped, uncached address. It sets ERL and BEV and clears SR. Wired and Random are set as above. Other values are undefined, except the Config fields the manual loads from the boot mode stream. Established (manual pages 161–163).
- **Soft reset** uses the same vector. It saves the restart address in ErrorEPC and sets ERL, BEV and SR. Other register contents are kept. The cache and bus state machines reset, and cache and memory contents become undefined. Established (manual pages 162–163).
- **NMI** uses the same vector and the same ErrorEPC and Status changes as soft reset. It keeps register contents, and cache and memory state too. Established (manual pages 162–163). The shared vector does not make an NMI a cold reset.
- A soft reset or NMI changes Status by ORing in ERL, BEV and SR, which is `0x00500004`. No other Status bit changes. Bit 19 is reserved in the manual, which gives it no NMI meaning. Established.
- A warm entry keeps Config, the general registers, HI and LO, the floating-point registers and FCR31, EPC and Cause, LLAddr, and the TLB. Established as the manual's register retention rule.
- The reset values of Config K0 (bits 2:0) and SE (bit 12) are undefined in the manual. So are Status bits that no reset entry sets. Established as undefined. Software must write them before relying on them.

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
- Bits 31 and 3 read as zero in the manual's diagram. The prose calls bits 3:0 software controlled, while the diagram gives only K0 bits 2:0. Unknown: whether bit 3 is software writable.
- SS code 3 is listed as "none" in the register table, and the mode word leaves that code reserved. Unknown for code 3. Codes 0 to 2 are not affected.

## Status

- Implemented fields, with their bits: XX 31, CU2:0 30:28, FR 26, RE 25, BEV 22, SR 20, CE 17, DE 16, IM7:0 15:8, KX 7, SX 6, UX 5, KSU 4:3, ERL 2, EXL 1, IE 0. Their union is `0xf653ffff`. Bits 27, 24:23, 21 and 19:18 are reserved. Established (manual pages 143–146, Tables 7-3 and 7-4).
- **XX** is the user-mode MIPS IV enable (Table 6-1, printed page 103; section 6.2.3, page 104; Table 7-3, page 144). Page 104 adds that in kernel mode all instructions are always valid, so XX does not disable MIPS IV there. Established. The earlier text said that with XX clear every MIPS IV operation is refused, in both COP1 and COP1X encodings, before operand execution, translation or any operand access. The manual pages read do not say any of that, so it is dropped. Which instructions count as MIPS IV, and the order of that refusal against translation, are unknown.
- Unknown: the exception type the manual raises for a disabled floating-point operation. The manual establishes that the operation is refused, but does not settle which exception it raises.
- IM1 and IM0 are the software interrupts. IM7 to IM2 are the six external inputs. Established.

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
- FS: with FS set and the underflow and invalid-operation enables clear, a denormalised result is flushed instead of raising Unimplemented Operation; the flushed value is zero or the minimum normalised value, chosen by rounding mode (manual Table 8-4). A MADD, MSUB, NMADD or NMSUB whose intermediate multiply result is denormalised raises Unimplemented Operation whatever FS says. Established (manual Table 8-3 and the Control/Status FS description, printed pp. 188-190).
- An Unimplemented Operation sets Cause bit E in FCR31 and uses the common vector with the FPE exception code; the manual tells the kernel to emulate the instruction. Established (manual sections 7.3.17 and 9.4.6).
- The manual documents an unimplemented-operation exception for certain computations and conversions, and for the exceptional multiplication part of multiply-add operations. Established that the class exists (manual page 211). Unknown: which individual cases raise it, which needs the per-instruction source.

## Caches

- Primary instruction and data caches: 32 KiB each, two-way, 32-byte lines, 512 sets each. Established (manual and overview).
- Both primary caches are indexed with a virtual address and checked with a physical tag. A primary tag holds physical address bits 35:12 as `PTag` (24 bits), with even parity over the tag and a two-bit `PState`. Each 64-bit data doubleword carries 8 even-parity bits (`DataP`). The data cache can run write-back or write-through. Established (VR5000/VR5000A manual U11761EJ6V0UM, printed pp. 228 and 229, Figures 12-3 and 12-4). This differs from the R10000 in line size (the R10000's instruction lines are 64 bytes, [R10000 cache page](../../platforms/ip32/cpu-cache.md#primary-caches)), so R10000 line, index and secondary rules do not carry over to an R5000 module.
- The optional external secondary cache is direct-mapped, has an 8-word (32-byte) line and is 512 KiB, 1 MiB or 2 MiB. It is described as indexed with a virtual address and checked with a physical tag. Its tag word holds `VIdx` (the virtual index of the associated primary line, virtual address bits 14:12), a 3-bit `SState` and `STag` (physical address bits 35:17); each doubleword carries 8 even-parity bits. Established (printed p. 230, Figure 12-5). The "virtually indexed" wording is the statement the bullet above on the physical-versus-virtual secondary index calls conflicting; this one adds the tag layout and does not settle it.
- Primary Index operations take the set from virtual address bits 13:5 and the way from bit 14. Established (manual pages 72–74).
- The secondary cache is direct-mapped, with 32-byte lines and the sizes in the Config table above. Established (manual).
- The secondary cache can run write-through or write-back. The manual has a secondary cache write-through protocol (section 16.5, printed page 285); the overview's page 7 statement could not be re-read.
- The CACHE table includes primary index invalidate and writeback-invalidate, index load and store of the tag, create-dirty-exclusive, hit invalidate and writeback, instruction fill, secondary flash invalidate, secondary tag operations, and a 128-line page invalidate. Established (manual CACHE table; the packet did not record its page).
- The 128-line page invalidate covers 4 KiB, 128 lines of 32 bytes, and needs alignment. Established.
- Secondary Index Store Tag takes its tag from the effective address. The primary tag operations do not. Established (manual CACHE table).
- Unsupported combinations, uncached operands and absent-secondary operations are undefined in the manual. Unknown in every case.
- Unknown: whether the secondary index uses physical or virtual address bits. Manual pages 72–74 describe a physical index. Page 230 calls the secondary cache virtually indexed. The public Linux cache driver uses physical indexing, which is a software expectation, not a manual statement. The sources conflict.

## Boot-mode stream

The processor reads a 256-bit serial stream on `ModeIn` after `VccOk` rises (NEC manual, printed pp. 219-221, Table 10-1). Established for the VR5000 and VR5000A. Selecting a reserved value gives undefined behaviour and every reserved bit must be zero.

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
- After a K0 write, OpenBSD keeps five instructions clear of kseg0 on RM52xx. That is a driver's rule, a software expectation, and the NEC manual does not state it.
- A reset or warm entry preserves the TLB and registers as listed under [Reset entries](#reset-entries).

## Revision differences and errata

- The manual's Appendix D lists VR5000 against VR5000A: 150/180/200 MHz against 250/266 MHz, multipliers 2 to 8 against 2 to 8 with 2.5 at a 100 MHz SysClock, a 3.3 V supply against a 2.4 to 2.6 V core, and a 223-pin PGA or 272-pin BGA against 272-pin BGA. Established (printed p. 318).
- **Restrictions in the NEC manual (Appendix F, printed pp. 321-322), established for the VR5000:** a load-linked that hits the data TLB leaves the virtual address in LLAddr, not the physical address (this conflicts with the LLAddr description above, so the description holds only for loads that miss the data TLB); CacheErr bit 2 reads zero; the NMI cancellation described under [Interrupts](#interrupts-and-the-interrupt-register); and an LL or LLD to a 64-bit kernel `xkphys` address issues an uncached read, so a dirty line is ignored and the program must write the line back first (`CACHE Hit_Writeback_D` then `LL`).
- **IDT79R5000 errata, revision 1.2, July 1996, pp. 1-2.** Established for the IDT part. Carried from an earlier reading and not re-read for this page. Whether the NEC part has the same errata is unknown, and the errata does not say whether its "Rev 2" is PRId major revision 2.
  - Items 1 and 5: a load-linked that hits the data TLB leaves the virtual address in LLAddr. Not to be fixed. This is the same restriction as the NEC manual's first.
  - Item 4: at the last instruction of a page, a load or store whose target has a matching invalid JTLB entry and whose next page is unmapped takes a TLB refill instead of an invalid exception. Workaround: probe for a matching entry in the refill handler and treat a hit as an invalid exception. Fixed in Rev 2.
  - Items 2 and 6: with MIPS IV disabled in user mode, indexed floating-point loads and stores can raise TLB and address errors although they are refused with the unimplemented exception. Fixed in Rev 2.
  - Items 3 and 7: CacheErr bit 2 always reads zero. Not fixed.
  - Item 8: the integer multiplier needs stream bit 37 set. Fixed in Rev 2 (compare the stream table above, which says bit 37 must be set on revision 2.x or lower of the NEC part).
  - Items 9 and 10: bus and secondary-cache hang or tag-lookup errors. Fixed in Rev 2.
  - Item 11: long-integer to floating-point conversion fails to trap for some magnitudes above 2^52. Fixed in Rev 2.
- The observed O2 part has PRId revision 2.1, so a revision-1.x-only workaround does not apply to it by the IRIX test described below.

## Software expectations

- **IRIX kernel (6.5.7 source, read for this page; software expectation).** The kernel treats implementation `0x23` as the R5000 line, and sizes the secondary cache from Config as 512 KiB shifted left by SS when SC is clear, no secondary cache when SC is set. It carries two R5000 workarounds. One emulates the long-integer to floating-point conversions in software through the reserved-instruction trap, and runs only when PRId shows implementation `0x23` and major revision 1, so it matches the IDT item 11 revision split. The other is a user TLB-refill handler that executes a TLB probe before writing the entry and falls back to the general exception path when the probe finds a match, so a handler that would otherwise write a duplicate entry does not. The kernel's generic start-up enables that handler for `0x23` unconditionally. The probe matches the IDT item 4 workaround, which is an inference.
- **O2 PROM:** see [the PROM's use of Config](../../platforms/ip32/prom-r5000.md#where-the-prom-writes-config). It forces K0 to 3, clears SE before cache work, and treats Count as half the pipeline clock.
- **Public drivers (software expectation):** Linux and OpenBSD read the Config fields at the positions in the table above, size the primary caches as 4 KiB shifted left by IC and DC, and the secondary as 512 KiB shifted left by SS (`arch/mips/mm/c-r4k.c`, `sc-r5k.c`; `cache_r5k.c`).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Config](#config), [Status](#status), [Joint TLB](#joint-tlb), [LLAddr](#lladdr), [FCR31 and the FPU](#fcr31-and-the-fpu) and the constants in [devices/r5000_cp0/registers.md](../r5000_cp0/registers.md) |
| reset values | [Reset entries](#reset-entries). The Config K0 and SE reset values and unset Status bits are undefined in the manual |
| bring-up sequence | [Reset signals and sequence](#reset-signals-and-sequence) and [Boot-mode stream](#boot-mode-stream); the O2 PROM side is [the PROM's use of Config](../../platforms/ip32/prom-r5000.md#where-the-prom-writes-config) |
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
- **Secondary index addressing.** The manual's own pages and the Linux driver disagree. Settled by a manual statement that resolves the conflict, or a documented capture of an index operation on a known address.
- **Config bit 3 and the K0 field.** Settled by the manual's own correction or a reviewed diagram.
- **SS code 3 and the EC ratios above 4.** Settled by the owning register table or the processor's clock documentation.
- **The exception raised for a disabled floating-point operation (XX clear in user mode).** Settled by the manual's exception table for that case.
- **Which FP operations raise the unimplemented exception, and the exact per-instruction rounding and exception cases.** Settled by the per-instruction source and the applicable errata.
- **Full MIPS IV instruction conformance.** Needs the instruction reference's per-instruction text, which the packet did not read.
- **Reset values of K0, SE and the Status bits that no reset entry sets.** Undefined in the manual. Settled only by a raw read after cold reset, before firmware runs, on a part with a known marking.
- **Cache diagnostic operations and secondary-cache error behaviour.** CacheErr, ECC and the Cache Error exception are under [Error behaviour](#error-behaviour). The behaviour of the diagnostic CACHE operations on a real part, and what the secondary cache does on a parity error, are not covered. Settled by a diagnostic capture on a part, or by the secondary-cache chapters of the manual read in full.
- **Which Count rate an O2 uses.** The rate is stream bit 18 and is not in Config. The O2 PROM and IRIX assume half rate (software expectation, see [Software expectations](#software-expectations)). Settled by a measured Count against a known clock, or the module's stream.
- **Which secondary-cache stream bits the manual means.** Table 10-1 and section 16.7 disagree, see [Boot-mode stream](#boot-mode-stream).
- **The O2 board's pin wiring** (`ModeIn`, `BigEndian`, `VccOk`, the `Int*` sources). Settled by an R5000 module schematic or a CRIME 1.1 specification; neither is held.
