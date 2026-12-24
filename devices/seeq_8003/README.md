# SEEQ 8003 and 80C03 Ethernet controller

Also searched as: Seeq 8003, 80C03, EDLC, SGI EDLC, IRIX `ec` / `if_ec2` driver, `sgiseeq`, HPC1 and HPC3 Ethernet.

The SEEQ 8003 is an 8-bit Ethernet data link controller. The Indy's HPC3 moves its frames to and from main
memory, and the SEEQ is reached by programmed I/O through the HPC3. The Indy carries an 80C03-compatible part (inferred; see below).
The register offsets, widths, field bits, reset values and grades are in
[`devices/seeq_8003/registers.toml`](registers.toml); the generated reference is `devices/seeq_8003/registers.md`. The DMA
channels and the descriptor rules are in the [HPC3 Ethernet sheet](../hpc3_enet/README.md). This page holds what the
unit does not carry.

Each fact carries one label. **Established** means the SEEQ 8003 data sheet states it. **Inferred** means the
80C03 additions, which rest on public drivers because the 80C03 data sheet is not held, or a driver's use of a
register, or a reasoned reading that the text gives. **Unknown** means the sources do not settle it. Nothing
here was measured on a board.

## Which part

**Inferred.** IRIX and Linux both read register 0 after reset and treat a low byte of zero as the 80C03.
NetBSD's `sq(4)` manual lists the 8003 and the "80c03 (aka SGI EDLC)" across the SGI machines. Reading the part
marking on an Indy board photograph would settle it. Unknown until then. The PROM's component name `NQ8003` is a fixed string
and does not discriminate, and the Indigo's part is a separate open question ([the IP20 Ethernet page](../../platforms/ip20/ethernet.md#which-part-unknown)).

## Sources

- **SEEQ 8003 EDLC Ethernet Data Link Controller** data sheet, document MD400024/B, November 1989, printed pages
  4-1 to 4-8, in the *1990 SEEQ Data Book*. Revision MD400024/C (May 1991) was compared on its first page.
  Cited as "8003 data sheet p. 4-N".
- **80C03** data sheet: not held. NetBSD's register header cites an LSI Logic 80c03 data sheet, and the archive and aggregator copies tried were not retrievable. Facts about the 80C03-only registers therefore rest on public driver headers and are
  inferred.
- **HPC3 Chip Specification**, revision 1.4, pp. 5, 13 to 16, 33 and 39 to 40, as used in the HPC3 sheet.
- **Linux** `drivers/net/ethernet/seeq/sgiseeq.c` and `sgiseeq.h` at the `references/code/linux` pin (`c339f4010dea`).
- **NetBSD** `sys/dev/ic/seeq8003reg.h` and `sys/arch/sgimips/hpc/if_sq.c` at the `references/code/netbsd` pin (`0747dc050541`).
- **OpenBSD** `sys/arch/sgi/hpc/if_sq.c` at the `references/code/openbsd` pin (`7011342f6a72`).
- **IRIX 6.5 base release**, IP22 Ethernet driver object, as in the HPC3 sheet.
- **IRIX 6.5.22**, IP22 Ethernet driver object `if_ec2.o` (the `IP22boot` set; sha256 `83bafab865f7c61ea68d302781cbc95f1394cbe284c233cd291335eb959e42b0`): `seeq_init` (0x358), the probe in
  `if_ecedtinit` (0x2a60) and the collision read in `if_ecintr` (0x1478), read as disassembly. Read for the gap, bank and
  control items below only; the interrupt handler was not compared with the base release.
- Locators for the 8003 data sheet: MD400024/B is pages 4-1 to 4-8 of the 1990 SEEQ Data Book, PDF pages 189 to 196 of
  `seeq-1990-data-book.pdf` (SHA-256 `9218dd702e1554e700668f7138019932e82eb1ccac883b0a7bbb0a0dba4a3c6b`); MD400024/C
  (May 1991) is the scan `seeq-dq8003-datasheet-iris.pdf` (SHA-256 prefix `ecbf1a21`). The IRIX 6.5 base-release IP22
  driver object `if_ec2.o` has SHA-256 prefix `990647b6`. The application brief that gives the FIFO depth is PDF page 567
  of the data book.

## On the Indigo

The Indigo reaches the chip through HPC1, at `+0x100` to `+0x11c` of an HPC1 window with the chip byte in bits 7:0 of each word. How
IRIX and the PROM drive it there, the reset and presence probe, the station address sources, the receive frame layout and the part
question are on [the IP20 Ethernet page](../../platforms/ip20/ethernet.md). That page also upgrades some 80C03 statements here from
one driver's use to two (the collision counter width and the no-carrier flag).

## Register window

Eight byte-wide registers, selected by A2 to A0. Behind HPC3, register *n* is at `0x1fbd4000 + 4n` (established,
HPC3 spec p. 33), with the data in the low byte.

## Registers by direction

**Established** (8003 data sheet p. 4-5). Reads and writes of the same offset mean different things.

| Reg | Read | Write |
|---|---|---|
| 0 to 5 | 8003: no read. 80C03: counters and flags, below | Station address bytes 0 to 5 in bank 0. Byte 0 bit 0 goes on the wire first |
| 6 | Receive status | Receive command |
| 7 | Transmit status | Transmit command |

On the plain 8003 every write to registers 0 to 5 goes to the station address, because the part has no banks. Bit 0 of byte 0 is the physical bit: 0 marks a station address and 1 a multicast or broadcast address (p. 4-4). Bit 7 of byte 5 is compared with the last bit of the received destination address (p. 4-5).

## 80C03 additions

**Inferred**, from the NetBSD header (which says it follows the 80C03 data sheet), the Linux driver header, the
OpenBSD driver and the IRIX driver's use.

Transmit command bits 6:5 select the bank for writes to registers 0 to 5: bank 0 is the station address, bank 1
the multicast hash bytes 0 to 5, and bank 2 the registers below. Value 3 is not described. IRIX and Linux read the collision counters with bank 2 selected. Both also read register 0 as the part probe right after an HPC3 reset, when the transmit command is clear (8003 data sheet p. 4-8) and so bank 0 is selected: IRIX in `if_ecedtinit` (0x2a60, the reset sequence ends at 0x2a44), Linux in `sgiseeq_probe` (the `collision_tx[0]` read after `hpc3_eth_reset`). NetBSD and OpenBSD do the same after writing `0xa5` to register 0 in bank 0 and expect zero back, not `0xa5`. So on an 80C03 a read of registers 0 to 5 returns the counter and flag registers with bank 0 as well as with bank 2 selected, and a read does not return the station address that a bank 0 write loads (**inferred**, rating established: it rests on three drivers' probe logic, not on a data sheet). NetBSD's header also labels banks 1 and 2 "(Writes)". No driver reads with bank 1 selected, so that case is **unknown**.

Reads of registers 0 to 5:

- 0 and 1: transmit collision counter. Low byte in 0; bits 2:0 of 1 are bits 10:8. 11 bits in all.
- 2 and 3: total collision counter, low byte and high bits. The width is not stated: NetBSD's header calls the two bytes LSB and MSB, but it calls the transmit counter's pair LSB and MSB too and IRIX masks that MSB to 3 bits (`if_ecintr` 0x1480), so the names do not give a width. IRIX never reads registers 2 and 3.
- 4: test register; do not use.
- 5: bit 0 SQE flag, bit 1 no-carrier flag.

Writes in bank 2:

- 0 and 1: multicast hash bytes 6 and 7.
- 2: inter-packet gap. HPC3 writes each frame's gap here when its write-control bit is set (HPC3 spec p. 14). The
  chip's encoding is unknown. NetBSD calls the register reserved and Linux writes zero. IRIX 6.5.22 `seeq_init` (0x358,
  stores at 0x420 to 0x480) writes `0x4f` to the transmit command (bank 2), then register 2 = `(-g << 4) & 0xff`, where
  `g = (10 * ec_ipg_delay + 8) / 16` limited to 15 (and 0 when the tunable is 0 or negative). The tunable is in
  microseconds, in addition to the 802.3 gap; its master file gives default 0 and range 0 to 24, so by default IRIX writes 0
  and the largest value (24) gives g = 15, exactly the clamp. The high nibble is therefore a negated count of 1.6 microsecond
  steps (16 bit times at 10 Mb/s). Established (what IRIX writes); the unit is **inferred** from the tunable's range and
  the clamp (established).
- 3: control. Bit 0 enables and clears the transmit collision counter, bit 1 the total counter, bit 2 the SQE
  flag, bit 3 the multicast hash filter, bit 4 receives short frames, bit 5 enables and clears the no-carrier
  flag. Linux and NetBSD agree on every bit. Writing 0 and then 1 to an enable bit clears the counter or flag.
  Counter clear sequences in the drivers: Linux reads the transmit collision counter and then toggles control bit 0 clear
  and set, as IRIX does. OpenBSD, after reading register 5 (SQE and carrier flags), writes control `0` and then restores
  bits 2 and 5 (`0x24`). All three are one clearing idiom: write the enable bit 0 then 1. Established.
  The IRIX driver loads `0x37` (bits 0, 1, 2, 4, 5: `if_ecedtinit` 0x2b38 to 0x2b3c, the same byte as Linux), adds bit 3
  (`0x08`) when the multicast hash is used (`ori` at `seeq_init` 0x500, stored at 0x504), and toggles bit 0 around each counter read and bit 5 in
  `check_carrier` (0xca8), all by clearing then restoring the stored byte. Established (what IRIX writes).
- 4: configuration. NetBSD's header gives the positions: bit 0 ignore the last four address bits, 1 auto-pad to 60 bytes,
  2 no preamble, 3 do not receive own frames, 4 no CRC, 5 AutoDUPLEX (ignore carrier), 6 write the CRC to the FIFO, 7 fast
  receive discard (**inferred**: one public header that says it follows the 80C03 data sheet). No Indy driver writes it, so no running software confirms them.

## How the IRIX ec driver uses it on the Indigo (receive path and re-initialisation)

From the IRIX 6.5.7 `ec` interface driver, the `if_ecintr`, `ec_init`, `ec_reset`, `seeq_init`, `ec_watchdog`, `ec_hang_recovery` and `ec_transmit` routines, in their R4000 Indigo (HPC1) form; the HPC3 form differs only in descriptor field positions (see the [HPC3 sheet](../hpc3_enet/README.md)). Established, read from the driver's source. The shipped 5.3 and 6.5.22 driver objects agree on the points that were compared (the [Indigo Ethernet page](../../platforms/ip20/ethernet.md) records the addresses).

**Receive: length and validity.** Descriptor word 0 holds the owner bit (bit 31, set while the HPC owns the buffer) and the remaining byte count in bits 12:0. The driver arms every buffer with a count of 1586 (`1514 + 8 + 64`: two lead bytes, the frame, one status byte, and spare room). An interrupt walks the ring while the owner bit is clear. For each descriptor: `length = 1586 - remaining - 3`. A length of zero or less is dropped (the "impossible length" case). The frame starts two bytes into the buffer and the status byte is the byte just past the frame, at frame offset `length`. A frame shorter than 14 bytes has its missing header bytes zeroed and is passed up as a too-small error. A good frame has bit `0x20` set in the status byte; otherwise the first of these bits found, in this order, classifies it: `0x08` short (not counted as an error), `0x04` dribble (framing), `0x02` CRC, `0x01` overflow. Only the status byte decides; no SEEQ register is read for a received frame. On HPC3 the same driver also silently drops a frame whose status shows a late receive discard (bit `0x40` with bits 5:0 clear) or a receive timeout (bit `0x40` with end-of-frame).

**Receive: re-arming.** After the walk the driver allocates a fresh mbuf for each consumed slot and rewrites the descriptor: count 1586, buffer pointer, owner bit set, end-of-chain clear (the other bits of the words are kept). The newest descriptor gets end-of-chain, the previous tail loses it. A full ring reset does the same to every slot (owner set, count 1586, end-of-chain only on the last).

**What starts a full re-initialisation (`ec_init`).** `ec_init` runs `ec_reset` (write 0 to the receive and transmit status words, `+0x3c = 7`, 10 us, `+0x3c = 4`), rebuilds both rings and calls `seeq_init`. These are the triggers:

1. The two-second watchdog tick finds receive DMA stopped. It also polls the interrupt handler in case an interrupt was lost.
2. The interrupt handler finds receive DMA stopped for a reason other than running out of descriptors (current receive pointer equal to the software tail) or an over-long frame.
3. The five-second transmit hang timer, started by the first transmit while none is running, fires. Any received frame or any reset cancels it.
4. Transmit reclaim finds the head descriptor's mbuf not matching the software list.
5. A run of transmit attempts (the tunable `ec_max_no_xd_cnt`, default 128) found too few free descriptors; the reset is queued as a zero-delay timeout.
6. A multicast address added or removed that changes the hash filter, or a change of promiscuous or all-multicast mode.

The old overflow-rate rule (`ec_oflow_check`) is compiled out in this source. `+0x3c` bits, from the driver's names (R4000 Indigo): bit 0 resets the channel and chip, bit 1 is interrupt pending (a write of one clears it), bit 2 selects normal mode as opposed to loopback; so `7` is reset plus clear plus normal and `4` is normal alone.

**Which registers it reads first.** The handler first reads the HPC control word `+0x3c` for bit 1 and, if set, writes `+0x3c = 4 | 2` to clear it. It does not read the SEEQ's own status registers in the interrupt path: the receive and transmit status the driver tests are the HPC's copies of them (receive status in bits 15:8 of `+0x38`, transmit status in `+0x34`). The only SEEQ registers it reads are the 80C03's transmit collision counters, registers 0 and 1 (low 8 bits and bits 10:8), and only when there were outstanding transmissions and the part probed as an 80C03; it accumulates the count into the interface collision total and clears the counter by writing the control register with bit 0 cleared and then set again. On a plain 8003 it uses a collision count kept by the platform instead.

## Identification

**Inferred** from each driver. IRIX resets the interface and then reads register 0; Linux reads register 0. Both treat a low byte of zero as the 80C03. NetBSD and OpenBSD write `0xa5` to register 0 in bank 0 and read it back. Zero means the 80C03,
because the read returns the collision counter. The plain 8003 has no register 0 read, so its result there is
undefined.

**Do the drivers enable 80C03 mode?** They differ. OpenBSD writes `0xf0` to the transmit command register on an 80C03
right after its identification test ("enable 80C03 mode" in NetBSD's header) and its very next write selects bank 0 and
overwrites it, so its own sequence does not depend on `0xf0` persisting. Linux and IRIX never write `0xf0` and go
straight to bank 2 with `0x4f`; NetBSD never selects bank 2. So the bank selection works without a prior `0xf0`, because
the vendor's driver ran on the real hardware that way (established). Whether silicon needs `0xf0` for some other
feature is unknown (already listed under Unknowns).

## Receive

**Established** (8003 data sheet pp. 4-3, 4-4, 4-7, 4-8). The receive FIFO must be serviced every 800 ns on
average to avoid overflow. **FIFO depth: 16 bytes, inferred** (vendor application brief only; the data sheet pages do not state it). The SEEQ data book's application brief "DMA Interconnection to the 8003" (printed
page 8-23, PDF page 567 of `seeq-1990-data-book.pdf`) says the 8003 has transmit and receive FIFOs 16 bytes deep, so it
must transfer data at least once every 12.8 microseconds when active (16 x 800 ns). The MD400024/C block diagram
(first page, p. 1-1) is the datasheet's second cite for the depth; that scan is not text-searchable and was not
re-checked here. The 800 ns average service interval is on the 4-x pages; the 16-byte depth and 12.8 us worst case are
only in the application brief. A frame whose receive FIFO is not read in time overflows. The frame passes without preamble and FCS. At the end of a frame the status is loaded, subject to
the old/new rule, and an interrupt is raised if its condition is enabled.

Receive status (register 6, read) has bits 5 to 0 for overflow, CRC error, dribble error, short frame, end of
frame and good frame, and bit 7 for old/new. Reading it clears the receive interrupt. Old/new is set on a read or
on reset and cleared only when status is loaded for a frame of interest, one whose condition is enabled in bits
5 to 0. While it is zero the register is write-protected. A frame received before the status is read is discarded
and its status is not loaded.

**RxDC** (receive discard) is asserted, and the FIFO cleared, for an overflow, CRC error or short frame when the
matching interrupt enable is clear (**established**, 8003 data sheet p. 4-7). When the enable is set, the frame is passed
with an end-of-frame marker, so errored frames can be received. An address mismatch and a status lost because the previous status was not read also assert RxDC, and the command register has no enable for either (**established**, p. 4-7). Reception ends at the first mismatch (p. 4-4). A short frame is one under 64 bytes including the check sequence (p. 4-4).

HPC3 turns these into its own late-discard rules (HPC3 spec p. 15); see the [HPC3 sheet](../hpc3_enet/README.md).

**Established** (p. 4-7): with the IRIX enables (bits 5 to 1 and bit 0 all set), only address mismatches and lost status
cause RxDC. Overflowed frames are passed and marked.

**Behind HPC3 (HPC3 spec p. 15, established for HPC3).** An RxDC within the first 64 bytes of a frame makes HPC3 rewind
its receive FIFO and carry on with the next frame; an RxDC later in the frame makes HPC3 end the frame early and mark it
with its late-discard bit. The status byte HPC3 appends to each received frame in memory is the low byte of HPC3's receive
control register: SEEQ status bits 5:0, HPC3's late-discard bit 6, and SEEQ bit 7 (**inferred**, from the HPC3 spec
pp. 15 and 39 to 40 and from the IRIX driver, which treats a byte with bit 6 set and bits 5:0 clear as a late receive
discard). HPC3 spec p. 15 says the byte after the packet stores the packet's status and that a late discard is flagged in it, and pp. 39 to 40 define receive control bits 5:0 as a copy of the SEEQ receive status, bit 6 as late discard (alone) or timeout (with bit 4) and bit 7 as the old/new copy; it does not say the appended byte equals that register's low byte, so a capture of a received frame's trailing byte would settle it). For a good frame received with the IRIX enables the trailing byte is therefore expected to be `0x30` (bit 5
good frame; bit 4 end of frame set, **inferred** from the data sheet's "any type of frame except overflow"; bit 7
**inferred** clear, because the status was new when HPC3 copied it). Unconfirmed against any capture.

Receive command (register 6, write) bits 5 to 0 enable the interrupts named above, each at the position of its receive
status bit (bit 0 overflow, 1 CRC, 2 dribble, 3 short frame, 4 end of frame, 5 good frame; the status figure shows bit 6 unused;
**established**, 8003 data sheet p. 4-6, command and status figures), so a model may AND the command with the status byte. Bits 7:6 set the match
mode: 00 receiver off, 01 all frames, 10 station and broadcast, 11 station, broadcast and all multicast
(**established**, 8003 data sheet pp. 4-6, 4-7). The IRIX driver ends with bit 0 set too, so the overflow
interrupt is enabled in practice.

## Transmit

**Established** (8003 data sheet pp. 4-3, 4-4, 4-8). The transmit FIFO needs a byte every 800 ns on average. On a
collision the chip sends jam, asserts TxRET, which clears its FIFO, and backs off by a truncated binary
exponential of up to 2^10 slot times of 51.2 µs. After 16 collisions it sets the 16-collision and collision
bits. On underflow it stops and sets the underflow bit. Status is loaded after every attempt. The transmit FIFO is also 16 bytes deep (data book application brief, p. 8-23, as under Receive), so the host or DMA engine must supply a byte at least every 800 ns on average, no more than 12.8 us when the FIFO is full-to-empty.

Transmit command (register 7, write) bits 3 to 0 enable interrupts on underflow (bit 0), collision (bit 1), 16 collisions (bit 2) and
success (bit 3); bits 7:4 are shown as zero (**established**, 8003 data sheet p. 4-5, figure; Linux's driver names the same four bit values). Transmit status (register 7, read) reports the same four
bits at the same positions, with old/new in bit 7 and bits 6:4 shown as unused (p. 4-6): set on each read and on reset, cleared when new status is loaded at the end of
every attempt. Reading it clears the transmit interrupt (**established**, pp. 4-5, 4-6).

Linux's header names bit 4 of its "transmit status" late collision, but that word is HPC3's own status register (it also holds HPC3's DMA bits), and the HPC3 specification defines its bit 4 as HPC3's late-collision flag. No held source shows the chip itself reporting a late collision at bit 4: unknown; the 80C03 data sheet would settle it.

HPC3 restarts a frame from its 80-byte buffer on an early collision and treats a later one as a late collision
(HPC3 spec p. 14).

## Byte order

The chip is 8 bits wide, so it has no word order of its own. Behind HPC3 each register is a 32-bit word with
the data in the low byte (established, HPC3 spec p. 33); on the Indigo the chip byte is in bits 7:0 of each HPC1
word, which IRIX and the PROM access as words and NetBSD as the low byte of the big-endian word (established; see [the IP20 Ethernet page](../../platforms/ip20/ethernet.md)). Station address byte 0 bit 0 goes on the wire first
(established, 8003 data sheet p. 4-5). In the multicast filter, byte 0 is the least
significant and byte 7 the most significant (inferred, NetBSD header).

## Timing and ordering

- The receive and transmit FIFOs must be serviced every 800 ns on average (established, 8003 data sheet
  pp. 4-3 and 4-4). Behind HPC3 the DMA engine meets this, not the host.
- Old/new status ordering: a status register is write-protected and holds an older frame's status until it is
  read (see Receive and Transmit above).
- The bank-select ordering: the transmit command's bits 6:5 must be set before a write to registers 0 to 5, and
  every driver writes the command first (established).
- After an HPC3 reset the part probe reads register 0 with the transmit command clear, so bank 0 is selected
  (see Identification). The gap between reset and the first register access is the HPC3's reset sequence, on the
  [HPC3 sheet](../hpc3_enet/README.md).
- The data sheet recommends writing the command registers only in interframe gaps; the command and status registers
  can be accessed at any time (**established**, 8003 data sheet p. 4-4).

## Algorithms

The 8003 has no multicast hash: in match mode 3 it receives every frame whose first address bit is 1 (**established**, data sheet p. 4-4). The 80C03 adds a hash over eight bytes, enabled by control bit 3 (inferred, NetBSD header and IRIX
use). The IRIX driver computes the filter bit for an address as the top six bits of a reflected CRC-32 (polynomial
`0xedb88320`, register started at all ones, no final inversion) run over the six destination address bytes, so the index is 0 to 63; bit
*n* goes in filter byte *n* >> 3 at bit position *n* & 7, filter bytes 0 to 5 are written to bank 1 registers 0 to 5 and bytes 6 and 7 to bank 2
registers 0 and 1 (**established**, IRIX 6.5.7 source for the driver; the chip must agree with the driver, but no held
document states the chip's own hash, so that is not established). The Linux and BSD drivers never use the filter and the 80C03 data sheet is not held; it, or a board test
that sets one filter bit and sends frames to addresses whose hashes differ, would settle the chip's own function. A model that
ignores the hash passes every multicast frame in match mode 3, which IRIX uses with multicast. That is a superset of the
hashed set; sending to a group that was not joined, and whose filter bit is clear, would discriminate.

## Revision differences

The 8003 has no banks and no read of registers 0 to 5. The 80C03 adds the banks, the counters and flags, the
hash filter, the gap and control registers and the configuration register (see 80C03 additions, inferred). The
8003 data sheet MD400024/B was compared with revision C on its first page only, and the diffs between the two
revisions are not recorded here. Unknown whether any board revision uses the plain 8003.

## Errata and driver workarounds

- The 8003 data sheet in the held data book carries no errata list.
- OpenBSD writes `0xf0` to the transmit command before the station address and its next write overwrites it; no
  documented bank or feature needs it (unknown, see Unknowns).
- IRIX recovers from a stopped receive DMA, a missed interrupt and a stuck transmit by a full re-initialisation;
  the triggers are under "How the IRIX ec driver uses it on the Indigo" (established).

## Board wiring

- Behind HPC3 on the Indy: register *n* at `0x1fbd4000 + 4n`, the chip's INT goes only to the HPC3 and the HPC3
  forwards its own interrupt (established, HPC3 spec p. 33 and p. 15; see Interrupt).
- On the Indigo: HPC1 window `+0x100` to `+0x11c`. The chip's INT is not wired to the host; the unit reaches
  the CPU through INT2 local 0 bit 3 (established, from the IRIX driver; see
  [the IP20 Ethernet page](../../platforms/ip20/ethernet.md#interrupt-established)).
- Clock, encoder pins and the physical interface are out of scope here.

## Interrupt

**Established:** INT is asserted while any enabled transmit or receive condition is pending, and it is cleared
when the status register holding the cause is read (8003 data sheet pp. 4-6, 4-8).

**Established** (HPC3 spec p. 15): on INT HPC3 polls the SEEQ, copies both status registers into its own Ethernet
status registers and may then interrupt the host. **Inferred:** the host never sees INT itself, and a host read of the
SEEQ status registers through programmed I/O also clears INT.

## Reset

**Established** (8003 data sheet p. 4-8): reset clears both command registers, the transmit status register and
receive status bits 0 to 5, and sets the old/new bits. It also asserts RxDC and TxRET, clears both FIFOs and holds TxRDY low during reset (p. 4-8). Station address registers are not listed as cleared. **Unknown:** the reset values of the station address registers and of the 80C03 control register; see Unknowns.
**Inferred:** the 80C03's collision counters are zero after reset, because three drivers detect the part by
reading zero there.

## How the drivers program it

**Inferred** for every row. Each driver's use is established, not a statement of the hardware, so
these rows say what the drivers do and the register table above says what the chip does.

| Step | IRIX | Linux | NetBSD / OpenBSD |
|---|---|---|---|
| Reset | HPC3 reset register set to 3, a wait, then 0 | same | same |
| Station address | TX command 0 (bank 0), registers 0 to 5 | same | TX command 0 (OpenBSD writes `0xf0` first), registers 0 to 5 |
| Multicast | bank 1 registers 0 to 5, bank 2 registers 0 and 1, control bit 3 | not used | not used |
| TX command | `0x4f` on 80C03, `0x0f` on 8003 | same | `0x0f` |
| Control (bank 2 register 3) | `0x37`, plus `0x08` with multicast | `0x37` | OpenBSD `0x24` after a zero write; NetBSD none |
| Gap (bank 2 register 2) | `(-g << 4)`, g from a tunable (default 0, so 0) | 0 | none |
| RX command | mode, `0x3e`, start HPC3 receive, then mode `0x3f` | mode, `0x3e`, then start | mode, `0x3e`, then start |

Mode is `0x80` normally, `0xc0` with multicast and `0x40` promiscuous, in all drivers. `0x4f` selects bank 2 and
sets all four transmit interrupt enables. The IRIX receive sequence departs from the HPC3 recommendation (receive
bits 5 to 1, transmit bits 3 to 0; HPC3 spec p. 15), by enabling the overflow interrupt too.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers by direction](#registers-by-direction) and [Register window](#register-window) |
| reset values | [Reset](#reset) |
| bring-up sequence | [How the drivers program it](#how-the-drivers-program-it) |
| interrupts | [Interrupt](#interrupt) |
| DMA and descriptor formats | Not applicable: the chip has no DMA; descriptors are the HPC3's, in [the HPC3 sheet](../hpc3_enet/README.md#descriptors-established-with-one-inferred-bit) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Receive](#receive) and [Transmit](#transmit) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [How the drivers program it](#how-the-drivers-program-it) |
| pixel formats and arithmetic | Not applicable: a network controller carries no pixel data |
| algorithms | The 8003 passes every multicast frame in mode 3, with no hash ([Algorithms](#algorithms)). Unknown: whether the 80C03 hash (control bit 3) narrows multicast reception; would be settled by the 80C03 data sheet or a board test with one filter bit set |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Out of scope

- Encoder and decoder pins and collision timing.
- The 80C03 configuration register, which no Indy driver uses.

## Unknowns

These are also listed in [open questions](../../questions/README.md).

- **The 80C03 data sheet.** It is not held. Route: a copy of the data sheet, or a board's part marking.
- **The chip's own multicast hash.** The IRIX driver's function is above; the chip's is not stated by any held document. Route: the 80C03 data sheet, or a board test with one filter bit set.
- **Bank 2 register 2 encoding in the chip.** What IRIX writes is decoded above. Which unit the high nibble counts is
  inferred from the tunable's range. Routes tried: the 80C03 data sheet (not held), the three public drivers, the IRIX
  driver and its master and tuning files. Software-only end state unless the data sheet turns up.
- **Whether `0xf0` in the transmit command is needed for any feature.** The OpenBSD driver writes it, and its
  next write overwrites it, so its sequence does not need it. Route: a board test of a feature that a driver
  enables only after writing `0xf0`.
- **Bank 1 and bank 3 reads of registers 0 to 5.** Reads with bank 0 and bank 2 return the counters (above, inferred
  from the drivers' probes). No driver reads with bank 1 selected and none writes bank 3, so no shipped or public
  software depends on them.
- **Reset values** of the control register and the station address registers. Route: a copy of the 80C03 data sheet, or a board read taken before firmware runs (a read after firmware has run is not a reset value).
- **Width of the total collision counter**, and the bits of its high register above bit 0. Routes tried: the three
  drivers (none reads it), the IRIX driver (reads only registers 0 and 1), NetBSD's header (names LSB and MSB, no width).
- **Whether NetBSD's configuration bit positions match the part.** They are inferred from that one header, and no
  driver for an Indy writes the register. Route: a copy of the 80C03 data sheet.
- **Other byte lanes.** Behind HPC3 the unused bits of the register word read back as 0 (**established**, HPC3 spec p. 5). HPC3 ignores the two low address bits and transfers a whole word (p. 5); what a store that misses bits 7:0 does to the register is not stated. The Indigo's HPC1 behaviour is unknown for both. Route: a capture.
- **Bank 2 register 5.** The NetBSD and OpenBSD header names it reserved, and no source says what a write does. Route: a copy of the 80C03 data sheet.
- **Control bit 3 in mode 3.** Whether the 80C03 hash narrows multicast reception when bit 3 is set. Route: a copy of the 80C03 data sheet, or a board test that sets one filter bit.

## Cold read

Last read at 31e299e75343 on 2026-12-24: 9 gaps fixed, 3 hardware-only, 12 model approximations listed below.

- Reset clears the control byte; the page gives no reset value for it.
- Reset clears the gap and configuration bytes; the page gives no reset value for either.
- Reset keeps the station address and hash bytes; the page does not list them as cleared and gives no value.
- Control bit 3 has no effect and mode 3 passes every multicast frame, so the 80C03 hash is not modelled.
- No collision, underflow or carrier loss occurs, so transmit status is always success and registers 0 to 5 read zero.
- Received frames under 60 bytes are padded and passed as good; the page says a frame under 64 bytes with its check sequence is short.
- Overflow, CRC, dribble and short statuses are never produced, so the RxDC rule for errored frames is not modelled; accepted frames are delivered whatever the enables say.
- The HPC1 reads each status at once, so no frame is discarded for an unread status, which the page says the chip does.
- Gap, control and configuration bytes are stored and not acted on.
- Writes to registers 0 to 5 in bank 3 and to bank 2 register 5 are dropped; the page gives no effect for either.
- Stores that miss bits 7:0 are dropped and the other lanes read zero; the page does not say what the HPC1 does with either.
- No time is modelled, so the 800 ns FIFO service interval is not enforced.
