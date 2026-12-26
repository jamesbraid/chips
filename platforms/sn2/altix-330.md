# Altix 330

The Altix 330 is a 1U Itanium 2 server module that can run alone or be cabled to up to seven others. This page records
what the user's guide prints. It holds no register facts.

Sources: SGI, *SGI Altix 330 System User's Guide*, `007-4790-001` (2005), printed pages; Linux v5.3 as `v5.3:path`; SUSE YES bulletin 100633, "SGI Altix 330" (suse.com/yes/100633.htm, 2008-03-05), read 2026-12-25, for the NIC's model name only.
Grades: see [the SN2 README](README.md). Read: the contents, pp.47, 57 to 61, 69, 70, 75, 76, 78, 79, 81, 82, 85 and 137. Not read:
p.80 (power supply) and the console note, `007-4805-001`. Printed page = PDF page minus 24.

## What is established (007-4790-001)

- One or two Itanium 2 processors, up to 16 GB on 4 or 8 DIMMs, one full-length 64-bit PCI/PCI-X slot (33 and 66 MHz
  PCI, 66, 100 and 133 MHz PCI-X), one or two SATA or SAS system disks, a slim DVD-ROM, one power supply, two Ethernet
  ports, two USB type A ports, an external SAS/SATA connector, one NUMAlink-4 port and one L1 USB port (p.70).
- Up to eight modules, 16 processors in one image, joined either module to module or through an optional NUMAlink-4
  router in a "single-plane" configuration (p.58, and the contents' "Optional Router Configurations", p.61).
- SHub blocks as on the 350: XN, PI, MD, two NI, II and LB (p.79).
- Both onboard Ethernet ports are 10BaseT/100BaseT/1000BaseT twisted pair on RJ-45 connectors (p.82, p.85, p.137).
- The guide names the interconnect "NUMAlink-4" (p.57); the first 350 guide (-001) does not number it, the second (-002) does.
- Node board: eight DIMM slots (p.75). Figure 3-4 (p.76) labels it "IP67 node board" and its node chip "SHub 1.2 ASIC".
  The text calls the chip "Super Hub (SHub)" (p.79) and gives no generation. SGI's `README.snprom` lists the 330 for
  `shub1snprom.bin`, the SHub 1 image: established as SGI's statement ([the SHub table](README.md#which-chip-where)).
- Memory: DIMMs of "double data rate synchronous dynamic random-access memory (DDR1 SDRAM)", four or eight per module, in
  groups of four, up to 16 GB (p.78).
- Base I/O is on the node board, not on a card: the base module has "factory-installed disk drive(s), base I/O, and
  memory" (p.70). Figure 3-4 (p.76) labels an LSI SAS/SATA controller, a Broadcom dual GigE, a NEC USB host controller, a
  Silicon Image PCI-to-IDE bridge for the DVD-ROM, a PIC, a 133 MHz PCI-X bus and 66 MHz and 33 MHz PCI buses. The picture
  matches these labels (the drawn label reads "Silcon Image"). The 133 MHz PCI-X bus (B0) carries the
  internal PCI-X slot and the LSI controller. The 66 MHz PCI bus (B1) carries the Broadcom and two PCI bridges. One bridge
  leads to a 33 MHz segment with the NEC USB host controller, the other to a 33 MHz segment with the Silicon Image bridge
  that feeds the DVD-ROM. The contents list no riser card and no add-in base I/O card.
- L2: "The Altix 330 system L1 operates in (emulated) L2 mode. Need for a separate optional hardware L2 system controller
  has been eliminated" (p.47).

## Differences from the 350

| Item | 330 | 350 |
|---|---|---|
| Enclosure | 1U | 2U |
| PCI slots | 1 | 4 |
| Disks | SATA or SAS | -001: SCSI through the IO9. -002: serial ATA through the standard IO10, SCSI only with the optional IO9 |
| Base I/O | two Ethernet, two USB, SAS/SATA connector on the module | -001: the IO9 PCI card. -002: the IO10 PCI card as standard, the IO9 optional |
| Node board | IP67 (Figure 3-4, p.76), eight DIMM slots (p.75) | IP57 (-001 contents) |
| Memory | DDR1 SDRAM, 4 or 8 DIMMs (p.78) | DDR SDRAM, 4, 8 or 12 DIMMs (-002 p.110) |
| PCI riser | none described | four PCI/PCI-X slots on a riser with a PIC ASIC (-001 p.105) |
| L2 controller | none; the L1 runs in emulated L2 mode (p.47) | up to one (-001 p.71, Table 2-1) |
| NUMAlink ports | 1 | 2 |
| Routerless topology | module to module (two) or router | ring |

The 350 column is from the two 350 guides (007-4660-001 and -002; see [the 350 page](altix-350.md)). The 330 guide does
not name an IO9, IO10 or IOC4. Its base I/O chips are read from Figure 3-4, checked against the picture; a PCI tree
from a 330 would add the PCI ids. Whether the 330's SHub, PIC and L1 firmware match the 350's is unknown;
the L1 packages that name an IP node board for it are not tied to the 330 (sysco `sn2-brick-packages.md`).

## Base I/O parts

Figure 3-4 (p.76, PDF page 100) is the only place the guide names the base I/O chips. It prints no part number and no
PCI ID for any of them. The two parts and their PCI locations below come from a boot console of a real 330, not from
the guide: the Library capture `captures/ia64/altix330-debian-ia64-2005-08-26-boot-console-wb2015.html`, sha256
`98ba4ec045609497893cf880485887d82c64cb2a4d711e776d4d627b3751c476`. That capture is a Wayback copy of a debian-ia64
list post quoting the kernel log (message-id `64028F45-B91F-4490-A8F2-DB35EC4BF796@chiark.greenend.org.uk`,
lists.debian.org/debian-ia64/2005/08/msg00016.html); the capture path does not resolve in the Library as of 2026-11-26. The device IDs are inferred from Linux's PCI and driver ID tables (`include/linux/pci_ids.h`,
`drivers/ata/pata_sil680.c`, `drivers/message/fusion/lsi/mpi_cnfg.h`).

| Name in Figure 3-4 | Where the figure puts it | Part number | PCI vendor:device | Grade |
|---|---|---|---|---|
| LSI SAS/SATA Controller | bus B0, 133 MHz PCI-X; the SAS/SATA II port and the internal disks | LSISAS1064 (`scsi0 : ioc0: LSISAS1064, FwRev=00040200h, Ports=1, MaxQ=203, IRQ=62`); at 0000:01:01.0 (mptbase, IRQ 62) | 1000:0050 (vendor `PCI_VENDOR_ID_LSI_LOGIC`, device `MPI_MANUFACTPAGE_DEVID_SAS1064`) | part observed at 0000:01:01.0; IDs inferred |
| Silicon Image PCI to IDE | 33 MHz PCI behind the other bridge; feeds the DVD-ROM drive | SiI680 (`SiI680: IDE controller at PCI slot 0000:d1:04.0`, chipset revision 2, base clock 133, native mode, driving the DVD-ROM on hda); at 0000:d1:04.0 | 1095:0680 (vendor `PCI_VENDOR_ID_CMD`, device `PCI_DEVICE_ID_SII_680`) | part and location observed at 0000:d1:04.0; IDs inferred |
| Broadcom Dual GigE | bus B1, 66 MHz PCI; the two GigE ports (`p.70`: two Ethernet ports) | BCM5704, copper C inferred from the twisted-pair ports (`p.82`); unknown beyond that | vendor 14e4 (Broadcom, inferred from the name); device 1648 inferred (see below) | part inferred: SUSE's Altix 330 certification (bulletin 100633) names BCM5704 and nothing else. Two functions at 0000:02:01.0 and .1 (INTA, INTB) observed in the console log, no driver line; matching them to this label is inferred. Slot number on B1 unknown |
| NEC USB Host Controller | 33 MHz PCI behind a bridge on B1; the two USB 2.0 ports | unknown | vendor 1033 (NEC, inferred from the name); device unknown | part unknown. Location observed in the 330 console log (a three-function device at 0000:d0:02.0, .1 and .2, no driver line); matching it to this label is inferred from the bridge layout |

The kernel log names no driver for the Broadcom or NEC functions (the module list was cut short), so their
locations do not identify the chips.

**Onboard Ethernet, in plain terms.** Established: two Ethernet ports on the node board (`p.70`), one Broadcom device with
two PCI functions (console, INTA and INTB). Inferred: the part is a Broadcom BCM5704 (dual-MAC, `14e4:1648` for the copper
C variant); the basis is SUSE's certification, which names only the chip family and model, and the PROM's Broadcom driver
accepting `14e4:1648`. The ports are 10/100/1000BASE-T twisted pair on RJ-45 (`p.82`, `p.85`, `p.137`: established), so the part is taken to be the copper one (inferred). Unknown: the PCI ids, revision and bus width on this board, which PIC pin each function uses,
and the PCI bridge that carries bus B1 (its device number is not in any source). The PROM ships the Broadcom UNDI driver
(`drv_b57undi64.efi`, binds `14e4:1648` with any subsystem) and the generic PXE base code. Unknown: whether the 330's PROM
connects that driver at boot, and whether it reads the station address from the NIC or from NVRAM. No PROM read of the
NIC on a 330 was made. Details and sources: [the onboard devices page](altix-330-onboard-devices.md).

Searches that found no part number or capture for these chips:

- The full text of 007-4790-001 (pdftotext): the four labels, the chip families (LSI, SAS, Broadcom, BCM, NEC, uPD,
  Silicon Image, SiI, IDE) and "part number". The only part-number table is the service-tool list.
- Figure 3-4 rendered at 130 dpi: the same labels as the text layer, no numbers.
- Library search: LSI SAS1064/1068 with mptsas; BCM5704 with Altix; NEC uPD720100 with 1033; SiI 3112 with Altix; Altix 330
  with lspci, with ProPack release notes, and with base I/O. No 330 part or capture. The BCM5704 hits were an OpenBSD
  story and another project's BCM5701 note, neither about a 330.
- Held evidence: `sn2-holdings-inventory-20261114.md` and `sn2-bringup-material-20261114.md` name no 330 part. A text
  search of the evidence notes for "altix 330" matched notes, not captures; the other matches were not opened.

Open: the Broadcom and NEC parts and IDs. A boot log or `lspci` from a 330 would settle them. Not yet checked against a
second source.

The register contracts of these four parts, the evidence behind the Broadcom and NEC guesses and what a model needs
for Linux to probe each are on [the onboard devices page](altix-330-onboard-devices.md).

## Source checks

Checked against 007-4790-001 printed pages, and matching: p.57 (NUMAlink-4, Super Hub, up to 16 processors in one image); p.58 (module-to-module or single-plane router, up to eight modules, 16 processors); p.70 (one or two processors, up to 16 GB on 4 or 8 DIMMs, one PCI/PCI-X slot with 33 and 66 MHz PCI and 66, 100 and 133 MHz PCI-X, one or two SATA or SAS disks, slim DVD-ROM, one power supply, one NUMAlink-4 port, one USB L1 port, two Ethernet, two USB type A, external SAS/SATA); p.79 (SHub blocks identical to the 350). The contents entry at p.61 was not opened. The 2005 date and contributor page match.

Base I/O and comparison checks, against Figure 3-4 as a picture (PDF p.100, rendered at 130 and 300 dpi) and the text:

- Figure 3-4 labels match the base I/O bullet: 133 MHz PCI-X bus B0 runs to the internal PCI-X slot and the LSI SAS/SATA controller; 66 MHz PCI bus B1 runs to the Broadcom dual GigE and two PCI bridges; one bridge leads over a 33 MHz line to the NEC USB host controller, the other over a 33 MHz line to the Silicon Image PCI-to-IDE chip, which connects to the DVD-ROM drive. The label reads "Silcon Image". The figure also labels a 1200 MB/s link between the SHub's II block and the PIC, and "NUMAlink 3/4" on the port; the page records neither.
- Text: p.47 L2 quote, p.70 base I/O sentence, p.75 eight DIMM slots, p.78 DDR1 SDRAM in groups of four, p.79 "Super Hub (SHub)" with no generation.
- The 350 column: IP57 in the -001 contents; DDR SDRAM on 4, 8 or 12 DIMMs (-002 printed p.110); the riser with a PIC ASIC (-001 printed p.105); "L2 controller: None to 1" (-001 printed p.71).
- The "IP67" label is on Figure 3-4 (p.76), not on p.75.
- The 350 base I/O rows follow each guide: -002 p.112 says the Altix 350 "is available with either the standard IO10 base I/O card or the optional IO9"; IO10 modules "do not support SCSI internal hard drives" and IO9 cards "do not support SATA drives".

Open:

- The Broadcom and NEC part numbers and PCI IDs. A boot log or `lspci` from a 330 would settle them.
- Whether the 330's SHub, PIC and L1 firmware match the 350's.
