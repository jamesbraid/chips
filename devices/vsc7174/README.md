# Vitesse VSC 7174 four-port SATA controller

Mode: **no-spec**. No Vitesse data sheet or programming guide is held; a search of the held documents turns up only the
public PCI ID list. What follows comes from the Linux driver `sata_vsc.c`, the Altix PROM, and NetBSD's register header for the Intel 31244,
which the Linux driver header calls the same hardware interface. That driver is
not a hardware reference: a register offset it uses is only as good as the driver's use of it. The driver does not say
which machines it was tested on. The Intel 31244 header is a sibling chip's names: it never fills a field here and every name taken from it is **inferred**
(it agrees with the Linux driver at each offset the driver uses: `0x00`, `0x04`, the `0x200` port stride, the task-file layout, `0x64`, `0x6c`, `0x70`, `0x100` to `0x108` and the `0x98` LED bit).

Also called: VSC7174, the Vitesse four-port "DPA" SATA host controller, the SATA controller on the Altix 350 IO10 base I/O card; the Intel 31244 is the same programming interface per the Linux driver header. Linux names the driver `sata_vsc`.

Driver sources, read in full:

- Linux 2.6.18 (git tag `v2.6.18`): `drivers/scsi/sata_vsc.c`, version string `2.0`.
- Linux current (the Library copy, git `HEAD` `db2ddb871435`, version `2.3`): `drivers/ata/sata_vsc.c`.
  The file moved to `drivers/ata`; the offsets, the PCI table entry and the configuration write at `0x98` are unchanged, but the mask and interrupt handling differ (below).
- NetBSD `sys/dev/pci/pciide_i31244_reg.h` revision 1.3 (2005-12-11) and its driver `artsata.c`: the Intel 31244's register names, offsets and bits (a sibling chip; `artsata` does not match the Vitesse ID).
- The Altix PROM's EFI SATA bus driver (snprom 10.54 build 70399), a second, polled, PIO-only driver for the chip: [the base I/O page](../../platforms/sn2/altix-350-base-io.md#the-efi-side-1054-443-and-1040-carry-the-same-driver-set).

Labels follow [AGENTS.md](../../AGENTS.md): **established**, **inferred**, **unknown**. What the driver file contains (its PCI
table, its constants, its comments) is established, rated established only for the file's own content; a register's behaviour in the chip, read only from how the driver
uses it, is inferred, because no specification or SGI source confirms it.

## Short answer

| Question | Answer | Grade |
|---|---|---|
| PCI vendor and device | `1725:7174` (Vitesse Semiconductor, device 7174) | established (`pci_ids.h` at v2.6.18 and current; the public pci.ids list names the vendor) |
| Driver match class | `0x010600` (SATA controller) | established (the driver's PCI table) |
| Second ID in the same driver | Intel `8086:3200`, matched by the same driver; the public pci.ids list names it "GD31244 PCI-X SATA HBA", the chip the driver header calls the same hardware interface | established (a table entry); the name is the public list's |
| Ports | Four SATA ports; the driver calls the part "4 port DPA SATA" | established (the driver's header comment); inferred for the chip |
| BARs used | BAR 0 only, memory-mapped; no I/O BAR and no other BAR touched | inferred |
| DMA addressing | 32-bit DMA mask, set because the driver author found 64-bit address support poor | inferred |
| Interrupt | One shared line (`IRQF_SHARED`) for all four ports; the current driver first tries MSI | inferred |
| Revision, subsystem IDs, BAR sizes | not read by the driver | unknown |
| Data sheet | none held | unknown |

## PCI identity

The driver's PCI table has two rows (v2.6.18 `drivers/scsi/sata_vsc.c`, `vsc_sata_pci_tbl`; current
`drivers/ata/sata_vsc.c`, the same table):

- `PCI_VENDOR_ID_VITESSE` (`0x1725`), device `0x7174`, any subsystem, class `0x010600`, class mask `0xffffff`.
- `PCI_VENDOR_ID_INTEL` (`0x8086`), device `0x3200`, any subsystem, the same class and mask.

The IDs are in `include/linux/pci_ids.h` at both versions.
The public pci.ids list names `1725` as Vitesse Semiconductor and `1725:7174` as "VSC7174 PCI/PCI-X Serial ATA Host Bus Controller". The driver
does not read the revision register and does not check the subsystem IDs, so neither is known from it.

Whether the IO10 card's VSC 7174 reports `1725:7174` is **inferred**, not established. The Linux IO10
detection (see [the IO10 board page](../../platforms/sn2/io10-board.md#pci-position)) finds the chip by that ID, so
a card with a different ID would be read as a PCI-RT card. No document held here shows the ID on a real IO10.

## BAR layout

The probe path (v2.6.18 `vsc_sata_init_one`; current takes the same BAR steps with the managed PCI calls):

1. `pci_enable_device`, then fail if `pci_resource_len(pdev, 0) == 0`. BAR 0 must be present and non-empty.
2. `pci_request_regions`, then a 32-bit streaming and consistent DMA mask.
3. `pci_iomap(pdev, 0, 0)`. The whole MMIO window is BAR 0. The driver maps no other BAR.
4. Port blocks are addressed from that base (see below).

BAR 0's size, and whether BAR 1 or later exist, are **unknown**. The driver never reads them. The sibling 31244's BAR 0 is a
64-bit memory BAR (NetBSD `artsata.c`, `artisea_chip_map_dpa`), so a 64-bit BAR here is possible (inferred, sibling).

## Global registers (BAR 0 base)

| Offset | Width | Content (driver name) | Grade |
|---|---|---|---|
| `0x00` | 32 bit read | Interrupt status, one byte per port: port `n`'s bits sit at `8n` to `8n+7`. The driver reads the whole word once per interrupt (`VSC_SATA_INT_STAT_OFFSET`). | inferred |
| `0x04 + n` | 8 bit, read-modify-write | Interrupt mask for port `n`, one byte per port; the sibling's header gives it the same bit layout as the status word. Both Linux versions set or clear bit 7 from `ATA_NIEN` and leave bits 0 to 6 as read (`VSC_SATA_INT_MASK_OFFSET`); only the current driver also writes `0` to freeze and `0xff` to thaw (v2.6.18 uses the generic ATA freeze and never writes the whole byte). The EFI driver never accesses the mask and still polls the status word for link events, so it expects status bits to set with the mask at its power-on value (inferred). Thaw sets bit 7 although interrupts are then enabled, so the sense of bit 7 in this register (set to enable or to hold off) is **unknown**; bits 0 to 6 look like enables (freeze clears them, thaw sets them), inferred. | inferred |

The per-port status bits, using the driver's names (`VSC_SATA_INT_ERROR_*`, `VSC_SATA_INT_PHY_CHANGE`):

| Bit in the port's byte | Driver name | Intel 31244 name (NetBSD header, sibling) | `SError` bit the EFI driver writes for it | Grade |
|---|---|---|---|---|
| 0 | `PHY_CHANGE` | PHY change state | 16, PhyRdy change (`0x10000`) | inferred |
| 1 | `M` | PHY ready | 1, recovered communications (`0x2`) | inferred |
| 2 | `E` | FIFO error | 11, internal error (`0x800`) | inferred |
| 3 | `R` | ERR received | 22, handshake error (`0x400000`) | inferred |
| 4 | `P` | unrecognised FIS received | 10, protocol error (`0x400`) | inferred |
| 5 | `T` | data integrity | 8, data integrity error (`0x100`) | inferred |
| 6 | `CRC` | CRC error detected | 21, CRC error (`0x200000`) | inferred |
| 7 | not named by the driver | IDE interrupt | none | inferred |

The last column is the EFI driver's `SataIntrClearSError` (10.54 EFI ELF `0x8beb0`): for each set bit 0 to 6 of the port's
byte it writes that one value to the port's `SError`, and it never writes the status word. That it expects the write to clear
the matching status bit, and so that each status bit mirrors that `SError` bit, is inferred. The pairing fits the Linux letters;
the sibling header's names differ, most clearly at bit 1.

The driver treats bits 0 to 6 as errors (`VSC_SATA_INT_ERROR`) and passes any other non-zero status byte to the ATA core as a
command interrupt, which fits bit 7 being the device's interrupt (inferred; the driver never tests it by name). No Vitesse
document defines the bits, so the meanings stay inferred until one or a register capture confirms them.

v2.6.18's handler also reads `SError` and writes the value back when a port's error bits are set; its comment says an error
interrupt for a PHY state change "will sneak in at initialization time" on some chips (it names the Intel 31244) and that
clearing `SError` keeps it from recurring (established for the driver's code and comment; the effect in the chip is inferred).

## Port blocks

Port `n` (0 to 3) sits at BAR 0 offset `0x200 * (n + 1)`, so `0x200`, `0x400`, `0x600` and `0x800`. The stride is
the driver's constant `VSC_SATA_PORT_OFFSET`. The block's extent is **unknown**; the driver uses no register above `0x108`. The Altix firmware does: it writes
`0x4000` to offset `0x140` of each of the four blocks (see [the base I/O page](../../platforms/sn2/altix-350-base-io.md#per-device-initialisation)),
and Linux has no name for that register. What is known of it: one 32-bit store of the constant `0x4000` (bit 14 alone) per port, made by the Altix PROM when it sizes and enables each
PCI device, after BAR 0 is assigned and before any driver runs, for every Vitesse chip it finds (not under the simulator); no read-back is recorded. The 10.54 EFI writes the same value again from `AltixPciDeviceInit`. Neither Linux nor the EFI SATA bus driver reads or writes it: the EFI driver's register table lists the offset, but no access through that entry was found in the driver (10.54 EFI ELF `0x89b00` to `0x8f800`). The sibling Intel 31244's header names `+0x140` the "PHY feature register", with bit 16 "SSC enable" and bit 14 "full voltage swing"; the store of `0x4000` would then set full voltage swing and leave spread-spectrum clocking off. That reading is **inferred** from the sibling alone: the VSC 7174's own use of the register, its reset value and why the IO10 firmware sets the bit are **unknown**. A Vitesse data sheet, the Intel 31244 documentation, or a read of `+0x140`
on an IO10 before and after the PROM's store would settle it. (For the sibling, NetBSD's `artsata.c` reads port 0's copy and gives up on the chip if the SSC bit is set, calling the feature buggy.)

Inside a port block (driver probe `vsc_sata_setup_port`, offsets from the block base):

| Offset | Register | Access | Grade |
|---|---|---|---|
| `0x00` | Data (task file) | ATA core accessor | inferred |
| `0x04` | Error | ATA core accessor | inferred |
| `0x06` | Feature | ATA core accessor | inferred |
| `0x08` | Sector count | ATA core accessor | inferred |
| `0x0c` / `0x10` / `0x14` | LBA low / mid / high | ATA core accessor | inferred |
| `0x18` | Device | ATA core accessor | inferred |
| `0x1c` | Status | ATA core accessor | inferred |
| `0x1d` | Command | ATA core accessor | inferred |
| `0x28` | Alternate status | ATA core accessor | inferred |
| `0x29` | Device control | ATA core accessor | inferred |
| `0x64` | Up descriptor (the sibling's header: upper half of the DMA descriptor table pointer) | written `0` at setup (`writel`) | inferred |
| `0x6c` | Up data buffer (the sibling's header: upper half of the DMA data buffer pointer) | written `0` at setup (`writel`) | inferred |
| `0x70` | DMA command (bus-master slot; the sibling's header: start bit 0, write-to-memory bit 3) | ATA bus-master hooks | inferred |
| `0x72` / `0x74` | DMA status / descriptor table pointer (libata's bus-master offsets 2 and 4 from the slot; the sibling's header names the same two offsets) | ATA bus-master hooks | inferred |
| `0x100` / `0x104` / `0x108` | SStatus / SError / SControl (SCR index `* 4`) | `readl` / `writel` | inferred |

The task-file offsets follow the standard ATA layout, so the register names match the ATA meaning. The chip's own
behaviour for each access is what the driver assumes, not what a data sheet states.

## Configuration space

The driver writes three things to PCI configuration space at probe time (v2.6.18 lines 395 to 427; current has the
same writes; v2.6.18 writes `0x98` after enabling bus mastering, current before):

- Cache line size: a byte write of `0x80` (the driver's comment: "Due to a bug in the chip, the default cache line size
  can't be used"). The unit of that register is 32-bit words, so `0x80` is 512 bytes. Inferred.
- Configuration offset `0x98`: a dword write of `0`. The driver comment calls this "Extended Control and Status
  Register 0", with a default of `1 << 28`, and says that in DPA mode all bits except bit 28 are reserved. Bit 28
  set makes LED 0 show all ports' activity; clear gives each port its own LED. The sibling's header agrees on bit 28
  and also names bit 16 "superset features secondary select"; the write of `0` clears both (inferred, sibling). What `0x98` reads back as on a
  real part, and whether bit 28 is the power-on default, is **unknown** (the comment states a default; no hardware
  read is held). The sibling's header also names configuration `0xa0` with DMA read and write cache-align enables; the Linux driver
  never touches it.
- `pci_set_master`, and the 32-bit DMA mask above.

## Interrupts

One PCI interrupt (`pdev->irq`), shared, with `IRQF_SHARED`. The handler reads the global status at `0x00` once, then
walks the four ports (`vsc_sata_interrupt`). The pin the IO10 wires to the VSC, and which
PIC interrupt input it reaches, are not in the driver: see [the base I/O page](../../platforms/sn2/altix-350-base-io.md).

## Unknown, and what would settle it

- **Data sheet or programming guide** for the VSC 7174, including confirmation of what the status and error bits mean, the DPA
  acronym, the revision register and the power-on value of `0x98`. Settles: a Vitesse document, or a dump of the
  chip's register file on a live IO10 under the physical-test rule (not yet approved).
- **Revision and subsystem IDs** of the IO10's chip. Settles: a `lspci -vnn` capture of an Altix 350 with an IO10,
  or the IO10's own parts list.
- **BAR sizes and whether other BARs exist.** Settles: the same capture, or the chip's data sheet.
- **Real SATA link speed** (1.5 or 3 Gb/s) and the drive count per card. The Altix manual says one or two drives
  (`007-4660-002`, p.115). The vendor announcement (below) puts the chip in the 1.5 Gb/s class and the sibling's SStatus names
  only generation 1 speed; neither is a measurement. Settles: `SStatus` of an attached drive on an IO10.
- **Whether `0x8086:0x3200` is a device the IO10 carries.** The driver matches it, so the match is established; the
  card wiring is not. The public pci.ids list names it the GD31244, so it is the sibling, not a second chip on the card.
- **Whether the 32-bit DMA limit is a chip limit or a software choice.** The driver says "64 bit address support is
  poor", and it zeroes two registers the sibling's header calls the upper halves of the descriptor-table and data-buffer pointers, so the chip
  looks capable of 64-bit addresses (inferred, sibling). Settles: the data sheet, or a driver that uses 64-bit DMA on the same chip.

## Sources

- `drivers/scsi/sata_vsc.c`, Linux v2.6.18 (version `2.0`): PCI table, probe, port setup, interrupt handler, mask
  update, and the configuration writes.
- `drivers/ata/sata_vsc.c`, Linux `db2ddb871435`: the same offsets (`0x00`, `0x04`, `0x200` stride, the `0x98`
  write, the PCI table entry), the same BAR steps, and the 32-bit DMA mask.
- `include/linux/pci_ids.h`, Linux v2.6.18 and HEAD: the vendor and device macros.
- NetBSD `sys/dev/pci/artsata.c` and `pciide_i31244_reg.h` (sibling).
- snprom 10.54 build 70399 `shub1snprom.bin`, EFI component (sha256 of the image on [the EFI page](../../software/firmware/snprom/efi.md)): the SATA bus driver.
- pci.ids (public PCI ID database, Library copy 2026-10-01): the vendor and device names.

## Behaviour summary

Source key: [linux] is `sata_vsc.c` (v2.6.18, version 2.0, and the Library copy at `db2ddb871435`, version 2.3). Everything is established, not chip documentation: the driver header says the Vitesse documentation is "presumably available under NDA", and a search of the Library (text and file modes, 2026-12-13) found no data sheet, only the driver sources, the PCI ID list and a vendor product announcement (Electronic Design, 3 March 2003).

- **What the announcement adds.** It describes a four-channel host bus controller conforming to Serial ATA 1.0 and Serial ATA II phase I, with 150 MB/s sustained per channel and a 64-bit, 133 MHz PCI or PCI-X interface (vendor claim, inferred for the shipped chip). That bounds the link speed at SATA 1.5 Gb/s class and makes the "real link speed" open point a 1.5 Gb/s inference, not a measurement.
- **Reset values.** Unknown: every register's power-on value, including the interrupt mask bytes and `0x98` (the driver comment states a default of `1 << 28` for `0x98`, unverified); would be settled by the Vitesse data sheet or a register dump of an IO10 before the driver runs, under the physical-test rule.
- **Bring-up.** [linux] probe (current): enable the device, map BAR 0, set the 32-bit DMA mask, write the cache line size byte `0x80` (only when it reads 0 in the current driver; the v2.6.18 driver writes it without that test), write 0 to configuration dword `0x98`, enable bus mastering, then attach the shared interrupt; each port block gets 0 written to `+0x64` and `+0x6c`. The current driver also enables MSI when the platform offers it and then disables INTx. Established. The Altix PROM writes `0x4000` to `+0x140` of each port block and the PCI command register's memory and bus-master bits before Linux runs ([per-device initialisation](../../platforms/sn2/altix-350-base-io.md#per-device-initialisation), established; the register's meaning is unknown).
- **Interrupts.** The status word at `+0x00` (the driver only reads it) has one byte per port; bit 0 of each is a PHY change, bits 1 to 6 are the error codes the driver names `M`, `E`, `R`, `P`, `T` and `CRC`, and bit 7 is not tested by the driver (a status byte with only bit 7 set goes to the ATA core as a command interrupt). The current driver ignores a status of 0 or `0xffffffff` (the all-ones case is logged as a PCI fault or device removal). The per-port mask byte at `+0x04 + n` has bit 7 set by the driver from the ATA interrupt-disable bit, and the current driver writes `0` or `0xff` to freeze or thaw a port; the sense of bit 7 in that register is unknown (see the global register table). The drivers never write the status word. For a spurious or polled-command interrupt Linux reads the port's task-file status register, and its comment says that clears the interrupt (the comment is established, the effect in the chip inferred); for error bits the v2.6.18 handler and the EFI driver write `SError` instead, and that this clears the status bits is inferred (see [global registers](#global-registers-bar-0-base)). See [interrupts](#interrupts).
- **DMA and descriptors.** Established: the driver uses the generic ATA bus-master code, so the chip takes the standard physical-region descriptor table (8-byte entries, 32-bit address and 32-bit length with an end flag) addressed through the bus-master slot at `+0x70`; the driver also writes 0 to two registers it names "up descriptor" (`+0x64`) and "up data buffer" (`+0x6c`) and never uses them again. The DMA status register and table pointer sit at `+0x72` and `+0x74` from the same slot (libata's standard bus-master layout; the sibling's header names them). Whether the chip has its own descriptor formats beyond the standard one, or accepts descriptors above 4 GiB through the two upper-pointer registers, is unknown; would be settled by the data sheet.
- **Byte order.** PCI memory space is little-endian and the driver accesses registers with 8-, 16- and 32-bit loads and stores (established). Task-file registers are 16 bits wide: for 48-bit LBA commands the driver writes the high-order byte in bits 15:8 of each of feature, sector count and the three LBA registers with one 16-bit store, and reads them back the same way (established, the driver's `tf_load` and `tf_read`).
- **Error behaviour.** A port status with any of the seven low bits set is an error. In the current driver PHY change or `M` freezes the port (all interrupts held off and the error handler runs) and the other bits abort the active command (`vsc_error_intr`, established); v2.6.18 only clears `SError` and carries on. The likely meaning of each bit is the `SError` bit beside it in the [status table](#global-registers-bar-0-base) (inferred). Interrupt reporting is described by the driver as "fairly reliable", and it installs no lost-interrupt handler.
- **Timing and ordering.** Linux waits for the device to go idle after loading the task file (ATA idle test). The EFI driver's port reset and link-wait delays are on [the base I/O page](../../platforms/sn2/altix-350-base-io.md#the-efi-side-1054-443-and-1040-carry-the-same-driver-set). Chip timing is unknown; would be settled by the data sheet.
- **Revisions.** The driver reads no revision and tests no subsystem ID: unknown; would be settled by a `lspci -vnn` capture of an IO10 (see the list below).
- **Software expectations.** Linux `sata_vsc` for the chip, the Altix PROM's per-port write above, and PIO mode 4, multiword DMA 2 and UDMA 6 as the speeds the current driver advertises (established; the v2.6.18 driver's own comment says it does not care much about these masks, so they are not a statement about the chip, and whether the chip really takes all of them is unknown).
- **Pixel formats.** Not applicable: the part moves disk sectors unmodified and has no pixel data.
- **Algorithms.** The driver computes no CRC. It tests the `CRC` status bit among the port error bits, and libata reads `SError` through the driver's SCR accessor (established, [linux]). That the controller checks link CRCs in hardware is inferred from the bit's name. The CRC polynomial and seed the chip uses are **unknown**: no held source gives them (a Library search for the seed, 2026-12-24, found nothing); would be settled by the Vitesse data sheet or the Serial ATA specification.
- **Errata and workarounds.** The cache line size default cannot be used because of a chip bug (the driver's comment; established); the 32-bit DMA mask is a software choice because 64-bit addressing is "poor", whether a chip limit or not is unknown. The sibling 31244 has an erratum (number 4 in NetBSD `artsata.c`) that corrupts memory-write-and-invalidate transactions if the cache line size is wrong; that the VSC's bug is the same is not shown. Interrupt registers and status-clear behaviour carry no further workaround in [linux].
- **Board wiring.** On the IO10 the controller sits at PCI slot 3 of the IOC4's bus, and its interrupt reaches the PIC on the pin its device number selects: [the IO10 page](../../platforms/sn2/io10-board.md#pci-position) and [the interrupt route](../../platforms/sn2/altix-350-base-io.md#interrupt-route-to-the-shub). Port-to-connector wiring and the drive count (one or two disks per the guide) are in the [base I/O page](../../platforms/sn2/altix-350-base-io.md#the-io10); the per-port LED wiring is unknown (configuration `0x98` bit 28 selects one shared or per-port LEDs).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Global registers](#global-registers-bar-0-base) and [port blocks](#port-blocks) |
| reset values | Unknown: no register's power-on value is known; would be settled by the Vitesse data sheet (none held) or a register dump of an IO10 before the driver runs |
| bring-up sequence | [Behaviour summary](#behaviour-summary), [BAR layout](#bar-layout) and [configuration space](#configuration-space) |
| interrupts | [Interrupts](#interrupts) and [global registers](#global-registers-bar-0-base) |
| DMA and descriptor formats | [Behaviour summary](#behaviour-summary) |
| byte order | [Behaviour summary](#behaviour-summary) |
| error behaviour | [Behaviour summary](#behaviour-summary) and [global registers](#global-registers-bar-0-base) |
| timing and ordering | [Behaviour summary](#behaviour-summary) |
| revision differences | Unknown: no revision is read by any driver; would be settled by a `lspci -vnn` capture of an Altix 350 with an IO10 or the Vitesse data sheet |
| software expectations | [Behaviour summary](#behaviour-summary) and [PCI identity](#pci-identity) |
| algorithms | Unknown: the link CRC polynomial and seed the chip uses; no held source gives them; settled by the Vitesse data sheet or the Serial ATA 1.0a specification |
| errata and driver workarounds | [Configuration space](#configuration-space) and [behaviour summary](#behaviour-summary) |
| board wiring | [Behaviour summary](#behaviour-summary) |

Not applicable (pixel formats and arithmetic): a SATA host controller moves sectors unmodified and has no pixel data.

Checklist: complete

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 7 gaps fixed, 7 hardware-only, 0 model approximations listed below. Partial: the power-on value of configuration offset `0x98` and of the per-port interrupt mask bytes (no held source shows them; the driver comment's default for `0x98` is unverified); the VSC 7174's own use and reset value of port offset `0x140` (only the sibling names it); the link CRC polynomial and seed (no Serial ATA specification found in the Library).
