# O2 MACE Ethernet: what drivers and diagnostics settle

This page answers questions the [register page](mace-ethernet.md) leaves open:
transmit abort, forced collisions, the receive threshold, receive cluster
underflow, what gates the threshold and link-failure flags, the registers from
`0xa0` to `0xf8`, the multicast hash test bit, receive status flags and receive
memory errors. An O2 model implementer needs each of them.

Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown. A
fact read from shipped software is established as what that software expects,
not as a measurement of the chip.

Sources:

- **[mace]** *MACE I/O ASIC Specification*, chip revision 2.0, printed pages.
- **[crime]** *CRIME 1.5 Specification*, revision 0.3, PDF pages.
- **[ko]** the IRIX 6.5.30 IP32 Ethernet module `if_me.o`, sha256
  `5eac39161d831003e42af54e0af806db7606d1d361df1459ddca4dcae3437710`; addresses
  are offsets in its text.
- **[ide]** the IP32 standalone diagnostic `ide.IP32`, sha256
  `9c2ded7e65b68405131606bc34389872c89307c8089fe2f7df5b01454aafea13`; addresses
  are virtual.
- The IRIX 6.5.7 source of the same driver and diagnostic was read to interpret
  the two binaries.

## Transmit abort and command bit 23

- The specification says two things. The abort status flag means the transmitter
  aborted and DMA has stopped, a fatal error ([mace] 72). Command header bit 23
  asks for transmit DMA to be terminated on an abort ([mace] 79). Which the chip
  does with bit 23 clear is **unknown**.
- The IRIX driver sets bit 23 only while the interface's debug flag is on
  (established, [ko] 0x2a7c to 0x2a98).
- On an abort the driver branches on the revision field of MAC control. Below 2
  it resets and reinitialises the whole block. From 2 it only sets the transmit
  DMA enable again (established, [ko] 0x15cc to 0x160c).
- The specification names revisions 0 and 1 only ([mace] 71), so on those parts
  the driver recovers the same way whether DMA stopped or not (inferred). The
  write from revision 2 is harmless if DMA never stopped, so it does not show
  that an abort stops DMA.
- Linux and OpenBSD log the abort and neither reset nor re-enable there; NetBSD
  reinitialises (established, their interrupt handlers). None sets bit 23.
- For a model, stopping on abort only when bit 23 is set is the one reading under
  which the bit does anything (inferred). No shipped software tells the two
  apart, so the software and documents held do not settle it.

## Forced transmit collision

Bit 4 of MAC control means something only in internal loopback, where bit 2 is
set. Then it "will cause a collision indication to be reported to the MAC", and
the page says the test can use that to "force retries and transmit packet
aborts" ([mace] 71).

- Excess or late: **inferred excess**. The page's wording is retries ending in
  an abort, and the drop for exhausted retries is bit 26 ([mace] 79). Late
  collision (bits 20 and 28) is not excluded, and the page does not say which
  status the forced collision reports.
- Retry count: **unknown**. The retry field is four bits, 19:16 ([mace] 79), so
  it cannot hold a count above 15, and the page does not say what it holds when
  the packet is dropped.
- Settling route: a later revision of the specification, or an erratum, that
  states the result of the loopback collision.
- No shipped software forces one. The census lists five MAC control sites, all
  in the standalone diagnostic: one read and four stores, and each store writes
  0 or 1 to the whole register (established from software; `ide.IP32`
  0xa00e179c, 0xa00e17a8, 0xa00e1bf8 and 0xa00e1c48).

## Receive threshold polarity

The threshold condition holds while the cluster FIFO count differs from the
threshold, and does not hold while they are equal (established).

- The prose says so three times ([mace] 73, 74 and 80). The Boolean on pages 73
  and 74, `!(Threshold != FIFO Count)`, says the opposite and is a misprint
  (inferred from what follows).
- The IRIX driver writes the number of clusters it posted, normally 16, as the
  threshold, with the receive interrupt enabled (established, [ko] 0xdac to
  0xdc0). With the opposite polarity the interrupt would be pending while idle
  and drop when a packet used a cluster.
- The diagnostic posts one cluster, sets the threshold to 1 and enables both DMA
  directions, then polls until any of status bits 7:0 is set and requires bit 5
  after the packet arrives (established, [ide] 0xa00db454 to 0xa00db4c8 and
  0xa00db65c). With
  the opposite polarity bit 5 would be set before any packet.
- Linux also writes its buffer count as the threshold (established, its reset
  routine).
- A count above the threshold also differs, so it also satisfies the condition
  (inferred from "does not equal", [mace] 80).

### Bits 5 and 0 drop without an acknowledge

Status bit 5 follows the condition: once the driver has reposted clusters and
the count equals the threshold again, it reads 0 with no write to the status
register (established as a software requirement).

- The IRIX interrupt handler loops until status bits 7:0 all read 0. It
  acknowledges bits 1, 2 to 4, 6 and 7, and never bit 5 on the normal receive
  path (established, [ko] 0x1b24 to 0x1be8). The one write of `0x20` is for a
  cluster with no valid status (established, [ko] 0x22d0). A bit 5 that stayed
  latched would hang the handler after the first packet.
- The same loop answers bit 0 by writing 0 to the transmit interrupt alias, not
  by clearing the bit, and the driver runs with that enable off. So bit 0 reads 0
  while its enable is clear, even with the ring empty (established as a software
  requirement, [ko] 0x1bc0 to 0x1bd0).
- This overrules the register page's reading that a disabled output leaves its
  event latched. What the other flags do is unchanged.

## Receive cluster underflow

Status bit 6 is the flag for a frame the block could not queue because the
cluster FIFO was empty ([mace] 72). Unlike flags 3, 4 and 7, page 72 does not
say it stops DMA.

- **When it is set.** It takes both an empty FIFO and an arriving frame
  (established, [mace] 72). The IRIX driver reads the flag the same way, as an
  empty cluster list (established from software, IRIX source). That it does not
  wait for the internal receive buffers to fill is inferred: that event has its
  own fatal flag, bit 7. The point within the frame at which it is set is
  **unknown**.
- **The frame.** It is dropped (inferred). Page 72 says it could not be queued,
  and the IRIX driver counts an input error for the flag (established from
  software, [ko] 0x137c to 0x1390). The block diagram draws two 256-byte
  receive buffers in front of memory ([mace] 82), so whether a short frame can
  wait there for the next posted cluster is **unknown**.
- **Further frames.** Each later frame that finds the FIFO empty sets the flag
  again (inferred from "new packets arrived", [mace] 72). Whether it comes back
  after an acknowledge with no new frame is **unknown**. Page 72 words it as an
  event, and bit 5 as a condition that is valid, which favours no (inferred).
  Linux acknowledges the flag and turns receive DMA off until its receive pass,
  with a comment that more underflow interrupts would otherwise loop the handler (established from
  software, `meth.c` at `db2ddb871435`, unchanged in substance since
  2.6.12-rc2). The comment does not say whether traffic causes them.
- **DMA, count and pointers.** Receive DMA keeps running (inferred, [mace] 72;
  the IRIX driver goes on receiving without rewriting DMA control). The count
  stays zero and neither index moves: hardware never underflows the FIFO and
  takes an entry only when DMA into its cluster completes (inferred, [mace] 75
  and 80).
- **IRIX driver.** It first takes the completed clusters and reposts, then
  shortens the receive interrupt delay by one count if it is above zero, counts
  an input error and an underflow, and writes `0xc0` to `0x0c`, which clears
  bits 6 and 7 (established from software, [ko] 0x1310 to 0x1390 and 0x1b44 to
  0x1b64). It resets the block for bit 7 only ([ko] 0x1394 to 0x13b8). It tracks
  the five-bit read alias ([ko] 0x2098), so it can tell sixteen used clusters
  from none without this flag.
- **Diagnostics and PROM.** The diagnostic's loopback packet test checks bits
  3, 7 and 5 and not bit 6 (established, [ide] 0xa00db614, 0xa00db638 and
  0xa00db65c). The standalone network driver in the IRIX source never reads
  interrupt status; the stock PROM binary was not traced for it.
- **Linux.** Its receive loop compares a four-bit read index with its own, so
  after all sixteen clusters fill the two look equal. With the flag set it steps
  the index back by one, takes fifteen clusters and reposts them; the last one
  follows on the next pass (established from software, `meth.c` receive path).
  Without the flag, the threshold condition stays true and nothing is reposted.

A silicon observation, or a later specification or erratum, would settle the
unknowns here.

## What gates the threshold and link-failure flags

| Flag | Receive DMA enable | Transmit DMA enable | MAC core reset |
| --- | --- | --- | --- |
| 5, receive threshold | masked when clear (established, [mace] 73) | no dependence (inferred) | no dependence (inferred) |
| 2, link failure | no dependence (inferred) | masked when clear (inferred, [mace] 73) | **unknown** |

- Page 73 says a clear receive enable masks "receive interrupts", and a clear
  transmit enable masks "non-fatal transmit interrupts". Whether masking keeps
  the status bit clear or only keeps it off the interrupt line is **unknown**.
- Bit 2 is established as the link-failure flag, raised when the PHY reports a
  failed link and MAC control bit 7 enables the scan ([mace] 71 and 72). Only
  its masking by the transmit enable is inferred: page 72 lists it as a
  transmit condition and does not call it fatal.
- The core reset drives the MAC110 core ([mace] 71). The cluster FIFO belongs to
  the receive DMA logic, outside that core ([mace] 80 and 82), hence bit 5's
  entry. The document does not say whether the link scan runs while the core is
  in reset.

## Registers from 0xa0 to 0xf8

The offsets `0xc0` to `0xf8` are named as two transmit packets' command header
and three concatenation pointers each, read-only and diagnostic ([mace] 70).

- The diagnostic treats all twelve doublewords from `0xa0` to `0xf8` as 64-bit
  read/write storage. With the MAC core held in reset it writes all ones,
  `0xaaaaaaaaaaaaaaaa`, `0x5555555555555555` and zero to each, and requires each
  read to return the whole value (established, [ide] 0xa00da52c to 0xa00da668,
  patterns at 0xa02222e8, called at 0xa00dbf8c).
- So the access mask it expects is all 64 bits, including the upper bits of both
  station addresses (`0xa0`, `0xa8`) and bits 63:32 and 12:0 of the ring base
  (`0xb8`). This contradicts the table's bit ranges and its rule that undefined
  bits read as zero ([mace] 70), and the specification's read-only marking of
  `0xc0` to `0xf8`. A model that masks any of these writes fails the diagnostic.
- Only the low 48 station bits and ring base bits 31:13 have a known effect. The
  rest are storage that reads back (inferred).
- The IRIX driver never writes `0xc0` to `0xf8` and reads them only in its
  kernel debugger dump of `0x00` to `0xff` (established, [ko] 0x33c8 to 0x350c;
  no other access in the module).
- During transmission the engine presumably loads these words with the header
  and pointers of up to two packets it is working on (inferred from the names,
  [mace] 70). Which slot takes which packet, what they hold afterwards, their
  reset values and whether a write lands while DMA runs are **unknown**. A model
  that keeps them as storage and copies each fetched header and pointers into
  one slot satisfies everything read here.
- The diagnostic does not test `0x80` to `0x98` and the driver only dumps them,
  so their contents stay **unknown**.

Other masks the diagnostic expects, from the same run (established, [ide]
0xa00da138 and 0xa00da3b8):

- MAC control keeps the written value in bits 28:1.
- DMA control keeps bits 15:0, the delay register bits 5:0, the PHY address
  register bits 9:0.
- Writing `0xffff` to the transmit interrupt alias of an all-zero DMA control
  reads back `0x0001` there; writing it to the receive alias reads `0x03f0`.

## Receive status flags

The flags are in the status vector table ([mace] 81). Three questions it leaves
open:

- Broadcast and bit 19: **inferred yes**. The table gives bit 19 as "multicast
  packet" and bit 20 as "broadcast packet", and does not say whether a broadcast
  also sets 19. The address section defines a multicast destination as one whose
  first byte has its low bit set ([mace] 77), and an all-ones broadcast address
  has that bit set. Nothing on page 81 excludes broadcasts from bit 19. IRIX
  counts bits 19 and 20 into separate counters with no exclusion (established
  from software, `if_me.o` 0x1e68 to 0x1e94), and so does the specification's
  sample driver (established from software, [mace] printed page 104). Neither
  shows what the chip sets. Settling route: a published capture from matching
  silicon, or an erratum.
- Bit 25 in all-multicast and promiscuous modes: **unknown** for all-multicast.
  The page calls bit 25 "multicast filter match" and says nothing about frames a
  mode admits without a hash match ([mace] 71, 81). For promiscuous mode, IRIX
  and the specification's sample driver both treat a frame with none of bits 20,
  25 and 26 set as promiscuous-only (established from software, `if_me.o` 0x1ea0
  to 0x1f80; [mace] printed page 104). So bit 25 is not the promiscuous admit flag
  (inferred from software). Settling route: as for broadcast.
- Secondary address: **unknown**. The register table names `0xa8` a secondary
  physical or multicast station address ([mace] printed page 70), but the status
  vector has no secondary flag. The only match flags are 25 (multicast filter)
  and 26 (physical address filter) ([mace] 81), so a secondary match could set
  26, 25 or neither. Software never relies on it: IRIX zeroes `0xa8` at attach
  and never writes it again (established from software, `if_me.o` 0xa94 to
  0xa98); Linux defines the field and never writes it (established from software,
  `mace.h` and `meth.c` at the pinned revision); OpenBSD defines
  `MEC_STATION_ALT` and never uses it (established from software). Settling
  route: a later revision of the specification that describes the match.

## Multicast hash test bit

The register page calls the select behind interrupt status bit 30 unknown. The
diagnostic pins it down (established, [ide] 0xa00dab64 to 0xa00dac5c):

- With the MAC out of reset and receive DMA off, it writes `i << 9` to DMA
  control for each `i` from 0 to 63, so the select is DMA control bits 14:9.
- With only mask bit `i` set in `0xb0`, status bit 30 must read 1. With every
  bit but `i` set, it must read 0.
- So bit 30 is the mask bit chosen by the select, and select 0 is the least
  significant mask bit.
- The diagnostic runs this only when the MAC revision is above 0.
- While receive DMA runs, the value of bit 30 is **unknown**. The page says the
  hash output "is latched here" when receive DMA is inactive ([mace] 72). That
  suggests the latch closes while DMA runs, so the bit holds its last value
  (inferred). Nothing here says it reads 0. Linux's header gives the opposite
  enable condition, "If RX DMA is enabled the hash select logic output is
  latched here" (`meth.h` at the pinned revision), which would make the bit
  follow the select while DMA runs. Settling route: a later revision of the
  specification, or an erratum, that states the enable condition.

## Receive DMA memory errors

No Ethernet status flag is defined for one; a model should expect none to be
set (inferred).

- The only memory-error flag is bit 3, named for transmit, though its
  description says "a DMA transaction" ([mace] 72).
- The IRIX driver handles bit 3 as a transmit memory read error and purges the
  transmit ring. Its receive error mask is bits 6 and 7 only (established, [ko]
  0x1544 to 0x1578 and 0x1b44 to 0x1b68). The diagnostic reports bit 3 as a
  memory read error.
- Receive DMA only writes memory. A write block packet has no error indication,
  and only a read response carries one ([mace] 175 to 178; established for the
  packet formats). MACE therefore has no way shown to learn that a receive write
  failed (inferred).
- CRIME records it instead. Its memory controller captures a bad address on a
  write, with the MACE source ID, in the Memory Error Status register and raises
  its memory error interrupt ([crime] 145 and 152 to 153, Table 6-16;
  established for CRIME 1.5).
- Whether a failed receive write stops or disturbs receive DMA is **unknown**.
  No document or driver read here says.
- The MACE source ID that CRIME records for an Ethernet error is **unknown**.
  The field is seven bits ([crime] 153, Table 6-16), and the CRIME text says only
  that it names the MACE subsystem that made the request ([crime] 126). The MACE
  tag codes for the Ethernet blocks ([mace] printed page 173) are a different
  six-bit field, so they are not a basis. The CRIME error notes give the decoder
  reading. Settling route: a CRIME or MACE revision that tabulates the request
  message values, or an erratum.
