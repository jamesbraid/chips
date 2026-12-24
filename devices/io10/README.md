# Altix 350 IO10 base I/O card

Also called: the IO10, the later Altix 350 base I/O card (PCI slot 1 of the lowest base module, one per module), which
carries an IOC4 and a Vitesse VSC 7174 SATA controller. The Altix 330 has no IO10; its devices are on
[the Altix 330 page](../../platforms/sn2/altix-330-onboard-devices.md).

Mode: board inventory. No IO10 parts list or schematic is held. The card's place on the riser and the PROM's scan are on
[the base I/O page](../../platforms/sn2/altix-350-base-io.md), and the board facts are on [the IO10 board page](../../platforms/sn2/io10-board.md).
This page records the chips and their wiring as far as the held sources say.

## Short answers

- **The ISP12160 is probably not on the IO10.** The QLogic ISP12160 SCSI controller is the IO9's (the earlier card, which
  also carries an IOC4). Linux's SGI IOC4 driver names the card by what sits on the IOC4's bus at PCI slot 3: an ISP12160
  means IO9, a VSC 7174 means IO10 (`drivers/sn/ioc4.c`, `ioc4_variant`, v2.6.18). The rule tests the ISP12160 first, so it
  cannot show the IO10 lacks one. The guide says the IO10 takes SATA disks and no SCSI internal drives. The absence is
  **inferred** from these; the Linux rule and the SATA wording are each **established** (007-4660-002 p.112, p.115, read through
  [the base I/O page](../../platforms/sn2/altix-350-base-io.md)). See [the IO9 page](../../platforms/sn2/io9-board.md) and [the ISP12160 page](../isp12160/README.md).
- **Chips on the IO10:** an IOC4 (`10a9:100a`, [IOC4 page](../ioc4/README.md)) and a VSC 7174 (`1725:7174`,
  [VSC 7174 page](../vsc7174/README.md)). Established as Linux's variant test; the IO10 variant is picked when the VSC 7174 is on the IOC4's bus at slot 3.
- **Ethernet:** one RJ-45 10/100/1000 port is established (007-4374-001 p.3). Its controller is **unknown**. The
  Broadcom Tigon 3 family is the likely candidate (**inferred**), and the exact device id is **unknown**.
  See [the Ethernet section](#ethernet).
- **USB:** nothing held names a USB controller on the IO10. **Unknown.**

## Parts

| Part | PCI ID | Role on the IO10 | Grade |
|---|---|---|---|
| IOC4 | `10a9:100a` | Four serial ports, the IDE channel, external interrupt, NVRAM and time-of-day (the last two are the IO9 guide's statement; for the IO10 unknown) | established for presence (Linux `ioc4_variant`); blocks reaching the card edge inferred |
| Vitesse VSC 7174 | `1725:7174` | Four-port SATA controller for the internal drives | established (Linux `ioc4_variant`; `drivers/ata/sata_vsc.c`). Revision and subsystem ids: unknown |
| Ethernet controller | unknown | 10/100/1000 RJ-45 port | established for the port; controller unknown (Tigon 3 family inferred) |
| Serial connector | 36-pin MDR | S0 to S3, cable splits to four DB-9 | established (007-4374-001 Table 1) |

No other chip, oscillator, flash part, RTC or EEPROM is named by any held source.

## Where the IO10 sits

- **Slot and bus.** PCI slot 1 of the riser, the bottom slot, bus 1 of the PIC, one card per module.
  Established for the slot (007-4660-002 p.112, p.113; 007-4374-001 p.1). The bus number for the IO10 is inferred from the
  same rule the guide prints for the IO9.
- **Devices on the card's bus.** The VSC 7174 must sit at device 3 on the IOC4's bus for the Linux IO10 test to fire.
  That is the rule, not a measurement of a board: **established** as driver code, **inferred** for the hardware.
- **IOC4 device number.** Inferred from the PROM's window rule (device 1 on the Altix 350 IO9 by the captured SAL output;
  the IO10's placement is not captured). See [the bus table](../../platforms/sn2/altix-350-base-io.md#devices-on-the-pics-buses).
- **Ethernet device number.** Unknown for the IO10. The IO9 IX-brick capture puts the Ethernet at device 4; that is
  inferred for the Altix 350, not established for the IO10.

## Interrupts

The PROM maps device `d` INTA to PIC pin `d - 1` and INTB to `(d + 3) & 7` ([PIC page](../pic/README.md#which-pic-pin-an-inta-to-intd-lands-on-and-what-sal-call-0x02000057-returns-snprom-1054-and-443-shub-1)).
That rule is **established** from the PROM's PCI device information call. Applied to the IO10 it gives pin 0 for an IOC4 at
device 1 and pin 2 for a VSC 7174 at device 3. Both device numbers are **inferred** for the IO10 (above), so the pins are
inferred too. The IOC4's own interrupt routing inside the chip is on [the IOC4 page](../ioc4/README.md).

## Ethernet

The option note says the IO10's RJ-45 port runs at 10/100/1000 Mbit/s (007-4374-001 p.3, Figure 1 p.1). That port is
**established**. The chip behind it is not named by any held document, and the IO10's firmware path does not tell it
apart from the IO9's: the PROM types only Broadcom `1644`, `1645` and `16a7` as gigabit Ethernet, and every SHub 1
build ships only Broadcom's EFI network driver (see [the Ethernet verdict](../../platforms/sn2/altix-350-base-io.md#ethernet-verdict)).
A Broadcom Tigon 3 part is therefore the likely controller (**inferred**). Candidate pages: [BCM5701](../bcm5701/README.md)
(the IO9's, on the Origin 350 capture) and [BCM5704](../bcm5704/README.md). Which one, or whether the IO10 differs, is **unknown**.

What would settle it: an IO10 parts list or board photograph with the chip marking, or `lspci -vnn` from an IO10 machine.

## ISP12160 subsection

This controller is not an IO10 part on the evidence held; it is the IO9's SCSI controller. The absence on the IO10 is
**inferred** (see the short answers). The ISP12160 facts that transfer to the Altix 350 IO9 are on [the ISP12160 page](../isp12160/README.md).

- **PCI id.** `1077:1216`, from `pci_ids.h` and the `qla1280` table (**established**).
- **Revision as SGI shipped it, INTx pin, BUS_CONFIG1 and FIFO or burst settings, the firmware the driver loads, and any
  SN2 byte-swap or 64-bit DMA quirk:** **unknown** for the Altix. The host register and mailbox facts are on
  [the ISP12160 registers page](../isp12160/registers.md); none of them is read here against an SN2 driver.
- **Channel map** (external VHDCI or internal disks): unknown ([the IO9 page](../../platforms/sn2/io9-board.md)).

## Unknown, and what would settle each

- **Ethernet controller part and PCI id.** Settles: IO10 parts list, a board photograph, or `lspci -vnn` on an IO10 machine.
- **Chip revisions** (IOC4, VSC 7174). Settles: `lspci -vnn`, or the chips' own documents.
- **Device numbers** of the IOC4, VSC 7174 and Ethernet part (the interrupt pins follow). Settles: `lspci` from an IO10 machine.
- **USB on the IO10.** Settles: a parts list or `lspci`.
- **Card revision.** Settles: the label on the card or the production record.

## Sources

- SGI, *SGI Altix 350 System User's Guide*, `007-4660-002`, pp.112 to 115, 119 and 122, as read through
  [the base I/O page](../../platforms/sn2/altix-350-base-io.md) and [the IO10 board page](../../platforms/sn2/io10-board.md).
  Not re-read this session: the Library text search returned no hits for the guide.
- SGI, *Important Note: SGI IO10 PCI Option for Altix 350*, `007-4374-001`, pp.1 to 3.
- Linux v2.6.18 `drivers/sn/ioc4.c` (`ioc4_variant`), as summarised by a web fetch of the file. The rule is
  **established** in substance; the exact lines were not checked against the file text in this pass.
- Linux `drivers/ata/sata_vsc.c` and `pci_ids.h` (IDs and the VSC 7174 driver), as cited by the IO10 board page.
