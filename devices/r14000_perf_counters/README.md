# R14000 performance counters

This page covers the CP0 register 25 performance counters that the MIPS R12000, R14000 and R16000 expose: the four control and counter pairs, the control field positions, the counter width and overflow bit, and the event numbers SGI's profiling guide names. The constants are in [devices/r14000_perf_counters/registers.toml](registers.toml), generated to [devices/r14000_perf_counters/registers.md](registers.md).

Also searched as: performance counters, perfctr, hwperf, CP0 25, `$25`, Perf Control, Perf Counter, event select, IP7 overflow, hardware counter, SpeedShop, R12000, R14000, R16000.

Nothing here was read from silicon or from a running machine. The R14000 claims rest on a public driver and on SGI's guide, so most are inferred, and no R14000 processor manual has been checked.

## Sources and grades

- Linux, `arch/mips/kernel/perf_event_mipsxx.c` in the pinned tree (lines 191-207 and 817-824; counter count by CPU, selectors, 32-bit reads). The driver's access wrappers, programming, interrupt handling, counter count and CPU selection. It shows what software expects. A driver fact is inferred for the R14000, not measured.
- Linux `arch/mips/include/asm/mipsregs.h` in the pinned tree (lines 900-905, 2019-2039). The generic control field names and positions.
- SGI, *SpeedShop User's Guide*, 007-3311-011, Table 4-3 (printed p. 61). It gives the hardware counter events for the R12000, R14000 and R16000, with event 0 as cycles. Established for the event numbering.
- NEC, *VR10000 Series 64-/32-bit Microprocessor User's Manual*, March 2001, U10278EJ4V0UM00, printed pages 247 (Figure 11-23, control register format), 248 (Table 11-24, R12000 counter events) and 250 (Table 11-27, control field definitions). Established for the R12000. The same manual is cited in [devices/r12000a_variant/README.md](../r12000a_variant/README.md).

Established means a published manual states the fact. Inferred means a public driver or a reasoned reading shows it and no processor manual for the R14000 has been checked. Unknown items are listed at the end.

Page 250 of the NEC manual says in one place that the R12000 has two counters, while its definition and access table give four. Use the definition and the table.

## Register selection

Each pair has a control register and a counter register, both in CP0 register 25. The Linux driver uses these selectors, and the NEC access table gives the same map for the R12000:

| Pair | Control selector | Counter selector |
|---|---:|---:|
| 0 | 0 | 1 |
| 1 | 2 | 3 |
| 2 | 4 | 5 |
| 3 | 6 | 7 |

For the R12000, NEC defines four pairs with independent state. For the R14000, the four pairs and their selectors are inferred from the Linux driver. Whether all four pairs accept every event is not established for the R14000 (see the unknowns).

## Control fields

The generic Linux header names these bits. The driver sets them, so their use is inferred for the R14000.

| Bit | Name | Meaning | R14000 grade |
|---|---|---|---|
| 0 | EXL | count at exception level | inferred |
| 1 | K | count in kernel mode | inferred |
| 2 | S | count in supervisor mode | inferred |
| 3 | U | count in user mode | inferred |
| 4 | IE | overflow interrupt enable | inferred |
| 9:5 | event | five-bit event select | inferred |

The event select is established for the R12000 by NEC's Figure 11-23 and Table 11-27: five bits, 9:5. The R14000 position is inferred from that and from the event numbers below.

The S bit is defined for the R12000 (NEC Table 11-28: S counts with KSU = 1, EXL = 0, ERL = 0; established for the R12000). The Linux driver sets bit 2 in every control write on the R14000 unless the profiling request excludes the hypervisor class, so the R14000 is expected to accept it. Established; inferred for the R14000. Writing it is no proof that the bit sticks or counts.

Which control bits the R14000 stores is unknown: no source states a write mask. The nearest account is the R12000 layout, bits 9:5 event, 4 IE, 3:0 count enables, 16:10 the conditional, trigger and level fields, and bits 31:17 reserved and reading zero except the R12000A syndrome in control 0 (NEC Figure 11-23 and Table 11-27), inferred for the R14000. Settled by an R14000 manual, or by writing all ones to each control register on a part and reading it back before any counting is enabled.

The NEC manual also documents three R12000 fields. The R14000 status of each is unknown:

- Conditional count, bits 14:10 of each control register.
- Trigger, bits 16:15 of control 0.
- L1 or L2 selector, bit 15 of control 3.

The NEC manual states that ERL disables counting for the R12000, and its Table 11-28 makes EXL count only when ERL is clear. Whether the R14000 does the same is inferred from lineage, with no source for the precedence between EXL, ERL and the other enables beyond that table.

## Events

SGI's table gives these event numbers for the R12000, R14000 and R16000. Established for the numbering:

| Event | Meaning |
|---:|---|
| 0 | processor clock cycles |
| 1 | decoded instructions |
| 5 | failed conditional stores |
| 8 | correctable ECC errors on secondary-cache data (NEC and SGI agree) |
| 14 | unimplemented |
| 15 | retired instructions (SGI calls them graduated instructions) |
| 16 | executed prefetch instructions |
| 21 | retired floating-point instructions |
| 23 | TLB misses |
| 24 | mispredicted branches |

The table lists 32 numbers, 0 to 31. The ones above are the ones the constants name. Event 0 counts processor clock cycles. The retired-instruction events count the number retired in a cycle, so a clock-cycle counter cannot stand in for them.

Whether each event is available on each of the four R14000 pairs is not established. SGI's table gives the numbering, not a pair matrix. The NEC manual says that on the R12000 all four counters can select any event.

## Counter width and overflow

The Linux driver treats each counter as an unsigned 32-bit value. It preloads the counter with `0x80000000` minus the period, and it treats a set bit 31 with the interrupt enable set as an overflow. For the R12000, NEC gives four 32-bit pairs and puts the overflow interrupt on counter bit 31 (printed p. 247). Those R12000 facts are established. The R14000 wrap behaviour and high-bit write rules are not.

NEC says the R12000 keeps counting after an overflow. The R14000 rule is not established.

The driver writes zero to a control register to disable a pair before it loads the counter, and then writes the control to start it. That is what the software does. It is not a reset value. Power-on and reset values for these registers are not established for any part in this page.

## Interrupts

NEC says the R12000's IP[7] is shared with Count/Compare. The Linux driver hooks a performance interrupt handler and uses platform IRQ selection where one is given. Neither source establishes the R14000 interrupt pin, its relation to Count/Compare, whether the pending state persists, or which writes clear it.

## Access encodings and timing

The R12000 section of the NEC manual (printed pp. 247 and 249, Tables 11-25 and 11-26) says MTC0 and MFC0 on register 25 pick the control or counter register from the low three opcode bits: 0 control 0, 1 counter 0, 2 control 1, 3 counter 1, 4 control 2, 5 counter 2, 6 control 3, 7 counter 3. Established for the R12000, and it matches the selectors the Linux driver uses, so the same map is inferred for the R14000. For general register `rt`, MFC0 is `0x4000c800 | (rt << 16) | sel` and MTC0 is `0x4080c800 | (rt << 16) | sel`; this follows from the MIPS coprocessor-move encoding with register 25 and is not a statement of the manual. MFC0 sign-extends the 32-bit value into the 64-bit register, which is the architecture's rule for MFC0 (inferred for the R14000).

Timing, from the same manual page 247 (established for the R12000, inferred for the R14000):

- Event counts update two cycles later than on the R10000.
- After an MTC0 that sets a count mode, a delay instruction is needed before software initialises the counter itself.
- Counters count one event at a time each and increment by one per event.

The counts are qualified by Status as the manual's Table 11-28 gives (printed p. 250, established for the R12000): U counts with KSU = 2, EXL = 0 and ERL = 0; S with KSU = 1, EXL = 0 and ERL = 0; K with KSU = 0, EXL = 0 and ERL = 0; EXL with EXL = 1 and ERL = 0. All counting is disabled while ERL is set. So the K enable does not count while EXL is set; software that wants to count inside exception handlers sets the EXL bit.

## Counting rules and the R12000 extras

All from the NEC manual (printed pp. 250-254), established for the R12000. Whether the R14000 or R16000 has any of them is unknown.

- **Event table.** Table 11-24 (p. 248) lists events 0 to 31. It agrees with SGI's table on the numbers this page names. Event 0 increments on each processor clock cycle, so the retired-instruction events and a cycle counter are different things.
- **Conditional counting.** Setting control bit 13 makes a counter increment only on cycles where the event's value equals the value in bits 12:10. Bit 14 inverts the test. With all of bits 14:10 zero a counter increments on every cycle the event is non-zero.
- **Triggered counting.** Setting control 0 bit 15 (one shot) or bit 16 (open) ties counters 0 and 1 to events counted by counter 2: a trigger event starts counting in counters 0 and 1, and counter 1's low 16 bits act as a window that closes on carry out of bit 15. The manual says software loads counter 1 with 2^16 minus the window size, and counters 0 and 2 with zero, before arming. Bit 15 is one shot (further triggers are ignored until the window closes). Bit 16 reloads the window on every trigger.
- **Miss-address recording.** An MTC0 to register 25 with opcode bit 3 set (low three bits ignored) copies the address of the most recently refilled primary data-cache line into counter 3's holding register; software then reads it with DMFC0 selecting counter 3. The address is a physical address at 32-byte granularity; bits 31:1 of the value are physical bits 35:5 and bits 51:48 are physical bits 39:36. Control 3 bit 15 selects whether any primary miss or only those that also miss in the secondary cache are recorded. The holding register is not writable, has no control register and raises no interrupt, and the manual says it is updated asynchronously, so it may not be the very last miss.

## Interrupt, reset and errors

- **Interrupt.** The counter asserts IP[7] when its bit 31 becomes one and the pair's IE bit is set; counting continues past overflow whether or not an interrupt is signalled (NEC p. 247, established for the R12000). IP[7] is shared with Count and Compare, so the handler must poll each source. For the R10000 the manual says the performance interrupt is cleared by writing zero to counter bit 31, and that a Compare write clears only the timer source (R10000 manual printed p. 355; NEC UM4 p. 325 reprints it; both written for two counters). Whether the R12000, R14000 or R16000 clears the same way is inferred.
- **Reset.** The cold-reset section lists the registers that have defined contents afterwards; for the counters it names only the Event field, which is set to zero (printed p. 306, for the R10000 and the R12000 as the manual combines them). The counter values, the enable bits and the interrupt enable are not listed, so they are undefined after cold reset. The R12000A syndrome bits are uninitialised on power up (NEC p. 254 and Appendix C.2). The R14000 and R16000 are inferred to match.
- **Errors.** Event 8 counts correctable ECC errors on secondary-cache data (NEC Table 11-24; SGI's table agrees). The R10000 manual says secondary-cache data-array correctable errors are monitored this way. On the R12000A, control 0 bits 31:23 hold the syndrome of the most recent single- or multi-bit secondary-cache error; they are read-only and writes do not change them. The syndrome is captured for secondary-to-primary refills and secondary-to-memory writebacks, not for CACHE-instruction reads. Layout and contract are in [devices/r12000a_variant/README.md](../r12000a_variant/README.md#syndrome-register-in-cp0-register-25). A reserved control bit must be written as zero and reads zero. An MTC0 to register 25 with opcode bit 3 set arms the miss-address register whatever the low bits say (NEC p. 253, R12000); other accesses outside the eight selectors are not described by any source here.

- MTC0 to a counter register transfers the low 32 bits of the general register before the writable mask applies, and MFC0 sign-extends the 32-bit value into the 64-bit register; bits 10:3 of the instruction are zero. Linux's generic ten-bit event mask serves several processors and is not an R14000 writable mask; its modern extensions and counter-discovery bits are not established as R14000 fields. Linux selects four counters for the R12000, R14000 and R16000 and two for the R10000, and its older OProfile driver accepts the R14000 and selects the R12000 profiling model. Linux's `n_counters()` in `perf_event_mipsxx.c` (lines 812-832 of the upstream file, checked against the Library copy) gives these counts. They are consumer requirements, not a processor specification.

## Software expectations: IRIX on the IP35 board

From disassembly of the IRIX 6.5.30 IP35 kernel. Established: it shows what the kernel does, not what silicon requires.

- The kernel's secondary-cache single-bit-error check writes `0x11a` to control 3 (event 8 at bits 9:5, with IE, U and K set), preloads counter 3 with `0x7fffffff` so one event sets bit 31, and from its IP[7] handler asks whether a counter overflowed and, if so, treats counter 3's bit 31 as an error.
- On an R14000 the same code takes the error syndrome from control 0 bits 31:23, the R12000A field, so IRIX expects the field on the R14000 (established; the field's presence on silicon is the open item in the R12000A page).
- That the event field sits at bits 9:5 on the R14000 is consistent with the kernel's write, but the kernel does not prove it.

Linux's performance code treats counters as 32-bit values, preloads `0x80000000` minus the period and reads bit 31 with IE as overflow; it disables a pair by writing the control before loading the counter. These are software initialisation steps, not reset values.

## Revision differences

- R10000 has two pairs and a four-bit event field at bits 8:5; the R12000 has four pairs and a five-bit field at bits 9:5 and adds conditional counting, triggers and the control 3 L1/L2 select (NEC pp. 247-253, established).
- The R12000A adds the read-only syndrome field in control 0 bits 31:23 (NEC Appendix C.2, p. 358; established).
- MIPS's R10000 silicon errata for revisions 2.3 to 2.5 (18 July 1996) list counter bugs fixed in revision 3.0: aborted integer operations counted, prefetches missing from loads issued, MADD and reciprocal square root counted twice, load and store retries counted, decoded branches counted before they resolve, and loads not counted on a cycle where a store graduates. They apply to the R10000 only and are not evidence for later parts. No R12000, R14000 or R16000 errata sheet is held here.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register selection](#register-selection), [Control fields](#control-fields), [Events](#events) and [Access encodings and timing](#access-encodings-and-timing); constants in [registers.md](registers.md) |
| reset values | Unknown: the counter, count-enable and interrupt-enable values after reset on the R14000 (the VR10000 manual sets only the Event field to zero, for the R10000 and R12000); would be settled by an R14000 manual or a raw read straight after reset. See [Interrupt, reset and errors](#interrupt-reset-and-errors) |
| bring-up sequence | [Access encodings and timing](#access-encodings-and-timing) (delay before counter initialisation) and [Software expectations: IRIX on the IP35 board](#software-expectations-irix-on-the-ip35-board) |
| interrupts | [Interrupt, reset and errors](#interrupt-reset-and-errors) and [Interrupts](#interrupts) |
| DMA and descriptor formats | Not applicable: CP0 registers only; no bus mastering and no descriptors |
| byte order | Not applicable: 32-bit register values moved with MFC0 and MTC0, so no byte lanes; the miss-address value is a register format, covered under [Counting rules and the R12000 extras](#counting-rules-and-the-r12000-extras) |
| error behaviour | Unknown: whether the R14000 reports an error for reads and writes outside the documented selectors, and whether it has the R12000A syndrome field; would be settled by an R14000 manual or an access test on a part. What the R12000 manual states (event 8, the syndrome field, reserved bits) is under [Interrupt, reset and errors](#interrupt-reset-and-errors) |
| timing and ordering | [Access encodings and timing](#access-encodings-and-timing) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations: IRIX on the IP35 board](#software-expectations-irix-on-the-ip35-board) and [Counter width and overflow](#counter-width-and-overflow) |
| pixel formats and arithmetic | Not applicable: event counters only; the one arithmetic rule is the miss-address bit split under [Counting rules and the R12000 extras](#counting-rules-and-the-r12000-extras) |
| algorithms | [Counting rules and the R12000 extras](#counting-rules-and-the-r12000-extras) (conditional and triggered counting) |
| errata and driver workarounds | [Revision differences](#revision-differences) (R10000 counter errata) and [Software expectations: IRIX on the IP35 board](#software-expectations-irix-on-the-ip35-board); no R12000, R14000 or R16000 errata sheet is held |
| board wiring | Not applicable: the counters have no pin of their own. NEC says the R12000 shares internal IP[7] with Count and Compare; the R14000 connection is not established, see [Interrupts](#interrupts) |

Checklist: complete

## Unknown, and what would settle it

- **Whether the R14000 stores the S and U bits, and the exception-level precedence.** Their use is inferred (see Control fields). Settled by an R14000 processor manual, a control read-back after writing all ones, or a measurement that counts with each enable alone while the processor is at each exception level.
- **R14000 event availability on each of the four pairs.** SGI's table gives numbers, not a pair matrix. Settled by an R14000 manual's event table, or a counting test on a part for each event on each pair.
- **R14000 counter width, wrap and overflow persistence.** The driver and the R12000 manual are the only sources. Settled by the R14000 manual or a counter test that runs past 2^32.
- **R14000 interrupt pin and assertion rules.** The Linux driver does not say. Settled by the R14000 manual's signal description, or an interrupt test on the part with the enable set and clear.
- **Whether the R14000 has the R12000's conditional-count, trigger and L1/L2 fields.** Settled by the R14000 manual.
- **Reset and power-on values.** The R10000 and R12000 manual sets only the Event field to zero on cold reset and calls the rest undefined. No R14000 source is held. Settled by the R14000 manual or a register read taken straight after a reset. A read after firmware or a driver has run is not a reset value.
- **Whether the R14000 and R16000 have the R12000 conditional-count, trigger and miss-address mechanisms, and the R12000A syndrome field.** Settled by an R14000 or R16000 manual, or a counting test on a part.
- **Accepted reads and writes outside the four pairs.** The driver uses only selectors 0 to 7. Other selectors and wider access widths are not established.
- **Physical measurements.** No capture from a real R14000 is in this repository for any field here.

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 3 gaps fixed, 8 hardware-only, 6 model approximations listed below.

- Reset: QEMU zeroes all four controls and counters at reset; the reset values here stay unknown.
- Event availability: QEMU advances a counter only for event 0, and other events hold the written value.
- S bit (bit 2): QEMU stores it and counts supervisor-mode cycles with it on the R14000; neither is established for silicon.
- Conditional count, triggers and L1/L2 select: QEMU drops these bits on write and reads them as zero, so counting is never qualified by them.
- Syndrome field (control 0 bits 31:23): QEMU keeps it as a read-only capture on the R14000; its presence on silicon is unknown.
- Interrupts: QEMU delivers no counter interrupt on the R14000; the pin and assertion rules are unknown.
