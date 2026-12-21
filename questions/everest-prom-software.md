# Everest IO4 PROM monitor 4.21 and the CPU boards: what the reading left open

Question. What did the reading of the three 4.21 monitor builds (IP19, IP21, IP25), the CPU PROM source and the shipped headers leave
unsettled? The settled parts are on [the Everest PROM software page](../software/firmware/io4/prom-software.md),
[the CPU board page](../platforms/everest/cpu-board.md), [the address map](../platforms/everest/address-map.md),
[the memory page](../platforms/everest/memory.md) and [the IO4 page](../platforms/everest/io4.md); the container is described in
[everest-prom-payloads.md](../software/firmware/io4/cpu-prom-payloads.md).

Status: **unknown** for everything below. The CPU boards' own reset PROMs are not held as shipped images; the answers on the CPU board page rest
on the 6.5.7 source, so each entry that depends on a real board's PROM says so.

- **Does a real board's CPU PROM match the 6.5.7 source?** Route: a dump of an IP19 (27C010-class) or IP25 (27C2048-class) reset PROM.
- **The reset logic behind the byte order.** What clocks IP19's EAROM byte 0 (bit 2, mode stream) or IP25's mode block at `0x1fc00400` into the
  CPU, and why the built IP25 images hold the mode word byte-reversed against the source constant. Route: board schematics or PAL listing; no
  hardware test is proposed.
- **A little-endian CPU PROM and flash first stage.** Whether an IP19 PROM built little-endian runs, how an EPC flash halfword read looks to a
  little-endian CPU, and what a little-endian entry segment must look like. Route: a little-endian build of the CPU PROM source and its first
  flash read in a model.
- **The IO4 endian register's polarity.** Slot-block `+0x70`: the CPU PROM, the POD dump and the MC3 register say 1 is big-endian; the
  IO4 monitor stores the opposite. Route: the IA documentation or one trace.
- **The cached and uncached decode of `0x10000000`-`0x1fffffff`.** Whether a cached store there reaches RAM that an uncached one shadows.
  Route: the CC data sheet, or a trace of a cached access against the `0xf_f000_0000` alias.
- **Overlapping seeded descriptors.** The free range from `0x4000` to `0x1600000` contains the firmware entry at `0x1580000`; whether a later
  pass splits it. Route: read the list walkers after the seed (IP19 callers of `0x8181c208` and `0x8181c324`), or a capture of the descriptor dump.
- **Why IP21 starts free memory at `0x6000`.** Two pages `0x4000` to `0x5fff` are not described on IP21. Route: IP21 users of those pages.
- **Why IP25 keeps the CPU-local block at `0x18000000`** while its small I/O windows moved to `0x4_0000_0000`; the header comment about remapped
  CC registers is carried over from IP21. Route: the CC data sheet.
- **CC, IA and ID register bits.** The fields of the interrupt-mask and interrupt-vector registers, the IA read bug that the kernel serialises, the ID
  chips (no register of their own), and every CC register no software names. Route: the IA and CC documentation.
- **S1, SCIP, WD33C95A and F-chip behaviour.** Register fields and the control-store sequencer contents; the F chip's FIFO page presentation to a
  host. Route: the WD33C95A data sheet (searched in the Library by chip name and number: none held) and the S1 specification the header cites
  ("rev 1.3").
- **EPC Ethernet and parallel port bits.** The SEEQ EDLC command and status fields and the parallel-port control semantics beyond the header's names.
- **The flash part.** The part number behind the Intel-command-set byte-wide chips and whether both banks are always populated.
- **The FCI master ID of an InfiniteReality pipe** (`0x30` or `0x31` inferred) and what HIP1A and HIP1B distinguish.
- **MC3 asymmetric size codes** (`4` and `6`) and the IP21 and IP25 copies of the bank-placement code.
- **Graphics adapter.** How the monitor finds the RealityEngine2 board and loads its microcode (the strings name a GR2 HQ and GE microcode
  loader; the adapter is the FCI master `0x20`).
- **Private ARC vector.** The 13 slot roles and slot 34 of the firmware vector. The IP21 and IP25 SPB's 16-bit field at `+0x10`.
- **Differences not compared.** The IP21 and IP25 diagnostics, cache code and command set were not compared function by function.
