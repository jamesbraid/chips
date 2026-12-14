# Tigon Ethernet controller: PCI width and the IRIX eg driver contract

The Tigon and Tigon II are Alteon Networks Gigabit Ethernet controllers, sold as the AceNIC and fitted to
SGI's IRIS Gigabit Ethernet board. IRIX drives the card with its `eg` driver (PCI vendor 0x10a9, device 9).
This page holds the PCI data-width rules, the bus-width flag in the PCI State register, the byte-swap rules
of the host DMA channels and the board's bus capability, then how the eg driver brings the card up and
runs it: event ring, interrupt handling, station address, liveness, coalescing, byte order, segmentation
offload, the jumbo receive ring and when it fills in the general information block. The register offsets and bit fields are in the generated contract,
[devices/tigon/registers.md](registers.md), from `devices/tigon/registers.toml`.

Each fact carries a label as in the rest of this repository. **Established** means a published
manual or specification states it, with the citation. **Software expectation** means a driver, source or
object states it. **Inferred** means reasoned from established
facts. **Unknown** means not settled, with the route that would settle it.

## Sources

- **Tigon/PCI Ethernet Controller**, Alteon Networks, revision 1.04, part 020016, August 1997. Cited
  as `Alteon p. N` by printed page. Its PDF page numbers match the printed pages for the cited pages.
- **SGI IRIS Gigabit Ethernet Board User's Guide**, 007-3819-004. Cited as `007-3819-004 p. N` by
  printed page. The page numbers for the board facts below are the ones the source citation gives for
  the group.

Neither source carries a confidentiality marking.

The driver sections below also rest on three other sources:

- **IRIX 6.5.7 source** for the kernel eg driver and the Tigon interface headers it includes. Cited as
  "IRIX source" with a function name.
- **IRIX 6.5.30 shipped driver object** for the IP27 build, disassembled. Cited as "driver object" with
  a function name. Where I read the whole routine the fact is a software expectation; where I read only part, the
  fact is inferred. The object differs from the 6.5.7 source in places, and each difference is stated.
- **Linux `acenic.c` and `acenic.h`** (v2.4.37, Linux history tree), a public driver for the same chip,
  used as a cross-check.

## Data width on the bus

- **Established.** Tigon is a 32- or 64-bit conventional PCI interface. The host and the card use a
  protocol to determine which width the host supports (Alteon p. 17).
- **Established.** 64-bit data operations are limited to PCI memory commands. I/O and configuration
  commands stay narrow (Alteon p. 17). This concerns the data phase only.
- **Established.** Tigon can generate 64-bit addresses as a bus master, using dual address cycles,
  but its own memory aperture must lie below 4 GiB (Alteon p. 17). Address width does not set the
  data-phase width.

## PCI State bit 20

- **Software expectation.** The PCI State register is at offset `0x5c` of the device's register space: the public Linux Alteon driver lays the registers out as 16 words of PCI control registers, then Host Control at `0x40`, Local Control at `0x44`, Miscellaneous Configuration at `0x50` and PCI State after two reserved words (Linux history tree, `drivers/net/acenic.h`, `struct ace_regs`).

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
- **Software expectation** (IRIX source, mailbox macros; driver object, `eg_docmd`, `eg_transmit`, `eg_fill_std`, `eg_fill_jmb`).
  The eg driver uses the word at offset 4 of each location it touches, matching the Linux driver: mailbox 0
  (0x504) interrupt mask and acknowledge, mailbox 1 (0x50c) command producer, mailbox 2 (0x514) send producer,
  mailbox 3 (0x51c) standard receive producer, mailbox 4 (0x524) jumbo receive producer. This is a software
  expectation; it does not settle which word the hardware latches, which stays as stated above.
- **Established.** Mailbox 0 is special. Writing it deasserts the PCI interrupt pin at once (Alteon p. 21, p. 111), so a host can
  clear the interrupt and pass a message in one write. Software need not use it if it does not need that.
- **Established.** The Miscellaneous Host Control register has a read-only interrupt-state bit that reflects
  the PCI IntA pin, and a write-only bit that clears the interrupt. Its gate-array field reads three, four or
  five for the Chip Express, LSI gate array and LSI standard cell releases. The field does not number the
  Tigon revision (Alteon p. 73, Table 28).

## What the manual leaves to other documents

- **Unknown.** The host-side descriptor layout is a software and firmware convention. The manual points to a
  separate Host/NIC software interface definition for it (Alteon p. 21). That document is not held here.
  The next section records what the IRIX driver and its headers show of that convention, at the level
  of a software expectation, not a hardware specification.
- **Unknown.** The manual does not define the firmware's command and event set, its statistics block, or the
  firmware mode word that holds the descriptor word-swap and jumbo-fragmentation bits. The IRIX headers
  name them (see the next section), but nothing here checks them against the card.
- **Unknown.** Which revision the board's card is. The manual records a second processor first in revision
  5, with revision 6 as the Tigon II, but does not say which revision is on the board.

## The IRIX eg driver contract

Everything here is a **software expectation**: it is what the IRIX driver does to the card and what it
waits for. It shows what firmware must do to satisfy IRIX, not what the silicon does on its own. The
shared memory area is the card's register space (Alteon p. 62): registers below 0x500, 32 eight-byte
mailboxes at 0x500, and a general communication block at 0x600 that the firmware owns. The registers it
uses beyond the manual's tables are in [registers.md](registers.md).

### General information block

- **Software expectation** (IRIX source, `eg_initialize`; driver object, `eg_initialize`). The driver allocates a
  host-memory general information block and writes its 64-bit bus address to the gencom word at 0x608. The
  block holds a 1024-byte statistics area, then seven 16-byte ring control blocks, then four 8-byte
  host pointers. Offsets from the start: event ring control block 0x400, command 0x410, send 0x420,
  standard receive 0x430, jumbo receive 0x440, mini receive 0x450, receive return 0x460; event producer
  pointer 0x470, receive return producer pointer 0x478, send consumer pointer 0x480, second statistics
  pointer 0x488. The firmware learns every host address from this block, parsed, not derived. The driver
  object's stores match these offsets.
- **Software expectation** (IRIX source, `eg_allocti`). Each of the three host pointers aims at its own zeroed
  buffer, 128-byte aligned. The firmware writes a 32-bit big-endian producer index into the first four
  bytes. The driver reads it as the high word of a 64-bit load, so only those four bytes matter.

### Event ring

- **Software expectation** (IRIX source, event handling and `eg_waitforevent`; driver object, `eg_waitforevent`,
  `eg_intr`). The event ring is 256 entries of 8 bytes in host memory. The ring size is a convention: it is
  not in the ring control block. The first word of an entry holds the event number in bits 31 to 24, a
  code in bits 23 to 12 and an index in bits 11 to 0; the second is reserved. Event numbers: 1 firmware
  operational, 4 statistics updated, 6 link state changed (code 1 up, 2 down, 3 fast up), 7 error,
  8 multicast list updated, 9 reset jumbo ring. The firmware advances the producer word in host memory;
  the driver tells the firmware how far it has read through the gencom event consumer word at 0x628.
- **Software expectation.** The driver learns the producer index only by reading that host-memory word. It
  never asks the card for it.
- **Software expectation** (IRIX source, `eg_intr`). On a link-state event the driver changes only its own state:
  link down sets a flag that makes transmit drop frames, link up clears it and reads the full-duplex
  flag from the gencom link state word at 0x668. Reaching RUNNING does not depend on the link.

### Interrupt handling and the mailbox 0 write

- **Software expectation** (driver object, `eg_intr`, whole routine). The 6.5.30 handler first takes its lock and then
  checks that the interface is up and running and that the firmware-loading flag is clear. If either check
  fails it writes zero to the mailbox 0 word at 0x504, releases the lock and returns **without reading
  the event ring, the producer pointers or any register**. So a mailbox 0 write of zero is the interrupt
  acknowledge and unmask: a write to mailbox 0 deasserts INTA (Alteon p. 21), and the handler writes it
  on every exit. The 6.5.7 source differs: on the same early exit it returns without writing the mailbox.
- **Software expectation** (driver object, `eg_intr`). When the checks pass, the handler writes one to the mailbox
  0 word on entry (mask), processes all return-ring completions, reclaims transmitted buffers and
  consumes events until the producer word matches its own consumer, writes the event consumer word only
  if there was at least one new event, then writes zero to the mailbox 0 word after it drops the lock
  (unmask). Unknown event numbers, including firmware operational, fall into a warning in 6.5.30 and an
  assertion in 6.5.7.
- **Software expectation** (IRIX source, `ether_attach` and the generic start and stop code). The generic Ethernet layer
  sets the alive flag only after the driver's init routine returns success, so the handler **always takes
  the early exit during bring-up**. The only consumer of the firmware-operational event is the polling
  loop below. A model that raises the interrupt and sees a stream of zero writes to mailbox 0 with no
  event consumption is seeing the driver working as designed.
- **Software expectation.** The driver never masks interrupts in the chip: Miscellaneous Host Control bit 6 is
  never set and the gencom mask word at 0x664 is written zero once. The only masking is the mailbox 0
  write above.
- **Software expectation** (driver object, `eg_waitforevent`). The poll does not rewrite any mailbox.

### Firmware-up

- **Software expectation** (driver object, `eg_resetcard`, `eg_startcard`, `eg_startFW`, `eg_waitforevent`, `eg_init`;
  IRIX source, same names). Order: write 8 to Miscellaneous Host Control (hard reset); wait 1,000,000
  microseconds; read CPU A State at 0x140 and fail the attach if the ROM Fail bit (bit 4) is still set;
  program the byte-order and bus registers, the gencom block and the general information block (all
  before the processor runs); halt the processor, download firmware text, read-only data and data
  through the window at Window Base 0x68, park Window Base at 0x3800; set the driver's loading flag; write the start address to
  the program counter at 0x144; clear halt and single step in CPU A State.
- **Software expectation.** The driver then spins on the host-memory event producer word. It sleeps 120 microseconds
  per pass and gives up after 20,000 passes in 6.5.30 (2.4 seconds); the 6.5.7 source sleeps 100
  microseconds per pass. It reads no register while it waits. When the producer word moves it reads the
  ring entry, increments its own consumer, then writes the event consumer word at 0x628 with the **old**
  consumer index, which is 0 for the first event. It fails unless the event number is firmware operational.
  On a timeout or the wrong event it logs an alert, calls the reset routine and returns an error (the open
  fails). On success `eg_init` clears the loading flag.
- **Software expectation.** The only event the driver waits for by polling is firmware operational. It does not
  poll for link up: the link-state event arrives through the interrupt handler after the interface is
  alive.

### Liveness signal

- **Established** (driver object, as above; Alteon section 3.12, Table 8, p. 32 and Table 41, pp. 98 to 99). Two signals,
  neither of them a status block, heartbeat or mailbox the firmware writes on its own. Before the
  firmware runs, the boot ROM clears CPU State bit 4 once it has loaded firmware from the serial EEPROM or flash;
  the driver reads it one second after reset. After start, the firmware posts the firmware-operational event
  and moves the host-memory producer word. Nothing else is needed to bring the card up.
- **Software expectation.** The event does not depend on receive or send coalescing. The driver writes the
  coalescing parameters and the general information block before it starts the processor.
- **Software expectation.** The driver does not use a status tag. That is a later Broadcom feature. Interrupt gating
  is the mailbox 0 mask, the producer and consumer words and the alive and loading flags.

### Interrupt line

- **Software expectation** (IRIX source, `if_egattach`). The driver allocates its interrupt on PCI line A
  (`PCIIO_INTR_LINE_A`) through the generic PCI interrupt interface and passes no other arguments. The chip's
  own pin is IntA (Alteon p. 73, Table 28). Which Bridge interrupt pin and CPU line the slot's INTA reaches is
  decided by the PCI bus bridge and the slot wiring, not by this driver. See
  [the Bridge page](../bridge/README.md).

### Station address

- **Software expectation** (driver object, `eg_getmacaddr`, whole routine; IRIX source, `eg_getmacaddr` and the
  serial EEPROM routines). The address is read from the card's own serial EEPROM; nothing system-side
  supplies it. The driver halts the processor, then bit-bangs an I2C-style read through Miscellaneous
  Local Control at 0x44: bit 20 clocks, bit 21 enables the data output, bit 22 is the data out and bit 23
  the data in. It sends the select byte 0xa0 (write), a 16-bit address (high byte first), then 0xa1
  (read), and reads 8 bytes. If the EEPROM does not acknowledge, the open fails. Window Base is put
  back to 0x3800 afterwards.
- **Software expectation.** The 8 bytes are the serial number field of the manufacturing region, at EEPROM offset
  0x8c. The station address is bytes 2 to 7. Neither the source nor the object checks them for zero.
- **Software expectation** (driver object only). 6.5.30 adds a per-unit override from the driver's tunable
  parameters: result = (override and mask) or (EEPROM and not mask). The 6.5.7 source has no override.
- **Software expectation.** The driver writes the result to gencom 0x600 and 0x604 (the words 0x0000 m0 m1 and
  m2 m3 m4 m5) during init, before starting the firmware. It also hands it to the generic Ethernet layer when
  the unit is attached.
- **Inferred.** No code I read in the driver or in the Ethernet attach and init routines rejects an
  all-zero address, so the driver would reach RUNNING with one. This was not run.
- **Unknown.** The EEPROM contents of the SGI board (serial-number field, any non-zero vendor
  prefix). A capture of the EEPROM would settle it. This is a statement about what the driver reads, not
  about what any model holds.

### Receive coalescing and tuning

- **Software expectation** (driver object, `eg_initialize` and the tune routine; IRIX source). The driver writes
  the tune block at gencom 0x630 to 0x648 before it starts the processor: receive coalescing ticks,
  send coalescing ticks, statistics ticks, send and receive maximum coalesced descriptors, a tracing
  mask and a link negotiation word. The firmware tick is one microsecond.
- **Software expectation** (6.5.30 shipped tunables, standard-frame default). Receive coalescing 900 ticks and
  130 descriptors (jumbo-frame variant 350 and 60); send coalescing 4608 ticks and 64 descriptors;
  statistics every 5,000,000 ticks (5 seconds); tracing 0x33. The values are per-unit arrays and can
  be changed by the administrator. The 6.5.7 source defaults are 72 ticks and 6 descriptors for receive,
  with a stale comment that assumes a coarser tick. In 6.5.30 the driver also ignores the coalescing
  values on a 10 or 100 Mb locked link (its own comments).
- **Software expectation.** Whether the firmware honours the thresholds is not visible to the driver. A model that
  never reads them still satisfies the driver as long as it posts receive completions on the return ring
  and advances the producer word.

### Byte order and swap

- **Software expectation** (driver object, `eg_initialize`, whole routine). The driver programs Miscellaneous
  Host Control to 0x22000022 (word swap and clear interrupt, replicated into the top byte) and does
  **not** set the byte swap bit (bit 4). It sets Miscellaneous Local Control to 0x200 (512 KB banks) and
  Miscellaneous Configuration (0x50) to 0x00100000. PCI State is written 0x760600b4: write command 7,
  read command 6, no word swap on DMA (bit 18), Memory Read Multiple (bit 17), 128-byte read and write
  maximum. The firmware mode word at 0x618 is 0x4000020c in 6.5.30: report fatal errors, report warnings,
  descriptor word swap and do not fragment jumbo frames. The byte swap data bit (0x10) and byte swap
  descriptor bit (2) are clear. The 6.5.7 source does not set the jumbo bit. DMA read and write
  configuration are both 0x100 (a 16-word threshold) and the transmit buffer ratio is 16 (a quarter).
- **Established** (Alteon p. 77, Table 31). PCI State bit 18 disables the card's default four-byte group
  swap on DMA. The IRIX driver sets it, so **the card does not swap frame payload on DMA**. A model that
  swaps payload bytes on the device side is adding behaviour, not reproducing the driver's configuration.
- **Software expectation** (Linux `acenic.c`, `ace_init`; `acenic.h`). The firmware mode word has real
  byte-swap bits for frame data (0x10) and for descriptors (2). The Linux driver sets both on a big-endian host and
  the IRIX driver sets neither, so the same firmware swaps payload for Linux and leaves it alone for IRIX.
  Any payload swap that IRIX sees must come from the PCI bridge side, not the card.
- **Unknown.** What the descriptor word swap bit (4) swaps exactly. The Linux header marks it "not actually
  used", yet IRIX and Linux both set it. The Host/NIC software interface definition is not held.

### Bridge DMA flags and the DEV_SWAP window

- **Software expectation** (IRIX source, `eg_initialize`, buffer mapping routines and the PCI bridge driver's DMA
  translation; driver object). The driver creates its payload DMA maps with the data, 64-bit and fixed flags, and in 6.5.30
  also the virtual channel 1 flag. For descriptors and rings it asks for a 64-bit translation with the
  command flag, plus virtual channel 1 in 6.5.30. It never asks for byte-stream or word-value
  access, and never calls the endian-set function on the connection.
- **Established.** Programmed I/O maps for the registers and memory window use no swap flag either.
- **Software expectation** (IRIX source, the bridge driver's device-attribute code). Swap bits the driver does not
  specify are inherited from the slot's existing Device register value, and the direct 64-bit attribute
  carries the swap bit only if byte-stream was requested. So the driver does not distinguish payload from
  descriptor or ring buffers: all go through the same window, and the swap state is whatever the Device
  register holds. The swap controls are listed in
  [the bridge driver windows note](../../software/kernel/bridge-pci-driver-windows.md) and
  [the Bridge page](../bridge/README.md).
- **Unknown.** The swap bits in the Device register at the time the eg driver maps. The driver does not set
  them, so the value comes from hardware reset or the boot firmware. A capture of the register after
  the PROM has run, or the PROM's own setting, would settle it.

### Transmit buffers

- **Software expectation** (IRIX source, `eg_transmit`; driver object). The driver builds the full Ethernet
  frame in host memory: it prepends the 14-byte header (destination, source, type) to the first buffer
  or into a new one, and posts one send descriptor per buffer in the chain. Each descriptor is 16 bytes in a
  512-entry host-memory ring: the buffer's bus address, then a word with length in the high half and flags
  (end 4, more 8, checksum 1). It copies a buffer that crosses a page. It does not pad short frames
  (that code is disabled) and adds no CRC. The doorbell is a write of the new producer index to the mailbox 2
  word at 0x514.
- **Established.** The send ring lives in host memory (`HOST_RING` flag 0x40 in its control block).

### Receive buffers and jumbo frames

- **Software expectation** (driver object, `eg_fill_buffs` and the std and jumbo fill routines). Standard buffers are 2048
  bytes and jumbo buffers 16384 bytes, from `m_vget`. The data start is 128-byte aligned and the descriptor
  host address is that start plus 34. Descriptor length is the buffer size less the pad and 34. Each 32-byte
  receive descriptor holds the host address (8 bytes), an index at +8, length at +10, type at +12 and flags
  at +14, with flags zero. The standard ring has 512 entries and the return ring 2048. The driver fills the
  jumbo ring (255 buffers, refill threshold 10) at init, whatever the MTU, then writes the mailbox 4
  word at 0x524. In 6.5.30 the standard and jumbo producer indexes go straight to mailbox 3 (0x51c) and
  4; the 6.5.7 source sends set-producer-index commands instead.
- **Software expectation.** The jumbo ring control block flags are 1 (checksum) and nothing else. The
  extended-descriptor flag (0x0100) is **never set**. The firmware therefore sees an ordinary
  32-byte receive descriptor with one buffer per descriptor, not the extended format (three
  host addresses and three lengths) the Tigon interface header defines. There is no fragment fill order.
  The IRIX driver does not use extended descriptors.
- **Software expectation.** Ring control block maximum length: 1518 for the standard ring; for the jumbo ring MTU plus 18 in 6.5.30 (1518 at
  the default MTU, 9018 at MTU 9000) and the fixed 9018 in the 6.5.7 source. The driver never issues the reset
  jumbo ring command.
- **Software expectation** (driver object, `eg_recv`, mask check). Completions of both rings come back on the single
  return ring. The driver tells jumbo from standard by comparing the return descriptor's host address
  with the jumbo ring's entry for the same index (mask 0xff against the standard 0x1ff), not by a flag.
- **Unknown.** The firmware's rule for routing an incoming frame to the standard or jumbo ring (frame
  length against the maximum length field is the natural guess). That would be settled by the firmware
  documentation or a capture.

## SGI IRIS Gigabit Ethernet board

- **Established.** The fiber and copper boards each have a 32/64-bit, 33/66 MHz PCI interface (007-3819-004, printed pp. 1,
  2, 4 and 27; PDF pp. 19, 20, 22 and 45).
- **Established.** The board's specification table lists PCI data and address as 32 and 64 bits and a 132 MB/s PCI data
  burst rate (007-3819-004, same pages). These are capabilities of the board. They do not give the width used in a given
  slot. **Inferred** (arithmetic): 132 MB/s is the 32-bit, 33 MHz figure (33 MHz x 4 bytes), so it is a board
  specification and not a measure of the physical bus width in a slot; a 66 MHz, 64-bit board has a higher peak.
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

Read from the IRIX 6.5.7 `eg` driver source and its Tigon interface header, restated in our words. **Software expectation** for what the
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

## Reset values

Established (Alteon p. 31, p. 77). A hardware reset, from the PCI reset signal, the Miscellaneous Host Control hard-reset bit or the watchdog, does not alter the register file or the internal scratch pad, though later ROM code changes some of their locations. A reset halts the second processor, and only the processor with ROM code runs. Every PCI State bit is zero at reset and the Miscellaneous Host Control reset leaves that register alone. The watchdog is disabled after a reset. The register-by-register values are the tables in the manual; the registers the IRIX driver programs and their addresses are in [registers.md](registers.md).

## Error behaviour

- The firmware reports problems through the event ring: event 7 is an error and the driver's mode word asks for fatal-error and warning reports ([Byte order and swap](#byte-order-and-swap) gives the mode word). Software expectation.
- A ROM that cannot load its firmware from EEPROM or flash leaves CPU A State bit 4 (ROM Fail) set, which the driver reads one second after reset ([Firmware-up](#firmware-up)).
- Watchdog: a processor that does not write its Watchdog Clear register within about one to one and a half seconds, with the timer at the suggested one microsecond tick, resets both processors and nothing else (Alteon p. 31). Established.
- Unknown: the layout of the firmware's error event payload. The Host/NIC software interface definition is not held; it would settle this.

## Algorithms

- **Checksum assist** (Alteon pp. 58 to 59 and 86 to 87, Figure 17). The chip computes a TCP/IP style 16-bit checksum over all data that passes through the DMA FIFOs, separately for the read and write channels, into a Checksum Total register. If the Invert Checksum bit of the DMA Read State register is set, the total reads inverted, which is the form a packet header wants. The register clears by a zero write or by a bit in the channel's control register at the start of a DMA, and another bit chooses per DMA whether it accumulates. With the Save Checksum bit set in the channel state, the 16-bit result is written to local memory when the DMA completes: revision 4 into the descriptor's Checksum Result field, revision 5 and later at the address in the descriptor's Checksum Address field. Established (manual).
- **Multicast filter** (Alteon p. 107). The destination address goes through the Ethernet CRC-32. The most significant CRC bits, without inversion and in reverse order, index a hash table made of the Multicast Filter registers; if the CRC is computed shifting right, the low bits are used directly. Before revision 5 only register 1 exists (32 entries, 5 CRC bits); from revision 5 all four registers form a 128-entry table (7 bits), with the top bit of register 1 the most significant entry. The registers are ignored in promiscuous mode. Established (manual). IRIX's own use of the filter was not decoded.

## Revision differences

From the manual (established): revision 4 stores the DMA checksum in the descriptor's Checksum Result field and revision 5 and later at an address; only Multicast Filter 1 exists before revision 5; PCI State bits 18 and 19 changed meaning at revision 5 (see [Byte swapping and DMA](#byte-swapping-and-dma)); PCI State bit 20 first forces 32-bit operation in revision 5; the Assist Mini descriptors clear the high host address from revision 5; revision 5 added a second processor and revision 6 is the Tigon II ([What the manual leaves to other documents](#what-the-manual-leaves-to-other-documents)). Which revision the SGI board fits is unknown; would be settled by reading the chip marking or the chip revision from a configuration dump.

## Errata and driver workarounds

Alteon, *Tigon II (Revision 6) Errata*, Appendix A, pp. 125 to 128 (established for the chip it covers):

- DMA 4: with synchronous local SRAM and the Save Checksum bit set on either DMA channel, the checksum is also written to the local address field of the current read DMA descriptor, which can corrupt a pending read DMA or the next host address (it then repeats the 16-bit checksum across 64 bits). Work-arounds: use asynchronous SRAM, never set Save Checksum on both channels, or manage one channel in firmware.
- MAC 6: if the receive buffer fills during the cycle after the MAC supplies the last bytes of a packet, the packet's ending status is never written, so a truncated frame (0 to 15 bytes short) is reported good with the length and status of the next packet. Work-arounds: use 802.3x flow control, keep a 64-byte keep length, or discard a descriptor whose buffer spacing is at least its length plus 80 bytes.
- CPU 3: with synchronous SRAM and the data cache enabled, a particular four-instruction sequence can make a load return the value of a recent store. Work-arounds: use asynchronous SRAM or disable the data cache.

Which of these the IRIX firmware avoids, and whether the SGI board fits synchronous SRAM, are unknown; a read of the board's SRAM part number or the firmware image's DMA setup would settle it. The Linux `acenic` driver's workarounds were not surveyed for this page.

## Board wiring

The SGI IRIS Gigabit Ethernet board is a 32/64-bit, 33/66 MHz PCI card ([SGI IRIS Gigabit Ethernet board](#sgi-iris-gigabit-ethernet-board)). The chip's interrupt pin is INTA, which the IRIX driver connects on PCI line A ([Interrupt line](#interrupt-line)). The Origin 300 slot's 64-bit indication is open ([Origin 300 slot](#origin-300-slot)). The board's EEPROM contents and any GPIO use are unknown; a capture of the serial EEPROM would settle them.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Firmware-up](#firmware-up) |
| interrupts | [Interrupt handling and the mailbox 0 write](#interrupt-handling-and-the-mailbox-0-write) and [Host mailboxes](#host-mailboxes) |
| DMA and descriptor formats | [The IRIX eg driver contract](#the-irix-eg-driver-contract) (general information block, event ring, transmit and receive buffers) |
| byte order | [Byte swapping and DMA](#byte-swapping-and-dma) and [Byte order and swap](#byte-order-and-swap) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Firmware-up](#firmware-up) and [Liveness signal](#liveness-signal) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [What the IRIX 6.5 `eg` driver asks of the card](#what-the-irix-65-eg-driver-asks-of-the-card) |
| pixel formats and arithmetic | Not applicable: a network controller moves frames and carries no pixel data |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Unknown

| Open item | Evidence that would settle it |
|---|---|
| When after reset bit 20 shows the host-selected width | A manual revision that defines the point, or a capture with a stated reset sequence |
| Which Origin 300 slots supply the 64-bit host indication | A board wiring document, or a physical transaction capture |
| What the descriptor word swap bit swaps exactly | The Host/NIC software interface definition, or a firmware trace |
| Swap bits in the slot's Device register when the eg driver maps | A PROM listing of the Device setup, or a register read after the PROM has run |
| How the firmware routes a received frame to the standard or jumbo ring | Firmware documentation or a capture of a mixed-size receive |
| The EEPROM contents of the SGI board | A capture of its serial EEPROM |

These items are also listed in [open-questions.md](../../questions/README.md).
