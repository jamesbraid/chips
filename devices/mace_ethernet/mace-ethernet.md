# O2 MACE Ethernet: Fast-Ethernet block registers and DMA formats

This page covers the MACE Fast-Ethernet block: the MAC and interrupt registers,
the transmit ring and receive cluster FIFO, the PHY bus, the address filter and
the message formats in memory. The register offsets, widths, reset values and
field positions are in `devices/mace_ethernet/registers.toml`, and this page does not repeat
them. The page covers what the defs cannot say: behaviour, timing, interactions
and what the specification leaves open. The multicast hash algorithm is under Address filter. The incoming message queue and the transmit diagnostic words (`0x80`, `0x88`, `0xc0` to `0xf8`) are read-only and marked diagnostic or reserved, so the page gives them no meaning (unknown); the backoff seed has its own register entry. The standalone diagnostic reads and writes all 64 bits of the words from `0xa0` to `0xf8` (see Block and access).

Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown.

Source:

- **[mace]** SGI, *MACE I/O ASIC Specification*, chip revision 2.0. The cover is
  dated May 31, 1996 and the page footers July 16, 1996. Stored as
  `references/documents/specs/mace-specification.pdf`. Page numbers are the printed ones.
- **[linux]** Linux `drivers/net/ethernet/sgi/meth.c` and `meth.h` at
  `c339f4010dea`, the pinned `references/code/linux` revision. **[openbsd]** OpenBSD
  `sys/arch/sgi/dev/if_mec.c` at `7011342f6a72`, the pinned `references/code/openbsd` revision.

The facts below come from the specification. A bullet that cites a driver is established and is graded inferred. It shows what software assumes, not
what the chip does. No capture is used.

## Block and access

- The Fast-Ethernet block is at `0x1f280000`. Its PIO select is `101` and its
  CRIME PIO tag is `0x08` (established, [mace] 181). The block is 512 KiB, and
  the registers that exist repeat across it (established, [mace] 181).
- Every register is 64-bit aligned and is accessed with 64-bit programmed I/O
  (established, [mace] 70). Bits the table does not define read as zero
  (established, [mace] 70). The specification does not say whether narrower
  accesses work; IRIX uses them (see Software expectations).
- The standalone diagnostic writes and reads back all 64 bits of `0xa0` to `0xb8` and of
  `0xc0` to `0xf8`, including bits the table leaves undefined (established from software;
  see [driver-questions.md](driver-questions.md)).
- Offset `0x58` has one address and two meanings. A write is the Interrupt
  Request port, write-only, bits 31:0. A read is the Last Transmit Vector,
  read-only, bits 63:0 (established, [mace] 70).
- Table 37 lists offset `0x98` twice, once as the incoming message header 2 and
  once as the incoming message dword 2, and has no row for `0x90`. Both rows are
  read-only and reserved. The queue rows otherwise step by 8 (`0x80`, `0x88`), so
  one of the two is probably a misprint of `0x90` (inferred, [mace] 70); the
  table does not say which. A later revision of the specification, or a read of
  `0x90` and `0x98` on a part, would settle it. The table
  also lists the incoming message queue at `0x80` and `0x88`, and transmit
  diagnostic words at `0xc0` to `0xf8` for two packets. They are read-only and
  marked diagnostic or reserved. This page gives them no meaning (unknown, [mace] 70).

## MAC control

- The MAC core reset is bit 0. It is set at reset and holds the core in reset
  while set (established, [mace] 71).
- The destination filter mode selects which addresses the receive filter
  passes: physical only, physical plus broadcast and multicast matches, physical
  plus broadcast and all multicast, or any packet (established, [mace] 71).
- Link-failure scanning is off by default. When enabled, the hardware scans the
  PHY and raises the link-failure interrupt (established, [mace] 71 and 72).
- In internal loopback, bit 4 forces a collision indication. Which abort and
  retry count it produces is unknown (see
  [driver-questions.md](driver-questions.md#forced-transmit-collision)).
- The inter-packet gap counters step every 40 ns at 100 Mbit and 400 ns at 10
  Mbit (inferred). Page 71 calls this twice the transmit clock period, but the two
  figures are one period of the 25 MHz and 2.5 MHz MII clocks ([mace] 71). The
  figures are taken over the wording because the IRIX full-duplex default count of
  21 (`me_fullduplex_ipg`, the shipped IRIX 6.5.30 `master.d/if_me`) then gives
  840 ns, near the 960 ns Ethernet minimum gap, rather than 1680 ns. A timing of
  back-to-back frames on a wire would confirm it.
- The revision field is read-only. It reads 1 for the first revision with
  improved transmit concatenation support (established, [mace] 71).

## Interrupt status

- Flags 0 to 7 are cleared by writing one to the bit. Writing zero leaves a flag
  unchanged (established, [mace] 72).
- The interface drives CRIME interrupt slot 3 (established, [mace] 179).
- Flags 3, 4 and 7 each stop DMA and are called fatal (established, [mace] 72).
  Flag 6 means a packet arrived while the cluster FIFO was empty and could not
  be queued (established, [mace] 72).
- The transmit-empty and receive-threshold flags follow their conditions rather
  than staying latched, although page 72 describes write-one-to-clear for flags 0
  to 7 (established from software; see [driver-questions.md](driver-questions.md)). The IRIX handler loops while any of status bits 7:0 is set. It
  never writes bit 0 back, only clearing the transmit interrupt enable through
  `0x24`, and writes bit 5 back only for an invalid cluster
  (`mace_ether_intr` at 0x1ad4 and `mace_ether_receive` at 0x22d0, IRIX 6.5.30
  IP32 `if_me.o`; [readings](../mace/readings/IP32-if_me.o.md)). It would never
  leave the loop if either stayed set. So bit 0 must read clear while its enable
  is zero, and bit 5 must drop once the refilled FIFO count equals the threshold.
- The specification names no receive memory-error flag. Assuming none is set
  (inferred), CRIME records a failed receive write in its own memory error status
  (see [driver-questions.md](driver-questions.md)). Whether a failed write stops
  receive DMA is unknown.
- Bit 30 is a debug bit that latches the hash-select output while receive DMA is
  disabled. The select is DMA control bits 14 to 9 ([mace] 72),
  and select 0 is the least significant mask bit (established from software; see
  [driver-questions.md](driver-questions.md)). Its value while receive DMA runs
  is unknown (same page).

## DMA control and receive threshold

- Transmit DMA runs when bit 1 is set. Bit 0 makes the interrupt output follow an
  empty transmit ring (established, [mace] 73). Clearing bit 1 masks the non-fatal
  transmit interrupts (established, [mace] 73). Page 72 calls the memory-error and
  abort flags fatal, so ring empty, user request and link failure (status bits 0 to
  2) are inferred to be the masked ones ([mace] 72 and 73). Whether masking stops a
  flag from setting or only keeps it off the interrupt output is unknown. Would be
  settled by sending a packet with the completion-interrupt bit set, then clearing
  DMA bit 1 and reading interrupt status and CRIME's interrupt status on a real O2.
- Receive DMA runs when bit 15 is set. Clearing it masks the receive interrupt
  (established, [mace] 73).
- Gathering is requested with bit 11. The page calls it an attempt to gather
  back-to-back packets into one cluster. The packing and close rules are not
  stated (established, [mace] 80).
- Runt packets, shorter than 64 bytes, are received only when bit 10 is set
  (established, [mace] 73).
- The receive threshold condition holds while the cluster FIFO count differs from
  the threshold, and not while they are equal (established, [mace] 73, 74 and 80;
  see [driver-questions.md](driver-questions.md)). The Boolean printed on page 73
  says the reverse and is a misprint (inferred). IRIX posts N clusters, sets the
  threshold to N and enables the interrupt
  (`mace_hdwrether_init`, DMA control write at 0xdbc, 6.5.30 `if_me.o`). Under
  the Boolean, the output would be active on the full FIFO and go quiet when a
  packet took a cluster.
- The page gives a threshold range of 0 to 16 (established, [mace] 80). Values
  above 16 are not described (unknown).
- The threshold is also written through an alias at `0x28`, which sets the same
  two fields in one write (established, [mace] 74). The alias cannot be read
  back in any way the page describes.

## Interrupt delay

- The delay count is in 30.69 microsecond ticks, up to about 2 ms (established,
  [mace] 73).
- A new received packet starts the count-down. Expiry delivers the pending
  receive threshold condition to interrupt status (established, [mace] 73).
- The count ends early when the cluster FIFO drops below four entries
  (established, [mace] 73 and 80).
- Whether each new packet restarts the count-down is not stated (unknown).

## Transmit ring

- The ring size is 8, 16, 32 or 64 KiB, selected by DMA control bits 3:2
  (established, [mace] 73). Each entry is 128 bytes, so the ring holds 64, 128,
  256 or 512 entries (established, [mace] 78).
- The ring is empty when the read and write pointers are equal. It is full when
  the write pointer is one entry behind the read pointer, so one entry is never
  used (established, [mace] 74 and 78).
- Software writes only the write pointer. The read pointer can be reset to zero
  only through a DMA reset control. The table gives no such bit, so whether one
  exists is unknown (unknown, [mace] 74).
- Each ring message starts on a 128-byte boundary. Its first doubleword is the
  command header (established, [mace] 78 and 79).
- The page does not say whether the pointer values wrap at the selected ring size,
  or whether the empty comparison masks higher bits. Page 74 gives the full
  condition as the write pointer at the N-1 entry, and page 78 gives a ring of 64
  to 512 entries, so N follows from the ring size mask; neither says where the
  pointers wrap (unknown, [mace] 74 and 78). Would be settled by running a ring past its last entry on a part and reading the read pointer, or by the chip's RTL.
- Linux uses 64 entries (`TX_RING_ENTRIES 64` in `meth.h`), so its driver
  exercises only the 8 KiB ring (established, inferred; [linux]).
- Linux advances its consumer modulo 64 and compares it with the transmit read
  alias in bits 23 to 16 only, eight bits rather than the nine-bit field
  (established, inferred; `TX_INFO_RPTR` in `meth.h`, transmit completion
  in `meth.c`).

## Transmit command and pointers

- The command header holds the packet length minus one in bits 15:0, and an
  inline start offset in bits 22:16 (established, [mace] 79).
- A zero inline start skips the data area and takes the first bytes from the
  first pointer. Other valid starts are at least eight (established, [mace] 79).
- Bits 27 to 25 mark which of pointers 1 to 3 are valid. Bit 25 is pointer 1 and
  bit 27 is pointer 3, so the table lists them in the reverse order
  (established, [mace] 79).
- Bit 24 asks for a user interrupt after the packet is sent. Bit 23 asks for
  transmit DMA to stop on an abort (established, [mace] 79).
- Each concatenation pointer holds a physical start address in bits 31:3 and a
  length minus one in bits 47:32. Bits 2:0 and 63:48 should be zero
  (established, [mace] 79).
- Inline data must end on an eight-byte boundary (established, [mace] 78).
- The MAC overwrites the command doubleword with the status vector after
  transmission and sets bit 63. The vector layout is in the `TX_STATUS_VECTOR`
  word in the defs (established, [mace] 78 and 79).
- Abort is called fatal on page 72, but bit 23 makes termination conditional on
  page 79. Which one applies is unknown. The driver and diagnostic evidence for each
  reading is in [driver-questions.md](driver-questions.md).
- Linux sets the completion-interrupt bit on every transmit and uses inline data
  or one or two concatenation pointers. It never sets bit 23 on the ordinary
  path, and OpenBSD defines bit 23 without setting it (established, inferred; `meth.c`
  transmit paths, `MEC_TXCMD_TERMDMA` in `if_mec.c`).

## Receive clusters and FIFO

- The receive FIFO holds 16 cluster addresses. Each address names a 4 KiB
  cluster and only bits 31:12 are kept (established, [mace] 75 and 80).
- Software pushes addresses by PIO writes. Hardware pops one when DMA into that
  cluster completes, and then the event interrupt is raised (established, [mace]
  75).
- The text says reset clears the indexes and the count only, and that the
  address contents are not initialised (established, [mace] 75). Table 45 also
  prints a reset of zero for both generation bits, which the text does not
  mention (established, [mace] 75). Whether the generation bits are cleared
  is therefore stated only by the table column.
- Hardware does not stop software from overrunning or underflowing the FIFO
  through PIO. Hardware never underflows it itself (established, [mace] 75).
- Software should not read the FIFO while receive DMA is enabled (established,
  [mace] 75).
- The 32 data locations at `0x100` to `0x1f8` are aliases of one port with no
  index (established, [mace] 75).
- The count and both indexes are updated atomically, so they are safe to read
  during operation (established, [mace] 75).
- The generation bits sit beside the read and write indexes. The page does not
  say what they count, so their meaning is inferred from the layout only
  (inferred). It also does not say when either bit changes, so the transition
  rule is unknown.
- Event-status bits 12:8 are described only as an alias of the read pointer
  (established, [mace] 72). Reading bit 12 as the read generation, so that the
  five-bit alias equals FIFO-information bits 12:8 at a quiescent point, is an
  inference from the layout (inferred). The page does not state it, and no
  capture checks it.
- Linux's receive read-index alias covers bits 11 to 8, four bits, which matches
  a sixteen-entry FIFO (established, inferred; `METH_INT_RX_RPTR_MASK`
  in `meth.h`, line 187, pinned `references/code/linux` commit `c339f4010dea`).
  The header also keeps a commented-out earlier definition of the mask as
  `0x1F00`, which includes bit 12 (line 186), and its comment on the live line asks
  whether the FIFO has 16 or 32 entries (established, inferred).
  NetBSD defines the alias as `0x1f00`, five bits shifted by 8
  (`MEC_INT_RX_MCL_FIFO_ALIAS`, `sys/arch/sgimips/mace/if_mecreg.h` line 76), which
  agrees with the specification's five-bit alias. OpenBSD (SGI port, `sys/arch/sgi/dev/if_mecreg.h` and `if_mec.c`, `7011342f6a72`) also defines the five-bit alias but masks the extracted value down to its descriptor index before it walks completions, and its comment questions modulo-32 counting; NetBSD defines the five-bit alias and separate generation fields, and its receive loop walks packets whose status word is valid rather than counting the alias. Neither driver says what bit 12 means (established; none measures generation readback or the wrap). Five alias bits do not by themselves imply a 32-entry FIFO: storage is 16 addresses ([mace] 75, 80). A model that toggles each generation when its index goes from 15 to 0 makes the five-bit alias count pops modulo 32; that is one reading consistent with the layout (inferred), not a measured rule.

## Receive packets, buckets and status

- Each packet starts on a 256-byte bucket boundary (established, [mace] 80).
- With start offset four, packet bytes begin at byte 34 of the bucket: the status
  doubleword, three padding doublewords and two zero bytes. Linux uses that layout
  (`METH_RX_HEAD 34` in `meth.h`) with start offset four (established,
  inferred; arithmetic from [mace] 73 and 80).
- Linux stops receive DMA after an address-FIFO underflow and sets it again on the
  next repost. After reset it refills all sixteen address slots without draining
  the FIFO first (established, inferred; `meth.c` underflow handler and
  reset path). The driver does not show that the chip clears its own enable bits.
- The first doubleword of the first bucket holds the status vector, and the
  packet data follows. Doublewords before the start offset are padding, and
  two more bytes of padding sit before the packet (established, [mace] 73 and 80).
- A status vector holds the length in bits 15:0, status flags, a 5-bit sequence
  number, a 16-bit partial checksum and a set bit 63 (established, [mace] 81).
- The four check-sequence bytes are inferred to follow the packet data in wire
  order, like the other received bytes (see Byte order). The page does not state
  their order. Would be settled by a received frame of known check sequence, read
  back from the cluster on a real O2.
- The specification does not say whether the length includes the four-byte check
  sequence; the checksum does include it (see below). Linux, OpenBSD and NetBSD
  all subtract four bytes from the length before passing a packet up, so the
  length includes the check sequence (established, inferred; `meth.c`
  and `if_mec.c` receive paths). The specification text says only that the length
  "records the true length of the packet in bytes" ([mace] 81). Settled by:
  receiving a frame of known length on a real O2 and reading the status length.
- The sequence number tells software whether a cluster holds more than one
  packet. It can be compared between consecutive clusters, or against the value
  in interrupt status (established, [mace] 81 and 72).
- The flags for a broadcast, an all-multicast frame and a secondary-address
  match are in [driver-questions.md](driver-questions.md#receive-status-flags).
  A broadcast setting bit 19 is inferred; the other two are unknown.

## Receive checksum

- The partial checksum is an uncomplemented 16-bit end-around-carry sum of all
  valid packet bytes, excluding the preamble and including the CRC. Any final
  carry is folded back in (established, [mace] 80 and 81).
- Software removes the header bytes and the CRC itself (established, [mace] 81).
- Linux and OpenBSD define the checksum field but do not read it (established, inferred; `meth.h` status structure, `MEC_RXSTAT_CKSUM` in
  `if_mec.c`).
- The specification does not state the byte pairing into 16-bit words. NetBSD's
  consumer implies network-order adjacent bytes, with an odd last byte in bits
  15:8 (inferred; see the evidence section below). The silicon's pairing is not
  confirmed: a received frame of known bytes and its status checksum on a part
  would settle it.

## Receive gathering

- With gathering on, one cluster may hold several back-to-back packets. The
  second packet starts at a later bucket boundary and has its own status
  (established, [mace] 80).
- The example shows a second packet landing after a short first packet while the
  interrupt delay has not expired (established, [mace] 80).
- The packing and close rules are not stated (unknown).

## Address filter

- The physical station address is 48 bits. Byte n of the address sits in bits
  8n+7 to 8n, and bit 0 of the first byte is the first bit on the wire
  (established, [mace] 77).
- The receive filter has two physical station addresses, the broadcast address
  and a 64-bit multicast hash mask (established, [mace] 77).
- Broadcast is all ones in the destination address (established, [mace] 77).
- A multicast destination has the low bit of its first byte set. The six most
  significant bits of a 32-bit CRC over the address index the mask. The mask is
  not an exact filter (established, [mace] 77).
- Hash rule (established, [mace] 77, section 4.3.3.1): run the Ethernet CRC-32 generator
  over the six destination-address bytes in wire order, each byte taken least
  significant bit first. The register starts at all ones, shifts left, and no final
  complement is applied. The index is the top six bits of the result, 0 to 63, selecting
  one bit of the 64-bit mask. The page's printed C routine writes the generator
  constant as `0x04c11db6` and forces bit 0 on whenever it XORs, which is the same
  shift as the standard `0x04c11db7` (inferred from the routine's arithmetic). The
  routine is stated for a big-endian machine and works on the address as a byte array.
- IRIX computes the same top six bits with its CRC routine and sets bit `1 << index`
  of its copy of the mask for each joined group, which puts index 0 at the least
  significant mask bit (established; `mace_laf_hash`, `LAF_SETBIT`). The
  specification does not say which end of the register is index 0.
- Linux and OpenBSD both write the first octet of the station address to bits 47
  to 40 and the last octet to bits 7 to 0 (established, inferred;
  `load_eaddr` in `meth.c`, `mec_reset` in `if_mec.c`). That is the reverse of
  the byte map above. Which mapping the chip applies is unresolved, and no capture
  settles it. Would be settled by programming a known station address and sending the chip a frame addressed to it, with the two byte orders tried in turn, on a real O2.

## PHY bus

- To read, wait until the busy bit clears, write the device and register
  addresses, then write any value to the read-start register. Poll busy again.
  The data register then holds the value read (established, [mace] 76).
- To write, wait for busy to clear, write the addresses, write the value to the
  data register and poll busy until it clears (established, [mace] 76).
- The read-start reset value is not given (unknown, [mace] 76).
- Linux scans PHY addresses 0 to 31 and keeps the first whose identifier register
  is neither all ones nor all zeros (established, inferred; `mdio_probe`
  in `meth.c`).
- OpenBSD notes that an early scan can see responses at addresses 10 and 11 that
  settle to address 8 shortly after reset (established, inferred;
  `if_mec.c` lines 694 to 702). That is a driver observation, not a reset value,
  and it does not say which PHY any machine has.
- Linux's debug build names the ICS1890 among the PHY identifiers it can print
  (established, inferred; `meth.c` debug output). That does not show
  that any O2 has that part; the photographed boards carry a DP83840A (see Board
  wiring).

## Reset

- At reset the MAC core reset bit is set and the revision reads 1 (established,
  [mace] 71).
- At reset DMA control, interrupt status, the interrupt delay, both ring
  pointers and the FIFO indexes and count read zero (established, [mace] 72
  through 75).
- The cluster FIFO address contents are not initialised (established, [mace] 75).
  Table 46 nonetheless prints a reset of zero for address bits 31:12
  (established, [mace] 75). Which of the two governs is unknown; a read of the FIFO address word after a reset that follows a write of a non-zero address would settle it.
- The reset column of table 38 is headed "Chip Reset". The reset columns of
  tables 39 to 46 are headed "MAC Reset" (established, [mace] 71 to 75). The
  text does not say which reset signal the second heading names, or whether
  core reset bit 0 clears the fields under it (unknown). Would be settled by writing non-zero values to each field, pulsing bit 0, and reading them back on a real part.
- Reset values are not given for the station addresses, the multicast mask, the
  ring base, the secondary address or the read-start register (unknown, [mace]
  70 and 76).
- Linux pulses MAC core reset, writes DMA control with both enables clear, zeroes
  its software transmit cursors, programs the ring base, and only then sets the
  enables before the first transmit (established, inferred; `meth.c`
  probe and open paths).
- OpenBSD's initialisation first runs its stop routine, which writes DMA control zero (`mec_stop`, `if_mec.c` line 1030), then
  its reset routine pulses core reset and writes DMA control zero again (`mec_reset`, lines 672 to 689), then sets up the ring
  and receive FIFO and enables DMA (`mec_init`, lines 604 to 660; established, read in the OpenBSD sgi port).
- Those driver sequences do not isolate what core reset does to the transmit
  read index. Readback after partial or isolated sequences is unknown.

- The printed block diagrams (MACE 2.0 pages 69 and 82) draw the MAC110 core apart from the DMA and FIFO logic and show a global reset input, without tying MAC control bit 0 to each of those reset domains. So the "MAC Reset" column values are established for the domain they name, while that domain's connection to an isolated software write of core-reset bit 0, and its timing, are unknown (established for the diagrams; **unknown** for the fan-out; a readback of the DMA-control and FIFO registers between an isolated pulse and any other write would settle it).
- Page 75 says the FIFO address register file is preserved by reset, while table 46 prints a reset of zero for its address bits. Reading the stored addresses as unchanged while count and indexes clear is the text's side of that conflict; the table's side is unsettled (**unknown**; see above).
- NetBSD's reset path writes DMA control zero both before and after the core-reset pulse (`sys/arch/sgimips/mace/if_mec.c`, NetBSD `07004b2a9dac`; established). None of the three public drivers reads DMA-enable back between an isolated pulse and its next DMA-control write.
- IRIX's Ethernet module (IRIX 6.5.30) pulses the low word of MAC control, releases or replaces its software receive buffers and reposts newly allocated addresses without draining the old FIFO. Its stop path clears only the transmit-enable bit, from a DMA-control read taken after the pulse, so it does not unconditionally disable receive. When a buffer allocation fails it posts fewer than sixteen clusters and sets the receive threshold to the number actually posted (established, read from the module's disassembly). This is what a part must tolerate: the FIFO holds only the freshly posted addresses after the pulse, and a pulse with receive enabled must not leave stale cluster ownership behind (inferred from that sequence; no source states the hardware does this).


## Diagnostic interrupt request and transmit status vector

- A write sends one interrupt update packet. Its command is INT and its source
  tag is `0x0c`, the Ethernet interrupt update (established, [mace] 173 and
  175).
- The packet carries a 16-bit write-enable field and a 16-bit value field,
  in bits 31:16 and 15:0 of the packet (established, [mace] 175). The defs name
  the register's low half the same way. Table 37 does not say the register bits
  feed those fields, so that mapping is inferred from the matching layout.
- For slot `j` from 0 to 15, a set enable bit writes value bit `j` into
  interrupt slot `j`. A clear enable bit leaves slot `j` alone. A write with no
  enable bits changes no slot. The packet field names support this reading;
  the specification gives no per-bit text for the register (inferred).
- Slot 3 is the Fast-Ethernet interface (established, [mace] 179, Table 90).
  Packet bit `j` being slot `j` is inferred: the packet and the table both
  number sixteen slots.
- The chip sends the interrupt group to CRIME whenever its level changes
  (established, [mace] 179). A value written by the diagnostic port stays in
  CRIME until the group changes again (inferred from that rule; the
  specification does not describe the case directly).
- The chip sends one interrupt packet at a time (established, [mace] 172).
- The specification gives two ordering rules that do not agree. Page 172 calls
  interrupt packets out of band, so they bypass pending memory writes. Page 179
  says interrupt messages must be ordered with DMA writes from the same source
  and that no out-of-band signalling is allowed (established, both pages).
  Which rule applies to a diagnostic write is unknown. Would be settled by a diagnostic interrupt-request write sent while DMA writes are pending, on a real part, watching which reaches CRIME first.
- A read returns the transmit status vector. It is written over the first
  doubleword of the transmit message after transmission (established, [mace] 70,
  78 and 79).
- Unknown: the reset value of the vector. The table gives none.
- Unknown: whether a transmit that fails before the MAC runs, for example on a
  bad descriptor or a failed payload read, changes the vector.
- Unknown: whether a failure in the later status write to memory changes the
  vector.
- Unknown: whether a read has any effect. The table labels the register
  read-only and says nothing more.

- CRIME's side of the packet: CRIME 1.5 specification (revision 0.3, 2 June 1997), section 5.7.4, PDF page 110, says MACE updates bits 15:0 of CRIME's Interrupt Status register by sending a 16-bit data-and-mask over the MACE/CRIME interconnect, that those bits are read only in CRIME, and that CRIME holds a level source's state until the source sends a new value (established). So the diagnostic packet's 16 value bits land on those sixteen MACE causes and on nothing else (inferred for the diagnostic port; the register's own table does not say which packet fields its bits feed).
- Unknown: whether a requested value is later undone by the chip re-sending its normal group value without a change in the producer condition; the sources describe the packet and the on-change rule only. Would be settled by a matching-revision capture of CRIME's interrupt status around a diagnostic write.


## Byte order

- The bus between CRIME and MACE is big-endian only and fixed (established, [mace] 170, section 10.1.1.1 and figure 12).
  Registers are 64-bit words; a byte of a station address sits at bit position 8n (see Address filter).
- The transmit command header, concatenation pointers and receive status vector are 64-bit big-endian words,
  and inline transmit data and received packet bytes are in wire order starting at the byte the layouts
  give (inferred from the figure 12 order and the layouts on [mace] 78 to 81; the specification states no
  byte order for packet data separately).
- The register-to-wire byte order of the station address is unresolved: see Address filter.

## Narrow accesses the shipped software uses

The specification publishes 64-bit programmed I/O only. The accesses below are what the stock O2 PROM, the IRIX 6.5.7 standalone and kernel Ethernet code and the IRIX 6.5.30 kernel Ethernet object (39,944 bytes) make, offsets from the block base `0x1f280000`. On the big-endian bus the 32-bit field of a register is the word at register offset `+4`. These are software expectations of widths and placement, not measurements of MACE byte lanes (established).

| Register (aligned offset) | Software access | What it relies on |
| --- | --- | --- |
| MAC control `0x00` | read and write 32-bit at `0x04`; 64-bit at `0x00` | writable controls in bits 28:0 and read-only revision in 31:29; a 32-bit reset write must act on the same named low-word bits as a 64-bit one. The upper word has no field. |
| Interrupt status `0x08` | 64-bit read at `0x08`; 32-bit write at `0x0c` | event bits 7:0 clear on one, not on zero; the pointer, sequence and filter fields in bits 30:8 are read-only and survive an acknowledgement. |
| DMA control `0x10`, delay `0x18`, transmit interrupt alias `0x20` | 32-bit read/write at `0x14`; 32-bit writes at `0x1c` and `0x24` | DMA bits 15:0, delay bits 5:0, alias bit 0; the alias write leaves other DMA bits alone. No narrow use of the `0x28` receive alias was found. |
| Transmit ring pointers `0x30` | 16-bit read at `0x34`; 16-bit read and write at `0x36` | high half of the low word is the read-only hardware read pointer (bits 24:16), low half the software write pointer (bits 8:0). Both reset zero. `0x38` is an aligned alias of `0x30`. |
| FIFO information `0x40` | 8-bit read at `0x46` | the byte holding the read generation and read pointer (bits 12:8); not a FIFO pop. The IRIX 6.5.30 watchdog reads it. |
| MDIO data `0x60`, address `0x68`, read trigger `0x70`, backoff seed `0x78` | 32-bit read/write at `0x64`; 32-bit writes at `0x6c`, `0x74`, `0x7c` | at `0x64` bit 16 is read-only busy and bits 15:0 data; at `0x6c` bits 9:0 pick PHY and register; any write at `0x74` starts a read; `0x7c` seeds the backoff through bits 10:0. |
| Station `0xa0`, secondary `0xa8`, multicast `0xb0`, ring base `0xb8` | aligned 64-bit writes | all 48 station bits, 64 filter bits and ring-base bits 31:13 must survive. Narrow writes here are not used. |
| Cluster FIFO port `0x100` to `0x1f8` | 32-bit write at an alias `+4` | enqueue one 4 KiB-aligned address; the low twelve bits are discarded; all 32 aliases are one FIFO. |

- The stock PROM advances its software transmit index modulo 64, writes it with the 16-bit access at `0x36`, then reads the same halfword back until it equals the written value, rewriting while they differ (established, PROM disassembly; the older standalone source does the same). The readback is the accepted software write pointer in bits 8:0, not the DMA-owned read pointer at `0x34`; a part whose `0x36` read does not return it would leave the poll running forever. The published pointer fields and reset values support that readback but do not state the byte strobes of a 16-bit access (inferred).
- The specification's table prints the second incoming-message diagnostic words at `0x98` twice and omits `0x90`; the shipped code does not touch them (see Block and access).

## Station-address byte order: what software writes

The specification's filter prose compares the first destination byte received from the wire with station bits 7:0 and then successive bytes with higher octets ([mace] 77). IRIX (the standalone and kernel code, the PROM setup and the 6.5.30 kernel object), Linux and OpenBSD all instead build a 64-bit value of two zero bytes followed by the six station bytes, so on the big-endian CPU the first address byte lands in bits 47:40 (established). No source records a station-register write together with a received unicast frame, so which comparison order the chip applies, or whether the published prose uses a different bit numbering, is **unknown**. Until it is settled, a model should compare in the driver order (first octet at bits 47:40), since every software write uses it (established). A readback of the register does not settle it; writing an asymmetric address in the software-packed form and injecting one frame for that address and one for its byte-reversed twin on a part would.

## DMA addresses and the CRIME window

- The Ethernet tables describe a 32-bit physical transmit-ring base, receive-buffer addresses and optional transmit-data pointers, and do not say the engine inserts address bit 30 ([mace] 9, 70, 75, 78 to 80, 169 to 178). The CRIME 1.5 specification (revision 0.3, PDF 47 to 52, table 3-4) marks MACE DMA addresses below `0x40000000` reserved, puts CRIME RAM at `0x40000000` to `0x7fffffff` and no-ECC RAM at `0x80000000` to `0xbfffffff` (established).
- The stock PROM stores low physical addresses (for example a transmit-ring base near `0x01100000`) for the ring base, receive buffers and optional transmit-data pointers, and the older IRIX standalone source does the same. The IRIX 6.5.30 kernel object calls a physical-address helper for its buffers; the object alone does not show which address a linked kernel hands it (established). OpenBSD adds `0x40000000` to MACE DMA addresses explicitly; Linux's ip32 helper adds it only when the device pointer is null, and its Ethernet driver passes a device pointer to the DMA mapping calls (established).
- **Unknown:** how a low address in a MACE Ethernet descriptor or buffer pointer reaches RAM on an O2 (an undocumented translation in the fitted CRIME or MACE revision, or the PROM relying on another path). Would be settled by a CRIME/MACE-link address capture or a revision-matched specification; none is held. The fitted CRIME revision is itself unknown.
- A transmit starts with a 128-byte descriptor fetch at the ring base before any payload pointer is read ([mace] 78, 79), so a bad ring base fails at the descriptor fetch, not at payload DMA (inferred from the published format).

## What the stock PROM and the IRIX Ethernet code do

- The stock PROM's network path registers the controller, scans the PHY addresses through MDIO, checks link, programs the station address, allocates the transmit ring and submits receive buffers. The older standalone source describes the same order and gives up when it finds no known PHY, no link, or a group (multicast) station address (established; the PROM path from reset to loader entry is not one continuous verified route).
- The PROM reserves and clears a 64 KiB backing tile for transmit storage but its active ring is 64 entries of 128 bytes (8 KiB) selected by the 8 KiB ring-size field; the larger tile does not select a 64 KiB ring (established, PROM disassembly). The older standalone path uses 128-byte entries, a pool of 4 KiB-aligned receive buffers and polls for completion, keeping a short packet inline and a longer one through a concatenation pointer.
- The older IRIX kernel source selects a 16 KiB transmit ring and sixteen 4 KiB receive buffers, writes the transmit data back from the cache before DMA, invalidates receive buffers before reuse and after completion, and refills the cluster FIFO after processing (established). The older kernel reads the combined interrupt status 64-bit wide, reclaims transmit entries and receive buffers, then clears selected causes with 32-bit writes; the 6.5.30 object keeps that mixed-width pattern. MACE must make a receive DMA's data visible in memory before it presents the completion interrupt (established, [mace] 179, same-source ordering).
- Standalone network boot (IRIX 6.5.7 source, a release-dependent expectation): BOOTP retries up to eight times with five-second waits; TFTP retries up to four times with longer waits; open sends a read request and acknowledges the first data block, later reads acknowledge each following block; executable-format checks precede the jump to the loader entry.
- The standalone code selects receive start offset one (first frame byte at bucket offset 10: status doubleword plus two pad bytes); the kernel computes its offset from its receive-header layout; Linux uses offset four (byte 34) (established; arithmetic from [mace] 73 and 80).


## Bring-up sequence

The specification gives no start-up sequence. What the IRIX driver does, in order (established,
read from the IRIX Ethernet driver's hardware-init path):

0. At attach, write zero to the station address, the secondary address and the multicast mask (the specification gives no reset value for them).
1. Write the MAC core reset bit in MAC control, then write zero.
2. Write the chosen mode (duplex, 10 or 100 Mbit, filter mode, gaps) to MAC control.
3. Zero the transmit ring in memory, write its physical base to the ring-base register and set both software
   pointers to zero. IRIX uses 128 entries.
4. Write the interrupt-delay count (timer register).
5. Push physical addresses of sixteen 4 KiB receive clusters into the receive FIFO by PIO.
6. Write a random seed to the backoff register.
7. Write DMA control last: transmit enable, ring size 16 KiB, receive enable, receive interrupt enable, the
   receive start offset and a receive threshold equal to the number of clusters posted.
8. Scan MDIO addresses 0 to 31 for a PHY by reading its identifier registers 2 and 3 (the identifier is register 2 followed by the high twelve bits of register 3); the first known one wins. The 6.5.30 object knows five identifiers: Quality
   QS6612X `0x0181440`, ICS1889 `0x0015F41`, ICS1890 `0x0015F42`, ICS1892 `0x0015F43` (named only in the dump helper; the probe treats it like the other ICS parts) and National DP83840 `0x20005C0`.
   The low nibble of register 3 is the PHY revision, and per-revision fix-ups are applied by read-modify-write.
9. Unless a PROM setting overrides speed and duplex, start autonegotiation (PHY register 0 autonegotiate-enable) on revision 1 or later; on revision 0 force
   100 Mbit by writing the speed-select and duplex bits of PHY register 0.
10. Arm the link watch: start a PHY register-1 read through the read-start register and poll the busy bit from a
    timer.

IRIX also discards one PHY register-1 read after reset on revision 1 or later, because the register latches
(established).

Linux and OpenBSD reset the core, write DMA control with both enables clear, program the ring base, then enable
(see Reset). The three orderings agree that DMA control is written after the rings and clusters are set up
(established).

## Error behaviour

- Hardware: flags 3 (transmit memory error), 4 (transmit abort) and 7 (receive FIFO overflow) stop DMA and are
  fatal; flag 6 is not fatal (established, [mace] 72). Reading the status vector tells the abort reason (established, [mace] 72).
- IRIX responses (established): on memory error it stops transmit DMA, drops the queued buffers and
  resynchronises both ring pointers to the hardware read pointer; on abort of a revision 0 or 1 part it resets
  the MAC and reinitialises everything, and on a later revision it only sets transmit enable again; on receive
  FIFO overflow it reinitialises everything; on cluster FIFO underflow it counts the error and shortens the
  interrupt delay by one tick; on link failure, only if the link was previously up, it prints a no-carrier message and drops the ring.
- A stuck transmitter is caught by a software watchdog, not by hardware (established).

## Revision differences

- MAC control bits 31:29 are the implementation revision. The specification (revision 2.0) resets it to 1:
  0 is the initial implementation, 1 is the first revision with improved transmit concatenation support
  (established, [mace] 71).
- IRIX treats revision 0 as MACE 1.0 (established): it forces 100 Mbit operation and does not
  start PHY link-status reads (it calls link monitoring broken on that part), refuses transmit gather lists whose
  inner segments are not a multiple of eight bytes (so revision 0 needs dword-length segments), and it
  resets the whole MAC on a transmit abort for any revision below 2. Revision 2 is tested for by the driver but
  no specification held describes it.
- Linux prints the revision at probe and does not branch on it (established, `meth.c`). OpenBSD's use of the revision field was not read; settled by reading `if_mec.c` for the revision field.
- Unknown: the behaviour of a revision above 1, and any other revision 0 differences; would be settled by an
  earlier or later MACE specification (not held) or by reading the revision of fitted parts.

## Software expectations

- IRIX uses 8-bit, 16-bit and 32-bit programmed I/O against these registers (the receive FIFO read index by
  byte, the transmit write pointer by halfword, the rest mostly by word), where the specification publishes only
  64-bit access. Narrow accesses therefore work on real hardware at the addresses IRIX uses (inferred from
  established; the exact lane for each width is the driver's register layout, not read here).
- IRIX reads the interrupt status with a 64-bit read, retries when reserved bits read non-zero, and uses the
  receive and transmit pointer aliases in it to find new work without reading the FIFO (established).
- IRIX uses the receive partial checksum: it adds a TCP/UDP pseudo-header, subtracts the Ethernet header and
  the CRC bytes, and accepts the packet when the folded sum is all ones. For an odd frame length it subtracts the
  CRC bytes with their byte order swapped, which implies the sum pairs bytes from the start of the frame and
  the CRC straddles a pair (inferred from that arithmetic). Linux and OpenBSD ignore the field (established).

## Errata and driver workarounds

- The specification has no Ethernet bug list; its bug list covers the PCI host bridge of revision 0 only
  ([mace] 167).
- Driver workarounds (established): the IRIX items under Revision differences for MACE 1.0, a PHY
  register toggle ("tickle the scrambler") each time link goes down on a Quality QS6612X, per-PHY-revision
  register fix-ups, and discarding the first latched PHY status read.
- OpenBSD notes PHY responses at addresses 10 and 11 that settle to address 8 after reset; see PHY bus.

## Board wiring

- The Ethernet block drives CRIME interrupt slot 3 (established, [mace] 179, table 90).
- The block has an MII management bus and a 10 Mbit serial (SIA) interface select (MAC control bit 4 selects MII or SIA, [mace] 71);
  an external PHY is attached through MII.
- The O2 PHY is a National DP83840A (established for two boards: the part marking
  `DP83840AVCE` in Library photos `photos/bukosek-o2/o2_motherboard_front.jpg`,
  and `o2_motherboard_1227_front.jpg`, the latter assembly 030-1227).
  The QEMU manual page `mace-ethernet.rst` (d21ddde88792) reports OpenBSD and
  NetBSD dmesg captures of two O2s with a DP83840 at MDIO address 8, revision 1
  (`dmesgd-2432`, `dmesgd-5290`; read second-hand, the captures are not held).
  The IRIX probe also accepts
  other PHYs (see Bring-up sequence); no held source shows an O2 board fitted with
  one. The board's use of the MACE collision and link pins is unknown; an O2
  motherboard schematic (not held) would settle it.

## Driver and specification evidence

**Reset ordering in public drivers (established).** NetBSD writes DMA control zero before and
after the MAC core reset and then rebuilds ring and receive FIFO state before enabling DMA (`if_mec.c:861-899, 913-934, 1383-1384`). Linux's close
disables DMA and its transmit timeout repeats reset, rebuilds the rings and re-enables DMA (`meth.c:271-305, 357-369, 730-753`). OpenBSD stops DMA
before pulsing core reset and initialises ring and FIFO before enabling DMA (`if_mec.c:603-689, 1014-1041`): `mec_init` calls `mec_stop` (DMA control
zero), then `mec_reset` (core reset pulse, then DMA control zero again), then sets up the ring and FIFO and enables DMA. The stop routine and the reset routine are
separate (read at the OpenBSD pin `7011342f6a72`). None of the three writes producer zero before the first transmit.

**Transmit ring and pointers.** OpenBSD and NetBSD compare their modulo-64 consumers against the nine-bit read alias (OpenBSD `if_mec.c:118-120, 995-996`,
`if_mecreg.h:78`; NetBSD `if_mec.c:133-135, 1383-1388`); Linux compares against an eight-bit alias (`meth.h:4, 96`). All three publish the write index
modulo 64. OpenBSD uses inline data and one concatenation pointer (`if_mec.c:780-996`); Linux uses inline data and one or two pointers
(`meth.c:607-668`); neither sets the per-descriptor stop-on-abort bit. BOOTP and TFTP payloads do not fit the 120-byte inline area, so a pointer is
needed for them. A valid inline start must leave space for the highest occupied concatenation pointer (MACE pp. 78 to 79; established). After a
successful transmit the command word is overwritten with the actual length in 15:0, bit 23 and bit 63 set and the other status bits zero; reserved
status bits must not retain command bits (p. 79; established).

**Receive.** OpenBSD also expects packet bytes at buffer offset 34 with start offset four (`if_mec.c:193-220, 1309-1325`). OpenBSD and NetBSD repost
sixteen receive buffers after their stop and reset sequences. Packet data starts at `bucket + 8 * start offset + 2`, with two zero padding bytes
immediately before it, and status is the first doubleword of the first 256-byte bucket (MACE pp. 80 to 81; established). Whether the length in status
includes the four-byte FCS: the specification text (section 4.5.5) says only
that the length "records the true length of the packet in bytes", and section 4.5.3 says software subtracts unwanted header bytes and the CRC from the
checksum. Nothing there states the FCS is in the length, so the length rating is inferred from the drivers (established; see Receive packets, buckets and status).

**Receive checksum.** NetBSD consumes the partial checksum: it subtracts network-order Ethernet header words and subtracts the CRC with a different
byte arrangement when the frame length is odd (`if_mec.c:1746-1835`). The checksum field is named but not read by Linux (`meth.h:67-87`) or OpenBSD
(`if_mec.c:201-220`). From NetBSD's consumer the pairing is network-order adjacent 16-bit words, with an odd last byte contributing in bits 15:8 and
the low byte zero, and the sum covers the Ethernet bytes followed by the four FCS bytes, uncomplemented with carry folded (inferred from the consumer, not measured).

**Station address and interrupt route.** Linux (`ip32-setup.c:80-84`, `meth.c:99-110, 825-840`) and OpenBSD (`machdep.c:210-225`, `if_mec.c:420-430,
663-687`) put the first octet in bits 47:40, while MACE p. 77 puts the first wire octet at bits 7:0 (conflict, already noted above, now with the
cites). The Fast Ethernet output is level-sensitive, goes to CRIME bit 3 and then processor IP2, and OpenBSD attaches the controller at CRIME source 3
(`macebus.c:182-202`); MACE orders interrupt messages after DMA writes from the same source (p. 179; established). Ethernet DMA addresses are
MACE-internal physical 32-bit buffer addresses resolved through CRIME's full-RAM and no-ECC views (CRIME 1.5 PDF pp. 49 to 50), not through the PCI
bus-master swapped or native views (established); OpenBSD maps MACE DMA to the full RAM aperture (`macebus.c:143-162, 453-462`). Page 72 does not call
receive address-FIFO underflow (bit 6) a DMA-stop event; Linux disables receive DMA on underflow as a driver response (`meth.c:539-568`).

**Access width evidence.** Linux, OpenBSD and NetBSD use 64-bit programmed I/O on these registers; none of them establishes physical 32-bit byte
enables. The inference above that narrow accesses work rests on IRIX's use of 8, 16 and 32-bit accesses, not on the other drivers.

A delivered receive-threshold status bit (bit 5) does not stay latched after the FIFO is refilled to the threshold (inferred from the IRIX handler; see Interrupt status).
Linux also acknowledges it explicitly (`meth.c:452-465`), which works either way.

## Open

- Unknown: whether a diagnostic write feeds back into the Ethernet condition
  that drives the group, and whether the chip ever sends the group value again
  without a change. Settled by: reading CRIME's interrupt status around a diagnostic write on a real O2.
- Unknown: whether any reset clears a diagnostic value that was written (same read after a MAC core reset).
- Unknown: the effect of the upper 32 bits of a 64-bit write, and the lane rule for
  accesses narrower than 64 bits. The specification gives only the 64-bit access rule;
  IRIX's narrow accesses are under Software expectations. Settled by: a write with a known upper word to each
  register on a real O2, and a read back at each narrow offset.
- Unknown: the receive DMA memory-error event. The specification gives a
  transmit memory-error flag and a receive FIFO overflow flag, but no receive
  memory-error flag. Settled by: pointing a pushed cluster address at unmapped memory on a real O2 and reading interrupt status.
- Unknown: the DMA reset that the specification's transmit pointer text (printed page 74) says clears the read pointer. The DMA control table lists
  no such bit. Settled by: reading the transmit read alias after an isolated MAC core reset pulse, and after each DMA control write, on a part.
- Unknown: whether the diagnostic interrupt-request register feeds the packet fields as inferred above. No
  capture of this register is in the repository; settled by writing a one-slot enable and value and reading CRIME's interrupt status.
- Unknown: whether the DMA enable bits read back as zero after a fatal stop, and
  what restarts DMA after one (established that fatal flags stop DMA, [mace] 72).
  The driver code clears its own enables after an underflow, which says nothing
  about the chip's readback. Settled by: forcing a transmit memory error on a real O2 and reading DMA control.
