# Tigon Ethernet controller: PCI data width

The Alteon Tigon/PCI is the Ethernet controller on SGI's IRIS Gigabit Ethernet board. This page holds
its PCI data-width rules, the bus-width flag in its PCI State register, the byte-swap rules of its
host DMA channels, the board's bus capability, what the IRIX 6.5 `eg` driver does with the card (segmentation offload,
the jumbo receive ring, when it fills in the general information block) and what is unknown. The register offsets and bit
fields are in the generated contract, [devices/tigon/registers.md](registers.md), from `devices/tigon/registers.toml`.

Each fact carries a label as in the rest of this repository. **Established** means a published
manual or specification states it, with the citation. **Inferred** means reasoned from established
facts. **Unknown** means not settled, with the route that would settle it.

## Sources

- **Tigon/PCI Ethernet Controller**, Alteon Networks, revision 1.04, part 020016, August 1997. Cited
  as `Alteon p. N` by printed page. Its PDF page numbers match the printed pages for the cited pages.
- **SGI IRIS Gigabit Ethernet Board User's Guide**, 007-3819-004. Cited as `007-3819-004 p. N` by
  printed page. The page numbers for the board facts below are the ones the source citation gives for
  the group.

Neither source carries a confidentiality marking.

## Data width on the bus

- **Established.** Tigon is a 32- or 64-bit conventional PCI interface. The host and the card use a
  protocol to determine which width the host supports (Alteon p. 17).
- **Established.** 64-bit data operations are limited to PCI memory commands. I/O and configuration
  commands stay narrow (Alteon p. 17). This concerns the data phase only.
- **Established.** Tigon can generate 64-bit addresses as a bus master, using dual address cycles,
  but its own memory aperture must lie below 4 GiB (Alteon p. 17). Address width does not set the
  data-phase width.

## PCI State bit 20

- **Established.** The PCI State register is at offset `0x5c` of the device's register space: the public Linux Alteon driver lays the registers out as 16 words of PCI control registers, then Host Control at `0x40`, Local Control at `0x44`, Miscellaneous Configuration at `0x50` and PCI State after two reserved words (Linux history tree, `drivers/net/acenic.h`, `struct ace_regs`).

For Tigon revision 5 and later:

- **Established.** Bit 20 of the PCI State register is named "32-bit PCI bus". A one means a 32-bit
  bus. A zero means a 64-bit bus (Alteon p. 77, Table 31).
- **Established.** Software that sets the bit forces 32-bit PCI operation, even when the host
  indicated 64-bit operation. The manual warns that setting it on a true 64-bit bus causes PCI
  problems (Alteon p. 77).
- **Established.** All PCI State bits are zero during reset. The Miscellaneous Host Control reset
  function does not change this register (Alteon p. 77).
- **Unknown.** The manual does not say when after reset the host-selected width appears in bit 20.
  A read taken after firmware has run does not show the reset-time value. The settling route is a
  revision-specific manual that defines the point, or a capture that names the reset sequence it
  follows.

## Byte swapping and DMA

- **Established.** All data going to or from the PCI bus, except the configuration registers, can be
  swapped in groups of four or eight bytes. The swap is selectable separately for each of the two DMA
  channels and for host target accesses (Alteon p. 22, section 2.10.2).
- **Established.** Each DMA channel normally swaps its data in groups of four bytes. A per-operation
  No Swap bit in the channel's state register turns that off. The read channel's state is at offset
  0x0b0 (section 9.6.3, printed p. 82) and the write channel's is at 0x0a0 (section 9.6.4, printed p. 84).
  Word swapping is normally left enabled and is turned off in PCI State bit 18 (sections 9.6.3 and 9.6.4).
- **Established.** Bit 18 of PCI State disables word swapping for all DMA transactions. Before Tigon
  revision 5 it affected only the read channel (Alteon p. 77, Table 31).
- **Established.** Before Tigon revision 5, PCI State bit 19 behaved like bit 18 for the write DMA
  channel only. From revision 5 it reads the bus speed: one for 33 to 66 MHz, zero for 33 MHz or less
  (Alteon p. 77, Table 31). Public drivers name bit 19 both ways: Linux acenic.h as a 66 MHz bit, OpenBSD sys/dev/ic/tireg.h as a write-DMA no-swap bit and as a 66 MHz bit. The manual
  defines it as the second, and records the no-swap meaning only for revisions before 5.
- **Established.** PCI State bits 31 to 28 and 27 to 24 are the default write and read commands. The
  manual says they should normally be initialized to seven and six (Alteon p. 77). Bit 17 selects
  Memory Read Multiple in place of Memory Read Line for DMA reads.
- **Established.** The DMA maximum fields (PCI State bits 7 to 5 for writes, 4 to 2 for reads) use the
  same list of boundaries: disable, 4 or 8, 16, 32, 64, 128, 256 and 1k (Alteon p. 77). The manual gives the list but no numeric codes, so reading the field value five as 128 bytes comes from the Linux acenic driver (drivers/net/acenic.h v2.4.37, lines 236 to 249), a software expectation.
- **Established.** Writing PCI State bit 20 from revision 5 forces 32-bit PCI operation, as in the
  bus-width section above. The manual says every PCI State bit is zero at reset and that the Miscellaneous
  Host Control reset leaves the register alone (Alteon p. 77).

## Host mailboxes

- **Established.** The mailbox area is 256 bytes at 0x500 to 0x5ff, holding 32 eight-byte locations
  (Alteon p. 62, Table 19; p. 21; p. 111). The architecture chapter says a write to the upper half of a location
  raises an event to the internal processor, naming the location, with a separate event bit per location (Alteon p. 21).
  The register chapter says the opposite: a host write to the least significant word sets the event bit and the most
  significant word can be written without an event (Alteon p. 111, section 9.12.3). The manual contradicts itself.
  The Linux acenic driver (drivers/net/acenic.h v2.4.37) writes its producer indexes to the word at offset 4 of
  each location, which supports the register chapter if the least significant word is at the higher address.
  That reading is **inferred**; the unit lists 0x504 as the event word of mailbox 0 on that basis.
- **Established.** Mailbox 0 is special. Writing it deasserts the PCI interrupt pin at once (Alteon p. 21, p. 111), so a host can
  clear the interrupt and pass a message in one write. Software need not use it if it does not need that.
- **Established.** The Miscellaneous Host Control register has a read-only interrupt-state bit that reflects
  the PCI IntA pin, and a write-only bit that clears the interrupt. Its gate-array field reads three, four or
  five for the Chip Express, LSI gate array and LSI standard cell releases. The field does not number the
  Tigon revision (Alteon p. 73, Table 28).

## What the manual leaves to other documents

- **Unknown.** The host-side descriptor layout is a software and firmware convention. The manual points to a
  separate Host/NIC software interface definition for it (Alteon p. 21). That document is not held here.
- **Unknown.** The manual does not define the firmware's command and event set, its statistics block, or the
  firmware mode word that holds the descriptor word-swap and jumbo-fragmentation bits. The public driver
  headers name a few of these, but nothing here checks them against the card.
- **Unknown.** Which revision the board's card is. The manual records a second processor first in revision
  5, with revision 6 as the Tigon II, but does not say which revision is on the board.

## SGI IRIS Gigabit Ethernet board

- **Established.** The fiber and copper boards each have a 32/64-bit, 33/66 MHz PCI interface
  (007-3819-004 pp. 1, 2, 4, 27).
- **Established.** The board's specification table lists PCI data and address as 32 and 64 bits
  (007-3819-004 pp. 1, 2, 4, 27). These are capabilities of the board. They do not give the width
  used in a given slot.
- **Established.** The same table gives a 132 MB/s PCI data burst rate, with a 66 MHz maximum clock
  and 64-bit capability (007-3819-004 pp. 1, 2, 4, 27). The rate is a board specification. It is not
  a measure of the bus width.
- **Established.** The guide lists Origin 300 among the systems the board supports
  (007-3819-004 pp. 1, 2, 4, 27).

## Origin 300 slot

Whether an installed Origin 300 expansion slot supplies the host indication for 64-bit data phases is
**unknown**. The bus-level evidence for the expansion module, and the open question of which slots
wire REQ64# and ACK64#, are on
[origin300-pci-expansion-module.md](../../platforms/bricks/origin300-pci-expansion-module.md#pci-data-width).

## What the IRIX 6.5 `eg` driver asks of the card

Read from the IRIX 6.5.7 `eg` driver source and its Tigon interface header, restated in our words. **Established** for what the
driver does; whether the firmware accepts it is a different question that no document here settles.

- **No TCP segmentation offload.** The driver never asks the card to cut a large send into segments. A transmit is one frame
  per mbuf chain: one send descriptor per mbuf, `MORE` on all but the last and `END` on the last, plus the TCP/UDP checksum
  flag when the stack marked the packet as checksummed. The send descriptor has no MSS or segment-size field (host address,
  length and flags, plus a VLAN tag word), the driver issues no firmware command for it, and its only interface flag is the
  checksum one. The card's mode word is written once with `WARN`, `FATAL` and `WORD_SWAP_BD` and nothing else. So an `eg`
  guest never sends more than interface MTU plus the Ethernet header in one frame, and a model needs no large-send path for
  this driver.
- **The jumbo ring uses standard receive descriptors, not extended ones.** The flag that selects the 64-byte extended form
  (`0x100` in the ring control block's flags) is never set on any ring: the jumbo control block gets only the TCP/UDP checksum
  flag (`0x0001`) and a maximum length of 9018, the standard ring the same flag and 1518. Each jumbo descriptor is the plain
  32-byte form with one buffer: host address, length `mdsize + 14` and an index equal to its slot, flags zero. The buffer is a
  16 KiB mbuf; the card must put the whole frame in it.
- **The return ring uses the standard entry with the total length.** Return entries are the same 32-byte shape. The driver reads
  the entry's length (the whole frame including the 14-byte Ethernet header), its flags and its index, and finds the matching
  receive slot by comparing the entry's host address with the jumbo ring's slot at that index, falling back to the standard ring
  if it differs. So a return entry must carry the posted slot index and the posted host address; the driver does not use the
  jumbo-ring flag in the entry. A frame that arrives split over several entries (no `END` flag) is discarded as a "giant"
  and the rest of its parts with it.
- **The MTU tunable decides whether a jumbo frame is accepted.** The driver's `eg_mtu` tunable defaults to 1500 for every unit;
  its own header comment says to use 9000 for jumbo frames. It writes MTU plus 18 to the card's interface-MTU word and, on
  receive, treats any frame longer than MTU plus 18 as an error and hands it up as an error packet only, which the stack never
  answers. A guest left at the default MTU therefore stays silent to 9000-byte frames even though the jumbo ring is posted and
  the frames arrive in it.
- **Both receive rings' control blocks are written before the firmware is released.** In the interface bring-up routine the
  driver zeroes the general information block, then calls the initialisation routine, which stores the block's address in the
  card's general-information pointer register and fills in every ring's host address (event, standard, jumbo, return, send, and the
  mini ring disabled), then back in the bring-up routine it stores the checksum flags and maximum lengths of the standard,
  jumbo and return rings and the send ring's flags. Only after all of that does it load and start the firmware and wait for the
  firmware-operational event. Buffers are posted afterwards (`eg_fill`): the standard ring first, then the jumbo ring, each followed
  by the producer-index command (set standard producer, set jumbo producer). The block is written once per bring-up and is not
  rewritten while the interface runs. Ring-fill and the producer commands change only the host ring contents and the producer
  index, never the control blocks. The driver does not ring or post the jumbo ring before the firmware has started. So a model
  that captures the block once, at firmware release, sees the jumbo ring address, max length and flags already filled in. A
  zero jumbo address there means the guest did not run this path; the producer push is a command, not a block update.

## Unknown

| Open item | Evidence that would settle it |
|---|---|
| When after reset bit 20 shows the host-selected width | A manual revision that defines the point, or a capture with a stated reset sequence |
| Which Origin 300 slots supply the 64-bit host indication | A board wiring document, or a physical transaction capture |

These items are also listed in [open-questions.md](../../questions/README.md).
