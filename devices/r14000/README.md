# R14000

This page covers the MIPS R14000 processor as the public sources describe it: the identity word, the Config register's reset and write rules, the big-endian narrow store lanes, the partial LWR result, and what is unknown. The R14000 is the processor in the Origin 300 and Fuel systems. The constants for the Config fields are in [devices/r10000_config/registers.toml](../r10000_config/registers.toml), generated to [devices/r10000_config/registers.md](../r10000_config/registers.md). The identity word is in [devices/r10000_identity/README.md](../r10000_identity/README.md), the performance counters in [devices/r14000_perf_counters/README.md](../r14000_perf_counters/README.md).

Also searched as: R14000, R14000A, R14K, MIPS R14000 revision 2.4, revision 2.3, f24, f23, Origin 300 CPU, Fuel CPU, IP35 processor, Octane R14000, 500 MHz R14000, 600 MHz R14000, 0x0f24, 0x0f23, CP1 FIR 0x0900, Config word 0x549aa985.

No R14000 processor manual was read for this page. The published manuals cover the R10000 and R12000 members of the family, not the R14000. So each fact below is one of two things. Either a manual states it for a part the R14000 is not, and the page says the R14000 use is inferred, or the fact is about the R14000 itself and comes from a public driver.

## Sources and grades

- NEC, *VR10000 Series 64-/32-bit Microprocessor User's Manual*, fourth edition, March 2001, U10278EJ4V0UM00. Its preface says the R12000 in the manual stands for the VR12000, VR12000A and VR12000L, so its processor scope is the R10000 and the R12000 family. Cited below as "the VR10000 manual".
- NEC, *VR5000, VR10000 64-Bit Microprocessor Instruction User's Manual*, first edition, August 2000, U12754EJ1V0UMJ1. Cited below as "the instruction manual".
- Linux 6.6 processor identity and cache-setup files, cited in [devices/r10000_identity/README.md](../r10000_identity/README.md).

Established means the cited manual states the fact for the processor it names. Inferred means the fact is applied to the R14000 from the family, or it is a reasoned reading the manual does not state in those words. Unknown means the fact is not settled. Unknown items are listed at the end with what would settle them.

## Config register

The Config layout is the one the VR10000 manual gives for the R10000 and R12000 columns of its field table. Its constants are in [devices/r10000_config/registers.toml](../r10000_config/registers.toml). The R14000 use of that layout is inferred.

- **Reset load.** A power-on or cold reset takes Config bits 24:0 from the mode word. The manual says so in the Config register section (printed page 230). Established for the R10000 and R12000. Inferred for the R14000.
- **Hardwired fields.** The primary cache size fields, IC at bits 31:29 and DC at bits 28:26, are hardwired to binary 011, which is 32 Kbytes. The reserved fields read as zero. Established for the R10000 and R12000 (printed page 230). Inferred for the R14000.
- **Bit 24.** On the R12000 this bit is the delayed speculative dirty mode bit, DSD. The manual makes it read-only and settable only at boot. Established for the R12000 (printed page 182, footnote to Table 8-1, and page 230). On the R10000 the bit is reserved. Whether the R14000 has the bit is unknown. All 29 words of the IP35 PROM's speed table clear bit 24 and the flash tool never writes it, so no shipped configuration drives it on an R14000 or R16000 board (established); that does not show the bit absent.
- **Bit 23.** The VR10000 manual lists bits 23 and 22 as reserved on the R12000 (Table 8-1, printed p. 181). The IP35 PROM and flash tool call bit 23 DDR: the speed table sets it in every row at 500 MHz and above except two 600 MHz rows (13 and 14), and clears it at 400 MHz and below. The PROM's configuration-entry builder takes the secondary-cache clock as half the CPU clock when the implementation byte is `0x0f`, bit 23 is set and SCClkDiv is 1 to 4, and as twice the CPU clock over SCClkDiv plus 1 otherwise. Established (PROM 6.210, `0x1fc53e88` to `0x1fc53f9c`). What the bit does inside an R14000 is unknown; settled by an R14000 manual.
- **Secondary-cache fields.** Bits 18:16 (SS) and bit 13 (SB) are in [devices/r10000_identity/README.md](../r10000_identity/README.md), with the Linux reading of them.
- **Write rule.** The manual names bit 24 as read-only and the hardwired fields as fixed. It gives no full write mask for the other fields. So the set of bits that software may change after reset is not established for any family member, the R14000 included.
- **Soft reset.** A soft reset does not reinitialize the general purpose, CP0 and CP1 registers, or the primary and secondary caches. The manual gives this in its soft reset section (printed page 179). Established for the R10000 and R12000. Inferred for the R14000. A soft reset is a different entry from a cold reset, so a cold reset value does not settle this.

## Uncached narrow stores, big-endian

For uncached stores of one byte or one halfword, the valid SysAD lanes depend on the address and on the MemEnd mode bit, which is Config bit 15. With MemEnd set, the byte or halfword is placed at its big-endian lane. The manual gives the data-cycle lane rule only as a worked example at address offset 1, in its system interface encoding (printed page 120). The instruction manual gives the Store Byte and Store Halfword pseudocode, which takes the low 8 or 16 bits of the source register. Combining the two gives this table, for big-endian mode.

| Address modulo 8 | SB valid lane | SH valid lanes |
|---:|---:|---|
| 0 | 63:56 | 63:48 |
| 1 | 55:48 | unaligned, not a valid halfword access |
| 2 | 47:40 | 47:32 |
| 3 | 39:32 | unaligned |
| 4 | 31:24 | 31:16 |
| 5 | 23:16 | unaligned |
| 6 | 15:8 | 15:0 |
| 7 | 7:0 | unaligned |

The SB lane carries the source register's bits 7:0. The SH lanes carry bits 15:8 and then 7:0. The VR10000 manual states the lane rule only through its one example, a byte at address modulo 8 equal to 1 (lane 55:48 big endian, 15:8 little endian, printed page 120). The data-cycle encoding text (R10000 manual p. 104, VR10000 manual p. 120) gives no lane table, so that example is the whole of what either manual states. The other rows extend that example by the lane-per-byte pattern, so they are inferred for the R10000 and R12000, and again inferred for the R14000. No R14000 bus capture was checked.

## Partial LWR in 64-bit mode

LWR loads the high part of an unaligned word. When the word's sign bit (bit 31) is not among the loaded bytes, the manual leaves bits 63:32 implementation specific. Those bits are either unchanged or take the value of the unloaded bit 31 (instruction manual, LWR section and Table 1-36, printed page 126). In big-endian mode this happens at address offsets 0 to 2. In little-endian mode it happens at offsets 1 to 3.

The manual permits both results and names neither as the R14000's. Established that the manual permits both. The R14000 choice is unknown.

## Config words at 500 and 600 MHz in the IP35 PROM

The IP35 PROM 6.210 speed table ([the table](../../software/firmware/ip35/ip35-prom-cpu-config-table.md), read in full, offset `0x152020`) holds these 500 and 600 MHz words. Bits 24:0 are the mode bits the processor latches at reset, and the PROM's early check writes the flashed word to Config and compares the readback (`0x1fc006ac` to `0x1fc006f4`: bits 15:0, then bits 24:16, so the clock-divisor fields are inside the compare, and a mismatch disables the processor). Nothing in the table names the processor type, so tying a row to the R14000 rests on the clock, cache size and printed tap: **inferred**. The table rows (500 and 600 MHz words at the listed row numbers), the flash-header word at payload offset `0x64`, the Config write and compare addresses and the configuration-entry builder range were re-read on 2026-12-17 in the PROM payload (segment sha256 `554924380189a03a...`, image `ip35prom.img` sha256 `d74b4b7ef9c11c66...`).

| Clock, L2 | Row | Word | Bits 24:0 | Tap |
| --- | --- | --- | --- | --- |
| 500 MHz, 8 MiB | 3 | `0x549ca985` | `0x009ca985` | `0xa` |
| 500 MHz, 2 MiB | 7 and 9 | `0x549aa985` | `0x009aa985` | `0xa` |
| 600 MHz, 8 MiB | 8 | `0x549cab85` | `0x009cab85` | `0xa` |
| 600 MHz, 4 MiB | 12 and 23 | `0x549bab85` | `0x009bab85` | `0xa` |

These are firmware table values, not values read from a part.

## What the R14000 and R16000 inherit from the R10000 and R12000 (inferred)

No manual for the R14000 or R16000 is held, so two behaviours rest on lineage alone and are **inferred**, not established:

- **Uncached stores to an unanswered address.** The R12000 manual (p. 73) places uncached stores in the outgoing buffer, and its system-interface
  chapter (p. 316) lets the external agent complete a read or an upgrade with an error but names no error completion for the write request. So a store to an address
  that answers nothing completes at the processor, and a load from it takes a data bus error. The same reading is carried to the R14000 and R16000 because no
  document held states a change; it is shared lineage, not a measurement.
- **CACHE operations and the primary-tag clear.** The cache instruction set, the secondary tag mask and the primary-tag clear sequence that IRIX and the PROM use are the
  R10000 family's. They are carried to the R14000 and R16000 on the same footing: the shipped IP35 software runs the same sequence on every part and no source
  names a difference. Settled by an R14000 or R16000 manual, or a tag read after a clear on hardware.

## Part identity

- Implementation byte `0x0f` is shared with the R16000; Linux calls the part an R14000 when the major revision is two or less. Established (Linux driver). See [the identity page](../r10000_identity/README.md#identity-word-cp0-prid) for the print rule and every raw word.
- Printed revisions: 1.4 on the one Origin 2000 listing (raw `0x0f14` in two Linux Oops prints), 2.3 on the 500 MHz Fuel and the Octane 550 MHz module, 2.4 on the 600 MHz Fuel (one OpenBSD print), the Origin 300 and the Octane 500 and 600 MHz modules. The Octane 2.4 part prints raw `0x00000f24` in a 2019 Linux posting. The printed revisions are established as printed text. The raw words `0x00000f14` and `0x00000f24` come from second-hand posts that were not re-read, so they are inferred (the identity page holds the grading); the raw word for 2.3 is inferred too. [The identity page](../r10000_identity/README.md#prid-words-by-part-as-the-printed-revisions-imply-them-inferred) holds the matrix.
- SGI sold the Fuel's 500 MHz part (launch press release) and the Octane's 550 and 600 MHz modules as R14000A. Software cannot tell an R14000A from an R14000: the shipped IRIX and PROM images contain no such name and treat every implementation `0x0f` part alike. Established for the marketing words (a press release and module table); the absence of an A name in the images is established.

## Instruction set, TLB and caches

- The processor presents the MIPS IV instruction set, 64 TLB entries, an FPU, LL/SC, watch support and performance counters. These are requirements read from the public Linux probe: established, not a register read. They do not establish that the R10000 and R14000 share every exception behaviour, reserved field, cache operation or register mask.
- Primary instruction cache 32 KiB, two-way, 64-byte lines; primary data cache 32 KiB, two-way, 32-byte lines; unified secondary cache two-way and inclusive, 2 MiB on the Origin 300 and Fuel 500 MHz parts. Inclusion is inferred for the R14000: the R10000 manual makes each primary cache a subset of the secondary, and Linux treats the R14000 secondary cache as inclusive (`c-r4k.c`, lines 376 to 392). The capacities and associativities are observed on an Origin 300; the primary line sizes are repeated measurements of the same revision 2.4 part on an Octane. No evidence shows the primary line sizes vary by board or clock.
- A 128-byte secondary line has been observed on an Octane R14000 (Linux print of 2048 kB, 2-way, 128-byte line). Whether that organisation belongs to the processor interface or to the Octane's external cache was not established, so a 128-byte line on an Origin 300 is the R12000A rule carried over: inferred.
- Secondary-cache sizes seen with the R14000: 2 MB at 500 MHz and 4 MB at 600 MHz (Origin 300, Fuel, Octane), 8 MB at 500 MHz in an Origin 2000. The size is a board population, not a part property. Established (printed `hinv` lines).

## CP1 identity

CP1 control register 0 reads `0x00000900` on two R14000 revision 2.4 processors of an Octane, in a Linux 4.18.20 boot print whose wording and format match the upstream path that prints the unmodified word. The exact kernel source is not retained, so this holds for that part and kernel print path only, and is not an Origin 300 read. The OpenBSD 4.6 report of FPU revision 7.5 on an Origin 300 does not conflict: OpenBSD read it from a firmware configuration record and copied the displayed FPU type from the CPU type; it did not read CP1 control register 0. IRIX's printed FPU revision (2.4 on an Origin 300) is likewise the PRId copied, not the raw word. Neither number may be reconstructed into a raw FIR value (for example `0x00000f75` is wrong). Established for the Octane part; inferred for other revisions.

## Reset values

- Config bits 24:0 load from the boot mode word at power-on or cold reset (see the Config section above); IC and DC read 3; reserved bits read zero. Established for the R10000 and R12000, inferred for the R14000.
- A cold reset also sets Random to 63, Wired and FrameMask to zero, Status.ERL and BEV, clears TS, SR and the CacheErr EW bit, and clears pending cache errors and interrupts; every other register is undefined until written. Established for the R10000 (R10000 manual printed pp. 336 to 337), inferred for the R14000.
- Count and Compare are not in that list, so they too are undefined until written: established for the R10000, inferred for the R14000. What a real R14000 holds in them after reset is unknown; settled by a read of both straight after reset on a part.
- The performance control Event field is set to zero by a cold reset and branch-prediction bits are cleared; the counters, enable bits and interrupt enable are not listed, so they are undefined. Established for the R10000 and R12000 (NEC UM4 p. 306, the cold-reset list), inferred for the R14000; [the counters page](../r14000_perf_counters/README.md#interrupt-reset-and-errors) has the detail. Public software writes the controls to zero before use. Whether the Diagnostic register has a defined reset value is not stated.

## Bring-up

- The IP35 PROM loads a reference word from the node's boot flash header (the packaged 6.210 image carries `0x5219a785` at header offset `0x64`: 400 MHz, 1 MiB, EC 3, SS 1), writes it to Config, reads Config back and compares the low 16 bits and then bits 24:16 against it. A mismatch disables the processor: the PROM branches into a compiled routine that dereferences `gp` while it is still zero, takes an unrecovered TLB-load fault, and no processor completes initialisation (seen on a stock-PROM emulator run, not on hardware). Mixing the 400 MHz 1 MiB word `0x0019a785` with the 500 MHz 2 MiB word `0x009aa985` fails both compares: the low halves differ in EC (3 against 4) and bits 24:16 differ in SS (1 against 2). Established (read from the PROM). The reference word and the mode word the board drives at reset must agree for the part and clock fitted; the table below lists the words the PROM's speed table holds.
- Secondary processors take no separate start path in the PROM: they run the same code and wait on the master's release, and IRIX later launches them through the PROM's launch routine ([multiprocessor start](../../software/firmware/ip35/prom-multiprocessor-start.md)). Established for the PROM code.
- After Config, the PROM runs the R10000-family cache set-up (primary and secondary index-invalidate loops) that every part uses. Established. The secondary-cache index writes carry check bits ([secondary-cache ECC page](../r10000_secondary_cache_ecc/README.md)).

## Interrupts

The interrupt model is the R10000's: Cause IP[1:0] are the two software interrupts, IP[6:2] are five hardware interrupts that the external agent sets by writing a 5-bit value (SysAD[4:0]) with per-bit write enables (SysAD[20:16]) over the system interface, and IP[7] is an internal timer interrupt set when Count equals Compare or when a performance counter overflows. A non-maskable interrupt comes in on SysNMI*. Established for the R10000 (R10000 manual chapter 6, Figure 6-5, and the Cause register section), inferred for the R14000. Because IP[7] is shared, software polls each source. A Compare write clears the timer source ("reset whenever the Compare register is written", R10000 manual section 14.8), but IP[7] stays set while a counter overflow is still pending (NEC UM4 p. 325, the interrupt servicing text), so the two statements describe one rule: a Compare write clears only the timer's contribution. The timer cannot be disabled without disabling the counter interrupt (R10000 manual, Cause register section; the R12000 has four counters, NEC UM4 pp. 238, 247, 250). The performance-counter overflow route is on [the counters page](../r14000_perf_counters/README.md#interrupts).

## Error behaviour

- Cache errors, correctable-error signalling and the secondary ECC rules are on [the secondary-cache ECC page](../r10000_secondary_cache_ecc/README.md), inferred unchanged for the R14000.
- A Cache Error sets Status.ERL, writes ErrorEPC, takes the uncached cache-error vector and ignores a second Cache Error while ERL is set; inferred from the R10000 and R12000 manuals.
- Soft Reset and NMI set Status.SR, differ in the NMI bit, clear TS, set ERL and BEV and write ErrorEPC; a Soft Reset keeps Config and the CP0 registers. Established for the R10000 and R12000 (NEC UM4 pp. 307 to 309), inferred for the R14000.
- An exception between LL and SC makes the SC fail (NEC UM4 p. 46). The R10000 manual lists other link-breaking events (an intervening load, store, SYNC, CACHE or PREF, and external intervention on the linked block). Inferred for the R14000.
- Uncached stores to an address nothing answers complete at the processor; a load from it takes a data bus error. Inferred (see the lineage section above).
- Reserved bits and side effects not named by the manual remain unknown (see below).

## Floating-point arithmetic

Nothing in a held document describes R14000 floating-point arithmetic. The R12000 rules (denormal and quiet-NaN inputs flushed when FCSR.FS is set, conversion traps) are the nearest source and are carried over as inferred; see [the R12000 page](../r12000a_variant/README.md#floating-point-arithmetic) and [the FPU page](../r10000_fpu/README.md). Unknown for the R14000 itself, settled by an R14000 manual or register tests on a part.

## Timing and ordering

- A model of the R14000 should tick Count every other processor clock and assert IP7 when Count equals Compare. The rating is established for the rate and inferred for the R14000 itself. The R10000 manual's text says Count ticks every other PClk cycle while its figure caption says every processor cycle (R10000 manual p. 244), and the NEC manual repeats both (p. 218), so no manual settles the rate for any family member. IRIX on the Octane calibrates the processor clock by counting Count ticks against a timer and doubling the result, so its code expects half rate, and so does the IRIX source for the IP27 board (it doubles a Count rate measured against the Hub real-time clock and accepts the result only within 2 MHz of the configured CPU speed); Linux's O2 start-up doubles too. All three are software expectations for R10000-family parts, the R14000 included on the Octane. Which statement matches silicon is unknown; settled by reading Count against a known clock on a part.
- Branch-likely instructions are always predicted taken, so their delay-slot instruction is always speculatively executed; uncached accesses are never speculative, but cached loads and stores and instruction fetches are, and a speculated store that misses refills the line dirty. Established for the R10000 (UM v1.1 errata, notes to pages 14 and 21 of that edition), inferred for the R14000. This is why non-coherent cached DMA needs care with the xkphys window.
- Performance counters count two cycles after the event on the R12000 family (NEC UM4 p. 238); software needs a delay instruction between a control write and the first counter write. This is the rule a model of the R14000 should follow: inferred for the R14000, established for the R12000.

## Revision differences

- R14000 against the R12000A: no manual states any difference, so every behaviour not covered by an observation (identity prints, cache sizes, the Octane CP1 word, Linux's four counter pairs) is the R12000A text applied by lineage: inferred. An R14000 manual would settle it.
- R14000 against the R16000: share implementation `0x0f`; the revision split is on [the identity page](../r10000_identity/README.md). The R16000 page records its own prints.
- Revisions seen: 1.4, 2.3, 2.4. What changed between them is not documented.

## Software expectations

- IRIX on IP27 and IP35 reads the secondary-cache syndrome from performance control 0 bits 31:23 on every implementation `0x0f` part. Established; the field's presence on the R14000 is inferred only from this ([the R12000A page](../r12000a_variant/README.md#software-expectations)). The IRIX 6.5.7 source for the IP27 board tests only for an R12000 of major revision 3 (the `0xe3x` word) before it reads the field, so the implementation-`0x0f` arm comes from the 6.5.30 binaries alone; the source cannot confirm it. Settled by an R14000 manual, or by a control 0 read on a part after a secondary-cache error is injected.
- Linux sets the Diagnostic register's global-history bit (bit 26) for the R12000 and R14000 by read-modify-write and gives the R14000 four performance counters. Established.
- IRIX describes one performance-counter set for the R12000 and R14000.

## Errata and workarounds

No R14000 errata list is held (title and part-number searches of the Library found none, repeated on 2026-12-17; the Library holds no R14000 or R16000 manual under either name). Settled by an R14000 errata or specification-update sheet with its document number. The R10000 errata through revision 2.5 apply to the R10000 only. The Diagnostic read-modify-write above is the one workaround Linux applies to the part.

## Board wiring

The processor's boot mode word comes from the board: the Origin 300's 500 MHz and 600 MHz words are in the table above, no Fuel word is held (the nearest is the Origin 300's 500 MHz row, `0x009aa985`, Config readback `0x6c9aa985`, a table value and not a Fuel measurement), and the Octane takes its word from the processor module. The packaged 6.210 image's own reference word `0x5219a785` (Config readback `0x6c19a785`) is a 400 MHz, 1 MiB profile. Physical reset inputs of a 500 MHz Origin 300, of the 600 MHz Origin 300 and Origin 350 boards, and of every Fuel are not held (see the unknowns).

## Unknown, and what would settle it

- **R14000 Config write mask.** The VR10000 manual gives the read-only bit and the hardwired fields, and no full write mask. Settled by an R14000 processor manual, or by a write test on a part that writes each field and reads it back after a cold reset.
- **Whether the R14000 has Config bit 24 as DSD.** Settled by an R14000 processor manual, or a boot-mode test on a part.
- **Soft reset preservation on the R14000.** The manual's rule is for the R10000 and R12000. Whether the R14000 keeps WatchLo across a soft reset is also unknown. Settled by an R14000 manual, or by reading the Config and CP0 registers after a soft reset (not after a cold reset) on a part.
- **R14000 narrow big-endian store lanes.** The table above is the family rule. Settled by an R14000 manual, or a bus capture of an uncached byte or halfword store on a part with MemEnd set.
- **R14000 partial LWR upper word.** The manual permits both results. Settled by an R14000 manual's instruction description, or a register test on a part that loads a partial word with bit 31 clear and reads bits 63:32 before and after.

- **Reserved bits and side effects** that the VR10000 manual does not name for any family member. Settled by an R14000 manual or write-and-readback tests.
- **Power-on and reset values of the four performance controls and counters beyond the Event field.** The Event field resets to zero for the R10000 and R12000 (inferred for the R14000). Settled by a read before any write after power-on, on a part.
- **R14000-specific cache diagnostics, error injection and CacheErr differences.** Settled by an R14000 manual or a CacheErr capture after a known fault.
- **The reset mode word of a 600 MHz Origin 300 or an Origin 350.** No `flash` or `ip27conf` dump from either has been found posted anywhere searched. Settled by such a dump.
- **How the processor itself resets and latches its mode word in a multiprocessor node.** The PROM side is read: no PROM store starts the other processors, all fitted ones leave reset together and run the same PROM, and the lowest present one is elected master ([multiprocessor start](../../software/firmware/ip35/prom-multiprocessor-start.md), established for the stores, inferred that they leave reset on the same clock). What drives each processor's mode word and reset input on the board is not recorded. Settled by a processor reset specification or a board schematic.
- **Origin 300 diagnostics.** The public Origin 300 inventory names `scct`, `nmem` and `System_Level_Test` (IP45 standalone diagnostics) and `scantest`, `slit` and `scan_speedo2` (processor-to-cache and selected scan checks); their processor, memory, coherency and pass criteria are not extracted. Settled by the diagnostics' source or binaries.
- **Fuel reset word.** No Fuel word is held; the nearest is the Origin 300's 500 MHz table row. Settled by a Fuel `flash` dump.
- **Which R12000 revision and cache size an Origin 3000 C-brick carries in production.** The closure record names the R12000 360 MHz and R12000A 400 MHz without cache sizes; the listed IP35 PIMM parts (`030-1616-002`, R12000 400 MHz 8 MB; `030-1734-002`, R14000 600 MHz 8 MB) name no 360 MHz variant. Settled by a product boot inventory naming processor revision and PIMM identity, or an Origin 3000 configuration guide.
- **R14000 raw PRId, FIR and Config reads** from an Origin 300 or Fuel. The Origin 300 PROM banner prints `f24` (community captures of three machines, secondhand; [identity page](../r10000_identity/README.md)), which is the PRId low halfword if the PROM prints a CP0 read as [the R16000 page](../r16000/README.md#identity-word-and-printed-revisions) shows for PROM 6.210. No FIR or Config print exists: the Linux and NetBSD trees held here carry no IP35 board port, so no kernel boot line of theirs prints them. Settled by a PROM or diagnostic print of CP1 control register 0 and Config on an Origin 300 or Fuel.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Config register](#config-register) and [Part identity](#part-identity); constants in [devices/r10000_config/registers.md](../r10000_config/registers.md) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up](#bring-up) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | Not applicable: a processor core; its system-interface requests are not DMA and carry no descriptors |
| byte order | [Uncached narrow stores, big-endian](#uncached-narrow-stores-big-endian) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | [Floating-point arithmetic](#floating-point-arithmetic) |
| algorithms | [Secondary-cache check bits](../r10000_secondary_cache_ecc/README.md#check-bits-for-the-secondary-data-array) |
| errata and driver workarounds | [Errata and workarounds](#errata-and-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 4 gaps fixed, 5 hardware-only, 16 model approximations listed below.

- Count advances every other processor clock; the page leaves the rate unknown.
- No counter-overflow interrupt on IP7 for the R14000; the page's interrupt text allows one (inferred).
- Performance counters update at once, with no two-cycle delay; the page says that delay is the rule to model (inferred).
- Only event 0 (Cycles) counts; other events hold their value. Event semantics on the R14000 are unknown.
- Partial LWR in big-endian 64-bit mode keeps the old upper half; the page leaves the choice unknown.
- Soft Reset clears WatchLo; the page says a soft reset keeps the CP0 registers (inferred).
- Secondary-cache check bits are never generated or checked, and no Cache Error is posted; the page carries the error rules as inferred.
- The secondary-cache syndrome (performance control 0, bits 31:23) reads zero outside tests; the page says IRIX reads it on this part.
- Floating point uses the R12000 input and result rules, with NaN and infinity traps in place of Invalid; the page leaves R14000 arithmetic unknown.
- FS-set flushing of input denormals and quiet NaNs is not modelled; the page carries the R12000 rule over as inferred.
- Without a reset-mode word the R14000 keeps a 2 MiB fallback cache; the page says the board words for Fuel and the 600 MHz Origin 300 are unknown.
- Config bit 24 is a plain mode bit with no delayed-speculative-dirty behaviour; the page leaves whether the R14000 has DSD unknown.
- Byte order follows the machine's big-endian property, not Config bit 15 from the word; the page ties narrow store lanes to MemEnd.
- Count reads 1 and Compare reads 0 after reset; the page calls both undefined.
- Caches read zero after reset; the page does not state cache contents after a cold reset.
- CP1 control register 0 reads 0x900 on Origin 300 and Fuel: the QEMU manual page says no raw FIR has been read on any R14000, while this page reads one on an Octane (second-hand). Partial: whether the 2019 Octane FIR print is genuine, since that posting was not re-read.
