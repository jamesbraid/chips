# Silicon Image SiI680 (PCI0680) ATA/133 controller (Altix 330 DVD-ROM), under pata_sil680 and the old siimage driver

The SiI680 is Silicon Image's PCI to ATA/133 bridge, the Altix 330's DVD-ROM controller. Mode: **no-spec**. Silicon Image's data sheet is not held; Alan Cox's driver header calls the documentation "publicly
available" but it is not in our holdings. What follows is what two Linux drivers do and what a real Altix 330 printed.
The drivers are not a hardware reference.

The part is the "Silicon Image PCI to IDE" bridge that Figure 3-4 of the Altix 330 guide draws on a 33 MHz PCI segment
behind a PCI bridge and wires to the DVD-ROM (`p.76@007-4790-001`). Its place on the board and the other base I/O parts
are on [the Altix 330 onboard devices page](../../platforms/sn2/altix-330-onboard-devices.md), which also defines the six
ratings used here: **established**, **observed**, **software expectation**, **inferred**, **approximation**,
**unknown**.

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

## Short answer

| Question | Answer | Rating |
|---|---|---|
| PCI ids | `1095:0680` (Silicon Image, formerly CMD Technology; "PCI0680 Ultra ATA-133 Host Controller") | established for the name (`pci.ids`); software expectation for the match (`sil680[]`, `pata_sil680.c@c339f4010dea`, `PCI_VDEVICE(CMD, PCI_DEVICE_ID_SII_680)`) |
| Present on a real 330 | bus `0000:d1`, device 4, function 0, INTA, one IRQ shared by both channels | observed (the 330 console) |
| Chip revision | 2 | observed (`SiI680: chipset revision 2`) |
| Clock | 133 MHz base clock in the status register after the driver's setup | observed (`SiI680: BASE CLOCK == 133`) |
| Mode | PCI native mode on both channels | observed (`100% native mode on irq 63`) |
| Register access used on the 330 | memory-mapped through BAR 5 (`MMIO-DMA`) | observed, with the old IDE driver |
| Register access used by `pata_sil680` | I/O ports from BARs 0 to 4, except on the Cell | software expectation |
| Drive | one ATAPI DVD-ROM, primary master (`hda: MATSHITADVD-ROM SR-8178`) | observed |
| DMA | bus-master DMA, 32-bit PRD table; the driver restricts DMA to 32 bits | software expectation |
| Class code, prog-if value, subsystem ids, BAR sizes | not seen | unknown |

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
  came up at 100 MHz and accepted the switch, or came up at 133, is not shown.
- "100% native mode" means the programming interface byte already had both channels in native mode, or the driver
  switched them (the native-mode switch is `drivers/ide/setup-pci.c@4d856f72c10e` lines 35 to 55, the message line 524). The chip's prog-if
  is therefore one of the values with bits 0 and 2 set, directly or after a write: **unknown which**.
- `MMIO-DMA`: the driver found BAR 5 non-zero (or the BA5 enable bit set in config register `0x8a`) and mapped it
  (`siimage_init_one`, line 736). The two port ranges printed are 8 bytes at BAR 5 + `0x80` (task file) and the
  byte at BAR 5 + `0x8a` (control). `0xc0000008c0400000` is the kernel's uncached mapping of BAR 5 in the PIC's window, not a
  PCI address.
- The only device found was the DVD-ROM on `hda`, primary master. Nothing was reported on the secondary channel; the
  console cuts off before any DMA mode line, so the negotiated mode is unknown.

## PCI identity and BARs

- Vendor `0x1095`, device `0x0680`. Software expectation: the sole table row of both drivers. Established name:
  `pci.ids` lists `1095` as "Silicon Image, Inc. (Was: CMD Technology Inc)" and `0680` as "PCI0680 Ultra ATA-133 Host
  Controller" with one subsystem entry `1095:0680` "SiI 0680 ATA/133 Controller". Whether the 330's part carries that
  subsystem id is unknown.
- Neither driver reads the class code; the IDE class is implied. Native mode needs prog-if bits 0 and 2 set. If the
  bits read 0 the generic IDE setup tries to set them by writing prog-if `|5` when the capable bits (1 and 3) are set
  (`setup-pci.c`, line 49). The chip's native-mode capability is therefore established as the driver's expectation
  only.
- BAR 0 and 1: channel 0 task file (8 bytes) and control (4 bytes, address + 2), BAR 2 and 3: channel 1, BAR 4:
  bus-master DMA registers (16 bytes; 8 per channel). These are the standard native PCI IDE BARs, I/O space. BAR 5 is
  a memory BAR. The 330 console proves BAR 5 exists and is decoded as memory; its size is not printed. The old driver
  touches BAR 5 offsets up to `0xf4`, so it is at least `0x100` bytes (inferred from the offsets used). Real sizes:
  **unknown**.
- On SN2 a device's BARs are handed to the kernel by the PROM as mapped addresses (`sn_io_slot_fixup`,
  `arch/ia64/sn/kernel/io_init.c@4d856f72c10e`, line 178 onward; the size is the span the PCI probe found). A model
  therefore needs working BAR sizing for the BARs a driver uses. Whether the 330 PROM assigns I/O BARs 0 to 4 is
  unknown; `pata_sil680` on ia64 needs them, the old driver did not. The 4700 uses the same driver on SGI's ia64
  hardware, per a SUSE YES hardware bulletin that lists "Silicon Image SiI 0680" with `pata_sil680.ko` (bulletin 124841,
  2009-04-15; it is an Altix 4700, not a 330).

## PCI configuration registers the driver touches

Offsets from `pata_sil680.c@c339f4010dea` (`sil680_init_chip`, `sil680_set_piomode`, `sil680_set_dmamode`,
`sil680_cable_detect`, `sil680_sff_irq_check`) and, for BAR 5 aliases, `drivers/ide/siimage.c@4d856f72c10e`. Software
expectation throughout. The driver reads back what it writes, so a model needs real storage for each.

| Config offset | Channel | Use |
|---|---|---|
| `0x0c` (cache line size) | both | written 1 (revision non-zero) or 255 (revision 0) at init |
| `0x80`, `0x84` | 0, 1 | mode mask: a 2-bit field per device at bit `4 * devno`: 1 PIO with IORDY, 2 multiword DMA, 3 UDMA, 0 PIO without IORDY. Written 0 at init. |
| `0x8a` | both | bit 0 BA5 enable (BAR 5 usable); bits 5:4 clock: `00` 100 MHz, `01` 133 MHz, `10` PCI clock x2, `11` disabled. Init: `00` is changed to `01` by writing `0x10` ORed in; `11` is changed by clearing bit 5. `10` and `01` are left. Read after the write to pick UDMA limits; if the field still reads `11` after that write, `pata_sil680` fails the probe with `-ENODEV`, so a model must let the write take. |
| `0xa0`, `0xb0` | 0, 1 | bit 0: 80-conductor cable detected (read). The same word's bit `0x0200` is IORDY enable, set or cleared by `set_piomode`. |
| `0xa1`, `0xb1` | 0, 1 | written `0x72` at init. Read: **bit 3 is the interrupt-pending flag** that `sil680_sff_irq_check` uses on every interrupt (`val & 0x08`). |
| `0xa2`, `0xb2` | 0, 1 | task file timing, word: `0x328a` at init, then the value for the lower PIO mode of the two devices: `0x328a`, `0x2283`, `0x1281`, `0x10c3`, `0x10c1` by mode 0 to 4 (the mode 2 value differs from the data timing word's `0x1104`) |
| `0xa4`/`0xa6`, `0xb4`/`0xb6` | device 0 / 1 | data (PIO) timing word per device; `0x62dd` at init, `0x328a`, `0x2283`, `0x1104`, `0x10c3` or `0x10c1` by PIO mode 0 to 4 |
| `0xa8`/`0xaa`, `0xb8`/`0xba` | device 0 / 1 | multiword DMA timing; `0x4392` at init, `0x2208`, `0x10c2` or `0x10c1` by mode 0 to 2, `0x10c1` when the device uses UDMA |
| `0xac`/`0xae`, `0xbc`/`0xbe` | device 0 / 1 | UDMA timing; `0x4009` at init; the low six bits (mask `0x3f`) take a table value by mode |

UDMA timing values written into the low six bits, by UDMA mode 0 to 6: 133 MHz clock `0x0f 0x0b 0x07 0x05 0x03 0x02 0x01`,
100 MHz clock `0x0c 0x07 0x05 0x04 0x02 0x01` and `0xff` for mode 6 (not available). The driver picks the table from
`0x8a` bits 5:4: zero means the 100 MHz table and a 100 MHz mode limit (`UDMA5`); anything else means the 133 MHz table.
A model that ignores the timing contents must still keep them and hand back what was written, as the driver does
read-modify-write on the UDMA word.

In the old driver's memory-mapped path the same registers sit in BAR 5 at the offsets
`siimage_selreg` and `siimage_seldev` compute: base `0xa0 + r` for channel 0 and `0xe0 + r` for channel 1, the
clock byte at `0x4a`, the mode mask at `0xb4` and `0xf4`, and the interrupt-pending byte likewise. Initialisation
writes the same constants (`0x72`, `0x328a`, `0x62dd62dd`, `0x43924392`, `0x40094009`). Whether every config
register has a BAR 5 alias is not known; only the ones listed above are used. Software expectation.

## Task file, bus-master DMA, interrupts

- Task file: eight standard ATA registers per channel, control at offset 2 of BAR 1 or BAR 3. In BAR 5 the channel 0 task
  file is at `+0x80` and the control byte at `+0x8a`; channel 1 at `+0xc0` and `+0xca` (`init_mmio_iops_siimage`;
  `pata_sil680.c` lines 381 to 388 set the same addresses when it uses MMIO, which it tries only on the Cell). The 330 used these.
- Command write: `sil680_sff_exec_command` writes the command register then reads the bus-master command byte, to
  flush the posted write. The read must not have side effects.
- Bus-master DMA: standard PCI IDE: command, status, PRD table pointer per channel (offsets `0x00`, `0x02`, `0x04`
  for channel 0 and `0x08`, `0x0a`, `0x0c` for channel 1). PRD entries are 8 bytes, 32-bit address, up to 64 KiB, the last
  entry marked by bit 31 of its second word. The driver sets a 32-bit DMA mask (`ATA_DMA_MASK`, `pata_sil680.c` line 374) and
  uses `ata_bmdma32_port_ops`. Host memory above 4 GiB is bounced by the kernel. Software expectation.
- Interrupts: one INTx pin for both channels. `pata_sil680` decides whether its channel interrupted from config
  `0xa1`/`0xb1` bit 3, not from bus-master status bit 2. The old driver's task-file interrupt test (`sil_test_irq`) reads
  the same bit, through the BAR 5 alias in MMIO mode, and its DMA interrupt test in MMIO mode reads bus-master status
  bit 2 (`siimage_mmio_dma_test_irq`). A model should drive both bits from the channel's interrupt line, and drop both
  when the host reads the task file status register (inferred: the drivers read the pending bit, none documents its
  clearing rule).
- Devices: ATAPI DVD-ROM as primary master. The driver allows slaves (`ATA_FLAG_SLAVE_POSS`) and sets PIO4, MWDMA2,
  UDMA6 (UDMA5 when the clock field is 100 MHz). The 330's drive was a Matsushita `SR-8178`, an ATAPI DVD-ROM;
  its DMA mode is unknown. Software expectation for the masks; observed for the drive.

## Differences from the Altix 350

- The 350's DVD-ROM hangs off the IOC4's IDE channel on the IO9 card and is driven by SGI's `sgiioc4` driver
  (`platforms/sn2/altix-350-base-io.md`). The 330 uses a standard Silicon Image bridge and a generic driver, and has no IOC4
  in any list read (the 330 guide names none).
- The IO10 option card's SATA is a Vitesse VSC 7174 ([vsc7174](../vsc7174/README.md)); the 330 uses SAS and SATA
  through the LSI part ([lsisas1064](../lsisas1064/README.md)), and has no Vitesse part.
- Nothing in the SiI680's registers matches the IOC4's IDE block, so the IOC4 page does not apply here.

## Not known

| What | What would settle it |
|---|---|
| Class code and prog-if, subsystem ids | `lspci -nnvv` of a 330, or a Silicon Image PCI0680 data sheet |
| BAR sizes, whether I/O BARs 0 to 4 are assigned by the PROM | the same `lspci -vv`; `/proc/ioports` of a 330 |
| Whether the chip comes up at 100 MHz or 133 MHz, and the cable-detect bit | the debug lines `sil680: BA5_EN = ... clock = ...` that `pata_sil680` prints at debug level; `hdparm -I` |
| DMA mode of the DVD-ROM, whether the secondary channel has a device | the rest of the same boot log; `dmesg` of a 330 |
| Whether config registers `0xa0` to `0xbf` have BAR 5 aliases beyond those the old driver uses | the Silicon Image data sheet |

Not yet independently reviewed.
