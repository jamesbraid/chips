# HPC3 Ethernet DMA channels

Also searched as: HPC3 Ethernet, Indy Ethernet, IP22 Ethernet, `sgiseeq`, `if_ec2`, `if_sq`, `enetr` and `enetx`, SEEQ DMA, Ethernet receive and
transmit channels. The chip's other blocks are on the [HPC3 page](../hpc3/README.md).

The HPC3 is the peripheral controller on the Indy's GIO64 bus. Its Ethernet port moves frames between
main memory and an 8-bit SEEQ Ethernet controller through two DMA channels, one receive and one transmit.
Each channel is driven by a chain of descriptors in memory. The SEEQ is reached by programmed I/O through
the HPC3. The register offsets, widths, field bits and reset notes, each with its grade, are in
[`devices/hpc3_enet/registers.toml`](registers.toml); the generated reference is
`devices/hpc3_enet/registers.md`. This page holds what the unit does not carry.

Each fact carries one label. **Established** means the HPC3 specification states it (page cited). What a public
driver or the shipped IRIX driver does, read in full for that path, is **established**, not a hardware contract;
a heading or sentence that says "established" about a driver means that. **Inferred** means a reasoned reading, and
the reasoning is given. **Unknown** means the sources do not settle it. No fact here was measured on a
board.

## Sources

- **HPC3 Chip Specification**, revision 1.4, 22 January 1993, 65 pages. Printed page numbers match the PDF
  page numbers. Cited as "HPC3 spec p. N".
- **Linux** mainline, commit `db2ddb871435`: `drivers/net/ethernet/seeq/sgiseeq.c` and `sgiseeq.h`,
  `arch/mips/include/asm/sgi/hpc3.h`, `ioc.h` and `ip22.h`. The [SEEQ page](../seeq_8003/README.md) reads the same driver at the repository's
  pinned revision (`c339f4010dea`); the two revisions were not diffed, and every Linux statement on this page rests on `db2ddb871435`.
- **NetBSD**, commit `07004b2a9dac`: `sys/arch/sgimips/hpc/if_sq.c`, `sqvar.h`, `hpcreg.h` and `hpc.c`;
  `sys/dev/ic/seeq8003reg.h`.
- **OpenBSD**, branch `origin/sgi-is-alive-at-7.9`, file blob `157006abbdf7`: `sys/arch/sgi/hpc/if_sq.c`.
- **IRIX 6.5 base release** (June 1998), the Ethernet driver object `usr/cpu/sysgen/IP22boot/if_ec2.o` (SHA-256
  `990647b634644a4244a61d50a0b17ee99c48d826f3db6196f878de41d1d206a5`) and its tunables file `var/sysgen/mtune/if_ec2`.
  Called "the IRIX driver" below. The IRIX 6.5.22 driver, the last release for this machine, has been compared with the
  base release (see [Revision differences](#revision-differences)). Its IP22 `if_ec2.o` (SHA-256
  `83bafab865f7c61ea68d302781cbc95f1394cbe284c233cd291335eb959e42b0`) is cited below by function address ("6.5.22
  object"), and the [SEEQ sheet](../seeq_8003/README.md) reads its SEEQ programming.
- **IRIX 6.5.7 source**: the kernel Ethernet driver and the PROM's polled Ethernet driver.
- **IP24 PROM 5.3 Rev B10** (SHA-256 `333a0b2e39bb828a28a758b6f633ae7290030129dc747297a1be68dc317b86ae`), cited as
  "PROM" with its `0x9fc...` run address.

## Interrupt (established, with two inferred points)

- The Ethernet channels have one interrupt output of their own. The other DMA channels share a separate
  pin (HPC3 spec p. 8, p. 56).
- On the Indy that output is local interrupt 0, bit 3 of the INT2 interrupt controller. The Linux `ioc.h`
  and `ip22.h` headers give the bit; the drivers rely on it (established).
- Sources: receive end of frame with the interrupt bit set; receive channel stopped at end of chain; receive
  buffer overflow; SEEQ receive FIFO overflow; transmit frame done with the interrupt bit set; late
  collision, sixteen collisions, and transmit underflow (HPC3 spec pp. 15-16, 41).
- HPC3 polls the SEEQ status when the SEEQ raises its own interrupt, and decides whether to interrupt the
  host (HPC3 spec pp. 15-16).
- HPC3 has no interrupt delay timer. The specification says it was removed (p. 16): the receive interrupt now
  comes as soon as the frame's last byte is in memory. The interrupt needs the interrupt bit set on that
  descriptor, with end-of-packet set too (p. 6, p. 16); the specification says to set it in every receive
  descriptor. A frame stored in a descriptor without it raises no interrupt of its own: only end of chain,
  SEEQ FIFO overflow or buffer overflow would.
- The transmit channel raises no interrupt when it stops at end of chain. The specification lists the interrupt bit
  on the last descriptor of a packet (once the frame has gone without collision) and the three error stops as the
  only transmit causes (p. 16, established). IRIX sets the interrupt bit on the last descriptor of every packet it
  queues (established, 6.5.7 source; 6.5.22 object, transmit routine at 0x1cbc). When it appends a packet to the chain it
  clears end of chain and, normally, the interrupt bit on the previous last descriptor (with packet scheduling on, every
  other packet keeps it), so usually only the chain's last frame interrupts. No interrupt-driven driver separates the
  interrupt bit from end of chain on the final descriptor (the polled PROM leaves the bit clear).
- Reading bit 1 of the reset register gives the interrupt state. Writing the value 2 (bit 1 set) there clears every source
  except receive buffer overflow (HPC3 spec p. 41); the drivers write 2, not 1, because bit 0 is the channel and SEEQ reset.
- **Inferred:** the output is a level, held until cleared. The specification describes a status bit that
  stays readable until written, and every driver clears it at the top of its handler and then scans the
  rings instead of counting interrupts. Route to settle it: read the reset register's bit 1 after a completion
  while the interrupt line is still asserted (and again after the clear) on a board, or find a specification
  revision with the pin's timing; it is listed under Unknowns.
- **Inferred:** a completion that lands after the clear raises the interrupt again, even if the handler
  already reaped that frame. A completion that lands between the status read and the clear is cleared with
  the rest; every driver tolerates that, because it scans the rings after clearing.

Driver sequences (established):

| Driver | Sequence |
|---|---|
| IRIX | Read the reset register; if bit 1 is set, write 2; reap receive; restart receive if stopped; reclaim transmit. |
| Linux | Write 2 unconditionally; reap receive; restart if stopped; reclaim transmit. |
| NetBSD, OpenBSD | Read the reset register; if bit 1 is set, write back the value read with bit 1 set; then as Linux. |

## Reset (established)

- Bit 0 of the reset register resets both channels and the SEEQ, by driving the SEEQ reset pin. It is set
  at power-on (HPC3 spec p. 41).
- Setting it also clears the active bit of both channels (pp. 14-15). Power-on reset clears the active bit of
  both channels (pp. 40, 44). A store that sets a channel's active bit while the reset bit is still set has no
  stated effect; the specification only says the reset bit must be zero first (p. 41), so the result is unknown. A
  hardware write of the active bit with the reset bit set, read back, would settle it.
- The operating-system drivers' reset sequence is the same: clear both active bits, write 3 (reset and clear interrupt),
  wait, then write 0. IRIX waits 10 microseconds (6.5.22 object, 0x55c); Linux and the BSDs wait 20. The PROM clears
  both control registers, writes 1, waits 150 milliseconds and writes 0 (PROM 0x9fc19fa0; the delay at 0x9fc31120 takes
  10 ms ticks).
- Reset values the specification states (established, HPC3 spec pp. 40-42, 44): the reset bit of the reset register is 1 at power-on
  (`enet_reset` bit 0); both channels' active bits are 0; the DMA timing fields D1 to D3 and the PIO timing fields P1 to P3 (bits 11:0
  of `dmacfg` and `piocfg`) are `1111`. Every other bit has no stated reset value (unknown): the receive and transmit status copies and
  receive buffer overflow, both endian bits, the interrupt clear and loopback bits (`enet_reset` bits 2:1), the work-around enables,
  the timeout field and the write-control bit of `dmacfg`, the FIFO test bit of `piocfg`, both channels' current and next descriptor
  pointers, byte counts and FIFO pointers, and the two driver-used pointers at `0x18000` and `0x1a000`. The channel mask bits are write only. A hardware read
  before any write would settle them.
- NetBSD's register header names bit 3 "clear RBO condition" with a question mark. No other source uses it.
  Unknown; see below.

## Access to the descriptor pointers (established)

Reading a descriptor pointer needs a dummy read of the PIO configuration register first. The HPC3
specification's errata section gives this as the work-around (p. 59). The IRIX driver does it before it
reads the receive current descriptor pointer, and in the 6.5.22 object before the next and first-descriptor
pointers too (0x940, 0xd14).

## Descriptors (established, with one inferred bit)

- Three 32-bit words, quadword aligned, not crossing a page: word 0 is the buffer physical address, word 1
  is the count and flags, word 2 is the next descriptor's physical address (HPC3 spec pp. 6-7).
- A global descriptor endian bit sits outside the Ethernet block (p. 37).
- Word 1 layouts are in the defs unit (`RX_DESC_CTL` and `TX_DESC_CTL`).
- Bits 28:24 are reserved and unused by the hardware; Linux and the IRIX kernel keep a software in-use flag in bit 24 of
  a transmit descriptor, and the PROM keeps a 5-bit sequence number in bits 28:24 (established, 6.5.7 PROM source). Bit
  14 of a transmit descriptor is cleared with the count when HPC3 writes the done bit.
- **Inferred:** bit 14 of a receive descriptor is an ownership flag in all four drivers, though the
  specification reserves it. The driver sets it when arming the descriptor and treats a clear bit as
  filled. HPC3 does not check it. See the ownership entry in the defs unit.

## Receive channel

### Filling a descriptor (established unless marked)

HPC3 spec pp. 13-16.

1. Software writes the first descriptor's address to the receive next descriptor pointer and sets the
   channel active. HPC3 resets its FIFO pointers and fetches the descriptor.
2. HPC3 writes two pad bytes, then the frame from the destination address to the last data byte (the SEEQ
   strips the preamble and CRC), then one status byte, which is the SEEQ receive status for that frame. The
   buffer starts on a doubleword boundary.
3. After the last byte is in memory, HPC3 writes word 1 back so that bits 13 to 0 hold the programmed count
   minus the frame bytes minus 3. The frame length is the programmed count minus the bytes left minus 3.
   The same write also clears bit 14 (inferred): the specification reserves it, but all four drivers arm it
   as set and reap a descriptor when it reads clear, which only works if the write-back clears it.
   The specification says "the first word of the DMA descriptor" for this write-back, but its own
   descriptor figure (p. 6) and every driver put the count in word 1. The count is word 1.
4. If the interrupt bit and end-of-packet are both set, HPC3 raises the Ethernet interrupt once the frame is
   in memory (p. 16).
5. If end of chain is clear, HPC3 follows word 2 to the next descriptor. If end of chain is set, HPC3 clears
   the active bit "upon completion of the transfer associated with that descriptor" and raises the interrupt
   (pp. 15-16).

Unknown: whether the write-back stores the whole of word 1 or only its low half (bits 14 and 13:0 are written under the inference above;
bit 15 and bits 31:16 are the open part). No driver depends on it.
IRIX and the BSDs rewrite the whole word when they re-arm and keep the high flags from their own copy.

### End of ring: stop, not wrap (established)

The channel stops at a descriptor with end of chain set, and clears the active bit (p. 15). It wraps only by
following word 2 of a descriptor whose end-of-chain bit is clear. All four drivers link their descriptors in
a closed ring and keep end of chain on the last descriptor they have re-armed, moving it forward as they
re-arm it. The specification's sentence that the end-of-chain flag "should never be encountered" (p. 14)
describes a ring that software keeps ahead of the wire, not a wrap.

### When the descriptor is read, and what a late EOX clear does (established from the text; timing inferred)

The HPC3 reads a receive descriptor (count, flags, buffer address, next pointer) once when the channel is set active and once more each time it
moves on, which for Ethernet is after the frame in the current descriptor has been written back (spec pp. 13-16; the general channel text says it
fetches the next descriptor when the current byte count reaches zero "unless the eox flag is set"). It then works from what it fetched: an
end-of-chain flag that software clears in memory after that fetch does not reach the chip's copy. The clear takes effect only if it lands before the fetch of
that descriptor, so a driver that clears end-of-chain on the old tail after setting it on a new tail (as IRIX does) can lose the race and find the channel stopped; its
stopped-channel recovery below is built for exactly that. The specification describes no fetch of a descriptor earlier than the one that follows the
previous frame, so how far ahead of the wire the chip reads is **unknown**; a hardware test would arm a two-descriptor ring, clear end-of-chain at
different delays before the first frame ends and note which frame the channel stops after.

### Order of write-back and active clear (inferred)

For the end-of-chain descriptor, the frame and status byte are written, then word 1 is written back, then the
active bit clears, then the interrupt is raised. The specification gives the first two in that order (pp.
14-15). The IRIX driver reads bit 14 to reap and reads the active bit afterwards. If the order were reversed,
IRIX could see the channel stopped while the end-of-chain descriptor still looked unfilled, then restart
from that descriptor's next pointer and skip it. The converse race is benign: a frame that completes between
IRIX's bit-14 read and its active-bit read is reaped on the next interrupt.

### The receive current descriptor pointer (not in the specification)

The IRIX driver writes the receive current descriptor pointer at initialisation, with the descriptor it marks
end-of-chain, before it writes the next descriptor pointer. Later, when it finds the channel stopped, it
compares this register with the descriptor it recorded as last, and treats equal values as the plain "ran out
of descriptors" case (established, IRIX driver).

The PROM also writes it, with the first descriptor of the receive ring rather than the last, at the same time as the next
descriptor pointer (PROM 0x9fc1a2d4), and after a stop it reads it and restarts from that descriptor's next pointer unless
it names the newest tail (PROM 0x9fc1add4 to 0x9fc1ae74, established).

**Inferred, weak:** the hardware updates the pointer to each descriptor it fetches. After a stop at end of
chain it then names that descriptor, and after a stop for another reason it names an earlier one. This is
the reading under which IRIX's comparison does what its two messages say. The initialisation write does not
contradict it, but is not explained by it either. Unknown until a hardware read after a stop at end of chain
and after a SEEQ overflow stop settles it.

### No descriptor available

- **Established:** after filling the end-of-chain descriptor, the channel is inactive and raises the Ethernet
  interrupt (p. 16).
- **Established:** a SEEQ receive FIFO overflow also stops the channel. It stops at whatever descriptor is
  current, not at end of chain (p. 16). IRIX enables the SEEQ overflow interrupt, so this case is reachable
  on IRIX.
- **Established:** a frame longer than its buffer sets receive buffer overflow and stops the channel with an
  interrupt (p. 16). The specification says a buffer should hold a full Ethernet frame plus three extra bytes, the
  two pad bytes and the status byte (p. 15), and the write-back formula counts those three in the bytes stored. So the
  programmed count includes them (inferred). Whether overflow is flagged when the frame alone exceeds the count or when frame plus
  three bytes does is unknown: the specification says only that a packet with "more than the RBC" bytes overflows (p. 16; the text does not expand RBC). Receiving a frame of
  length count minus 2 and then count minus 3 on a part would settle it.
- **Inferred, strong:** frames that arrive while the channel is inactive are lost, not held. The SEEQ receive FIFO must be read about every 800 ns on average (the 8003 FIFO is 16 bytes, so 12.8 µs at worst; SEEQ data book p. 8-23). HPC3 resets its own FIFO pointers when
  the channel is set active (p. 13), so nothing buffered before the restart reaches memory. The wire is not
  back-pressured.
- **Unknown:** whether HPC3 keeps reading the SEEQ FIFO while the channel is inactive, draining and discarding,
  or leaves it to overflow. That decides whether each lost frame produces SEEQ overflow status and an
  interrupt. HPC3 keeps processing SEEQ interrupts while inactive (p. 16), so a lost frame may raise an
  interrupt with overflow status in the receive control bits 5 to 0. The active state does not change in
  either case.

### Receive recovery in the IRIX driver (established, from the driver's interrupt handler)

1. Read the reset register. If bit 1 is set, write 2.
2. Reap: from the oldest armed descriptor, while bit 14 of word 1 is clear and armed descriptors remain, take
   the frame, count it in the interface's input counter, and pass it up. There is no per-interrupt limit below
   the ring size.
3. Read the receive control register. If the active bit is clear, read the receive current descriptor pointer
   (after the dummy read above) and keep, as the comparison target, the descriptor that carried end of chain
   before this pass.
4. Re-arm each empty slot up to the ring size, with a count of 1586 (the frame length is then 1583 minus the bytes left, and the status byte
   follows the data). Set end of chain on the new last descriptor, then clear it on the
   old last, and record the new last descriptor.
5. If the active bit was set at step 3, read the receive control register again. If it is now clear, read the
   pointer and take as the comparison target the new last descriptor from step 4. If it is still set, go on to
   transmit.
6. With the channel stopped, if the pointer equals the comparison target, write the next pointer from that
   descriptor's word 2 and restart the channel: if any descriptors are armed, write the SEEQ receive command as
   the match mode ORed with `0x3e`, write the receive control register as `0x200`, then write the SEEQ receive command
   as the match mode ORed with `0x3f` (established, IRIX base-release driver). Otherwise run the full reinitialisation: both channels stopped,
   the reset register set to 3, about 10 microseconds, cleared, every descriptor re-armed, the SEEQ
   reprogrammed, and both chains restarted.

The comparison is not with the last descriptor the pass reaped. The driver compares the stopped channel's
current descriptor with the descriptor it recorded as the end of the chain, taken before the refill in step 3
or, when the stop is only seen after the refill, the new last descriptor from step 4. A match means the ring
ran out of descriptors: the driver restarts from that descriptor's next pointer and loses nothing. Any other
stop resets the interface, which re-arms the whole ring and discards frames still waiting in it (established).

A receive buffer overflow stop is one of those other stops. The source has a branch that would restart without a reset on
the overflow bit, but it tests bit 11 of an 8-bit copy of the control register, so it can never be taken (6.5.7 source).
The 6.5.22 object keeps the dead test and always reinitialises (0x19d0 to 0x19dc), and the PROM's compiled test is
likewise constant false (PROM 0x9fc1addc). That the base release behaves the same is inferred.

Linux and the BSDs recover differently. They do not read the current descriptor pointer. They restart at their
next unreaped descriptor whenever the active bit is clear after a reap (established, from their drivers). Both
styles recover from a channel that stops at end of chain. Only the IRIX style also needs the current descriptor
pointer.

A model that stops at a descriptor other than the end-of-chain one (for instance one that refuses a descriptor whose bit 14 is clear), or that
does not implement the pointer at `0x18000`, forces the reset on every ring exhaustion. A model that stops at end of chain and implements the
pointer lets IRIX restart without a reset whenever the stop comes before the handler's first read of the receive control register.

Reachability on hardware:

- **Established reachable:** a SEEQ FIFO overflow stops the channel at a descriptor that is not the last one.
  Under the inferred update rule the pointer then names that descriptor, and IRIX resets the interface.
- **Inferred:** the channel stops at end of chain during one pass of the handler, after step 3 and before step
  5, and that pass re-armed at least one descriptor. The comparison target is then the new last descriptor,
  which the pointer cannot name, so IRIX resets even for a plain end-of-chain stop. The window is one handler
  pass.

## Transmit channel

HPC3 spec pp. 13-14, 16. Established unless marked.

- HPC3 fetches up to 80 bytes at a time into an 80-byte FIFO. It moves to the next descriptor when the count
  reaches zero and end of chain is clear. A frame may span descriptors. End of packet marks its last buffer,
  and HPC3 signals end of frame to the SEEQ with the last byte.
- When the SEEQ reports a frame sent, HPC3 writes the done bit (bit 15) into word 1 of that frame's first
  descriptor. The same write clears bits 14 to 0, and it is a bus write (p. 13). If the frame's last
  descriptor has the interrupt bit set, HPC3 then interrupts the host, after the frame has gone without a
  collision (p. 16). Once it has the acknowledgement for every frame up to an end-of-chain descriptor, it clears
  the active bit (p. 13).
- **Inferred:** the done bit is written before the interrupt for the same frame, because every driver's
  interrupt handler reads it to decide what completed.
- **Inferred:** bits 31 to 16 of word 1 survive that write. The specification says the field written is bit 15 set and
  bits 14 to 0 cleared, which is exactly the low half-word, and calls it "a gio64 bus operation" (p. 13). Linux relies on
  the upper bits surviving: it sets its own in-use flag in bit 24 (`HPCDMA_XIU`, `hpc3.h`) when it queues a frame and
  treats a descriptor as sent only when XIU and `ETXD` are both set (`sgiseeq_tx` and `kick_tx` in `sgiseeq.c`), so
  HPC3's write must leave bit 24 alone (inferred; the specification names only bits 14:0 as cleared, p. 13). Whether the write is a 16-bit store or a
  read-modify-write is **unknown**: both leave the upper bits as the CPU last wrote them, and the two differ only if the CPU
  changes the upper half of word 1 while the frame is in flight. Linux does that (it clears `EOX` on the previous
  descriptor of an active chain in `sgiseeq_start_xmit`), so a read-modify-write would be racy, but no source says
  whether it is. Settling measurement (hardware): on an Indy, queue a frame, change the upper half of word 1 from the CPU while the
  frame is on the wire, and read word 1 after the done write. The CPU's new value means a 16-bit store; the old one means a
  read-modify-write.
- A collision before the first 80 bytes leave the FIFO is retried from the FIFO. A later collision, sixteen
  failed attempts, or an underflow stops the channel, sets the status bits and raises the interrupt (pp. 14, 16).
- After a late collision, sixteen failed attempts or an underflow the channel stops with its active bit clear and an interrupt, and
  the status copies show the cause (pp. 14, 16). The status copy bits are the SEEQ transmit status bits (underflow bit 0, collision
  bit 1, sixteen collisions bit 2, success bit 3; [SEEQ sheet](../seeq_8003/README.md), data sheet pp. 4-5 and 4-6), copied into
  control bits 3:0; late collision is HPC3's own bit 4 and underflow is bit 0. The specification does not say which descriptor is
  current after the stop or whether the aborted frame gets its done bit. The done bit is written when the SEEQ acknowledges a frame
  as sent, so an aborted frame most likely does not get it (inferred; the IRIX driver below relies on that).
- Restart after a transmit stop (established, IRIX 6.5.7 source, its transmit interrupt path). After each interrupt
  the driver reaps finished frames, then looks at the transmit status. If the channel is stopped and the success bit is clear
  it counts underflows and late collisions, and for sixteen collisions it reads the pointer at `0x1a000` (the first descriptor of the
  packet in progress) and rewrites the next descriptor pointer with it, so the failed frame is sent again, up to a tunable number of
  tries. In every case it then takes the next descriptor pointer, skips descriptors whose done bit is set, and if it reaches a queued
  descriptor writes that pointer back and sets the transmit active bit. It does not reset the interface. The failed frame is sent
  again because it has no done bit, which fits the inference above. The 6.5.22 object does the same (0x940).
- The end-of-chain sample bit in the transmit count register shows whether HPC3 has already sampled end of chain
  for the frame in progress (p. 43). NetBSD and OpenBSD append to an active chain by clearing end of chain on the
  old last descriptor, and rely on the completion interrupt to restart the channel if they lost the race.
- With the write-control bit set, HPC3 writes the descriptor's inter-packet gap byte into SEEQ extended register 2
  after 80 bytes, or after a whole shorter frame, has gone to the SEEQ (p. 14).
- The transmit pointers at offsets `0x1a000` and `0x1a004` are not in the specification. The IRIX driver reads
  them in its transmit path and interrupt handler: the first descriptor of the packet in progress, and the first
  descriptor of the previous packet, which its reclaim walks. Software also writes both: the PROM loads them and the next
  descriptor pointer with one address at initialisation and at every transmit restart (PROM 0x9fc1a300, 0x9fc1a7d0,
  0x9fc1aaa4). On a restart it picks that address from the two pointers: the one whose frame has no done bit, the older of
  the two if neither has, or the next descriptor pointer if both have (6.5.7 PROM source). So software expects the pair to
  cover any unfinished frame. Their update rules in hardware are unknown.

## Register window of the SEEQ (established)

The SEEQ registers sit in a window of HPC3 at offset `0x54000`, up to `0x544ff`. SEEQ register n is at the window
base plus 4n, and the SEEQ data is in the low byte of each word. The Linux driver lays them out as 32-bit words, and
the IRIX driver uses the same stride (HPC3 spec p. 33 for the address map; the public drivers for the layout).

## Address map notes (established)

- The specification's address map (p. 33) assigns the 64 KiB block from offset `0x10000` to `0x1ffff` to the HD0,
  HD1 and Ethernet DMA channel registers. It does not list the two extra registers at offsets `0x18000` and
  `0x1a000`. The IRIX receive recovery depends on the first of them, so a decoder must cover it.
- The FIFO RAM windows are diagnostic and no driver uses them in normal operation. The specification's address map (p. 34)
  gives the receive FIFO window as read only, 8 KiB (`0x2c000` to `0x2dfff` from the HPC3 base) and the transmit FIFO window as
  write only, 8 KiB (`0x2e000` to `0x2ffff`); what lies behind them is only the 128 byte receive and 160 byte transmit FIFO RAMs
  (p. 2), so how the window addresses fold onto them is unknown. A model can decode the two 8 KiB ranges and
  ignore their contents.

## Software configuration and bring-up

Established (what each driver writes, not a hardware contract):

- The IRIX driver writes `dmacfg` = `0x00030026` and `piocfg` = `0x161` for the integral interface, then ORs `0xe000` into `dmacfg` (all three
  work-around enables on). NetBSD and OpenBSD write the same values (D1 6, D2 2, D3 0, all fixes, timeout 3; P1 1, P2 6, P3 1). Linux writes
  `piocfg` = `0x161` and `dmacfg` = `0x0003e026` at probe. A model needs only to store them: their timing effect is visible to software only
  as throughput.
- The PROM drives both channels, polled. It writes `piocfg` = `0x161` and `dmacfg` = `0x0001e026` with a 33 MHz GIO64
  bus, or `0x51` and `0x0001e015` at 25 MHz (PROM 0x9fc19ca0 to 0x9fc19cd8): all three work-arounds, timeout 1. Its
  receive descriptors have end of packet set and the interrupt bit clear, and its transmit descriptors have the interrupt
  bit clear (6.5.7 PROM source).
- Bring-up, as in IRIX's full reinitialisation (above) and the other drivers' reset sequences: reset, program the SEEQ through its window, build the descriptor rings, write each channel's next
  descriptor pointer and then set the channel active. The receive ring is a closed ring with end of chain kept on the last armed descriptor
  (above). Shipped `mtune/if_ec2` gives the IRIX receive ring 30 descriptors, 63 in promiscuous mode, tunable from 10 to 63.
- On a board with a second HPC3 (the Challenge S SCSI and Ethernet board), IRIX writes 1 to that chip's Ethernet reset register before
  its first use (public IRIX 6.5.7 board code).

## Byte order

Each channel's control register carries an endian bit (bit 8: 1 little-endian, 0 big-endian), and one global bit in the HPC3 miscellaneous
register selects the order of descriptor fetches; a descriptor has no endian bit. The contract for a little-endian CPU, and the IRIX and PROM
settings, are on [HPC3 byte order](../hpc3/byte-order.md) (rows 5 to 7 and 9). The SEEQ data is a byte in the low byte of each
register word (see the register window above). Established by the specification.

## Error behaviour

All established (HPC3 spec pp. 14-16, 39-44) unless noted:

- A frame longer than its receive buffer sets receive buffer overflow in the receive control register and stops the channel with an interrupt.
- A SEEQ receive FIFO overflow stops the channel at the current descriptor and interrupts; frames arriving while the channel is stopped are
  lost (inferred, strong; above).
- A transmit late collision (after the first 80 bytes left the FIFO), sixteen failed attempts, or an underflow stops the transmit channel,
  sets the status bits in the transmit control register and interrupts. An earlier collision is retried from the 80-byte FIFO.
- The SEEQ status is copied into the control registers (receive bits 5:0, 6 and 7; transmit bits 3:0, 4 and 7:5), so software reads the
  cause from the channel rather than from the SEEQ.
- No GIO64 parity or bus-error reporting is specific to the Ethernet channels (out of scope below).
- Unknown: the lost-frame status while the receive channel is stopped, how receive buffer overflow is cleared, and which descriptor an overflow
  stop leaves current (see Unknowns).

## Timing and ordering

- The write-back order for the end-of-chain receive descriptor is inferred in
  [Order of write-back and active clear](#order-of-write-back-and-active-clear-inferred); the transmit done bit is written before the
  interrupt for the same frame (inferred, transmit channel above).
- Receive descriptors are fetched once when the channel is made active and again after each frame is written back, so a clear of end of chain
  made later in memory can be missed (above, "When the descriptor is read").
- The SEEQ receive FIFO must be serviced about every 800 ns; a transmit FIFO holds 80 bytes and a collision before the first 80 bytes leave it is
  retried from it (HPC3 spec pp. 14-16; the SEEQ sheet has the data-sheet rates).
- HPC3 PIO to the SEEQ goes through the PIO timing register; the HPC3 PIO write queue orders reads and writes to one external device
  ([HPC3 page](../hpc3/README.md#timing-and-ordering)).
- Ethernet is the first channel HPC3 serves on the GIO64 bus (HPC3 spec p. 2).

## Revision differences

- **Established** (public IRIX 6.5.7 Ethernet driver and the HPC1 descriptor layout on the [SEEQ page](../seeq_8003/README.md)): the HPC1-based
  Ethernet (the Indigo and the HPC1 GIO Ethernet card) uses a different descriptor, with an owner bit at bit 31 of word 0 (receive; set while the chip owns the buffer) and the remaining byte count
  in its low 13 bits, an end-of-ring bit at bit 31 of word 1, and different register offsets; this page describes the HPC3 form only.
- **Established**: the IRIX 6.5.22 driver, the last for the Indy, handles descriptors as described here for the base
  release: the 1586 count, bit 14, the end-of-chain move, stopped-channel recovery (6.5.22 object, `if_ecintr` 0x1124),
  reset (0x55c), initialisation including the write at `0x18000` (0x0) and transmit restart (0x940).
- **Unknown**: any difference between HPC3 silicon revisions in the Ethernet channels; the one specification revision held states none. Route: a
  later specification revision or an errata notice.

## Software expectations

Established, for what each driver does; the sequences are in the interrupt table above and the IRIX recovery steps in
[Receive recovery in the IRIX driver](#receive-recovery-in-the-irix-driver-established-from-the-drivers-interrupt-handler). IRIX counts a reaped
receive descriptor in its interface input counter before it examines the frame's status, length or address (established), so that
counter includes frames the driver then drops. Linux and the BSDs restart a stopped receive channel at their next unreaped descriptor; IRIX also
needs the pointer at `0x18000`.
The PROM's network driver uses both channels without interrupts and needs the pointer at `0x18000` and the transmit
pointers at `0x1a000` and `0x1a004` (above).

## Algorithms

The receive frame length is the armed count minus the bytes left minus 3 (above). Not applicable beyond that: the Ethernet CRC, the address
filter and the multicast hash are in the SEEQ ([seeq_8003](../seeq_8003/README.md)), not in HPC3.

## Errata and driver workarounds

- **Established** (HPC3 spec p. 59 and the Ethernet text): descriptor pointers read wrongly after a pending PIO write, so a read of the receive
  current descriptor pointer needs a dummy read of the PIO configuration register first (above).
- Three SEEQ work-around enables in `dmacfg` are described in the specification (pp. 42-43, established): `fix_rxdc` (bit 13) clears HPC3's two end-of-packet flags on a receive discard (the SEEQ's RxDC signal; p. 15 says so for a discard in the first 64 bytes), to work around a SEEQ bug; `fix_eop` (bit 14) starts a timeout when the SEEQ reports end of packet, and a packet whose end-of-packet interrupt has not arrived when it expires goes to memory marked bad; `fix_intr` (bit 15) does the same from the end-of-packet interrupt, waiting for the end-of-packet flag. `pgm_timeout` (bits 17:16) sets the one counter both fixes use. Every driver turns all three on; Linux names none of them, and the IRIX 6.5.7 header comments agree in outline but are terse.
- `dmacfg` D1 is not implemented and behaves as 1 (spec p. 42).
- The specification's wording for the receive write-back ("the first word of the descriptor") is wrong; the count is word 1 (above).
- No HPC3 Ethernet erratum beyond these is held.

## Board wiring

- **Established** (HPC3 spec pp. 8, 56): the Ethernet channels have their own interrupt pin. **Established** (Linux headers): it is routed to
  local 0 bit 3 of INT2 on the Indy. The SEEQ registers are at the Ethernet device window `0x1fbd4000`, and the HPC3 of the Indy sits at `0x1fb80000`.
- **Established** (public IRIX 6.5.7 header, board status and control words in the HPC3's peripheral window): a status word has
  an Ethernet link bit (low means twisted-pair link, `0x80`) and an Ethernet power bit (`0x40`, +12 V present); a control word has bits for Ethernet
  auto or manual selection (`0x08`), port select (`0x04`, low TP, high AUI), 150 ohm or 100 ohm twisted pair (`0x02`) and a 4.5 dB threshold (`0x01`).
  The words are the status and write registers at `0x1fbd9860` and `0x1fbd9878`; the specification does not describe them. Which transceiver
  parts they drive is unknown; a board schematic (not held) would settle it.
- The loopback bit in the reset register drives the Manchester encoder's loopback pin (spec p. 41).

## Out of scope

- The FIFO RAM contents and the FIFO RAM test mode (diagnostic; no supported software uses them).
- GIO64 parity and bus-error reporting.
- The SCSI and PBUS channels of the same HPC3.
- The second HPC3 of the Challenge M and Indigo2 expansion, and the HPC1-based GIO card that the same drivers handle at
  other offsets.
- The SEEQ Ethernet controller itself. Its registers, banks and transmit and receive rules are in the [SEEQ sheet](../seeq_8003/README.md).

## Unknowns

Each item says what would settle it. Also listed in [open questions](../../questions/README.md).

- **Transmit stop state.** Which descriptor is current after a late collision, sixteen-collision or underflow stop, and whether
  the aborted frame gets its done bit (the done bit is inferred absent). Route: force each stop and read the pointers at
  `0x1a000` and `0x1a004` and the descriptor's word 1.
- **Receive overflow limit.** Whether the limit counts the two pad bytes and the status byte, and whether the receive byte-count
  register holds the end-of-packet (bit 30) and ownership (bit 14) bits the descriptor has; the specification's register
  table lists only the count, the interrupt bit and end of chain. Route: receive frames of length count minus 2 and count minus 3; read
  the register during a receive.
- **Channel-active store during channel reset.** Route: write the active bit with the reset bit set and read it back.
- **Receive write-back width.** Whether the write-back stores the whole of word 1 or only its low half. Route: a
  hardware read of a descriptor after a frame is stored, with its high bits compared before and after.
- **Receive current descriptor pointer update rule**, and why IRIX writes it at initialisation. Route: a hardware
  read of it after a stop at end of chain and after a SEEQ overflow stop.
- **Transmit pointers at offsets `0x1a000` and `0x1a004`**, and what updates them. Route: a hardware read during
  and after a transmit of two frames.
- **Lost-frame status** while the receive channel is stopped. Route: a hardware read of the receive control register
  after flooding a stopped channel.
- **Which descriptor an overflow stop leaves current**, and whether that descriptor is written back. Route: the same
  overflow capture as above, read against the descriptor memory.
- **Receive buffer overflow clearing.** The specification gives two clear methods, a write of one (p. 16) and a read of the control register (p. 41), calls the bit read only in its field table (p. 40), and does not say whether both methods work. NetBSD names reset bit 3 for it with a question mark, and no driver clears it. Route:
  a hardware test of each method on a frame longer than its buffer.
- **Width of the transmit done-bit write.** Whether the write is a 16-bit store or a read-modify-write. Routes tried:
  the HPC3 specification (p. 13), Linux and the two BSD drivers, the IRIX 6.5.22 driver's descriptor handling; none
  distinguishes the two (above).
- **Interrupt output level or pulse.** Whether the output is held until cleared (inferred above). Route: the read of the
  reset register and the interrupt line during a completion on a board, or a specification revision with the pin timing.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register inventory](registers.md#registers) |
| reset values | [Reset](#reset-established) |
| bring-up sequence | [Software configuration and bring-up](#software-configuration-and-bring-up) |
| interrupts | [Interrupt](#interrupt-established-with-two-inferred-points) |
| DMA and descriptor formats | [Descriptors](#descriptors-established-with-one-inferred-bit) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations (IRIX, PROM, Linux) | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: the channels move Ethernet frames unchanged and carry no pixel data |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at d24b4d56c5cb on 2026-12-24: 6 gaps fixed, 11 hardware-only, 0 model approximations listed below. Partial: unsettled without a board are the transmit stop state, the receive overflow limit, the channel-active store during reset, the receive write-back width, the receive current descriptor pointer update rule, the update rules of the transmit pointers at 0x1a000 and 0x1a004, the lost-frame status, the descriptor an overflow stop leaves current, the overflow clear methods, the done-bit write width and the interrupt output level.

No QEMU model of the HPC3 Ethernet channels exists at sgi-origami d21ddde88792, so there are no model approximations to list.
