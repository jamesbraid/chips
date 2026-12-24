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
  numbers are the printed ones. This page reads printed pages 9 to 10, 122 to
  130 and the interrupt table on page 125 and the interrupt map on page 179. Page 133
  is not used.
- **[crime]** SGI, *CRIME 1.5 Specification*, revision 0.3, June 2, 1997,
  stored as `references/documents/specs/crime-1.5-specification.pdf`. Section 3.1.5
  and Table 3-4, PDF pages 47 to 50, give the address space that MACE DMA
  uses.
- Public Linux O2 interrupt code (`arch/mips/sgi-ip32/ip32-irq.c`) is cited
  below only for what software does with the pair-request status bits, as
  summarised on the [mace_isa](../mace_isa/README.md#interrupts) page.
- **[irix]** IRIX 6.5.7 O2 serial driver (`sio_ti16550`), source read for facts.
- **[diag]** The IRIX serial DMA loopback diagnostic, source read for facts
  (6.5.7); it ships in the 6.5.30 standalone `sbin/stand/ide.IP32` (channel
  setup at `0xa00bba98`, transmit-pair handler at `0xa00ba0b0`). It states what
  SGI's software expects, not a measurement.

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

A ring base below `0x40000000` reaches RAM at the same offset (inferred).
The IRIX driver reaches its rings through the unmapped kernel segment, which
covers only the low 512 MB of physical addresses, and [diag] programs the
physical address of such a buffer; neither adds a prefix, and both move serial
data by DMA ([irix], [diag]). The CRIME table marks that gigabyte reserved, so
where the translation happens, in MACE or in CRIME, is unknown; a bus trace of
a transfer with a low ring base would show it.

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
  IRIX clears the empty-interrupt setting together with DMA enable before it
  writes the UART by programmed I/O ([irix]).
- IRIX rewrites a channel's threshold while DMA enable is set, when a client
  asks for or drops a notification (established, [irix]).

## Pointers and depth

- Read and write pointers are in 32-byte blocks, in bits 11:5. Bits 4:0 and
  15:12 read zero (established, [mace] 127, tables 56 and 57).
- Ownership: on an input channel, which is receive, the DMA engine owns the
  write pointer and software owns the read pointer. On an output channel, which
  is transmit, the DMA engine owns the read pointer and software owns the write
  pointer (established for the ownership text, [mace] 128). The register tables
  mark every pointer read/write (printed pages 122 and 127). The page 128 text
  is taken as the ownership rule here.
- Equal pointers mean empty on both directions, and a ring holds at most 127
  blocks (inferred). Section 1.2.1 states this rule for every ring of the I/O
  ASIC: equal is empty, and full is the write pointer one behind the read
  pointer ([mace] 9 to 10). Table 59 says the same of the depth (all zeros
  empty, all ones full, [mace] 127), the IRIX driver treats equal receive
  pointers as an empty ring ([irix]), and it leaves one block free on transmit.
  [mace] 128 says equal pointers mean *full* on an input channel; that sentence
  is taken to be wrong, since a ring fresh from channel reset has equal pointers
  and receives.
- Depth is the write pointer minus the read pointer, in blocks (established,
  [mace] 127, table 59). The count sits in bits 11:5, so the register's value is
  32 times the block count, which IRIX and [diag] use as a byte count
  (established from software). [mace] 128 says the engine counts
  64-bit words; the register counts 32-byte blocks.
- Both pointers move in whole blocks as software sees them, bits 4:0 reading
  zero (inferred). Page 122 lists the engine-owned pointers as bits 11:0 and the
  software-owned ones as 11:5; page 127 reserves bits 4:0 of both, the address
  formula uses bits 11:5 only ([mace] 128), and IRIX compares the engine's
  receive write pointer with its own block-aligned read pointer, then advances
  by 32 ([irix]), which would lose step with a finer pointer. Whether the engine
  keeps a finer position internally is unknown and not visible to software.
- The effect of a software write to an engine-owned pointer is unknown. Page 128
  calls that pointer read-only; the tables say read/write (tables 56 and 57 are
  shared by both directions). [diag] writes zero to all four pointers of a
  channel after releasing it from reset, when they are already zero.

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
  word of four pairs can set it up to four times; it is one bit with no count,
  so settings made while it is set merge (inferred).
- The specification lists no memory-error status bit for a receive channel. What
  a receive DMA address error does, whether it stops the channel silently or is
  folded into the overrun bit, is not stated (unknown; would be settled by a
  receive ring base pointed at unmapped memory on an O2). CRIME 1.5 records an
  invalid memory address on a read or write, with a MACE-access flag and source
  ID, in its memory error status ([crime] table 6-16, pp. 6-32 to 6-33), so such a fault
  should show there (inferred); what the channel then does is unknown.
- Writing zero to a pair-request bit clears it (inferred). Printed page 125
  marks the bits read/write and gives no write rule, but both the public Linux
  interrupt code (`mask_and_ack_maceisa_irq` in `ip32-irq.c`) and [diag]
  (`0xa00ba174` to `0xa00ba184` in `ide.IP32`) read the status word, clear the
  bit and write the word back.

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
- The receive engine publishes whole 32-byte blocks and fills the unused words
  of a short block with invalid pairs (inferred). [diag] sends more than a ring's
  worth of data without clearing consumed entries, takes every word of each
  published block, and requires the count of valid pairs to equal the count
  sent, so no stale word can survive in a published block; IRIX advances its
  read pointer by 32 after a block that ends early ([irix]). The last short
  block also arrives with no further input. What triggers that publish, and the
  engine's internal FIFO size, are unknown; timing single characters into a
  receive ring on an O2 would settle it.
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
  settled by toggling a modem input on an O2 with DMA running). IRIX answers a
  modem change by reading the modem status register and writes no DMA control
  register ([irix]). It also never sets modem control bit 3, so whether the
  line goes active at all under IRIX is the open OUT2 question on the
  [MACE page](../mace/README.md#serial-port-interrupts-and-clock-ip32-sio_ti16550o-mace-specification-public-linux).
- In 16650 mode the UART can do CTS flow control of the transmit stream, stopping and restarting it within one
  character time without software, and RTS flow control of the receive stream, with RTS going active whenever the
  UART FIFO is almost full (established, [mace] 128). "Almost full" follows the receive FIFO trigger level set in the
  FIFO control register, 1, 4, 8 or 14 of 16 bytes, with autoflow enabled by modem control bits 5 and 1. At 1, 4 or 8
  RTS drops at that level and returns when the FIFO has been emptied; at 14 it drops only as the sixteenth character
  starts to arrive and returns when one byte of space is free (inferred: TI TL16PIR552 data sheet SLLS222A p. 7, taken
  as the fitted TI part, see [mace_uart](../mace_uart/README.md)). IRIX selects 14 ([irix]).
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
   the four serial rings at ring IDs 4 to 7, and start each software receive read position at its ring base.
3. Enable the 16550 FIFO (FCR, receive trigger 14) and read ISR, LSR and MSR once to clear stale interrupts.
4. Unmask the receive and transmit threshold bits (24, 30, 21, 27) in the ISA interrupt mask, then write `0x200`
   (DMA enable, threshold off) to the console port's transmit control. It issues no channel reset first.
5. Set thresholds only when the serial layer asks for notifications: receive control `0x2a0` (not empty) for data
   ready, transmit control `0x280` (empty) for output low water. The modem-status interrupt is likewise enabled
   only for modem-signal notifications (see UART interaction).

A polled transmit path exists for the console before interrupts run: IRIX clears the transmit channel's DMA enable
and empty-interrupt bits, writes the UART transmit register directly after polling its line status, and writes the
saved control value back (established).

## Software expectations

- Transmit: IRIX computes free space as the ring size minus the depth register's value minus 32 bytes (the value counts bytes, see Pointers and depth), builds a 32-byte
  block holding up to 16 characters (control byte 0x40, write transmit holding register, for each), writes it at the
  write pointer, advances the pointer by 32 with wrap at 4096 and writes it to the write-pointer register
  (established).
- Receive: when the read and write pointers differ, IRIX reads one 32-byte block at its software read pointer, stops at a word whose control bytes are all zero, clears the
  control bytes of every word it has taken, advances its pointer by 32, wraps to zero at the end of the ring and writes the read-pointer
  register. The clear is what lets the zero word mark the end of data (established; matches [mace] 129).
- IRIX takes the receive control byte flags as bit 0 overrun, bit 1 parity, bit 2 framing, bit 3 break and bit 7
  valid, which matches the Bits column of specification table 61 (established).
- The IRIX kernel driver never builds a delay or modem-control command pair: it sends modem-control writes directly
  to the UART (established). [diag] does use delay and modem-control pairs, one of them to switch on UART loopback,
  so a model needs both commands.
- Linux does not use serial DMA: it binds both ports as PIO 8250 devices (established; see
  [the MACE page](../mace/README.md#serial-port-interrupts-and-clock-ip32-sio_ti16550o-mace-specification-public-linux)).

## Byte order

- The bus is big-endian (established, [mace] 170, section 10.1.1.1). Packed pairs: control bytes in the high 32 bits,
  data bytes in the low 32 bits, so in memory the four control bytes come first (established, [mace] 129; see Packet
  formats).
- Registers are 64-bit words; pointer fields are in bits 11:5 (see Pointers and depth).

## Error behaviour

- Transmit memory error (status bits 23 and 29) and receive overrun (bits 25 and 31) stop the channel, which is called
  fatal (established, [mace] 125). The only documented recovery is a channel reset (bit 10), which flushes the FIFOs
  and resets the registers (established, [mace] 127). What the pointers and ring show between the fault and that
  reset is unknown (see Open questions).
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
  restore. O2s differ: public boot logs show a CRIME 1.4 part and, from the printed revision number, a
  1.1 part (inferred, see the [CRIME page](../crime/README.md)). IRIX applies the wrappers without testing the revision. Whether later revisions
  have the bug is unknown, and the CRIME 1.5 specification held does not list it.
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

No held source settles these:

1. Whether the threshold output stays inactive while DMA enable is clear.
2. What a channel does on an invalid DMA address: whether a receive channel
   stops, and what the pointers and a partly written block show afterwards, in
   either direction.
3. The effect of a software write to an engine-owned pointer.
4. The effect of changing the ring base while a channel is out of reset. The
   address formula has no latch ([mace] 128), and IRIX writes the base before
   it enables any serial channel.
5. The modem-status resume protocol (see UART interaction).
6. What triggers the publish of a short receive block, and the internal DMA FIFO
   size.
7. The alias pattern inside the 16 KiB register pages (see Register placement).
8. Behaviour of a narrower access than 64 bits to these registers. Page 122
   requires 64-bit access and does not say what anything narrower does.

What would settle them: items 1, 3, 7 and 8 by programmed I/O on an O2 with a
channel out of reset (status reads, pointer write-back, narrower accesses, reads
of an address inside the 16 KiB page); items 2, 4, 5 and 6 by DMA tests on an O2
(a ring at an invalid address, a base move, a modem input toggled mid-stream,
single characters timed into a receive ring). The held specification, printed
pages 122 to 131, has no logic design and does not give them.
