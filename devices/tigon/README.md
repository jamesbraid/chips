# Tigon Ethernet controller: PCI width and the IRIX eg driver contract

The Tigon and Tigon II are Alteon Networks Gigabit Ethernet controllers, sold as the AceNIC and fitted to
SGI's IRIS Gigabit Ethernet board. IRIX drives the card with its `eg` driver (PCI vendor 0x10a9, device 9).
This page holds the PCI data-width rules, the bus-width flag in the PCI State register, the byte-swap rules
of the host DMA channels and the board's bus capability, then how the eg driver brings the card up and
runs it: event ring, interrupt handling, station address, liveness, coalescing, byte order, segmentation
offload, the jumbo receive ring and when it fills in the general information block. The register offsets and bit fields are in the generated contract,
[devices/tigon/registers.md](registers.md), from `devices/tigon/registers.toml`.

Each fact carries a label as in the rest of this repository. **Established** means a published
manual or specification states it, with the citation. What a driver, source or object states is also **established**. **Inferred** means reasoned from established
facts. **Unknown** means not settled, with the route that would settle it.

## Sources

- **Tigon/PCI Ethernet Controller**, Alteon Networks, revision 1.04, part 020016, August 1997. Cited
  as `Alteon p. N` by printed page. Its PDF page numbers match the printed pages for the cited pages.
  Retained in the project Library at `library/cache/network/alteon-tigon-tigonbk.pdf` (citation only).
- **SGI IRIS Gigabit Ethernet Board User's Guide**, 007-3819-004. Cited as `007-3819-004 p. N` by
  printed page. The page numbers for the board facts below are the ones the source citation gives for
  the group.
- **IRIS Gigabit Ethernet Owner's Guide**, 007-3819-002 (held in the Library, technical publications set). Cited once below for the card being a 64-bit-capable PCI master; the page number was not recorded and the guide was not re-read, so treat that sentence as carried over.

The first two carry no confidentiality marking; the markings of 007-3819-002 were not checked.

The driver sections below also rest on three other sources:

- **IRIX 6.5.7 source** for the kernel eg driver and the Tigon interface headers it includes. Cited as
  "IRIX source" with a function name.
- **IRIX 6.5.30 shipped driver object** for the IP27 build, disassembled. Cited as "driver object" with
  a function name. Where I read the whole routine the fact is established; where I read only part, the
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
  same list of boundaries: disable, 4 or 8, 16, 32, 64, 128, 256 and 1k (Alteon p. 77).
- **Established.** Bit 16 enables a PCI retry of target accesses to the FIFO when the FIFO cannot complete them ("not used for normal operation"), bits 15 to 8
  are the minimum number of PCI words a DMA channel keeps the bus before the other channel may have it, and bit 1 selects a non-standard PCI command that gives
  the transfer length (Alteon p. 77; the PCI interface chapter was not read for bit 1). IRIX's value `0x760600b4` leaves all three clear.
- **Established.** The manual gives the list without numeric codes. Reading the field value five as 128 bytes comes from the Linux acenic driver (drivers/net/acenic.h v2.4.37, lines 236 to 249), which also matches the `0xa0` write and `0x14` read maximum bits in IRIX's PCI State value; the mapping from field value to byte count is not in a card document.
- **Established.** Writing PCI State bit 20 from revision 5 forces 32-bit PCI operation, as in the
  bus-width section above. The manual says every PCI State bit is zero at reset and that the Miscellaneous
  Host Control reset leaves the register alone (Alteon p. 77).
- **Established** (Alteon section 9.6, pp. 81 to 87). The host DMA registers sit at `0x080` to `0x0bb`: write and read host address (64-bit pairs; only the low
  32 bits count, so one transfer cannot cross a 4 GiB boundary), a 16-bit length (at most 65535 bytes; a zero length with the low three host address bits zero
  completes at once), a 23-bit local address (the first 8 MB of card memory) and a 16-bit checksum total for each channel. The firmware drives them; the IRIX driver never touches them.
  The manual's ordering rules disagree: the state register "must be written prior to" the length register (pp. 82 and 84), but the length "should be initialized after
  both of the host and local addresses are written, but before the DMA is activated" (p. 85), and activation is the state register's Active bit. **Unknown:** the order
  of the Active write against the length write on silicon; settled by a firmware reference or a bus capture of the firmware's DMA setup.

## Host mailboxes

- **Established.** The mailbox area is 256 bytes at 0x500 to 0x5ff, holding 32 eight-byte locations
  (Alteon p. 62, Table 19; p. 21; p. 111). The architecture chapter says a write to the upper half of a location
  raises an event to the internal processor, naming the location, with a separate event bit per location (Alteon p. 21).
  The Mailbox Event register text agrees: only writes to the second half of a location set an event (p. 79, section 9.5.9).
  The register chapter words it by significance: a host write to the least significant word sets the event bit and the most
  significant word can be written without an event (p. 111, section 9.12.3). The three statements agree if a mailbox is a big-endian 64-bit field (the manual calls the adapter
  "naturally big endian", pp. 82 and 85), which puts the least significant word at the higher address; the manual never states that placement for mailboxes. The Linux acenic driver
  (drivers/net/acenic.h v2.4.37) writes its producer indexes to the word at offset 4 of each location, which matches that reading. It is **inferred**, and the unit lists 0x504 as the event
  word of mailbox 0 on that basis. Not stated: whether the target word-swap bit of Miscellaneous Host Control (bit 5) moves the word that latches; the drivers set it and still write offset 4.
- **Established** (IRIX source, mailbox macros; driver object, `eg_docmd`, `eg_transmit`, `eg_fill_std`, `eg_fill_jmb`).
  The eg driver uses the word at offset 4 of each location it touches, matching the Linux driver: mailbox 0
  (0x504) interrupt mask and acknowledge, mailbox 1 (0x50c) command producer, mailbox 2 (0x514) send producer,
  mailbox 3 (0x51c) standard receive producer, mailbox 4 (0x524) jumbo receive producer. This is established; it does not settle which word the hardware latches, which stays as stated above.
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
  of established, not a hardware specification.
- **Unknown.** The manual does not define the firmware's command and event set, its statistics block, or the
  firmware mode word that holds the descriptor word-swap and do-not-fragment-jumbo bits. The IRIX headers
  name them (see the next section), but nothing here checks them against the card.
- **Unknown.** Which revision the board's card is. The manual records a second processor first in revision
  5, with revision 6 as the Tigon II, but does not say which revision is on the board.
- **Unknown.** The PCI subsystem vendor and device ids and the PCI revision id of the SGI board are not read from a real
  board or the manual. IRIX's `eg` binds on vendor and device only (the same SGI pair public Linux `acenic` and BSD `ti`
  tables match), so config space beyond that is unconstrained by the driver. The chip generation is not read from config
  space: IRIX reads it at run time from the top nibble of Miscellaneous Host Control.
- **Unknown (board stepping).** Evidence is mixed: a stale label in the IRIX headers suggests a first-generation
  single-processor part, the IRIX driver is built for a specific mid-range stepping, and the SGI board feature list (007-3819)
  says "two RISC processors" (Tigon 2). Public Linux `acenic` reads Miscellaneous Host Control bits 31 to 28 and treats 4 and
  5 as Tigon I and 6 as Tigon II, while the manual's Table 28 (p. 73) defines that field as gate-array release 3 (Chip
  Express), 4 (LSI gate array) and 5 (LSI standard cell) and lists no 6. Which value the SGI board reports would settle it,
  and whether the per-ring receive-producer mailboxes exist.
- **Unknown.** Reset values of the general communication block and the mailboxes (the manual gives none), of Miscellaneous Host Control (only the read-only gate-array field is
  defined) and of the CPU A State bits other than ROM fail. Miscellaneous Local Control and PCI State are zero at reset (pp. 74 and 77, established; see [Reset values](#reset-values))
  and the receive clock select of Miscellaneous Configuration is 11 (p. 75). The on-card SRAM size of the SGI board (512 KB, 1 MB or
  2 MB) is unknown; IRIX sets the bank size to 512 KB (a bank size, not the memory amount).
- **Unknown.** The exact command and event opcode set the SGI `eg` firmware uses against the BSD/Linux set: the public
  interface is the same specification, but the SGI firmware image is its own build.
- **Unknown (link-state events).** Event type `6` with codes 1 (up) and 2 (down) fixes the representation of a gigabit
  transition once one exists. No source establishes what causes the transition, its register values and ordering, packet
  disposition across it, reset sampling or what survives migration; settled by a published host-interface specification or
  black-box measurements.

## The IRIX eg driver contract

Everything here is **established**: it is what the IRIX driver does to the card and what it
waits for. It shows what firmware must do to satisfy IRIX, not what the silicon does on its own. The
shared memory area is the card's register space (Alteon p. 62): registers below 0x500, 32 eight-byte
mailboxes at 0x500, and a general communication block at 0x600 that the firmware owns. The registers it
uses beyond the manual's tables are in [registers.md](registers.md).

- **Established** (IRIX 6.5.7 source, the `eg` driver and the Tigon header it includes; the same driver files exist in 6.5.5 and were
  not compared). The driver is built for one chip stepping chosen at compile time: the header defines the selector as revision 5, from a
  bitmask of revisions 4, 5 and 6, and `eg_initialize` branches on it. The revision 5 build writes Miscellaneous Host Control directly with
  word swap and clear interrupt, repeated in the top byte (`0x22000022`), sets Miscellaneous Local Control to 512 KB banks and Miscellaneous
  Configuration to enable synchronous SRAM timing, and builds PCI State with a single no-word-swap bit. A revision 4 build would instead set
  word swap by a read-modify-write of host control and use separate no-word-swap bits for the read and write channels. The driver registers
  with the PCI interface layer for vendor `0x10a9` and device 9, whose header label still reads "Tigon1 chip". So the stepping the driver
  expects is revision 5, which does not settle which revision the SGI board carries (see Unknown (board stepping) above).

### General information block

- **Established** (IRIX source, `eg_initialize`; driver object, `eg_initialize`). The driver allocates a
  host-memory general information block and writes its 64-bit bus address to the gencom word at 0x608. The
  block holds a 1024-byte statistics area, then seven 16-byte ring control blocks, then four 8-byte
  host pointers. Offsets from the start: event ring control block 0x400, command 0x410, send 0x420,
  standard receive 0x430, jumbo receive 0x440, mini receive 0x450, receive return 0x460; event producer
  pointer 0x470, receive return producer pointer 0x478, send consumer pointer 0x480, second statistics
  pointer 0x488. The firmware learns every host address from this block, parsed, not derived. The driver
  object's stores match these offsets.
- **Established** (IRIX source, `eg_allocti`). Each of the three host pointers aims at its own zeroed
  buffer, 128-byte aligned. The firmware writes a 32-bit big-endian producer index into the first four
  bytes. The driver reads it as the high word of a 64-bit load, so only those four bytes matter.

### Event ring

- **Established** (IRIX source, event handling and `eg_waitforevent`; driver object, `eg_waitforevent`,
  `eg_intr`). The event ring is 256 entries of 8 bytes in host memory. The ring size is a convention: it is
  not in the ring control block. The first word of an entry holds the event number in bits 31 to 24, a
  code in bits 23 to 12 and an index in bits 11 to 0; the second is reserved. Event numbers: 1 firmware
  operational, 4 statistics updated, 6 link state changed (code 1 up, 2 down, 3 fast up), 7 error,
  8 multicast list updated, 9 reset jumbo ring. The firmware advances the producer word in host memory;
  the driver tells the firmware how far it has read through the gencom event consumer word at 0x628.
- **Established.** The driver learns the producer index only by reading that host-memory word. It
  never asks the card for it.
- **Established** (IRIX source, `eg_intr`). On a link-state event the driver changes only its own state:
  link down sets a flag that makes transmit drop frames, link up clears it and reads the full-duplex
  flag from the gencom link state word at 0x668. Reaching RUNNING does not depend on the link.

### Interrupt handling and the mailbox 0 write

- **Established** (driver object, `eg_intr`, whole routine). The 6.5.30 handler first takes its lock and then
  checks that the interface is up and running and that the firmware-loading flag is clear. If either check
  fails it writes zero to the mailbox 0 word at 0x504, releases the lock and returns **without reading
  the event ring, the producer pointers or any register**. So a mailbox 0 write of zero is the interrupt
  acknowledge and unmask: a write to mailbox 0 deasserts INTA (Alteon p. 21), and the handler writes it
  on every exit. The 6.5.7 source differs: on the same early exit it returns without writing the mailbox.
- **Established** (driver object, `eg_intr`). When the checks pass, the handler writes one to the mailbox
  0 word on entry (mask), processes all return-ring completions, reclaims transmitted buffers and
  consumes events until the producer word matches its own consumer, writes the event consumer word only
  if there was at least one new event, then writes zero to the mailbox 0 word after it drops the lock
  (unmask). Unknown event numbers, including firmware operational, fall into a warning in 6.5.30 and an
  assertion in 6.5.7.
- **Established** (IRIX source, `ether_attach` and the generic start and stop code). The generic Ethernet layer
  sets the alive flag only after the driver's init routine returns success, so the handler **always takes
  the early exit during bring-up**. The only consumer of the firmware-operational event is the polling
  loop below. A model that raises the interrupt and sees a stream of zero writes to mailbox 0 with no
  event consumption is seeing the driver working as designed.
- **Established.** The driver never masks interrupts in the chip: Miscellaneous Host Control bit 6 is
  never set and the gencom mask word at 0x664 is written zero once. The only masking is the mailbox 0
  write above.
- **Established** (driver object, `eg_waitforevent`). The poll does not rewrite any mailbox.

### Firmware-up

- **Established** (driver object, `eg_resetcard`, `eg_startcard`, `eg_startFW`, `eg_waitforevent`, `eg_init`;
  IRIX source, same names). Order: write 8 to Miscellaneous Host Control (hard reset); wait 1,000,000
  microseconds; read CPU A State at 0x140 and fail the attach if the ROM Fail bit (bit 4) is still set;
  program the byte-order and bus registers, the gencom block and the general information block (all
  before the processor runs); halt the processor, download firmware text, read-only data and data
  through the window at Window Base 0x68, park Window Base at 0x3800; set the driver's loading flag; write the start address to
  the program counter at 0x144; clear halt and single step in CPU A State.
- **Established.** The driver then spins on the host-memory event producer word. It sleeps 120 microseconds
  per pass and gives up after 20,000 passes in 6.5.30 (2.4 seconds); the 6.5.7 source sleeps 100
  microseconds per pass. It reads no register while it waits. When the producer word moves it reads the
  ring entry, increments its own consumer, then writes the event consumer word at 0x628 with the **old**
  consumer index, which is 0 for the first event. It fails unless the event number is firmware operational.
  On a timeout or the wrong event it logs an alert, calls the reset routine and returns an error (the open
  fails). On success `eg_init` clears the loading flag.
- **Established.** The only event the driver waits for by polling is firmware operational. It does not
  poll for link up: the link-state event arrives through the interrupt handler after the interface is
  alive.
- **Established** (IRIX 6.5.7 source, firmware-load ioctl path). The `eg` driver does not compile the firmware
  into the kernel. A userland loader (installed by the 007-3935 "Gigabit Ethernet Board Software" package) passes the image
  through an ioctl: text, data and read-only data blobs with their load addresses and lengths, the bss and sbss extents and
  the start address, which the kernel copies in and then runs through the download handshake described here. Everything else
  about the hardware boundary is the public Tigon interface.

### Liveness signal

- **Established** (driver object, as above; Alteon section 3.12, Table 8, p. 32 and Table 41, pp. 98 to 99). Two signals,
  neither of them a status block, heartbeat or mailbox the firmware writes on its own. Before the
  firmware runs, the boot ROM clears CPU State bit 4 once it has loaded firmware from the serial EEPROM or flash;
  the driver reads it one second after reset. After start, the firmware posts the firmware-operational event
  and moves the host-memory producer word. Nothing else is needed to bring the card up.
- **Established** (Alteon section 3.12, Table 8, p. 32). The boot ROM reads a magic value at serial EEPROM offset `0x10`, then four words and a CRC (at `0x20`), loads the code and clears ROM fail;
  if that fails it repeats the sequence on the flash space, and it halts if both fail. From revision 5 it also leaves a progress code at local address `0xC03FFC` (1 reading EEPROM, 2 reading flash, 3 neither
  found, 4 CRC failed, 5 loading, 6 finished with ROM fail cleared). Revision 4 and earlier have the ROM fail bit without the progress code. The shipped driver reads only ROM fail (see Firmware-up).
- **Established.** The event does not depend on receive or send coalescing. The driver writes the
  coalescing parameters and the general information block before it starts the processor.
- **Established.** The driver does not use a status tag. That is a later Broadcom feature. Interrupt gating
  is the mailbox 0 mask, the producer and consumer words and the alive and loading flags.

### Interrupt line

- **Established** (IRIX source, `if_egattach`). The driver allocates its interrupt on PCI line A
  (`PCIIO_INTR_LINE_A`) through the generic PCI interrupt interface and passes no other arguments. The chip's
  own pin is IntA (Alteon p. 73, Table 28). Which Bridge interrupt pin and CPU line the slot's INTA reaches is
  decided by the PCI bus bridge and the slot wiring, not by this driver. See
  [the Bridge page](../bridge/README.md).

### Station address

- **Established** (driver object, `eg_getmacaddr`, whole routine; IRIX source, `eg_getmacaddr` and the
  serial EEPROM routines). The address is read from the card's own serial EEPROM; nothing system-side
  supplies it. The driver halts the processor, then bit-bangs an I2C-style read through Miscellaneous
  Local Control at 0x44: bit 20 clocks, bit 21 enables the data output, bit 22 is the data out and bit 23
  the data in. It sends the select byte 0xa0 (write), a 16-bit address (high byte first), then 0xa1
  (read), and reads 8 bytes. If the EEPROM does not acknowledge, the open fails. Window Base is put
  back to 0x3800 afterwards.
- **Established.** The 8 bytes are the serial number field of the manufacturing region, at EEPROM offset
  0x8c. The station address is bytes 2 to 7. Neither the source nor the object checks them for zero.
- **Established** (driver object only). 6.5.30 adds a per-unit override from the driver's tunable
  parameters: result = (override and mask) or (EEPROM and not mask). The 6.5.7 source has no override.
- **Established.** The driver writes the result to gencom 0x600 and 0x604 (the words 0x0000 m0 m1 and
  m2 m3 m4 m5) during init, before starting the firmware. It also hands it to the generic Ethernet layer when
  the unit is attached.
- **Inferred.** No code I read in the driver or in the Ethernet attach and init routines rejects an
  all-zero address, so the driver would reach RUNNING with one. This was not run.
- **Unknown.** The EEPROM contents of the SGI board (serial-number field, any non-zero vendor
  prefix). A capture of the EEPROM would settle it. This is a statement about what the driver reads, not
  about what any model holds.

### Receive coalescing and tuning

- **Established** (driver object, `eg_initialize` and the tune routine; IRIX source). The driver writes
  the tune block at gencom 0x630 to 0x648 before it starts the processor: receive coalescing ticks,
  send coalescing ticks, statistics ticks, send and receive maximum coalesced descriptors, a tracing
  mask and a link negotiation word. The firmware tick is one microsecond.
- **Established** (6.5.30 shipped tunables, standard-frame default). Receive coalescing 900 ticks and
  130 descriptors (jumbo-frame variant 350 and 60); send coalescing 4608 ticks and 64 descriptors;
  statistics every 5,000,000 ticks (5 seconds); tracing 0x33. The values are per-unit arrays and can
  be changed by the administrator. The 6.5.7 source defaults are 72 ticks and 6 descriptors for receive,
  with a stale comment that assumes a coarser tick. In 6.5.30 the driver also ignores the coalescing
  values on a 10 or 100 Mb locked link (its own comments).
- **Established.** Whether the firmware honours the thresholds is not visible to the driver. A model that
  never reads them still satisfies the driver as long as it posts receive completions on the return ring
  and advances the producer word.

### Byte order and swap

- **Established** (driver object, `eg_initialize`, whole routine). The driver programs Miscellaneous
  Host Control to 0x22000022 (word swap and clear interrupt, replicated into the top byte) and does
  **not** set the byte swap bit (bit 4). It sets Miscellaneous Local Control to 0x200 (512 KB banks) and
  Miscellaneous Configuration (0x50) to 0x00100000. PCI State is written 0x760600b4: write command 7,
  read command 6, no word swap on DMA (bit 18), Memory Read Multiple (bit 17), 128-byte read and write
  maximum. The firmware mode word at 0x618 is 0x4000020c in 6.5.30: report fatal errors, report warnings,
  descriptor word swap and do not fragment jumbo frames. The byte swap data bit (0x10) and byte swap
  descriptor bit (0x2, bit 1) are clear. The 6.5.7 source does not set the jumbo bit. DMA read and write
  configuration are both 0x100 (a 16-word threshold) and the transmit buffer ratio is 16 (a quarter).
- **Established** (Alteon p. 77, Table 31). PCI State bit 18 disables the card's default four-byte group
  swap on DMA. The IRIX driver sets it, so **the card does not swap frame payload on DMA**. A model that
  swaps payload bytes on the device side is adding behaviour, not reproducing the driver's configuration.
- **Established** (Linux `acenic.c`, `ace_init`, v6.12 lines 890 to 959, and `acenic.h`). The mode word's
  frame-data byte swap (`0x10`) is set on both little- and big-endian hosts; the descriptor byte swap (`2`) is set only on a
  big-endian host. `Miscellaneous Host Control` is written `WORD_SWAP | CLR_INT`, replicated into the top byte, on either
  byte order (a source comment says the byte-swap bit will probably be needed once the driver moves to raw register
  accessors), which is the value IRIX writes (`0x22000022`). IRIX sets neither the data nor the descriptor byte swap. So the
  firmware byte-swaps frame data for Linux on every host and leaves it alone for IRIX; any payload swap IRIX sees must come
  from the PCI bridge side.
- **Unknown.** What the descriptor word swap bit (4) swaps exactly. The Linux header marks it "not actually
  used", yet IRIX and Linux both set it. The Host/NIC software interface definition is not held.

- **Established** (IRIX 6.5.30 disassembly, `eg_initialize` in both kernels: `unix.IP27` `0xc0000000000fcdf8`,
  `unix.IP35` `0xc00000000017df6c`). IRIX writes PCI State without reading it first, reads it only in a debug dump and
  never tests bit 20. The value it writes, `0x760600b4`, has bit 20 clear. By the manual, the card therefore runs at the
  width its slot gives it: IRIX neither acts on the width nor forces 32-bit operation. Public Linux `acenic` only reads
  bit 20 as the bus width; public NetBSD sets it as a work-around for a card wrongly configured for a 64-bit slot.
- **Established** (public NetBSD `if_tireg.h`). PCI State bit 18 (`0x00040000`), the one bit of IRIX's `0x760600b4`
  that Linux `acenic.h` does not name, is `TI_PCISTATE_NO_SWAP_READ_DMA`; bit 19 (`0x00080000`) is named both
  `TI_PCISTATE_NO_SWAP_WRITE_DMA` and, for Tigon 2 only, `TI_PCISTATE_66MHZ_BUS`. The manual (Table 31, p. 77) defines bit 18
  as "No word swap DMA", all DMA from revision 5, read channel only before; the other bits of the value are named in
  Linux `acenic.h` (`WRITE_CMD_MEM` `0x70000000`, `READ_CMD_MEM` `0x06000000`, `MEM_READ_MULTIPLE` `0x00020000`,
  `DMA_WRITE_MAX_128` `0xa0`, `DMA_READ_MAX_128` `0x14`).
- **Inferred.** The manual says every PCI State bit is zero during reset, which cannot hold for bit 20 if the bit reads
  "32-bit bus" set on a 32-bit bus; a model has to follow the bit's definition. The same text does not say when after reset the
  host width is reflected (already under PCI State bit 20).
- **Established, inferred premises** (IRIX 6.5.30 against public Linux `acenic`). What `eg` expects: it keeps
  Linux's big-endian descriptor layout (host address by one doubleword store at +0, index at +8, size at +0xa) and the
  descriptor word swap, clears the descriptor and data byte swaps, and reads the card's 32-bit producer index from host
  bytes 0 to 3 of its 8-byte cell. The reading rests on two premises: that the descriptor and data byte swaps act per
  32-bit word (inferred from `acenic`'s two `rx_desc` layouts for big- and little-endian hosts, not from a card document;
  the manual's "groups of four bytes" now supports it for frame data) and that the card writes its 32-bit index at the
  8-aligned address IRIX gives it. Given those, IRIX is right only if the Bridge reverses bytes within each 32-bit word
  without exchanging halves: the Bridge specification's 32-bit-phase rule or the driver guide's width-free rule. IRIX's
  BCM5701 driver is written for the opposite, 64-bit-phase rule; the two drivers agree only if this card runs 32-bit
  phases and the BCM5701 64-bit phases (see the Bridge page, DMA byte order section).
- **Unknown (composed path on hardware).** With Bridge swap bit 19 clear, a 32-bit data phase puts a device byte at PCI
  offset *o* at host offset *o* XOR 3 (the Bridge's documented word-values order). The 64-bit case is open. IRIX turns the
  word swap off and leaves the data swap in groups of four: on 32-bit phases that composes with the Bridge to frames in
  order; on 64-bit phases it does so only if, with the word swap off, the card puts an internal doubleword's second word on
  byte lanes 0 to 3, which is the opposite of the manual's description of word swap as the normal setting for a
  little-endian bus; on the plainer reading the halves are exchanged. The manual does not say how the firmware maps the
  OPMODE byte-swap flags onto the per-operation No Swap bit, whether the word swap acts on 32-bit data phases, or which
  word of an internal doubleword reaches lanes 0 to 3 on a 64-bit data phase with the word swap off; its Tigon 2
  (revision 6) errata appendix adds nothing on swapping or width. The IRIS Gigabit Ethernet Owner's Guide 007-3819-002 gives
  the card as a 64-bit-capable PCI master. The data-phase width on an Origin 200 slot is unknown: no held document states
  it and no held IRIX code tests bit 20. Settled by a firmware reference for the mode word, a manual statement of word
  placement with the word swap off, and the board's data-phase width.
- **Unknown (what the descriptor word swap does).** `WORDSWAP_BD` (`0x4`; NetBSD `if_tireg.h` and Linux `acenic.h` name it)
  is set by Linux and IRIX. The separate `0x200` bit is do-not-fragment-jumbo (NetBSD `TI_OPMODE_DONT_FRAG_JUMBO`; IRIX's header names it the same way), a set bit meaning jumbo frames are not fragmented, so `0x4000000c` already sets the word swap and
  `0x4000020c` adds only the do-not-fragment bit, which IRIX 6.5.30 sets. What the bit does to descriptor words other than the 64-bit host-address pair, and
  whether it acts on every 64-bit unit or only addresses, is recorded nowhere held. Alteon 020016 rev 1.04 p. 21 says the
  host descriptor layout is a software and firmware convention and points to a separate Host/NIC Software Interface
  Definition (not held); p. 22 allows swapping in groups of four or eight bytes but does not map this OPMODE bit to the two
  words of a host address. The word order of a 64-bit host address, high word first, is what both public drivers and IRIX
  write (established). A discriminating capture: on a revision-6 card in a 64-bit slot, keep firmware, PCI State
  bit 18 and Bridge swap fixed and toggle only OPMODE bit `0x4`, with distinct high and low words in the host address,
  capturing the PCI DMA bytes, transaction width and resulting target address or fault; toggle `0x200` separately as a
  control. Event success alone does not establish the word transform.
- **Established** (IRIX `eg`, mapping requests). The `eg` mapping requests carry neither the byte-stream nor the
  word-values flag, so IRIX never writes the slot's Bridge swap bits; descriptors, rings and payload all use 64-bit direct
  mappings with the same flags and no software byte reordering was found on the paths examined (IRIX 6.5.30 kernel
  disassembly). The Bridge swap is per slot and per window, so a driver could split descriptors from payload by putting one
  in the translated window; IRIX's QLogic driver did so in 6.5.5 and 6.5.7 (source); the Tigon driver does not.

### Bridge DMA flags and the DEV_SWAP window

- **Established** (IRIX source, `eg_initialize`, buffer mapping routines and the PCI bridge driver's DMA
  translation; driver object). The driver creates its payload DMA maps with the data, 64-bit and fixed flags, and in 6.5.30
  also the virtual channel 1 flag. For descriptors and rings it asks for a 64-bit translation with the
  command flag, plus virtual channel 1 in 6.5.30. It never asks for byte-stream or word-value
  access, and never calls the endian-set function on the connection.
- **Established.** Programmed I/O maps for the registers and memory window use no swap flag either.
- **Established** (IRIX source, the bridge driver's device-attribute code). Swap bits the driver does not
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

- **Established** (IRIX source, `eg_transmit`; driver object). The driver builds the full Ethernet
  frame in host memory: it prepends the 14-byte header (destination, source, type) to the first buffer
  or into a new one, and posts one send descriptor per buffer in the chain. Each descriptor is 16 bytes in a
  512-entry host-memory ring: the buffer's bus address, then a word with length in the high half and flags
  (end 4, more 8, checksum 1). It copies a buffer that crosses a page. It does not pad short frames
  (that code is disabled) and adds no CRC. The doorbell is a write of the new producer index to the mailbox 2
  word at 0x514.
- **Established.** The send ring lives in host memory (`HOST_RING` flag 0x40 in its control block).

### Receive buffers and jumbo frames

- **Established** (driver object, `eg_fill_buffs` and the std and jumbo fill routines). Standard buffers are 2048
  bytes and jumbo buffers 16384 bytes, from `m_vget`. The data start is 128-byte aligned and the descriptor
  host address is that start plus 34. Descriptor length is the buffer size less the pad and 34. Each 32-byte
  receive descriptor holds the host address (8 bytes), an index at +8, length at +10, type at +12 and flags
  at +14, with flags zero. The standard ring has 512 entries and the return ring 2048. The driver fills the
  jumbo ring (255 buffers, refill threshold 10) at init, whatever the MTU, then writes the mailbox 4
  word at 0x524. In 6.5.30 the standard and jumbo producer indexes go straight to mailbox 3 (0x51c) and
  4; the 6.5.7 source sends set-producer-index commands instead.
- **Established.** The jumbo ring control block flags are 1 (checksum) and nothing else. The
  extended-descriptor flag (0x0100) is **never set**. The firmware therefore sees an ordinary
  32-byte receive descriptor with one buffer per descriptor, not the extended format (three
  host addresses and three lengths) the Tigon interface header defines. There is no fragment fill order.
  The IRIX driver does not use extended descriptors.
- **Established.** Ring control block maximum length: 1518 for the standard ring; for the jumbo ring MTU plus 18 in 6.5.30 (1518 at
  the default MTU, 9018 at MTU 9000) and the fixed 9018 in the 6.5.7 source. The driver never issues the reset
  jumbo ring command.
- **Established** (driver object, `eg_recv`, mask check). Completions of both rings come back on the single
  return ring. The driver tells jumbo from standard by comparing the return descriptor's host address
  with the jumbo ring's entry for the same index (mask 0xff against the standard 0x1ff), not by a flag.
- **Unknown.** The firmware's rule for routing an incoming frame to the standard or jumbo ring (frame
  length against the maximum length field is the natural guess). That would be settled by the firmware
  documentation or a capture.

## SGI IRIS Gigabit Ethernet board

- **Established.** The fiber and copper boards each have a 32/64-bit, 33/66 MHz PCI interface (007-3819-004, printed pp. 1,
  2, 4 and 27; PDF pp. 19, 20, 22 and 45).
- **Established.** The board's specification table lists PCI data and address as 32 and 64 bits, a 66 MHz maximum clock and a
  132 MB/s PCI data burst rate (007-3819-004 pp. 1, 2, 4, 27). These are capabilities of the board, not the width used in a given
  slot. **Inferred** (arithmetic): 132 MB/s is the 32-bit, 33 MHz figure (33 MHz x 4 bytes), so the guide's burst rate matches the
  32-bit, 33 MHz case and does not describe the 64-bit, 66 MHz peak, which would be higher. Which case the guide's figure was meant for is unknown.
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

### How IRIX 6.5.30 delivers the driver and firmware

Observed in the five IRIX 6.5.30 install discs, 2026-08-30 (file inventory, not hardware): the mandatory `eoe.sw.base`
subsystem carries the compiled `eg` driver object for IP27 (`usr/cpu/sysgen/IP27boot/if_eg.o`), the driver's kernel
configuration file `var/sysgen/master.d/if_eg`, the headers for the driver and the Tigon interface, and the user programs
`usr/etc/egcmd` and `usr/etc/egconfig`. No other subsystem on any disc references `if_eg`; the driver was folded into base
somewhere in the 6.5.x stream (an older 6.5-base snapshot carries only an `if_eg2` shell). No separate firmware blob is on any
disc. The firmware is inside `egconfig`: its 6.5.7 source includes the whole image as a compiled-in array set (a Tigon II image labelled release 12.4.3, start and text address `0x4000`, text length `0x117c0` bytes, read-only data from `0x157c0`, data from `0x16860`) and the program hands text, data and read-only data to the driver in one ioctl, which the driver later downloads at open (established, IRIX 6.5.7 source; the loader and driver paths agree with the firmware-load description above). The shipped 6.5.30 `egconfig` (113 KB, roughly the size of those pieces plus the program) was not opened here because the file is not extracted into this repository's `root/`; that it carries the same release is inferred. An image labelled Tigon II fits the board feature list (two RISC processors) and the model's revision 6; it does not prove the board's chip revision. The 007-3935
software product is not held (only its 4-page manual).

`egconfig`'s synopsis is `egconfig [-l [0|1]] [-f [0|1]] [-q] interface-name` (board reset, disabling autonegotiation, disabling
flow control; no transfer-unit option); `egcmd` names `LINK_PREF`, `DEBUG_SET`, `READ_MEM`, the trace, profile and statistics
forms and `PROMISC_SET` and `_UNSET`, none of them jumbo.

### How a guest reaches a jumbo transfer unit

- **Established** (shipped kernel configuration file `/var/sysgen/master.d/if_eg`, the file the board's user guide
  sends administrators to for the link-speed array, 007-3819-004 printed p. 26). On IRIX 6.5.30 the interface transfer unit
  is chosen when the kernel is built, not with `ifconfig`: the file offers two defines, `EG_STDFRAME` (a 32-entry per-interface
  array of 1500) and `EG_JUMBOFRAME` (the same array at 9000), with its own comment warning against setting both. The shipped
  file selects the standard one. Switching it, running `/etc/autoconfig -f` and rebooting brings `eg0` up at 9000 with no `mtu`
  argument to `ifconfig` (observed on a guest run on the model, not hardware).
- **Established** (observed on a guest run on the model). The set-MTU ioctl accepts a value at or below 1500 and
  refuses anything above with "Invalid argument", on both the standard and the jumbo kernel (1400 taken; 1501, 2000, 8000,
  9000 refused on the shipped kernel; 5000, 9000 and 9001 refused with the interface already at 9000); a following `down` and
  `up` leaves the interface at the value set, because only a fresh attach reads `eg_mtu`.
- **Established.** The driver refuses without consulting the card: a trace of the model's register accesses around
  one refused ioctl showed no read of a Tigon register and no write to the interface-MTU word (`0x660`); the only accesses
  were the interrupt mailbox (`0x504`), send producer doorbell (`0x514`) and event consumer index (`0x628`), identical to a
  no-command control window. Matches every public driver for this silicon: Linux `acenic` bounds the MTU with a constant in
  its own header (`dev->max_mtu = ACE_JUMBO_MTU`) and `ace_change_mtu` reads nothing from the card; NetBSD `ti_ioctl` bounds
  `SIOCSIFMTU` against `ETHERMTU_JUMBO`; OpenBSD sets `if_hardmtu` from `TI_JUMBO_FRAMELEN`. None reads a maximum back; each
  only tells the card afterwards through the interface-MTU word and the general-communication update.
- **Inferred.** That `eg_mtu` is what the attach path applies follows from the array being the only thing changed between the
  two boots; nothing was read from the driver's implementation to establish it.
- **Established** (board guide wording, 007-3819-004). The guide lists "Support for Ethernet frame sizes up to 9000 bytes" as a
  board feature (printed pp. 2 and 4; revisions -001 and -002 do not carry the line), contains no occurrence of "jumbo" in its
  54 pages, documents `egconfig` only for board reset and for disabling autonegotiation and flow control, and shows 1500 as
  the number `netstat` should report (p. 22). *IRIX Admin: Networking and Mail* (007-2860-012, printed p. 284, repeated p. 292)
  says jumbo frames are supported only on the PCI-X cards that appear as `tg`, and points at that board's guide for MTU
  settings (007-4571-001, printed pp. 26 to 27: `ifconfig tg<n> down`, then `mtu 9000 up`), which does not exist for `eg`.
  The same page's third bullet scopes the warning to striping over `eg` hardware, not to a non-striped interface.

## Reset values

Established (Alteon p. 31, p. 77). A hardware reset, from the PCI reset signal, the Miscellaneous Host Control hard-reset bit or the watchdog, does not alter the register file or the internal scratch pad, though later ROM code changes some of their locations. A reset halts the second processor, and only the processor with ROM code runs. Every PCI State bit is zero at reset and the Miscellaneous Host Control reset leaves that register alone. The watchdog is disabled after a reset. The manual states these register values: Miscellaneous Local Control all zero (p. 74), PCI State all zero (p. 77; bit 20 still has to follow the bus, see above), Miscellaneous Configuration receive clock select 11 so that the RClk1 pin needs a clock (p. 75), CPU A State ROM fail set (p. 99) and the Ethernet SERDES configuration `0x01DB` (p. 107). The register-by-register values are the tables in the manual; the registers the IRIX driver programs and their addresses are in [registers.md](registers.md).

## Error behaviour

- The firmware reports problems through the event ring: event 7 is an error and the driver's mode word asks for fatal-error and warning reports ([Byte order and swap](#byte-order-and-swap) gives the mode word). Established.
- A ROM that cannot load its firmware from EEPROM or flash leaves CPU A State bit 4 (ROM Fail) set, which the driver reads one second after reset ([Firmware-up](#firmware-up)).
- Watchdog: a processor that does not write its Watchdog Clear register within about one to one and a half seconds, with the timer at the suggested one microsecond tick, resets both processors and nothing else (Alteon p. 31). Established.
- **Command dispatch and the invalid-command error (release 12.4.3 image).** The command handler subtracts 1 from the command's opcode (bits 31:24 of the command word) and indexes a 19-entry jump table, so opcodes 1 to 19 are valid indexes. Opcodes 2, 3, 7, 13 and 16 and every opcode above 19 or equal to 0 go to a common invalid-command path. Opcodes 1, 4, 5, 6, 8 to 12, 14, 15 and 17 to 19 have handlers. Read in detail: 1 (host state, codes 1 and 2), 4 (starts a 512-byte transfer of statistics), 5 (reset jumbo ring, posts event 9), 17 (refresh statistics, a 1 KiB transfer to the host); the others are matched to the public header by opcode number only. Also: 6 is a 16-bit value taken from the low bits of the command word, refused above `0xfffb` or when a flag word has bit 7 or 8 set. The numbering for the opcodes the public Linux header names matches. Opcodes 6, 18 and 19 have no name in the public header and were not decoded further. Public opcodes that this image answers with the invalid-command path: 2 (frame-filter control), 3 (set receive producer index), 13 (clear profile) and 16 (set receive jumbo producer index). The invalid-command path logs the word and posts one event word `0x07001000` ORed with the failing opcode: event type 7, event code 1 (the public header's invalid-command code) in bits 23:12 and the opcode in the low bits; the second event word is copied from a stack slot this path never stores to, so its contents are not defined by the code. Established (disassembly of the compiled-in image array in the 6.5.7 `egconfig` sources; the shipped 6.5.30 image is not extracted and is inferred to match).
- Unknown: the error event's second word and the other error codes (unimplemented command, bad configuration) the firmware raises elsewhere. A fault provoked on a real board, or the Host/NIC software interface definition, would settle this.

## Statistics block

The firmware keeps a counter block at the head of the host general information block (1024 bytes, padded), refreshed by DMA.
The block's last field names a second host address for a refreshed copy (the second statistics pointer at `0x488` in the
information block). Layout is firmware convention from public headers (NetBSD `if_tireg.h` `struct ti_stats`; word indexes
checked against NetBSD trunk) and the IRIX utility; established, not a card document.

| Words | Content |
|---|---|
| 0 to 11 | RFC 1643 ethernet-like counters: alignment errors, FCS errors, single and multiple collision frames, SQE test errors, deferred transmissions, late and excessive collisions, internal MAC transmit errors, carrier sense errors, frame too longs (word 10, byte `0x28`), internal MAC receive errors |
| 12 to 24 | RFC 1213 interfaces group: `ifIndex` (12), `ifType`, `ifMtu` (14), `ifSpeed` (15), `ifAdminStatus` (16), `ifOperStatus` (17), `ifLastChange`, `ifInDiscards` (19), `ifInErrors` (20, byte `0x50`), unknown protocols, out discards, out errors, `ifOutQLen` (deprecated) |
| 25 to 34 | `ifPhysAddress` (8 bytes, words 25 to 26) and `ifDescr` (32 bytes, words 27 to 34); one pad word (35) aligns the 64-bit counters |
| 36 to 51 | RFC 1573 64-bit counters: `ifHCInOctets`, unicast, multicast, broadcast packets, then the four transmit counterparts |
| 52 onward | `ifLinkUpDownTrapEnable`, `ifHighSpeed` (53), `ifPromiscuousMode`, `ifConnectorPresent`, then firmware bookkeeping: command counters (words 56 to 72), event counters (73 to 78), ring counters, DMA over/underrun and master abort counts, receive-buffer shortage counters (`nicNoMoreRxBDs` word 100, `nicJumboSpillOver` word 108, `nicMacRxTruncNoResources` word 115), MAC receive attention and cleanup counts, a transmit collision histogram and a 32-word profile array |

- **Public-driver citations for the statistics block** (established; line numbers as the earlier datasheet recorded them, not re-read for this page): `struct ti_stats` at NetBSD `if_tireg.h:443-624` (`:443-625` for the 32-bit-word declaration) and the refresh field at `if_tireg.h:631-645`; NetBSD `ti_gibinit` at `if_ti.c:1445-1450`; Linux `ace_init` `stats2_ptr` at `acenic.c:1203-1205` and `acenic.h:576-588`; the interface-group enumerations at `if_tireg.h:466-475`; the IFINDEX and IFMTU writes at `if_ti.c:2481-2488` and `acenic.c:1320,2231,2541`; the refresh commands at `if_tireg.h:855,877,879` and `acenic.h:384`; the two-second statistics tick at `if_ti.c:1561,1800` and `acenic.c:1329`; the statistics-updated event at `if_tireg.h:937` and `if_ti.c:518-519`. NetBSD's `ti_stats_update` reads the words through a `volatile uint32_t` declaration. Linux `acenic` reads the block nowhere (`acenic.c:1204-1205,2788-2798`) and was removed from mainline, per linux-mips patch `20260403220501.2263835-1-kuba@kernel.org`.
- `ifAdminStatus` and `ifOperStatus` use the RFC's enumerations, 1 for up and 2 for down, spelled out in the same header.
- **Two interface fields are the host's own**, handed to the card through registers rather than measured: IFINDEX (`0x65c`)
  and IFMTU (`0x660`). NetBSD writes both in `ti_init2` and follows with the general-communication update command; Linux writes
  the index once and rewrites the size register on every MTU change. IRIX writes index 0 (so `ifIndex` reads 0 in IRIX's
  utility) and the frame length (MTU plus 18; the utility's `ifMtu` reads 1518 at a 1500 MTU).
- **Refresh.** The host requests one with the refresh-statistics command (`0x11`); the clear-statistics command is `0x0f`;
  the general-communication update (`0x04`) is the same refresh under an older name (Linux `C_UPDATE_STATS`). The period is the
  statistics-tick register in the chip's microsecond ticks (offset `0x638`), which both public drivers set to two seconds. A
  refresh is announced on the event ring as the statistics-updated event `0x04`, where NetBSD's interrupt service reads the
  counters.
- **Which address the card fills.** Both public drivers give the refresh-pointer field the same address as the block's own
  head (NetBSD's `ti_gibinit` sets it to the statistics area; Linux's `ace_init` sets `stats2_ptr` to the address of the info
  block's own statistics union), so neither shows which the card writes. IRIX gives the refresh field an address outside the
  block, and its `egcmd STAT_GET` reports the counters the card wrote to the block's own head (established:
  the 6.5.30 statistics ioctl copies the 1024-byte block to the caller in one verbatim copy; observed on a guest run on the
  model: the utility printed zero for every field until the head was filled, not the refresh address). A card that serves this
  guest must fill the head; filling the refresh address too is what the field is for.
- **Refresh rhythm for the head.** IRIX programs a five-second period (it writes 5,000,000 to the statistics-tick register)
  and, in a guest run on the model, never sent a refresh command, yet reads the head whenever its utility runs. What rhythm
  real firmware uses for the head (per frame, per completion, or something else) is **unknown**; a five-second rhythm is too slow
  for the utility's readings (a model that republished only on the period reported a receive octet count of 17,831,082
  against the 33,554,432 bytes moved).
- **Layout details the IRIX utility settles** (observed by reading the utility's output against the model; established about what the card must place): a 64-bit counter is two 32-bit words, most significant first, each in the byte
  order the host set (the same rule as 64-bit host addresses in a ring control block), not one 64-bit quantity in host order
  (written the second way a big-endian host reads every count times 2^32; the two spellings are the same bytes when the host
  sets the descriptor byte swap, so only a guest that clears it, as IRIX does, can tell them apart). The station address is the
  last six bytes of the eight-byte `ifPhysAddress`, behind two zero bytes (the same padding the serial EEPROM puts in front of
  it); the utility prints bytes 2 to 7 of that field, so an address placed at the field's start prints short by two octets. The
  interface index and size are reported exactly as the host wrote them to the register pair.
- **Word placement under IRIX's controls.** Three reads of the IRIX 6.5.30 IP27 `eg` object (77,856 bytes) show natural word
  order with no exchange of halves anywhere: the statistics-fold routine (`.text` `0x2fd0`) loads word 20 (`ifInErrors`) and
  word 10 (`dot3StatsFrameTooLongs`) with plain 32-bit loads at those offsets; the statistics ioctl (`.text` `0x25c4` to
  `0x25dc`) copies the whole block with one verbatim copy-out; the two producer-index words the interrupt routine reads are each
  an aligned 64-bit load keeping the upper, lower-address half (`.text` `0x2cdc` to `0x2e30`); the object holds no read of the
  third, and the host address given to the card for each is its allocation base with no offset. No consumer compensates for
  exchanged halves. Established for the consumer; **inferred** for the hardware (a shipped utility printing exchanged speed and
  MTU would have been an evident defect, but no capture shows the utility's output on a real board; the two words the kernel
  reads are error counts, normally zero, so they cannot discriminate by value). Same placement as descriptors and rings:
  inferred from the manual's bit 18 text (all DMA, p. 77) and swap-in-groups text (p. 22); the manual names no per-structure
  exception and does not say which structures the firmware sends through which channel.
- **Public drivers do not discriminate.** None runs the swap-clear, wide-slot configuration and none reads a field whose
  position depends on it. NetBSD and OpenBSD `ti` declare the block as 32-bit words (an `alignIt` pad word at word 35, 64-bit
  counters at words 36 to 51) and read only the four collision counters; FreeBSD reads the same four and copies the block
  out whole for `TIIOCGETSTATS`. They use the descriptor byte swap and word swap together on a big-endian host, and read the
  block as native fields, so the block follows the descriptor byte swap there. OpenBSD's SBus path sets both no-swap DMA bits
  and the word swap. Linux `acenic` (v6.12; the driver was removed from mainline in April 2026) declares `u32 stats[256]`,
  hands the card its address (`stats2_ptr`) and never reads it, taking counters from memory-mapped registers. No driver
  applies an explicit swizzle to the block.
- **Unknown.** The card's bus-level placement of the block (what the physical Tigon puts on the bus for the 1024-byte
  burst), and whether `ifType`, `ifDescr`, `ifLastChange`, `ifHighSpeed` and `ifPromiscuousMode` are ever written (no public
  source says; IRIX prints them without depending on them). Settled by a bus-level or host-memory capture on a real revision-6
  card in a 64-bit slot with IRIX's controls, of one refresh next to a descriptor-class write, with distinct high and low
  values in each doubleword, or by the Alteon host/NIC software interface definition (not held).
- **Unknown.** Whether the firmware reports `ifMtu` as the register value or converts it. All three public drivers write a
  frame length into IFMTU: NetBSD the interface MTU plus the Ethernet header, the frame check sequence and, with VLAN
  tagging, the tag; Linux the MTU plus 14 header bytes and 4 check bytes (MTU plus 18); OpenBSD a fixed jumbo frame length plus
  the tag; IRIX writes MTU plus 18 (the utility reads 1518 at a 1500 MTU). RFC 1213's `ifMtu` is the largest datagram. A
  firmware wanting to publish the datagram size could not reliably recover it, since it cannot tell whether the driver
  included a VLAN tag.

## Receive rings with nothing posted

- **Established** (public NetBSD `if_tireg.h`). The two receive rings carry separate control blocks in the general
  information block and separate producer and consumer pairs, so a shortage on one says nothing about the other, and a frame
  that needs a jumbo buffer has no way to consume a standard descriptor. The standard ring's `max_len` "indicates the threshold
  used to decide when a frame should be put in the jumbo receive ring instead of the standard one".
- **Established** (same header, counter names). The card records receive shortages as counted events: `nicNoMoreRxBDs` at
  statistics word 100 and `nicMacRxTruncNoResources` at word 115, with RFC 1213 `ifInDiscards` at word 19 for a frame dropped
  with nothing wrong with it; `nicJumboSpillOver` at word 108 is named for something happening to a jumbo frame that will not
  fit. A counter name is not a contract, and none is defined anywhere public.
- **Established** (disassembly of the 12.4.3 receive code). The receive path picks a ring from the frame length. A frame longer than the largest frame the card accepts is counted and dropped (a trace name `rxFrm2Lg` marks the path). A frame longer than a firmware-global threshold (the standard ring's maximum length, per the public header above) goes to the jumbo ring when a jumbo-ring enable flag is set, and a second flag chooses between two jumbo-ring layouts (256 entries; the variant with the second flag also checks a per-descriptor length field); with no jumbo ring enabled it stays on the standard ring. A frame at or below a second threshold goes to the mini ring when the mini-ring enable flag is set. Otherwise the standard ring (512 entries) takes it. An empty ring logs `rxNoStBd`, `rxNoMiBd` or `rxNoJmBd` for the chosen ring. Which ring-control-block fields feed the two thresholds was not traced.
- **Unknown.** What the real firmware does with a frame that has no buffer on its ring: discard at once, hold it for a bounded
  refill, truncate, or spill, and which counter it moves. The card's receive behaviour is its downloaded firmware's, not a
  register contract a driver reads back. Settled by the Alteon host-interface specification (not held) or a measurement on a
  real board that reads the counter block while a driver stops replenishing one ring. The Broadcom BCM57XX programmer's guide
  does not answer it by proxy.
- **Unknown.** What the firmware does when a ring it might need was never published (a zero jumbo-ring address in the
  general information block). Neither supported public driver reaches that state: both publish all control blocks at attach.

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
| Order of the DMA state write that sets Active against the length write | A firmware reference, or a bus capture of the firmware's DMA setup |
| What the descriptor word swap bit swaps exactly | The Host/NIC software interface definition, or a trace in the held 12.4.3 image of where the firmware tests the descriptor flag word (not traced) |
| Swap bits in the slot's Device register when the eg driver maps | A PROM listing of the Device setup, or a register read after the PROM has run |
| Which ring-control-block fields set the standard and mini routing thresholds | The ring-control-block read in the 12.4.3 image (the routing itself is under [Receive rings with nothing posted](#receive-rings-with-nothing-posted)), or a capture of a mixed-size receive |
| The EEPROM contents of the SGI board | A capture of its serial EEPROM |
| Which Tigon revision the board's card is (the model presents revision 6; IRIX is built for 5; the shipped firmware image is labelled Tigon II) | A read of Miscellaneous Host Control bits 31 to 28 and the PCI revision byte on a real board |
| Word placement of a 64-bit data phase with the DMA word swap off, and the board's data-phase width in an Origin 300 slot | A PCI trace of one DMA with distinct words on a real board, or a firmware reference for the mode word |
| Which word of an eight-byte mailbox latches the event (three manual statements agree if the mailbox is a big-endian doubleword; whether the target word-swap bit moves it is not stated) | A PCI-level write of each word on a real board, watching the processor's event bit, or the Host/NIC interface definition |
| Whether link-up is posted without a driver request and when it lands against firmware-up (the model posts it after the driver's negotiation request) | Host-memory capture of the event ring from reset on a real board with the link already up |
| The error event's second word and the other error codes (invalid command is decoded under [Error behaviour](#error-behaviour)) | The Host/NIC definition, or provoking a fault on a real board and reading the event |
| What the firmware does with a frame whose ring has no buffer, and which counter moves | Read the counter block while a driver stops replenishing one ring on a real board |
| How often the firmware refreshes the head of the statistics block, and whether it writes the interface type, description, last-change, high-speed and promiscuous fields | Sample the host block at fixed intervals against known traffic on a real board |
| Reset values of Miscellaneous Host Control, Miscellaneous Configuration (except the receive clock select), the general communication block and the mailboxes; the on-card SRAM size | A register and SRAM dump taken straight after a hard reset on a real board, before the driver loads firmware |
| The shipped 6.5.30 firmware's opcode set (the 12.4.3 image's command set is in [Error behaviour](#error-behaviour)); the event opcodes it posts | Extract the image from the shipped `egconfig` and compare, or decode the image's event-posting sites |
| Whether the board's SRAM is synchronous and whether the firmware avoids the three Tigon II errata | The SRAM part number on the board, or the firmware's DMA setup in the extracted image |
| What the firmware writes into the TCP, UDP and IP checksum fields of a frame whose send descriptors carry the checksum flags, and whether it adds the pseudo-header sum itself (public Linux `acenic` sets the TCP/UDP flag where its stack leaves the checksum to the card) | A capture of a checksum-flagged frame as it leaves a real board, the Host/NIC definition, or a trace of the send path in the held 12.4.3 image (not traced) |
| What the card does when the host lets the event ring or a return ring fill past its consumer | A real-board test that overruns the event ring, the Host/NIC definition, or a trace of the ring producers in the held 12.4.3 image (not traced) |
| The delay between a frame's arrival and its return-ring entry and interrupt | A timed capture on a real board of one received frame and its completion |
| Whether the firmware writes ifSpeed, and the link state word values it sets at link-up | A host-memory capture of the statistics block and link state word after link-up on a real board |
| What the return entry's checksum word holds for a frame that is not IPv4 or is an IP fragment (public NetBSD `if_ti.c` and Linux `acenic.c` read it as an uninverted sum, NetBSD only for IPv4; a driver expectation) | The Host/NIC software interface definition, or a capture of a return entry on a real board |

These items are also listed in [open-questions.md](../../questions/README.md).

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 1 gaps fixed, 7 hardware-only, 15 model approximations listed below.

- Misc Config reset: model resets to 0; page says receive clock select resets to 11 (Alteon p. 75). Settled by the page.
- CPU A State reset: model clears ROM fail at reset; page says reset sets it (Alteon p. 99). Settled by the page.
- Opcode 16: model honours it as jumbo producer index; the held 12.4.3 image answers it with the invalid-command path. Settled by the page.
- Opcode 5 (reset jumbo ring) is not implemented in the model; the held 12.4.3 image has a handler for it. Settled by the page.
- Chip revision reads 6 on MISC_HOST_CTL; the board's own revision is unknown. Partial: which Tigon revision the board's card is.
- PCI State bit 20 reads set on a narrow slot from reset; reset-time value unknown. Partial: when after reset bit 20 shows the host width.
- Statistics head rewritten every 100 ms when a field moves. Partial: how often real firmware refreshes the head.
- Receive routing sends frames over 1518 bytes to the jumbo ring when published, not by the standard ring max length. Partial: which control-block fields set the routing thresholds.
- Receive arrival delay fixed at 200 microseconds before the completion. Partial: the delay between a frame's arrival and its completion.
- Transmit checksums are computed in software for IPv4 frames. Partial: what firmware writes into the checksum fields of a checksum-flagged frame.
- Receive return checksum word filled for IPv4 only. Partial: what the checksum word holds for non-IPv4 and fragmented frames.
- Link: 50 ms negotiation timer, fixed GLINK_STAT and LINK_STAT values, link-up posted after a negotiation command. Partial: link state word values and link-up timing.
- ifSpeed written as 1 Gb/s while the link is up. Partial: whether firmware writes ifSpeed.
- Event and return ring overrun not detected. Partial: what the card does when a ring fills.
- Multicast: every multicast frame kept, no group filter. Partial: whether IRIX's multicast use needs the hash filter.
