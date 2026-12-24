# O2 MACE Ethernet: what drivers and diagnostics settle

This page answers questions the [register page](mace-ethernet.md) leaves open:
transmit abort, the receive threshold, the registers from `0xa0` to `0xf8`,
the multicast hash test bit and receive memory errors. An O2 model implementer
needs each of them.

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
  apart. A real O2 transmitting into forced collisions with bit 23 clear, then
  reading DMA control, would settle it.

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
- Whether a failed receive write stops or disturbs receive DMA is **unknown**. An
  O2 given a cluster address outside installed memory, then read for Ethernet
  status, DMA control and CRIME's error status, would settle it.
