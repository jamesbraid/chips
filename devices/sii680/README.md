# Silicon Image SiI680 (PCI0680) ATA/133 controller (Altix 330 DVD-ROM), under pata_sil680 and the old siimage driver

The SiI680 is Silicon Image's PCI to ATA/133 bridge, the Altix 330's DVD-ROM controller.
Also searched as: SiI0680, PCI0680, CMD 680, `pata_sil680`, `sil680`, `siimage`. Mode: **partly spec-backed**. Silicon Image's *SiI0680A PCI to IDE/ATA* data sheet, `SiI-DS-0069-C` (the later name of
the PCI0680), is held in the Library (`datasheets/silicon-image-sii0680a-pci-ide-SiI-DS-0069-C.pdf`) and is summarised
in "Data sheet facts" below. Its chip revision ID is `01`, and the 330's part reported revision 2, so the data sheet's
values are inferred to carry over to the 330 rather than established for it. The rest is what two Linux drivers do and
what a real Altix 330 printed; the drivers are not a hardware reference.

The part is the "Silicon Image PCI to IDE" bridge that Figure 3-4 of the Altix 330 guide draws on a 33 MHz PCI segment
behind a PCI bridge and wires to the DVD-ROM (`p.76@007-4790-001`). Its place on the board and the other base I/O parts
are on [the Altix 330 onboard devices page](../../platforms/sn2/altix-330-onboard-devices.md), which also defines the six
ratings used here: **established**, **inferred**, **unknown**.

Sources, each cited where used:

- Linux `c339f4010dea` (current mainline, 2026-10-28): `drivers/ata/pata_sil680.c`, version string 0.4.9. Cited as
  `path@c339f4010dea`.
- Linux `4d856f72c10e` (v5.3, 2019-09-15): `drivers/ide/siimage.c`, the old IDE driver whose lineage printed the
  330's boot lines, and `drivers/ide/setup-pci.c`. Cited as `path@4d856f72c10e`. The 330 ran a 2.6.8 kernel; v5.3 is the
  nearest tree held, and the SiI680 code in it is unchanged in structure.
- The debian-ia64 list post "Has anyone ever got Debian to install on an SGI Altix?", message-id
  `64028F45-B91F-4490-A8F2-DB35EC4BF796@chiark.greenend.org.uk` (2005-08-26): the kernel log of an Altix 330. Cited as
  "the 330 console".
- `pci.ids` version 2026.09.23.

The `c339f4010dea` line numbers were checked against `db2ddb871435`, the nearest tree held.

## Short answer

| Question | Answer | Rating |
|---|---|---|
| PCI ids | `1095:0680` (Silicon Image, formerly CMD Technology; "PCI0680 Ultra ATA-133 Host Controller") | established for the name (`pci.ids`); established for the match (`sil680[]`, `pata_sil680.c@c339f4010dea`, `PCI_VDEVICE(CMD, PCI_DEVICE_ID_SII_680)`) |
| Present on a real 330 | bus `0000:d1`, device 4, function 0, INTA, one IRQ shared by both channels | established (the 330 console) |
| Chip revision | 2 | established (`SiI680: chipset revision 2`) |
| Clock | 133 MHz base clock in the status register after the driver's setup | established (`SiI680: BASE CLOCK == 133`) |
| Mode | PCI native interrupt use on one shared line | established (`100% native mode on irq 63`; see below for what the message does and does not prove) |
| Register access used on the 330 | memory-mapped through BAR 5 (`MMIO-DMA`) | established, with the old IDE driver |
| Register access used by `pata_sil680` | I/O ports from BARs 0 to 4, except on the Cell | established |
| Drive | one ATAPI DVD-ROM, primary master (`hda: MATSHITADVD-ROM SR-8178`) | established |
| DMA | bus-master DMA, 32-bit PRD table; the driver restricts DMA to 32 bits | established |
| Class code, prog-if value | the 330's real values were not printed. The console fixes one thing: at enumeration the controller was not "IDE class with a compatibility-mode bit" (below). A model should report class `0x0101` with prog-if bits 0 and 2 set, bit 7 for bus-master; `pata_sil680` needs those to take its interrupt from the PCI line instead of IRQs 14 and 15 | established for the model value. The SiI0680A resets to class `0x010185` (jumper-selected ATA mode; `0x010400` in RAID mode, or loaded from external flash or EEPROM; 9.1.3, p. 49), established for the SiI0680A and inferred for the 330. Unknown: the 330's real prog-if byte and jumper setting, would be settled by `lspci -nnvv` of a 330 |
| Subsystem ids | not seen on the 330. The SiI0680A resets to subsystem vendor `1095`, subsystem id `0680`, which an external flash or EEPROM, or a write after config `0x40` bit 0 is set, can replace (data sheet 9.1.11 and 9.1.15, pp. 52 and 54) | established for the SiI0680A at revision 01; inferred for the 330 (the board's memory device, if any, is unknown) |
| BAR sizes | BARs 0 to 4 are I/O of 8, 4, 8, 4 and 16 bytes (the data sheet's BAR 0 and 2 decode bits 31:3, BAR 1 and 3 bits 31:2, BAR 4 bits 31:4); BAR 5 is memory with bits 31:8 writable and 7:0 hardwired zero, so exactly 256 bytes (the data sheet's initialisation sequence also names a 256-byte range, 11.1) | established for the SiI0680A (9.1.5 to 9.1.10, pp. 50 to 52; 11.1); inferred for the 330 |
| Bus-master status bit 2 (INT) | while a DMA command runs (command bit 0 set) it is a latch: set when the drive's interrupt arrives, cleared by writing 1, not cleared by a read. Outside DMA the data sheet disagrees with itself (line or latch, below) | established for the SiI0680A during DMA (9.7.1, pp. 71 to 72); established for the latch use (both drivers); unknown outside DMA |

## What the real 330 showed

From the 330 console (SUSE kernel 2.6.8, the `siimage` IDE driver):

```
SiI680: IDE controller at PCI slot 0000:d1:04.0
PCI: Found IRQ 63 for device 0000:d1:04.0
SiI680: chipset revision 2
SiI680: BASE CLOCK == 133
SiI680: 100% native mode on irq 63
    ide0: MMIO-DMA , BIOS settings: hda:pio, hdb:pio
    ide1: MMIO-DMA , BIOS settings: hdc:pio, hdd:pio
hda: MATSHITADVD-ROM SR-8178, ATAPI CD/DVD-ROM drive
ide0 at 0xc0000008c0400080-0xc0000008c0400087,0xc0000008c040008a on irq 63
```

Reading it against the driver:

- Device 4 on bus `d1`; one interrupt pin, INTA (`ACPI: PCI interrupt 0000:d1:04.0[A]`). The IRQ number 63 is the kernel's.
- "chipset revision 2" is the PCI revision id (the revision is the PCI revision id the drivers also read). With
  a non-zero revision the driver writes cache line size 1 into config space; revision 0 gets 255
  (`init_chipset_siimage`, `drivers/ide/siimage.c@4d856f72c10e`, line 460; the same in `sil680_init_chip`,
  `pata_sil680.c@c339f4010dea`, line 255).
- "BASE CLOCK == 133" is the clock field printed after the driver tried to force 133 MHz (below). Whether the chip
  came up at 100 MHz and accepted the switch, or came up at 133, is not shown by the console; the SiI0680A resets to 100 MHz
  (see Reset values).
- "100% native mode" is printed by the 2.6.8 generic PCI IDE setup only when all of these hold: the class code the
  kernel read at enumeration is **not** "IDE (`0x0101`) with a compatibility-mode bit", the controller was already
  enabled (the driver did not have to configure it) and `dev->irq` is non-zero (`drivers/ide/setup-pci.c` in tag
  `v2.6.8`, lines 676 to 722). v5.3 prints it on the class and IRQ tests alone (`drivers/ide/setup-pci.c@4d856f72c10e`
  lines 515 to 526; `ide_pci_is_in_compatibility_mode`, `include/linux/ide.h` line 1235). So either the class is not
  `0x0101`, or the programming interface byte already had bits 0 and 2 both set. The driver switches the channels
  itself (`ide_setup_pci_baseregs`) only on a device it finds disabled. Established for the message; which of the two
  class cases holds is **unknown**.
- `MMIO-DMA`: the driver found BAR 5 non-zero (or the BA5 enable bit set in config register `0x8a`) and mapped it
  (`siimage_init_one`, line 736). The two port ranges printed are 8 bytes at BAR 5 + `0x80` (task file) and the
  byte at BAR 5 + `0x8a` (control). `0xc0000008c0400000` is the kernel's uncached mapping of BAR 5 in the PIC's window, not a
  PCI address.
- The only device found was the DVD-ROM on `hda`, primary master. Nothing was reported on the secondary channel; the
  console cuts off before any DMA mode line, so the negotiated mode is unknown.

## PCI identity and BARs

- Vendor `0x1095`, device `0x0680`. Established: the sole table row of both drivers. Established name:
  `pci.ids` lists `1095` as "Silicon Image, Inc. (Was: CMD Technology Inc)" and `0680` as "PCI0680 Ultra ATA-133 Host
  Controller" with one subsystem entry `1095:0680` "SiI 0680 ATA/133 Controller". The SiI0680A data sheet resets the subsystem ids to `1095:0680`, replaceable from an external flash or EEPROM or by a write
  after config `0x40` bit 0 is set (9.1.11 and 9.1.15, pp. 52 and 54). A model with no better evidence should present
  `1095:0680`, not zero (inferred for the 330, whose board memory device is unknown). Whether the 330's part carries that
  id is unknown.
- The drivers bind by vendor and device id, not class, but both look at the class afterwards. `pata_sil680` reaches
  `ata_pci_sff_activate_host`: if the class is `0x0101` (IDE) it reads the programming interface byte, and unless both
  channels have their native bit set (bit 0 for channel 0, bit 2 for channel 1) it runs in "legacy mode" and asks for
  the fixed IRQs 14 and 15 instead of `pdev->irq` (`libata-sff.c@c339f4010dea`, lines 2279 to 2298 and 2312 to 2332).
  SN2 has no ISA interrupts 14 and 15, so that case would fail (inferred). A class other than `0x0101` skips the check and uses
  `pdev->irq`. Bit 7 of the programming interface (bus-master capable) matters only to the old driver's DMA decision
  (`ide_hwif_setup_dma`, `setup-pci.c@4d856f72c10e` lines 354 to 361); `pata_sil680` instead needs BAR 4 to be non-zero
  or it turns DMA off ("BAR4 is zero", `ata_pci_bmdma_init`). Established.
- If the class is `0x0101` and a native bit is clear, the old driver, on a device it finds disabled, tries to set both
  bits by writing prog-if `|5` provided the capable bits (1 and 3) read as set, and fails the probe if the write does not stick
  (`ide_setup_pci_baseregs`, lines 35 to 55). `pata_sil680` never writes prog-if. A model that wants the least risk
  presents class `0x0101` with prog-if `0x85` or `0x8f` (bus-master, both native, programmable or not); the real
  byte is **unknown**.
- Other class-code fields: base class `0x01` (mass storage) and sub-class `0x01` (IDE) are what both drivers
  expect; revision id 2 is observed. Nothing in either driver reads the class again. The SiI0680A's own reset value is
  `0x010185` in ATA mode (class `0x0101`, prog-if `0x85`: bus-master, both channels native, mode bits not programmable) as
  set by the `JP` jumper, and the class can be replaced from flash or EEPROM or by a write once config `0x40` bit 0 is set
  (9.1.3, p. 49; established for the SiI0680A). The 330's jumper and memory device are **unknown**.
- `pata_sil680` also needs the BARs of each channel (0 and 1 for channel 0, 2 and 3 for channel 1) to have a non-zero
  start and length; a channel whose pair is empty becomes a dummy port, and if both are empty the probe fails with
  `-ENODEV` ("no available native port", `ata_pci_sff_init_host`, lines 2144 to 2200). The old driver took no
  such dependence on the 330 because it used BAR 5.
- BAR 0 and 1: channel 0 task file (8 bytes) and control (4 bytes, address + 2), BAR 2 and 3: channel 1, BAR 4:
  bus-master DMA registers (16 bytes; 8 per channel). These are the standard native PCI IDE BARs, I/O space. BAR 5 is
  a memory BAR. The 330 console proves BAR 5 exists and is decoded as memory; its size is not printed. The old driver
  touches BAR 5 offsets up to `0xf4`, which fits the 256 bytes the data sheet gives it: bits 31:8 are writable and bits
  7:0 hardwired zero (9.1.10, p. 52), and the initialisation sequence names a 256-byte range (11.1, p. 108). The chip
  enables BAR 5 only when the `BA5_EN` pin is high. Established for the SiI0680A, inferred for the 330's revision 2.
- A model with only BARs 0 to 4 (a model that leaves BAR 5 out) serves `pata_sil680`
  and the stock PROM's driver. The old IDE driver maps BAR 5 only if config `0x8a` bit 0 is set or BAR 5 is non-zero, and
  otherwise runs on the I/O ports of BARs 0 to 4 (`siimage_init_one`, `siimage.c@4d856f72c10e`); the 330 used BAR 5, a
  model without it is a stated departure, not a hardware fact. Established.
- On SN2 a device's BARs are handed to the kernel by the PROM as mapped addresses (`sn_io_slot_fixup`,
  `arch/ia64/sn/kernel/io_init.c@4d856f72c10e`, line 150 onward; the size is the span the PCI probe found). A model
  therefore needs working BAR sizing for the BARs a driver uses. Whether the 330 PROM assigns I/O BARs 0 to 4 is
  unknown; `pata_sil680` on ia64 needs them, the old driver did not. The 4700 uses the same driver on SGI's ia64
  hardware, per a SUSE YES hardware bulletin that lists "Silicon Image SiI 0680" with `pata_sil680.ko` (bulletin 124841,
  2009-04-15; it is an Altix 4700, not a 330).

## PCI configuration registers the driver touches

Offsets from `pata_sil680.c@c339f4010dea` (`sil680_init_chip`, `sil680_set_piomode`, `sil680_set_dmamode`,
`sil680_cable_detect`, `sil680_sff_irq_check`) and, for BAR 5 aliases, `drivers/ide/siimage.c@4d856f72c10e`. Established throughout. The driver reads back `0x8a`, the mode bytes, the `0xa0` word and the multiword and UDMA words
(read-modify-write; the `0xa0` word's bit 9 is the only bit it changes), so a model needs real storage for those.

| Config offset | Channel | Use |
|---|---|---|
| `0x0c` (cache line size) | both | written 1 (revision non-zero) or 255 (revision 0) at init. Reset 0; the data sheet says the upper 2 bits of the byte are unused, so 255 would read back 63 (9.1.4, p. 50) |
| `0x80`, `0x84` | 0, 1 | mode mask: a 2-bit field per device at bit `4 * devno`: 1 PIO with IORDY, 2 multiword DMA, 3 UDMA, 0 PIO without IORDY. Written 0 at init. |
| `0x8a` | both | bit 0 BA5 enable (BAR 5 usable; read-only on the part, it reflects the `BA5_EN` pin); bits 7:6 block channel 1 and channel 0 interrupts from reaching the PCI bus (9.7.13, p. 79; 11.1, p. 108); bits 5:4 clock: `00` 100 MHz, `01` 133 MHz, `10` PCI clock x2, `11` disabled. Init: `00` is changed to `01` by writing `0x10` ORed in; `11` is changed by clearing bit 5. `10` and `01` are left. Read after the write to pick UDMA limits; if the field still reads `11` after that write, `pata_sil680` fails the probe with `-ENODEV`, so a model must let the write take. |
| `0xa0`, `0xb0` | 0, 1 | bit 0: 80-conductor cable detected (read). The same word's bit `0x0200` is IORDY enable, set or cleared by `set_piomode`. |
| `0xa1`, `0xb1` | 0, 1 | written `0x72` at init (bits 6, 5, 1 stored, bit 4 write-one-clear, others read-only; see the data sheet list below). Read: **bit 3 is the interrupt-pending flag** that `sil680_sff_irq_check` tests (`val & 0x08`) when no running command claimed an interrupt. |
| `0xa2`, `0xb2` | 0, 1 | task file timing, word: `0x328a` at init, then the value for the lower PIO mode of the two devices: `0x328a`, `0x2283`, `0x1281`, `0x10c3`, `0x10c1` by mode 0 to 4 (the mode 2 value differs from the data timing word's `0x1104`) |
| `0xa4`/`0xa6`, `0xb4`/`0xb6` | device 0 / 1 | data (PIO) timing word per device; `0x62dd` at init, `0x328a`, `0x2283`, `0x1104`, `0x10c3` or `0x10c1` by PIO mode 0 to 4 |
| `0xa8`/`0xaa`, `0xb8`/`0xba` | device 0 / 1 | multiword DMA timing; `0x4392` at init, `0x2208`, `0x10c2` or `0x10c1` by mode 0 to 2, `0x10c1` when the device uses UDMA |
| `0xac`/`0xae`, `0xbc`/`0xbe` | device 0 / 1 | UDMA timing; `0x4009` at init; the low six bits (mask `0x3f`) take a table value by mode |

UDMA timing values written into the low six bits, by UDMA mode 0 to 6: 133 MHz clock `0x0f 0x0b 0x07 0x05 0x03 0x02 0x01`,
100 MHz clock `0x0c 0x07 0x05 0x04 0x02 0x01` and `0xff` for mode 6 (not available). The driver picks the table from
`0x8a` bits 5:4: zero means the 100 MHz table and a 100 MHz mode limit (`UDMA5`); anything else means the 133 MHz table.
A model that ignores the timing contents must still keep them and hand back what was written, as the driver does
read-modify-write on the UDMA word.

Which bits store, from the SiI0680A data sheet (9.1.23, 9.1.31 to 9.1.38, 9.7.33 to 9.7.38; pp. 57, 59 to 62, 89 to 94;
established for revision 01, inferred for the 330's revision 2). Channel 1 repeats channel 0 at `+0x10`:

- `0xa0` (byte, 9.7.33 p. 89): bit 0 cable (read-only), bit 1 buffered-command-active (read-only), bit 2 channel reset and bit 3 channel
  tri-state (read-write), bits 7:4 read 0.
- `0xa1` (byte): bit 7 reads 0; bit 6 watchdog interrupt enable and bit 5 watchdog enable are stored; bit 4 is the
  watchdog-timeout latch, cleared by writing 1; bit 3 is the drive's interrupt line as it is now (read-only, so a write
  has no effect); bit 2 is the virtual-DMA interrupt (read-only); bit 1 is IORDY monitoring (stored); bit 0 reads 0 by the
  field text, although the register's reset value sets it (see below). The driver's `0x72` therefore reads back as
  `0x62`, with bit 3 added while the drive's interrupt is pending and bit 4 if the watchdog timed out.
- `0xa2`, `0xa3` (task file timing word): all 16 bits stored.
- `0xa4` to `0xaf`, `0xb4` to `0xbf` (PIO, multiword DMA timing): all 32 bits of each dword stored. The UDMA timing dword
  (`0xac`, `0xbc`) stores everything except bits 24:23 and 8:7, which read 0 (bits 22 and 6 are labelled reserved but
  read-write).
- `0x80`, `0x84`: only the two 2-bit mode fields at bits 5:4 and 1:0 are stored; the rest read 0.
- `0x88` (byte): bits 7:4 and 1:0 are read-write module resets (IDE channel 0, IDE channel 1, the two FIFOs, the arbiter,
  the bus master, from bit 7 down), bits 3:2 read 0 (9.7.13, p. 79). Neither driver sets them.

In the old driver's memory-mapped path the same registers sit in BAR 5 at the offsets
`siimage_selreg` and `siimage_seldev` compute: base `0xa0 + r` for channel 0 and `0xe0 + r` for channel 1, the
clock byte at `0x4a`, the mode mask at `0xb4` and `0xf4`, and the interrupt-pending byte likewise. Initialisation
writes the same constants (`0x72`, `0x328a`, `0x62dd62dd`, `0x43924392`, `0x40094009`). Whether every config
register has a BAR 5 alias: the data sheet gives each of `0x80` to `0xbf` one (`0x80` at `0xb4`, `0x84` at `0xf4`, `0x88` at
`0x48`, `0x90` to `0x9c` at `0x50` to `0x5c`, channel 0 `0xa0` to `0xac` at the same offsets, channel 1 `0xb0` to `0xbc` at
`0xe0` to `0xec`; 9.1.23 to 9.1.38). Established for the SiI0680A; the old driver uses only the ones listed above.

## Task file, bus-master DMA, interrupts

- Task file: eight standard ATA registers per channel, control at offset 2 of BAR 1 or BAR 3. In BAR 5 the channel 0 task
  file is at `+0x80` and the control byte at `+0x8a`; channel 1 at `+0xc0` and `+0xca` (`init_mmio_iops_siimage`;
  `pata_sil680.c` lines 381 to 388 set the same addresses when it uses MMIO, which it tries only on the Cell). The 330 used these.
  The data register takes 8, 16 and 32-bit accesses, by byte enables (9.7.25, p. 85, which 9.2.1, p. 63, names for BAR 0; established for the SiI0680A). Unknown: how much drive data an 8-bit access consumes; would be settled by a register trace of a real part.
  Unknown: whether a write of device control (offset 2 of BAR 1 or 3) with nIEN or SRST acts on the channel as the standard IDE core does; the data sheet names the Device Control register (9.3.1, p. 64; 9.7.27, p. 86) but describes none of its bits, and gives the channel reset as config `0xa0` bit 2 (9.7.33, p. 89); would be settled by a register trace of a real part.
- Command write: `sil680_sff_exec_command` writes the command register then reads the bus-master command byte, to
  flush the posted write. The read must not have side effects.
- Bus-master DMA: standard PCI IDE: command, status, PRD table pointer per channel (offsets `0x00`, `0x02`, `0x04`
  for channel 0 and `0x08`, `0x0a`, `0x0c` for channel 1). PRD entries are 8 bytes, 32-bit address, up to 64 KiB, the last
  entry marked by bit 31 of its second word. The driver sets a 32-bit DMA mask (`ATA_DMA_MASK`, `pata_sil680.c` line 374) and
  uses `ata_bmdma32_port_ops`. Host memory above 4 GiB is bounced by the kernel. Established.
- Interrupts: one INTx pin for both channels, level, shared. `pata_sil680` decides whether a channel interrupted from
  config `0xa1` or `0xb1` bit 3 (`sil680_sff_irq_check`), but only on the fall-back path where no running command
  claimed the interrupt. For a running DMA command the driver reads the bus-master status register
  (`ata_bmdma_port_intr`) and looks at bit 2.
- Bus-master status register, per channel (`0x02` and `0x0a` of BAR 4): bit 0 active, bit 1 error, bit 2 interrupt,
  bits 5 and 6 drive 0 and 1 DMA capable (read-write, no effect: the chip is always capable), bit 7 simplex (read-only
  zero: both channels can master). The points below are what the drivers rely on,
  checked against the SiI0680A data sheet where it is cited:
  - **Set on completion.** A DMA command in its last state is only completed when bit 2 reads set. If it reads clear
    the handler treats the interrupt as not its own, the command stays pending, and the command times out. The old
    driver's `ide_dma_end` is stricter: after a good transfer it expects active clear, error clear and interrupt set,
    and reports a DMA error for any other combination (`ide-dma-sff.c@4d856f72c10e`, lines 285 to 312). So a model
    clears bit 0 and sets bit 2 when the drive's interrupt arrives after the last PRD entry, before it raises the PCI
    interrupt.
  - **Cleared by writing 1.** Both drivers clear it by writing a one back: libata reads the register and writes the
    value straight back (`ata_bmdma_irq_clear`), and the old driver writes the value ORed with `6`, clearing the error
    and interrupt bits together. Writing 1 to bit 1 or 2 clears it; writing 0 leaves it; bits 5 and 6 keep what was
    written, which is why the write-back is safe.
  - **Outside DMA: the data sheet disagrees with itself.** The register description says that in normal operation bit 2
    reflects the channel's interrupt line, and only during DMA must software write 1 (9.7.1 and 9.7.3, pp. 71 to 73).
    The programming sequences call it a latched copy of the line when the channel is not doing DMA, cleared by writing
    1 (11.9.1, pp. 115 to 116), and in the watchdog PIO read say the status read does not clear it (11.6,
    p. 112). **Unknown** which holds; would be settled on a real part by reading bus-master status after a PIO command's
    interrupt has been cleared by a task-file status read. Both drivers write 1 either way.
  - **A read does not clear it.** The handler reads the register more than once in one interrupt (the status read, then
    the write-back's read). A model that cleared on read would lose the interrupt between them.
  - **The drive's own interrupt line is separate.** Reading the task file status register (not the alternate
    status) clears the drive's INTRQ (`ata_sff_irq_status`); libata does that and the bus-master clear in the same
    handler. The data sheet says to read the device status through the task file to clear the drive's interrupt, then
    write 1 to bus-master status bit 2 (11.6 and 11.8, pp. 112 and 114). Config `0xa1` bit 3 is the interrupt pin's
    live state (9.7.33, p. 89), so it drops with the drive's request and a latched bit 2 stays set (established for the
    SiI0680A during DMA). Whether the 330's revision 2 part behaves the same, and whether the interrupt-block bits
    (`0x8a` bits 7:6) also hide the request from bit 3 and bit 2, is **unknown**: would be settled by a register trace
    of a real part. A model that drives the PCI line and `0xa1`/`0xb1` bit 3 from the drive's INTRQ, and bit 2 as a
    latch cleared by write-one while DMA runs, satisfies both drivers; outside DMA either reading of the sheet does.
  - The old driver on the 330 used the same bit: for a controller without SATA registers its DMA interrupt test, in
    both port and memory mode, reduces to bus-master status bit 2 (`siimage_mmio_dma_test_irq`; the 2.6.8 code
    `siimage_io_ide_dma_test_irq` reads the same bit and ignores the config-space bit).
- Bus-master command byte (`0x00` and `0x08` of BAR 4): bit 0 start and bit 3 direction (set means the drive writes to
  memory) are the only read-write bits, the rest read 0. In the data sheet's 32-bit view, byte 1 of channel 0 holds
  software-data bits 13:8 (bits 13:12 never cleared by a reset, 11:10 cleared by PCI reset, 9:8 only by a power-state
  change). While bit 0 is set, task file and PIO data accesses on that channel are terminated with Target-Abort.
  The PRD table address (`0x04` and `0x0c`) stores bits 31:2; bits 1:0 read 0. Established for the SiI0680A (9.7.1 to
  9.7.3, pp. 71 to 73), established for what the drivers use.
- Devices: ATAPI DVD-ROM as primary master. The driver allows slaves (`ATA_FLAG_SLAVE_POSS`) and sets PIO4, MWDMA2,
  UDMA6 (UDMA5 when the clock field is 100 MHz). The 330's drive was a Matsushita `SR-8178`, an ATAPI DVD-ROM;
  its DMA mode is unknown. Established for the masks; observed for the drive.

## Differences from the Altix 350

- The 350's DVD-ROM hangs off the IOC4's IDE channel on the IO9 card and is driven by SGI's `sgiioc4` driver
  (`platforms/sn2/altix-350-base-io.md`). The 330 uses a standard Silicon Image bridge and a generic driver, and has no IOC4
  in any list read (the 330 guide names none).
- The IO10 option card's SATA is a Vitesse VSC 7174 ([vsc7174](../vsc7174/README.md)); the 330 uses SAS and SATA
  through the LSI part ([lsisas1064](../lsisas1064/README.md)), and has no Vitesse part.
- Nothing in the SiI680's registers matches the IOC4's IDE block, so the IOC4 page does not apply here.

## What the Altix PROM's driver uses

Read in the SAL 5.04 PROM's EFI driver `Sil0680ScsiPassThru` (`shub1snprom.bin` of snprom 10.54, sha256
`51ccf9ad830b85ee6c88d6d73d2512322a86454e63db51c57454679283a34617`, the gzip ELF of FIT type `0x1f`; established: the PROM's
code, not the part's behaviour). The driver declines the controller when `cpuid[2]` holds the simulator marker
`0xaeeeeeee8badbeef` ([the PROM's EFI](../../software/firmware/snprom/efi.md)). Otherwise binding reads the first 64
bytes of configuration space (sixteen 32-bit reads) and accepts the controller when the vendor id is `0x1095` and the device id `0x0680`; it then enables I/O
decode, memory decode and bus mastering together (attribute value `0x700`). It never touches BAR 4 (bus master), BAR 5 (memory) or any DMA register: all data
moves by programmed I/O through the legacy task-file registers.

The driver keeps two register tables of ATA ports (`0x1f0` to `0x1f7`, `0x3f6`, `0x3f7` for the first channel and `0x170` to `0x177`, `0x376`, `0x377` for
the second) and converts a port into a BAR index and an offset: the offset is the port's low four bits, and the BAR index comes from a small mask test that
returns BAR 0 for `0x1f0` to `0x1f7` **and also for `0x3f6` and `0x3f7`**, and BAR 2 for `0x170` to `0x177` and `0x376` and `0x377` (no port in these tables reaches the
BAR 1 and BAR 3 answers). So the driver reads and writes only I/O BAR 0 and BAR 2, byte-wide except the 16-bit data register at offset 0, and the
device-control writes it intends for the control block (`0x0a` before a packet command; `0x06` then `0x02` in its channel reset) land on offset 6 of BAR 0 or 2,
which is the device/head register of the command block. Whether the PROM's PCI layer places BARs 0 to 4 as I/O is the PCI root bridge's business and is not
in this driver (still unknown). A packet command writes device select (`unit * 0x10 | 0xa0`), features 0, byte count `0xfe`/`0xff`, command `0xa0`, then
waits for DRQ and sends six 16-bit words of the 12-byte packet. The wait loops poll the status register until BSY clears and DRQ sets, with a 30 microsecond step,
and give up with a timeout. Only target 0 of each channel is used (the device path builder accepts target 0 only).

## Data sheet facts

*SiI0680A PCI to IDE/ATA Data Sheet*, `SiI-DS-0069-C` (November 2006), cited by printed page. Established for the
SiI0680A at chip revision `01`; inferred for the 330's revision 2 part.

- **Register map** (section 9.1, Table 9-1, pp. 46 to 47): PCI configuration space with the standard header, the
  power-management capability at `60h`, the bus-master and PRD table registers aliased at `70h` to `7Ch`, data transfer
  mode at `80h` and `84h`, system configuration at `88h`, the flash and EEPROM access registers at `90h` to `9Ch`, and the
  per-channel task-file, PIO, DMA and UDMA timing registers at `A0h` to `BCh`. BAR 5 maps the same registers and the FIFO,
  task-file and read-ahead registers of section 9.7.
- **Reset values:** Device and Vendor ID `0x0680_1095`; Class Code and Revision `0x0101_8501`, with the class code set
  by the JP strap (`010185h` for ATA mode, `010400h` for RAID mode) or loaded from an external flash or EEPROM, and the
  revision hardwired `01h`; BAR 0 to 4 `0x0000_0001` (I/O space), BAR 5 `0x0000_0000` and only enabled when the `BA5_EN`
  input is one (memory space, bits 31:8 writable and bits 7:0 hardwired zero, so 256 bytes; the data sheet's initialisation sequence, section 11, gives BAR 5 a 256-byte range, which makes 256 bytes the size, established); subsystem `0680h` with vendor `1095h`,
  loadable from the external memory or programmable through configuration register `40h` bit 0; capabilities pointer
  `60h`; the configuration timing, mode and system registers reset as listed under "Reset values" (section 9.1, pp. 48 to 62).
- **BAR layout:** BAR 0 and 2 are the channel 0 and channel 1 task-file I/O bases (8 bytes), BAR 1 and 3 the control
  and alternate-status bases (aligned 4 bytes), BAR 4 the 16-byte bus-master base, and BAR 5 the memory space for
  "Silicon Image driver specific functions" (section 9.1.5 to 9.1.10, pp. 50 to 52).
- **Bus-master registers** (section 9.7.1, pp. 71 to 72): bit 23 simplex reads zero (both channels can master), bits
  22 and 21 DMA-capable are read-write with no effect, bit 18 is the channel's DMA-completion interrupt (write one to clear,
  and see above for its behaviour when no DMA is running), bit 17 a PCI bus-master error (write one to clear)
  and bit 16 bus-master active; in channel 0's word only, bit 15 is the OR of the two channels' watchdog expiry and bit 14
  a copy of channel 1's interrupt.
- **PRD table and byte count** (sections 9.1.20 and 9.7.2 to 9.7.10): the table address registers hold the PRD table
  base (bits 31:2; bits 1:0 read 0). The PRD entry is 8 bytes (data sheet section 11, Table 11-1, printed pp. 116 to 117; established): bits 31:0 the start address; bits 47:32 the region size, or in large block transfer mode the low 16 bits of the size; bits 62:48 unused, or in large block transfer mode the high 15 bits of the size; bit 63 marks the last entry. Large block transfer mode is entered by starting DMA through the BAR 5 bus master registers at `0x10` or `0x18`, and outside it a region over 64 KB or crossing a 64 KB boundary needs more than one entry. The byte-count register (section 9.7.8, p. 76) reads end-of-table in bit 31, a high count in bits
  30:16 used only in large block transfer mode, and the current DMA byte count in bits 15:0.

The data sheet is the first source for the class-code and subsystem questions the "Not known" table lists; they are
now answered for the SiI0680A (see below) and stay open for the 330's part.

## Register map

See the first bullet under Data sheet facts and the driver-visible views under "PCI configuration registers the driver
touches" and "Task file, bus-master DMA, interrupts". This repository holds no `registers.toml` for the part.

## Reset values

See the second bullet under Data sheet facts for the identification registers. The driver-visible configuration registers
reset as follows (data sheet, established for revision 01; the 330's revision 2 is not described):

| Register | Reset |
|---|---|
| `0x80`, `0x84` | `0x22` (both devices in "normal DMA" mode) |
| `0x88` | `0`; bit 16 (`0x8a` bit 0, BA5 enable) reflects the `BA5_EN` pin and clock select (`0x8a` bits 5:4) is `00`, 100 MHz |
| `0xa0`, `0xb0` | `0x6515_0100` (9.1.31, p. 59): timing word `0x6515`, byte `0xa1` bit 0 set. The field list at 9.7.33 (p. 89) gives bits 08:04 as reserved and read zero, so the sheet disagrees with itself on that bit; unknown which holds, and no driver depends on it (it would be settled by a config read of a real part before any driver write). `0xa0` bit 0 follows the cable pin and `0xa1` bit 3 the drive's interrupt line, both idle (0) at reset |
| `0xa4`, `0xb4` | `0x62dd_62dd` |
| `0xa8`, `0xb8` | `0x4392_4392` |
| `0xac`, `0xbc` | `0x4009_4009` |

The pending bit (`0xa1` and `0xb1` bit 3) is not a stored bit: it is the drive's interrupt line, so it is 0 after reset when the
drive's interrupt request is idle (inferred from the sheet's "real-time status" wording). The driver's own init values (`0x328a`, `0x62dd62dd`, and so
on) are written over these.

## Bring-up sequence

The Linux bring-up is in "PCI configuration registers the driver touches" and the Altix PROM's in "What the Altix
PROM's driver uses" (both established). The data sheet adds that the clock source and BAR 5 enable are set by
the `BA5_EN` and strap inputs at reset, which a board fixes. The old Linux driver's use of BAR 5 on the 330 shows that
`BA5_EN` was set there (inferred).

## Byte order

Not applicable: the part is a little-endian PCI function whose PRD table is read by DMA as 32-bit words, and the
Altix 330 host is little-endian IA-64 (inferred). Neither source describes a swap.

## Error behaviour

Bus-master error and watchdog status bits are in the Bus-master registers bullet above; a PCI bus error is also
reported in the PCI Status register (established, data sheet p. 72). After an interrupt, status bits 18:16 (the status
byte's bits 2:0) read `100` for normal completion, `001` while the transfer is in progress, `010` for a memory
transfer error; with no drive error, `000` means the PRD table was smaller than the drive's transfer and `101` that it
was larger (11.8, p. 113; established for the SiI0680A). What the part does on an ATA error is the drive's
status passed through the task-file registers (established, "Task file, bus-master DMA, interrupts").

## Timing and ordering

The Linux driver's cable and clock programming order and the PROM's 30 microsecond status poll are described in the
sections above (established). The data sheet gives the flash and EEPROM clock periods and the PCI-reset to
auto-initialisation delay (660 ns, p. 43) but no ATA timing beyond the programmable timing registers.

The watchdog (off by default) covers PIO task-file accesses: enabled by `0xa1` bit 5 and with IORDY monitoring on, if the drive holds IORDY negated
for 256 PCI clocks (about 7.75 us) the chip completes the access, whose data is invalid, sets the timeout latch and,
if `0xa1` bit 6 is set, interrupts (9.7.33, p. 89; 11.6, p. 111; established for the SiI0680A). Both Linux drivers enable
it, with its interrupt and IORDY monitoring, through the `0x72` they write to `0xa1` and `0xb1` (established).

## Revision differences

The data sheet is for revision `01` of the SiI0680A, whose revision history notes that "errata for chip Revision 00"
were removed and the register defaults changed to match revision 01 (data sheet revision history, p. 2). The 330's part
reports revision 2 (established), a revision the data sheet does not describe. What changed is unknown; it would be settled
by a later Silicon Image data sheet or errata for revision 2.

## Errata and driver workarounds

The held data sheet lists no errata for revision 01 (see Revision differences). The driver-side workarounds are:
`pata_sil680` reads the bus-master command byte after writing a command, to flush the posted write
(`sil680_sff_exec_command`); and both drivers move a 100 MHz or disabled IDE clock to 133 MHz at setup (see "PCI
configuration registers the driver touches"; established).

## Board wiring

On the 330 the part is the "Silicon Image PCI to IDE" bridge on a 33 MHz PCI segment behind a PCI bridge, wired to one
ATAPI DVD-ROM as primary master, with one interrupt line shared by both channels and BAR 5 memory decode enabled (see
"What the real 330 showed" and the data sheet's `BA5_EN` input). The strap values (JP, `BA5_EN`, clock) are not printed
by any source and would be settled by the board schematic or a `lspci -nnvv` of a 330.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Task file, bus-master DMA, interrupts](#task-file-bus-master-dma-interrupts) |
| DMA and descriptor formats | [Data sheet facts](#data-sheet-facts) and [Task file, bus-master DMA, interrupts](#task-file-bus-master-dma-interrupts) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [What the Altix PROM's driver uses](#what-the-altix-proms-driver-uses) |
| pixel formats and arithmetic | Not applicable: an ATA controller carries no pixel data |
| algorithms | Not applicable: the host-visible part has no hash, CRC or filter beyond the ATA CRC the drive and the UDMA link define |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Not known

| What | What would settle it |
|---|---|
| Real prog-if byte and whether the class is `0x0101` on the 330 (two cases fit the console, above; the SiI0680A data sheet's default is `010185h`, inferred to carry over), subsystem ids (data sheet default `1095:0680`, replaceable from the board's flash or EEPROM) | `lspci -nnvv` of a 330 |
| Whether the 330's revision 2 part drops `0xa1` bit 3 and bus-master bit 2 on a task file status read as the SiI0680A data sheet says (bit 3 drops; a latched bit 2 stays), and whether the interrupt-block bits (`0x8a` bits 7:6) affect bit 3 and bit 2 | a register trace of a real part |
| Whether bus-master status bit 2 outside DMA is the live line (9.7.1) or a latch (11.6, 11.9) | the same trace, during a PIO command |
| Whether I/O BARs 0 to 4 are assigned by the PROM (BAR 5 is 256 bytes by the data sheet, inferred for the 330) | the same `lspci -vv`; `/proc/ioports` of a 330 |
| Whether the 330's part comes up at 100 MHz (the SiI0680A data sheet's reset, which fits the console), and the cable-detect bit | the debug lines `sil680: BA5_EN = ... clock = ...` that `pata_sil680` prints at debug level; `hdparm -I` |
| DMA mode of the DVD-ROM, whether the secondary channel has a device | the rest of the same boot log; `dmesg` of a 330 |

Not yet independently reviewed.

## Cold read

Last read at d24b4d56c5cb on 2026-12-24: 12 gaps fixed, 9 hardware-only, 18 model approximations listed below.

- Class `0x0101`, prog-if `0x85` and subsystem `1095:0680` are the data sheet resets, used for the 330 (unknown there).
- BAR 5 is not built, so the model has no 256-byte memory BAR; the 330 used BAR 5.
- `0x8a` bit 0 (BA5 enable) stores writes; on the part it is read-only and follows the BA5_EN pin.
- `0xa0`/`0xb0` reset to `0x65150000`, so `0xa1` bit 0 resets to 0; the data sheet's reset value and field list disagree on that bit.
- `0xa0`/`0xb0` store every written bit; bits 0 and 1 should be read-only and bits 7:4 read 0. Channel reset and tri-state do nothing.
- `0xa1`/`0xb1` bit 2 (virtual DMA interrupt) reads 0 and never sets.
- `0xa1`/`0xb1` bit 4 (watchdog timeout latch) never sets; writes are dropped.
- `0x80`/`0x84` store all bits; only bits 5:4 and 1:0 store on the part.
- `0xac`/`0xbc` store bits 24:23 and 8:7, which read 0 on the part.
- `0x88` module resets and the `0x8a` bits 7:6 interrupt blocks store and have no effect.
- Bus-master status bit 2 outside DMA is the line (9.7.1's reading; the 11.6 and 11.9 latch is not modelled).
- Bus-master status bit 2 during DMA can show a latch left by an earlier PIO interrupt (the IDE core latches every one).
- BAR 4 bytes 1 and 3 read 0 and drop writes; byte 1 holds channel 0 software data on the part.
- BAR 4 command bit 3 is stored, but the transfer direction comes from the ATA command.
- Task-file access is not terminated (target-abort) while the BAR 4 start bit is set.
- 8 and 32-bit accesses to the task-file data register are logged and ignored (reads give ones); the part accepts both.
- nIEN and SRST at the control block follow the standard IDE core; SRST is untested.
- No capability list at `0x60`, no `0x70` to `0x7c` alias, no flash or EEPROM behind `0x90` to `0x9c`, no `0x40` header write enable; `0x0c` stores 255, which the part reads back as 63.
