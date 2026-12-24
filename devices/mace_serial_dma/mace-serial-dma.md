# O2 MACE serial port DMA channels

The MACE I/O ASIC can run a DMA channel in each direction for each of its two
serial ports. A channel moves 64-bit words between a ring buffer in system
memory and the external 16550 UART, packing and unpacking control and data
bytes as it goes. The register offsets, widths and bit meanings are in
`devices/mace_serial_dma/registers.toml`, and the interrupt causes are in
`devices/mace_isa/registers.toml`. This page covers the ring placement, the packet
formats, the interaction with the UART, and the open questions. The UART
frontend itself is in [mace-base.md](../../platforms/ip32/mace-base.md).

Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown.

Sources:

- **[mace]** SGI, *MACE I/O ASIC Specification*, chip revision 2.0, July 16,
  1996. Stored as `references/documents/specs/mace-specification.pdf`. Page
  numbers are the printed ones. This page reads printed pages 122 to 130 and
  the interrupt table on page 125 and the interrupt map on page 179. Page 133
  is not used.
- **[crime]** SGI, *CRIME 1.5 Specification*, revision 0.3, June 2, 1997,
  stored as `references/documents/specs/crime-1.5-specification.pdf`. Section 3.1.5
  and Table 3-4, PDF pages 47 to 50, give the address space that MACE DMA
  uses.
- Public Linux O2 interrupt code (`arch/mips/sgi-ip32/ip32-irq.c`) is cited
  below only for what software does with the pair-request status bits, as
  summarised on the [mace_isa](../mace_isa/README.md#interrupts) page. This
  page does not reread it.

## Register placement

| Block | Physical base | Grade |
|---|---:|---|
| Port 1 DMA registers | `0x1f318000` | established ([mace] 122, table 52, page 2 of the 16 KiB ISA pages) |
| Port 2 DMA registers | `0x1f31c000` | established ([mace] 122, table 52, page 3 of the 16 KiB ISA pages) |

- Each register is 64 bits wide and sits on a 64-bit boundary. Software reads
  and writes it with 64-bit programmed I/O (established, [mace] 122).
- Each functional block of registers starts on a 16 KiB boundary, and the
  space in between is aliased to existing registers (established, [mace] 122).
  The page does not say how the aliasing works, so the alias pattern is
  unknown.
- Within one port block, the transmit channel uses offsets `0x00` to `0x18`
  (control, read, write, depth) and the receive channel uses `0x20` to `0x38`
  in the same order (established, [mace] 122 and 127).

### Ring placement

The peripheral ring base register (see `devices/mace_isa/registers.toml`) holds a
32 KiB-aligned base in bits 31:15. Eight 4 KiB rings sit in that 32 KiB block.
The serial rings use the last four (established, [mace] 123 and 128).

| Ring ID | Ring | Offset from the base |
|---:|---|---:|
| 3 (`011`) | scratch, free for software | `0x3000` |
| 4 (`100`) | serial port 1, transmit | `0x4000` |
| 5 (`101`) | serial port 1, receive | `0x5000` |
| 6 (`110`) | serial port 2, transmit | `0x6000` |
| 7 (`111`) | serial port 2, receive | `0x7000` |

The DMA engine forms each entry's address as `base[31:15] | ring ID |
pointer[11:5] | 00000` (established, [mace] 128). The ring ID is three bits at
address bits 14:12 (inferred from the field widths in that figure). The pointer contributes
bits 11:5, so an entry is 32 bytes and the ring holds 128 of them. The ring
base is a DMA address for rings in system memory (established, [mace] 122
and 128).

MACE DMA reaches memory through the window in [crime] Table 3-4 (PDF
pages 47 to 50), which is established:

| MACE DMA address | Target |
|---|---|
| `0x00000000` to `0x3fffffff` | reserved |
| `0x40000000` to `0x7fffffff` | memory, through CRIME |
| `0x80000000` to `0xbfffffff` | no-ECC memory, through CRIME |
| `0xc0000000` and up | reserved |

IRIX writes the physical page address of a contiguous eight-page allocation as
the ring base, with no offset added (established: `isa_dma_buf_init`
in the IP32 kernel object, 0x9010 to 0x9084; the other writes to the register
are the reset values 1 and 0). Whether that address falls in the window above
depends on where the allocation lands, so the shipped software's ring base can
sit in the reserved low gigabyte. Audio ring IDs 0 to 2 share the block (see
[mace_audio](../mace_audio/mace-audio.md#dma-rings)).

How a ring base in the reserved low gigabyte would be decoded is unknown. The
ring address formula gives no translation for it. The formula forms `Address[31:0]` from the base bits, ring ID and pointer with no implicit address prefix and no separate RAM-offset flag ([mace] 128), and CRIME marks the lower gigabyte reserved for internal and Super I/O DMA (PDF page 50), so adding a native prefix to a low base is not a hardware fact; whether an earlier chip, the board wiring or another path translates it is **unknown**. A transaction in the reserved low window would settle it if captured on a part.

## Channel control

Each direction has a control register at its channel offset. Its reset value
is `0x400` (established, [mace] 127, table 58).

- **Channel reset** (bit 10, reset 1). Asserting it makes the channel inactive,
  resets all its registers, drops its interrupt output and flushes its FIFOs
  (established, [mace] 127). This is separate from the external controller
  reset in the peripheral ring base register, which resets the external 16550
  parts through the ISA reset pin (established, [mace] 123 and 185).
- **DMA enable** (bit 9). Setting it runs the channel, and the pointers must
  already be set up. Clearing it freezes the channel and leaves its state as it
  is (established, [mace] 127).
- **Interrupt threshold** (bits 7:5). The table gives eight settings. Setting 0
  disables the interrupt and holds the output at its inactive level
  (established, [mace] 127, table 58). Settings 1 to 3 mean the input ring is at least 25,
  50 or 75 percent full, and for an output ring they mean the ring is below
  those levels. Settings 4 to 7 mean empty, not empty, full and not full
  (established, [mace] 127). The threshold interrupts are levels that follow
  the selected condition (established, [mace] 125 and 179). Whether the output
  stays inactive while DMA enable is clear (a frozen channel), or while
  channel reset is set beyond the reset's own "interrupt output inactive", is
  not stated (unknown; would be settled by a status read on an O2 with a
  threshold set and DMA enable clear; the held specification, printed pages 127 and 128, says only that the channel is frozen).

## Pointers and depth

- Read and write pointers are in 32-byte blocks, in bits 11:5. Bits 4:0 and
  15:12 read zero (established, [mace] 127, tables 56 and 57).
- Ownership: on an input channel, which is receive, the DMA engine owns the
  write pointer and software owns the read pointer. On an output channel, which
  is transmit, the DMA engine owns the read pointer and software owns the write
  pointer (established for the ownership text, [mace] 128). The register tables
  mark every pointer read/write (printed pages 122 and 127). The page 128 text
  is taken as the ownership rule here.
- When the two pointers are equal, the engine treats the ring as full on an
  input channel or empty on an output channel and stops. It resumes once
  software moves its pointer (established, [mace] 128).
- Depth is the write pointer minus the read pointer, in blocks. Zero means
  empty and all ones means full (established, [mace] 127, table 59). The count
  sits in bits 11:5, so the register's value is 32 times the block count
  (inferred from the field position). Equal
  pointers mean empty on an output ring, so at most 127 of the 128 blocks can
  be queued (inferred); IRIX's free-space rule leaves one block unused, which
  agrees (established). Page 128
  says that equal pointers mean full on input. On an input ring, depth zero is
  empty on page 127, yet equal pointers, which also give depth zero, mean full
  on page 128. Page 128 also says the engine counts 64-bit words, while page
  127 counts 32-byte blocks. The conflict is unresolved.
- Pointer width conflicts. Page 122 lists the hardware-owned pointers as bits
  11:0. Page 127 makes bits 4:0 reserved. This page uses the page 127 field. Page 122's own table mixes the two: the
  transmit read and receive write pointers say 11:0, the others 11:5
  (established, Library copy of printed page 122).
  The distinction between internal progress and visible pointer granularity is
  unknown.

## Interrupt causes

Each port has six causes in the peripheral status register. They reach CRIME
slot 4 through the serial and parallel group, described in
[mace-base.md](../../platforms/ip32/mace-base.md#interrupt-delivery) (established, [mace] 125 and
179). Port 1 uses bits 20 to 25 and port 2 uses bits 26 to 31, in this order
(established, [mace] 125):

| Cause | Port 1 | Port 2 | Kind |
|---|---:|---:|---|
| UART device interrupt | 20 | 26 | Device level, from the 16550 core |
| Transmit threshold | 21 | 27 | Condition level |
| Transmit pair request | 22 | 28 | Event request, read/write in the table |
| Transmit memory error | 23 | 29 | Error; DMA stops and the channel is fatally stopped |
| Receive threshold | 24 | 30 | Condition level |
| Receive overrun | 25 | 31 | Error; DMA stops and the channel is fatally stopped |

- The pair-request bit is set when a transmit pair with its interrupt bit set
  has been processed (established, [mace] 125 and 130). It is per pair, so a
  word of four pairs can set it up to four times; whether a second setting
  while the bit is still set is merged is not stated (unknown).
- The specification lists no memory-error status bit for a receive channel. What
  a receive DMA address error does, whether it stops the channel silently or is
  folded into the overrun bit, is not stated (unknown; would be settled by a
  receive ring base pointed at unmapped memory on an O2).
- Printed page 125 marks the pair-request bits read/write and gives no write
  rule (checked against the Library copy), so what a write does is not stated. The
  public Linux O2 interrupt code reads the status word and writes it back with
  the edge bit cleared. That is established, so the write behaviour
  is inferred from it and not established.

## Packet formats

Serial DMA moves 64-bit words. Each word holds four pairs, and each pair is a
control byte and a data byte.

- Byte order is big-endian. The control bytes sit in the high 32 bits and the
  data bytes in the low 32 bits (established, [mace] 129, pair packing figure).
  Pair `i` (0 to 3) has its control byte at bits `63-8i` to `56-8i` and its data
  byte at bits `31-8i` to `24-8i`.
- In memory, in increasing address order, the four control bytes come first and
  the four data bytes follow. This is the same whatever the host byte order
  (established, [mace] 129 and the packing figure).
- Pairs are packed in multiples of four. Software can mark a transmit pair
  invalid so the engine skips it, and a receive engine pads a short word with
  invalid pairs (established, [mace] 128 and 129).
- The receive engine never writes an all-zero 64-bit word. Software can
  therefore find the end of received data by reading until it sees a zero word
  (established, [mace] 129, section 5.2.3).

### Receive pairs (engine to memory)

- Control byte bit 7 is *valid*. A valid pair holds a character that the UART
  read. A pair with bit 7 clear is skipped, and its data byte is `0xff`
  (established, [mace] 130, table 61).
- Control bits 6:4 are reserved and read zero.
- Control bit 3 is break, bit 2 is framing error, bit 1 is parity error and bit
  0 is overrun (established, [mace] 130, table 61). The "bit 4" to "bit 1"
  notes in the table's source column name the UART line status register bits
  that these flags are copied from, so they do not conflict with the field
  positions (inferred from the table layout and the 16550 register).
- An overrun pair stops receive DMA and posts the overrun interrupt
  (established, [mace] 130 and 125).
- The data byte is the UART receive buffer character when the pair is valid,
  and `0xff` when it is not (established, [mace] 130, table 62).

### Transmit pairs (memory to engine)

- Control bits 7:6 are the command. `00` marks the pair invalid, and the engine
  ignores it. `01` writes the data byte to the UART transmit holding register.
  `10` writes the data byte to the modem control register. `11` is a delay, and
  the data byte is a count of milliseconds (established, [mace] 130, table 63).
- Control bit 5 requests a transmit interrupt after the pair is processed
  (established, [mace] 130).
- Control bits 4:0 are reserved and must be zero (established, [mace] 130).
- The data byte goes with the command as described above (established,
  [mace] 130, table 64).
- A delay pair idles the channel for the given number of milliseconds before it
  processes the next pair (established, [mace] 129, section 5.2.4).

## UART interaction

- With DMA disabled, the port behaves exactly like a standard National 16550
  (established, [mace] 129, section 5.2.1).
- With DMA enabled, software must not service the UART transmit or receive data
  interrupts itself, and must not read the IIR, RBR or LSR registers. Doing so
  confuses the DMA logic and loses data. Only the modem status change interrupt
  should be enabled (established, [mace] 129).
- When the modem interrupt line goes active, the engine halts DMA and leaves the
  transition to software (established, [mace] 129, section 5.2.5). The resume sequence is not
  given: whether DMA restarts when the line drops, when software reads the
  modem status register, or only after a DMA enable cycle is unknown (would be
  settled by toggling a modem input on an O2 with DMA running).
- In 16650 mode the UART can do CTS flow control of the transmit stream, stopping and restarting it within one
  character time without software, and RTS flow control of the receive stream, with RTS going active whenever the
  UART FIFO is almost full (established, [mace] 128). The UART FIFO thresholds that count as almost full are not
  given (unknown; would be settled by the TI sheet's 16-byte FIFO trigger levels if this part is fitted).
- With DMA on, the specification recommends delaying the receive FIFO-ready request by at least four character
  times, and by 8 or 14 at high data rates, so each 64-bit word carries more than one character (established, [mace] 129).

## Reset values

- Each channel control register resets to `0x400`: channel reset set, DMA disabled, threshold 0. Pointers, depth and
  the other fields reset to zero (established, [mace] 127, tables 56 to 59). The full register table is in
  [registers.md](registers.md#registers).
- The peripheral ring base resets to zero with bit 0 (external controller reset) set (established, [mace] 123,
  table 53). No source gives the contents of the ring memory at reset: the engine never writes an all-zero word,
  so software clears each entry it has read (see Packet formats and Software expectations).

## Bring-up sequence

The specification gives no sequence. What IRIX does (established, read from the IRIX serial driver source):

1. Install the interrupt handler for CRIME vector 4 with a mask of ISA status bits 20 to 24 and 26 to 30 (every cause
   except the two receive-overrun bits).
2. Take the shared ring base from the kernel's peripheral ring buffer (see [mace_isa](../mace_isa/README.md)), take
   the four serial rings at ring IDs 4 to 7, and start each receive read pointer at its ring base.
3. Enable the 16550 FIFO (FCR) and read ISR, LSR and MSR once to clear stale interrupts.
4. Program the DMA interrupt thresholds through the channel control registers: receive interrupt when not empty,
   transmit interrupt when empty, each with DMA enable set. The console port's transmit channel is then enabled.
5. Turn on the UART modem-status interrupt only when a client asks for modem-signal notifications (see UART
   interaction).

A polled transmit path exists for the console before interrupts run: IRIX clears the transmit channel's DMA enable
and empty-interrupt bits, writes the UART transmit register directly after polling its line status, and writes the
saved control value back (established).

## Software expectations

- Transmit: IRIX computes free space as the ring size minus the depth register's value minus 32 bytes (the value counts bytes, see Pointers and depth), builds a 32-byte
  block holding up to 16 characters (control byte 0x40, write transmit holding register, for each), writes it at the
  write pointer, advances the pointer by 32 with wrap at 4096 and writes it to the write-pointer register
  (established).
- Receive: IRIX reads one 32-byte block at its software read pointer, stops at an all-zero word, clears every
  entry it has read, advances its pointer by 32, wraps to zero at the end of the ring and writes the read-pointer
  register. The clear is what lets the zero word mark the end of data (established; matches [mace] 129).
- IRIX takes the receive control byte flags as bit 0 overrun, bit 1 parity, bit 2 framing, bit 3 break and bit 7
  valid, which matches the Bits column of specification table 61 (established).
- IRIX never builds a delay or modem-control command pair: it sends modem-control writes directly to the UART
  (established).
- Linux does not use serial DMA: it binds both ports as PIO 8250 devices (established; see
  [the MACE page](../mace/README.md#serial-port-interrupts-and-clock-ip32-sio_ti16550o-mace-specification-public-linux)).

## Byte order

- The bus is big-endian (established, [mace] 170, section 10.1.1.1). Packed pairs: control bytes in the high 32 bits,
  data bytes in the low 32 bits, so in memory the four control bytes come first (established, [mace] 129; see Packet
  formats).
- Registers are 64-bit words; pointer fields are in bits 11:5 per the page 127 table (established for that table;
  page 122 lists 11:0, see Pointers and depth and Open questions item 1).

## Error behaviour

- Transmit memory error (status bits 23 and 29) and receive overrun (bits 25 and 31) stop the channel, which is called
  fatal (established, [mace] 125). The only documented recovery is a channel reset (bit 10), which flushes the FIFOs
  and resets the registers (established, [mace] 127). Whether a pointer or ring entry survives is not stated
  (unknown, Open questions 5).
- A received character's own errors travel in the control byte (break, framing, parity, overrun); an overrun pair
  also stops DMA (established, [mace] 130; see Receive pairs).
- IRIX passes the four flags up to its serial layer as notifications and keeps going (established).

## Timing and ordering

- A delay pair holds the channel for the given number of milliseconds (established, [mace] 129, section 5.2.4).
- The threshold interrupts are levels (established, [mace] 125 and 179), so they follow the threshold condition as the
  depth changes (inferred).
- Software writes the ring data before it moves the write pointer, as IRIX does (established). The ring
  is 4 KiB and IRIX wraps its software pointers at that size ([mace] 123; established).

## Revision differences

- The specification (revision 2.0) has no serial-DMA revision notes and its bug list covers the PCI host bridge of
  revision 0 only ([mace] 167).
- Unknown: whether the serial DMA block of MACE 1.0 differs; would be settled by the MACE 1.0 specification, which is
  not held.

## Errata and driver workarounds

- IRIX performs its programmed I/O to these registers through wrappers its source calls a workaround for a CRIME 1.1
  programmed-I/O read bug and warns not to change (established). The IRIX source describes the bug as CRIME 1.1
  issuing bogus (phantom) reads to MACE addresses on its own. The wrappers bracket every read of a MACE or ISA or PCI
  register with interrupts blocked, a delay before the read (default 5 us) and a delay after it (default 5 us, both
  kernel tunables), so earlier bogus reads finish first; the delay after is there because back-to-back writes right
  after a read could hang MACE. The wrappers do not stop the bogus reads, so a register with a read side effect can
  still be disturbed. Writes are plain stores. The shipped `pcimh.o` wrappers match: spl7, delay, one load, delay,
  restore. Which CRIME revision an O2 carries is unknown, and the CRIME 1.5 specification held does not list this bug.
  An emulator with no CRIME 1.1 needs none of it.
- The specification itself asks software to keep the UART data and line-status interrupts off in DMA mode ([mace]
  129); IRIX complies (established, see the MACE page).

## Board wiring

- The two ports drive CRIME slot 4 through ISA status bits 20 to 31 (established, [mace] 125 and 179).
- The external connectors are 9-pin serial ports: pin 1 DCD, 2 RD, 3 TD, 4 DTR, 5 signal ground, 6 DSR, 7 RTS,
  8 CTS, 9 RI (established, SGI *O2 Workstation Hardware Reference Guide*, 007-3275-002, 1996, appendix A, table
  A-1, printed page 182). The guide describes optional RS-422 and MIDI converters as external cables on these ports.
- The UART clock comes from a 22 MHz input through the per-port prescaler (see the MACE page).
- Unknown: the line driver and receiver parts and the board's wiring of the modem-status pins to the 16550; would
  be settled by an O2 motherboard schematic (not held).

## Open questions

These items are not settled by the pages read for this page:

1. Pointer width: page 122 gives 11:0 and page 127 gives 11:5. The page 127 field is used (see Pointers
   and depth); whether bits 4:0 are internal progress that is not visible is unknown.
2. Whether a software write to an engine-owned pointer is ignored, and what it
   does while DMA runs (the register tables mark it read/write).
3. Depth at zero and equal pointers, and the unit (blocks or 64-bit words).
4. Internal DMA FIFO capacity, any separate DMA receive timeout, and the rule
   for publishing short receive input. Pages 122 to 130 do not give them.
5. Behaviour on an invalid DMA address beyond "the channel stops". Whether a
   failed write is partial, and what the pointers show afterward, are not given.
6. Writes to the pointers while a transfer is running, a ring base change while
   a channel is enabled, and simultaneous DMA and programmed I/O access to the
   same UART. The pages read do not state them.
7. The modem-status resume protocol (see UART interaction).
8. What a ring base in the reserved low gigabyte does (see Ring placement).
9. The alias pattern inside the 16 KiB register pages (see Register placement).
10. Behaviour of a narrower access than 64 bits. Page 122 requires 64-bit
    access and does not say what anything narrower does.

What would settle them: items 1 to 3 and 10 by PIO reads and writes on an O2 with
a channel out of reset and DMA disabled (pointer write-back, depth with equal
pointers, narrower accesses); items 4 to 6 by a DMA test against a ring at the end of RAM
(the held specification, printed pages 122 to 131, has no logic design and does not give them); item 8 by a bus trace of a
transfer with a low ring base; item 9 by a read-back test of an address inside
the 16 KiB page.
