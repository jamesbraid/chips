# QLogic ISP1040 SCSI host adapter

The ISP1040 (also QL1040B, the Octane and Octane2 internal and external SCSI controllers) is the single-channel QLogic SCSI adapter on the BaseIO and BaseIO-G boards, PCI vendor
`0x1077`, device `0x1020`. The `hinv` listing calls it QL1040B, the PROM's device tree calls it `QLISP1040`,
and IRIX's driver is `ql`. The ISP1020 and ISP1040 share the device ID and the same mailbox interface, so
"ISP1020 firmware" in a PROM or driver banner is this part's microcode too. Its register offsets, bit fields,
mailbox opcodes and status-entry offsets are in [devices/isp1040/registers.md](registers.md),
generated from [devices/isp1040/registers.toml](registers.toml). Each item there carries its grade and its
driver or standard source.

## What the contract rests on

No QLogic programming manual for this part is held in this repository, so the register and mailbox
contract comes from the IRIX `ql` driver sources (the kernel driver and the standalone PROM driver, release
6.5.7, which drive this part) and the public drivers. A value the IRIX source states is established. Where
only one public driver names a value, the entry is inferred. What the shipped PROM images do beyond the
strings and routines already read in [the ISP12160 page](../isp12160/README.md) is read from the source and
was not traced instruction by instruction. The sources are pinned in
[sources/INDEX.md](../../references/documents/INDEX.md): the Linux `qla1280` driver, the OpenBSD `qlw` driver and the
NetBSD `isp` driver. The SCSI-2 timing values come from the public copy of ANSI X3.131-1994.

No source states a reset value for any register. Every reset value is unknown. An earlier Origami datasheet assigned zero to every register whose reset no driver depends on, on the ground that no source contradicts it; that is a modelling default, not a source statement, so those resets stay unknown here.

## Identity and revision

The ISP1080 (PCI `1077:1080`, a single-channel Ultra2 LVD 16-bit stock QLogic part, not an SGI chip) is the Visual Workstation's SCSI
controller and has no register page of its own; its identity, drivers and what is unknown about it (registers `0xcc`, `0xce` and
`0xf2`, the PCI revision byte, option ROM) are on [the Visual Workstation SCSI page](../../platforms/visws/scsi.md).

- Device `0x1020` is shared with the ISP1020 family. The Linux driver's ISP1040 test matches that
  device ID, and OpenBSD's PCI attach matches it for the whole family.
- OpenBSD's PCI attach maps the PCI revision ID to the variant: 0 and 1 are the ISP1020 and 1020A,
  2 the ISP1040, 3 the 1040A, 4 the 1040B, and 5 or more the 1040C. It sets the clock to 60 MHz from
  revision 2 up, and gives the chip one bus.
- The `hinv` label "QL1040B (rev. 2)" cannot be the PCI revision if that table is right, because
  revision 2 is the plain ISP1040 there. The "rev. 2" is a version name. The OpenBSD table alone gives only an
  inference. The IRIX driver header names PCI revision 5 a 1040B version 2, and the reference Octane2 pairs revision
  byte 5 with the printed label (next bullet).
- The IRIX driver header names the same silicon (PCI revision 5) a 1040B version 2, OpenBSD's table calls it an ISP1040C and the
  hardware inventory prints `QL1040B (rev. 2)`; three names for one part. The parenthesised "rev. 2" is the sub-version number, not the PCI
  revision byte: reporting PCI revision 2 would present a plain ISP1040 to OpenBSD, which sets the 60 MHz clock from revision 2 up, so
  the misnaming would not fail loudly. IRIX's own table runs one lower than OpenBSD's below revision 4: the driver header gives the
  revision byte 1 the plain ISP1040 (and the ISP1020), 2 the 1040A, 3 the 1040A version 4, 4 the 1040B and 5 the 1040B version 2
  (established, IRIX 6.5.7 `ql.h`; the inventory code maps those five bytes to five distinct inventory labels). Observed
  on the reference Octane2: both integral controllers return `0x01000005` at PCI configuration word `0x08` (class `0x010000`, SCSI
  bus controller, revision byte 5; read-only dump from the PROM Command Monitor after firmware initialisation, 2026-10-27 or 28) and
  `hinv` prints `QL1040B (rev. 2)` for both, so on that machine the printed label belongs to revision byte 5. The same two dumps read
  vendor/device `0x1077:0x1020`, Command `0x0006` and Status `0x0200` (after firmware wrote the Command word, so neither is a reset
  value), BAR 0 as I/O space, BAR 1 as 32-bit memory, interrupt pin A, no subsystem identity, and a non-zero expansion ROM base with
  decode disabled; the raw capture is in the durable evidence store (`octane2-reference-reads-20261027`). Other machines' revision
  bytes are unverified: the Origin 2000 PROM's `Rev 5` and an OpenBSD boot of an Origin 200 are carried, not re-read here.
- The Origin 2000 PROM's `adapter PCI-SCSI Rev N` line prints the PCI revision byte in hex, so `Rev 5` is PCI revision 5, the 1040B version 2 above
  (established, the PROM's discovery code; see [the Origin 2000 SCSI board page](../mscsi/README.md#controller-labels)). It is neither the
  hardware revision field nor the `QL1040B (rev. 2)` version name that the OS `hinv` prints.
- **Two revision fields, one name each.** The *PCI revision ID* is the byte in PCI configuration space that IRIX and OpenBSD read. The
  *hardware revision* is the low four bits of the chip's own bus configuration 0 register (offset `0x04`), which Linux reads. The three
  drivers' part tables line up exactly one apart: Linux's hardware-revision values 1 to 6 are the ISP1020, 1020A, 1040, 1040A, 1040B and
  1040C, and OpenBSD's PCI revision IDs 0 to 5 name the same six parts in the same order, so the hardware revision is the PCI revision ID plus one.
  Inferred: no source states the relation, and IRIX's own table uses the PCI revision ID with different part names (`1040BV2` at 5, where
  OpenBSD says 1040C). The model's bus configuration 0 read, PCI revision plus one, is consistent with this.

- Established (IRIX 6.5.30 object and IRIX 6.5.7 source, the driver's init sequence, [completions.md](completions.md#init-sequence)): the IRIX driver sends the set-clock-rate command with 60 for this PCI identification whatever the revision byte is. OpenBSD's `qlw` instead sets 60 MHz only from PCI revision 2 up. The two rules give the same answer on a revision 5 part, so the firmware sees 60 either way on this machine. Inferred: a revision byte below 2 would be the only case where they differ. The IRIX 6.5.7 kernel driver header sets the rate from the device ID alone (60 for the ISP1040 and ISP1240, 100 for the ISP1080 and ISP1280) and the standalone driver uses 60, with no revision test (established, source read for this page).
- Linux reads the hardware revision field of configuration register 0 only to decide the FIFO
  threshold for the 1040A. It does not use the field to name the part.

## Bus interface

The eight 16-bit registers at `0x00` to `0x0e` are identity, configuration 0 and 1, bus interface
control, interface status, semaphore and NVRAM. Mailboxes 0 to 7 sit at `0x70` to `0x7e`, and mailbox
0 carries the opcode of each command.

The flash BIOS data and address words at `0x10` and `0x12` are named by Linux and OpenBSD. The NetBSD
driver gives the same offsets to request-queue pointers for a later chip. The naming therefore rests on
two drivers that agree, not on a manual, and the entry says so.

Bus interface control (`0x08`) holds the soft reset bit, which the driver sets and then polls until it
clears, the interrupt enable and RISC interrupt enable bits, and the flash BIOS enable and upper bank
select bits. The flash bits are named by Linux alone.

Bus configuration 1 (`0x06`), as IRIX's driver headers lay it out (established, IRIX 6.5.7): bits 1:0 FIFO control (the
original ISP1020's burst-size field), bit 2 burst enable, bit 3 select the SXP register bank in the window at `0x80` to `0xbf` on the
ISP1040 (the kernel header names it for the ISP1040 only; the ISP1240-family parts select banks with bits 9:8), bits 7:4 the extended
FIFO control. A non-zero extended value of 1, 2, 3 or 4 means a 16, 32, 64 or 128 byte burst threshold, and with it zero the low bits
give 8, 16, 32 or 64 bytes. The IRIX drivers write `0x44` (128 bytes plus burst enable). Linux names bit 0 for the same
purpose and never uses it; IRIX and NetBSD both use bit 3, so bit 3 is the one the drivers rely on (the chip's own meaning is inferred).

Other registers the drivers touch (established, IRIX 6.5.7 standalone and kernel headers):

- Host command and control (`0xc0`). A write takes a command from bits 15:12: `1` reset the RISC, `2` pause, `3` release, `5` set
  host interrupt, `7` clear RISC interrupt, `9` write-BIOS enable, `A` SRAM parity enable, `E` force a parity error. A read returns
  state: bit 7 host interrupt set, bit 6 RISC in reset, bit 5 paused, and on the ISP1040 bit 10 SRAM parity error detected. The firmware
  load sequence, the interrupt acknowledge (`0x7000`) and the parity check all go through it.
- DMA channel configuration and control at `0x20` and `0x22` (command channel) and `0x40` and `0x42` (data channel). The driver
  writes the control words with reset-interrupt, clear-FIFO and clear-channel bits and the configuration with burst enable, once per
  reset; it reads none of them back. The rest of each block (status, FIFO status, counter, address counters at `0x24` to `0x32`) is named
  in the IRIX register structure and driven only by the driver's parity step. Bit meanings beyond burst enable are unknown, settled by
  a vendor programming manual.
- After a soft reset, mailboxes 1 to 4 read `0x4953`, `0x5020`, `0x2020` and `0x0001` (ASCII "IS", "P ", two spaces and 1). Linux
  checks all four and aborts the attach on a mismatch, though it accepts `0x0000` as well as `0x5020` in mailbox 2. OpenBSD checks
  mailboxes 1 to 3 and on a mismatch releases the RISC and carries on. The IRIX drivers do not read them (established,
  public drivers). That the chip really returns these words is inferred from two independent drivers; no source states it.

## Mailbox commands

Operands are per opcode. Grades are in the generated page.

- `0x31` sets the selection timeout. Mailbox 1 carries bus 0's value and mailbox 2 bus 1's. A one-bus
  part needs mailbox 1 only. The value is in milliseconds, 250 by default: IRIX's driver header defines the
  default as "250 ms" and its debug message prints the value with an `mS` unit (IRIX source, `ql_set_defaults`
  and `ql_init_isp`, established). The PROM driver sends it once per adapter with mailbox 1 only
  (`ql_init_isp`), and its "short selection timeout" hook is a no-op, so it never programs anything else.
- `0x32` sets the retry count and delay. Mailbox 1 and 2 carry bus 0's pair and mailboxes 6 and 7 bus
  1's. The PROM driver sends a count of zero and a delay of zero (IRIX source, `ql_set_defaults`: no
  retries). NetBSD also sets the count to zero so that selection failures reach the driver at once, which
  implies that a non-zero count makes the firmware retry on its own. How many attempts a count gives is
  unknown.
- `0x18` resets a bus. Mailbox 1 carries a delay in seconds and, in the kernel driver, mailbox 2 the bus.
  IRIX's header names the value "1 second" for the PROM driver and its kernel tunable `ql_bus_reset_delay`
  is documented in seconds, default 1 (IRIX source, `qlreset`, `ql_set_bus_reset`; established for what
  the driver asks). The PROM driver loads mailbox 1 only. Linux and OpenBSD sleep for the delay after the
  reset completes. NetBSD raises any delay below two to two. Whether the firmware holds bus activity for
  that time is inferred from the drivers waiting it out before they issue commands. No firmware document
  for this part states it.
- `0x28` reads a target's negotiated parameters. Linux packs the target into the high byte of mailbox 1
  and sets bit 7 for bus 1. NetBSD's output mask names mailboxes 0 to 3 and 6 as results. The meaning of
  each result mailbox is inferred from the set-target layout.
- `0x38` sets target parameters. `0x3a` sets the reset-delay parameters: mailbox 1 is bus 0's delay and
  mailbox 2 bus 1's, in seconds (IRIX source, `ql_set_reset_delay_parameters`: the per-bus bus-reset delay,
  default 1 from the tunable above; the kernel driver sends it in its common reset path with no test of
  the part). The PROM driver does not send it. Established for the kernel driver's request; what the
  firmware does with it is unknown.
- `0x09` and `0x0a` load and dump RAM with 64-bit DMA addresses. Linux selects them in builds that use
  64-bit DMA addresses. IRIX's header names different 64-bit load and dump opcodes, `0x50` and `0x51`, and
  never sends them (the PROM source's one use is behind a misspelt switch that is never defined). IRIX
  uses `0x52` and `0x53` for the 64-bit request and response queue set-up.

The selection-timeout unit is milliseconds by IRIX's header comment and message, which settles what the
drivers ask for. The chip's behaviour when the value is never programmed is unknown. All three public
drivers default the value to 250, the SCSI-2 recommended selection time-out delay, which the SCSI-2 timing
gives in milliseconds. The drivers use 250 when the NVRAM is not valid.

### Bring-up order of the PROM driver

The standalone driver (`ql_init_isp`, then `qlconfigure`) runs this for each adapter, one adapter after
the other. Established, from the source; the order inside a shipped image is inferred.

1. Soft reset through bus interface control, RISC reset, release, BIOS-enable write. Wait for mailbox 0 to
   leave busy (`0x0004`).
2. Mailbox register test, command `0x06`, mailboxes 1 to 7 loaded with `0x1111` to `0x7777` and 1 to 6
   compared. Bus configuration 1 (burst, 128-byte threshold) and semaphore cleared.
3. Firmware: word-by-word load, execute (`0x02`), about-firmware (`0x08`), a second register test, verify
   checksum (`0x07`; it runs after execute).
4. Bus control parameters (`0x37`), clock rate (`0x34`), response queue (`0x53`) then request queue (`0x52`),
   initiator ID (`0x30`), selection timeout (`0x31`), retry count (`0x32`), tag age (`0x33`), active
   negation (`0x35`), async data setup (`0x36`).
5. A bus reset (`qlreset`: command `0x18`, mailbox 1 = 1, one second), then a 1000-microsecond pause, then
   an INQUIRY to each target in turn, polled to completion.

The driver sends no reset-delay command (`0x3a`) and does not read the NVRAM.

### Does the PROM wait per controller, and what holds off the bus

The adapters are configured strictly one after the other: each adapter's bring-up, reset and target walk
finish before the next adapter's start (IRIX source, `qlconfigure`; established). The only wait the driver
puts after the bus reset is a 1000-microsecond delay. The one-second figure is a request to the chip, not a delay in the PROM:
the driver issues INQUIRY commands right away and waits for each to finish, so any hold-off is spent by the
firmware inside those commands, and the PROM does not start the next adapter's reset until the walk ends.
Whether the firmware holds or queues a command during the delay, and whether the waits of two adapters
could overlap, depends on the firmware and is unknown here: "Unknown: whether the ISP1040 firmware delays a
command issued during the reset delay, would be settled by a mailbox-and-completion timing capture of the
PROM's first INQUIRY after the reset."

## Firmware download, checksum and RAM commands

All from the IRIX standalone driver (`ql_init_isp`, `diag_scsi_dma`, `diag_scsi_mem`), established for the
source.

- **Download.** The PROM driver for this part on IP27 loads the image one word at a time with command
  `0x04` (`WRITE_RAM_WORD`: mailbox 1 RISC address, mailbox 2 the 16-bit word). That command moves no data
  by DMA: the word is in a mailbox. The one-transfer DMA load (`0x01`) is compiled into the IP30 build only
  (`LOAD_VIA_DMA`). The kernel driver also loads word by word on the IP27 and IP30 machines.
- **Checksum.** After the load the driver sends `0x07` with mailbox 1 = `0x1000` and reads mailboxes 0 to 2
  back. Mailbox 0 holds the status (`0x4000` when it worked; the PROM's mailbox routine treats any value other
  than busy, invalid command, system error or bus reset as completion). Mailbox 2 is the 16-bit sum of the words
  the driver loaded, taken modulo 65536; the driver sums the array it loaded, compares mailbox 2 with the
  sum and prints "ISP Firmware Checksum mismatch: theirs, mine" when they differ. The standalone driver's image (11,190 words, the one the PROM
  driver loads) sums to zero, so a model that holds the whole image must report `0x0000` in mailbox 2. The 6.5.30 kernel driver's image
  is a different, shorter one (completions page); whether its sum is zero is unknown, settled by summing the words in the object. Mailbox 2 is
  an output: a model that leaves the register-test value in it reproduces the mismatch message. The
  NetBSD mailbox table gives mask `0x07` for outputs of this command (mailboxes 0 to 2); mailbox 1's value
  is not used by any driver read here.
- **After a mismatch** the driver reads the RAM back one word at a time with `0x05` (mailbox 1 address in,
  mailbox 2 data out) and prints "Firmware Data Mismatch" at the first difference.
- **LOAD_RAM and DUMP_RAM.** The IP27 PROM issues them only in the scsi-DMA power-on diagnostic, not in normal
  bring-up (the Octane build also downloads its firmware with `0x01`, as under "IP30 build" below). In the
  diagnostic `0x01` loads 0x7000 words (the 28K-word SRAM above the 4K-word internal ROM) at RISC address
  `0x1000` from a host buffer; `0x03` dumps 64 words from RISC address `0x7f00` into the same buffer; the
  diagnostic compares the dump with the 6-word test pattern. Mailbox layout: 1 RISC address, 2 host
  address bits 31:16, 3 bits 15:0, 4 word count. The diagnostic sets burst size to 128 bytes first, a
  workaround for a dump-RAM bug in the ISP1040B. Established, from the source (`diag_scsi_dma`).
- **Mailbox register test** (`0x06`). Before any queue is set up, mailboxes behave as plain storage the
  firmware copies back: the diagnostic writes `0x1111`, `0x2222`, `0x3333`, `0x4444`, `0x5555` to mailboxes
  1 to 5 and expects exactly those values back in mailboxes 1 to 5, with `0x4000` in mailbox 0 (`diag_mbox_test`).
  Mailbox 5 (offset `0x7a`) is the response-queue pointer only after a queue exists. The driver's
  interrupt routine reads it as the chip's in-pointer and writes its own out-pointer to the same register
  (`ql_service_interrupt`). So the PROM expects `0x5555` back from mailbox 5 before queue set-up and the
  producer count afterwards: a model must keep both behaviours on that one register. Established; hardware reset behaviour of the register is unknown.
- **Register names for the queue pointers.** This page numbers registers by the chip's own layout: mailbox *n* is at `0x70 + 2n`. The
  Octane PROM's 16-bit accesses reach each register at the offset with bit 1 flipped (see the Octane bullet under bus resets), so the
  same register has two numbers:

  | Register | This page's offset | Octane PROM's offset | Use |
  |---|---|---|---|
  | mailbox 0 | `0x70` | `0x72` | command opcode and completion status |
  | mailbox 1 | `0x72` | `0x70` | first operand |
  | mailbox 4 | `0x78` | `0x7a` | request queue in-pointer, written by the driver after queuing entries |
  | mailbox 5 | `0x7a` | `0x78` | response queue in-pointer, read in the interrupt routine; the driver writes its out-pointer back to it |

  The Octane paragraph's "request pointer at `0x7a`, response pointer at `0x78`" is therefore mailbox 4 and mailbox 5, as the Linux
  driver and the IRIX standalone driver use them. Established (IRIX standalone driver, Linux `qla1280.c`).

## DMA addresses and byte order

All from the IRIX standalone driver and the PROM's disk layer, for the IP27 (SN0) build, established
for the source. The IP30 (Octane) build differs; it is listed at the end.

### Address width

- **Queues.** The IP27 driver is built with 64-bit operation (`A64_BIT_OPERATION`, `SN0_PCI_64`). It
  sets the response queue up with command `0x53` and the request queue with `0x52`, each with a 64-bit
  address: mailbox 2 bits 31:16, mailbox 3 bits 15:0, mailbox 7 bits 47:32, mailbox 6 bits 63:48
  (the high mailboxes are not zero). Queue depth is 8 entries each in the PROM.
- **Data segments.** The command entry is the 64-bit type `9` (continuation `0xa`); each segment is a low
  address word, a high address word and a length, two to a command entry and five to a continuation.
  The address comes from `get_pci64_dma_addr`: the physical address, the node's offset, the hub's
  crosstalk widget number in bits 63:60, and attribute bits `0x04` precise and `0x01` barrier in bits 59:56
  (`0x05` together). That makes every ring base and data segment `0xN5…` with `N` the widget; `0xa5000000`
  followed by the low word for node 0 is the pattern seen when a PROM runs on a model. Disk payload uses
  64-bit segments too.
- **Never below `0x4000_0000`.** The 32-bit forms the PROM sends are the diagnostic's `LOAD_RAM` and
  `DUMP_RAM` addresses, which are the buffer address with bit 31 set (`0x8000_0000 + offset`, the Bridge
  direct window; `diag_scsi_dma` first points the Bridge direct-map register at the buffer's node). No transfer address of the PROM, 32- or 64-bit, lies below `0x4000_0000`, the local
  space the Bridge leaves unswapped. The 32-bit mapped window (`0x4000_0000` and up) is not used by the
  PROM on IP27.
- The PROM sets the Bridge Device register only for window offset and I/O-versus-memory (`kl_init_pci`); the
  swap bits (13, 19 and 20) stay at their reset value, clear.

### Byte order in host memory

The model that fits the source: the DMA path presents each 32-bit word to the chip with its bytes reversed
relative to memory byte order, so the chip sees the same 32-bit value the big-endian CPU stored. Software
compensates for data, not for descriptors, whose structure is declared in the host's view.

- **Descriptors.** The structures are declared as a big-endian host sees them. The command header is
  four bytes in memory order flags, system byte, entry count, entry type; the chip's own layout has entry
  type in byte 0 (`ql_standalone.h` `entry_header`, `command_entry`). The driver never reverses an entry on
  IP27 (the per-entry `munge` calls are IP30 only). So memory holds the chip's little-endian layout with
  each aligned 32-bit word byte-reversed, and a model reads or writes whole 32-bit words as values.
- **Flags byte.** Memory offset 0 of the entry is the flags byte (chip byte 3), then the system byte, entry count
  and type. Request entries carry flags 0. The PROM prints `flags=` and `sys_def_1=` in "Invalid driver
  command issued" from the entry it just took from the **response** ring, when the type is not 3 or when
  the flags include bad header, bad payload or busy (`0x04`, `0x08`, `0x02`: `ql_service_interrupt`).
  So a printed `flags=0x3` is a flags byte in the response entry, not the request's; a good completion is
  type `3` with flags 0. The header names the bits continuation `0x01`, busy `0x02`, bad header `0x04` and bad
  payload `0x08` (IRIX source, entry flag constants), so `0x3` decodes as continuation plus busy, and the busy bit
  alone is what trips the message. It is also the entry-type number of a status entry. Inferred cause: the
  response header word was stored without the per-word reversal described above, so the type byte `3` sits at
  memory offset 0 (read as flags) and offset 3 holds the old flags byte of 0 (read as the type, not 3), and the
  driver's check fails twice. A response written with the type at offset 3 and flags 0 prints nothing. It would be
  settled by dumping the four header bytes of the printed entry: `03 xx xx 00` (type, count and system bytes in memory offsets 0 to 2, old flags at 3) confirms the unreversed word.
  What real firmware sets in a good completion beyond type 3 and zero flags is not stated by any source.
- **64-bit segment address.** The low word is at entry offset 40 and the high word at 44 for the first
  segment (the second segment starts at 52, the length word follows the high word), each a 32-bit value
  stored big-endian by the CPU. A whole-word reversal per 32-bit word gives the right address; no 8-byte reversal
  or half swap is needed (`ql_start_scsi`: `base_low_32 = address`, `base_high_32 = address >> 32`).
  Worked decode of a captured request entry from a model run (not a hardware capture): the 8 bytes at 40
  are `01 cd f0 00 | a5 00 00 00`, so low `0x01cdf000`, high `0xa5000000`, address
  `0xa5000000_01cdf000`. Reading the same bytes as little-endian words (`0x00f0cd01`, `0x000000a5`) is
  the wrong direction.
- **Status entry.** The PROM copies the response entry as a structure: completion status at 8 and SCSI
  status at 10; status flags at 12 and state flags at 14; sense length at 16 and time at 18; residual at
  20; sense data at 32 (`status_entry`). The chip's layout (completion status at `0x0a`, state flags at
  `0x0c`, status flags at `0x0e`) is that with each 32-bit word's two halves exchanged. The PROM therefore reads
  the status ring as whole 32-bit words, and a model must store each word as a unit (the paired halves
  swapped within the word) rather than writing two 16-bit fields independently by byte offset.
- **Data buffers.** Payload follows the same per-word reversal, and the software undoes it. For every
  command except READ(10) and WRITE(10) the SCSI layer reverses each 32-bit word of the buffer after the
  transfer, and before it for a host-to-device buffer (`ql_service_interrupt`, `ql_start_scsi`:
  `munge`); sense data is reversed likewise. For disk blocks the disk layer does it (`dkscstart`, `dk_rw` and
  `dk_intrend`, IP27 only): a write buffer is reversed in place before the command is queued, so the
  host bytes at DMA time are the medium's bytes with each aligned 32-bit word reversed; a read buffer is
  reversed after the transfer. A label written by the fx utility takes this path if fx writes through the
  standalone disk layer (inferred: fx itself was not read). This holds for the A64 segments the driver uses. So an INQUIRY response in an
  A64 buffer is word-value in memory at DMA time, and the PROM restores byte order itself; disk blocks
  are word-reversed in memory at DMA time as well. This is the expectation of the source (established
  for the source and for a shipped image); what a given Bridge swap setting does to the
  data is on [the Bridge page](../bridge/README.md) and the swap-control table in
  [the Bridge PCI driver notes](../../software/kernel/bridge-pci-driver-windows.md).
- **Firmware image.** Loaded by word writes, so no byte-order choice applies to the IP27 path. The IP30
  build instead copies the image with each 16-bit word stored low byte first and loads it by DMA.
- **Kernel driver.** The IRIX kernel driver instead maps its queues in the Bridge 32-bit page-map window
  and asks for word values there, and maps data segments as 64-bit with a byte-stream request
  (`ql_reset_interface`, `fill_sg_elem`). That is a different byte-order choice from the PROM's.
- **IP30 build.** 32-bit entries (types 1 and 2), segment addresses in the Bridge direct window with bit 31
  set, entries reversed in software with `munge`, firmware loaded by one DMA transfer; the Octane power-on
  SCSI test's Device register attributes include the direct-swap bit. Not covered further here.

### PCI Status expectation and what IRIX 6.5.30 requests for DMA

- **PCI Command/Status.** The single-CPU IRIX miniroot's I/O configuration-space diagnostic reads this register for each PCI device at
  reset and compares the whole 32 bits with an expected value; for this adapter it expects `0x02000000` (established; the
  diagnostic miscompares and the miniroot drops to its monitor if the Status half reads zero). That is what the diagnostic requires, not
  a measured reset word, so the hardware reset word stays unknown. The reference Octane2's two controllers read Status `0x0200` after
  firmware initialisation (established, see Identity and revision); Status bits 10:9 are a read-only DEVSEL timing field in the PCI
  specification, so a reset value of `0x0200` is inferred, and a read before any firmware runs would settle it.
- **Byte order and addressing the 6.5.30 driver asks for** (established, disassembly of the shipped IRIX 6.5.30 IP27 and IP35
  kernels). Every DMA mapping, namely firmware download, the request and response queues and each data segment, requests byte-stream
  order with 64-bit addressing; on a Bridge that sets the slot's swap bit 19, on an XBridge or PIC it sets 64-bit address bit 55 instead.
  The driver keeps each queue entry as a big-endian host structure and reverses the four bytes of every 32-bit word in software before
  it posts a request entry and after it reads a response entry, so in host memory each entry sits in the little-endian layout the public
  drivers use; data blocks pass through the same mapping with no software change. It writes no byte-order setting to the ISP and its
  PIO mappings ask for no swap, so device-register bit 13 stays clear. SGI's IRIX Device Driver Programmer's Guide defines byte stream
  as host offset k on PCI byte k and the Bridge specification's swap-set tables agree at both widths (established for the Bridge side), so
  the adapter sees host-memory order. IRIX 6.5.5 and 6.5.7 differ: queues through the translated window with word-value order (bit 20
  clear) and data through the direct window with byte stream (bit 19 set) on the same slot, so a Bridge model with one swap setting per
  slot would break one of the two. 6.5.30 no longer depends on that split.
- **Chip side.** The chip's own bus order for DMA is unknown: no ISP1040 manual is held. The part is a 32-bit PCI agent, so its data
  phases are 32-bit in any slot. A DMA correction added at the device while the Bridge also swaps would cancel against it; the two must
  move together.

### Selection timeout and bus-reset delay: what is and is not known

Marks: established means a standard, a vendor document, the IRIX source or public drivers that the IRIX source confirms state it; inferred follows from drivers that agree with no source stating it, or from a reasoned reading; unknown has no source held. The unit and the chip's reaction are separate questions from what the drivers send.

- **Selection timeout `0x0031`.** Opcode and operand words are established by three agreeing drivers (Linux `qla1280.c` lines 2281-2284,
  NetBSD `isp.c` lines 1264-1268, OpenBSD `qlw.c` lines 353-355). The chip's unit for mailbox 1 is inferred to be milliseconds (Linux, NetBSD and
  OpenBSD agree on 250 as the default and the SCSI-2 recommended selection time-out delay is 250 ms, clause 5.7.17 of ANSI X3.131-1994;
  the selection abort time is 200 microseconds). The set of accepted values is inferred from Sun's `isp(7D)` page, which lists a discrete
  set that includes 250; whether that is a firmware restriction is unknown. The chip's default when never programmed is unknown: every
  public driver and both Octane programs program it. Whether the timeout is per attempt, what happens on retry, and anything a driver
  sees between the timeout and the completion are unknown beyond the completion itself (completion status incomplete `0x0001`, got-target
  clear, status-flags timeout bit `0x0040`). Timing a model may rely on (inferred): an absent-target command completes no earlier than the
  programmed value after selection starts.
- **What the Octane software programs** (established as sent; read in full from the 6.5.30 PROM image and the IRIX 6.5.30 IP30 SCSI
  driver object). The PROM sends one `0x0031` per controller bring-up with an input count of two, so only mailbox 1 is loaded and
  mailbox 2 is never written, carrying 250 (`0x00fa`) from a built-in default. The IP30 kernel driver sends mailbox 1 for bus 0 and
  mailbox 2 for bus 1, each from a per-bus record defaulting to 250; on a one-bus part mailbox 2 holds unspecified stack contents. Both
  program retry count 0 and delay 0 with `0x0032` (the chip reading 0 as no retry is inferred). The PROM image holds two copies of an
  ISP1020 firmware image with banner "Version 02.55" and one ISP1020 self-test image "Version 01.00" (copyright 1993); the IP30 driver
  object holds ISP1020 02.55, ISP1240 08.15 and ISP1216 10.04 (banner dates 1991 to 1994). The PROM accepts device `0x1020` only, so
  the ISP1020 02.55 image is inferred to run on an Octane controller; which image each program downloads and the PROM's self-test phase are
  unknown. The PROM probes each ID with a synchronous INQUIRY polled every 500 microseconds; the command's timeout field of 200 gives a
  budget of three compared with whole seconds of its time-of-day clock, and the executor makes at most three attempts, retrying only
  completion statuses 2, 5 and 7 (a wait that runs out leaves status 2). The chip-side meaning of the timeout field is inferred.
  A 250 ms selection timeout therefore fits inside the PROM's two to three seconds, and one above that reaches the PROM as a host-side timeout.
- **Bus-reset delay `0x0018`.** Operand words are established by four agreeing drivers and the IRIX source (mailbox 1 the delay, mailbox 2 the bus; Linux
  `qla1280.c` 2553-2555, `qlogicpti.c` 464-465, NetBSD `isp.c` 4489-4495, OpenBSD `qlw.c` 391-393). QLogic's QLA1xxx hardware installation
  guide (PC0056105-00 F, 1999-08-20, PDF pp. 26-27) lists "SCSI bus reset delay" as 0 to 15 seconds, default 5, and says that after
  resetting the bus the firmware starts no SCSI activity for that many seconds; the QLA12160 guide (DC8151101-00 C, 2001, PDF p. 21) says the
  same (established for the NVRAM setting; that the mailbox value triggers the same hold is inferred, since the mailbox parameter shares its
  name and value). The command completes promptly (inferred: OpenBSD allows it 400 ms and NetBSD 100 ms yet both pass 3 s or more). No
  end-of-delay event exists among the asynchronous codes the drivers handle (`0x8001` to `0x8004`, `0x8020`, `0x8021`; inferred). Unknown:
  whether a driver-issued `0x0018` posts `0x8001`; whether a command issued during the hold is held, refused or failed (a QLogic programming manual or a bus trace of a command sent during the delay would settle it; the QEMU model holds such a command until the delay ends, which is one reading of the unknown; the hold is per bus there, and the one-bus ISP1040 makes that moot); and whether the
  firmware sends a reset completion (`0x0004`) for a command in selection or not yet started. The drivers establish only that they
  handle a reset completion. SCSI-2 recommends at most 250 ms from a hard reset until a target can answer selection (clause 5.7) and
  requires no initiator wait.
- **What the Octane software does around a bus reset** (established from the 6.5.30 PROM image and IP30 driver). The PROM sends `0x0018`
  with an input count of two, so mailbox 1 carries a delay of 1 (a built-in default) and no bus word is given; an ISP1040 has one channel.
  It does so in three routines: the configure routine of each of the two copies of the driver code, which resets one controller at its start
  and scans that controller afterwards, and the console's SCSI start-up routine, which does the same through the second copy. The mailbox
  helper polls for completion with a counted loop of up to 20 million reads, so it cannot tell a prompt completion from one that waits
  seconds; the driver copies then wait 1000 microseconds, and the console routine waits 1000 microseconds on the 12.5 MHz counter (0.96 ms).
  Controller 0 is probed at IDs 0 to 3 and every other controller at IDs 0 to 15, skipping the controller's own ID. The console routine's
  retry runs only when the PROM's `diskless` setting is absent or starts with 0 and only for controller 0, with ten attempts, and a second
  reset of controller 0 and a 500000 microsecond wait precede its first rescan; what the per-ID probe result means to that retry is
  inferred. The PROM never waits out a hold-off by design: any delay shows up as the first INQUIRY taking longer. The IRIX 6.5.30 IP30
  driver takes the delay from a kernel tunable that ships as 1 and the bus from mailbox 2; a second tunable, reset the buses at attach,
  ships as 0, so by default IRIX does not reset a bus on attach. The PROM's request ring has eight entries of 64 bytes (seven free when
  empty). The PROM's 16-bit register offsets are the page's offsets with bit 1 flipped, as on a big-endian host (mailbox 0 at `0x72`,
  mailbox 1 at `0x70`, request pointer at `0x7a`, response pointer at `0x78`).
- **Other IRIX and Linux commands.** `0x003A` (set reset-delay parameters) is issued by IRIX during adapter init before its bus scan;
  `0x0028` (get target parameters) by Linux `qla1280` once per enumerated target. The queue-depth value the driver reads is used as a
  command budget: it caps the request queue at 512, sizes the response queue at half of it with a floor of 64, and allows one outstanding
  command per three request entries (established, Linux `qla1280`). After the reset the driver requires a marker entry at the
  head of the request queue before it sends commands.
- **Bus interface registers `0x10` and `0x12`** are named flash BIOS data and address by Linux and OpenBSD; NetBSD assigns the same
  offsets to request-queue pointers it marks specific to the ISP2300. Two sources for the flash naming on this part and no contradiction,
  on weaker footing than offsets `0x00` to `0x0e`. Linux additionally puts flash BIOS read/write enable at `0x0100` and an upper-bank select
  at `0x0200` in the bus-interface control word (single source). Host commands mask parity (`0x4`), BIOS-enable (`0x9`), enable parity
  (`0xA`) and report parity error (`0xE`) are named by the sources; no hardware effect beyond acceptance is established.
- **Linux request format.** Linux selects the 64-bit request path at compile time for every 64-bit kernel, so on a mips64 target every SCSI
  command after firmware load and ring set-up is a `0x09`/`0x0A` entry pair and never a type 0 entry (established, `qla1280.c`
  and kernel DMA Kconfig).
- **Reset values.** There is no vendor reset-value table for this part (no programming manual is held, only a product brief), and the
  register page lists every reset as unknown. Software depends on the identity words, the self-clearing soft-reset bit and the mailbox
  signature, but no source states a power-on value for any register, so none is recorded as one.

## Completions and events

- A status entry keeps its completion status at offset `0x0a`, state flags at `0x0c`, status flags at
  `0x0e` and sense length at `0x12`. The entry header is four bytes. Linux and OpenBSD agree on these
  offsets.
- Completion `0x0001` is incomplete. Completion `0x0004` is a reset: a bus reset destroyed the command.
  The drivers treat it as a destroyed command. Whether the firmware sends it for a command that had not
  yet been selected is inferred, not stated.
- State flags: got-bus `0x0100`, got-target `0x0200`, got-sense `0x2000`. The got-sense bit is named by
  two drivers, and the conditions that set it are not stated.
- A command to an absent target is expected to complete incomplete with got-target clear (inferred from how
  the drivers classify it; no capture is held). Linux reports `DID_BAD_TARGET` when got-bus is set and `DID_NO_CONNECT` when it is clear,
  and NetBSD reports a selection timeout. Status flag `0x0040` is a timeout flag in both the IRIX
  and the NetBSD headers. NetBSD reads it for a transport error, not for a missing target, while IRIX's
  `ql` driver treats it as the absent-target test. Whether the firmware sets it for an absent
  target is not established (inferred, no capture); the detail, the init mailbox sequence and the
  residual rules are in [completions.md](completions.md).
- Asynchronous event `0x8001` reports a bus reset. Linux reads the bus number from bit 0 of mailbox 6.
  Whether the firmware posts this event for a reset the host requested is unknown.

## Timing context

The SCSI-2 standard, ANSI X3.131-1994, recommends 250 ms from a hard reset until a target can answer
selection. Its selection time-out delay is also 250 ms: a device should wait that long for a BSY
response before it starts the time-out procedure. The selection abort time is 200 microseconds. These
are recommendations for targets and initiators. The ISP1040's selection timeout and bus-reset delay are
the driver's requests, and this page does not treat them as measured chip behaviour.

## Which targets IRIX probes on an Octane (established)

The IRIX 6.5.7 QLogic driver, built for IP30, limits the bus scan of the **first** QLogic chip it attaches to four targets (0 to 3),
and every later chip to sixteen. The driver counts attached chips from zero and uses that counter, not a bus name, to choose the limit, and it
skips its own initiator ID during the scan (0 by default in this build). With the default host ID the first controller (the Octane's internal bus with three
drive bays) is therefore probed at IDs 1 to 3 only, and the second controller (the external connector) at IDs 1 to 15 apart from the
host ID 0. This is the reason IDs 4 to 15 are never tried on controller 0; no NVRAM variable or tuning parameter changes it. The same
IP30 driver source serves the Octane2, so the Octane2's internal controller 0 follows the same rule (the source is shared; no Octane2 trace is held,
only IRIX 6.5.13f on an Octane was traced). A disk placed at an ID of 4 or higher on controller 0 appears only after a
manual rescan of that controller, which is what an administrator sees.

## Which request format Linux uses on IP27, and where the driver sources come from

- Linux/IP27 uses the 64-bit request format (command types `0x09` and `0x0a`) unconditionally, never the type-0 pair
  (established). `qla1280.c` chooses `qla1280_64bit_start_scsi()` or `qla1280_32bit_start_scsi()` at compile time on
  `QLA_64BIT_PTR`, which follows `CONFIG_ARCH_DMA_ADDR_T_64BIT`; that option is true for every 64-bit kernel (it is
  `def_bool 64BIT || PHYS_ADDR_T_64BIT` in the generic DMA Kconfig), mips64 included, with no runtime fallback. A project
  boot of Linux on the IP27 model saw every command after chip diagnostics, firmware load and ring initialisation arrive as
  a `0x09`/`0x0a` pair and none as type 0; that is this project's own observation, not something the driver source states.
- The driver family is three lineages, not one. NetBSD's `isp` is the multiplatform driver that most ISP code descends from
  (copyrights from 1997). Linux's `qla1280` is a separate line. OpenBSD's `qlw` was written separately between 2011 and 2014.
  A source that inherits NetBSD's register definitions and agrees with it is inheritance, not corroboration; the
  behaviour here is `qlw`-sourced and the register cross-check is Linux against NetBSD.

## Interrupts

Established, from Linux `qla1280` (the ISP1040 is device `0x1020` there) and the IRIX `ql` driver's interrupt path; no manual for the part states it.

- Interface status (`0x0a`) bit 2 is the RISC interrupt (IRIX source) and bit 1 the global interrupt pending (inferred: NetBSD names it and Linux calls it the PCI interrupt; no IRIX driver reads it). A handler reads it first and does nothing when neither is set. Linux reads it twice and debounces it.
- Semaphore (`0x0c`) bit 0 says the interrupt carries a mailbox result. When set, the handler reads mailboxes 0 to 2 (and 3, 4, 6, 7 unless mailbox 0 is `0x8020`, a command completion), writes 0 to the semaphore to release the mailboxes and writes host command `0x7000` to clear the RISC interrupt. When clear, only the host command `0x7000` is written and the response ring is walked.
- Mailbox 0 values at or above `0x8000` are asynchronous events: `0x8001` bus reset, `0x8002` system error, `0x8003` request transfer error, `0x8004` response transfer error, `0x8005` request queue wake-up, `0x8006` execution timeout reset, `0x8007` bus device reset, `0x800e` bus mode change, `0x8020` command completion (mailbox 1 and 2 carry a handle). Values below `0x8000` are the completion status of a mailbox command (`0x4000` good).
- Mailbox 5 carries the response queue in-pointer on every interrupt; the driver walks its ring up to that index and writes its out-pointer back to the same register. An index at or above the ring size is ignored.
- Interrupts are enabled with bus interface control bits 1 and 2 (`0x0006`). The IRIX driver connects only PCI INTA. Its firmware-load and register-test mailbox commands wait for an interrupt, so a wiring or model fault shows as a "Mailbox timeout" message ([what a SCSI driver needs from INTA](../../platforms/ip35/origin300-head-e-option-slots.md#what-a-scsi-driver-needs-from-inta-on-this-head)).
- Unknown: the reset value of interface status, which bits other than 1 to 3 are defined (IRIX names bit 3, an SXP error interrupt, and no driver reads it), and the exact conditions that set the PCI interrupt bit. Would be settled by the vendor's programming manual (not held; the held QLogic documents are the 1996 and 1997 product data sheets, which carry no register map) or a read on a real chip.

## Errata and driver workarounds

- Linux programs the FIFO threshold into configuration register 1 for every revision except the ISP1040A (`ISP_CFG0_1040A` in configuration register 0), where it leaves the field alone; the reason is not stated. For other ISP1040 revisions Linux uses a threshold of 3 where later chips use 4.
- The IRIX standalone driver sets the burst size to 128 bytes before its RAM load and dump diagnostic as a workaround for a dump-RAM bug in the ISP1040B (see [Firmware download, checksum and RAM commands](#firmware-download-checksum-and-ram-commands)).
- The IRIX driver's firmware step checks the host command register's parity-error bit after 32 word reads, and if parity fails it resets the chip with parity checking off ([init sequence](completions.md#init-sequence)). Whether this covers a known chip fault or only a diagnostic is not stated by any source held; would be settled by the vendor's release notes for the ISP1040B/C (not held).

## Board wiring

On the Octane and Octane2 BaseIO and the Origin BaseIO-G, two ISP1040 (QL1040B) controllers sit at PCI devices 0 and 1 behind the Bridge ([BaseIO PCI placement](../baseio/README.md#pci-placement-on-a-baseio-g)); the MSCSI board has four ([MSCSI](../mscsi/README.md)). On the Origin 200 board the IRIX driver writes GPIO enable `0xb6` = 1 and data `0xb4` = 0 and waits 100 ms, and reads register `0xf6` (the SCSI differential-control pins) to learn the bus mode ([GPIO and bus-mode accesses](completions.md#bus-mode-and-gpio-register-accesses-0xf6-0xb4-0xb6)). On a Fuel head E the controller is single-function on INTA. The pin-level wiring of the interrupt on each board is not documented; see the BaseIO page's interrupt paths.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md) |
| reset values | Unknown: no held source states a reset value for any register (see "What the contract rests on"); would be settled by the vendor's programming manual (not held) or a read of every register on a real chip before firmware writes it |
| bring-up sequence | [Bring-up order of the PROM driver](#bring-up-order-of-the-prom-driver) and [the kernel driver's init sequence](completions.md#init-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA addresses and byte order](#dma-addresses-and-byte-order) |
| byte order | [Byte order in host memory](#byte-order-in-host-memory) |
| error behaviour | [Completions and events](#completions-and-events) and [completions](completions.md#what-the-driver-does-with-each-completion) |
| timing and ordering | [Timing context](#timing-context) |
| revision differences | [Identity and revision](#identity-and-revision) |
| software expectations | [Which targets IRIX probes on an Octane](#which-targets-irix-probes-on-an-octane-established) and [completions](completions.md) |
| pixel formats and arithmetic | Not applicable: a SCSI controller moves bytes and carries no pixel data |
| algorithms | [Firmware download, checksum and RAM commands](#firmware-download-checksum-and-ram-commands): the checksum command returns a plain 16-bit sum of the loaded image and the driver compares it with its own. The chip's RISC computes it; the driver sees only the result (established) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Not known

- The reset value of every register.
- Whether the firmware retries a selection by itself under a non-zero retry count, and how many attempts
  a count gives. The answer is inside the QLogic RISC firmware the drivers download, and that code is in a
  processor instruction set the repository's tools do not disassemble; it would be settled by decoding that
  image or by a SCSI bus trace of a failed selection with a non-zero count.
- Whether the firmware holds bus activity, or delays a command issued meanwhile, for the bus-reset delay
  (the unit, seconds, is what the drivers request, established for IRIX).
- The chip's selection timeout when it is never programmed.
- What the firmware does with the reset-delay opcode `0x3a` (the operand layout is from IRIX's kernel
  driver). The same route settles it: decode the downloaded firmware, or trace the bus after a reset with a
  non-zero delay.
- What header flags real firmware puts in a good response entry besides zero. The sources give only the error
  mask the PROM tests; the printed `0x3` is explained under "Flags byte" above (inferred). Settled by
  dumping response entries from a real controller or by decoding the firmware.
- The chip's own bus order for DMA. Settled by an ISP1040 manual, or by a DMA of a known pattern through a
  Bridge whose swap setting is known. The byte-lane rules for the host side belong with the Bridge pages;
  the PROM-side expectation is in "DMA addresses and byte order" above, from source, not from a shipped
  image's trace.
- Interrupt-status bits beyond the three named under [Interrupts](#interrupts) and the registers' own table.

## Cold read

Last read at 31e299e75343 on 2026-12-24: 5 gaps fixed, 6 hardware-only, 10 model approximations listed below.

- The model resets bus configuration 1, bus control, semaphore, NVRAM, host command and the mailboxes outside the 1 to 4 signature to zero; this page leaves those reset values unknown.
- The model's chip selection timeout is 250 ms until a guest programs it; the page says the chip's default is unknown.
- An absent-target answer carries bus-acquired and the 0x0040 status flag; the page leaves both unknown for the chip.
- The model completes a selection at exactly the programmed timeout, and a zero timeout answers at once; the page gives neither.
- A bus reset holds new SCSI activity for mailbox 1 seconds and posts nothing at the end; the page leaves the hold unknown.
- A command still in selection gets a reset completion when a bus reset hits; the page marks this inferred.
- Opcode 0x3a is stored and completes, and the stored delay is never applied (a bus reset holds for its own mailbox 1); the page leaves the chip's use of 0x3a unknown.
- About-firmware replies 1.0.0; the page gives no version the chip reports.
- Semaphore bit 1 is plain storage that the model never sets by itself; the page leaves its meaning unknown.
- The model answers a mailbox command within the host command write, so mailbox 0 goes straight from the opcode to the status; the page leaves unknown whether a real chip clears it in between.
