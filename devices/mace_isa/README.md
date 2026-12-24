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
  and 124). What it holds, who else reads it and its reset contents are not stated, and no shipped routine reaches it by
  a constant address (the census, [the MACE page](../mace/README.md)); unknown. It would be settled by the routines that
  take the address from a driver record (open question in questions/README.md). The held MACE specification lists the range only as "DP-RAM Programmed IO access" (table 52, printed page 122) and its only other DP-RAM text concerns the Ethernet block (printed pages 84 and 86), so it does not settle this.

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
  none, and it has no logic description to give it. A read of the mask before any software write on a real machine would settle it. A guest cannot assume zero:
  IRIX and Linux both write the mask before enabling a source, so neither depends on the reset value (established).

## Bring-up sequence

- The specification's start-up statement is the reset bit: the external serial and parallel controller stays in reset
  while bit 0 of the ring base is set, and software releases it by writing zero (established, [mace] 123). It gives
  no rule for when the ring base may change while a ring channel is enabled (unknown; would be settled by writing a new
  base on a part with a serial channel enabled and reading the ring traffic).
- Its software appendix (printed pages 134 and 135) has a parallel output example: write the control register with the
  reset bit and then zero, build context A (and context B when the buffer crosses a 4 KiB page, the last context with the
  last flag set, an unused context zero), then write the enable bit (established as the specification's example, not as
  a hardware rule). The example puts the byte count in the length field where table 65 says count minus one; which the
  part decodes is unknown. No shipped software is known to drive this engine, so only a one-byte transfer on a part,
  or a parallel driver found through the driver-record route above, would settle it.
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
  listed bit is read-only and cleared at its source (established, [mace] 125).
- Linux treats the edge-triggered sources by reading the status register and writing it back with that bit cleared,
  and unmasks by setting the mask bit; the others only mask (established, `ip32-irq.c`).
- The keyboard and mouse poll flags (bits 10 and 12) exist so that the hard clock interrupt handler can service those
  ports without taking their interrupts; the specification's handler example tests them (established, [mace] 133 and
  134, section 5.7.1). Whether the polls also raise the slot 5 group when unmasked is not stated (unknown); see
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

## Byte order

- The bus is big-endian only (established, [mace] 170, section 10.1.1.1). Registers are 64-bit words.
- The ISA registers behind the Super I/O are 8-bit, one per 256-byte slice (see [mace_isa_ext](../mace_isa_ext/README.md)).

## Error behaviour

- Memory errors during parallel and serial DMA are reported as read-only status bits (19, 23, 29) and are fatal: DMA
  stops (established, [mace] 125). See the serial block for recovery.
- The miscellaneous register's flash write enable sends writes to a bit bucket when clear (established, [mace] 124),
  and the flash interface accepts single-byte writes only; reads may be one to eight bytes (established, [mace] 133).
- What a narrower access than 64 bits does to these registers, and what a write to a read-only bit does, is not stated
  (unknown, [mace] 122); would be settled by a hardware capture.

## Timing and ordering

- The mask and status registers are separate: software reads status, dispatches, and the owning block clears its
  cause (established, [mace] 61 and 125).
- The specification gives no latency for any bit of the status register.

## Revision differences

- The specification (revision 2.0) has no ISA revision notes and its bug list is for the PCI host bridge only
  ([mace] 167).
- IRIX tests bit 4 of the ring-base register as a revision flag for its PS/2 driver; the bit is reserved in the
  specification (established; see [mace_ps2](../mace_ps2/mace-ps2.md#revision-differences)).
- Unknown: whether anything else in this block differs between MACE 1.0 and 2.0; would be settled by the MACE 1.0
  specification (not held).

## Software expectations

- IRIX `mace_intr` reads the status register, calls each registered handler whose mask intersects it, or for a
  threaded handler clears its bits in the mask and wakes the thread; nothing writes the status (established, [the MACE page](../mace/README.md#interrupts-established-mace_intr-setmaceisavector-mace_mask_)).
- The specification names bit 4 "Red LED Enable" and bit 5 "Green LED Enable", 0 enabled (colour active) and 1
  disabled, so the bits are active low (established as the specification's statement, [mace] 124, table 54; the public
  Linux header agrees). IRIX sets the LEDs by clearing or setting the red and green bits of the miscellaneous register;
  clear lights, set extinguishes (established; polarity conflict in questions/mace-register-conflicts.md). The
  code evidence for active low: the standalone PROM's LED-on routine sets both bits and then clears the requested ones, and its LED-off
  routine sets them; the kernel's `set_leds(0)` sets only the red bit and any other argument clears both, which makes
  its stated rule (the kernel never lights red alone and never turns the LED off) hold only if clear means lit; the PROM
  debug-card diagnostics also set a bit to turn that LED off. Against it: the register's header comment in the same
  source says 1 illuminates, and NetBSD's header comments say the same. The code agrees with the specification, so active
  low stands (established for the code, established for the specification's table); that the board wires each
  bit to the colour the table names is not shown by any source held (unknown; a photograph of the front LED in a known
  boot phase would settle it).
- Linux reads and writes the status and mask registers for its interrupt chip, the ring base for the audio driver, and the miscellaneous register for the eight-byte access described below (established, public Linux O2 code).

- The stock IP32 PROM reaches the miscellaneous control register with four-byte accesses at physical `0x1f310008` and `0x1f31000c` (the two halves of the 64-bit register on the big-endian bus), then a read-modify-write that keeps the first word and clears bits 4 and 5 (the LEDs) in the second; the sequence repeats after a callback and the immediate sequence does not sample the identity bit 3 (established, PROM disassembly). Public Linux (64-bit kernel build, an eight-byte stride for the field), OpenBSD and NetBSD use eight-byte reads and writes of this register (established). None measures what MACE does with a four-byte access: whether it accepts it, the byte-strobe placement, or which half a word lands in is **unknown**; a four-byte read at `0x1f310008` and `0x1f31000c` on a part, compared with the eight-byte read, would settle it.
- The register's reset value is 0x20 (only green LED disable set); bit 2 resets low (identity line held low) and bit 3 (sampled line) reads low at reset (established, printed pages 122 and 124). The calendar-clock module, not the Number-In-a-Can line, holds the system serial number and Ethernet address per printed page 121; the cited pages do not name the fitted identity part or its contents. The one-wire part's timing and content are on [the DS2502 page](../ds2502/README.md).


## Errata and driver workarounds

- None in the specification for this block ([mace] 167 lists host-bridge bugs only).
- The IRIX revision-flag read of bit 4 is the only workaround tied to this block (see above).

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
- Which of the red, green LED enables drives which physical LED, and the polarity of each on the board, are only the
  specification's statement (see questions/mace-register-conflicts.md).

## Password-clear input (unknown)

Page 124's table gives bit 1 of Misc Control (`0x1f310008`) only its logical sense (1 enabled, 0 disabled, read-only, reset 0). It names no connector, pin
polarity, pull resistor, jumper, power-on timing or board revision that drives it, and the zero reset is an ASIC table value that does not establish what a
fitted O2 presents in operation. A broader search for a board input value found nothing. Bit 1 and bit 3 (NIC data) are read-only inputs resolved on the board,
so a write to either cannot change what is read (MACE p. 124; established). Would be settled by an O2 schematic or by reading `0x1f310008` on real O2s with the
password-clear jumper in each position.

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

Last read at 31e299e75343 on 2026-12-24: 1 gaps fixed, 10 hardware-only, 11 model approximations listed below. Partial: whether DP-RAM holds anything or is read by a routine (the degraded Library search returned no DP-RAM text beyond the specification already cited); the reset of the status and mask registers; what narrower accesses do to the ISA control registers; what writes to read-only status bits and to bit 16 do; whether the ring base may change while serial channels run; which half a four-byte miscellaneous access uses; the parallel DMA length decode; whether the LED bits light the LEDs labelled by colour; the level the fitted board presents on password clear.

- Power-on status reads 0x1400 (PS/2 poll flags 10 and 12 set while idle); the page prints no status reset.
- Mask resets to 0; the page prints no mask reset.
- Narrower accesses to ring base, status, mask and parallel DMA log and read zero, and their writes are dropped; the page leaves narrower access unknown.
- Miscellaneous register takes a bus error on a four-byte access unless the O2 product defaults turn on the word option, which maps 0x1f310008 to a zero high half and 0x1f31000c to the register; the page leaves the half unknown.
- Poll bits 10 and 12 do not raise CRIME slot 5 when unmasked; the page leaves this unknown.
- Writes to status bits 0 to 12 and 16 to 19 have no effect and log, including bit 16, which is read/write on the part; the page leaves writes to read-only bits unknown.
- Writing zero to status bits 22 and 28 clears the serial pair request; the serial page owns that rule.
- Ring base bits 31:15 change only while serial channels are held in reset; the page leaves the timing unknown.
- Password-clear bit 1 reads 0 on the O2 catalogue default; the page calls the fitted level unknown.
- Parallel DMA registers at 0x4000 to 0x4018 are absent and read zero, so the control register reads 0 rather than the specified reset 0x4.
- DP-RAM at 0x2000 to 0x3ff8 is absent: reads zero and writes are dropped; the page leaves contents unknown.
