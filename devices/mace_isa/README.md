# mace_isa

MACE ISA control block (peripheral controller sub-block 001): the ring base with the external reset, the miscellaneous control, the interrupt status and mask, the DP-RAM and the parallel port DMA channel. Offsets are from the block base (constant BASE). The serial port DMA pages of the same block are in mace_serial_dma.

Also known as: MACE peripheral controller, MACE ISA interface, the peripheral ring base, MACE interrupt status and mask (`MACE_ISA_INT_STAT`, `perif.ctrl`), O2 LED and flash-write control, the parallel port DMA channel.

Source: published MACE 2.0 I/O ASIC specification (printed pages 121 to 135, 147, 167, 170, 179 and 181), public Linux O2 interrupt code, and OpenBSD and NetBSD O2 MACE drivers.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

In the sections below, [mace] is SGI, *MACE I/O ASIC Specification*, chip revision 2.0, July 16, 1996 (printed
pages are cited; the block is chapter 5, printed pages 121 to 135, plus pages 170, 179 and 181). The IRIX and Linux
facts are software expectations from their public source.

## Register layout

- All registers are 64-bit aligned and are read and written with 64-bit programmed I/O; undefined bits read zero
  (established, [mace] 122). The block is four 16 KiB register pages: the control registers and DP-RAM at `0x0`, the
  parallel DMA registers at `0x4000`, the serial 1 and serial 2 ring registers at `0x8000` and `0xc000`. Gaps and unused
  space inside a page alias existing registers (established, [mace] 122; the block is at `0x1f310000`, [mace] 181,
  tables 91 and 92). Which register a given gap offset aliases is not printed (unknown; would be settled by reading a gap
  offset after writing distinct values to the registers, on a part).
- DP-RAM (`0x2000` to `0x3ff8`, 1024 doublewords): PIO writes need miscellaneous control bit 6 (established, [mace] 122
  and 124). Neither the 4.18 PROM nor IRIX was found to read or write it (inferred): no access or constant address in
  `0x1f312000` to `0x1f313fff` appears in the census ([the MACE page](../mace/README.md)), in a rescan of `ecplp.o`,
  `mace.o`, `kernel.o` and `ide.IP32` for `lui`/`ori` pairs, in the 6.5.22 `unix.IP32`, or in a constant-tracking trace
  of the PROM's three segments, `ide.IP32` and `symmon.IP32`. The IRIX headers define the range and the enable bit, and
  no IRIX source that uses them was found. A pointer built at run time would be missed. The specification's only other
  DP-RAM text concerns the Ethernet block's own store (printed pages 84 and 86).
  **Contents after reset: unknown.** The specification prints no reset value for the range, and no software was found
  that reads it before writing it.

## Reset values

- Ring base and external reset: reset 1 (bit 0 set), reserved bits and base field zero (established, [mace] 123,
  table 53).
- Miscellaneous control: reset `0x20`, only bit 5 set, which the table defines as the green LED disabled (established,
  [mace] 124, table 54).
- Parallel DMA control and status: reset `0x4`, channel reset set, enable and direction clear; the two context
  registers reset to unspecified (printed X) (established, [mace] 132, tables 65 and 66). The diagnostic register
  resets to zero (established, [mace] 132, table 67).
- Interrupt status and mask: the specification prints no reset value for the mask, and status bits follow their
  sources (see Interrupts). Unknown: the mask reset value; the held specification's table 52 and interrupt table (printed pages 122 and 125) print
  none, and it has no logic description to give it. A read of the mask before any software write on a real machine would settle it. Linux writes the
  whole mask to zero at interrupt setup (established, `ip32-irq.c` `arch_init_irq`). IRIX 6.5.22 only read-modify-writes
  it (`mace_mask_enable`, `mace_mask_update` at `0x80033250`, the PS/2 and audio code; `mace_mask_write` at `0x800332ec`
  has no direct caller) and no constant-address mask access was found in the 4.18 PROM, so IRIX expects the bits it does
  not own to be clear already (inferred, `unix.IP32`).

## Bring-up sequence

- The specification's start-up statement is the reset bit: the external serial and parallel controller stays in reset
  while bit 0 of the ring base is set, and software releases it by writing zero (established, [mace] 123). It gives
  no rule for when the ring base may change while a ring channel is enabled (unknown; would be settled by writing a new
  base on a part with a serial channel enabled and reading the ring traffic).
- Its software appendix (printed pages 134 and 135) has a parallel output example: write the control register with the
  reset bit and then zero, build context A (and context B when the buffer crosses a 4 KiB page, the last context with the
  last flag set, an unused context zero), then write the enable bit (established as the specification's example, not as
  a hardware rule). The example puts the byte count in the length field. Table 65 and both drivers that program the
  engine write the count minus one (established from software: IRIX `ecplp.o` `plp_dmaxfr` at `0x1c04`,
  IP32 build, and Linux `parport_ip32.c`), so the example is taken to be wrong (inferred).
- IRIX `ecplp.o` (6.5.30, IP32) drives the engine. `plp_reset` (`0x2718`) pulses the port's control register, resets the
  contexts (control bit 2 set then cleared) and releases ring-base bit 0. `plp_io` (`0x15ac`) writes the direction bit
  (input only), sets the ECR's DMA enable and then the enable bit; `plp_dmaxfr` then writes contexts A and B alternately,
  one chunk of at most 4 KiB each (cut at page boundaries on output) with the last flag on the final one, and unmasks status bit 17 or 18 for each
  (established). Linux writes its first two contexts before the enable bit and supports output only (established).
- IRIX allocates an eight-page contiguous buffer, writes its 32 KiB-aligned physical address as one 64-bit store
  (bit 0 clear) and flushes the bus; the diagnostic monitor also writes zero and prints "ISA Bus and Parallel Port
  reset negated" (established; [the MACE page](../mace/README.md#other-sequences-established)).
- Linux programs the ring base from the audio driver and sets and clears
  mask bits per source as each driver requests its interrupt (established, `sgio2audio.c`, `ip32-irq.c`).

## Interrupts

- All causes are bits of one 32-bit status register at `0x10` and a mask at `0x18`. Bits 0 to 7 (audio) OR into
  CRIME slot 6, bits 8 to 15 (calendar clock, keyboard and mouse requests and polls, three compare timers) into slot
  5, and bits 16 to 31 (parallel and serial) into slot 4. A group signals CRIME whenever its level changes (established,
  [mace] 125 and 179).
- Only bits 16, 22 and 28 are read/write (the parallel device request and the two transmit pair requests); every other
  listed bit is read-only (established, [mace] 125), so it is cleared at its source (inferred; page 62 says only that
  interrupts are still cleared within the individual subsystems).
- Linux treats the edge-triggered sources by reading the status register and writing it back with that bit cleared,
  and unmasks by setting the mask bit; the others only mask (established, `ip32-irq.c`).
- The keyboard and mouse poll flags (bits 10 and 12) exist so that the hard clock interrupt handler can service those
  ports without taking their interrupts; the specification's handler example tests them (established, [mace] 133 and
  134, section 5.7.1). Whether the polls also raise the slot 5 group when unmasked is not stated (unknown; would be settled by reading the CRIME slot 5 source on a part with only a poll bit set and unmasked, both port interrupt enables clear); see
  [mace_ps2](../mace_ps2/mace-ps2.md#interrupt-requests).
- The per-source meanings and which block owns each: audio in [mace_audio](../mace_audio/mace-audio.md#interrupts),
  PS/2 in [mace_ps2](../mace_ps2/mace-ps2.md#interrupt-requests), serial in
  [mace_serial_dma](../mace_serial_dma/mace-serial-dma.md#interrupt-causes), timers in [mace_timer](../mace_timer/README.md).
- The interrupt masks the group, not the source condition: masking a bit does not clear its cause (inferred; the
  specification states the clearing rule per block only).

## DMA and descriptor formats

- Ring buffers: eight 4 KiB rings share the 32 KiB block at the ring base: audio input, audio output 1 and 2, a
  scratch page, then the serial rings; a ring entry address is `base[31:15] | ring ID | pointer[11:5] | 00000`
  (established, [mace] 123; see [mace_serial_dma](../mace_serial_dma/mace-serial-dma.md#ring-placement) and
  [mace_audio](../mace_audio/mace-audio.md#dma-rings)).
- Parallel port DMA uses two context registers (A and B) holding a 32-bit base address, a 12-bit length minus one and
  a last flag in bit 63 that pulses terminal count to the parallel device at the end of the buffer. A context
  must not cross a 4 KiB page, may be byte aligned on output and must be 64-byte aligned on input; each context
  interrupts separately when exhausted, and software chains contexts (established, [mace] 132 and 133, tables 65
  and 66). The engine supports the ECP1284 and EPP data phases only (established, [mace] 132).
- The parallel port cannot overflow or underflow: when the internal buffers are full or empty it ignores the
  external port's transfer requests until they drain, and an engine with no valid context idles until software
  supplies one (established, [mace] 133).
- A memory error during parallel DMA is fatal and stops the channel (status bit 19, established, [mace] 125).
- Table 67 calls the diagnostic counter the bytes left in the current context. To compute the residue of an active
  context, IRIX `plp_dmaxfr` and Linux `parport_ip32_dma_stop` both add one to it (inferred from software that it reads as
  bytes left minus one), while IRIX `plp_tmout` (`0x11a0`) subtracts it unchanged from the length when it copies out
  received data. Which the part does is unknown; a diagnostic read of a stalled transfer of known length would settle it.
- Status bits 17 and 18 (context A and B exhausted) clear by a write of one, a read, or the next context: **unknown**.
  The bits are read-only (printed page 125), and the parallel pages (132 and 133) give no clearing rule. The write-one
  rule on printed page 72 belongs to the Ethernet status register and the read-clear rule on page 36 to the video
  channel status register. IRIX `plpintr` (`ecplp.o` `0xf80`) writes this register once, with bit 16 cleared and the rest
  written back as read, so it never writes a one to 17 or 18 on purpose. It clears the finished context's bit in its
  software copy of the mask and calls `mace_mask_update`; `plp_dmaxfr` sets that bit again after it writes the next
  context (`0x1f30` to `0x1f50`). Inferred from that order: the status bit is down when the context is refilled. A read
  of the status register after a context completes and before its refill, on a part, would settle it.
- After a context reset, the first context software writes is A (**established from software**, not from the
  specification). `plp_reset_dmacntxts` (`ecplp.o` `0x2300`) sets the next and the current context index to 0; the
  enable does not reset the index. In both directions `plp_io` (`0x15ac`) sets the DMA enable bit before it calls
  `plp_dmaxfr`, which writes context A at
  `0xbf314000`, then B at `0xbf314008`, alternating. The specification's example (printed pages 134 and 135) writes A
  and B before setting the enable bit. Unknown: which context the engine takes first when both are valid; a capture of
  the first context transferred on a part would settle it.

## Byte order

- The bus is big-endian only (established, [mace] 170, section 10.1.1.1). Registers are 64-bit words.
- The ISA registers behind the Super I/O are 8-bit, one per 256-byte slice (established, [mace] 133; see [mace_isa_ext](../mace_isa_ext/README.md)).

## Error behaviour

- Memory errors during parallel and serial DMA are reported as read-only status bits (19, 23, 29) and are fatal: DMA
  stops (established, [mace] 125). See the serial block for recovery.
- The miscellaneous register's flash write enable sends writes to a bit bucket when clear (established, [mace] 124),
  and the flash interface accepts single-byte writes only; reads may be one to eight bytes (established, [mace] 133).
- The specification defines only 64-bit access ([mace] 122). Shipped software also uses 4-byte accesses to the ring base
  and this register, with the high word at `+0` and the low word at `+4` of each register (established, addresses below):

  | physical address | direction | object | instruction addresses |
  |---|---|---|---|
  | `0x1f310000`, `0x1f310004` (ring base) | write | PROM image, main segment | `0x81009d10`, `0x81009d0c` |
  | `0x1f310000`, `0x1f310004` | read | PROM image, main segment | `0x8101ec20`, `0x8101ec24` |
  | `0x1f310000`, `0x1f310004` | write | `ide.IP32` | `0xa00e2600`, `0xa00e25fc` |
  | `0x1f310000`, `0x1f310004` | read | `ide.IP32` | `0xa00ff5f0`, `0xa00ff5f4` |
  | `0x1f310008` (misc, high word) | read | PROM image, first stage | `0xbfc00acc`, `0xbfc00b14`, `0xbfc00c8c` |
  | `0x1f310008` | write | PROM image, first stage | `0xbfc00ae4`, `0xbfc00b28`, `0xbfc00c9c` |
  | `0x1f31000c` (misc, low word) | read | PROM image, first stage | `0xbfc00ad0`, `0xbfc00b18`, `0xbfc00c88` |
  | `0x1f31000c` | write | PROM image, first stage | `0xbfc00af4`, `0xbfc00b30`, `0xbfc00c94` |
  | `0x1f31000c` | read | PROM image, main segment | `0x81023e5c` |
  | `0x1f31000c` | read | `ide.IP32` | `0xa00fcecc` |

  Outside this block the one other 4-byte use found is the Ethernet driver's write-buffer flush, two writes and a read at
  `0x1f304018` (`if_me.o` `0x2058` to `0x2060`, [the audio page](../mace_audio/mace-audio.md)). No halfword or byte
  access to an internal MACE peripheral register was found, and every other traced access to the interrupt status and
  mask, parallel and serial DMA, PS/2, I2C and timer registers is 8 bytes wide, including those made through the PROM's
  and `ide.IP32`'s 64-bit access helpers (inferred: the census and the trace follow constant addresses, so a pointer
  taken from a record at run time would be missed). The byte-wide external window is on
  [its own page](../mace_isa_ext/README.md#byte-order). What a byte or halfword access to an internal register does is
  unknown.
- The status table types bits other than 16, 22 and 28 read-only ([mace] 125), so a write should not change them
  (inferred). IRIX `plpintr` and Linux's edge-source acknowledge write the whole word back with one bit cleared, so both
  expect the other bits' read values to be harmless to write and a written zero to clear bit 16 (inferred from software,
  `ecplp.o` `0xf80`, `ip32-irq.c`). What writing one to bit 16 does is unknown; a write and read-back on a part would
  settle it.

## Timing and ordering

- The mask and status registers are separate: software reads status, dispatches, and the owning block clears its
  cause (established, [mace] 61 and 125).
- The specification gives no latency for any bit of the status register (established, [mace] 125).

## Revision differences

- The specification (revision 2.0) has no ISA revision notes and its bug list is for the PCI host bridge only
  (established, [mace] 167).
- IRIX tests bit 4 of the ring-base register as a revision flag for its PS/2 driver, and `ide.IP32` tests the same bit
  (`0xa00ff60c`); the bit is reserved in the specification (established; see
  [mace_ps2](../mace_ps2/mace-ps2.md#revision-differences)).
- Unknown: whether anything else in this block differs between MACE 1.0 and 2.0; would be settled by the MACE 1.0
  specification (not held).

## Software expectations

- IRIX `mace_intr` reads the status register, calls each registered handler whose mask intersects it, or for a
  threaded handler clears its bits in the mask and wakes the thread; `mace_intr` itself writes no status, though the
  parallel handler `plpintr` does (established, [the MACE page](../mace/README.md#interrupts-established-mace_intr-setmaceisavector-mace_mask_)).
- The specification names bit 4 "Red LED Enable" and bit 5 "Green LED Enable", 0 enabled (colour active) and 1
  disabled, so the bits are active low (established as the specification's statement, [mace] 124, table 54; the public
  Linux header agrees). IRIX sets the LEDs by clearing or setting the red and green bits of the miscellaneous register;
  clear lights, set extinguishes (established; polarity conflict in questions/mace-register-conflicts.md). The
  code evidence for active low: the standalone PROM's LED-on routine sets both bits and then clears the requested ones, and its LED-off
  routine sets them; the kernel's `set_leds(0)` sets only the red bit and any other argument clears both, which makes
  its stated rule (the kernel never lights red alone and never turns the LED off) hold only if clear means lit; the PROM
  debug-card diagnostics also set a bit to turn that LED off. Against it: the register's header comment in the same
  source says 1 illuminates, and NetBSD's header comments say the same. The code agrees with the specification, so active
  low stands (established for the code, established for the specification's table).
- The board has one front LED that shows red, green or amber (both), and bit 4 drives red and bit 5 green (inferred).
  SGI's troubleshooting chart (established, from the guide's figures) reads solid red as CPU module failure, solid amber as system board failure, blinking amber
  as memory diagnostic failure and takes solid green as the starting point for display, keyboard and mouse faults (*O2 Workstation Hardware Reference Guide*, 007-3275-003,
  Figures 4-1 and 4-2, printed page 102). The code matches under active low: reset `0x20` leaves only red lit; the first
  stage and the firmware entry clear both bits ([sloader](../../software/firmware/ip32/prom-sloader.md),
  [start](../../software/firmware/ip32/prom-firmware-start.md)); the memory-test failure loop toggles both
  ([post1](../../software/firmware/ip32/prom-post1.md)); the maintenance menu clears bit 5 and leaves bit 4 set
  ([console](../../software/firmware/ip32/prom-firmware-console.md)).
- Linux reads and writes the status and mask registers for its interrupt chip, the ring base for the audio driver, and the miscellaneous register for the eight-byte access described below (established, public Linux O2 code).

- The stock IP32 PROM reaches the miscellaneous control register with four-byte accesses at physical `0x1f310008` and `0x1f31000c` (the two halves of the 64-bit register on the big-endian bus), then a read-modify-write that keeps the first word and clears bits 4 and 5 (the LEDs) in the second; the sequence repeats after a callback and the immediate sequence does not sample the identity bit 3 (established, PROM disassembly). Public Linux (64-bit kernel build, an eight-byte stride for the field), OpenBSD and NetBSD use eight-byte reads and writes of this register (established). The PROM's password test relies on bit 1 appearing in the word at `0x1f31000c` (see [Password-clear input](#password-clear-input)), so the low half is taken to be at `+0xc` (inferred). No capture measures the byte strobes of a four-byte write.
- The register's reset value is 0x20 (only green LED disable set); bit 2 resets low (identity line held low) and bit 3 (sampled line) reads low at reset (established, printed pages 122 and 124). The calendar-clock module, not the Number-In-a-Can line, holds the system serial number and Ethernet address per printed page 121; the cited pages do not name the fitted identity part or its contents. The one-wire part's timing and content are on [the DS2502 page](../ds2502/README.md).


## Errata and driver workarounds

- None in the specification for this block (established, [mace] 167 lists host-bridge bugs only).
- IRIX reads ring-base bit 4 as a revision flag (see above).
- In the output path `ecplp.o` can wait between setting the enable bit and writing the first context: when the external
  variable `plpwardelay` is nonzero, `plp_io`
  calls `plp_war_delay` (`0x2f50`), which in FIFO mode polls the port status register (`0x380100`) a bounded number of
  times until the peripheral is not busy (established). What fault it works around is unknown; a description of the
  `plpwardelay` setting would say.

## Board wiring

- The external ISA bus carries a TI Super I/O with two 16550 UARTs and an IEEE 1284 parallel port, a Dallas calendar
  clock, a Flash-ROM of 512 KiB to 2 MiB, a Number-In-a-Can serial PROM line and an optional game-port chip select
  on address line 20 (established, [mace] 121 to 126). The Super I/O's clock input is 22 MHz (established, [mace] 126,
  block diagram).
- CRIME slots 4, 5 and 6 carry the three interrupt groups (established, [mace] 179).
- The parallel connector is an IEEE 1284-C 36-pin port: pins 1 to 5 are BUSY, SELECT, nACK, nFAULT, pERROR, 6 to 13
  DATA 1 to 8, 14 nINIT, 15 nSTROBE, 16 nSELECTIN, 17 nAUTOFD, 18 host logic high, 36 peripheral logic high, and 19 to
  35 signal grounds (established, SGI *O2 Workstation Hardware Reference Guide*, 007-3275-002, 1996, appendix A,
  table A-2, printed pages 182 and 183).
- Bits 4 and 5 of the miscellaneous register drive the red and green halves of the front LED, active low (inferred; see
  [Software expectations](#software-expectations)).
- A jumper on the system board disables the PROM's maintenance password (the PROM's reaction is established from software; the jumper's wiring to bit 1 is inferred; see
  [Password-clear input](#password-clear-input)).

## Password-clear input

- Table 54 names bit 1 of `0x1f310008` "External password clear enable", 1 enabled and 0 disabled, read-only, reset 0
  (established, [mace] 124). It names no connector or polarity.
- The O2 has a password jumper on the system board, with the same pins for R5000 and R10000 modules (established, *O2
  Workstation Hardware Reference Guide*, 007-3275-003, printed pages 109 to 112). That it feeds bit 1 is inferred.
- The 4.18 PROM treats bit 1 reading **zero** as the bypass jumper being on: the test at `0x81023e58` answers yes when the
  bit is clear, and its callers then refuse to set a password (`0x810258c8`, "Password bypass jumper on. Cannot set PROM
  password.") or do not enforce the stored one (`0x81025b88`) (established from software, image sha256
  `11230c35...`). The same test lets a serial `console` setting still bring up the display
  ([GBE notes](../../software/firmware/ip32/prom-firmware-gbe.md)).
- So a board in normal use should read 1 (inferred). This reads against the table's "enabled" for 1. Reading
  `0x1f31000c` on an O2 with the jumper in each position would settle the level and which position is which.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA and descriptor formats](#dma-and-descriptor-formats) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | Unknown: whether this block of MACE 1.0 differs from 2.0 (the 2.0 specification has no ISA revision notes); would be settled by a MACE 1.0 specification (none held) or a first-revision O2 capture - see [Revision differences](#revision-differences) |
| software expectations (IRIX, PROM, Linux) | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: the block has no pixel or numeric data path |
| algorithms | Not applicable: the block only groups and masks interrupt bits and chains DMA contexts; it runs no hash, CRC or filter |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at b2da868a4cdb on 2026-12-24: 8 gaps fixed, 11 hardware-only, 13 model approximations listed below.

- Mask resets to 0 in the model; the page leaves the mask reset unknown. Partial: the mask's power-on value.
- Status powers on as 0x1400 in the model (poll bits 10 and 12 set while the PS/2 ports are idle); the page prints no status reset. Partial: the status value after reset.
- Poll bits 10 and 12 do not raise CRIME slot 5 when unmasked. Partial: whether the polls raise slot 5 when unmasked.
- Misc bits 6, 7 and 8 (DP-RAM enable, timer test, SA20 enable) are not modeled: writes are logged and dropped, reads are zero. The page states them as established.
- DP-RAM is absent: reads are zero and writes are dropped. Partial: DP-RAM contents after reset and which software reads them.
- Parallel DMA registers at 0x4000 to 0x4018 are absent and read zero; the control register reads 0 where the page gives reset 0x4 (established).
- No parallel engine exists, so status bits 16 to 19 never set. The page gives their meanings as established.
- Writes to status bits 0 to 12 and 16 to 19 are logged and have no effect. Partial: what writing one to bit 16 does.
- Ring base changes to bits 31:15 are refused, and logged, while any serial channel is out of reset. Partial: whether the ring base may change while serial channels run.
- Byte, halfword and word accesses to ring base, status and mask read zero and writes are dropped, so the word writes to ring base in `ide.IP32` do nothing, against the page's inferred expectation. Partial: what narrow accesses do on a part.
- Miscellaneous register with the O2 word option: the high half of a 4-byte read is zero and the low half is the register; without the option a 4-byte access is a bus error. Partial: the high-half value of a 4-byte read.
- Miscellaneous bit 1 takes its level from the launcher, with no QEMU default. Partial: the level a board in normal use reads, and which jumper position gives it.
- Gap offsets read zero and do not alias another register. Partial: which register each gap offset aliases.
