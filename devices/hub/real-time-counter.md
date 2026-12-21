# Hub real-time counter, compare, pending and enable

Also searched as: PI_RT_COUNT (`0x30100`), RT_COMPARE_A and RT_COMPARE_B (`0x108`, `0x110`), PI_RT_PEND_A and PI_RT_PEND_B
(`0x120`, `0x128`), PI_RT_EN_A and PI_RT_EN_B (`0x140`, `0x148`), PI_RT_LOCAL_CTRL (`0x160`), PI_PROFILE_COMPARE, PI_PROF_PEND,
PI_PROF_EN, GCLK, global clock, RTC rate 1.25 MHz, 800 ns, compare written zero, compare behind the counter, Cause bit 12, IP4.

The Hub's free-running clock and the per-processor timeout compare. Register rows are in [the Hub page](README.md); the
interrupt-pending side of the other interrupts is in [interrupt delivery](interrupt-delivery.md). The basis is the public IRIX
6.5.7m source (the clock code, the kernel's timeout code, the PROM's `rtc_init` and the second-stage PROM's clock
synchronisation), read in full, plus the 6.5.30 PROM image where stated.

## Counter and rate

- `PI_RT_COUNT` (`0x30100`) is a free-running counter in a 64-bit register slot; the IRIX register table gives the counter and the compare
  a 52-bit field ([processor interface page](../hub_pi/README.md#firmware-and-driver-evidence-for-the-processor-interface-software-expectation)). Software reads it as the system's time base, and the PROM
  writes it to set it. **Software expectation.** The bits above 51 are unspecified (read as zero is inferred).
- **Rate: 1,250,000 counts per second, one count every 800 ns.** The IRIX clock header fixes the cycle at 800 ns ("works with
  various Hub frequencies such as 360, 380, 390 and 400 MHz") and the PROM configuration constant for the counter is 1250 kHz.
  The kernel's profiling period is 1250 counts (one millisecond), and its microsecond delay multiplies by 1.25. **Software expectation**
  (source), agreeing with the readings of the 6.5.22 and 6.5.30 kernels.
- **How the PROM sets it up** (`rtc_init`, software expectation): write `PI_RT_LOCAL_CTRL` with "use internal clock" alone (stopping the
  count), write zero to the counter, compute the divisor as Hub clock / counter rate, halve it and subtract one, shift it into
  the max-count field, and write back with use-internal and clock-enable set. With a 90 MHz Hub clock and 1.25 MHz counter
  the divisor is 72, max count 35, giving `0x10047` (the value the 6.5.30 PROM image writes, see
  [multiprocessor start](../../software/firmware/ip27/prom-multiprocessor-start.md#real-time-counters-across-nodes)). Every node's own
  PROM does this at its own reset, so every node's counter runs at the same rate from its own Hub clock; the node-1
  counter advances at the node-0 rate to the extent the two Hub clocks are equal.
- **Microseconds for firmware.** The PROM turns a count into microseconds as `count * 8 / 10` and microseconds into counts as
  `us * 10 / 8` (the 6.5.30 routine at `0x1fc5ad4c`; the library source defines the same factors). So a delay of 250 microseconds
  is 312.5 counts (the PROM compares whole converted microseconds, so it needs about 313 counts) and 1 second is 1,250,000
  counts. **Software expectation** for the conversion.

### Example: the PROM's stable-bus wait on node-board I2C

The CPU PROM routine at `0x1fc3978c` (6.5.30 image, three callers) waits on a node's I2C controller, which sits in the Hub's
junk-bus register block (memory-directory offset `0x220000`, `+0x1a20000` through the node alias; the PROM's reset code
programs a PCF8584 there). Arguments: node number, a timeout in microseconds and an optional pointer. Every time is in
microseconds from the converter above (`0x1fc5ad4c`), so the routine runs on the counter. Read in full:

1. Wait until status bit 0 (bus free) is set and the data byte is neither of two codes derived from the node's slot (the
   routine computes `0xde + 2n` and `0xe6 + 2n` from a slot nibble); this discards a stale match.
2. Wait until status bit 0 is set and the data byte equals one of the two codes; record it and take the time.
3. Hold: the byte must stay equal to that code with bit 0 set for **more than 250 microseconds** of converted time. Any status
   bit 0 clear or byte change drops back to step 2.
4. Return success (1 if the matched code has bit 3 set, else 0), or `-4` once the caller's timeout has passed at any wait, or `-11`
   at once if a precondition helper returns zero.

250 microseconds is 312.5 counts, and the comparison is strict on whole converted microseconds, so the hold needs about 313
to 314 counts. The caller's deadline of one second is 1,250,000 counts. Both are only correct if every node's counter ticks at
1.25 MHz of the time the guest sees; a counter that runs fast shortens the hold, and one that stalls makes every deadline
infinite. **Software expectation** (reading of the 6.5.30 image).

## `PI_RT_LOCAL_CTRL` (`0x160`), field meanings

| Bits | Name | Meaning | Rating |
|---|---|---|---|
| 16 | USE_INT | 1: the counter runs from this Hub's own divided clock; 0: it runs from the global clock arriving from the network | software expectation as the name and use (the master sets it, the others clear it, the second-stage PROM) |
| 15 | GCLK | global clock flag (state of the global clock signal); no software use found | name only |
| 14:8 | GCLK_COUNT | global clock count; no software use found | name only |
| 7:1 | MAX_COUNT | divisor: (Hub clock / counter rate) / 2 - 1 | software expectation (`rtc_init`) |
| 0 | GCLK_EN | the counter is running and, on the master, drives the global clock out | software expectation as the start/stop bit (`rtc_start` sets it, `rtc_stop` clears it) |

A related register, `PI_RT_FILTER_CTRL` (`0x168`), is a "global clock filter control" whose layout the source disables as
changed in a later Hub; nothing uses it.

## Are the counters synchronised across nodes?

**Yes, by a global clock and by the PROM, not by IRIX.** (Software expectation, public source for the second-stage PROM; the 6.5.30 CPU
PROM image itself only does the per-node setup above, as the multiprocessor-start page records.)

1. A single Hub, the master node, runs the counter from its internal clock and **drives** a global clock into the network
   (USE_INT = 1 and GCLK_EN = 1). Every other Hub has USE_INT = 0 and GCLK_EN = 0 and takes the counter clock from the
   network, so all counters tick from one source. The routers pass the clock along; a router register names which of its ports
   the clock arrives on, and the PROM walks that to find a broken link when a Hub's counter does not advance
   ("RTC is not advancing").
2. After the second-stage PROM has numbered the nodes, the master's code (`synchronize_clocks`) stops the master's clock, reads
   the master's counter, **stores that value into every other node's `PI_RT_COUNT`** (a remote write), restarts the master's
   clock with both bits set, waits 5 microseconds, and checks that each node's counter is now past the master's old value. A node
   whose counter did not advance has its processors disabled for "RTC distribution failed".
3. The IRIX kernel does not write any node's counter. Its `hub_rtc_init` sets only the real-time and profile enable bits, and only
   for the node it is running on. Linux, by contrast, zeroes each node's own counter and reads node 0's remotely
   (software expectation).

What the IP27 CPU PROM does on its own and what the second stage does are separate: the CPU PROM sets USE_INT and does not
reach another node's counter, so a model that runs the second-stage PROM or IRIX needs the global-clock tick shared by all
nodes (or all counters counting from one source); a model running only the CPU PROM sees independent per-node counters, each
starting at zero at its own reset.

## The compare registers and the real-time interrupt

- `PI_RT_COMPARE_A` (`0x108`) and `PI_RT_COMPARE_B` (`0x110`) are per-processor, 64-bit, write-only to software (one timeout timer per processor, counted in counter
  cycles). IRIX writes an absolute counter value, never a delta. **Software expectation.**
- `PI_RT_PEND_A` (`0x120`) and `PI_RT_PEND_B` (`0x128`): "set if the real-time interrupt for the processor is pending". IRIX
  acknowledges by storing zero. `PI_RT_EN_A` and `PI_RT_EN_B` (`0x140`, `0x148`): enable, which `hub_rtc_init` sets to 1 for both
  processors of the node it runs on. **Software expectation.** The real-time interrupt reaches the processor on Cause bit 12 (IP4, mask `0x1000`, the Hub header's
  real-time pending-line bit). Slice B's pending and enable pair drives slice B's own processor on the same bit, as the
  per-slice register pairs imply; no source gives a wire list. **Software expectation** for the Cause bit, **inferred** for the
  per-processor wiring.
- Pending, enable and compare are separate from `PI_INT_PEND0/1` and `PI_INT_MASK*`: the real-time interrupt is **not**
  gated by the interrupt mask registers. An interrupt-state dump that shows the real-time interrupt pending but no mask bit is
  consistent.
- The profiling compare (`0x118`, one for both processors) interrupts both on Cause bit 13 when the counter equals it;
  `PI_PROF_PEND_x` and `PI_PROF_EN_x` are its pending and enable pair.

### What zero in a compare means

IRIX writes **zero to the compare register to disable the timeout interrupt** (the disable macro stores 0 to `PI_RT_COMPARE_A`
for slice A, `_B` otherwise, and the kernel does so whenever a processor's timeout queue is empty). The pending bit is
cleared by a separate store of zero to `PI_RT_PEND_x`, done by the interrupt acknowledge routine. So a compare of zero means
"no timeout armed" by software convention, and clearing a latched pending bit is a separate write. **Software expectation** for what IRIX
does; whether a compare write by itself clears the pending bit is **unknown** (IRIX never relies on it).

### What happens when the compare is at or behind the counter

IRIX never leaves a compare behind the counter and avoids the case by hand, which is the best evidence of what the hardware
does: `set_timer_intr` skips the store and calls the timeout routine directly when the wanted time is not later than the counter;
after a store it reads the counter again and, if the counter has already passed the value, calls the timeout routine itself.
That extra check is only needed if a compare already behind the counter does not interrupt. So the hardware compare is
**inferred** to fire only when the counter reaches the value, not when the counter is already past it: a value written at or
behind the counter does not fire at once and would wait for the counter to wrap (52 bits at 1.25 MHz is about 114 years, effectively never). Linux treats it
the same way (`rt_next_event` returns "too late" when the counter is already at or past the value). **Inferred**, not
observed on silicon.

**Unknown:** whether a compare equal to the counter at the instant of the store fires, and whether it is an equality or a
greater-or-equal compare, would be settled by writing the compare to counter minus 1, counter and counter plus 1 on a live
Hub with the enable set and watching `PI_RT_PEND_x`.

## Unknown

- The meaning of GCLK and GCLK_COUNT bits (15, 14:8): no software reads them.
- Whether a compare write clears a latched pending bit.
- Behaviour with a compare at or behind the counter (inferred above).
- The Hub clock tolerance between nodes and so the long-term skew of free-running counters.
