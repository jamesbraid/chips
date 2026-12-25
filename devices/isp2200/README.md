# QLogic ISP2200 Fibre Channel host adapter

The ISP2200 is QLogic's single-chip Fibre Channel host adapter, PCI vendor `0x1077`, device `0x2200`. The Origin 3000 system architecture manual draws one Fibre Channel controller on the I-brick's PCI side, with two disks behind it, and names no bus, slot or function. A public Origin 3200 inventory lists
`Fibre Channel QL2200A, 33 MHz PCI` at PCI identity `1077:2200`. That `QL2200A` label is a software report, not a
silicon marking.

The ISP2200 is a single chip with an on-chip RISC processor that runs downloaded firmware, a Fibre Channel protocol
manager with a 1 Gbit/s transceiver, and a PCI bus-master DMA engine. The host talks to the firmware through 24 16-bit
mailboxes for commands and through two rings in host memory for SCSI I/O. The board family also carries a 128 KiB flash
BIOS ROM that is separate from the chip.

The register contract, the constants and the grade of each item are in [devices/isp2200/registers.md](registers.md),
generated from [devices/isp2200/registers.toml](registers.toml). This page says what the contract rests on, how the drivers
use the chip, and what is unknown.

## What the contract rests on

No QLogic programming manual for the ISP2200 or ISP2200A is held. The only public chip document found is a short
QLogic data sheet, 83220-580-00 B. The research that preceded this page found it omits the register map and the
mailbox commands, and this page does not use it. Everything below comes from three public driver trees and two board
documents:

- the Linux `qla2xxx` driver, pinned at `db2ddb871435`;
- the OpenBSD SGI `qla` driver, pinned at `2df91d80c104`;
- the NetBSD `isp` driver, pinned at `07004b2a9dac`;
- the QLogic QLA2200 board family installation guide, FC0151103-00 D (2000), which gives board RAM and NVRAM sizes
  and the interrupt line but no programming detail.

Those are software expectations. A value two drivers agree on is graded established here, and that means the drivers
agree and work against real adapters. `registers.toml` and `registers.md` call the same two-driver agreement `established`; that is their local scale for driver agreement, so a row they grade established is established on this page, and neither is a manual or a measurement. It does not prove the reset value, the timing, or any behaviour the drivers
never exercise. A value one driver uses is inferred.

## Sources and examined revisions

Line numbers quoted on this page are into these pinned files.

| Source | Revision and files | Used for |
|---|---|---|
| Linux `qla2xxx`, public GPL driver | `db2ddb87143519e20a95aa36c60b36107b736a58`; `drivers/scsi/qla2xxx/{qla_def.h,qla_dsd.h,qla_init.c,qla_mbx.c,qla_iocb.c,qla_isr.c,qla_os.c}`, `include/linux/pci_ids.h` | register struct, mailbox commands, ICB and entry layouts, interrupt path |
| OpenBSD SGI public branch | `2df91d80c104636deeef8124252ddd5951b55fbf` (`sgi-is-alive-at-7.9`); `sys/dev/pci/qla_pci.c`, `sys/dev/ic/{qla.c,qlareg.h,qlavar.h}` | second attach path, NVRAM read, reset sequence, request and response handling |
| NetBSD `isp`, public driver | `07004b2a9dac23a1cdd33b76dc45b65be56c6f1f`; `sys/dev/ic/{ispreg.h,ispmbox.h,ispvar.h,isp.c}`, `sys/dev/pci/isp_pci.c` | third opinion on registers, HCCR, ICB options and mailbox masks |
| Linux `qlogicfc`, older public driver | `linux-mips` branch `linux-2.4`, version `8ef7d46c94d54ae907217463caf30ad4de88211b`; `drivers/scsi/qlogicfc.c` | reset sequence and mailbox write pattern of a fourth consumer (HCCR wait of `qlogicfc.c:2113-2160`, reset at `1825-1830`) |
| QLogic, *Hardware Installation Guide for the QLA2200 Board Family*, `FC0151103-00 D`, 28 April 2000 | SGI part number `860-0228-001`, SHA-256 `872cca66f9f2c1e37f78e7a8265ef4fbf87fb49ce6d309b7446076d6cb4a1e2f`; printed pp. 1-1, 2-6, A-3, A-5, B-1 (PDF pp. 5, 12, 19, 21, 25) | what the chip is (p. B-1), board RAM, NVRAM and flash BIOS sizes (p. B-1), interrupt line A (p. 2-6), the "Drivers Load RISC Code" setting (pp. A-3, A-5). A board guide, not a programming reference |
| PCI ID list | snapshot dated 2026-10-01, SHA-256 `4f020f031d1f2d011b2a656a191519a056cb9744229551aed2cf7f90dfc2e18a`; vendor `1077`, device `2200` | marketing name only |
| SGI, *Origin 3000 System Architecture*, `108-0240-002` | printed pp. 2-28 and 2-29 (Figure 2-23) | the I-brick block diagram shows one Fibre Channel controller on the PCI side and two Fibre Channel disks; no register content |
| Public Origin 3200 hardware inventory | `hinv -mv` listing of a real Origin 3200, posted 2010-06-18 | the `Fibre Channel QL2200A, 33 MHz PCI` label, `1077:2200`, reported slot 1 |
| QLogic ISP2200 data sheet | `83220-580-00 B` | not used: it omits the register map and the mailbox commands |

Two other SGI part numbers turned up in searches and are not sources: `860-0224-001` is the Mylex *Global Array
Manager Client Software v3.00* manual (P/N 771961-08), not a QLogic document, and `860-0229-001` is QLogic's *Software
Installation Guide for the QLA2200 Board Family* (`FC0153302-00 D`), which has no register or mailbox content.

No firmware array, firmware image or confidential specification was read. Driver code that names a firmware array or
file by symbol was read; the payloads were not.

## Identity and the register window

The part identifies as `1077:2200`. All three public drivers match on vendor and device only. NetBSD reads the PCI revision byte for every part, stores it and prints it in its attach banner, but branches on it only for the ISP2100 and the 2300 family, so no public driver uses it to tell an ISP2200 apart; Linux and OpenBSD do not read it for this part. IRIX 6.5.30's driver reads the revision from PCI configuration (IP35 `qlfc.a`, `qlfc_setup_pci`: a one-byte read of offset 8, stored as a halfword in the adapter record) and never uses it: no load of that field appears anywhere in the archive (established, static search of the disassembly). The revision byte and the class code of the fitted part are unknown. Fibre Channel class `0x0c04` is the natural value, and no source states it. The pci.ids entry for `1077:0002` names a retail QLA2200 board. The I-brick card's subsystem IDs are not known. 
(Established for the driver behaviour; unknown for the values. A PCI configuration capture from the same board, or a QLogic PCI datasheet, would settle them.)

BAR0 is an I/O-space BAR and BAR1 a memory-space BAR. The drivers read the same window through either. Linux uses
memory only, OpenBSD tries memory and then I/O, so both must decode the same registers. The window is `0x100` bytes.
The drivers access it as 16-bit registers, little-endian on the bus. Whether the chip accepts 8-bit or 32-bit
accesses is unknown.

Bus mastering matters. The drivers enable it in the PCI command register, and the adapter's DMA depends on that bit.
The expansion ROM BAR exists, and the drivers clear its enable bit. The board guide describes a 128 KiB flash BIOS
ROM on the board, which is not the chip.

## Registers

The table in the generated page lists each register with its offset, width, access and grade. In prose:

- **Control and status (`0x06`).** Writing bit 0 starts a soft reset, and the adapter clears it when the reset
  ends. Bits 5 and 4 select the bank behind the banked window at `0x80` to `0xBF`. The drivers leave it at the RISC
  bank. The other values select a frame buffer and two FPM diagnostic banks, as the table below shows (established: OpenBSD `qlareg.h:74-77`, NetBSD `ispreg.h:204-207` and Linux `qla_init.c:3159` and `3173` agree).
  OpenBSD writes an FPM bank during its reset sequence.
- **Interrupt control (`0x08`).** The drivers write `0x8008` to enable and `0` to disable. Bit 15 is the global
  enable and bit 3 the RISC interrupt enable.
- **Interrupt status (`0x0A`).** Bit 3 is the RISC interrupt pending. Bit 15 is also a pending bit. OpenBSD tests it
  before it reads the response ring. Linux does not.
- **Semaphore (`0x0C`).** Bit 0 is the lock. The adapter sets it when a mailbox result or an asynchronous event waits
  for the host, and the host releases it by writing 0. Bit 1 is named "status" by NetBSD. No driver reads it.
- **NVRAM (`0x0E`).** A bit-banged serial EEPROM port: clock, chip select, data into the EEPROM and data out of it,
  on bits 0 to 3. See the NVRAM section below.
- **Mailboxes 0 to 7 (`0x10` to `0x1E`).** Sixteen-bit mailboxes, two bytes apart. Mailbox 0 carries the command
  number in and the status out. Mailboxes 1 to 3 carry operands and results. Mailbox 4 is the request-queue pointer
  and mailbox 5 the response-queue pointer. A write to mailbox 4 or 5 does not ring the doorbell, and a command
  does not start from it. Linux and OpenBSD both write mailbox 4 as a producer index with no doorbell.
- **Mailboxes 8 to 23 (`0xE0` to `0xFE`).** The count of 24 is stated by two drivers. Only Linux gives where the
  upper sixteen sit, so the placement is inferred. Linux writes all 24 mailboxes on every command, putting zero in the
  ones the command does not use.
- **Host command and control (`0xC0`).** A write carries a command in bits 15 to 12. A read returns status: bit 7 is
  the host interrupt set (command pending), bit 5 the RISC paused, and bit 6 the RISC held in reset. NetBSD names bit
  6 "reset in progress". Whether it clears by itself when a soft reset ends is unknown.

CSR bits 5:4 choose the bank behind the window at `0x80` to `0xBF`:

| CSR bits 5:4 | CSR value | Bank |
|---|---|---|
| 0 | `0x00` | RISC registers (the drivers leave it here) |
| 1 | `0x10` | frame buffer registers |
| 2 | `0x20` | FPM 0 registers |
| 3 | `0x30` | FPM 1 registers |

Linux does not describe offsets `0x20` to `0x94`. NetBSD writes DMA-engine reset values to `0x20`, `0x40` and `0x60` right after a soft reset. NetBSD's mailbox table also places mailboxes 8 to 11 at `0x20` onward. On a 2200 it writes one of them, mailbox 10 (`0x24`), only when the firmware reports the attribute NetBSD takes to mean 2K logins (`0x0100`, which its own comment calls a guess). The flash address and data words at the start of the window and the GPIO words at `0xCC` and `0xCE` are named by the drivers and are out of scope for the host interface.

Banked registers at `0x80` to `0xBF` are diagnostic or timing registers and are not described here.

## Reset and RISC control

The drivers start a soft reset by writing CSR bit 0, then poll the bit until it clears. Linux's chip-diagnostic path bounds that poll at about
six million iterations of 5 µs, and its reset path at 30,000 iterations of 100 µs (below). No consumer needs a particular duration. Linux and OpenBSD both do this, and NetBSD
does the same from its own reset routine.

After the poll, each driver writes the HCCR reset command and then releases the RISC:

- Linux's chip-diagnostic path writes reset then release back to back. Its reset path writes reset, clears the semaphore, then releases.
- OpenBSD writes reset, clears the semaphore, writes `0x4000`, then releases the RISC.
- NetBSD writes reset, clears the semaphore, writes `0x4001`, then releases.

The older Linux `qlogicfc` driver writes HCCR reset 100 µs after the soft reset without polling anything.

All three drivers write HCCR pause before they start the soft reset (Linux `qla_init.c:3145`, OpenBSD `qla.c:484`, NetBSD
`isp.c:243`; established). Linux has two reset paths with different shapes.

- `qla2x00_reset_chip` (`qla_init.c:3120` onward) first turns off bus mastering, writes HCCR pause and polls HCCR bit 5 up
  to 30,000 times at 100 µs (2200 and 2300). On the 2200 it then selects the FPM bank (CSR `0x20`), writes `0x100` to
  FPM diagnostic `0x96`, selects the frame-buffer bank (CSR `0x10`), writes `0xA000` to frame-buffer command `0xB8`,
  selects the RISC bank, writes HCCR reset and release, clears the RISC and host interrupt latches (`0x7000`,
  `0x6000`), writes CSR bit 0 and waits 20 µs. It polls CSR bit 0 until clear, up to 30,000 times at 100 µs, writes HCCR
  reset, clears the semaphore, releases, and polls mailbox 0 until it stops reading `0x0004`, again up to 30,000 times at
  100 µs. It then re-enables bus mastering and writes `0x4001`.
- `qla2x00_chip_diag` (`qla_init.c:3579` onward) writes CSR bit 0, waits 20 µs, polls CSR bit 0 up to 6,000,000 times at
  5 µs, writes HCCR reset then release back to back, and polls mailbox 0 until it stops reading `0x0004`, up to
  6,000,000 times at 5 µs.

OpenBSD polls CSR bit 0 up to 1000 times at 100 µs. No consumer needs a particular duration; these are the drivers'
timeouts, not chip timings.

HCCR commands, from the drivers:

| Command | Meaning | Grade |
|---|---|---|
| `0x0` | no-op | established |
| `0x1` | reset the RISC: held in reset, mailboxes show busy | established |
| `0x2` | pause the RISC | established |
| `0x3` | release the RISC: leave reset or pause and boot | established |
| `0x4` (`0x4000` or `0x4001`) | parity-related; drivers write `0x4001`, and OpenBSD `0x4000` between reset and release | established (drivers write it); the effect is unknown |
| `0x5` | set host interrupt: the doorbell that hands one mailbox command to the firmware | established |
| `0x6` | clear host interrupt | established |
| `0x7` | clear RISC interrupt: clears the latch that a mailbox result or response raised | established |

Some sources name the `0x4000` and `0x4001` words "single step" and "mask parity", and the drivers' names do not
agree. None of those names is confirmed by a manual. The meaning of each word is unknown, and no driver depends on a
result from it.

The command field has more values than the table shows. Names are from the drivers; no consumer relies on them, and what
the chip does with them is unknown (established that the words exist).

| Word | Command | Named by |
|---|---|---|
| `0x8000` | change breakpoint enables | NetBSD |
| `0x9000` | write BIOS (disable) | NetBSD |
| `0xA000` | write parity enable | NetBSD, OpenBSD, Linux (`HCCR_ENABLE_PARITY`) |
| `0xE000` | generate parity error | NetBSD, OpenBSD |
| `0xF000` | set test mode | NetBSD |

While the RISC is held in reset, mailbox 0 reads `0x0004`. After a release, Linux and NetBSD poll mailbox 0 until it stops reading that value. OpenBSD reads mailboxes 1 to 3 at attach, before any reset, and issues only a RISC release if they do not show the product ID below. That fits a part that comes out of power-on running its ROM with the ID in the mailboxes, but it is not a statement about what a reset leaves. Whether the RISC keeps downloaded code or runs anything after a soft reset is unknown: the default path of each driver reloads the firmware after its reset.

### Product ID and reset mailboxes

Linux and NetBSD read mailboxes 1 to 3 after a reset; OpenBSD reads them at attach, before any reset. These are the values they check:

- mailbox 1: `0x4953`, which reads as `IS`;
- mailbox 2: `0x5020`, which reads as `P ` (OpenBSD requires it; Linux also accepts zero);
- mailbox 3: `0x2020`, two spaces.

Mailbox 7 reads `0x0004` after reset. Linux takes that as the QLA2200A RISC ROM version and limits firmware transfers to 128 bytes. No other driver reads it, so whether the fitted part is a 2200A is unknown. No driver tests mailboxes 4 to 6 or 8 to 23 after reset, so their values there are unknown; Linux records mailbox 4 as product-ID word 3 without testing it.

## Mailbox commands

The host writes the input mailboxes in ascending order, mailbox 0 first, then writes HCCR `0x5` to hand the command
to the firmware. The firmware runs it, writes the outputs, sets mailbox 0 to a status, sets the semaphore lock and
raises the RISC interrupt.

Status values in mailbox 0 (established): `0x4000` complete, `0x4001` invalid command, `0x4002` host interface error
(a DMA failed), `0x4003` test failed, `0x4005` command error, `0x4006` parameter error. The sources name these but do
not say which malformed input returns which value.

The commands the drivers send, with grades:

| Opcode | Command | Grade |
|---|---|---|
| `0x0000` | no-op, used as a liveness check | established |
| `0x0001` | load RAM with a 32-bit host address (NetBSD name; no driver sends it) | inferred |
| `0x0002` | execute firmware at a RAM address | established |
| `0x0003` | dump RAM to host memory (NetBSD name) | inferred |
| `0x0004` | write one RAM word: mailbox 1 address, mailbox 2 data | established |
| `0x0005` | read one RAM word (NetBSD only) | inferred |
| `0x0006` | mailbox register test: echo mailboxes 1 to 7 (Linux) | inferred |
| `0x0007` | verify checksum | established |
| `0x0008` | about firmware: version in mailboxes 1 to 3, attributes in mailbox 6 | established |
| `0x0009` | load RAM by DMA, in chunks (Linux only) | inferred |
| `0x000B` | load RAM by DMA, as `0x0009`, with RAM address bits 31 to 16 in mailbox 8 (Linux only) | inferred |
| `0x001F` | firmware status; OpenBSD reads the outstanding-command maximum from mailbox 2 | inferred |
| `0x0028` | get firmware options (Linux, before init) | inferred |
| `0x0038` | set firmware options in mailboxes 1 to 3 (OpenBSD and Linux) | established |
| `0x0060` | initialize firmware from the initialization control block | established |

The drivers also send Fibre Channel commands (loop ID, port database, login, name server, link status and others) that
belong to the Fibre Channel service, not to the host interface. This page decodes only the subset whose operands are given under [Operands and replies of the loop commands](#operands-and-replies-of-the-loop-commands) and the shipped-binary evidence below.

### Fibre Channel and recovery commands the drivers send

The opcodes below are named by the pinned drivers (a name in two or three drivers is established, one driver is inferred). Operands and replies are decoded for the commands named under [Operands and replies of the loop commands](#operands-and-replies-of-the-loop-commands), and for the IRIX ones under the shipped-binary evidence.

| Opcode | Command | Named by |
|---|---|---|
| `0x10`, `0x11` | initialize request queue, initialize response queue (the parallel-SCSI queue setup) | NetBSD, OpenBSD name them; OpenBSD never sends them (Linux uses `0x10` for something else) |
| `0x14` | stop firmware | Linux, NetBSD, OpenBSD |
| `0x15` | abort IOCB | Linux, NetBSD, OpenBSD |
| `0x16` | abort device (ID and LUN) | Linux, NetBSD, OpenBSD |
| `0x17` | abort target (ID) | Linux, NetBSD, OpenBSD |
| `0x18` | reset | Linux, NetBSD, OpenBSD |
| `0x20` | get adapter loop ID | Linux, OpenBSD, NetBSD |
| `0x22` | get retry count and delay | Linux, NetBSD |
| `0x29` | get port queue parameters (NetBSD: device queue parameters) | NetBSD (IRIX sends it) |
| `0x32` | set retry count (NetBSD), set firmware timeouts (Linux) | NetBSD, Linux |
| `0x40` | loop port bypass | Linux |
| `0x41` | loop port enable | Linux |
| `0x42` | get resource counts | Linux, NetBSD |
| `0x47` | enhanced get port database (with login) | Linux, NetBSD, OpenBSD |
| `0x52` | reset link error status | Linux (IRIX sends it) |
| `0x62` | initiate LIP | Linux, NetBSD, OpenBSD |
| `0x63` | get FC-AL position map | Linux, NetBSD, OpenBSD |
| `0x64` | get port database | Linux, NetBSD, OpenBSD |
| `0x69` | get firmware state | Linux, NetBSD, OpenBSD |
| `0x6A` | get port name | Linux, NetBSD, OpenBSD |
| `0x6B` | get link status | Linux, NetBSD, OpenBSD |
| `0x6C` | LIP reset | Linux, NetBSD, OpenBSD |
| `0x6E` | send simple name server command | Linux, NetBSD, OpenBSD |
| `0x6F` | login fabric port | Linux, NetBSD, OpenBSD |
| `0x71` | logout fabric port | Linux, NetBSD, OpenBSD |
| `0x72` | LIP with full login | Linux, NetBSD |
| `0x74` | login loop port | Linux, OpenBSD |
| `0x75` | get port and node name list | Linux, OpenBSD |
| `0x7C` | get port ID list | Linux |
| `0x7E` | LUN reset | Linux, NetBSD, OpenBSD |

`0x40` and `0x41` mean something else in NetBSD, which defines them for its parallel-SCSI parts, and NetBSD uses `0x52` as the 64-bit request-queue initialization on those parts. Linux names `0x47` a different command on later chips (D-Port diagnostics); on this part the Fibre Channel meaning above is the one the three drivers share. The abort and reset commands are the error-recovery commands; their operands were not read for this page. Linux calls Get Resource Counts (`0x42`) after Execute and ignores a failure, as the page already says.

### Operands and replies of the loop commands

Established unless marked: Linux `qla2xxx`, OpenBSD `qla` and NetBSD `isp` as pinned above, plus the Linux register of firmware
state codes. None of this is a firmware document, and what real firmware returns beyond what a driver tests is unknown.

- **Loop IDs.** `0x00` to `0x7D` are local loop ports (Linux's last local loop ID is `0x7D`). `0x7E` is the fabric loop port, `0x7F` the
  fabric controller, `0x80` the simple name server (NetBSD names the same `0x80`) and `0x81` upward fabric ports; Linux's last ID on a
  2200 is `0xFE`. The 2200 commands carry the ID in the high byte of mailbox 1.
- **Get adapter loop ID (`0x20`).** Input is mailbox 0 only. Reply: mailbox 1 the adapter's own loop ID, mailbox 2 the AL_PA in the low
  byte and the area in the high byte, mailbox 3 the domain in the low byte, mailbox 6 the topology, mailbox 7 the switch capabilities
  (Linux; NetBSD reads mailboxes 1, 2, 3 and 6). Topology codes (OpenBSD): 0 loop (NL_Port), 1 FL_Port, 2 N_Port, 3 F_Port, 4 N_Port
  with no target. Not ready: Linux treats status `0x4005` (command error) with mailbox 1 equal to `7` as "loop is in a transition
  state" and tries again later, so that pair is the not-ready answer. Inferred: one consumer, and no source says firmware returns it.
- **Loop ID and AL_PA.** NetBSD derives a loop ID from an AL_PA with a fixed 127-entry table (`alpa_map`, NetBSD `isp.c`, established): index 0 is AL_PA `0xef`, then `0xe8`, `0xe4`, `0xe2`, `0xe1`, `0xe0`, `0xdc`, `0xda` and so on in descending order of the
  126 AL_PA values a loop can assign, with `0x01` at index `0x7d` and `0x00` at index `0x7e`, the fabric loop port. Linux, which asks the
  adapter instead, never tabulates it. That the firmware numbers loop IDs by the same table is inferred from NetBSD using it to correct
  a returned loop ID.
- **Get FC-AL position map (`0x63`).** Input: DMA address in mailboxes 2, 3, 6 and 7 (the usual split). The reply is a 128-byte buffer
  whose first byte is the number of entries that follow, one AL_PA byte each; Linux reads only that count and the buffer (Linux
  `qla2x00_get_fcal_position_map`; IRIX and the PROM send the command and parse the reply, not decoded here). Mailbox 1 is requested
  back and unused by Linux. Inferred, one decoded consumer; what real firmware puts in the buffer for a loop of one port is unknown.
- **Get port name (`0x6a`).** Input: mailbox 1 with the loop ID in the high byte and the option in the low byte, 0 for the port name and 1
  for the node name (NetBSD; Linux passes its option the same way). Reply: the eight name bytes in mailboxes 2, 3, 6 and 7, two bytes to
  a mailbox. The drivers disagree on the byte order inside a mailbox: Linux takes the high byte of each mailbox first, and NetBSD, for
  the parts before the 24xx, takes the low byte first. Which is right for this part is unknown; a read of the command for a port whose
  name is known (for example the adapter's own, from the NVRAM) would settle it.
- **Get port and node name list (`0x75`).** Input: mailbox 1 options (OpenBSD sets `0x08`, include initiators, and adds `0x02`, return
  every loop ID, when it wants fabric ports) and a DMA address in mailboxes 2, 3, 6 and 7. Reply: mailbox 1 the byte count, and in the
  buffer one packed 10-byte entry per port, an 8-byte port name and a 16-bit loop ID (OpenBSD; NetBSD's table only gives the mailbox
  masks). Inferred, one consumer. The byte order of the name within the entry is not stated by any source, and the option bits' meanings
  are OpenBSD's own comments.
- **Get port ID list (`0x7c`).** Linux only. Input: a DMA address (see Firmware download for the split Linux uses here). Reply: mailbox 1
  the entry count; each entry is 4 bytes on the ISP2100 and ISP2200, AL_PA, area, domain and an 8-bit loop ID (Linux `gid_list_info`, which
  widens it to 6 bytes for the 23xx and 8 for the 24xx). Inferred, one driver.
- **Get retry count and delay (`0x22`).** Mailbox 1 is the retry count and mailbox 2 the retry delay; IRIX copies both back unchanged
  into `0x32` (see the IRIX paragraph below). Mailbox 3 is read only by Linux, which calls it a time "in 100 ms" units, halves it to a
  Fibre Channel R_A_TOV and divides by ten for seconds; it keeps its own larger retry and timeout values over these. Inferred (one
  driver); the unit and the halving are Linux's reading, and nothing says what real firmware returns. NetBSD's table reads mailboxes 0
  to 2 only.
- **Set firmware options (`0x38`).** Mailboxes 1 to 3 in, mailbox 0 out; Linux also sends mailbox 12 as zero ("undocumented, but used"
  in its own comment) and mailboxes 10 and 11 on this class of part. Mailbox 1 bits that both Linux and OpenBSD name: bit 0 asynchronous
  event on LIP F8, **bit 1 asynchronous event on every LIP reset (`0x8013`)**, bit 7 on loop initialisation error, bit 11 on login
  reject. OpenBSD sends `0x0883` (those four) with mailboxes 2 and 3 zero after INIT FIRMWARE and aborts attach if it fails. Mailbox 3
  bit 0 enables emergency IOCBs and bit 1 the random-error event (Linux and OpenBSD). Whether the firmware posts `0x8013` without
  bit 1 set is unknown; the drivers set it whenever they want the event.
- **Get firmware state (`0x69`).** Reply in mailbox 1: 0 configuration wait, 1 wait for AL_PA, 2 wait for login, 3 ready, 4 loss of
  sync, 5 error, 6 reinitialise, 7 non-participating (Linux and NetBSD list the same eight values). Linux reads only mailbox 1 on this
  part. The PROM and IRIX send it too; the order the states follow during loop initialisation is unknown.
- **Get port database (`0x64`).** Input: mailbox 1 loop ID in the high byte, 64-bit host address in mailboxes 2, 3, 6 and 7. The
  entry is 128 bytes (Linux); the three drivers agree on this layout, little-endian except the names and PRLI words:

  | Offset | Size | Field |
  |---|---|---|
  | 2 | 1 | master state; 6 means logged in (Linux, NetBSD) |
  | 3 | 1 | slave state; Linux accepts either of the two states being 6 |
  | 4 | 4 | hard address word: Linux names byte 6 the hard address and bytes 4, 5 and 7 reserved; OpenBSD and NetBSD name the four bytes as one field. Three drivers declare it and none reads it, so the hard address is byte 6 by Linux's naming and the same four bytes in the other two |
  | 8 | 4 | port ID: byte 8 domain, byte 9 unused, byte 10 AL_PA, byte 11 area (Linux and NetBSD agree; OpenBSD reads two 16-bit words at 8 and 10) |
  | 12 | 8 | node name, big-endian byte array |
  | 20 | 8 | port name, big-endian byte array |
  | 76, 78 | 2, 2 | PRLI service parameter words 0 and 3, big-endian; bit 4 of the first byte of word 3 (byte 78) is the target role (Linux `BIT_4`, OpenBSD `0x0010` in a little-endian word) |
  | 80 | 2 | loop ID |

  The rest of the entry (throttle, counts, queue pointers, sequence tracking) is named by the drivers and read by none on this part.
- **LIP reset (`0x6C`).** Linux sends mailbox 1 `0xFF00` (loop ID `0xFF` in the high byte: every port), mailbox 2 the loop reset delay
  and mailbox 3 zero; NetBSD's table takes mailboxes 0 to 3 and returns mailbox 0 only. The delay's unit is not stated (Linux passes
  its own tunable). That a single loop ID in the high byte resets only that port is not shown by any driver here.
- **LUN reset (`0x7E`).** Linux sends mailbox 1 the loop ID in the high byte, mailbox 2 the LUN and mailbox 3 zero, reads mailbox 0 only,
  and follows it with a marker entry for that ID and LUN. NetBSD sends the same operands from its task-management path (inputs
  mailboxes 0 to 3, output mailbox 0) and also issues a marker; OpenBSD only defines the opcode. Whether the firmware itself cancels
  commands outstanding to that LUN, or leaves it to the marker, is unknown.

## Firmware download

A driver downloads RISC code into RAM before it runs it. OpenBSD and NetBSD write the image one word at a time with
the write-RAM-word command, then verify and execute. Linux sends chunks by DMA. The RISC code starts at RAM word
`0x1000`, which both Linux and OpenBSD agree on. Word 3 of an image is its length in words, and all three loaders read
it there.

The verify command returns the checksum in mailbox 1. The drivers treat a zero sum over the length as a match. Execute
answers with a status. Linux and OpenBSD check it. NetBSD does not check it on this part.

Before execution the RISC answers the load commands: no-op, the register test, the RAM loads and dump, the word read and write, verify, execute and about firmware. The drivers send most of these to load the image. Which other commands it accepts before execution is unknown.

DMA addresses in mailbox commands use one split. Mailbox 2 holds address bits 31:16, mailbox 3 bits 15:0, mailbox 6 bits
63:48 and mailbox 7 bits 47:32. Linux, OpenBSD and NetBSD all send the INIT FIRMWARE address this way (established), and IRIX 6.5.30 uses it for get link status. The load-RAM-by-DMA command puts the RAM word address in
mailbox 1 and the word count in mailbox 4 beside the same split; only Linux sends it on this part, so its operand layout
is inferred. Word counts are counts of 16-bit words and RAM addresses are word addresses. The DMA data is a run of 16-bit
words. Linux's Get ID List on a part like this one splits the address differently (mailbox 1 bits 31:16, mailbox 2 bits
15:0, mailbox 3 bits 63:48, mailbox 6 bits 47:32; inferred, one driver), so the split is per command, not a property of
the chip.

## Initialization control block

INIT FIRMWARE takes the address of a 96-byte, little-endian control block in host memory. Its first byte is the
version, which the drivers set to 1. The block carries the firmware options, the maximum frame payload, the IOCB
allocation and the execution throttle. It also carries the retry count and delay, the port and node names, the hard
address and the login timeout. It holds the request and response queue lengths and their 64-bit base addresses.
Queue lengths are 16-bit entry counts. The two base addresses are 64-bit little-endian.

The drivers send different input masks with INIT FIRMWARE. Linux sends mailbox 1 as zero, OpenBSD sends mailboxes 4 and 5 as zero, and NetBSD's mask differs again. The address goes in mailboxes 2, 3, 6 and 7 in all three.

The firmware options word (offset 2) has these bits, the same in Linux and NetBSD (OpenBSD names the same bits except bit 12):

| Bit | Meaning | Bit | Meaning |
|---|---|---|---|
| 0 | hard loop ID | 8 | PDB change notify |
| 1 | fairness | 9 | non-participating LIP |
| 2 | full duplex | 10 | descending loop ID search |
| 3 | fast post | 11 | acquire loop ID in LIPA |
| 4 | target mode | 12 | stop port queue on full status |
| 5 | disable initiator mode | 13 | full login after LIP |
| 6 | ADISC | 14 | node name option (both WWNs) |
| 7 | target inquiry data | 15 | extended ICB |

The extra firmware options word (offset 64):

| Bit | Meaning |
|---|---|
| low bits | timer-operation (reduced-interrupt) mode: 0 off, 1 to 4 reduced-interrupt variants, 5 ZIO. NetBSD's mask is three bits and Linux clears four before setting its mode, so the width is unknown |
| 6:4 | topology preference: 0 loop only, 1 point-to-point only, 2 loop then point-to-point, 3 point-to-point then loop |
| 7 | do not play on hard-address failure (NetBSD `NO_PLAY`; Linux "Enable Non part on LIHA failure") |
| 8 | class 2 |
| 9 | class 2 with ACK0 |
| 12 | FC tape enable |
| 13 | FC confirm |
| 14 | command queuing in target mode (FC tape) |
| 15 | no logout on link down |

The special options word (offset 68) has bit names in Linux (read transfer-ready, soft ID only, FCP response payload,
out-of-order handling, LED mode and others) that NetBSD does not give; they are not decoded here.

Reading of the stock PROM's options word (`0x6502`, from the stock PROM's initialisation control block under the 64-bit data path paragraph of the shipped-binary evidence; arithmetic on the table above, inferred): bit 1
(fairness), bit 8 (PDB change notify), bit 10 (descending loop ID search), bit 13 (full login after LIP) and bit 14
(node name option) are set. Fast post (bit 3), hard loop ID (bit 0) and the extended ICB bit (bit 15) are clear.

OpenBSD fills the block from its NVRAM image when the image is valid. With no valid image it uses the defaults it copied
from the `isp(4)` driver (`qla.c:586`): retry count 3, retry delay 5, execution throttle 16, IOCB allocation 256, frame payload 1024 and firmware
options fairness, PDB change notify, hard loop ID and full duplex (`0x0107`). It then sets the extended
ICB bit and clears fast post (`qla.c:617-618`). These values are what the page's no-image comparison
with Linux refers to.

## Request and response rings

Entries are 64 bytes. The host writes request entries and the adapter writes response entries. The queues' pointers
live in mailboxes: request-in is written to mailbox 4 and request-out read from it, response-out is written to mailbox
5 and response-in read from it. Reads of those pointers return the adapter's value. OpenBSD reads them as single
values on the 2200 and notes that the 2100 needs two reads.

Two things about the pointer registers are shown by the driver code and not by a manual:

- Linux and OpenBSD both write mailbox 4 with no doorbell, as a producer update.
- Linux writes all 24 mailboxes on every command, so mailbox 4 is written as zero inside a command as well.
- Linux's `qla2x00_config_rings` writes 0 to all four ring pointer names (on the 2200 they resolve to two registers: request in and request out are both mailbox 4, response in and response out both mailbox 5) before every INIT FIRMWARE, with no doorbell. On the firmware-load path this follows the soft reset, so no queue is initialized yet. When the NVRAM host parameters have bit 4 set on a 2100 or 2200, Linux skips both the soft reset and the download if the code already in RAM verifies, so the same writes would land on initialized queues; what they do there is unknown.
- A command whose result includes mailbox 4 or 5 overlaps the queue-pointer registers. Linux's About Firmware reads mailboxes 0 to 6 back, so it asks for both. Before INIT FIRMWARE the two mailboxes are plain storage (Linux's register test writes `0x55AA` and `0xA5A5` to mailboxes 4 and 5 and reads them back before any queue exists). What a read of either returns between a command's result and the next queue update is unknown.

Whether a pointer write that lands between a mailbox 0 write and the doorbell is taken as a pointer or as a command
input, and what each outcome does, is unknown. OpenBSD can write a pointer in that window on one CPU, because its mailbox command takes no lock around the mailbox writes and the doorbell, so an interrupt that writes response-out can arrive between them. Linux holds one lock across the mailbox write and the doorbell, and its pointer writes take the same lock, so it cannot produce that window.

The response ring is detected two ways. OpenBSD reads response-in and consumes entries up to it. Linux ignores
response-in on this part. It walks the ring until it finds an entry whose last four bytes are the signature
`0xDEADDEAD`, which Linux writes into each entry after it processes it. A sense payload that ends in that signature is
missed by Linux, which is a Linux limitation.

### Command entry

Request type `0x19` is the command entry for 64-bit segment addresses (established in `registers.md`, which is the same two-driver agreement). The layout the drivers agree on
for the fields they use:

| Offset | Size | Field |
|---|---|---|
| 0 | 1 | entry type |
| 1 | 1 | entry count: this entry plus its continuations |
| 2 | 1 | system-defined or sequence byte |
| 3 | 1 | entry status flags (zero on a request) |
| 4 | 4 | handle, returned unchanged in the status entry |
| 8 | 2 | target field (layout depends on the firmware attributes) |
| 10 | 2 | LUN field |
| 12 | 2 | control flags: head of queue, ordered, simple tag, data read, data write |
| 16 | 2 | timeout in seconds; zero for the default |
| 18 | 2 | segment count |
| 20 | 16 | CDB |
| 36 | 4 | total byte count |
| 40 | 24 | two 12-byte segments: 64-bit address, 32-bit length |

Continuations (`0x0A` for 64-bit segments, `0x02` for 32-bit) carry the remaining segments and have no handle. The entry count tells the adapter how many slots a command uses, so it must not dispatch a continuation as a command. The continuation types and the command types `0x11` (32-bit segments) and `0x15` (a pointer to a segment list, OpenBSD only) are each inferred from one driver. The target and LUN layouts differ by driver: Linux puts the target in byte 9, the high byte of the field at offset 8, and OpenBSD
packs target and LUN one of two ways depending on a firmware attribute. Which form a real firmware uses is unknown.

The drivers post a marker entry (`0x04`) after a LIP, reset or abort. No driver expects a response entry for it, which is inferred.

### Status entry

Response type `0x03` is the status entry (established). It carries the handle from the request, the SCSI status in
its low byte, a completion code, state and status flags, a response-info length, a sense length, the residual count,
and up to 32 bytes of sense data in the entry. Status bit 8 says response info is valid, bit 9 sense is valid, bit 10
residual over, bit 11 residual under.

The completion codes are in [devices/isp2200/registers.md](registers.md). The ones the drivers name are complete,
incomplete, DMA error, transport error, reset, aborted, timeout, data overrun, data underrun, queue full, port
unavailable, port logged out, port configuration changed and port busy. The meaning of the state and status flag bits
is unknown. A status continuation (`0x10`) carries sense data beyond the first 32 bytes. Linux and OpenBSD disagree on
its capacity.

Response entries have a flags byte with error bits: busy, invalid entry type, invalid parameter, invalid count,
invalid order and a request-queue DMA error. The drivers name the bits. No source says which malformed request sets
which bit.

## Semaphore and interrupts

Linux and OpenBSD classify an interrupt the same way (established). The RISC raises the interrupt, and the host reads
the semaphore:

1. If the lock bit is set, a mailbox result or an asynchronous event is waiting. Linux clears the RISC interrupt with HCCR
   `0x7` and reads HCCR back, reads mailbox 0 and then the rest, and last writes 0 to the semaphore and reads it back to
   release it (`qla_isr.c:388-415`). It classifies by mailbox 0: codes `0x4000` to `0x7FFF` are command completions
   (`qla_isr.c:394`) and `0x8000` to `0xBFFF` are asynchronous events (`qla_isr.c:397`). Linux is the only driver that
   tests the upper bounds, so `0x7FFF` and `0xBFFF` are inferred. OpenBSD tests only bit 14 of mailbox 0 (`0x4000` set:
   completion, clear: event), and NetBSD also starts the event range at `0x8000`.
2. If the lock bit is clear, it is a response-ring interrupt. Linux walks the ring until the signature entry, writes the
   response-out pointer, and then writes HCCR `0x7` to clear the RISC interrupt; on its next pass round the handler loop
   it stops if the RISC interrupt bit of the interrupt status is clear (`qla_isr.c:385-419`). OpenBSD reads response-in
   first, consumes entries, writes response-out, then clears. A response entry written after Linux's walk but before the
   `0x7` write would have its interrupt cleared with it and sit unread until another interrupt arrives (read from the
   handler, not observed on a part).

The semaphore is a hand-off. While the lock is set the firmware should not overwrite the outgoing mailboxes. The
drivers release it last. Linux's mailbox branch clears the interrupt before it releases the lock, so, reading that handler, a response entry that set the interrupt inside that window would lose its interrupt. Whether the real part posts response entries while the
interrupt is set is unknown.

NetBSD says the response-in pointer must be read before the RISC interrupt is cleared, and it rechecks the semaphore
and mailbox 0 when a RISC interrupt arrives with no ring progress. Those are driver precautions, not hardware
statements.

No source states how the two enables and the latch combine into the interrupt line. The drivers set both enables and read the latch, and that is all that is settled.

Asynchronous events are delivered like mailbox results: the adapter writes mailboxes 0 to 3 and sets the lock. The
codes the drivers name are the reset (`0x8001`), the loop-down and loop-up pair (`0x8012` and `0x8011`), the LIP
(`0x8010`), the port database change (`0x8014`) and the RSCN (`0x8015`).

## NVRAM

The board has a 256-byte serial EEPROM. Linux and OpenBSD read it bit by bit through the NVRAM register. For each
16-bit word, the reading side does this:

1. Clock out eleven command bits, most significant first: a start bit, the read opcode `10`, then the eight address
   bits.
2. Clock in sixteen data bits, reading the data-from-EEPROM bit on each clock.
3. Deselect.

The word is stored little-endian: byte `2i` is the low byte of word `i`. OpenBSD adds an offset of `0x80` words per
port. The image begins with the bytes `ISP `, has a version of at least 1, and sums to zero over its 256 bytes. If the image
fails validation OpenBSD prints "nvram corrupt" when no name came from elsewhere, uses its built-in default port name and
control block values, and leaves the node name zero. Linux uses default parameters. (OpenBSD prints the line only when the port
or node name is still zero after the read, `qla.c:2479-2480`; with a valid image it takes the port name from bytes 18 to 25
and the node name from bytes 30 to 37 unless firmware already supplied them, `qla.c:490-494`; the default port name is
`0x400000007F000003`, `qlavar.h:21`.)

Offsets below are the running sum of the field widths in Linux's `nvram_t` and OpenBSD's `struct qla_nvram`, which list the
same fields in the same order and total 256 bytes (established for the layout; the shipped IRIX and PROM drivers
read only the port name and the checksum, so bytes 250 to 253 are read by no driver here, inferred).

The image has this layout (Linux and OpenBSD agree; offsets in bytes, multi-byte values little-endian except the names):

| Offset | Size | Field |
|---|---|---|
| 0 | 4 | id, the bytes `ISP ` |
| 4 | 1 | NVRAM version, at least 1 |
| 5 | 1 | reserved |
| 6 | 1 | parameter block version |
| 7 | 1 | reserved |
| 8 | 2 | firmware options (as the ICB word at offset 2) |
| 10 | 2 | maximum frame payload |
| 12 | 2 | maximum IOCB allocation |
| 14 | 2 | execution throttle |
| 16 | 1 | retry count |
| 17 | 1 | retry delay |
| 18 | 8 | port name, big-endian |
| 26 | 2 | hard address |
| 28 | 1 | inquiry data |
| 29 | 1 | login timeout |
| 30 | 8 | node name, big-endian |
| 38 | 2 | extra firmware options |
| 40 | 1 | response accumulation timer |
| 41 | 1 | interrupt delay timer |
| 42 | 2 | special options |
| 44 | 22 | reserved |
| 66 | 4 | serial link options |
| 70 | 2 | host parameters (bit 4 of the low byte: disable RISC code load in Linux) |
| 72 | 8 | boot node name |
| 80 | 1 | boot LUN |
| 81 | 1 | reset delay |
| 82 | 1 | port-down retry count |
| 83 | 1 | boot ID |
| 84 | 2 | maximum LUNs per target |
| 86 | 8 | fcode boot port name |
| 94 | 8 | alternate port name |
| 102 | 8 | alternate node name |
| 110 | 1 | EFI parameters |
| 111 | 1 | link-down timeout |
| 112 | 16 | adapter ID |
| 128 | 70 | seven alternate boot entries, each an 8-byte node name and a 2-byte LUN |
| 198 | 2 | reserved |
| 200 | 16 | model number |
| 216 | 16 | OEM-specific |
| 232 | 2 | adapter features |
| 234 | 16 | reserved |
| 250 | 2 | ISP2200 subsystem vendor ID |
| 252 | 2 | ISP2200 subsystem device ID |
| 254 | 1 | reserved |
| 255 | 1 | checksum, chosen so the 256 bytes sum to 0 modulo 256 |

When the image validates, OpenBSD copies the firmware options, frame payload, IOCB allocation, execution throttle, retry
count and delay, hard address, inquiry data, login timeout, extra firmware options and special options into the control
block (`qla.c:573-584`). The shipped PROM and IRIX drivers read bytes 18 to 25 and the checksum only.

The drivers read 128 words, 256 bytes, which is the NVRAM size the board guide gives. The eight-bit address field of the read command can address 256 words, which fits a 93C66-class part of 512 bytes read in 16-bit mode, but no part list was read, so the part's size and class are inferred from the command format alone and the board guide's 256 bytes may be only the part of it the drivers use. Whether a real part drives a dummy zero before the first data bit is unknown; it would be settled by the EEPROM's datasheet once its part number is known (the 93C66 family drives one in its read cycle), or by a logic-analyser capture of the NVRAM data line during a read.

The contents of the I-brick card's own NVRAM are unknown. No public source records them.

### What IRIX's Fibre Channel driver does with it

Read from `qlfc.o` (member of `qlfc.a` in the IRIX 6.5.30 IP35 kernel objects, sha256 prefix `1036068d`); the driver's own
function names are used. Established for what the code does, unless marked.

- **Register access.** The NVRAM port is touched as a halfword at `0x0c` (read in `read_nvram`, `nv_write` and `nv_deselect`;
  established), which is the public offset `0x0e` with bit 1 flipped. That every register the shipped drivers name sits at the chip
  offset with bit 1 flipped is established (see the register-offset paragraph under the shipped-binary evidence). Why, a halfword swap
  inside each 32-bit lane of a big-endian host's window as for the SCSI adapter driver's offsets (see
  [PIC facts](../pic/facts-outside-census.md)), is inferred.
- **Reading it** (`read_nvram`, `nvram_rd`). One word is an 11-bit command (`0x600` OR the word index: start bit, read opcode `10`,
  eight address bits), then 16 clocks sampling register bit 3, with writes of 2 and 3 as the clock and select pattern. `nvram_rd`
  reads 128 words (256 bytes) into the controller record. Where the device id read from the controller is `0x2312` and the PCI
  function is 1, the word index starts at 128 (the second port's half); the ISP2200 reads from word 0.
- **Validity.** The 256 bytes must sum to 0 modulo 256, else the driver logs a message and returns 2; a store whose words are all zero
  returns 3 with another message.
- **Port name.** `qlfc_nvram_config` takes the eight bytes at image offsets 18 to 25 as the port name. If byte 20 is not 0, byte 21
  is not `0xe0` or byte 22 is not `0x8b` (QLogic's OUI `00-e0-8b`), or byte 19 is `0xff`, it logs a configuration message and keeps
  going; otherwise it sets a flag in the controller record. The name is also copied, with its top nibble cleared, into two further
  fields. Nothing in this path stops the attach.
- **Mailbox commands the driver sends** (command word in mailbox 0 is the fifth argument of the common send routine, inferred from
  the helper's shape; the constants and the sending functions are read). Hex, with the driver's function: `0x15` abort IOCB, `0x16` abort
  LUN, `0x20` get controller loop id, `0x22` get retry count and `0x32` set it (both in `qlfc_reset_interface`), `0x29` get port queue
  parameters, `0x39` set port queue parameters, `0x40` loop port bypass, `0x41` loop port enable, `0x52` reset controller link status,
  `0x5d` get HBA port speed, `0x60` initialize firmware, `0x62` do LIP, `0x63` get position map (DMA reply), `0x64` get port
  database (DMA reply), `0x69` get firmware state, `0x6a` get port name or node name, `0x6b` get link status (32-byte DMA reply),
  `0x6c` LIP reset target, `0x6e` and `0x7d` name-server and link-service sends (DMA command and reply), `0x6f` login fabric port,
  `0x71` logout fabric port, `0x72` LIP with login, `0x74` login loop port, plus `0x02` execute, `0x06` register test, `0x07` verify
  checksum and `0x09` load RAM by DMA in the firmware loader. The names of the sending functions are the only meaning given here:
  inferred for each command's reply layout, which the driver parses but this page does not decode. What real firmware returns for
  `0x29`, `0x32`, `0x52` and `0x6b` is **unknown**: no capture exists. `0x4001` is a status the firmware returns in mailbox 0 (invalid
  command), not a command.
- **`0x39` and its seven call sites.** `qlfc_set_port_queue_parameters` loads mailbox 1 with the loop id shifted left 8 and sends
  nothing in the higher mailboxes. It has seven call sites (two in `qlfc_target_set_awol_pending`, one in `qlfc_login_fabric_ports`, one in
  each of `qlfc_demon_target_awol_recovery_fabric` and `qlfc_demon_process_scn`, two in `qlfc_probe_bus`). The eight instructions
  after each call do not use the return value, so a model may answer it with any status. Whether a later check reads the
  stored result was not followed (unknown).

## DMA and byte order

The adapter is a PCI bus master. It reads the control block, request entries, descriptor lists, data segments and
firmware, and writes response entries, status and data. Bus-master enable controls all of it. pci.ids gives the marketing name QLA2200 64-bit Fibre Channel Adapter, but no public source states the width of the card's data phases or how the board wires them. The placement of
bytes inside a data phase is a board matter, not a chip one.

Linux chooses the 32-bit or the 64-bit command builder from the DMA mask it gets, not from the PCI identity.

## Board and topology

The Origin 3000 system architecture manual places one Fibre Channel controller on the I-brick's PCI side, with two
disks behind it. It does not name the slot, the interrupt route or the bridge's byte placement for that controller.
Those are in the I-brick contract, not here.

The QLA2200 board family has 128 KiB of RAM and 256 bytes of NVRAM, and uses interrupt line A on a PC slot. The
installation guide is about PC boards, so those figures describe the family, not the I-brick card. The I-brick card's RAM extent is unknown, and a read of its RAM or its board documentation would settle it; the family's figure is 64K 16-bit words.

## Byte order

Established, from the three public drivers. The register window is 16-bit little-endian registers. Every 16-, 32- and 64-bit field of the initialization control block and of request and response entries is little-endian, and segment addresses in the 64-bit entry forms are 64-bit little-endian. Port and node names in the control block and the port database are byte arrays, written in wire order and marked big-endian by Linux. The adapter reads and writes host memory as a PCI bus master, so the host bridge's windows and swap rules apply; the chip's own placement of bytes inside a data phase is a board matter and is not stated by any source. IRIX's driver reaches a register at the public offset with bit 1 flipped (NVRAM at `0x0c` for `0x0e`; established as a fact about the driver's constants), the halfword-lane view of a big-endian host ([NVRAM read path](#what-irixs-fibre-channel-driver-does-with-it); the lane cause is inferred).

## Revision differences

- Mailbox 7 reads `0x0004` after reset on the QLA2200A; Linux takes that as the RISC ROM version and limits firmware transfers to 128 bytes. No other driver reads it. Whether the fitted I-brick part is a 2200A is unknown; reading mailbox 7 after a reset on an I-brick would settle it.
- The IRIX driver treats the ISP2200 and the ISP2312 differently when it reads NVRAM (the second port of a 2312 starts at word 128; the ISP2200 reads from word 0), so the NVRAM layout in this page is the ISP2200's.
- The PCI revision byte is not read by any driver for this part and is unknown.

## Errata and driver workarounds

- Linux limits firmware loads to 128-byte DMA chunks on the 2200A (see above); this is the only chip-revision-specific workaround the three drivers apply to the ISP2200.
- Linux ignores response-in on this part and walks the ring to the `0xDEADDEAD` signature it writes into each processed entry, so a sense payload that ends in that word is missed. That is a Linux limitation, not a chip fault.
- OpenBSD's mailbox command holds no lock between its mailbox writes and the doorbell, so its interrupt path can write response-out between them; the chip's reaction is unknown (see [Request and response rings](#request-and-response-rings)).
- No vendor errata sheet is held. Unknown: any silicon fault the drivers work around without comment. Would be settled by the QLogic ISP2200A errata sheet or release notes (not held; the Library has only the short data sheet).

## Shipped-binary and stock-PROM evidence, and consumer disagreements

Ratings: the shipped drivers are read from disassembly (established where two sources agree), model-run observations are
guest behaviour and not hardware. No QLogic firmware interface document is held; scoped searches of `origami-docs`, `techpubs`, `irix-mirrors`,
`irix-artifacts` and `irix-extracts` (2026-10-31) for the interface, the commands by name and number and the chip found only project research.
That is a scoped negative, not a Library-wide one.

**Register offsets in the shipped drivers.** The shipped drivers use the chip offsets XOR 2; interrupt control `0x08`, interrupt status `0x0a`, semaphore `0x0c`, NVRAM `0x0e`, mailbox 0 at `0x10` and HCCR at `0xc0` all come out of the
same XOR in both shipped drivers (established: the constants as read, each register identified by the function the driver gives it; the NVRAM access was re-read in the IRIX object). The reason, that the bus window swaps the halves of each 32-bit
word, is inferred: no document states it. The offsets on this page are chip offsets.

**HCCR bit 7 and `0x6000`.** The stock Origin 3000 PROM polls bit 7 of HCCR for clear without ever writing `0x6000` (1000 reads of `0x0080` before each
of three diagnostics in a traced model run), and Linux `qlogicfc` also waits only for bit 7 to clear (`qlogicfc.c:2113-2160`). So the drivers expect bit 7
to clear when the firmware takes the command (inferred from two consumers, not measured). Unknown: what a real part does with a `0x6000` write, and whether
the clearing is by pickup or by a timer; would be settled by HCCR reads following `0x5000` on a part with an idle and with a busy firmware. HCCR `0x4000`
and `0x4001` mean different things to the three public drivers (Linux writes `0x4001`, disable parity pause, on every chip reset except the 2100; OpenBSD
writes `0x4000`, mask parity, between RISC reset and release; NetBSD calls `0x4000` single step and writes `0x4001` on the 2200 in the same place); the others
(`0xa000`, `0xe000`, `0x8000`, `0x9000`, `0xf000`: parity, parity error, breakpoint, BIOS, test mode) exist but no consumer relies on them.

**Soft reset as IRIX expects it (established; register trace of a model run).** IRIX 6.5.30 writes `0x0004` to offsets `0x40`, `0x60` and `0x20`
(NetBSD's DMA-engine control registers), writes CSR bit 0, then reads HCCR up to 50 times waiting for bit 6 to clear, with no HCCR write first. If bit 6
stays set it retries the sequence once and abandons the adapter before its first mailbox command; if it reads 0 it reads mailbox 0 (`0x10`) and then goes on to HCCR reset and release,
firmware download and attach (the mailbox 0 read is **inferred**: the QEMU manual page `qlogic-isp2200` reports it from its reading of the IRIX 6.5.30 driver, which was not repeated here; what the read is for is unknown). This shows what the driver expects, not what the part does. Two public hints point the same way (inferred): NetBSD names bit 6
"reset in progress" (`ispreg.h:781`) and Linux comments "Wait for RISC to recover from reset" (`qla_init.c:3210`). IRIX attaches real QL2200A boards, so a part
whose bit 6 held until a release would not attach (the attaching releases using the same poll is itself inferred). What the RISC and mailboxes show once the bit
clears is unknown, because every consumer resets and releases next. OpenBSD reads mailboxes 1 to 3 at attach before any reset and issues only a RISC release if
they do not read `ISP   ` (`qla.c:475-481`), consistent with power-on running ROM code with the image present. IRIX's mailbox write while a result is posted
lost a loop-up event to its own get-firmware-state write on the model; whether incoming and outgoing mailboxes are separate registers, what a read returns right
after a host write with no result posted, and after a result the host wrote over is unknown; would be settled by a register capture that writes a mailbox while an
event is posted and reads it before and after the release.

**Stock PROM use of RAM load and dump (inferred).** The stock PROM issues Load RAM 32-bit (`0x0001`) with m1 `0x1000` and m4 `0x7000` (28,672 words), then a
DMA self-test that loads and dumps m1 `0x7f00`, 64 words, to the same host address. No public driver uses either on this card, so the layout (m1 RAM address,
m2 and m3 host address, m4 count, little-endian words) is inferred from NetBSD's names and masks (`0x00df` for dump, m0 to m4, m6, m7). Unknown: the error order,
and whether the ROM honours m6 and m7.

**64-bit data path (inferred).** The Fibre Channel card is a 64-bit PCI device in a 64-bit (REQ64#) slot on the I-brick. The stock PROM's initialisation control
block parses correctly (version 1, rings 16 and 16, options `0x6502`, frame `0x0800`, IOCB allocation `0x0100`, ring bases `0xa1000000031bc900` and
`0xa1000000031bce80`) when the card sees an eight-byte reversal of the memory image, and wrongly (halves of each doubleword exchanged) under a 32-bit-phase word
reversal. The slot wiring has no held document and the bridge specification was not used. Unknown whether real silicon places 64-bit-address reads with the bridge
swap bit clear this way; the data-phase width and byte placement in the I-brick slot are unresolved.

**NVRAM port and read sequence (established for the bit sequence: both shipped drivers and Linux agree; the shipped drivers reach the port at `0x0c`, the chip's `0x0e` under the bit-1 flip above).** Register `0x0e`: bit 0 serial clock, bit 1 chip select, bit 2 data into
the EEPROM, bit 3 data out of the EEPROM; neither shipped driver sets or polls bits 14 or 15. Per 16-bit word (the shipped drivers pause 50 microseconds before each
register write, which is not part of the contract): eleven command bits most significant first of `0x600 | A` (start bit 1, read opcode `10`, address bits A7 to A0),
each bit D written as `(D << 2) | 2`, `(D << 2) | 3`, `(D << 2) | 2`; then sixteen data bits, most significant first, each as write 3, read the register and take
bit 3, write 2; then deselect (write 0). Both shipped drivers read words 0 to 127 on this part (IRIX starts at word 128 only for the later device id `0x2312`,
function 1). A word is stored little-endian (the PROM stores the halfword big-endian and swaps the eight name bytes it uses, with the same result). The part is a
microwire EEPROM of which the drivers read the first 256 bytes (93C66 class inferred from the eight address bits; see NVRAM). Unknown: whether a real part drives a dummy zero before the first data bit; settled by the EEPROM part's datasheet or a logic-analyser capture of the data line.

**Image layout and what each driver checks.** Bytes 0 to 3 `ISP ` and byte 4 version at least 1 (Linux only); bytes 18 to 25 the port name, big-endian (PROM, IRIX,
Linux); bytes 250 to 253 the subsystem vendor and device (nobody here reads them; inferred from Linux's structure); byte 255 the checksum (IRIX and Linux as part of
the zero sum). The name bytes are n0 to n7 from offset 18. The PROM requires n0 to be `0x20` or `0x21` and n2 to n4 to be `00 E0 8B` (QLogic's company id) and does
not check the sum or `ISP `. IRIX 6.5.30 requires the 256-byte sum to be zero (a nonzero sum prints a checksum-error line and an all-zero image an invalid-data line),
requires n2 to n4 to be `00 E0 8B`, and requires n1 not to be `0xff` and n5 to n7 not all `0xff` (a serial-number-not-initialised line); it checks neither `ISP ` nor
the version, reads only the device id, command register and revision from PCI configuration (and writes cache line size and latency timer) and claims vendor `0x1077`
with device `0x2200`, `0x2300` or `0x2312`, so no particular subsystem ids are needed. The "made by QLogic" and "supported by SGI" lines come from that one company-id
test. An erased EEPROM (all `0xffff`) passes IRIX's checksum and then fails the name checks; an all-zero image fails the invalid-data test and the name checks. Neither
driver stops on a bad name: IRIX keeps the name it read (zero for a blank image), repeats the check at each firmware load until it passes and attaches anyway; the PROM
prints "NVRAM portname is invalid." and keeps a built-in default name `20 00 00 E0 8B 00 00` plus a byte from the adapter's index, copying all eight bytes (n1 and
n5 to n7 unchecked but used) when the name passes. A zero name could break fabric login on a real loop (inferred). Which driver prints which line: the PROM 6.210
driver, a compressed executable in the payload, carries "NVRAM portname is invalid." and the "Invalid mailbox command: 0x4001" string; the IRIX driver carries the
"card not made by QLogic NOR SUPPORTED BY SGI." string and the invalid-command string. The number printed on that last line is the mailbox 0 status returned, not the
command. The PROM identifies the card by PCI id `0x22001077` (device in the high half) in its slot scan.

**Mailbox commands the PROM sends, and the four only IRIX sends.** The PROM's driver sends `0x02`, `0x04`, `0x20`, `0x60`, `0x63`, `0x69` and `0x6a` through its
helpers; it never sends `0x29`, `0x32`, `0x52` or `0x6b` (direct calls only; an indirect call or any command sent by its parallel-SCSI paths or diagnostics would not
appear, unknown). IRIX treats a mailbox 0 value in `0x4000` to `0x7fff` as a completion and prints a line only for `0x4001` (established). `0x29` (get port queue
parameters): m1 = loop id in the high byte; reads m2 maximum queue depth and m3 execution throttle, later written back by `0x39`; on a driver-detected failure it
substitutes 256 and 255; a failed completion is detected only in the path where the driver sleeps for the interrupt, while the polled path returns success whatever m0
says, so answering `0x4001` could make IRIX store depth and throttle 0 (which path discovery uses was not determined). `0x32` (set retry parameters; NetBSD "set retry
count", Linux "set firmware timeouts"): m1 = retry count and m2 = retry delay from the `0x22` reply, m3 = `0x28`, m6 = `0x28`, m4 = m5 = m7 = 0; sent at the end of an
interface reset only if `0x22` completed; result discarded; the meaning of m3 and m6 is unknown. `0x52` (reset link error counters; Linux "reset link error status"):
m0 only, sent once at attach after initialisation succeeds, result ignored; whether it needs the loop up is unknown. `0x6b` (get link status): m1 = loop id in the high
byte, DMA address m2 = bits 31:16, m3 = 15:0, m6 = 63:48, m7 = 47:32, 32-byte reply of eight little-endian words byte-swapped by the driver, six decoded: link failures
at byte offset 0, loss of synchronisation 4, loss of signal 8, primitive sequence errors 12, invalid transmission words 16, invalid CRCs 20 (field names rest on Linux's
structure, which also reads a seventh, LIPs, at offset 24 that IRIX copies but does not decode); sent by IRIX's periodic statistics thread and its administration ioctls.
Unknown: the reply for a loop id with no logged-in port and whether real firmware writes bytes 24 to 31.

**Set port queue parameters (`0x39`; IRIX 6.5.30 I-brick, disassembly).** IRIX writes m0 = `0x0039` and m1 = loop id in the high byte (low byte 0) and does not write m2
to m7: the send code drops the stored depth and throttle the routine passes (established), so the adapter sees whatever the registers held, probably its own `0x29` reply
values (inferred; whether real firmware keeps unwritten mailbox registers across commands is unknown). All seven send sites ignore the result: after a bus probe that
succeeded at `0x29` (two sites), after fabric-port login (three), when an absent target is brought back (one) and on a state-change notification (one). A refusal changes one
printed line per send and nothing else. The probe-time send happens only when `0x29` succeeded and a one-byte attribute from cached SCSI information is zero (inferred to mean
untagged). In the bus probe the driver first sets the port's stored throttle to 1 (a throttle of 1 matches an untagged device, inferred) and then sends `0x39`. The driver's record of depth and throttle is filled before the send, from the `0x29` reply (or 256 and 255 when `0x29` fails), and the `0x39` routine only reads it. NetBSD's table lists `0x39` with inputs m0 to m3 and outputs m0 to m2 and uses it on SCSI parts with m1 = channel, target and LUN, m2 depth, m3 throttle; Linux's
`qla1280` does likewise; no public Fibre Channel driver sends it and Linux's Fibre Channel driver and OpenBSD define no such mailbox command. A completion below `0x4000` or
above `0x7fff` that is not an event code prints an "unexpected status" line and the command never completes (the polled wait gives up after about 10 s). Unknown: the real
status for a present port, an absent port and out-of-range depth or throttle. The PROM's use of `0x39`: the seven commands found through its helpers do not include it, so it is inferred not to send it; a direct call or an indirect path would not appear in that search, and a scan of the unpacked PROM 6.210 payload for every mailbox-send call site would settle it.

**Differences between the three public consumers.** Linux writes zero into m4 and m5 on every command and does producer writes without a doorbell; OpenBSD writes m4 = m5 = 0
as INIT_FIRMWARE inputs and writes all four pointers 0 in its soft reset; NetBSD writes all four pointers 0 right after the release (`isp.c:642-645`). Initialise-firmware input
masks are `0x00CF` (Linux, m1 = 0), `0x00FD` (OpenBSD, m4 = m5 = 0) and `0x00CD` (NetBSD); execute-firmware inputs are m1 only (Linux), m1 and m2 (OpenBSD) and `0x000F` (NetBSD);
verify-checksum returns the sum in m1 (Linux), reads every mailbox afterwards (OpenBSD, in-mask `0x0003`) and has in and out masks `0x0007` (NetBSD). Product-id word 2 reads `0x0000`
or `0x5020` (Linux), `0x5020` (OpenBSD, which requires it). Mailbox 8 to 23 sit at `0xe0` to `0xfe` in Linux and are unused by OpenBSD. Registers at `0x20`, `0x40` and `0x60` are not
described by Linux. The flash bank bit in CSR is bit 3 in Linux and bit 2 in NetBSD. Sense capacity of status continuation is 60 bytes (Linux) and 44 (OpenBSD). Response detection is the
signature at byte 60 (Linux) or the response-in pointer (OpenBSD, NetBSD). Linux requests RIO (mode 4); OpenBSD copies NVRAM options when the image's additional options leave the bits clear.
Linux's no-image fallback differs from OpenBSD's: firmware options `0xA006` against `0x0107`, additional options `0x3020` against 0, retry count and delay 8 and 1 against 3 and 5, link-down
timeout 60 against 0, port-down retry count 8 against 0, reset delay 5 against 0, the full-login LIP bit set against clear, maximum LUNs 8 against 0 (Linux then ORs further bits and forces the
2200 response-accumulation bits). Linux's loop-up handler selects 1 Gbit/s without reading a speed field (`qla_isr.c:1462-1466`). Class code is not specified and no consumer branches on it
(Fibre Channel class `0x0c04` is the natural value). Linux's default firmware transfer size for the 2100 and 2200 is `0x1FFFF` bytes (`qla_mbx.c:1145`). The port database layout is under the loop-command operands above.

**Asynchronous event codes (Linux `qla_def.h:1151-1195`, OpenBSD `qlareg.h`).** `0x8001` reset, `0x8002` system error, `0x8003` and `0x8004` request or response transfer error,
`0x8005` request queue wake-up, `0x8010` LIP occurred, `0x8011` loop up, `0x8012` loop down, `0x8013` LIP reset, `0x8014` port database change, `0x8015` RSCN, `0x8016` LIP F8, `0x8017` loop
initialisation error, `0x8018` login reject, `0x8020` fast-post completion, `0x8030` point to point, `0x8031` to `0x8035` RIO completions of one to five handles, `0x8036` change in connection mode,
`0x8040` RIO or ZIO queue update, `0x8042` completion of two 32-bit handles, `0x8048` and `0x8049` (Linux: discarded random frame and rejected FCP command; OpenBSD: random error and queue
full). Linux reads m0 to m3 in the interrupt and some handlers read m6 and m7. Mailbox test patterns: the mailbox-register test writes m4 = `0x55AA` and m5 = `0xA5A5` and reads them back.

## Register-window and PCI details from the public drivers

All of this is established from the pinned Linux, OpenBSD and NetBSD drivers unless marked.

- **PCI command register.** NetBSD sets bus master, memory-write-invalidate, parity and SERR enables. OpenBSD sets invalidate, parity and SERR, plus cache line size `0x10` and latency timer `0x80`; its comment says the firmware manual calls for enabling bus master and disabling it during reset. Linux calls its generic enable. The firmware manual that comment cites is not held. No driver reads a power-management capability on this part (unknown whether the chip has one).
- **Offsets `0x00` to `0x04`.** `0x00` is the flash BIOS address and `0x02` the flash BIOS data word (Linux `flash_address`, NetBSD `BIU2100_FLASH_ADDR` and `_DATA`); `0x04` is unused. Unlike the SCSI parts this is not a chip ID.
- **CSR flash bits.** Linux names bit 1 flash enable and bit 3 upper-64K flash bank; NetBSD names bit 1 enable and bit 2 upper bank. The bank bit is therefore unknown.
- **Interrupt control and status bits on the 2100 layout (inferred, NetBSD only).** Interrupt control: bit 15 global
  enable, bit 5 FPM, bit 4 frame buffer, bit 3 RISC, bit 2 command DMA, bit 1 receive DMA, bit 0 transmit DMA. Interrupt
  status has the same bit positions as pending flags (bit 15 global pending, bit 3 RISC pending). The 2200 drivers set
  and read only bits 15 and 3. No consumer sets the others on the 2200, and it is unknown whether they do anything.
- **Banked window `0x80` to `0xBF`.** The only entries any consumer names are FPM diagnostic `0x96`, RISC hardware config `0xA0`, processor control `0xA4`, memory timing `0xB0` (NetBSD writes `0x1212` to it during reset) and frame-buffer command `0xB8`. All are manufacturer diagnostic or timing registers.
- **GPIO.** `0xCC` data and `0xCE` enable carry board LED bits `0x00C0` (Linux and OpenBSD name them; inferred).
- **Gap `0x20` to `0x94`.** Linux has 59 reserved words after mailbox 7. NetBSD's mailbox table puts mailboxes 8 to 11 at `0x20` onward, and on this part writes mailbox 10 only if the firmware attributes have bit `0x0100` (its guess at 2K logins). Its reset path writes the DMA-engine control registers that resolve to `0x20`, `0x40` and `0x60`.
- **Not the 2300 layout.** Linux's 2300 map puts queue registers and 32 mailboxes at other offsets; NetBSD labels `0x10` as the request-in register "specific to the 2300". On the 2200, `0x10` to `0x16` are mailboxes 0 to 3. Linux's comment calls mailbox 23 (`0xFE`) a probe register; the total window is exactly `0x100` bytes (checked by compiling Linux's field list).
- **Soft reset side effects.** The drivers rewrite the interrupt control, interrupt status, semaphore and NVRAM port after a soft reset and none reads them first, so their post-reset values are unknown: the drivers' writes give no value. Every consumer re-initializes the queues after a reset, so a later INIT FIRMWARE must work from scratch (established).
- **Self-test codes.** Linux names mailbox 0 values `0` "firmware alive", `1` "checksum error" and `4` busy (`qla_def.h` lines 1130-1132). Where `0` and `1` appear is unknown. Mailbox 4 after reset is recorded by Linux as product-ID word 3 and never tested.
- **HCCR read bits.** NetBSD names bit 6 "reset in progress"; OpenBSD names bit 4 "RISC external"; its meaning is unknown. Linux treats a paused status seen during an interrupt as a fault and resets the RISC. OpenBSD's comment on writing `0x4000` between reset and release is "from isp(4)".
- **Debounced reads.** Linux debounces mailbox 4 and 5 reads when a command asks for them back. OpenBSD reads queue pointers twice until two reads agree only on the 2100 (`qla_read_queue_2100`) and prints "queue ptr unstable" only on that path. No driver shows an unstable 2200 read.
- **Ring-full rule.** Linux treats the request ring as full when fewer than `entries + 2` slots are free (`qla_iocb.c` lines 380-388); OpenBSD never reads request-out and keeps outstanding commands below the ring length. Neither states the hardware rule.
- **A 2200 interrupt quirk.** OpenBSD records that a mailbox completion can raise the RISC interrupt with the semaphore bit clear and the response-in pointer unmoved ("seems to happen a lot on 2200s", `qla.c` lines 854-880), and tolerates it. Linux does not mention it.
- **Mailbox 8 to 23 and the extended load.** Only the extended RAM load (`0x000B`) reads mailbox 8 among the commands the drivers send on this part.
- **Separate incoming and outgoing mailboxes (inferred).** NetBSD names `INMAILBOX0` to `7` and `OUTMAILBOX0` to `7` at the same offsets, writing the request producer and response consumer through the IN names and reading the request consumer and response producer through the OUT names. Linux, OpenBSD and the older `qlogicfc` driver write a command's mailboxes and ring the doorbell without checking the semaphore, and Linux's interrupt handler expects mailbox 0 to still hold a posted code. If the registers were shared each would lose events when one raced a command, so incoming and outgoing registers are probably separate. What a read returns right after a host write with no result posted is unknown.

## Mailbox status values

Mailbox 0 status values the drivers name beyond those in the table above (established): `0x4007` port ID used, `0x4008` loop ID used, `0x4009` all IDs in use, `0x400A` not logged in, `0x400B` link down (these belong to the Fibre Channel service), `0x400C` diagnostic echo test error (Linux only). Linux treats `0x4000` to `0x400C` as the status range. The sources do not say which malformed input returns which of the generic codes.

## Initialization control block layout

The 96-byte block of INIT FIRMWARE (established: Linux `qla_def.h` lines 1555-1655, NetBSD `ispmbox.h` as words, OpenBSD `qla_init_cb` verified by compiling it). All fields are little-endian except the two name fields.

| Offset | Size | Field |
|---|---|---|
| 0 | 1 | version (1) |
| 1 | 1 | reserved |
| 2 | 2 | firmware options |
| 4 | 2 | maximum frame payload |
| 6 | 2 | maximum IOCB allocation |
| 8 | 2 | execution throttle |
| 10 | 1 | retry count |
| 11 | 1 | retry delay (unused by Linux; unit unknown) |
| 12 | 8 | port name, big-endian byte array |
| 20 | 2 | hard address |
| 22 | 1 | inquiry data |
| 23 | 1 | login timeout |
| 24 | 8 | node name, big-endian byte array |
| 32 | 2 | request queue out pointer (host sets 0) |
| 34 | 2 | response queue in pointer (host sets 0) |
| 36 | 2 | request queue length, entries |
| 38 | 2 | response queue length, entries |
| 40 | 8 | request queue base |
| 48 | 8 | response queue base |
| 56 | 2 | LUN enables (target mode) |
| 58 | 1 | command resource count (target mode) |
| 59 | 1 | immediate-notify resource count (target mode) |
| 60 | 2 | LUN timeout |
| 62 | 2 | reserved |
| 64 | 2 | extra firmware options |
| 66 | 1 | response accumulation timer |
| 67 | 1 | interrupt delay timer |
| 68 | 2 | special options |
| 70 | 26 | reserved |

The extra firmware options low bits select the timer-operation (reduced-interrupt) mode: 0 off, 1 to 4 reduced-interrupt variants, 5 ZIO (NetBSD `ICBXOPT_RIO_*`). NetBSD's mask is three bits and Linux clears four before setting its mode, so the real width is unknown. Bits 6:4 choose the topology preference: 0 loop only, 1 point-to-point only, 2 loop then point-to-point, 3 point-to-point then loop (NetBSD `ICBXOPT_TOPO_MASK`, Linux `add_firmware_options[0]`).

Linux asks for reduced-interrupt operation on the 2100 and 2200: it clears fast post, sets timer mode 4 (32-bit handles), response accumulation timer 3 and interrupt delay timer 5, and enables response-queue polling (`qla_init.c` lines 5505-5512). NetBSD clears only the 16-bit RIO bit on the 2200. OpenBSD copies the NVRAM's additional firmware options. A firmware honouring the Linux request could post status types `0x21` and `0x22` (batched handles) and `0x8020` fast-post events; neither is documented here. Linux's header comment gives 37 to 65,535 as the legal queue length; its basis is unknown. Linux's no-image defaults and OpenBSD's differ widely (firmware options `0xA006` against `0x0107`, retry count and delay 8 and 1 against 3 and 5).

## Ring entry layouts beyond the command and status entries

Established from Linux and OpenBSD unless marked.

- **Entry header.** Every entry starts with type, entry count, a system-defined or sequence byte and an entry-status byte. On a response the status byte flags are: bit 1 busy, bit 2 invalid entry type, bit 3 invalid parameter, bit 4 invalid count, bit 5 invalid order, bit 6 request-queue DMA error (Linux `RF_*`; OpenBSD names bits 4 to 6 only, with request-side flags bit 0 continuation, 1 full, 2 bad header, 3 bad packet). A non-zero value sends Linux to its error handler instead of the normal completion path.
- **Command control flags** (offset 12): bit 1 head of queue, bit 2 ordered, bit 3 simple tag, bit 5 data read (device to host), bit 6 data write; bit 7 "no fast post" is OpenBSD only. Offset 14 is reserved.
- **Segment layouts.** Type `0x11` carries three 8-byte segments (32-bit address, 32-bit length) from offset 40. Type `0x19` carries two 12-byte packed segments (64-bit address, 32-bit length). Continuation `0x02` holds seven 8-byte segments from offset 8; continuation `0x0A` holds five 12-byte segments from offset 4, so bytes 4 to 7 of a `0x0A` are segment data and a continuation has no handle (inferred: Linux only).
- **Segment-list command `0x15`.** OpenBSD uses it for more than two segments instead of continuations. Offsets 0 to 39 match the command entry; offset 40 is a 2-byte segment type (OpenBSD sets 1), 42 a 4-byte base (0), 46 an 8-byte address of a list of 12-byte segments, then 10 reserved bytes; the segment count at offset 18 is the list length (inferred: one consumer, offsets checked by compiling its struct).
- **Target and LUN fields.** Linux's 2200 layout is the target in byte 9 and a 16-bit LUN at offset 10. OpenBSD with the expanded-LUN attribute (About Firmware mailbox 6 bit 1) writes `target << 8` at offset 8 and the LUN at offset 10; without it, it packs target in the high byte and LUN in the low byte of offset 8, which agrees only for LUN 0. About Firmware attributes bit 2 is fabric and bit 8 is 2K logins (OpenBSD `qlareg.h`); the 2K-login attribute changes the fields again. Which attribute value real firmware reports is unknown.
- **Marker `0x04`.** Linux: bytes 8 to 9 target, byte 10 modifier (0 ID and LUN, 1 ID, 2 all, 3 LIP), bytes 12 to 13 sequence number, bytes 14 to 15 LUN. OpenBSD has the modifier at byte 10 with its target in byte 9 and posts count 1, target 0, modifier 2. No consumer expects a response entry for a marker (inferred).
- **Status entry offsets.** Entry header at 0 to 3, handle at 4, SCSI status at 8 (low byte the SCSI status byte), completion status at 10, state flags at 12, status flags at 14, response-info length at 16, sense length at 18, residual transfer length at 20, FCP response info (8 bytes) at 24, first 32 sense bytes at 32. The response ring detection signature in Linux sits in the last four bytes of the 64-byte entry (offset 60).
- **Status continuation capacity.** Linux's structure holds 60 sense bytes and OpenBSD's 44; the real capacity is unknown. The state-flag and status-flag words are consumed only on incomplete completions and their bits are unknown.
- **Loop-up event.** Linux's loop-up handler selects 1 Gbit/s on the 2200 without reading a speed field (`qla_isr.c` lines 1462-1466).

## NVRAM details from the public drivers

OpenBSD asserts chip select, then clocks 11 command bits most significant first (the value `110` in bits 10:8, which is the start bit then read opcode `10`, and the word address in bits 7:0, offset by `0x80` words per port) and reads 16 data bits back. If the image fails validation OpenBSD prints "nvram corrupt" (only when no name came from elsewhere) and uses built-in defaults, and Linux uses default parameters (`qla_init.c` line 5248 onward). The image fields include port and node names, firmware and extra firmware options, frame payload, throttle, login timeout, hard address, serial link options, boot world-wide names and the subsystem vendor and device words (Linux `nvram_t`, OpenBSD `struct qla_nvram`; both 256 bytes, confirmed by compiling OpenBSD's). The board guide `860-0228-001` lists a setup item "Drivers Load RISC Code" (default enabled, printed p. A-3) and says that when disabled the driver loads the firmware stored in the board BIOS flash (printed p. A-5); mapping it to Linux NVRAM host-parameter bit 4 (`disable_risc_code_load`) is inferred, since the guide gives no bit position.

## Firmware-load facts the drivers rely on

Linux's default firmware transfer size for the 2100 and 2200 is `0x1FFFF` bytes (`qla_mbx.c` line 1145), a driver constant and not a chip read-back; the board family has 128 KiB of RAM. Linux byte-swaps the big-endian firmware file words before the DMA load, which leaves little-endian words in memory on any host (`qla_init.c` line 8839); the DMA data is a run of 16-bit words. NetBSD loads the whole 2200 image one word per command (`isp.c` lines 900-925), OpenBSD likewise (`qla.c` lines 2281-2310). Execute takes mailbox 1 as the start address; OpenBSD also sends mailbox 2 (0 after a download, 1 when it did not) and NetBSD sends it only for the 2322; the meaning of mailbox 2 is unknown. About Firmware attributes in mailbox 6: bit 1 expanded LUN, bit 2 fabric, bit 8 2K logins (OpenBSD); Linux uses them only to format a version string on the 2200. The Linux mailbox test sends `AAAA, 5555, AA55, 55AA, A5A5, 5A5A, 2525` in mailboxes 1 to 7 (masks `0x00FF`) and expects them back (`qla_mbx.c` lines 1388-1429). Linux calls Get Resource Counts (`0x42`) after Execute and ignores a failure; it calls Get Firmware Options (`0x28`) before INIT FIRMWARE and then returns without setting. OpenBSD aborts attach if Set Firmware Options (`0x38`) fails. The commands before Execute that every consumer issues are: no-op, mailbox test, the RAM loads, dump, read and write word, verify, execute and about firmware; which other commands the ROM accepts is unknown.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](#registers) and [registers.md](registers.md) |
| reset values | Unknown: the reset value of every register other than the mailboxes the drivers check, which no held source gives; would be settled by a QLogic programming manual (not held; the short data sheet in the Library has no register map) or a register read after reset on a real board. What the drivers check after reset is under [Product ID and reset mailboxes](#product-id-and-reset-mailboxes) |
| bring-up sequence | [Reset and RISC control](#reset-and-risc-control), [Firmware download](#firmware-download) and [Initialization control block](#initialization-control-block) |
| interrupts | [Semaphore and interrupts](#semaphore-and-interrupts) |
| DMA and descriptor formats | [Request and response rings](#request-and-response-rings) and [DMA and byte order](#dma-and-byte-order) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Status entry](#status-entry) and [Semaphore and interrupts](#semaphore-and-interrupts) |
| timing and ordering | [Reset and RISC control](#reset-and-risc-control) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [What IRIX's Fibre Channel driver does with it](#what-irixs-fibre-channel-driver-does-with-it) |
| pixel formats and arithmetic | Not applicable: a Fibre Channel controller moves frames and bytes and carries no pixel data |
| algorithms | [NVRAM](#nvram) (the image's bytes sum to zero) and [Firmware download](#firmware-download) (the verify command returns the 16-bit firmware sum; drivers accept a zero sum). The firmware sum is computed by the RISC, the driver only compares it (established) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board and topology](#board-and-topology) |

Checklist: complete

## Unknown

- The reset state of every register, the busy duration after a release, and the RISC and mailbox state after a device
  reset or a soft reset. Whether RISC RAM and the running state survive a soft reset is unknown. The drivers reload
  the firmware after every reset, so nothing here settles it.
- Access widths other than 16 bits.
- Semaphore bit 1 and what a repeated write of 1 does.
- Mailbox 4 and 5 aliasing: how the chip tells a command input from a pointer write, and what a mailbox command that
  writes mailbox 4 does while the ring is not empty.
- Whether mailboxes 8 to 23 do anything beyond the extended RAM load.
- Which commands the RISC accepts before firmware runs, the exact checksum algorithm and region, whether execute needs
  a prior verify, and the RAM extent (a read-RAM-word or dump-RAM command at high addresses on the I-brick card would settle the extent).
- The meaning of the state and status flag bits, the status continuation capacity, and the per-condition completion
  codes.
- The ring minimum and maximum lengths, ring-full behaviour, and whether the part writes response entries under a set
  interrupt. The maximum number of outstanding commands is not stated; the firmware-status reply (`0x1f`, mailbox 2) on a real part, or a QLogic firmware interface document, would settle it.
- Whether the fitted part is a 2200A, which mailbox 7 would show if it were.
- Whether the target and LUN layout is the one the firmware uses, and which firmware release reports which attributes.
- The I-brick card's NVRAM words, its subsystem IDs and its firmware source.
- Whether the stock PROM or IRIX use reduced-interrupt operation, fast post, the segment-list command type `0x15` or the extended RAM load `0x0B` is unknown. The stock PROM's options word has fast post clear; its extra firmware options word was not recorded. An attach capture of either would settle it. The Linux reduced-interrupt request is a driver request, not proof that any firmware honours it.

The settling evidence for each would be a manual, or a register capture from a real part taken immediately after each
kind of reset, or a capture of ring traffic and mailbox commands interleaved.

## Out of scope

- Fibre Channel loop initialisation, AL_PA assignment, logins, the fabric and name server, the rest of the port database, link
  status, and anything behind a loop handle.
- Response batching, fast post, target mode and immediate notify, IP over Fibre Channel, and the 2300 layouts.
- The flash BIOS, the expansion ROM, the frame-buffer and FPM banks, GPIO LEDs, parity and breakpoint diagnostics, and
  manufacturer diagnostic fields.
- Abort, device reset and bus reset recovery.

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 6 gaps fixed, 9 hardware-only, 12 model approximations listed below.

- Reset state: the model runs ROM code with the product-ID image after power-on and soft reset; the page leaves that row unknown.
- Soft reset end: the model reports reset on the first register read only; the page says the window is unknown.
- Mailbox 7 is 0x0004 (the 2200A value) on every model part; the fitted part is unknown. Partial: whether the I-brick part is a 2200A (no held source settles it).
- Mailboxes 4 to 6 and 8 to 23 read 0 after reset; the page says unknown.
- Get Retry Count m3 is the constant 200; the page says Linux reads m3 (inferred, one driver), so the value a real firmware returns is unknown.
- Interrupt line: asserted when the latch and both icr enables are set; the page says no source states how they combine.
- Access widths: 32-bit accesses are answered as 16-bit at their address and byte accesses are refused; the page says unknown.
- Entry status bits 2 to 6 for malformed requests follow a model table; Partial: which bit a real firmware sets for each (no source says).
- Loop state reports only 0, 1 and 3, with a fixed 100 ms bring-up; the order of states during loop initialisation is unknown.
- Mailbox 4 and 5 pointer-versus-command rule (command window): a model rule; what the part does on overlapping writes is unknown.
- Commands 0x29, 0x32, 0x39, 0x52 and 0x6b reply with the model's constants (depth 256, throttle 255, no-op, zero bytes); real replies are unknown.
- RAM is 64K words and the status state and status-flag words are 0 with no status continuation; the I-brick card's RAM extent and those flags are unknown.
