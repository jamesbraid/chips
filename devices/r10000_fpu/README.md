# R10000 family floating-point denormal inputs

This page covers the R10000 family floating-point unit's rule for an arithmetic instruction with a denormalized operand while the flush-to-zero bit (FS) of the floating-point control register is clear, the Cause E bit that reports the trap, the R12000 rules with FS set, the conversion-to-long range, and what is unknown for the R16000. The FCSR field masks, including Cause E, are in [devices/r10000_fpu/registers.toml](registers.toml), generated to [devices/r10000_fpu/registers.md](registers.md). Nothing here was read from silicon or from a running machine.

Also searched as: FCSR, FSR, floating-point control register 31, CP1 control register, flush to zero, FS bit, unimplemented operation, denormal trap, FPE exception, softfp, CVT.L, subnormal.

The family covers the R10000, R12000, R14000 and R16000. The R12000 FS-set rules are recorded as facts. The rules for the R14000 and R16000 are inferred from them, and are marked as such.

## Source and grades

- NEC, *VR10000 Series 64-/32-bit Microprocessor User's Manual*, fourth edition, March 2001, U10278EJ4V0UM00 (NEC UM). Printed pages 282 to 284 describe the floating-point status register (FSR, coprocessor 1 control register 31) and its exception rules. Printed page 349 is Appendix B, the R10000 and R12000 differences. The same manual is cited in [platforms/ip32/cpu-cache.md](../../platforms/ip32/cpu-cache.md) with the same edition.

- MIPS, *R10000 Microprocessor User's Manual*, version 2.0 (October 10, 1996) ("the R10000 manual"), chapter 15, printed pp. 301 to 314 (the pages cited here are 160, 251, 253, 311, 312, 313 and 336), for the R10000. Established for the R10000 where it states a fact.
- MIPS, *R10000 Microprocessor User's Manual* version 1.1 errata sheet, the note for the CVT.L text on that edition's p. 288 (the Library holds it as the v1.1 errata).
- NEC, *VR5000, VR10000 64-Bit Microprocessor Instruction User's Manual*, first edition, August 2000, U12754EJ1V0UMJ1 ("the NEC instruction manual"), for the architectural FS and CVT.L rules.
- IRIX source (6.5.7): the floating-point interrupt handler and the software floating-point emulation. Established for what that source defines. Names used are the source's.
- The IRIX 6.5.30m IP35 kernel's floating-point emulator (the shipped `unix.IP35`, SHA-256 beginning `8404e226a649c622`), for its FS-set and long-conversion behaviour; addresses are in that image.
- MIPS, *R4000 Microprocessor User's Manual*, second edition (the Library's R4400 copy), and NEC, *VR5000, VR5000A User's Manual*, U11761EJ6V0UM. Both describe predecessors or relatives of the R10000; what is carried from them is marked inferred.

Every fact below marked established is stated by the manual named with it. Cause-bit exclusivity for a single fault is inferred from the rejected operation, because the manual does not say it in those words.

## Register bits

- The Cause field is bits 17:12, listed in this order: E (unimplemented operation), V, Z, O, U and I. Established (NEC UM p. 283).
- E is bit 17. It has no enable bit and is always enabled, so an operation that sets E always takes the exception. Established (NEC UM pp. 282-284).
- Every other cause bit has an enable bit and a flag bit. Established (NEC UM p. 283).
- The flag bits are sticky and are not changed by an instruction that takes an exception. Established (NEC UM pp. 283-284).
- A CTC1 that sets a Cause bit together with its Enable bit writes the register and then takes the exception; the CTC1 is aborted and does not graduate, although it changed the register. Established (NEC UM p. 284; R10000 manual p. 311).
- This bullet is the rule for a denormalized result that an operation produces, not for an input (inputs are in the next section). FS set to 0 makes such a result raise Unimplemented Operation. FS set to 1 replaces the result with zero and flags nothing. Established (NEC UM p. 282). The R12000 keeps this result rule unchanged (see "A denormal produced by an operation" below).

## Denormalized inputs

- The R10000 takes Unimplemented Operation when an arithmetic instruction receives a denormalized input. The manual gives NaN inputs the same treatment. Established (NEC UM p. 349). The manual presents the R12000's suppression of this trap, with FS set, as the change. Its chapter 12 states the R10000 trap with no FS condition and says the R12000 suppresses "these traps" when FS is set (p. 276), and the R4400 manual lists a denormalized operand with no FS condition while it conditions a denormalized result on FS (p. 196). So the R10000 takes the trap whatever FS says (inferred: no manual says it for an R10000 with FS set in so many words). IRIX's software floating-point emulator, which handles the trap, flushes a denormal input to zero and sets Inexact when FS is set in the saved control register, the result the R12000 gives in hardware (established, IRIX source).
- The R12000 with FS clear behaves as the R10000. Established (NEC UM p. 349).
- With FS set the R10000 does not flush the denormal input of ABS, NEG or a compare: the manual lists their flushing as an R12000 change "different from the behavior of the R8000, R4400 and R10000" (NEC UM p. 349). Established by that contrast. ABS and NEG are arithmetic instructions, so a NaN operand signals Invalid Operation (NEC instruction manual, ABS.fmt and NEG.fmt). Established. A denormal input to ABS or NEG takes Unimplemented Operation on the R10000, and a denormal input to a compare does not. Inferred: the R4400 manual traps denormal operands of computational and convert instructions, moves excepted, but not of compares (p. 196) and counts absolute value and negate as computational (p. 170), and the NEC UM groups the R10000 with the R4400 on these three instructions (p. 349). No manual says it for the R10000.
- The architecture leaves denormal-input handling with FS set implementation specific: zero may be used in place of the denormal (NEC instruction manual p. 233). Established.
- The manual applies the input rule to arithmetic instructions in general and names add, subtract, multiply-add, convert, divide, square root, reciprocal and reciprocal square root, which it says follow the R12000 behaviour "in all respects"; with FS clear the R12000 is "exactly as in R10000" (NEC UM p. 349). So the trap on a denormal input holds for every instruction in that list, and no per-operation exception is given. Established (NEC UM p. 349). FP-to-integer and FP-to-FP converts are in the list; ABS, NEG and compare are covered above.
- A rejected instruction does not store its result, and its flag bits do not change. Established (NEC UM p. 284).
- A denormalized result with FS clear takes the same Unimplemented Operation path as a denormalized input. Established (NEC UM p. 282).
- MOV and conditional MOV take no exception for denormal or NaN inputs, with either FS value. Established (NEC UM p. 349; the R10000 manual p. 313 says the same, "consistent with the R4400"). The wording on p. 283, that these instructions can set Unimplemented Operation in Cause, does not conflict: the R10000 manual p. 313 limits it to a move with an illegal format, and moves change no other Cause bit. Established (R10000 manual p. 313).
- The R12000 with FS set replaces a denormal input with zero before the operation, and the operation then behaves as it would with a zero input: a trap the zero would cause (a divide by zero, for example) is taken. The Inexact bit is set unless the other operand fixes the result. Established (NEC UM p. 349).
- Signalling NaNs are handled as on the R10000 whatever FS says; only quiet NaNs and denormals change on input. Established (NEC UM p. 349).

## R12000 with FS set, other operations

The manual also describes these R12000 rules with FS set. They are recorded here as facts. Nothing here was checked on a part. Each page number below was checked against the manual's printed pages.

- ABS, NEG and compare flush a denormal input. Established (NEC UM p. 349).
- Floating-point to integer conversion flushes a denormal input and sets Inexact. Established (NEC UM p. 350).
- A quiet NaN input produces the standard quiet NaN, whatever its payload. Established (NEC UM p. 349).
- A denormal produced by an operation follows the same result rule on the R10000 and the R12000: with FS clear it takes Unimplemented Operation, and with FS set it becomes zero and flags nothing (see Register bits). Only inputs differ between the two parts. Established (NEC UM pp. 282, 349).
- MOV and conditional MOV never trap. Established (NEC UM p. 349).

## Conversion to long (CVT.L)

- The R10000 takes Unimplemented Operation when CVT.L cannot represent its result in 51 bits. The R10000 manual v2.0 prints "only up to 51 bits" under an Errata heading (p. 312). The v1.1 manual had said 52; its errata sheet (for that edition's p. 288) changes "52 bits" to "51 bits", and v2.0 carries the corrected figure. Established for the R10000.
- The representable range is -2^51 to 2^51 - 1, a signed reading of "51 bits" of magnitude. Inferred: the R10000 manual does not give the boundaries, and NEC's VR5000 manual states its own 53-bit limit as a result above 2^53 - 1 or below -2^53 (p. 212).
- The NEC manual says the R10000 trapped on a conversion whose result cannot be represented and that the R12000 continues to, with FS affecting only denormal inputs, but gives no bit count. Established (NEC UM p. 350). So the R12000 keeps the R10000's 51-bit bound (inferred: the appendix records no change to it).
- The R14000 and R16000 bounds are unknown.

- Architecturally CVT.L of an infinity, a NaN or a value rounding outside -2^63 to 2^63 - 1 is Invalid with default result 2^63 - 1, and Unimplemented Operation exists so hardware can leave operations to software (same manual, pp. 241, 269). The R4400 converted up to 53 bits, and on the R10000 a back-conversion from a 51-bit long no longer traps (R10000 manual v2.0 p. 312). Established.
- The R10000 clears the upper 32 bits of the destination of single-precision and 32-bit fixed-format results, including MOV.S and the conditional moves MOVT.S, MOVF.S, MOVZ.S and MOVN.S even when the condition is false; the R4400 and R4200 keep them (R10000 manual p. 313). Established for the R10000; the R12000 appendix lists no change (inferred, from absence).
- The IRIX 6.5.30m IP35 emulator's FS-set path replaces a denormal source with a signed zero, ORs `0x1004` (Inexact in Cause and Flags) into the saved control register and posts SIGFPE if Inexact is enabled (`unix.IP35` at `0xc000000000070d1c`). Its compare, ABS and NEG routines do not use that path, so they do not flush (`0xc000000000071810`, `0xc00000000007a118`, `0xc00000000007a1b4`). Its long conversion converts the full 64-bit range and, with Invalid disabled, stores 2^63 - 1 for a NaN, an infinity or an out-of-range source of either sign, except -2^63 exactly (`0xc0000000000715f0`). Established.

## R16000 (inferred)

- The R12000 FS-set rules above are assumed to hold on the R16000. Inferred. No cited source describes the R16000 FPU.
- The R14000 is in the same position: no manual is held, so the R12000 FS-set rules are inferred for it and its CVT.L bound is unknown, as for the R16000. Inferred.
- The R16000 trap boundary for CVT.L is unknown; see the unknowns below.

## Inferred

- When a single denormal input traps, E is the only cause bit set. Inferred from the manual's description of the rejected operation, not stated outright.

## Unknown, and what would settle it

- **ABS, NEG and compare on the part.** The answer under Denormalized inputs rests on the R4400 manual. No R10000 manual states it, and the IRIX emulator, which handles all three, does not show which inputs the hardware sends it. Confirmed or refuted by a trap test with a denormal input and FS clear on an R10000 or R12000.
- **Cause-bit exclusivity.** Whether any other cause bit is set on the trap. Settled by reading FCSR at the exception handler on a real part.
- **Physical capture.** No FCSR capture for this rule exists in this repository. The manual states the family rule. A capture from an R10000 or R12000 would show what the part does under a single denormal input with FS clear.
- **Revision-specific behavior.** The R10000 silicon errata for revisions 2.3 to 2.5 (ten items, dated 18 July 1996) and the manual errata for versions 1.0 and 1.1 were read: none concerns denormal handling, FS or the FCSR, and the only CVT.L item is the 51-bit correction above. No R12000, R14000 or R16000 errata sheet is held (Library searched by title on 2026-12-17). Whether a later stepping or another part changed these rules is unknown; an errata or specification-update sheet for those parts would settle it.
- **R16000 denormal inputs with FS set.** Whether the R16000 flushes a denormal input in hardware or traps to software. Both give the same architectural result, so software cannot tell them apart. Settled by a timing or trap-count test on an R16000 part, comparing a denormal-input loop with FS set against the same loop with normal operands.
- **CVT.L bound on the R14000 and R16000.** Unknown: the number of bits that CVT.L converts without a trap on these parts. No manual is held, and the IRIX emulator converts the full range whatever the hardware sends it. Settled by a trap test on the part, with FS clear, over values either side of the R10000 limit; the same test would confirm the inferred bound on the R10000 and R12000.

## FCSR layout, reset and bring-up

- **Layout (control register 31).** Condition bits 7 to 1 in bits 31:25 and condition bit 0 in bit 23; FS in bit 24; bits 22:18 unimplemented and must be zero; Cause bits 17:12 (E, V, Z, O, U, I); Enables 11:7 (V, Z, O, U, I); Flags 6:2; rounding mode RM in bits 1:0 (0 nearest, 1 toward zero, 2 toward plus infinity, 3 toward minus infinity). All bits other than 22:18 are read and written with CFC1 and CTC1, which are interlocked: they wait for earlier instructions to graduate and nothing later decodes until they finish. The register lives in the graduation unit. Established (NEC UM Figure 12-7, printed pp. 282-283). The IRIX header gives the same mask for FS (`0x01000000`) and for Cause E (`0x00020000`), enables (`0x00000f80`) and flags (`0x0000007c`): established, agrees.
- **Cause semantics.** Cause reports the most recently graduated arithmetic instruction or the one that took the exception; loads, stores and moves do not change the FCSR except that Move and conditional Move can set only the E cause. The flag bits are set when an arithmetic instruction graduates with the matching cause bit, stay set until a CTC1, and are not modified by an instruction that takes an exception. Established (pp. 283-284).
- **Reset value.** The Cold Reset exception's list of defined registers does not include the FCSR, and all floating-point registers must be written before they are read after a cold reset, so the FCSR has no documented reset value. Inferred from that absence (R10000 manual pp. 160 and 336); a read at reset before any firmware write on a part would settle it.
- **Bring-up.** Floating-point instructions raise Coprocessor Unusable while Status.CU1 is clear (R10000 manual p. 251). IRIX's floating-point interrupt handler responds to a floating-point exception on these parts by passing the faulting instruction to a software floating-point emulator and stepping over it, or sending SIGFPE; it treats a write to the FCSR that sets an enabled cause as a trap too. Established (IRIX 6.5.7 source; the same handler has a separate path for the TFP processor, which this page does not cover).

## Exceptions, ordering and revision differences

- **Exception.** A floating-point trap is Cause.ExcCode 15 (FPE) in CP0; the reason is in FCSR Cause. E is always enabled; V, Z, O, U and I trap only when their Enable bit is set. Established (R10000 manual p. 253; NEC UM p. 283).
- **Ordering.** FCSR changes through CTC1 are fully interlocked (above); flag accumulation happens at graduation. Established.
- **Revisions.** The R10000 and R12000 differ with FS set and on denormal inputs (sections above); the R14000 and R16000 have no manual held, so the R12000 rules are inferred for them. The conversion-to-long bound is inferred for the R12000 and unknown for the R14000 and R16000.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [FCSR layout, reset and bring-up](#fcsr-layout-reset-and-bring-up), [registers.md](registers.md) |
| reset values | [FCSR layout, reset and bring-up](#fcsr-layout-reset-and-bring-up) |
| bring-up sequence | [FCSR layout, reset and bring-up](#fcsr-layout-reset-and-bring-up) |
| interrupts | [Exceptions, ordering and revision differences](#exceptions-ordering-and-revision-differences) |
| DMA and descriptor formats | Not applicable: the floating-point unit is not a bus master |
| byte order | Not applicable: floating-point registers hold values, not memory bytes; load and store byte order is the integer unit's |
| error behaviour | [Denormalized inputs](#denormalized-inputs), [Exceptions, ordering and revision differences](#exceptions-ordering-and-revision-differences) |
| timing and ordering | [Exceptions, ordering and revision differences](#exceptions-ordering-and-revision-differences) |
| revision differences | [R12000 with FS set, other operations](#r12000-with-fs-set-other-operations), [R16000 (inferred)](#r16000-inferred) |
| software expectations | [FCSR layout, reset and bring-up](#fcsr-layout-reset-and-bring-up) |
| pixel formats and arithmetic | [Denormalized inputs](#denormalized-inputs), [Conversion to long (CVT.L)](#conversion-to-long-cvtl) |
| algorithms | Not applicable: the page records rules for denormal handling and trap conditions, and the manual gives no hash, filter or table algorithm for this unit |
| errata and driver workarounds | Unknown: the CVT.L representable bound on the R14000 and R16000; would be settled by a trap test on a part. The CVT.L 51-bit erratum is under Conversion to long. See [Conversion to long (CVT.L)](#conversion-to-long-cvtl) and [Unknown, and what would settle it](#unknown-and-what-would-settle-it) |
| board wiring | Not applicable: the floating-point unit is inside the processor and has no board connection |

Checklist: complete

## Cold read

Last read at d24b4d56c5cb on 2026-12-24: 5 gaps fixed, 3 hardware-only, 6 model approximations listed below. Partial: the CVT.L trap bound on the R14000 and R16000.

- The denormal-input trap is applied only to ADD.S and DIV.S, not to every arithmetic and convert instruction the page lists.
- A denormal input is trapped only with FS clear, so with FS set the R10000 does not trap, where the page infers it does.
- With FS set the R12000 does not flush denormal inputs, where the page records the flush.
- With FS set, ABS and NEG flush a denormal to a signed zero on the R10000, where the page says the R10000 does not flush them.
- The R10000's 51-bit CVT.L limit is applied to the R14000 and R16000, whose bounds are unknown.
- CVT.L of a NaN, an infinity or an out-of-range source raises Unimplemented Operation where the architecture gives Invalid with a default result.
