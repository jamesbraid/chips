# Hub interrupt delivery: pending, mask, modify, and what a take does

Also searched as: PI_INT_PEND0, PI_INT_PEND1, PI_INT_MASK0_A/B, PI_INT_MASK1_A/B, PI_INT_PEND_MOD, HUB_INT_MODIFY (offset
`0x90`), INT_PEND bit 14, level, IP2, Cause bit 10, held Bridge INTx, "does the pending bit clear when taken", "is the
interrupt masked while the handler runs", carrier Bridge levels, INTB routing.

How the Hub turns pending bits into processor interrupts, what IRIX writes while it services one, and what a Bridge pin
does to the pending bit. The register rows are in [the Hub page](README.md) (offsets `0x90` to `0xc0`); the Crosstalk
packet that sets a level is in [crosstalk host ends](../crosstalk/host-ends.md#33-interrupt-landing-and-encoding).
Ratings are the repository's labels. Basis for most of this page: the public IRIX 6.5.7m source, whose interrupt
dispatcher and connect routines were read in full, cross-read against the 6.5.22 and 6.5.30 IP27 kernel readings.

## The registers

- **Pending, one pair per node.** `PI_INT_PEND0` (`0x98`) holds levels 0 to 63 and `PI_INT_PEND1` (`0xa0`) levels 64 to 127,
  one bit per level, shared by both processors of the node. Reset value 0. Software expectation (IRIX register table, header names).
- **Mask, one pair per processor.** `PI_INT_MASK0_A` (`0xa8`) and `PI_INT_MASK1_A` (`0xb0`) for the processor in slice A;
  slice B's are `0x10` higher (`0xb8`, `0xc0`). Reset value 0. The hardware interrupt line to a processor is, by the
  header's comment, "pending register 0" for the first line and "pending register 1" for the second; that the line is the OR of
  `pending AND mask` is the natural reading and the only one IRIX's code is consistent with (**inferred**).
- **Modify, write only.** `PI_INT_PEND_MOD` (`0x90`), header comment "write to set pending ints". The value written is:

  | Bits | Meaning | Rating |
  |---|---|---|
  | 8 | 1 = set the pending bit, 0 = clear it | software expectation |
  | 6 | which pending register (0 = `PEND0`, 1 = `PEND1`) | software expectation |
  | 5:0 | the bit within that register | software expectation |

  IRIX's own macros build exactly these words: send is `0x100 | level`, clear is the bare level, with 64 added for a level in
  the second register. A clear of level 14 is `0x0e`; a set of level 14 is `0x10e`; a clear of level 78 is `0x4e`.
  Basis: the interrupt send and clear macros, `intpend0`, `intpend1` and `intr_connect_level` in the IRIX 6.5.7m source. The
  registers `0x90`, `0x98` and `0xa0` are the same offsets on Bedrock ([Bedrock PI](../bedrock_pi/README.md)).
- **Who writes a set.** A set comes from (a) a Crosstalk write packet whose address is this register, which is how every widget
  interrupt (Bridge pins, graphics, Xbow errors) arrives, and (b) IRIX itself only for software-originated interrupts: the
  cross-processor "action" levels 7 and 8, the second-register TLB-flush levels 107 and 108, the debug-stop levels, interrupt
  groups, the interrupt-latency test and the system-controller message level. The PROM also posts sets for its barrier and its slave wake-up (levels 10 and 11, 112
  and 113). **IRIX never stores a set for a Bridge pin's level.** So a set of a Bridge level seen at this register is always the
  Bridge's packet, never a guest store. Software expectation for the IRIX side (all stores to `0x90` in the source were read).

## Which processor line a pending bit drives

The Hub drives five of the R10000's interrupt inputs (software expectation, the interrupt header and the pending-line mask names):

| Cause bit | Mask | MIPS name | Source |
|---|---|---|---|
| 10 | `0x0400` | IP2 | pending register 0 AND mask |
| 11 | `0x0800` | IP3 | pending register 1 AND mask, and cross-call |
| 12 | `0x1000` | IP4 | real-time compare ([real-time counter](real-time-counter.md)) |
| 13 | `0x2000` | IP5 | profiling compare |
| 14 | `0x4000` | IP6 | Hub error interrupts |

IRIX numbers the same bits one higher (its names `SRB_DEV0` and `SRB_DEV1` are Cause bits 10 and 11), and Cause bit 15 (IP7) is
the processor's own count/compare, not the Hub. A Bridge interrupt at a level below 64 therefore shows as Cause IP2 (bit 10).

## What IRIX does when the line is raised

Read in full (`intr`, `intpend0`, `intpend1`). Software expectation. The shipped 6.5.30 IP27 kernel matches the source: `intpend0`
(`0xc00000000003908c`) stores the bit number it found to `PI_INT_PEND_MOD` at `0xc00000000003910c` (bit 8 clear, a clear), reads
`PI_INT_PEND0` back at `0xc000000000039134`, and only then calls the record's routine (`0xc000000000039148` or
`0xc0000000000391dc`).

1. The exception handler calls `intr` with the raw Cause register. It requires `Status & Cause & 0xff00` to be nonzero, then picks
   the highest-priority raised line in the order errors (bit 14), pending register 1 (bit 11), profiling (13), the
   scheduling clock (15), real-time (12), the software timeout (8), then pending register 0 (10) and the software network bit (9).
2. For bit 10 it runs `intpend0` with the Status interrupt mask set to the "high" mask: only bits 11, 13 and 14 stay enabled, so
   **the line that carries a level-14 Bridge interrupt is masked in Status while its handler runs**. For bit 11 it runs
   `intpend1` with every line masked. The handler therefore cannot be taken a second time as an exception from inside
   itself.
3. `intpend0` loops: read `PI_INT_PEND0`, AND with the software copy of the processor's mask, stop when zero, otherwise take the
   highest set bit.
4. **Before calling the handler it clears that bit**: a store of the bare level to `PI_INT_PEND_MOD`, then an uncached read of
   `PI_INT_PEND0` so the clear has reached the Hub before the handler runs (the source says a lost clear would lose
   interrupts). `intpend1` does the same with level + 64, but reads `PI_INT_PEND1` once and works down a local copy.
5. It calls the handler registered for the level (`intr_connect_level`). For a threaded level, which is the default for a PCI
   device (the device descriptor lacks the no-thread flag), it only posts the thread's semaphore and the handler runs later.
6. `intpend0` goes round again from step 3. A bit set again while the handler ran is taken in this loop, before the exception
   returns, not as a new exception.

What follows from this:

- **The pending bit is not cleared by the take.** IRIX clears it itself, always, before the handler. A comment in the
  cross-processor handler says "hardware clears the IO interrupts" (the Bridge's optional clear packets), yet the dispatcher
  clears every level regardless, and IRIX turns the Bridge's clear packets off (below). Nothing in the source relies on the Hub
  clearing a pending bit when the processor takes the interrupt. Whether the silicon would also clear it is not observable
  from software: rated **inferred** that it does not.
- **No mask write during dispatch.** The mask registers are written only by connect, disconnect and block/unblock
  (`intr_connect_level` sets the level's bit in a software mask and stores the whole mask; `do_intr_block_bit` stores it and
  reads it back until it matches). The dispatcher never stores to `PI_INT_MASK0` or `PI_INT_MASK1`. So during a Bridge handler
  the level's mask bit stays set, and the pending bit stays clear after step 4 until a new set arrives. Software expectation.
- **No other interrupt register takes part in a take** besides pending, mask and modify. The cross-call registers (`0xc8` to
  `0xe8`) serve partition cross-calls and are not used by the ordinary dispatcher; the real-time and profiling lines have their
  own pending and enable pair, not the mask. Software expectation for IRIX (all uses of the cross-call registers found are in the
  partition and cross-partition code).
- **Spurious line.** If the Cause line is raised but `pending AND mask` reads zero, `intpend0` leaves the loop at once and
  returns; nothing acknowledges the line, so a model that raises the line must also show the bit in `PI_INT_PEND0` and the
  processor's mask. A guest read of pending 0 shows the bit whenever the pending-register-0 line is raised for it. Software expectation
  for the consequence, inferred for the hardware's line equation.

## The mask at first delivery

`intr_connect_level` first clears any pending bit for the level, then sets the level's bit in the processor's software mask, then
stores the mask to the hardware. The Bridge's own enable is set later, by `pcibr_intr_connect`. So when the first interrupt for a
level reaches the processor, its mask bit is **set** (software expectation). The mask bit is cleared only by a disconnect or a block.

## The Bridge side: one set per assertion, nothing to re-deliver

The Bridge ASIC specification (rev 4.0, chapter 11, printed pages 118 and 119) says the Bridge supports only level-triggered
interrupts: the status bit follows the inverse of the pin, a set packet goes to the host when the pin asserts, and a clear
packet goes when the pin deasserts only if the mode register enables it. The spec adds that the status needs no host clear and
the Bridge ignores a host clear if one arrives. Established (published specification).

IRIX attach code stores 0 to the Bridge interrupt-mode register with the comment "do not send clear interrupt packets", so under
IRIX the Bridge sends **one set packet per assertion of a pin and never a clear packet**. The Hub's pending bit is then cleared
only by the dispatcher's store. A pin that stays asserted after the dispatcher's clear does not produce a second set: the Bridge
sends again only after the pin has deasserted and asserted again. Therefore:

- A still-asserted Bridge level must **not** re-create Hub pending after software clears it; only a new deassert-to-assert
  transition does. Established from the specification plus the IRIX mode-register store.
- IRIX copes with a held pin in software: the Bridge handler (`pcibr_intr_list_func`) loops while the Bridge status bit is still set,
  calling every connected handler each time, and masks the pin only when no handler is connected. The kernel handler for the
  pin is what clears the source; nothing in the Hub or the dispatcher prevents a re-take other than the Bridge not sending
  again. One xframe-style pin going 0 to 1 gives exactly one set packet and so exactly one take, unless the pin
  deasserts and reasserts in between. Established (specification and IRIX source) for the single packet; the pin's own
  waveform is the device's.
- OpenBSD's re-raise after a handler (to cover a race between two pins within 60 ns) is a workaround for the Bridge's
  behaviour, not a model of the Hub.

## Carrier Bridges: which levels and how INTB reaches the Bridge

The levels a Bridge's pins get depend on the allocator and so on probe order; the allocator rules are software expectation:

- A request with no wanted level takes the first free level of one block. A PCI pin's interrupt is allocated with the
  device descriptor's flags; only the Bridge's own error interrupt (and the Hub's I/O error interrupt) carry the "is an error"
  flag, which selects the second block (64 to 127). Every ordinary PCI pin therefore lands in the **first block, levels 0 to 63**.
  Software expectation: `hub_intr_alloc` and `intr_heuristic` choose the block from that one flag, and `pcibr_intr_alloc` passes the
  descriptor through; the Bridge sets the error flag only for the error interrupt.
- Levels 0 to 9 are reserved at start (reserved, graphics A and B, migration, UART or I2C, cross-call A and B, CPU action A and
  B, system-controller message), and so are the second-block levels 103 to 106 and 121 to 127. So the first PCI pin on a fresh
  processor is **level 10**, and the next free ones follow in order; the Bridge's error interrupt and the Hub I/O error interrupt
  take the first free level of the second block, which is level 64 for whichever allocates first.
- The target processor is the master node of the device (the Hub its Bridge is attached to), choosing the processor with fewer
  connected interrupts, slice B on a tie. On a carrier Bridge behind another node the same rule applies from the carrier's
  master Hub.
- The same numbers hold on IP35 with the IP35 hardwired table (`platforms/ip35/graphics-widget-attach.md`).

Which levels a populated Origin 2000 hands out in practice (the order in which drivers connect) is not fixed by hardware or by
the PROM alone and is **unknown** without a read of the mask words on a running machine; see
[carrier interrupt levels](../../platforms/ip27/pci-discovery.md#interrupt-levels-on-a-carrier-bridge-what-is-fixed-and-what-depends-on-probe-order).

INTB: device `n`'s INTB and INTD go to Bridge input `n xor 4`, INTA and INTC to input `n` (`pcibr_intr_bits`). Software expectation for the
Bridge side. Which board trace connects a carrier slot's INTB to that input is a board fact; no carrier schematic is held:
**Unknown**, would be settled by a carrier schematic or by driving INTB on a card and watching which Bridge pin's status bit
changes.

## Open

- **Hardware auto-clear on take.** Unknown whether the silicon clears a taken pending bit itself; IRIX behaves the same either
  way because it clears the bit before the handler.
- **Reset values** are from the IRIX register table: 0 for pending and masks.
