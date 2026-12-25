# Cobalt: the Visual Workstation system ASIC (CPU block, interrupt controller, timer)

Also known as: the Cobalt ASIC, the Cobalt APIC (its interrupt controller), the Visual Workstation 320 and 540 system chip and front-side-bus bridge, the Pentium II/III memory and graphics controller; sits beside Lithium (I/O) and Arsenic (display).

Mode: **no-spec**. No Cobalt specification is held, and SGI said the hardware documentation does not
exist in a releasable form ([sources](../../references/visws-sources.md)). Everything here comes from software that drives
the chip: SGI's Linux platform code for the Visual Workstation 320 and 540 (kernel 2.2 to 3.14), the shipped Windows NT 4.0
and Windows 2000 HAL, and the PROM images ([software/visws](../../software/visws/README.md)). What that software defines is **established**, never a measurement. What it only implies is **inferred**; the rest is **unknown**. The platform is in [platforms/visws](../../platforms/visws/README.md);
this page covers the system side of the chip. Grades: in [registers.md](registers.md), *established* means the shipped HAL
programs the item the same way Linux does (what software does is read in full), and *inferred* marks a meaning taken from use.
On this page *established* for a chip fact means what software relies on, not what the silicon does. Registers: [registers.md](registers.md) (the CPU block, timer and interrupt controller; the memory controller is its own unit, [cobalt_mc](../cobalt_mc/README.md)).

The chip also holds the 3D rendering engine and the video-out DMA to the Arsenic chip; those are the graphics pages'
business and nothing below describes them beyond the interrupt lines they use.

## What the chip is

- **The system ASIC (established).** The kernel's own documentation says the Visual Workstations "are based around the
  Cobalt, Lithium, and Arsenic ASICs", and that Cobalt "interfaces the 1-4 IA32 cpus, the memory system, and the I/O
  system in the Lithium ASIC", and that it contains the 3D engine, which renders into main memory, part of which is the
  frame buffer. So Cobalt is the Pentium II/III front-side-bus bridge and memory controller, with the graphics engine
  inside it, in the O2's unified-memory style. A 1999 post by a user calls it "the memory/graphics unified memory
  architecture of the O2 sitting on top of the crossbar switch of the Octane/Origin (Lithium)" (inferred: not an SGI
  statement, and the crossbar claim has no support in any code).
- **Four processors at most (established).** The kernel accepts a count up to `CO_CPU_MAX`, 4, from a table the
  firmware leaves at low memory (see below). The shipped machines had one or two slots (inferred, posts by owners).
- **It is not behind the processors' own interrupt wiring.** The standard PC interrupt path (8259 into the processor's
  local APIC) is bypassed: nearly every interrupt goes to the Cobalt interrupt controller, which delivers to the
  processors' local APICs (next section).

## Where it lives (established)

| What | Physical address | Source of the address |
|---|---|---|
| CPU block (timer, revision) | `0xc2000000` | `CO_CPU_PHYS`, mapped through the kernel's fixed map |
| Interrupt controller | `0xc4000000` | `CO_APIC_PHYS` |
| Processor count and table | `0x1e00`, table at `0x1e02` | `CO_CPU_NUM_PHYS`, `CO_CPU_TAB_PHYS`; written by firmware |
| Local APIC of each processor | `0xfee00000` (the Intel default) | `APIC_DEFAULT_PHYS_BASE`, used as is |

The kernel maps each block with one fixed page, so the extents are unknown. The interrupt controller's identification
register is at offset `0xffc` of its block, so that block is at least 4 KiB. Most accesses are 32-bit words; the narrower
ones the code makes are listed under Widths below.

## CPU block: revision and system timer (established)

Linux uses four registers (see [registers.md](registers.md)); the HAL and PROM add the reset, current-count and cache-operation registers described further down:

- **Revision** at `0x08`, read only. The kernel prints it. In the 2.4 interrupt path it is read once after a driver's
  handler returns "to sync driver ack to its h/w", that is as a read that forces earlier posted writes to complete before
  the end-of-interrupt.
- **Control** at `0x10`: bit 2 runs the timer, bit 3 masks its interrupt (0 is unmasked). Linux touches only those two bits.
  The HAL also uses bit 0 (ECC enable, set together with bit 0 of the memory block's first register) and bit 1 (page
  policy, set for its page-close boot option); see [registers.md](registers.md).
- **Status** at `0x20`: bit 1 is the timer interrupt pending bit, read as 1 when pending, cleared by writing 0 to it. The
  2.2 and 2.4 handlers clear it on every tick. **The 2.5 to 3.14 code never does** (read in full: the start-up routine
  and the interrupt chip methods never touch the register). Either hardware drops the pending bit by itself when the line
  is acknowledged, or those kernels never ran correctly on the machine; the code was marked unmaintained from 2001 and
  a later maintainer converted it for 2.5 (a name appears in the file header), which suggests it ran. **Unknown**;
  what the NT HAL and Linux 2.4.37.11, 2.6.23 and 2.6.39 add is in [the timer section](#timer-rate-reload-on-write-and-the-pending-bit).
  An emulation should clear the pending state on a write of 0 and also deassert the line when the mask bit is set, which
  satisfies both kernels.
- **Time value** at `0x30`: the kernel writes `100,000,000 / HZ` (so 1,000,000 at HZ 100) as a "countdown value", sets
  the run bit, then clears the mask bit. The comment calls the number the Cobalt core rate divided by the tick, so the
  core clock is taken to be 100 MHz (Linux's constant, so inferred for the silicon; see [the timer section](#timer-rate-reload-on-write-and-the-pending-bit)). The register is used as the periodic tick, with no reload ever written, so the
  count reloads itself (inferred). Whether it counts down by core clocks exactly, and what a read returns, is unknown.
- **The timer's interrupt** is interrupt line 28 of the controller (`CO_APIC_CPU`, "Timer and Cache interrupt"; the HAL
  puts the clock on line 27 on the reduced revisions `0xa0` and `0xa8`) and appears to the kernel as interrupt 0, so the PIT is not used on this machine. The header's phrase "and Cache interrupt"
  means a second source shares line 28; no code handles one. **Unknown.**
- Processors other than the first take their ticks from the local APIC timer, not from Cobalt (the SMP code is the
  stock one). Only the boot processor needs Cobalt's timer. Inferred from the absence of any other write to these
  registers.

## Interrupt controller (the "Cobalt APIC")

### Registers (established unless stated)

- Thirty entries, 0 to 29, one per input line. Entry `n` is two words: the low word at `0x10 * n` and the high word at
  `0x10 * n + 4`. The low word holds the vector in bits 7:0 (the HAL writes vector `0xff` there), the level-trigger flag in bit 15 and the
  mask in bit 16 (0 enables). Every entry the kernel enables is level-triggered. Linux writes the high word zero and never
  reads it; the HAL puts the destination in bits 31:24 (see the HAL section below; the field's meaning follows the
  I/O APIC layout and is inferred).
- The identification register at `0xffc`. Bit 8 enables the whole controller; the kernel sets it by read-modify-write and
  comments that the identification must not change. Linux does not say where the identification field is; the HAL and PROM
  store 4 into bits 27:24 when they read zero, which places it there (established, below). What the field means,
  its reset value and the controller's reset state (enabled or not) are unknown.
- The vector the kernel writes is its irq number plus `0x20` (`FIRST_EXTERNAL_VECTOR`), not the line number. Interrupt
  numbering in the 2.5 and later code is: 0 for line 28, 14 and 15 for the two IDE lines, `16 + n` for line `n` (`CO_IRQ`)
  for everything else, and 1 to 15 for the "virtual" interrupts behind the PIIX4's 8259 pair (see the platform page).
  The older 2.2 and 2.4 code used the legacy numbers as vector offsets directly (`0x20 + irq`); the delivered vectors
  differ between kernel versions because the numbering scheme did, not because the hardware did.

### Sequence (established, from the 2.6.33 interrupt-chip methods)

1. Start-up of a line: write the low word (level flag plus vector), then the high word (zero).
2. Acknowledge (on delivery): write the low word with only the mask bit, read it back (a flush), then write the local
   APIC's end-of-interrupt register.
3. End (after the handler): rewrite the low word with level and vector if the line is neither disabled nor in progress.
4. Disable: same as acknowledge's mask step.

So a masked line with its source still asserted re-delivers when unmasked, as a level input does. The EOI goes to the
processor's local APIC, not to Cobalt, as the kernel treats the controller as a source that behaves like an I/O APIC.
Whether Cobalt itself tracks an in-service state (the I/O APIC's remote IRR) is **unknown**: the kernel masks before the
EOI and unmasks afterwards, which hides the difference. A model that implements mask, level-follow and a per-entry
vector, and raises the local APIC input, matches everything the kernel does.

### Line assignments (established, from the header)

See [the interrupt page](../../platforms/visws/interrupts.md) for the table, the board-revision exceptions and the PCI
routing.

### As the NT HAL drives it (established, `halborg.dll` 1.3)

Full detail and addresses are in [hal-hot-path.md](../../software/visws/hal-hot-path.md) and
[nt-hal.md](../../software/visws/nt-hal.md#interrupt-delivery-in-the-hal); the register fields are in
[registers.md](registers.md).

- **Entry format.** Low word: vector in bits 7:0, delivery mode in 10:8 (0 fixed for devices, 4 NMI for entry 29), destination
  mode in bit 11 (physical 0, logical 1), remote-IRR style bit 14, level bit 15, mask bit 16, and a bit 17 that the HAL
  treats as "not supported" if it reads set after writing the NMI entry (meaning unknown). High word: destination in bits 31:24.
  The HAL's own text names bit 14: `HalpHandleCoNMI` (`1.3@0x80016390`) reads entry 29 and, when bit 14 reads clear, passes the string
  `Entry & REMOTE_IRR` to its debug print (`0x80016370`); it then writes the low word back with bit 14 zero and reads it again,
  returning false (NMI not handled) if bit 14 still reads set. So the HAL expects the bit to be set when an NMI has been taken and
  to drop on a write of zero (the HAL's expectation; the chip's rule is inferred). `HalpEnableNMI` (`0x8002e4e0`)
  writes `0x8ff` (edge, logical, vector `0xff`, unmasked) with `1 << processor number` in the high word's top byte, reads the entry back, and
  if bit 17 of the low word is set writes `0x108ff` (masked) and prints "Failed to set NMI"; otherwise it writes the read-back words with
  `0x400` (NMI delivery) ORed in. Bit 17 has no name in any binary or in the 2.4.37.11, 2.6.23 or 2.6.39 headers (they define only the mask and level bits).
- **Start-up.** All 30 entries are written with low word `0x10000` (masked), high word 0. Then the id register (`+0xffc`) is
  read; if bits 27:24 are zero the HAL writes 4 into them (with the enable bit clear), then sets the enable bit (bit 8).
- **Vector programming and unmask.** `HalEnableSystemInterrupt` keeps a use count per entry. The first user of an entry
  below 16 first sets the entry's bit in the owning Lithium bridge's 16-bit enable at window `+0x46` (entries 0 to 7 in
  bridge A, 8 to 15 in bridge B, read-modify-write under a lock), then writes the entry's low word as `vector | 0x8000`
  (level, unmasked, fixed, physical) and then the high word as 0. The vector comes from one of three 30-entry tables chosen by
  board generation (decoded from the image; entries 12 and 22 are `0xb9` and `0xb2` in all three, the clock entry's own vector
  `0xd1` is not taken from the table).
- **Mask.** The last user to disable an entry reads the low word and writes it back with bit 16 set; the high word is
  rewritten unchanged. The bridge's enable bit is never cleared again.
- **Destination and CPU choice.** Every device entry and the clock get destination 0 (physical): the HAL has no per-CPU
  steering. Its `INTAFFINITY` boot option sets a flag that nothing in the image reads. Only the NMI entry is logical: low
  word `0x8ff`, high word one bit per processor id, `1 << processor number` of the processor that sets it (the bootstrap
  processor), then delivery mode NMI added. The local APICs use the flat model with logical id `1 << processor number`
  (destination format register `0xf0000000`). The PROM sets the boot processor's local APIC id to 0 and numbers the other processors from a counter, so
  the bootstrap processor is id 0 ([local APIC state](../../software/firmware/visws/prom-console-path.md#local-apic-state-left-behind), PROM `1.1005`; established). Whether the processor table the firmware leaves at `0x1e02` lists id 0 first is not shown.
- **Acknowledge.** None: the HAL writes nothing to the controller on delivery or at the end of an interrupt (the local APIC
  EOI only), unlike Linux 2.6, which masks the entry first and rewrites it at the end.
- **Line 22.** The HAL's vector for entry 22 (Linux's audio line) is `0xb2` in all three tables. The NT audio driver connects
  no interrupt and polls instead ([devices/lithium](../lithium/README.md)).

## CPU-block status and the memory-controller block (established for what the HAL touches)

CPU status `+0x20` bit 0 is a cache-operation interrupt (unexpected; cleared by writing all ones but bit 0) and bit 1 the timer.
CPU `+0x18` bit 0 resets the machine on early boards; `+0x38` is the timer's current value, counting down. The memory block at
`0xc6000000` is the separate unit [cobalt_mc](../cobalt_mc/registers.md): for the HAL it holds `+0x00` (bit 0 ECC enable),
`+0x18` (error status), `+0x28` (error address) and `+0x30` (syndrome).

Timer start-up: after calibration the HAL writes the tick reload to `+0x30` (`halborg.dll` 1.3 `0x8002d86d`), then sets the run bit and clears the mask bit (`0x8002d870` to `0x8002d894`).

## Timer: rate, reload on write and the pending bit

Read from `halborg.dll` 1.3 (NT 4.0 multiprocessor) by disassembly, with Windows 2000 SP4 `halborg.dll` read for the calibration and the other
builds checked by instruction search only, and from the public Linux trees 2.4.37.11 (`arch/i386/kernel/time.c`), 2.6.23
(`arch/i386/mach-visws/setup.c`, `visws_apic.c`, `include/asm-i386/mach-visws/cobalt.h`) and 2.6.39 (`arch/x86/platform/visws/visws_quirks.c`).
The HAL's behaviour is established as software; what it implies about the chip is inferred.

| Question | What the code shows | Grade |
|---|---|---|
| Count rate | The HAL measures it instead of assuming one. `HalpCalibrateCobaltTimer` (`1.3@0x8002d240`) does two passes: poll CMOS register `0x0a` until bit 7 (update in progress) is clear, then until it is set (the once-a-second rising edge); store `0xffffffff` in `+0x30` (`0x8002d284`); poll for bit 7 clear then set again; read `+0x38` (`0x8002d2c0`). Only the second pass is kept: rate = `0xffffffff` minus the count read, rounded to the nearest 10,000 (`div 0x2710`, a remainder above `0x1388` rounds up). Windows 2000 SP4 (`0x8002ed44` to `0x8002ed9f`) does the same. Linux 2.4.37.11, 2.6.23 and 2.6.39 write `100000000 / HZ` (`CO_TIME_HZ`, "Cobalt core rate") and measure nothing | HAL procedure established; 100 MHz is Linux's constant and the HAL's result is recorded nowhere, so the rate is inferred |
| Direction | `+0x38` falls: the HAL's elapsed count is `0xffffffff - read` | established (HAL) |
| A write of `+0x30` while the timer runs | Calibration depends on the write loading the count at once. `HalpInitCoTimer` (`0x800161b0`) stores `0xffffffff`, sets the run bit and starts the calibration; each pass then stores `0xffffffff` again with the timer running. Were the write only to change a reload held for the next expiry, the final read would cover everything since the run bit was set (more than two seconds), the rate would come out two to three times too high, and the reload for a 10 ms tick (`increment * rate / 10,000,000`, rounded) would give a tick two to three times too long. That the shipped HAL ran NT at the right speed is the only support (nobody recorded a measured rate) | inferred |
| A write of `+0x30` in the tick handler | When the kernel changes the time increment the handler stores the new reload in `+0x30` with the timer running (`0x800141d4`), with no wait for an expiry. Whether the chip applies it at once or at the next expiry: nothing depends on the difference | established that it is written, unknown which |
| Where the reload comes from | `HalSetTimeIncrement` (`0x80016130`) clamps the increment between `0x2710` and `0x186a0` (1 and 10 ms, in 100 ns units) and `HalpInitializeClock` (`0x8002d7f0`) computes `(increment * rate + 5,000,000) / 10,000,000`; the unmask follows (run bit set, mask bit cleared) and the interrupt entry gets `0x80d1` (level, unmasked, vector `0xd1`; entry `0x1c`, or `0x1b` on a Lite revision) | established |
| Who clears the pending bit | NT: both tick handlers write `0xfffffffd` to `+0x20` and read it back (`0x80014150` and `0x80014331` in 1.3; the same store appears at the matching places of `halbrgup.dll` and of the Windows 2000 RTM and SP4 images, found by search). The real handler (`0x8001408c`) reads status first: bit 0 set calls the cache-operation handler; bit 1 clear means the interrupt is not the timer's and it ends without advancing time. Linux 2.2 and 2.4.37.11 read-modify-write the status register clearing bit 1 on every tick (`time.c` line 590). Linux 2.5 to 2.6.39 never touch the register | established |
| Does the bit clear by itself | Not shown. 2.6.23 and 2.6.39 acknowledge by writing the entry's low word with only the mask bit set (`ack_cobalt_irq`). 2.6.23 rewrites it (level and vector, unmasked) when the handler ends (`end_cobalt_irq`). The 2.6.39 `cobalt_irq_type` has `irq_enable`, `irq_disable` and `irq_ack` but no `irq_unmask`, and the kernel's `unmask_irq()` calls only `irq_unmask`, so what restores the entry after the handler there is not shown. No flow handler is installed for the Cobalt lines in 2.6.39: its `visws_pre_intr_init` only sets the chip, the generic default for a descriptor is the bad-interrupt handler, and the level handler would call a mask routine the chip lacks (read from the v2.6.39 tag's `visws_quirks.c`, `irqinit.c` and `chip.c`). The 2.6.39 code therefore says nothing about runtime behaviour; the 2.6.23 rewrite stays the only restore-after-handler evidence (the removal commit calls the platform dead). Neither kernel clears status. With a level input still asserted the 2.6.23 rewrite would deliver again at once, and the kernels ran for years (2.5.63 to 3.14), so the bit or the line must drop on mask or acknowledge. The NT write is harmless either way | inferred (the mask-or-acknowledge drop); self-clear unknown |
| What a lost tick costs | Both NT tick handlers add the fixed increment per interrupt (`0x80020220`, `0x186a0` by default) and never consult the real-time clock. An interrupt that arrives while the previous one is still pending adds nothing, so a model that coalesces ticks loses guest time in proportion; inferred: real hardware loses them the same way if software holds the line off for more than a period | established (HAL), except the marked inference; the chip's coalescing is unknown |

NT starts the timer in two phases. `HalpInitializeClock(0)` (`0x8002d7f0`) installs a vector `0xd1` handler (`0x800142a8`) that only clears status bit 1, reads it back
and writes the local APIC EOI; phase 1 replaces it with `0x8001408c` on the boot processor, or `0x80011788` (run-time accounting only) on the others
(established). On a multiprocessor the boot processor's handler counts the interval down and, when it reaches zero, sends the other processors vector `0xd1` through
the local APIC interrupt command register (`0xfffe0300` = `0xc00d1`: all but self, fixed), first polling the delivery-status bit (bit 12) up to `0x5000` times (established
for `0x8001408c`). Inferred: the other processors therefore need no local timer for the clock; the HAL uses the local APIC timer only as a measured counter
(`HalpScaleTimers`, [hal-requirements.md](../../software/visws/hal-requirements.md#hr-clk-06-performance-counter-and-its-calibration)).

## Memory controller (unit [cobalt_mc](../cobalt_mc/registers.md))

No Linux code programs the memory controller: the memory size is handed over by the loader (see
[boot and detection](../../platforms/visws/boot-and-detection.md)) and the kernel never sees a bank register, ECC
status or refresh setting. Facts about the memory itself, from users' posts only (inferred): 100 MHz SDRAM, 256 bits wide
plus ECC, in banks of six non-standard DIMMs; the 320 had two banks of 128, 256 or 512 MB (1 GB maximum), the 540 had
four banks (2 GB maximum), the first bank always populated. Nothing says how the controller decodes banks, interleaves
or reports ECC errors. The shipped NT HAL does touch the block, but only the ECC enable bit (register `+0x00`), the error status, address and syndrome (`+0x18`, `+0x28`, `+0x30`) and the clear-by-zero of the status ([nt-hal.md](../../software/visws/nt-hal.md#cobalt-registers-the-hal-programs), established); it reads no bank register, and the firmware writes the bank registers ([boot-path.md](../../software/firmware/visws/boot-path.md#memory-controller-and-graphics-memory)). Bank decoding and the register reset values stay unknown. **What would settle it:** the Cobalt specification, or a read of a real machine.

The frame buffer is the top 8 MB of memory that the kernel reserves from its own memory map; see the platform page.

## Unknown, and what would settle it

| Unknown | Route |
|---|---|
| Interrupt controller reset state and enable default | The HAL does not depend on it (it masks all 30 entries at start-up); a boot log line `Cobalt APIC enabled: ID reg` on a real machine, or the specification |
| Meaning of the identification field | The HAL and the firmware both write 4 into bits 27:24 when they read zero, and the HAL's NMI entry uses logical destination mode with a processor bit in the high word (established for the HAL); what the field means is unknown: the specification or a boot log |
| Whether the timer's pending bit self-clears (also what a write of the reload register does to a running count, and the real count rate) | A real machine running 2.6 with a status read in the handler; a read of `+0x38` twice a known time apart; the specification. The shipped code settles what software expects, not the hardware ([timer section](#timer-rate-reload-on-write-and-the-pending-bit)) |
| What a cache operation does (the request, address and busy registers at CPU `+0x40`, `+0x48`, `+0x50`) and which one raises status bit 0 | Inferred only: the HAL calls them from its buffer-flush routines around DMA and sets bit 18 for invalidate, so a write-back of the line range, with invalidate, is the likely effect. Whether it acts on the processors' caches through the bus or on a chip-side cache, how long busy stays set, and what raises the interrupt are unknown: the specification, or a timed read of `+0x50` after a request on a real machine |
| Whether the controller spaces two deliveries of one line, or merges a second rise that arrives soon after the first | No code reads or depends on it; the reported power-button repeat spacing (row below) is the only hint. The specification, or a bus-analyser capture of one line pulsed at short intervals |
| Bus-error and cache interrupt sources on line 28 | The HAL's timer handler treats status bit 0 as an unexpected cache-operation interrupt and bit 1 as the timer; further sources: the specification |
| Revision register values and meaning | Boot logs from real boxes (the kernel prints the value) |
| Whether the timer queues periods missed while its interrupt is held off or acknowledged late, or folds them into one pending bit | Not shown by any code ([lost tick](#timer-rate-reload-on-write-and-the-pending-bit)); the specification, or a read of `+0x38` against the tick count on a real machine with the line masked for several periods |
| How many interrupts of the power-button line the NT HAL's two-stage shutdown needs, and their spacing | The NT HAL's second shutdown stage is reported to need repeat messages of one Cobalt line spaced apart before NT 4.0 and Windows 2000 shut down (established, weakly supported). The HAL's power-button handler (`pm_intr_handler`, listing read) does not repeat or count presses: on one interrupt it checks the PM status power-button bit, writes the status back to acknowledge, re-reads it and calls the suspend routine once, which writes `0x2000` to the PM control register. It treats a spurious or still-set status as an error: any error prints the PM registers and bug-checks `0x80`, and the tenth also masks the interrupt first. So the repeat messages, if real, come from the platform after that write, not from the handler; the specification, or a trace of a real shutdown, would settle it ([nt-hal.md](../../software/visws/nt-hal.md)) |
| Order of the rendering engine's stop interrupt against its status and cause bits | The 5.2.4 miniport reads the engine status and memory after taking the interrupt, so the interrupt must follow the engine's publication of both (established; rated on the graphics engine page). A real engine's ordering is unknown; the specification would settle it |
| Anything the graphics engine does through this block | The graphics pages |

## Reset values, extents and widths: what the shipped code settles

Read from the disassembly of `halborg.dll` 1.3 and PROM 1.1005 (cross-checked in the other four held releases where noted), not from
decompiler output. A register read after firmware start-up is not a reset value; this section lists what firmware or the HAL does
with each register before and after it first writes it.

- **Reset values: none is known.** In the code read, no register's value is tested against a power-on value before a
  write. The identification word is read first and its field tested, but only for "is it zero" (both the HAL, at `0x8002e463`, and
  the PROM main module, at `1.1005@0x11092b4`, test bits 27:24 before they write); the revision is only compared. Reset state
  of every register is **unknown**. The PROM never reads or writes the CPU block's `+0x10`, `+0x20`, `+0x30`, `+0x38` or the
  cache-operation registers (the self-test and main module touch only `+0x08` and `+0x18` of that block, by immediate address and
  through the main module's block pointer). A read of those from the
  PROM monitor, before any operating system has run, would be a reset value. The interrupt entries are not on that list: the PROM
  writes all thirty (`1.1005@0x1109240`, then again to mask them at `0x11092e0`).
- **Revision (`+0x08`).** The HAL compares the whole word with `0xa0` and `0xa8`; the PROM main module reads it as a byte
  (`1.1005@0x1104298`, `1.0006@0xf04524`) and as a masked dword (`1.1005@0x1100170`); the self-test compares the whole dword with them
  (`test+0x423a`) to pick the bank-register base and separately records `(revision with its low nibble cleared) xor 0xa0` in
  extended CMOS without branching on it (`test+0x514a`). Equality tests with two values bound nothing for any other board, and the
  copy recorded in CMOS is never acted on in the code read, so the claim that bits 31:8 are zero and bits 7:4 are `0xa` is
  **inferred** only, from the self-test's choice of that expression and the `Cobalt:a4` text a real machine reports. The
  self-test's "Cobalt-I/O Bus" row does return that expression as its result, so a revision outside `0xa0` to `0xaf` marks the
  row a soft failure and the main module waits for Esc ([PROM console path](../../software/firmware/visws/prom-console-path.md); established). The low nibble is not constrained: `0xa4` is not excluded. The NT graphics miniport also reads the revision and refuses the part when the
  low nibble is 0 or 8, and names the rest "A0" to "AF" by that nibble ([graphics overview](https://github.com/jamesbraid/cobalt/blob/main/devices/cobalt-graphics/README.md#physical-map-graphics-related-windows-only);
  inferred): the two reduced revisions are the ones without graphics, and any other low nibble is a full part. What would settle
  the values a machine really reads: a boot log line from a real box.
- **Extents.** The HAL and the PROM map each block as one page (HAL: page-table entries cache-disabled and write-through).
  The highest offsets used are `+0xffc` in the interrupt block, `+0x50` in the CPU block (cache-operation busy) and `+0xc8` in
  the memory block. The non-Lite bank registers are `+0x50 + 8*i` for i from 0 to 15, so the last is at `+0xc8` (the PROM's loop
  bound, `1.1005@0x1102d60`, `test+0x4256`); only revisions `0xa0` and `0xa8` end at `+0xc0`. So each extent is at least 4 KiB and the
  upper bound is **unknown**.
- **Widths.** Almost every access is a 32-bit load or store. Narrower accesses seen: the PROM's byte read of the revision
  (above), and the HAL's byte test of an entry's high word after writing it (`0x80016364`, a flush read).
- **Byte order (established).** The host is a little-endian x86 and every access the code makes is a plain 32-bit load or store (or the byte read above), with no byte-lane selection, so registers are words as the CPU sees them. Whether the chip swaps anything internally is unknown; would be settled by the Cobalt specification or a bus-level capture of a byte-wide access.
- **CPU block above `+0x38`.** The HAL's cache flush routine (`0x8001b190`, `0x8001b1e0`, `0x8001b140`) uses three registers: it
  waits for bit 16 of `+0x40` to clear, stores the start address at `+0x48`, then stores `count | 0x10000` (plus `0x40000` for
  invalidate) at `+0x40`, where count is the number of 32-byte lines (at most `0xffff` per request). After the last request it
  polls bit 16 of `+0x50` until it clears. These are the cache-operation registers; what an operation does is **unknown**
  (inferred from the use). The HAL skips them on revisions `0xa0` and `0xa8`.
- **Timer.** The HAL stores all ones in the count three times: at set-up before the run bit is set (`0x800161ba`), then in each
  of the two passes of its calibration loop (`0x8002d284`), both with the run bit set; each pass reads the current count about one
  real-time-clock second later (`0x8002d2c0`) and only the last is used, as the rate, rounded to the nearest 10,000. A write
  while running must therefore restart the count from the value written (inferred; a reload that waits for the next expiry would
  give a wrong rate). The rate itself is not measured: the HAL derives it, Linux assumes 100 MHz.
- **Status bits.** Only bits 1 (timer) and 0 (cache operation) are used. The HAL writes all ones once at timer set-up and the
  pattern with bit 1 clear in the tick, so bit 1 clears on a written zero and a written one is harmless. Whether bit 1 clears
  by itself stays open.
- **Interrupt controller.** Entry destination: every device entry has destination 0 and only the NMI entry is logical. The HAL
  masks all thirty entries; the PROM writes all thirty (`1.1005@0x1109240`) with the low word `vector | 0x18000` (level and mask) and
  the high word 0, through the setter at `0x11091b0`, taking each line's vector from a table (`0x11a5d98`) and then clearing the mask
  bit for every line whose vector has a registered handler (the flag the connect routine sets at `0x1108a4e`, kept at
  `0x11536cc + 16 * vector`); those lines end up unmasked. Entry 29 gets `0xffffffff` in the low word, since its table value is
  all ones, and 0 in the high word. All of this is done before the PROM touches the identification word, so entries accept writes while the controller is disabled. Id field: the HAL
  and the PROM main module both read the word, write 4 into bits 27:24 only if they read zero (clearing bit 8 in that store), then
  set bit 8 in every case (`1.1005@0x11092a2` to `0x11092d2`, `1.0006@0xf093a3` to `0xf093c3`). Only three PROM sites write 4
  without testing: `1.1005@0x1103de2`, `1.0006@0xf04072` and the self-test (`test+0x53fd`), the same early code in all five held
  releases. A model that resets the field to 0 satisfies all of them; the real reset value is unknown, and so is what the field
  means. The main module ends by masking all entries and clearing bit 8 (`0x11092e0` to `0x1109339`).
- **CPU `+0x18`, the self-test (established, 1.1005).** The boot block runs the self-test after every reset, with no warm or cold
  test ([boot block](../../software/firmware/visws/boot-path.md#the-boot-block)). The module clears PIIX4 RTC configuration bit 0
  ([which clock RAM answers](../piix4/README.md#the-boards-clocks-and-the-8254-which-chip-keeps-time)) and reads CMOS bytes `0x2e`
  and `0x2f` (`test+0x40fc`). If neither is `0xa5` it writes `0xa5` to both, sets the RTC bit again and ORs bit 0 into `+0x18`
  (`test+0x4156`). The zeroing that follows (`test+0x4161`) therefore reaches the marker bytes only when a marker was found; after
  the write it lands in the other clock RAM. The one path round the test is the loop-back plug with extended CMOS `0x8c` not
  `0xbb`, which goes to the serial prompt first (`test+0x40c5` to `0x40e5`).
- **Does that reset an early board?** The write is the one the reboot code uses to reset early boards, and this path does not
  look at the board revision. So an early board, warm boots included, should reset once per boot, find the markers on the second
  pass and clear them (inferred). A board that ignores the write keeps the markers until its next boot clears them, so it writes
  bit 0 on every other boot (inferred). Unknown: whether bit 0 resets a later board; a real machine or the specification would
  settle it.
- **CPU `+0x18`, other writes.** The self-test stores 3 after writing `0xbb` to extended CMOS `0x8c` (`test+0x4271`), and its
  serial command table maps `rs` to a routine that stores 1 (`test+0x6f89`; table entry at `test+0x77c4`; "reset" inferred from
  the name). The main module's reboot routine (`1.1005@0x1102870`) sets bit 0 unless a board-class test (`0x1102840`) picks a
  write of 6 to port `0xcf9`, as the HAL does.
- **Memory block delay counters.** The self-test reads `+0x08` and polls `+0x10` (signed compares) between probe writes
  (`test+0x41b0`, `test+0x4220`): until the counter is at or below half of `+0x08`, then at or above it. Meaning from that use only.

## Behaviour checklist

The chip also holds the 3D rendering engine and the video-out DMA; those are described on the graphics pages, which moved to the cobalt repository (the local pages named below are the pointers to them).

| Section | Answer |
|---|---|
| register map | [CPU block](#cpu-block-revision-and-system-timer-established) and [interrupt controller](#interrupt-controller-the-cobalt-apic) registers, in [registers.md](registers.md); memory block in [cobalt_mc](../cobalt_mc/registers.md); the rendering engine window is in [graphics-engine.md](../cobalt-graphics/graphics-engine.md) ([cobalt repository](https://github.com/jamesbraid/cobalt/blob/main/devices/cobalt-graphics/graphics-engine.md)) |
| reset values | [Reset values, extents and widths](#reset-values-extents-and-widths-what-the-shipped-code-settles) (none established; each unknown with its route) |
| bring-up sequence | [As the NT HAL drives it](#as-the-nt-hal-drives-it-established-halborgdll-13) and [Sequence](#sequence-established-from-the-2633-interrupt-chip-methods) |
| interrupts | [Interrupt controller](#interrupt-controller-the-cobalt-apic) and [Line assignments](#line-assignments-established-from-the-header) |
| DMA and descriptor formats | The command and video DMA belong to the rendering engine and display back end: [graphics-engine.md](../cobalt-graphics/graphics-engine.md) (moved to the [cobalt repository](https://github.com/jamesbraid/cobalt/blob/main/devices/cobalt-graphics/graphics-engine.md#command-interface-in-main-memory)); the system block itself has none |
| byte order | [Reset values, extents and widths](#reset-values-extents-and-widths-what-the-shipped-code-settles) (the byte-order bullet: little-endian x86, plain 32-bit words) |
| error behaviour | [CPU-block status](#cpu-block-status-and-the-memory-controller-block-established-for-what-the-hal-touches) (cache-operation interrupt, memory errors in [cobalt_mc](../cobalt_mc/README.md#error-behaviour)) |
| timing and ordering | [Timer](#timer-rate-reload-on-write-and-the-pending-bit) |
| revision differences | [Reset values, extents and widths](#reset-values-extents-and-widths-what-the-shipped-code-settles) (revision register `0xa0`, `0xa8` against the rest) and [cobalt_mc revision differences](../cobalt_mc/README.md#revision-differences) |
| software expectations | [As the NT HAL drives it](#as-the-nt-hal-drives-it-established-halborgdll-13) and [Timer](#timer-rate-reload-on-write-and-the-pending-bit) (HAL and Linux 2.2 to 3.14) |
| pixel formats and arithmetic | Pixel formats and blending belong to the rendering engine: [draw-and-buffers](../cobalt-graphics/graphics-engine.md) (moved to the [cobalt repository](https://github.com/jamesbraid/cobalt/blob/main/devices/cobalt-graphics/draw-and-buffers.md)) |
| algorithms | Polygon offset, dither and ROP arithmetic belong to the rendering engine: [graphics-engine.md](../cobalt-graphics/graphics-engine.md) (moved to the [cobalt repository](https://github.com/jamesbraid/cobalt/blob/main/devices/cobalt-graphics/draw-and-buffers.md#dither)); the system block's own computation is the timer reload formula in [Timer](#timer-rate-reload-on-write-and-the-pending-bit) |
| errata and driver workarounds | [Timer](#timer-rate-reload-on-write-and-the-pending-bit) (the pending bit that 2.5 to 3.14 never clears; lost ticks) and [Reset values, extents and widths](#reset-values-extents-and-widths-what-the-shipped-code-settles) (cache-operation registers skipped on `0xa0`, `0xa8`) |
| board wiring | [Line assignments](#line-assignments-established-from-the-header) and [Where it lives](#where-it-lives-established) |

Checklist: complete

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 3 gaps fixed, 10 hardware-only, 17 model approximations listed below.

- Reset values: processor-block registers 0, interrupt entries masked with vector 0, identification 0 (page: none known).
- Timer runs at exactly 100 MHz of guest time, so a reload R gives R ticks (page: real rate and count behaviour unknown).
- The pending bit stays set until a 0 is written; delivering the vector only drops the line. Under KVM that write is queued (page: self-clear and apply timing unknown).
- Missed timer periods are owed up to 10000 and replayed one per acknowledgement (page: unknown whether the chip queues or folds them).
- A reload write while running restarts the count at once (page: inferred from the calibration; the tick handler's write could apply at once or at the next expiry).
- Cache-operation registers store values and do nothing; busy reads clear (page: effect unknown).
- Revision reads `0xa4`, no reduced revision, timer on line 28 on every revision (page: reduced revisions move it to 27; which products unknown).
- Entry bits 14 and 17 read 0; bit 15 ignored, every line level-triggered (page: bit 15 is the level flag, inferred from software).
- No in-service state per line; a line's message waits 50 microseconds after its previous one, except the timer's (page: real behaviour unknown).
- Line 28 ORs the timer with an undriven input (page: second source unknown).
- Blocks decode as 4 KiB; 32-bit accesses are answered, as are narrower reads of the revision and byte reads of an entry's high word; other sizes are logged and read 0 (page: extents and widths unknown).
- Lines have no polarity (page: not stated).
- Logical destinations match processors by logical id; destination 0 means id 0 even with bit 11 set (page: non-zero destinations unknown).
- Identification field is kept as written and other bits read 0; entries deliver only while bit 8 is set (page: field meaning and enable state unknown).
- CPU `+0x18` stores what is written and never resets the machine (page: bit 0 resets early boards, from the reboot code and the self-test).
- An NMI-mode entry is delivered as a fixed interrupt with its vector (page: the HAL programs entry 29 for NMI).
- Only the newest board generation's lines are wired, with bridge B's shared lines on 13 to 15 as the HAL has them, not Linux 2.6's 4 to 9 (page: defers to the interrupt page).
