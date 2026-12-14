# R10000 family floating-point denormal inputs

This page covers the R10000 family floating-point unit's rule for an arithmetic instruction with a denormalized operand while the flush-to-zero bit (FS) of the floating-point control register is clear, the Cause E bit that reports the trap, the R12000 rules with FS set, the conversion-to-long range, and what is unknown for the R16000. The constant for the Cause E bit is in [devices/r10000_fpu/registers.toml](registers.toml), generated to [devices/r10000_fpu/registers.md](registers.md). Nothing here was read from silicon or from a running machine.

Also searched as: FCSR, FSR, floating-point control register 31, CP1 control register, flush to zero, FS bit, unimplemented operation, denormal trap, FPE exception, softfp, CVT.L, subnormal.

The family covers the R10000, R12000, R14000 and R16000. The R12000 FS-set rules are recorded as facts. The rules for the R16000 are inferred from them, and are marked as such.

## Source and grades

- NEC, *VR10000 Series 64-/32-bit Microprocessor User's Manual*, fourth edition, March 2001, U10278EJ4V0UM00 (NEC UM). Printed pages 282 to 284 describe the floating-point status register (FSR, coprocessor 1 control register 31) and its exception rules. Printed page 349 is Appendix B, the R10000 and R12000 differences. The same manual is cited in [platforms/ip32/cpu-cache.md](../../platforms/ip32/cpu-cache.md) with the same edition.

Every fact below marked established is stated by that manual. Cause-bit exclusivity for a single fault is inferred from the rejected operation, because the manual does not say it in those words.

## Register bits

- The Cause field is bits 17:12, listed in this order: E (unimplemented operation), V, Z, O, U and I. Established (NEC UM p. 283).
- E is bit 17. It has no enable bit and is always enabled, so an operation that sets E always takes the exception. Established (NEC UM pp. 282-284).
- Every other cause bit has an enable bit and a flag bit. Established (NEC UM p. 283).
- The flag bits are sticky and are not changed by an instruction that takes an exception. Established (NEC UM pp. 283-284).
- FS set to 0 makes a denormalized result raise Unimplemented Operation. FS set to 1 replaces the result with zero and flags nothing. Established (NEC UM p. 282).

## Denormalized inputs

- The R10000 takes Unimplemented Operation when an arithmetic instruction receives a denormalized input. The manual gives NaN inputs the same treatment. Established (NEC UM p. 349).
- The R12000 with FS clear behaves as the R10000. Established (NEC UM p. 349).
- The manual applies the input rule to arithmetic instructions in general and names add, subtract, multiply-add, convert, divide, square root, reciprocal and reciprocal square root. Established (NEC UM p. 349). This page's rule covers only ADD.S and DIV.S arithmetic with FS clear. The rest of the list is unknown for this rule until each operation is checked.
- A rejected instruction does not store its result, and its flag bits do not change. Established (NEC UM p. 284).
- A denormalized result with FS clear takes the same Unimplemented Operation path as a denormalized input. Established (NEC UM p. 282).
- MOV and conditional MOV take no exception for denormal or NaN inputs, with either FS value. Established (NEC UM p. 349). This conflicts with the wording on p. 283, which says these instructions can set the Unimplemented Operation exception in the Cause field. See the unknowns below.
- The R12000 with FS set replaces a denormal input with zero before the operation, and the operation then behaves as it would with a zero input. The Inexact bit is set unless the other operand fixes the result. Established (NEC UM p. 349).

## R12000 with FS set, other operations

The manual also describes these R12000 rules with FS set. They are recorded here as facts. Nothing here was checked on a part. Each page number below was checked against the manual's printed pages.

- ABS, NEG and compare flush a denormal input. Established (NEC UM p. 349).
- Floating-point to integer conversion flushes a denormal input and sets Inexact. Established (NEC UM p. 350).
- A quiet NaN input produces the standard quiet NaN, whatever its payload. Established (NEC UM p. 349).
- A denormal produced by an operation is handled as on the R10000, whatever FS says. Established (NEC UM p. 349).
- MOV and conditional MOV never trap. Established (NEC UM p. 349).

## Conversion to long (CVT.L)

- The R10000 takes Unimplemented Operation when CVT.L cannot represent its result in 51 bits. Its manual's CVT.L text says "only up to 51 bits". The corrected wording (from 52) is in the manual's v1.1 errata. Established for the R10000 text (MIPS R10000 User's Manual, v2.0, p. 312, where the paragraph is marked as an erratum). The v1.1 errata sheet, for the v1.1 manual's p. 288, changes "52 bits" to "51 bits".
- Whether "51 bits" means magnitude below 2^51, and where the negative boundary falls, is not stated. Unknown.
- The NEC manual keeps the trap for unrepresentable conversions but gives no bit count. Established (NEC UM p. 350). The R12000 bound is unknown.
- The R14000 and R16000 bounds are unknown.

- The architecture leaves denormal-input handling with FS set implementation specific (NEC *VR5000, VR10000 Instruction User's Manual* U12754EJ1V0UMJ1 p. 233). Established.
- Architecturally CVT.L of an infinity, a NaN or a value rounding outside -2^63 to 2^63 - 1 is Invalid with default result 2^63 - 1, and Unimplemented Operation exists so hardware can leave operations to software (same manual, pp. 241, 269). The R4400 converted up to 53 bits, and on the R10000 a back-conversion from a 51-bit long no longer traps (R10000 manual v2.0 p. 312). Established.
- The IRIX 6.5.30 IP35 emulator's FS-set path replaces a denormal source with a signed zero and sets Cause and Flags to `0x1004` (Inexact); with Invalid disabled its long conversion stores the default 2^63 - 1. Software expectation.

## R16000 (inferred)

- The R12000 FS-set rules above are assumed to hold on the R16000. Inferred. No cited source describes the R16000 FPU.
- The R16000 trap boundary for CVT.L is unknown; see the unknowns below.

## Inferred

- When a single denormal input traps, E is the only cause bit set. Inferred from the manual's description of the rejected operation, not stated outright.

## Unknown, and what would settle it

- **ABS, NEG and compare with FS clear.** The manual describes flushing these with FS set (p. 349) but does not say whether the R10000 traps on a denormal input to them. Settled by the manual's R10000 text or by a trap test on the part.
- **Conversion operations and square root with FS clear.** The manual's list names them, but this rule was not checked for each one. Settled by a test per operation.
- **MOV wording conflict.** Settled by a test on a real R10000 or R12000 that runs MOV with a denormal input, with FS clear, and reads the FCSR afterward.
- **Cause-bit exclusivity.** Whether any other cause bit is set on the trap. Settled by reading FCSR at the exception handler on a real part.
- **Physical capture.** No FCSR capture for this rule exists in this repository. The manual states the family rule. A capture from an R10000 or R12000 would show what the part does under a single denormal input with FS clear.
- **Revision-specific behavior.** Errata and any difference between steppings were not checked.
- **R16000 denormal inputs with FS set.** Whether the R16000 flushes a denormal input in hardware or traps to software. Both give the same architectural result, so software cannot tell them apart. Settled by a timing or trap-count test on an R16000 part, comparing a denormal-input loop with FS set against the same loop with normal operands.
- **CVT.L bound on the R12000 and later.** The number of bits that CVT.L can convert without a trap, and the exact boundary values. Settled by a trap test on the part, with FS clear, over values either side of the R10000 limit.

## FCSR layout, reset and bring-up

- **Layout (control register 31).** Condition bits 7 to 1 in bits 31:25 and condition bit 0 in bit 23; FS in bit 24; bits 22:18 unimplemented and must be zero; Cause bits 17:12 (E, V, Z, O, U, I); Enables 11:7 (V, Z, O, U, I); Flags 6:2; rounding mode RM in bits 1:0 (0 nearest, 1 toward zero, 2 toward plus infinity, 3 toward minus infinity). All bits other than 22:18 are read and written with CFC1 and CTC1, which are interlocked: they wait for earlier instructions to graduate and nothing later decodes until they finish. The register lives in the graduation unit. Established (NEC UM Figure 12-7, printed pp. 282-283). The IRIX header gives the same mask for FS (`0x01000000`) and for Cause E (`0x00020000`), enables (`0x00000f80`) and flags (`0x0000007c`): software expectation, agrees.
- **Cause semantics.** Cause reports the most recently graduated arithmetic instruction or the one that took the exception; loads, stores and moves do not change the FCSR except that Move and conditional Move can set only the E cause. The flag bits are set when an arithmetic instruction graduates with the matching cause bit, stay set until a CTC1, and are not modified by an instruction that takes an exception. Established (pp. 283-284).
- **Reset value.** The Cold Reset exception's list of defined registers does not include the FCSR, and all floating-point registers must be written before they are read after a cold reset, so the FCSR has no documented reset value. Inferred from that absence (R10000 manual pp. 160 and 336); a read at reset before any firmware write on a part would settle it.
- **Bring-up.** Floating-point instructions raise Coprocessor Unusable while Status.CU1 is clear (R10000 manual p. 251). IRIX's floating-point interrupt handler responds to a floating-point exception on these parts by passing the faulting instruction to a software floating-point emulator and stepping over it, or sending SIGFPE; it treats a write to the FCSR that sets an enabled cause as a trap too. Software expectation (IRIX 6.5.7 source; the same handler has a separate path for the TFP processor, which this page does not cover).

## Exceptions, ordering and revision differences

- **Exception.** A floating-point trap is Cause.ExcCode 15 (FPE) in CP0; the reason is in FCSR Cause. E is always enabled; V, Z, O, U and I trap only when their Enable bit is set. Established (R10000 manual p. 253; NEC UM p. 283).
- **Ordering.** FCSR changes through CTC1 are fully interlocked (above); flag accumulation happens at graduation. Established.
- **Revisions.** The R10000 and R12000 differ with FS set and on denormal inputs (sections above); the R14000 and R16000 have no manual held, so the R12000 rules are inferred for them. Conversion-to-long bounds are unknown for R12000 onward.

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
| errata and driver workarounds | Unknown: the CVT.L representable bound on the R12000 and later, and the MOV-with-denormal wording conflict between the NEC manual's pages 283 and 349; would be settled by a trap test and an FCSR readback on a part. See [Conversion to long (CVT.L)](#conversion-to-long-cvtl) and [Unknown, and what would settle it](#unknown-and-what-would-settle-it) |
| board wiring | Not applicable: the floating-point unit is inside the processor and has no board connection |

Checklist: complete
