# Altix 330 onboard devices: open points

Open points from [the Altix 330 onboard devices page](../platforms/sn2/altix-330-onboard-devices.md). Each entry: question,
routes tried, next route. Route tags in brackets.

## Which Broadcom part is the "Broadcom Dual GigE"

[missing source] The 330 guide labels the part and prints no number (`p.76@007-4790-001`). The only boot console of a 330
held shows one PCI device with two functions on INTA and INTB and no driver line. Tried: the guide's text and figure; the
console; Library searches for a 330 `lspci` or `tg3` banner (none held); the Altix 330 `sn2_defconfig` update (names no
chip); SUSE hardware bulletins (none for the 330). Narrowed to a dual-MAC Broadcom part (BCM5704C leads, BCM5704S, 5714 and
5715 not excluded). The SHub 1 PROM's own Broadcom driver lists 5704 ids and no 5714 or 5715 id, which favours the 5704 weakly and does not settle it. Next: `lspci -nn` or the `Tigon3 [partno(...) rev ...]` line from any 330. See
[the BCM5704 page](../devices/bcm5704/README.md).

## Which NEC part, and how the 330 configures it

[missing source] Three functions on INTA, INTB and INTC match the µPD720101's two OHCI cores and one EHCI core exactly, but the
µPD720100A has the same structure and the ids in `pci.ids` do not separate them. The data sheet says the system clock must be
set by BIOS or EEPROM; Linux does not. Tried: the data sheet (`S16265EJ4V0DS`, no ids, no configuration space); the user's manual (chip ids, revisions, BAR sizes and
EHCI capability words, now on the page); `pci.ids`; the Linux drivers. Next: `lspci -nnvv` of a 330 (which part, subsystem
ids, `HCIVERSION`); the PROM's PCI set-up of that device. See [the µPD720101 page](../devices/upd720101/README.md).

## The LSI part's identity values and phy wiring

[missing source] Only the firmware version word, the port count, the request depth and the initiator capability of the 330's
SAS1064 are observed. Not known: PCI revision, memory BAR sizes, whether the chip's firmware is in its own flash, `MsgVersion`,
`GlobalCredits`, `ReplyQueueDepth`, `RequestFrameSize`, `BlockSize`, `ProductID` (IT or IR firmware), the SAS IO Unit page 0
phy table, and how many of the four phys the board wires out. Tried: the console; the guide; Linux's MPI headers and drivers; no
LSI data sheet is held. Next: `/proc/mpt/ioc0/info` and `summary`, `lsscsi -t` and `/sys/class/sas_phy` from a 330; LSI's
LSISAS1064 data sheet and the PCI-X host adapter guide `DB15-000333-02` if they can be added to the holdings. See
[the SAS1064 page](../devices/lsisas1064/README.md).

## The Silicon Image part's class code, BARs and clocking

[missing source] The 330 console gives the revision (2), the base clock (133) and native-mode interrupt use, and shows the
old driver using BAR 5 as memory. The "100% native mode" line fixes only that the class was not "IDE with a
compatibility-mode bit" when the kernel enumerated it. Not known: the real prog-if byte and class code, BAR sizes,
whether the PROM assigns I/O BARs 0 to 4 (current `pata_sil680` needs them on ia64), the DVD-ROM's DMA mode, the
subsystem ids, and whether the chip drops bus-master status bit 2 when the task file status is read. Tried: the console;
both Linux drivers; the Library (no Silicon Image data sheet). Next: `lspci -nnvv`, `/proc/ioports` and the rest of the
boot log from a 330, or the data sheet. See [the SiI680 page](../devices/sii680/README.md).

## The two PCI bridges on the 66 MHz bus

[missing source] The figure draws two PCI-to-PCI bridges carrying the NEC and Silicon Image parts and the console's bus numbers
`d0` and `d1` fit their secondary buses, but no bridge is named and the interrupt rotation they apply is not read. Next:
`lspci -t` and `lspci -nnvv` of a 330; the PIC's per-device interrupt record in the PROM (the call is described on
[the PIC page](../devices/pic/README.md)).
