# R10000 family CP0 and cache-instruction behaviour: Count, Compare, Status.EXL, partial loads, uncached access and odd CACHE offsets

Register constants are in [registers.toml](registers.toml) and [registers.md](registers.md). The TLB registers and FrameMask are on [the TLB page](../r10000_tlb/README.md). Identity and Config are on [the identity page](../r10000_identity/README.md).

Also searched as: R10000, R12000, R14000, R16000, Count, Compare, Cause.IP7, timer interrupt, Status.EXL, ERET, LWR, LWL, uncached store, CACHE instruction, index operation, way bit, `cache 0x17`.

## Sources and grades

- MIPS, *R10000 Microprocessor User's Manual*, version 2.0 ("the R10000 manual"), section and printed page cited. Established for the R10000.
- NEC, *VR10000 Series User's Manual*, fourth edition, U10278EJ4V0UM00, and NEC, *VR5000, VR10000 Instruction User's Manual*, U12754EJ1V0UMJ1 ("the NEC instruction manual"). Appendices B and C of the first list no change to the registers below on the R12000 or R12000A, so the R10000 text is inferred to apply (absence from a differences list).
- IRIX 6.5.7 source, for what its timer code, trap code and cache routines do. Established for the code; names used are the source's. IRIX's behaviour is a software expectation about hardware, not a measurement of it.
- Linux `arch/mips/kernel/mips-r2-to-r6-emul.c` (software expectation).

No R14000 or R16000 manual is held, so each item below is inferred for those two parts.

## Count, Compare and Cause.IP7

- Count increments every other pipeline clock on the R10000. The manual's text says so (section 14.8, p. 244), while its figure caption says "every processor cycle". The conflict is in the manual itself. Established for the text, with the conflict noted; which statement matches silicon is unknown.
- Cause.IP7 is set when Count equals Compare and is cleared whenever Compare is written. Established (section 14.8). The manual specifies equality only. It gives no "greater than" or half-space test, so a Compare written already behind Count simply waits for Count to wrap round and match, 2^32 counts later. Rating: **inferred** from the equality wording; no manual text says what happens at a past value. **Unknown** whether the match is sampled once per Count increment (so a write that sets Compare equal to the new Count is seen at once or at the next increment). A scope or a Count/Compare write test on silicon would settle both.
- There is no timer-interrupt enable bit in boot mode. The timer interrupt shares IM[7] with the performance-counter overflow interrupt, so masking one masks the other. Established (section 14.8).
- Does this match the half-space split the Origin Hub's real-time comparator uses? The R10000 manual does not describe a split: its comparison is equality. Established that the CP0 manual text is equality; whether the Hub comparator is a half-space test is a Hub question and not answered here.
- What IRIX does with a Compare that might be behind: its re-arm routine disables interrupts, reads Count and Compare, and if the time already elapsed exceeds the interval, or the next target would be under 1000 ticks ahead, it uses 1000 ticks ahead; it also sets Count back to zero and writes Compare. Early interrupts are acknowledged by writing Compare. Established for the routine. So a guest never relies on writing a past Compare.

## Status.EXL and interrupt entry

- On any exception the processor sets Status.EXL to 1. While EXL (or ERL) is set the interrupt enable bit IE is ignored: interrupts are masked. ERET clears EXL, or ERL when it is set, and returns through EPC (or ErrorEPC under ERL). Established for the R10000 (section 17.1 and the Status register description).
- So at the first instruction of a general exception vector, EXL is set, not clear. Established.
- Cause.IP7 is the Count/Compare match; IP2 to IP6 are the external interrupt pins as wired, IP0 and IP1 software. Whether a pending IP7 is taken is decided by Status.IM[7] and IE and EXL together. Established.
- The interrupt handling a particular IRIX build does with the Hub's re-posted interrupt level, and what a particular model run does between an LL and its SC, are questions about the model or one run, not about the CPU contract; this page does not answer them.

## LL/SC and interrupts

- LL, LLD, SC and SCD do not imply a SYNC on the R10000. Any of these between the load-linked and the store-conditional makes the store-conditional fail: an exception (an interrupt is one), ERET, a load, a store, SYNC, a CACHE operation, a prefetch, or an external intervention or invalidation of the block holding the linked address. Instruction-cache misses do not. Established (R10000 manual, instruction-latency notes in chapter 3 and the ERET description, section 14.30).
- So an enabled interrupt can be taken between an LL and its SC; the handler's ERET and the exception itself guarantee the SC then fails and the guest retries. A model that delivers an interrupt in that window and fails the SC is correct. Whether a given interrupt does land there in a given run depends on the run.

## Partial-word load LWR in 64-bit mode

- For a 64-bit LWR (or LWL) that does not fill the register, the MIPS IV architecture lets an implementation either preserve or sign-extend bits 63:32. The NEC instruction manual says so (Table 1-36). Linux's R2-to-R6 emulation preserves them. IRIX's trap code only lists the instruction as a load and does not specify the result.
- The R14000 choice is already recorded as unknown on [the R14000 page](../r14000/README.md). No source held for this page states the R10000 result.
- Per part: R10000, R12000, R12000A, R14000, R16000 all **unknown** as silicon behaviour. A register-contents test on each part (LWR into a register whose upper half is non-zero) would settle it.

## Uncached access and a dirty cached line

- The R10000 manual says an uncached access bypasses both caches and does not probe the uncached buffer for cached accesses (pp. 54, 56). It is silent on what happens when the same physical address is cached and dirty. Rating: **unknown** (inferred: the access bypasses the caches without a snoop, so the load sees memory, not the dirty line).
- IRIX's own TLB diagnostic stores through a cached alias and then reads the same location uncached, expecting the stored word not to be visible. That is a software expectation of the same inference, not hardware evidence.

## CACHE instruction: bit 0 of the offset and address

- For the Index operations, the R10000 uses VA[0] (primary) or PA[0] (secondary) to pick the way, so bit 0 is not checked as an alignment bit and the operation raises no address error. For secondary Index operations the set is PA[cachesize-2 : blocksize]. Established (section 10.1, pp. 192-193 and the chapter 16 summary).
- Hit operations search both ways for a tag match instead of using a way bit. Established (section 10.1).
- What IRIX means by bit 0 of the Hit Writeback-Invalidate: nothing is stated. In the one routine that issues the Hit form with offset 1, the Hub POQ workaround flush, the source pairs two operations per line: a Hit Writeback-Invalidate at offset 0 and another at offset 1 on the same address, and a comment calls the second Index operation of the indexed fallback "way 1". The Hit pair carries no comment. The Hit operation searches both ways for a tag match, so by the manual the odd offset selects nothing and the second operation repeats the first on the same line; the code reads as the indexed pair copied into the Hit loop. Established for the code; that bit 0 is ignored by a Hit operation is established by the manual text only for the way-selection role (section 10.1), and whether the hardware also skips the alignment check for a Hit form is **unknown** (see below).
- Is the odd offset used widely: for Index operations yes (offsets 0 and 1 select way 0 and way 1 in many kernel cache routines, across the Index opcodes `C_IINV`, `C_IWBINV`, `C_ILT`, `C_IST`, `C_ILD`, `C_ISD`, 0x0, 0x0, 0x4, 0x8, 0x18, 0x1c); for the Hit form only in that one routine. Established for the IRIX 6.5.5 and 6.5.7 source.
- A run that halts with an address error on `cache 0x17,1(reg)` therefore hits the one routine that issues a Hit Writeback-Invalidate with offset 1. The R10000 hardware must accept it without error (software expectation: the kernel issues it), so a model must accept it.

## Unknown, and what would settle it

- Compare behind Count and the sampling of the match: a Count/Compare write test on a part.
- LWR result per part: the LWR register test above.
- Hit CACHE with an odd address: a CACHE test on a part.
- Dirty cached line plus uncached access: a store-then-uncached-load test on a part.
