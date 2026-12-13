# INT2: the Indigo interrupt controller and 8254 timer block

INT2 gathers the Indigo's local interrupt sources into two CPU interrupt lines, holds a five-bit control port and carries an
8254 timer used for the scheduler clock. It is the first-generation part of a family: the Indy and Indigo2 have INT2 and INT3
parts behind the HPC3 with different bit layouts (below). This page covers the Indigo, both the R3000 board (IP12) and the
R4000 board (IP20). The register offsets, bit meanings, grades and `ro`/`w1c` masks are in
[`registers.toml`](registers.toml); the generated reference is `registers.md`. The routing table of which device drives which bit is
[platforms/ip20/interrupts.md](../../platforms/ip20/interrupts.md). This page holds what the register file cannot say.

Labels follow [AGENTS.md](../../AGENTS.md): **established** is read in full from a shipped object or stated by a public header,
**inferred** is reasoned, **unknown** is unsettled. Nothing was measured on hardware.

## Sources

- **IRIX 6.5 IP20 boot objects** (base media, `usr/cpu/sysgen/IP20boot/`): `kernel.o` (interrupt dispatch, vector registration, clock
  routines), `sduart.a` (`zduart.o`), `gr2.a`, `lg1.a`, `io.a` (`vdma.o`), `wd93.o`, `hpcplp.o`, `if_ec2.o`. Addresses below are
  `.text` offsets in the object as linked for relocation; they are stable for that object.
- **PROM 070-8116-004**, SGI Version 4.0.5D Rev A IP20, Aug 19 1992 (sha256 `e6e1f1ed...ba97f82f`), addresses in the `0xbfc00000` window.
  The 4.0.5G image (070-8116-005) was not disassembled for this page.
- **Shipped header** `usr/include/sys/IP20.h` (revision 1.50) for names, addresses and bit masks.
- **NetBSD sgimips** `sys/arch/sgimips/dev/int2reg.h` and `int.c` (the offsets, the Indy-generation names, and the claim of a 1 MHz
  master clock); **Linux** `arch/mips/include/asm/sgi/ioc.h` (`struct sgint_regs`, the 8254 control word, the INT3 layout).
- No INT2 specification and no 8254 data sheet is held. The 8254 register layout is the standard part's and is used as such.

## Register window (established)

INT2 sits at physical `0x1fb801c0`, 64 bytes, inside the `0x1fb80000` block that the HPC1 decodes (the placement behind HPC1 is inferred from the addresses; no document states it). Every register is one byte
on a 4-byte stride in the least significant byte lane, so a big-endian CPU addresses local 0 status at `0x1fb801c3` and a
little-endian CPU at `0x1fb801c0` (header `LIO_0_ISR_ADDR`, both byte orders). The PROM and the IRIX kernel use the big-endian addresses.
The kernel always accesses INT2 with byte loads and stores (`lbu`/`sb` throughout `kernel.o`); no shipped code uses a wider
access. The PROM's one exception is that it writes the first 8254 counter at `+0x30` (lane 0) rather than `+0x33`; see "8254" below.

| Offset (BE) | Name | Access | Role |
|---|---|---|---|
| `0x03` | local 0 status | r | raw level of eight sources |
| `0x07` | local 0 mask | rw | enable per source |
| `0x0b` | local 1 status | r | raw level of eight sources |
| `0x0f` | local 1 mask | rw | enable per source |
| `0x13` | VME status | r | VME request levels; bit 0 is also the graphics slot's vertical-blanking status, high during blanking ([below](#vertical-blanking-status-in-vme-status-bit-0-established-as-software-behaviour)) |
| `0x17` | VME 0 mask | rw | which VME levels reach local 0 bit 7 |
| `0x1b` | VME 1 mask | rw | which VME levels reach local 1 bit 3 |
| `0x1f` | port config | rw | five bits: serial port select, retrace latch, power |
| `0x23` | timer acknowledge | w | write-1 strobe per timer interrupt |
| `0x27` | error status | unknown | NetBSD's Indy-generation name; unused on the Indigo |
| `0x33`,`0x37`,`0x3b`,`0x3f` | 8254 counters 0 to 2 and control | rw / w | the timer block |

## Status and mask behaviour

**Status registers: documented read-only, and a masked source still shows in them (inferred); the effect of a write is unknown.** The shipped
header marks both status bytes "(b,ro)", byte-wide and read-only (source: `sys/IP20.h`, the `LIO_0_ISR_ADDR` and `LIO_1_ISR_ADDR` lines).
The reading that a masked source still shows rests on four things. IRIX computes `status AND mask` itself (the 6.5 `IP20boot/kernel.o` local 0 handler at `.text` +0x28c8,
local 1 at +0x2a1c, each reading the status and mask bytes and ANDing them; source: the IP20 kernel board code, `lcl0_intr` and `lcl1_intr`), which a status that the part masks would not need. The
interrupt-mask diagnostic (the standalone diagnostic source's INT2 mask test) writes both masks to zero and then requires no pending
bit except the GIO ones, which its comments say may float: a floating input shows in status with the mask clear. The PROM tolerates some set
status bits with both masks zero (`0xbfc03824`). And the Entry board's FIFO handler (`lg1.a` `lightFIFO`, +0x0 of `light.o`) clears local 0
mask bit 0 and then polls local 0 status bit 0 until it falls, which only waits for something if a masked source shows. None of the four
proves it (a masked status would also pass the PROM's check), so the reading stays **inferred**. One
exception is recorded in the IRIX kernel source: the handler for local 0 notes that INT2 does not show the FIFO-full (GIO line 0) condition in
the status register although it latches the condition internally, where only masking it clears it, and treats an interrupt whose
`status AND mask` is zero as FIFO full (`lcl0_intr`, the IP20 kernel board code). So **for local 0 bit 0 the output can be asserted while its status
bit reads 0**; the other bits' behaviour is only inferred.

Shipped code does write local 0 status once: the IRIX 5.3 `lg1.a` member `lightInitInfo` reads the byte at `0x1fb801c3` after its graphics-DMA
self-test and writes it back with bit 4 cleared, at its +0x258 to +0x270 (established, from the binary; the newport repository's
`platforms/lg1/prototype-hp2-warning.md` at 5330c10 records it; the same routine then clears the MC's DMA cause register). The header calls the
register read-only and nothing else writes it, so what the hardware does with the write is **unknown**: it may be ignored or it may clear a latched
bit 4. Whether a status read has side effects is also unknown; the shipped code reads status without ill effect repeatedly
(the PROM polls local 0 bit 5 for serial input).

**Mask registers are plain 8-bit latches (established).** All bits read back what was written. A qtest should write and read `0xaa`
and `0x55` to each. Power-on value: inferred zero; IRIX zeroes all of them in `mlreset` (`0x2258..0x22fc`) and the PROM's
INT2 initialiser at `0xbfc008f8` also zeroes all four before anything enables a source, so nothing depends on a reset value.

**The MC's interrupt enable.** On the R4000 boards INT2's six outputs go to the MC, which writes them to the CPU only while `cpuctrl0` `int_en` is set ([MC short answers](../mc/README.md#short-answers-indigo-indy-and-indigo2)). The enable gates delivery, not INT2's registers: status keeps showing masked sources either way (**inferred**, as above).

**Output lines.** Local 0 asserts its CPU interrupt while any bit of `status & mask` (local 0) is set; local 1 likewise. The outputs
follow the sources: the CPU line falls when the device drops its request (inferred: every driver acknowledges in its own device, the PROM's
polled-serial loop sees the bit fall without touching INT2, and the one shipped write to a local status register, which clears bit 4 in the Entry
board's setup, is followed by an acknowledge in the MC; its own effect is unknown). The IRIX dispatchers take one
snapshot of `status AND mask`, serve it from the highest bit down, and return to the CPU-level loop, which re-reads Cause. Which register clears each
source is in the routing table.

## Which CPU interrupt each output drives

IP20 (R4000 board), **established** by the kernel's CPU-level dispatch table (`kernel.o .data+0x38`, 16-byte records indexed by the
highest set Cause pending bit, plus the lookup tables at `.data+0x340`) and the `intr` routine at `0x2740`:

| INT2 output | Cause bit | R4000 name | IRIX handler |
|---|---|---|---|
| local 0 (`status & mask`) | 10 (`CAUSE_IP3`) | IP2 / Int0 | local 0 dispatcher at `0x28c8` |
| local 1 | 11 | IP3 / Int1 | local 1 dispatcher at `0x2a1c` |
| 8254 counter 0 | 12 | IP4 / Int2 | `clock()` (`os/clock.o`) |
| 8254 counter 1 | 13 | IP5 / Int3 | fast clock |
| bus error | 14 | IP6 / Int4 | `buserror_intr` (`os/trap.o`) |
| (R4000 count/compare, internal) | 15 | IP7 / Int5 | wrapper at `0x2d30`, which calls `clr_r4kcount_intr` (`0xeebc`, writes CP0 Compare) |

The shipped header names the Cause bits `CAUSE_IP3` to `CAUSE_IP8` (bit 10 to bit 15) in its own level numbering; the R4000 manual
numbers the same bits IP2 to IP7. Cause bit 14 is bound to the bus-error handler by the dispatch table (established). No INT2 register shows a bus-error
status, and the source of the signal is not in INT2 (inferred: the MC reports the error); it belongs on the MC page.

IP12 (R3000 board), **established** from the IRIX 5.3 IP12 kernel's dispatch table (`kernel.o .data+0x70`): software interrupts on Cause bits 8 and 9, INT0 (bit 10) the R3010 FPU (`fp_intr`), INT1 local 0, INT2 local 1,
INT3 8254 counter 0 (`clock`), INT4 counter 1 (`ackkgclock`) and INT5 (bit 15) the PIC1's error line (`buserror_intr`). NetBSD's `int.c` agrees. The R4000 FPU raises its exception internally, so IP20 has no FPU line. The wiring behind
these (the FPU's `FPINT` and PIC1's `CPU.PIC.INT` are INT2 inputs) is on [the IP12 platform page](../../platforms/ip12/README.md#interrupts). The FPU line is a pure pass-through as far as software goes: the kernel never reads or writes an INT2 register for it, `fp_intr` is reached only from Cause bit 10, and INT2 has no status or mask bit for it (the FPU line reaches CPU INT0 through a PAL beside INT2, which the schematic shows; the PAL's equation is inferred, see that page). The dispatch table is at `.data+0x60` with the first record at `+0x70`.

**Local 1 bit 1, the case interlock (IP12) or GR1 mode (IP20).** The PROM sets `cpuctrl` bit 8 (GR2 GIO mode) when this bit reads 0, so a clear bit means GR2 mode and a set bit means GR1 mode or, on the Indigo, the case-interlock switch open; no other IRIX 5.3 code tests it (established for the PROM's use, [IP12 page](../../platforms/ip12/README.md#interrupts)). Unknown: which board pin or line produces the bit (no INT2 input on the HP-1 schematic carries a case switch or GR1-mode signal, only an option-resistor bank on the INT2 data lines looks strap-like), its level on a shipped Indigo and whether INT2 inverts it; it would be settled by a parts list or a read of the bit on a real R3000 Indigo.

## Vector registration in the IP20 kernel (established)

`setlclvector(vector, handler, arg)` (`kernel.o 0x23a0`) takes a vector 0 to 15 (the header's `VECTOR_*` numbers): vector `n` is
local register `n / 8`, bit `n % 8`. A non-null handler is stored in a 32-byte record per source and the mask bit is set at the
splhintr level followed by a bus flush; a null handler stores the default "stray" handler and clears the mask bit. `lclvec_init` (`0x20dc`)
preloads every record with that default. Sources with no handler print "stray local N interrupt" (strings at `kernel.o .rodata+0xe0`).

Registrations found by relocation in the shipped objects: SCSI vector 2 (`wd93_init`, `wd93intr`), Ethernet vector 3 (`if_ec2.o`
`integral_ecintr`), serial vector 5 (`zduart.o du_init`, `du_poll`), parallel (`hpcplp.o`), graphics DMA done vector 4 (`vdma.o MCIntClr`
passes a null handler, which disables the source and zeroes MC `+0x164`), and AC fail vector 13 (`mlreset` at `0x2268`, handler `0x2dc0`, which resets
the SCSI buses and prints "Power failure detected"). GIO interrupts are registered through `setgiovector(line, slot, fn, arg)` (`0x2528`): `line` 0 to 2 is the GIO bus interrupt line
(`GIO_INTERRUPT_0..2`) and `slot` 0 to 2 is the board slot (`GIO_SLOT_0`, `GIO_SLOT_1`, `GIO_SLOT_GFX`); the order is read from the out-of-range
messages at `kernel.o .rodata+0x90` ("vector") and `+0xb8` ("slot"). The three lines map to three INT2 bits and each INT2 bit is shared by
every slot: line 0 is local 0 bit 0, line 1 is local 0 bit 6, line 2 is local 1 bit 7. The function stores `(fn, arg)` at `(3 * slot + line) * 8`
bytes in a table and, the first time any slot uses a line, registers one shared handler for it (`0x2b3c`, `0x2bd8`, `0x2c84`), which walks
slots 0, 1 and 2 for that line and calls every registered handler (the line stays shared; INT2 cannot tell the slots apart). Both graphics
families register in the graphics slot: GR2 (`gr2.o gr2_init`) and Entry/LG1 (`light.o lg1_init`) put their FIFO handler on line 0 and their
retrace handler on line 2; the GIO Ethernet driver (`if_ec2.o ec_init`) uses line 1.

## The control port at `0x1f` (partly established)

The header names this register PORT_CONFIG: LEDs and serial port configuration, five bits. Observed use, all byte accesses by
read-modify-write:

- **Bit 3, vertical-retrace latch (established).** The graphics retrace handlers (`gr2.o gr2_retr_intr` at `0xa0`, `Gr2RetraceInterrupt` at `0xf4`)
  clear bit 3, flush the bus, and set it again. The pulse acknowledges the retrace interrupt on local 1 bit 7. Between retraces the bit is
  left set, and the header names it "disable/enable vert. retrace intr." A qtest should check that the pulse drops local 1 bit 7.
  On the Indy the Express driver does the same pulse on bit 0 of the IOC2 general-control word at `0x1fbd984c`; the sequences, the per-slot masks and the Newport case are on [the graphics reset and retrace latch page](../../platforms/ip22/graphics-reset-and-retrace-latch.md).
- **Bits 1 and 2, serial port select (established).** `zduart.o du_rs422` sets or clears them per port when the port mode changes. The header
  calls them RTS and TX+ of the two ports (HP1) and also LED_HEART and LED_IDLE (IP20); the kernel's LED routine does not use this register (it
  drives the console LED through the HPC1 aux register at `0x1fb801bf` bit 0, which is not INT2).
- **Bit 4, power (unknown polarity).** The PROM writes `0x16` (bits 1, 2, 4) at `0xbfc00930` in its INT2 initialiser and no shipped code
  clears bit 4. The header comment says "Power off", so clearing bit 4 is a plausible power-off request, but no shipped code does it and the
  polarity and any delay are unknown. The question of the software power-off path is filed.
- **Bit 0.** Header names it a cache-parity flag on IP20; no shipped code touches it. Unknown.

NetBSD names this offset the map polarity register and Linux the VME polarity register for the Indy generation; no Indigo code treats it that way, and the bytes at `0x13` to `0x1f` are the VME block plus this port here.

## Vertical-blanking status in VME status bit 0 (established as software behaviour)

Bit 0 of the VME status byte (`0x1fb801d3`) is the graphics slot's live vertical status. **It reads 1 while the picture is in vertical blanking and 0
while lines are being scanned out.** Three independent software uses agree:

- The Express (GR2) power-on test waits for the bit to read 0 and then for it to read 1, and a comment on the
  second loop saying it waits for vertical blanking to begin before it touches the XMAP5 colour tables; the VDMA diagnostics that read the XMAP colour table wait for 1 under a comment saying they
  wait for the vertical blanking state (`[source]` the standalone diagnostic source: the GR2 power-on test's `chk_xmap_regs`, the GR2 start/stop test
  and the GR2 skip-byte test). The header comment on the bit (`sys/IP20.h` `VRSTAT_MASK`, which calls it a "no interrupt" status) does not say which level is blanking; the diagnostics do.
- The IRIX 5.3 kernel's retrace handler (`[binary]` `IP20boot/gr2.a`, `gr2_retrace.o`, `Gr2RetraceHandler` `0x100000dc` to `0x10000104`) reads the bit and,
  while it reads 0, waits one microsecond and reads again, at most ten times; it then carries on whatever the bit says. It runs this at the head of a
  retrace interrupt, before it rewrites XMAP5 mode words. So the 0-to-1 edge of this bit and the latch in local 1 bit 7 arrive together (inferred: the
  handler would otherwise burn 10 microseconds every frame).
- The 4.0.5D PROM waits for the bit before its XMAP5 setup, with a bound (`[binary]` `0xbfc0ea9c`, taken when its second argument is 1; loop `0xbfc0ead0` to
  `0xbfc0eaf0`: at most 20000 polls with the delay routine `0xbfc0a9cc` called with 1 in between) and carries on when the bound runs out. The 4.0.5G PROM's
  Express power-on test (`0xbfc0687c`; loops at `0xbfc068f4`, `0xbfc06908`, `0xbfc06a24`, `0xbfc06a38`) has **no bound**: it spins until the bit reads 0,
  then until it reads 1, and hangs if the bit never changes.

How long it stays high: the blanking interval of the frame. The only numbers in the tree are a diagnostic's: it treats lines 1059 onwards, and lines up to
about 29, as safe for XMAP5 writes (`[source]` the XMAP5 test: `HI_FRNTPORCH_START` 1059, `HI_BCKPORCH_END` 34 less a margin of 5) with a 1024-line active
picture. The frame's total line count is in no document held and the timing images are not decoded, so a total of about 1065 is assumed here; with it, blanking is
roughly 40 lines, a few percent of the frame, under a millisecond at 60 Hz (inferred, and only as good as that assumed total). Nothing reads the bit for its
duration or its edges beyond the uses above.

The Entry (LG1) does not use it: no load of `0x1fb801d3` appears in the IRIX 5.3 `lg1.a` or `kernel.o` (the same search finds the Express handler), and in
both PROMs only the Express routines above read it. Whether the Entry board drives the line is **unknown**; the retrace latch in local 1 bit 7 is the same
GIO line 2 the Entry's retrace handler uses.

**What the model must do (inferred from the above).** Express board: raise the bit at the start of vertical blanking together with the local 1 bit 7
latch and drop it at the end, in virtual time, so that a PROM spinning in a tight loop sees 0 then 1 every frame. A model that holds the bit at 1 passes the
bounded 4.0.5D wait and hangs the 4.0.5G test at `0xbfc068f4`. A qtest can read the byte across two frame times and see both levels, and check that the
local 1 bit 7 latch sets at the 0-to-1 edge and clears only on the port register pulse. Entry board: no shipped software depends on the bit; leaving it at 1
is safe.

## 8254 timer block (established)

**The 8254 is used, by both the IRIX kernel and the PROM, so the acquisition note that its use on the Indigo was unconfirmed is
settled: it is a standard Intel 8254 behind INT2, with its counter 0 and counter 1 outputs wired to CPU interrupt lines and counter 2
as a divider.** NetBSD uses it for the clock on IP12 but not IP20 (it reads the R4000 CP0 count instead), which is why the NetBSD page
lists IP20 and IP22 without 8254 use; the shipped kernel for IP20 does use it.

Kernel clock set-up (`startrtclock`, `kernel.o 0x7544`, in `spl7`): control `0x34` (counter 0, LSB then MSB, mode 2), counter 0 loaded
with `50`; control `0xb4` (counter 2, same mode), counter 2 loaded with `200`. `stopclocks` (`0x75ec`) writes control `0x32`, `0x72`, `0xb2` (modes 1)
and acknowledges both timers. The fast clock (`startkgclock` at `0x7714`, `slowkgclock` at `0x7914`) loads counter 1 with `5000 / fasthz`
under control `0x74` and stops it with count zero. The PROM's delay routine at `0xbfc2ca70` programs counter 2 with control `0xb4` and count
`10000` (`0x2710`) and reads it after a latch command (`0x80`); it returns the ticks that elapsed during a fixed 512-iteration loop, so it calibrates a delay loop (the count of 10000 is a window, not evidence of the input rate); the PROM's INT2 init
(`0xbfc00940`) writes `0x02`, `0x42`, `0x42` to `+0x30` and `0x03` to the acknowledge register at `+0x23`.

**The R3000-board PROM's use (read 2026-11-27, [IP12 page](../../platforms/ip12/README.md#prom-delay-calibration-and-the-divisor-at-0x3809d4)).** The R3000-board PROM has the same measurement: it times a 1026-instruction ROM loop against counter 2 (control `0xb4`, count `0x2710`, latch `0x80`, two data reads low then high, then control `0xb8`; Rev C `0xbfc2c558`) and turns the elapsed count `v` into the delay constant it keeps at physical `0x3809d4`, `2 * floor(6600 * v / 68608)`. A `v` of 10 or less makes that constant zero and the PROM's next microsecond delay divides by it and traps. The three bytes to `+0x30` are in Rev C at `0xbfc005e8`, `0xbfc005f0` and `0xbfc005f8` (INT2 init `0xbfc0059c`) and in Rev D and 070-8086-002; the PROM never programs counters 0 or 1. A model needs counter 2 to count down from 10000 in step with guest instructions, and to latch on `0x80` and return the count low byte first; a count read above 10000 makes the PROM repeat the measurement forever.

**Clock rate (inferred).** The kernel divides counter 2 by 200 and treats 5000 as a rate (`5000 / fasthz`), so counter 2's output is 5 kHz and the
input is 1 MHz if counter 2 feeds counters 0 and 1 (NetBSD `int.c`, `int_8254_cal`: "Timer2 clocks timer0 and timer1", programmed that way on IP12); counter 0's divisor of 50 then ticks at 100 Hz. NetBSD and Linux both state a 1 MHz clock ("unlike in PCs it's clocked at exactly
1 MHz"). The shipped headers do not state the crystal. Counter 0 gives `HZ = 100` on IP20 (inferred from the two constants).

**Acknowledge.** `ackrtclock` (`0x76c4`) writes `1` to `+0x23` after a bus flush; `ackkgclock` (`0x76ec`) writes `2`. The header calls the register "clear timer
2 bits (ws)", a typo for timers 0 and 1: its macros are `ACK_TIMER0 0x1`, `ACK_TIMER1 0x2`. It is a strobe, not a mask: writing a bit clears that timer's
pending interrupt; writing zero bits changes nothing. Reading the register is not done by any shipped code.

**Interrupt behaviour.** The interrupt is raised by the counter output going high (rate-generator output of mode 2) and held until acknowledged;
the CPU line stays asserted until the strobe, which is why every handler's first act is to acknowledge. The model should latch the rising edge of
the output per timer and clear on the strobe. Whether the output edge or level is latched is unknown; the shipped code is consistent with either.
NetBSD's note says "int2 doesn't like counting down from one, but two works", so a counter loaded with 1 should not be assumed to produce an edge.

## INT2 and INT3

The Indy and Indigo2 replace the Indigo's INT2 with one in the IOC family reached through HPC3's peripheral bus; NetBSD puts the Indigo2 part at `0x1fbd9000` and the Indy part at `0x1fbd9880` and calls both INT2. Linux `struct sgint_regs` gives the layout those parts share: local 0 and local 1 status and mask at
the same byte offsets (`+3`, `+7`, `+0xb`, `+0xf`) as the Indigo, then a VME status and two mask registers, a polarity register, the timer clear,
an error status ("reserved on INT2") and the 8254 at `+0x33` onward. The source bits differ: on those parts local 0 is FIFO full, SCSI 0, SCSI 1,
Ethernet, graphics DMA, parallel port, second HPC, and an LIO2 line; local 1 is ISDN, power, ISDN, LIO3, HPC3, AC fail, video and GIO2. The two
tables differ at bits 1, 2, 5 and 6 of local 0 and at bits 0, 1, 2 and 4 of local 1. Local 0 bit 0 (FIFO), 3 (Ethernet) and 4 (graphics DMA) and local 1 bits 5, 6 and 7
(AC fail, video, GIO 2) carry the same names, and local 0 bit 7 and local 1 bit 3 are the mappable-interrupt groups on both (NetBSD `int.c`), so the Indigo still cannot reuse an Indy table. Neither the Indy's mappable interrupts nor the power-button
interrupt exist on the Indigo; the Indigo's `0x13` to `0x1f` are the VME block and the port register.

### Serial controller interrupt on the Indy and Indigo2 (IP22, IP24)

The Z85C30's interrupt output is mappable interrupt 0, bit 5. The path is: map status `+0x13` bit 5 (Linux `vmeistat`, NetBSD `INT2_MAP_STATUS`),
enabled by map mask 0 `+0x17` bit 5 (Linux `cmeimask0`), ORed into local 0 status `+3` bit 7, enabled by local 0 mask `+7` bit 7, and from local 0 to
R4000 IP2 (Cause bit 10). With the block at `0x1fbd9880` those are status `0x1fbd9893`, map mask `0x1fbd9897`, local 0 status `0x1fbd9883`, local 0 mask
`0x1fbd9887`. The chip's registers are at `0x1fbd9830` (see [the Z85C30 page](../z85c30/README.md#indy-and-indigo2-ip22-and-ip24)).

| Fact | Grade (QEMU rating) | Source |
|---|---|---|
| Serial is map-0 bit 5; Linux numbers it `SGINT_LOCAL2 + 5` and enables it by setting `cmeimask0` bit 5 and local 0 mask bit 7 | established (*software expectation*) | Linux `arch/mips/include/asm/sgi/ip22.h` (`SGI_SERIAL_IRQ`), `arch/mips/sgi-ip22/ip22-int.c` (`enable_local2_irq`, `indy_local0_irqdispatch`); NetBSD `hpc.c` gives the `zsc` entry irq 29 (24 + 5) |
| IRIX registers `setlclvector(21, du_poll, 0)`; vector 21 is group 2 (map 0) bit 5, since `setlclvector` takes group = vector >> 3 and bit = vector & 7 | established (*software expectation*) | 6.5.22 IP22 `zduart.o` `du_init` `0x868`, call at `0x940`; `kernel.o` `setlclvector` `0x4344`, group 2 case `0x44f4`..`0x4518` |
| `setlclvector` for group 2 sets the bit in the byte at base `+0x17` (map mask 0); the local 0 bit 7 path is installed once by `mlreset` with `setlclvector(7, handler at .text 0x4e18)`, whose body reads base `+0x13` AND base `+0x17` and serves the highest set bit first | established (*software expectation*) | `kernel.o` `0x4344`, `mlreset` call at `0x4154`, handler `0x4e18`..`0x4f60` |
| The SCC drops its request when its causes are cleared; no INT register is written to acknowledge it | inferred (*inferred*): Linux uses a level handler with no acknowledge in INT; `du_poll` was not read in full | `ip22-int.c` |
| Base selection: IRIX and the PROM use `0x1fbd9880` when the IOC ID byte at `0x1fbd985b` has bit 5 set (IRIX tests the chip revision field, bits 7:5, equal to 1) and `0x1fbd9000` otherwise; NetBSD uses `0x1fbd9000` for Indigo2 and `0x1fbd9880` for Indy; Linux uses `0x1fbd9880` for both | established (*software expectation*) for the selection; which Indigo2 boards take which base is unknown (the same block decodes at both is inferred, since Linux and NetBSD both boot an Indigo2) | `kernel.o` `getsysid` `0x34f0`..`0x3588`, `setlclvector` cases `0x4448`, `0x4480`, `0x44f4`; PROM 5.3 Rev E `0xbfc00cb4`..`0xbfc00cd4`; NetBSD `int2reg.h` |
| The PROM zeroes the four mask registers (`+7`, `+0xf`, `+0x17`, `+0x1b`) and writes `0x1e` to the polarity register `+0x1f` at start-up; `0x1e` leaves bit 5 clear | established (*software expectation*) for the writes; what a set polarity bit does is unknown | PROM 5.3 Rev E `0xbfc00cdc`..`0xbfc00cec` |
| Neither the PROM's early console routine (`0xbfc03e00`..`0xbfc03fec`) nor IRIX `du_init` writes the SCC's own interrupt vector register (write register 2), so no vector comes from the chip; the "vector" is the INT line above | established for those two routines (*software expectation*) | PROM 5.3 Rev E, `zduart.o` |

On the Indigo2 the three GIO interrupt lines are shared across the graphics slot and the expansion slots; a separate word at `0x1fbd9900` says which slot is asserting. That demultiplexing is on [the Indigo2 GIO graphics slots page](../../platforms/ip22/gio-graphics-slots.md#interrupts).

## What a qtest can discriminate

- Mask registers: byte write then read of `0xaa`, `0x55`, `0xff`, `0x00`.
- Status registers: a source line raises its bit regardless of the mask (inferred; the exception is local 0 bit 0, above); the CPU output follows
  `status & mask`. What a write does is unknown, so a qtest should not assert it (a model may ignore writes).
- Timer acknowledge: write `1` drops timer 0's output, `2` drops timer 1's; writes of zero do nothing.
- Port register bit 3 pulse clears local 1 bit 7.
- 8254: control `0x34` then two byte writes to counter 0 load a 16-bit divisor; counter 2 loaded with `200` and counter 0 with `50` yield 100 Hz at a 1 MHz input.

## Review (2026-11-23)

Independent review of `dabb2b8e` (this page, `registers.toml`, `questions/int2.md`) and `0ae35d94` (`platforms/ip20/interrupts.md`), against the
IP20 `kernel.o` and PROM 070-8116-004 (4.0.5D, sha256 `e6e1f1ed...ba97f82f`) at the cited addresses, and NetBSD `int2reg.h`/`int.c` and Linux `ioc.h`.
Confirmed by re-reading the code: the 8254 lane (`+3`, `+7`, `+0xb`, `+0xf`), the clock set-up constants and control words, the acknowledge strobe values,
the PROM timing routine, the CPU line map (dispatch-table relocations name `clock`, `ackkgclock`, `buserror_intr`), the three GIO lines, the port bits
and the PROM's three `+0x30` writes. Corrected: the Indy-generation comparison (local 1 bits 5, 6, 7 and the mapped groups match, not "nearly every bit"),
the count/compare handler address, the PROM timing routine's purpose (a delay-loop calibration, which does not discriminate the input rate), and the grade
of the unmasked-status reading (inferred). The 4.0.5G image (070-8116-005) was not found: the Library holds only the 4.0.5D image by part number
(plus an unrelated parts list entry), so no 4.0.5D/4.0.5G comparison of the INT2 code was possible; the existing 4.0.5G notes in
[prom-software.md](../../platforms/ip20/prom-software.md) do not cover INT2. Not checked: the shipped header's wording (restricted tree not opened), IP12.

## Open

See [questions/int2.md](../../questions/int2.md).
