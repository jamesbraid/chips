# Hub processor interface

The processor interface (PI) is the Hub block that faces the node's two processors. Its offsets sit
below `0x200000` in the Hub register space, and the second processor's set repeats the first at the
pairing offsets the header gives. The census in [devices/hub/README.md](../hub/README.md) reaches
the interrupt, real-time counter, error and timer registers. The register list with grades is in
[devices/hub_pi/registers-extra.md](registers-extra.md) and [devices/hub/registers.md](../hub/registers.md).
This page covers what the public Linux SN0 processor-interface header adds, and what stays open.

Mapped uncached accesses, the region-present register and the memory configuration word, as the PROMs and IRIX use them: [platforms/decode-mapped-uncached-and-region.md](../../platforms/decode-mapped-uncached-and-region.md).

## Sources

- The public Linux SN0 Hub processor-interface header at tag v4.0 (`arch/mips/include/asm/sn/sn0/hubpi.h`).
  It gives names, offsets, masks and shifts. It gives no access types and no reset values.
- The public OpenBSD IP27 kernel file `sys/arch/sgi/sgi/ip27_machdep.c` at commit
  `2df91d80c104636deeef8124252ddd5951b55fbf`, for the counter rate. This is a software expectation.

## Added from the public header

Registers the census does not reach are in [devices/hub_pi/registers-extra.toml](registers-extra.toml), graded
inferred as a whole because the header gives no access type. Their access is an assumption, stated in
each entry.

- **Protection.** The CPU protection register at offset 0, the protection override at 8 and the
  interrupt-pending protection register at 16. The header names the override and gives no unlock value.
- **Region present** at `0x18` is in the census ([devices/hub/registers.md](../hub/registers.md)), not in the extra list. The header's comment says only "indicates whether region exists". One bit per region, a region being a node or, in coarse mode, eight nodes. IRIX stores the mask of regions holding a probed node ORed with 1 on every node and reads it only to explain a cached bus error. A clear bit makes a cached access to that region fail with an error reply (inferred); its reset value is unknown. The evidence is in [decode-mapped-uncached-and-region.md](../../platforms/decode-mapped-uncached-and-region.md).
- **Reply level** at `0x60`, **non-maskable interrupt to processor B** at `0x78`, and **soft reset**
  at `0x80`. The header's comment says the soft reset goes to both processors.
- **Cross-call pending** set, clear and mask registers at `0xc8` to `0xe8`. Processor B sits eight
  bytes above processor A in each pair.
- **Clock filter control** at `0x168`, next to the real-time clock control register. The header gives no fields.
- **Built-in self-test** registers at `0x200` to `0x230`. The header names them and says nothing of their use.
- **Graphics page, credit, bias and interrupt counter** for each processor, at `0x300` to `0x340`. Each
  processor's set is `0x28` above the other's. The interrupt compare at `0x320` and `0x348` is already in
  devices/hub/registers.toml. The header names the counters and gives no field layout beyond the page enable.
- **Clear-on-read aliases** of error status 0 at `0x438` and `0x458`. The header's comment says a read clears
  the register. The kernel's use of the status 1 alias is recorded in devices/hub/README.md and is not reconciled here.
- **Spool compare, CRB timeout, forced check bits and negative-acknowledge** registers at `0x470` to `0x4b8`.

The layouts the header gives for registers the census names are these:

- **Interrupt cause bits.** The five Hub-driven processor lines report on Cause bits 10 to 14, named
  in the header as the pending bank, the second bank with cross-call, the real-time comparator, the
  profiling comparator and Hub errors. The profiling comparator is bit 13, which is IP5. That matches
  the header's comment calling the profiling line level 5. The mask of all five is `0x7c00`.
- **Real-time clock control** at `0x160`. Use-internal is bit 16. The global clock flag is bit 15 and
  the global clock count is bits 14:8. The maximum count is bits 7:1, and the global clock enable is bit 0.
  The header does not say what the maximum count sets. See the rate section.
- **Cached-alias size.** The register at `0x28` holds a code from 0 to 15. The codes are 0 for no alias,
  then 4 KB at code 1, doubling at each step to 64 MB at code 15. The header gives each name.
- **Processor bus checks** at `0x490`. Six enable bits: error-correction generation (bit 0), data-quality
  generation (bit 1), SysAD parity (bit 2), SysCmd parity (bit 3), SysState parity (bit 4) and data-quality
  checking (bit 5).
- **Negative-acknowledge counters** at `0x4a8` and `0x4b0`. Enable is bit 20, and the count is bits 19:0.
  The compare at `0x4b8` is twenty bits wide.
- **Graphics page enable** is bit 40 of each page register. The header does not give the page address
  bits or the width of the credit fields.

## The real-time counter rate

The counter rate is **established** at 1,250,000 Hz (one count per 800 ns) by the public IRIX source: its clock header fixes
the 800 ns cycle for every Hub clock frequency, the PROM configuration constant is 1250 kHz, and the PROM derives the
divisor as Hub clock over counter rate. The OpenBSD IP27 kernel registers the counter at the same frequency. This is source
evidence, not a hardware measurement. Details and the other clock facts: [real-time counter](../hub/real-time-counter.md).

The census gives a consistent but not independent check. The IP27 kernel stores the counter plus 1250 as the
profiling compare (devices/hub/README.md). At 1.25 MHz that is one millisecond.

That the rate comes from the clock control register on this chip is established for the divisor field (the PROM's set-up
routine computes it from the Hub clock) and the use-internal and enable bits; see the real-time counter page. The Bedrock
layout is not used for any field.

## Graphics credit block

The header names ten registers for the graphics page, credit, bias and interrupt counter, and it names
the page enable bit. It does not say what the credit counter counts, how the bias compares, or when
the interrupt fires. Those statements come from the later chip's header and from the shipped graphics
driver, and neither is read in this import. They are not imported as Hub facts.

To settle them, read the shipped graphics flow code in an installed IRIX image and check the credit
behaviour on a live pipe.

## Interrupt delivery

The census in devices/hub/README.md has the bank-to-level table, the levels the kernel connects and the
dispatcher. This import adds the Cause bit positions above. How a line behaves when its pending bits change, and what the
kernel writes while it services one, is on [interrupt-delivery.md](../hub/interrupt-delivery.md).

## Not imported

- **Reset values and access types from a machine-readable IRIX register table.** That table is not a source
  this repository accepts. Reset values stay unknown, as they are in devices/hub/registers.toml.
- **The second interrupt-modify offset.** An earlier version recorded `0x200090` as the offset a processor with slice bit 1 set uses for the pending-modify register, on the word of a note from another project. No public source states it and it was not re-read from the kernel binaries, so it is removed. The window bases and node shift are now cited to the Linux address headers.
- **The protection override unlock value.** The public header does not give one. It stays unknown here.
- **Stock PROM and IRIX kernel behaviour** drawn from binary analysis done outside this checkout: the
  processor rendezvous, the deliberate bus-error probe, the status-record check and the graphics credit
  sequences. The binaries are not in this checkout, so none of those readings is re-derived here. They
  are leads for the next pass over the shipped images.

## Behaviour notes

Ratings: software expectations from the public IRIX, Linux and OpenBSD sources and shipped binaries unless stated.

- **Lines to the processor.** The Hub drives five of the processor's six external interrupt lines: line 0 (Cause bit 10)
  follows any unmasked bit of pending bank 0, line 1 (bit 11) bank 1 and the cross-call sources, line 2 (bit 12) the
  real-time comparator, line 3 (bit 13) the profiling comparator, line 4 (bit 14) the Hub error-pending register gated by
  the processor's error mask. Line 5 is the processor's own count and compare. All five are level-triggered: they follow
  pending and mask state and drop when software clears the last visible pending bit. Stated identically by the IRIX header
  and by Linux's and OpenBSD's setup code (software expectation as a software expectation).
- **Device to Hub path.** A device raises a level at a Bridge; the Bridge writes the crosstalk view of the interrupt-modify
  register (bit 47 set, destination node at bit 38, offset `0x0180_0090`); the write sets pending bit `n` when it carries
  bit 8 and clears it without. Linux and OpenBSD compute the same constant independently. That a write to the register does
  nothing else is not stated.
- **Masked service.** OpenBSD's handler reads the pending bank and mask, writes the mask back with every pending bit removed,
  services them and restores the mask; Linux does the same to stop recursion. A model that ignores mask writes while an
  interrupt is in service breaks both.
- **Boot state.** OpenBSD writes zero to all four mask registers early and then reads both pending registers; Linux builds up
  from zero. A zero reset of the masks agrees with both (inferred). Linux then sets the I/O interface's crosstalk timeouts,
  enables the counter interrupt for both processors, disables profiling, zeroes the counter and clears both counter-pending
  bits; every one of those must accept a write with no unlock.
- **A compare written at or behind the counter waits for the wrap.** The IRIX 6.5.30 miniroot quiesces a secondary
  processor's ticks by writing the compare to zero while the counter is high, and depends on the silence that follows;
  a model that fires a passed compare at once storms both processors. Real machines boot this IRIX, so the hardware lets a
  passed compare wait for the wrap. Rating: software expectation, inferred from guest dependence, reproduced in two
  configurations; not a hardware measurement.
- **Present and enabled registers.** CPU present (`0x40`, `0x48`) and enable (`0x50`, `0x58`) are read in one place in
  Linux's IP27 code (bit 0 of each, printed). Present is hardware-sensed state that no firmware writes, so it must report
  the node's real population. The 6.156 IP27 PROM never stores a nonzero value to an enable register and IRIX 6.5.30
  only reads them; the PROM can disable a processor by clearing its enable (published power-on diagnostics manual
  108-0161-002, section 2.1.1). Inferred: hardware presents the enable set at reset for a populated processor.
  Unknown: whether a strap or the module controller sets it, and the reset value; settled by a Hub specification or a read
  before any firmware write.
- **Error handling in Linux.** Its bus-error setup clears the error-pending bits for the faulting processor, zeroes that
  processor's error mask, spool address and spool size (disabling spooling) before printing.
- **Where the rate comes from.** See [The real-time counter rate](#the-real-time-counter-rate).

## Errata, byte order, revisions and wiring

- Errata: no PI erratum is published; the revision-gated kernel workaround writes a memory-controller register
  ([hub README, errata](../hub/README.md#errata-and-driver-workarounds)).
- Byte order: all registers are 64 bits; no byte-order behaviour is stated. Unknown for narrower accesses; would be settled
  by a Hub specification.
- Revisions: see [Revision differences](../hub/README.md#revision-differences); no PI-specific difference is known.
- Board wiring: the five processor interrupt lines above; Bridge pin levels are in
  [interrupt-delivery.md](../hub/interrupt-delivery.md#carrier-bridges-which-levels-and-how-intb-reaches-the-bridge).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers-extra.md](registers-extra.md#registers) and [Hub register inventory](../hub/README.md#pi-processor-interface) |
| reset values | Unknown: the header gives none for the registers it adds; the census registers carry the IRIX register description's values in [the Hub register reference](../hub/registers.md); settled by a Hub specification or a read of each register on a live Hub before firmware writes it |
| bring-up sequence | [Behaviour notes](#behaviour-notes) (boot state) and the [Hub access sequences](../hub/README.md#access-sequences-established-unless-marked) |
| interrupts | [Behaviour notes](#behaviour-notes) and [interrupt-delivery.md](../hub/interrupt-delivery.md) |
| DMA and descriptor formats | Not applicable: the interface forwards processor requests and holds interrupt, timer and error state; it has no DMA engine |
| byte order | [Errata, byte order, revisions and wiring](#errata-byte-order-revisions-and-wiring) |
| error behaviour | [Hub error and interrupt handling](../hub/README.md#error-and-interrupt-handling-established-unless-marked) |
| timing and ordering | [real-time-counter.md](../hub/real-time-counter.md) and [Behaviour notes](#behaviour-notes) (compare behind the counter) |
| revision differences | [Hub revision differences](../hub/README.md#revision-differences) |
| software expectations | [Behaviour notes](#behaviour-notes) |
| pixel formats and arithmetic | Not applicable: the graphics registers are flow-control credits and counters ([Graphics credit block](#graphics-credit-block)), not pixel data |
| algorithms | Not applicable: no hash, CRC or filter; the counter and compares are in [real-time-counter.md](../hub/real-time-counter.md) |
| errata and driver workarounds | [Errata, byte order, revisions and wiring](#errata-byte-order-revisions-and-wiring) |
| board wiring | [Errata, byte order, revisions and wiring](#errata-byte-order-revisions-and-wiring) |

Checklist: complete

## Open

- **Reset values** of every processor interface register: unknown. A read of each register on a live
  Hub before firmware writes it would settle them, or a Hub specification.
- **Graphics credit semantics** and the page address field: see the graphics section.
- **Sense of the interrupt-modify write.** Settled: bit 8 set posts the level and bit 8 clear removes it, from the public IRIX
  source (send is `0x100 | level`, clear is the bare level) and the PROM's paired set and clear stores. See
  [interrupt-delivery.md](../hub/interrupt-delivery.md).
- **Access types** of every register in [devices/hub_pi/registers-extra.toml](registers-extra.toml): assumed in
  each entry, unknown until a live read or a specification.
