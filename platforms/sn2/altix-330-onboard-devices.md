# Altix 330 onboard devices: the SAS controller, the IDE bridge, the Ethernet pair and the USB host

Part numbers and PCI ids of the Altix 330 I/O parts, in the table below: LSI SAS1064 (`1000:0050`), Silicon Image SiI680
(`1095:0680` rev 2), NEC µPD720101 USB (`1033:0035` and `1033:00e0`, inferred) and a Broadcom dual-MAC GigE part whose number
and device id are **unknown** (BCM5704C `14e4:1648` leads). The guide prints none of them.

The Altix 330 has no base I/O card. Its disks, DVD-ROM, two Ethernet ports and two USB ports sit on the node board behind
one PIC (`p.70` and `p.76@007-4790-001`). This page ties the four onboard parts to the machine: what each is, where it
sits on the PCI tree, which public Linux driver binds it and what that driver needs, and what is still unknown. Each part
has a register-contract page of its own. The machine itself, its guide and the comparison with the 350 are on
[the Altix 330 page](altix-330.md); the 350's base I/O cards are on [the 350 base I/O page](altix-350-base-io.md).

| Part | Contract page | Ids | Rating of the identification |
|---|---|---|---|
| LSI SAS/SATA controller | [lsisas1064](../../devices/lsisas1064/README.md) | `1000:0050`, LSISAS1064, driver line observed | established (part); established (ids) |
| Silicon Image PCI to IDE | [sii680](../../devices/sii680/README.md) | `1095:0680`, SiI680 revision 2, driver line observed | established (part and revision); established (ids) |
| Broadcom Dual GigE | [bcm5704](../../devices/bcm5704/README.md) | vendor `14e4` inferred; device **unknown**, BCM5704C `1648` the leading candidate (the ports are twisted pair, `p.82@007-4790-001`); the PROM's own Broadcom driver lists BCM5704 ids and no BCM5714 or 5715 id (inferred, weak) | inferred, weak |
| NEC USB Host Controller | [upd720101](../../devices/upd720101/README.md) | `1033:0035` (two OHCI) and `1033:00e0` (EHCI), µPD720101 | inferred from three functions and INTA/B/C; the ids are the family's `pci.ids` entries, inferred for the 330 |

## Ratings

This page and the part pages rate every fact on a six-step scale, finer than this repository's three labels
([AGENTS.md](../../AGENTS.md)) so that a model author can see what a fact rests on. They map as follows.

| Rating | Meaning here | Label in AGENTS.md |
|---|---|---|
| established | a published page of a manual, data sheet or ID list says it, cited by page and revision | established |
| established | a named capture from a real Altix 330 shows it; the capture is not a reset value | established as a reading of the capture (the capture is a software-printed log, never a register read) |
| established | what a public driver file does, or the LSI headers shipped with it; the file is read, the chip's behaviour is not measured | established as the file's contents; the behaviour behind it stays inferred (as on [the VSC 7174 page](../../devices/vsc7174/README.md)) |
| inferred | a reasoned reading; the reasoning is on the page | inferred |
| inferred | a choice a model makes that the evidence does not fix | not a fact; never used as one |
| unknown | not settled; the page says what would settle it | unknown |

## Sources

- SGI, *SGI Altix 330 System User's Guide*, `007-4790-001` (2005), printed pages 47, 57 to 61, 69, 70, 75, 76, 78 and 79; the
  base I/O parts are drawn in Figure 3-4 (`p.76`). The guide prints no part number or PCI id for them.
- The debian-ia64 list post "Has anyone ever got Debian to install on an SGI Altix?", message-id
  `64028F45-B91F-4490-A8F2-DB35EC4BF796@chiark.greenend.org.uk` (2005-08-26): a Debian developer's console log of an
  Altix 330 booting SUSE's 2.6.8 kernel (SAL 4.30, Fusion MPT 3.02.18). It is the only boot log of a 330 held. Cited as
  "the 330 console". It prints driver lines for the LSI and Silicon Image parts and the ACPI interrupt line of every
  PCI function; the module list was cut before any Ethernet or USB driver.
- NEC *µPD720101 USB2.0 Host Controller* data sheet `S16265EJ4V0DS` (4th edition, 2004); Broadcom *BCM57XX Host
  Programmer Interface Specification* `57XX-PG105-R` (2008-01-29).
- Linux `c339f4010dea` (current mainline, 2026-10-28) for the drivers; Linux `4d856f72c10e` (v5.3, 2019-09-15) for the
  old IDE driver and the SN2 platform code. `pci.ids` version 2026.09.23.
- The Altix 330 update of Linux's `sn2_defconfig` (message `20051202171441.GB10211@lnx-holt.americas.sgi.com`, Robin Holt,
  2005-12-02): it enables the Fusion SAS driver (`FUSION_SAS=y`, `SCSI_SAS_ATTRS=y`) and leaves `TIGON3=y` as it was. A kernel
  configuration is a build setting, not a statement of the board's contents.

## Where the parts sit

Figure 3-4 of the guide draws, behind the SHub's II block, one PIC with a 133 MHz PCI-X bus (B0) and a 66 MHz PCI bus
(B1), a PCI-X slot and the LSI controller on B0, the Broadcom part and two PCI bridges on B1, the NEC part on a 33 MHz
segment behind one bridge and the Silicon Image part on a 33 MHz segment behind the other. The guide checks against the
picture in [the 330 page](altix-330.md#base-io-parts). The console gives the same layout from the kernel's side:

| Part | Bus and device | Functions and INT pins | Rating |
|---|---|---|---|
| LSI SAS1064 | `0000:01`, device 1 | 1 function, INTA | established |
| Broadcom | `0000:02`, device 1 | 2 functions, INTA and INTB | established |
| NEC USB | `0000:d0`, device 2 | 3 functions, INTA, INTB and INTC | established |
| Silicon Image SiI680 | `0000:d1`, device 4 | 1 function, INTA | established |

- The bus numbers are what the PROM left behind, not a guess: `01` and `02` are consecutive, which fits the figure's B0 and
  B1, and `d0` and `d1` are far above them, which fits the two bridges' secondary buses. Whether `d0` and `d1` sit behind
  bridges on bus `02` is inferred from the figure; the console does not list the bridges. The bridges themselves, their
  vendor and device ids and the interrupt rotation they apply, are **unknown**. A model that wants the same bus numbers
  needs two PCI-to-PCI bridges whose secondary buses are `d0` and `d1`.
- The kernel's interrupt lines read "no GSI" for every function: SN2 hands interrupt routing to the kernel through the
  PROM's per-device record, not ACPI (`sn_irq_info`, `arch/ia64/sn/kernel/io_init.c@4d856f72c10e`), so the IRQ numbers
  the log shows (62 for the LSI, 63 for the Silicon Image) are the kernel's and say nothing about the hardware.
- The PIC pin rule on [the 350 base I/O page](altix-350-base-io.md#interrupt-route-to-the-shub) (INTA to pin `d - 1`, INTB
  to `(d + 3) & 7` for a device `d` on the PIC's own bus) is established for the 350's PIC and inferred for the 330's.
  For devices behind a bridge the PROM first applies the standard bridge swizzle (a card at device `c` turns pin `p` into `((p - 1 + c) mod 4) + 1`; [PIC page](../../devices/pic/README.md#which-pic-pin-an-inta-to-intd-lands-on-and-what-sal-call-0x02000057-returns-snprom-1054-and-443-shub-1)) and then uses the bridge's own device number on the PIC bus. For the SiI680 (device 4 on bus `d1`, INTA, established) INTA is unchanged, so its line is **PIC head-1 pin `d_bridge - 1`**, with `d_bridge` the PCI device number of the bridge whose secondary bus is `d1`: pin 1 for a bridge at device 2, pin 2 for device 3. Inferred: the swizzle table is read in the PROM, but the 330's bridge device numbers are unknown and the PROM was not run on a 330. The NEC part at device 2 on `d0` rotates INTA to INTC, which shares INTA's pin.

## What a model needs for Linux to probe each part

In the order the kernel meets them. Each line is the minimum; the detail is on the part's page.

1. **LSI SAS1064** ([lsisas1064](../../devices/lsisas1064/README.md)): vendor `1000` device `0050`; one memory BAR with the
   system interface registers at `0x00` to `0x93`; Doorbell reading READY (`0x10000000`) at power-up; the doorbell handshake
   for IOCFacts, PortFacts, IOCInit, PortEnable and EventNotification; IOCFacts with the download-boot flag clear,
   `NumberOfPorts = 1`, a non-zero request frame size and credits; PortFacts reporting initiator protocol and a non-zero
   `PortSCSIID`; request and reply FIFOs; config pages: SAS IO Unit 0 and 1, SAS PHY 0, SAS Device 0; one SATA disk. No
   firmware file is ever loaded.
2. **Silicon Image SiI680** ([sii680](../../devices/sii680/README.md)): vendor `1095` device `0680` revision 2, IDE class
   `0x0101` with prog-if bits 0 and 2 set (native mode on both channels; the real byte is unknown), BAR 0 to 5 (I/O for
   0 to 4 and memory for 5), the config registers `0x80` to `0xbf` readable and writable, `0x8a` with the clock field,
   `0xa0` and `0xb0` bit 0 for the cable, `0xa1` and `0xb1` bit 3 for channel interrupt pending, bus-master DMA with
   status bit 2 set on completion and cleared by writing 1, one ATAPI DVD-ROM as primary master.
3. **Broadcom** ([bcm5704](../../devices/bcm5704/README.md)): the BCM5704C ids if that is the part, two functions in one
   device each with a PCI-X capability, config `0x68` chip revision, `0x70` PCISTATE, `0xb8` dual-MAC control, the NIC
   SRAM firmware handshake and signature, an NVRAM interface with the arbitration lock, and an MII PHY at address 1
   reporting id `0x60008190`.
4. **NEC USB** ([upd720101](../../devices/upd720101/README.md)): three functions with class codes `0x0c0310`,
   `0x0c0310` and `0x0c0320`, INTA, INTB, INTC; OpenHCI 1.0a and EHCI 1.0 register blocks; two enabled ports routed one to
   each OHCI core, all to the EHCI core.

## What differs from the Altix 350

| Item | Altix 350 (IO9 or IO10 base I/O card) | Altix 330 (node board) | Rating |
|---|---|---|---|
| Disk controller | QLogic ISP12160 (IO9) or Vitesse VSC 7174 (IO10) at PCI slot 3 | LSI SAS1064, bus `01` device 1 | established for the 350 (`v5.3:drivers/misc/ioc4.c`); observed for the 330 |
| Where the disk controller sits | PIC bus on the riser, by the card variant test | PIC bus B0, PCI-X 133 MHz | established (figure) |
| DVD-ROM | IOC4 IDE channel on the card, `sgiioc4` driver | Silicon Image SiI680, generic PCI IDE driver | established for the 350; observed for the 330 |
| IOC4 | present on both cards | none in any 330 list; the 330 console shows no IOC4 probe | inferred for the 330 (absence in a cut log) |
| Ethernet | one 10/100/1000 port on the card; part **unknown**, a BCM5701 per the Origin 350 IO9 capture | two ports, two functions of one device; part **unknown**, BCM5704C inferred | see [bcm5704](../../devices/bcm5704/README.md) |
| USB host | none on the card; L1 USB port only | NEC µPD720101 (inferred), two ports | inferred |
| PIC | one on the riser, two buses of two slots | one on the node board, B0 and B1 plus two bridges | established for the figure |

The 350 contract pages ([isp12160](../../devices/isp12160/README.md), [vsc7174](../../devices/vsc7174/README.md),
[ioc4](../../devices/ioc4/README.md)) do not apply to the 330. The 350's BCM5701 differs from the 330's part in function
count, NVRAM interface, transceiver and family code, as the Broadcom page lists.

## The two bridges on head 1: held-document check

- **Established:** Figure 3-4 of the guide (printed p. 76, PDF page 100) draws two PCI bridges on the node board. The Broadcom part
  sits on the 66 MHz PCI bus B1 beside them, the NEC part is behind one bridge and the Silicon Image part behind the other, both on
  33 MHz PCI. The figure prints no device numbers.
- **Established:** the printed pages read for this check (47 and 76) give no bridge device number, vendor or device id. The other
  pages named in [Sources](#sources) were not re-read here.
- **Established:** a Library search for a 330 bridge, fixup or device table in the Linux SN2 tree and the Origami fork returned no hit
  (the same search finds the SiI680 at `0000:d1:04.0`, so the search does reach this material).
- **Unknown:** the device number of each bridge on head 1, and so the PIC pin the SiI680 reaches. The rule above gives pin
  `d_bridge - 1`, so the model's PIC input 3 needs a bridge at device 4. No held source gives that number. The swizzle through the
  SiI680's own device 4 leaves INTA unchanged (inferred from the swizzle formula on the PIC page), so only `d_bridge` is open.
  Route: a published 330 boot log that prints the bridge lines (`lspci -t`, or the bridge rows of a 2.6 kernel probe), or a 330
  klconfig or PROM device dump. Neither is held.

## What is still unknown

| Question | What would settle it |
|---|---|
| The exact Broadcom and NEC parts, and the PCI revision of every part | `lspci -nnvv` and `dmesg` of a 330 under Linux (the Altix 350 and IO9 questions are open for the same reason) |
| BAR sizes of every part, the class code and prog-if of the SiI680 | the same `lspci -vv` |
| The two PCI bridges: vendor, device, interrupt rotation | the same `lspci -t` and `-vv` |
| The LSI part's IOCFacts, SAS IO Unit page 0 and SAS Device page 0 contents (phy count wired out, handles, target ids, product id) | `/proc/mpt/ioc0/info` and `summary`, `lsscsi -t` |
| Whether the 330's PROM assigns I/O BARs to the SiI680 | `/proc/ioports` and `lspci -vv` |
| How the NEC clock gets set | the PROM's PCI initialisation of that function; the µPD720101 user's manual `S16336E` |
| Whether a current kernel sees anything different from the 2005 log (SAL 4.30, Linux 2.6.8) | a boot log of a 330 on a current kernel |

Each unknown is also in [the open questions](../../questions/altix-330-onboard-devices.md). Not yet checked by a second reader.
