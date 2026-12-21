# IP53 product configurations: USB, PCI audio, TI bridge, system disk, serial and VPro

This page answers five product questions for the IP53 family (Origin 350, Onyx 350, Tezro): the USB card, the Tezro
PCI parts, the Onyx 350 system disk and serial daughtercard, and which VPro boards each host shipped with. It also
records the PCI interrupt facts available for the Fuel. Each fact carries one grade: **established** (a printed guide
page, or a published capture described generically), **software expectation** (a driver or kernel table), **inferred**,
or **unknown**. **Observed** and **approximation** are as in [AGENTS.md](../../AGENTS.md). Printed page numbers are the guide's own; PDF page numbers are not used.

Captures are described by their public thread or page, not by any local path. Pci.ids names are from the public PCI ID
database snapshot of 2026-10-01.

## Short answers

- **Onyx 350 USB card.** Four USB type A ports on the base module (007-4632-001, Table 3-1, printed p. 51); a
  factory "4-port USB card" (printed p. 47). established. Hinv shows NEC functions `1033:0035` x2 (OHCI) and `1033:00e0`
  at "PCI slot 2" (observed); part, chip and bus slot beyond that are **unknown**, settled by an Onyx 350 `hinv -v` with bus
  and slot or the service parts list. Rear-panel figure puts the card in "PCI 4" (bus 2 slot 2, inferred).
- **Generic OHCI or EHCI on a PIC bus.** The IRIX 6.5.30 USB driver attaches to any PCI function of class 0x0c, subclass
  0x03, programming interface 0x10 (OHCI), whatever the vendor and device IDs. An OHCI function on a PIC bus is
  therefore usable; an EHCI function (interface 0x20) is not attached by that driver. established (driver read, see
  [USB OHCI](../ip35/usb-ohci.md)).
- **Tezro USB.** An optional PCI card on the rack (Table A-3); no onboard OHCI on the IO9 head. Card chip unknown.
- **Fuel INTA to XBridge input (head E).** Software rule established: INTA and INTC of device d drive input d, INTB and
  INTD drive d xor 4 (IRIX, OpenBSD and Linux agree, section H). One boot observed device 2 on input 2. Slot-to-device
  and slot-to-pin board wiring: **unknown**, settled by a Fuel schematic or a `hinv -v` that names a slot's device and
  pin. No third published source gives it. The Linux `d - 1` rule is the PIC branch only (section H).
- **Tezro TI PCI2050 and ICE1724.** Both observed at widget 15 "PCI slot 2" on 4-processor IP53 inventories (700 and
  800 MHz) and the PCI2050 on a deskside PROM boot; VPro V12 on the same records. One-processor, two-processor, IP59 and
  rack placement: **unknown**, settled by an inventory from that form (section D).
- **Onyx 350 disk.** Factory SCSI through the IO9 QLogic `1077:1216` (ISP12160) at IO9 device 3, bus 1 slot 1 (section E).
- **Onyx 350 serial daughtercard.** Carries two PS/2 and three DB-9 ports. It plugs into the IO9 expansion connector on
  the interface board (p. 58), and the IO9's IOC4 supplies those ports (four serial and two PS/2 pins, p. 58), so the
  daughtercard has no PCI function of its own (inferred). Attachment established as stated and drawn (p. 53 figure); part number and any
  buffer chip on the card: **unknown**, settled by a service photograph or parts list.
- **IP53 processor tuples.** Distinct assemblies, not one board at three speeds: one part number maps to one clock
  and cache tuple over counted records ([tezro-fitment](tezro-fitment.md), [R16000 populations](../../devices/r16000/product-populations.md)).
- **Tezro processor identity.** R16000 revision 2.1 at 700 MHz (PRId 0x0f41) and 2.2 at 800 MHz (0x0f42), 4 MB L2 on the
  700 MHz board; printed revision established, raw low 16 bits inferred ([R16000](../../devices/r16000/README.md)).

## A. USB on the IP53 machines

| Product | Answer | Grade and source |
|---|---|---|
| Onyx 350 base module | A PCI card, the "4-port USB card", ships factory-installed with the base compute module. It is one of the module's PCI boards. | established: Onyx 350 Visualization System User's Guide, 007-4632-001, printed p. 47 |
| Onyx 350 USB card part, PCI vendor and device ID, chip, OHCI or EHCI | Not printed in the guide. | unknown |
| Onyx 350 USB functions in a published two-module hinv | Two `USB controller: type OHCI` lines and two USB HID entries (keyboard and mouse). In the PCI list, the entries `1033:0035` (twice) and `1033:00e0` sit in one group printed as "PCI slot 2". | observed: published Onyx 350 hinv, public forum thread 16722294, page 1. pci.ids names: `1033:0035` "OHCI USB Controller"; `1033:00e0` "uPD72010x USB 2.0 Controller" |
| Vendor of the USB functions | NEC (PCI vendor 0x1033). | observed (vendor ID) |
| Chip of the USB functions | Two OHCI functions and a third NEC function. The chips page on IP35 USB reads the pair as the NEC uPD720101 and calls it inferred. The pci.ids name for `1033:00e0` is uPD72010x, which does not match the uPD720101 label. | inferred; unresolved against pci.ids (see claim 4) |
| Card bus, slot and bridge | Not printed. The hinv "PCI slot" number has no bus, and the group's module is not named in the summary. | unknown |
| Port count | The guide says four ports. A pair of two-port OHCI functions would give four. | established (four ports, guide); the two-function split is inferred |
| Onyx 350 IO9 USB, behind the PIC | A listing from an Origin 350 or Onyx 350 prints two OHCI functions at widget 15, "pci id 2". Whether those are the same two-function card as the factory USB card is not settled. | observed listing, as cited on the IP35 USB page (usb-ohci.md, row 1c). Same card: inferred |
| Origin 350 | The Origin 350 guide describes a USB hub on the L2 controller, not a PCI USB card. | established (007-4566-001, USB hub section). A PCI USB card on the Origin 350 is unknown. |
| Tezro | USB is an optional PCI card. The rack guide lists a "USB-A port on optional USB card" (Table A-3; Table A-9 gives the pinout). The tower guide's sample list of PCI options has no USB card. Which USB card, and its chip, are unknown. | established (007-4643-003, Table A-3, printed p. 89; 007-4564-001 PCI options list). Chip: unknown |
| Tezro onboard OHCI | No onboard OHCI on the IO9 head. One capture shows a NEC OHCI function on head 1, slot 3. | as graded on the IP35 USB page (usb-ohci.md, row 1d) |

## D. Tezro configurations

| Form | Processors | PCI TI PCI2050 (104c:ac28) | ICE1724 audio (1412:1724) | Graphics |
|---|---|---|---|---|
| Tower, deskside | 1, 2 or 4 | 4-processor: observed in two IP53_4CPU inventories (below). Deskside: observed in a PROM verbose boot of a deskside Tezro, at widget 15 "PCI slot 2", class 6 subclass 6. The one-processor and two-processor placement: unknown. | 4-processor: observed in the same two inventories at "PCI slot 2". Form not named in those captures. Identity as DM8 option: inferred (see below). | VPro V12 on the 4-processor records. One-processor: unknown. |
| Rack | 1, 2 or 4 | Unknown; no rack capture carries it. | Rack guide lists the DMediaPro DM8 Audio I/O PCI option (007-4643-003, option list). Installed in a rack capture: unknown. | Rack guide: VPro board (printed p. 32). Which V-number in a rack: unknown. |

- **TI PCI2050.** pci.ids names `104c:ac28` "PCI2050 PCI-to-PCI Bridge" (established as the name in the public ID list).
  It appears at "PCI slot 2" in two published four-processor IP53 Tezro inventories: a 700 MHz IP53_4CPU, part
  030-1868-001 rev -C (public thread: graphics collection page, `graphica-hinv`), and an 800 MHz IP53_4CPU, part
  030-1956-002 rev -C (public forum thread 26015). Grade: observed in those inventories.
- **ICE1724.** pci.ids `1412:1724` is "VT1720/24 [Envy24PT/HT]" (established). The chips page for the part says its
  IRIX driver serves the SGI DMediaPro DM8 PCI audio option (software expectation from the driver's registration
  call, and the DM8 link is from the chips DM8 page, not re-read here). On the captures it is an add-in card, so on
  these machines it is inferred to be a DM8 option. It is not onboard.
- **Tezro baseline audio.** The 2006 Tezro tech specs (cached) say the tower has baseline analog audio output, and the
  rackmount takes an analog audio PCI card. Which chip does the tower baseline is unknown. Both boards list the
  "Iris Audio Processor" MAD and RAD in their hinv; whether MAD and RAD are onboard in the Tezro is unknown.
- **Processor variants.** Tower: one, two or four processors, 4 MB caches (007-4564-001, printed pp. 26-30, 38, as
  summarised on the Tezro datasheet). Rack: same processor choices, 8 or 16 GiB, one or two enclosures
  (007-4643-003, printed pp. 21-32).
- **Interface board.** The two- and four-processor board has two XIO slots and eight PCI-X slots in four buses. The
  one-processor board has one XIO slot and four PCI-X slots in two buses (007-4564-001, printed p. 38; the two-bus
  count on p. 29 conflicts with p. 38 and is not settled). Graphics widget: 12 in 13 of 13 Tezro IP53 records, 12
  V12 and one V10 (chips Tezro datasheet, citing the captures).

## E. Onyx 350 system disk and serial daughtercard

- **Factory system disk.** The base compute module ships with a factory-installed SCSI disk drive (007-4632-001,
  printed p. 47). The IO9 card's 68-pin VHDCI Ultra3 SCSI connector supports two internal disks (printed p. 50).
  established.
- **Disk controller and bus.** The IO9 is the first PCI board, bus 1 slot 1 (printed p. 47 and p. 53 diagram).
  Its SCSI adapter prints at "pci id 3" in an Onyx 350 PROM listing, with a SEAGATE ST336753LC at ID 1 (public forum
  thread 16722294, page 1). Observed: IO9 device 3 is the SCSI adapter. The adapter's vendor and device are QLogic
  `1077:1216` in the same listing (observed). The chips IP53 page names that part ISP12160 (its own grade; not
  re-checked here). Bus 1, IO9 device 3, is the attachment.
- **Serial daughtercard.** A factory-installed serial daughtercard carries 2 PS/2 connectors and 3 DB-9 serial ports
  (007-4632-001, printed p. 50). established.
- **Daughtercard part and chip.** Part number, serial chip and the bus it hangs from: unknown. The printed diagram
  (p. 53) shows it on the interface board beside the PS/2 and serial ports.
- **Where it attaches.** The Onyx 350 guide says the interface board has IO9 expansion connectors that join the serial
  daughtercard (p. 58), and that the IOC4 supplies four serial and two PS/2 ports of which three serial and the PS/2
  ports sit on the daughtercard (p. 58): the card hangs off the IO9's IOC4, established as stated. 
  The Tezro rack guide notes that serial ports 2, 3 and 4 and the keyboard and mouse reside on
  a daughtercard (007-4643-003, footnote to the I/O table). That is established for the Tezro. The Onyx 350 case is the
  guide statement above. The IOC4 is IO9 device 1.
- **Which IOC4 UART drives which connector.** The IOC4's four UARTs are identical (same block stride, [ioc4 page](../../devices/ioc4/README.md)), and the
  guides name only the connector split (one DB-9 on the IO9, three on the daughtercard; serial 2, 3 and 4 on the daughtercard). No
  held document or binary maps a UART number to a connector: unknown. Grade: unknown. Smallest read-only test: connect a transmitting
  serial source to one DB-9 at a time and read, on a running IRIX, which `/dev/ttyd*` or IOC4 UART (by its line status register,
  BAR0 + 0x380 + 8n + 5) shows received data; no write to the machine is needed.

## F. VPro V6, V8, V10 and V12

| Product | Boards printed in the guide | Grade and source |
|---|---|---|
| Fuel | VPro V10 (32 MB) and V12 (128 MB). V6 and V8 are not in the guide. | established: Fuel Visual Workstation Hardware User's Guide, 007-4480-001 (options list, printed p. 42) |
| Octane2 | The guide says "VPro graphics" and gives no V-number in its text. V12 on Octane2 is supported by the owner's inventory, which is private and cannot be cited here. | 007-4207-002: established (no V-number). Octane2 V12: unknown from published sources |
| Tezro | VPro V12 on the tech-spec page. Captures: 12 V12, one V10 in 13 IP53 records. V6 and V8: unknown. | established: 2006 Tezro tech specs (cached); captures as cited in the Tezro datasheet |

- V6, V8: not on any host page here. The parts list (2026 snapshot) names V6 030-1403, V8 030-1404, V10 030-1655
  and V12 030-1611, but it does not name hosts. Its part numbers are a parts list, not a host statement.

## B. Fuel PCI interrupt wiring

Status: physical wiring unknown; the software rule is resolved in section H.

- **Physical wiring.** unknown, would be settled by a Fuel schematic or an IRIX `hinv -v` naming each slot's device and pin. The Fuel guide (007-4480-001) has no interrupt routing table. No schematic is held.
- **Software expectation, Linux.** The Linux IP35 PCI layer (`arch/mips/pci/pci-sgipic.c` in the Library's linux-ip35
  tree) maps each PCI interrupt pin to a bridge input through the slot index. The IP53 manual page reads that as INTA
  of device d going to input d minus one, but that branch runs only for a PIC; section H has the XBridge rule.
- **Software expectation, IRIX (as graded on the existing XBridge page).** The chips page on Origin 300 head E says
  INTA and INTC of device d go to input d, and INTB and INTD go to input d xor 4. For INTA and INTC the two readings differ by one device
  number; for INTB and INTD they differ more. Neither is reconciled against a capture here.
- **Fuel USB.** The single-function OHCI on the Fuel uses INTA, and its input is its device number (chips IP35 USB page,
  row 2). That is inferred for the Fuel from the Origin 300 IO-8 case.
- **Naming.** The chips USB page calls the Fuel IP34, and the chips tree keeps it under platforms/ip34. The QEMU
  IP35 manual page calls the Fuel IP35. Which name the board takes is not settled here.
- **Missing for this question.** A Fuel slot-to-device table, a board-level route or schematic, and an IRIX `hinv -v` or
  `ioconfig` capture that names each slot's device and pin. The OpenBSD IP35 interrupt table was not read.

## G. Onyx 350 USB card interrupts

Question: which PIC input does each interrupt pin of the USB functions at configuration device 2 reach, and what
pin does the chip report for each function. "Device 2" is the configuration device number that `hinv` prints as
`pci id`. On a PIC bus 0 the PIC itself is configuration device 0, so OpenBSD's logical device number is one less.

**The chip (if the card carries a µPD720101).** Whether the card is this part is unknown (section A).

| Function | Core | Interrupt Pin (config `0x3d`, read-only) | Grade |
|---|---|---|---|
| 0 | OHCI #1 | 01h, INTA | established, one reader |
| 1 | OHCI #2 | 02h, INTB | established, one reader |
| 2 | EHCI | 03h, INTC | established, one reader |

- Source: µPD720101 User's Manual S16336EJ4V0UM00 (4th edition, September 2004; public copy at
  bitsavers.informatik.uni-stuttgart.de, sha256 `e905a4342aa303d16e5231f1192147fcc83c542ba149f716cea42f7ac27ee17b`), sections 4.1.1 to 4.1.3, the configuration header
  table. The data sheet S16265EJ4V0DS pins INTA0 to OHCI #1, INTB0 to OHCI #2 and INTC0 to EHCI (pin functions and
  block diagram). The chip has no INTD pin.
- The register values and the EEPROM byte map below come from one reading of the user's manual. A second
  reader could not fetch it (bitsavers answered 403), so they and the manual's sha256 are not re-checked. The
  data sheet's pin names (INTA0, INTB0, INTC0 only) are checked.
- The register is read-only, and its default is the value the chip reports after power-on (established).
- No strap or EEPROM changes it. The EEPROM byte map (user's manual chapter 8, Table 8-1) covers subsystem IDs,
  Min_Gnt, Max_Lat, PME support, Aux current and EXT1/EXT2 bits, not `0x3d` (established for the 4th edition). The 5th
  edition, S16336EJ5V0UM00, was not read. The data sheet's block diagram says INTB0 and INTC0 "can be shared with
  INTA0 through BIOS setting" and marks it "(Planning)" (established as a planned feature; not in this revision).

**The PIC side (software expectation, not wiring).** Configuration device `d` on a PIC bus has slot `s = d - 1`:

| Function | Pin | PIC input | Grade |
|---|---|---|---|
| OHCI #1 | INTA | 1 | software expectation |
| EHCI | INTC | 1 (shared with INTA) | software expectation |
| OHCI #2 | INTB | 5 | software expectation |
| (none) | INTD | 5 (shared with INTB) | software expectation |

- INTA and INTC give input `s`, and INTB and INTD give `(s + 4) & 7`. The PROM 6.210 pin formula and the IRIX 6.5.30
  `pcibr_intr_bits` rule are as recorded on [devices/pic](../../devices/pic/README.md) and the
  [IO9 wiring question](../../questions/ip35-io9-pci-wiring.md). The OpenBSD `xbridge.c` rule gives the same inputs on
  PIC bus 0: the configuration accessors add one on PIC bus 0 (lines 1034 to 1037 and 1116 to 1119), so the logical
  device is the configuration device minus one, and `xbridge_intr_map` (lines 1280 to 1283) uses the logical device
  for an odd pin and the logical device xor 4 for an even pin.
- The board wiring of INTA and INTC is inferred. The wiring of INTB and INTD is unknown. Smallest read-only test for INTB: with the card in the slot, read the PIC's interrupt status register (that the read does not clear anything is not established here) while only the card's OHCI #2 function is generating interrupts, and see whether input 5 or input 1 shows. A board net list or photograph also settles it.
- The XBridge rule on [the head E page](../ip35/origin300-head-e-option-slots.md) (input `d`, not `d - 1`) is for XBridge,
  not the PIC. Linux's `bridge_map_irq` (`arch/mips/pci/pci-xtalk-bridge.c`, commit `bf4afc53`, lines 435 to 464 and
  the defaults at lines 700 to 704) is also the Bridge rule: input `slot` for pins A and C and `slot ^ 4` for B and D.
  Mainline Linux has no PIC driver that was read, so Linux gives no PIC evidence.
- The current model puts INTA of configuration device 2 on PIC input 1. That agrees with the PIC rule above and with
  the OpenBSD PIC numbering. It is a software expectation, not a board measurement.

## Claims to check

1. The Onyx 350 base module has a "PCI 4-port USB card" (007-4632-001, printed p. 47). Read the page, not this summary.
2. The factory SCSI disk sits on IO9 device 3, bus 1 (listing for "pci id 3" plus p. 47 and p. 53).
3. The Tezro optional USB card appears at 007-4643-003 printed p. 89 (Table A-3, which points to Table A-9 on p. 99 for the pinout).
4. The NEC USB pair in the Onyx 350 listing is uPD720101 (chips IP35 USB page, row 1c). pci.ids has `1033:00e0` as
   uPD72010x, so the chip label is unsettled.
5. The ICE1724 in the Tezro captures is a DM8 option (chips ice1724 page; the DM8 link is not re-read).
6. Fuel is IP34 in chips and IP35 in the QEMU manual page (naming conflict).
7. INTA goes to input d (chips origin300 head E page) or to input d minus one (Linux, manual page ip53). These are not reconciled.

## Unknown, and what would settle it

- USB card part, PCI ID and chip on the Onyx 350, and its bus and slot: a published hinv with `hinv -v` bus and slot
  output for a module carrying the card, or the service guide's parts list.
- Tezro TI PCI2050 and ICE1724 on one-processor and rack forms: a published rack or one-processor inventory.
- Daughtercard part, serial chip and attachment: a published Onyx 350 service photograph or part list.
- V6 and V8 on Octane2, Fuel and Tezro: a published product guide or inventory that names the board.
- Fuel PCI INTx table: a Fuel `hinv -v` or `ioconfig` capture, a Fuel board route, or the OpenBSD IP35 table.

## H. Fuel PCI interrupts

Question: which XBridge input does a Fuel PCI slot's INTA drive. Software expectation: INTA of device d goes to input d.
Physical routing from each slot to the board is still unknown.

- **The Linux `d - 1` rule is the PIC branch only.** `pci-sgipic.c` in the linux-ip35 tree (last changed in 5fca4b63bdc5)
  uses `PCI_SLOT - 1` only when `is_pic` is set (lines 395 to 399; set to 1 at line 224, to 0 at line 315). The Fuel is
  XBridge, so this does not apply, assuming its bridge goes through `bridge_probe` (inferred from the function names). Software expectation.
- **Linux XBridge and Bridge rule.** `pci-xtalk-bridge.c` in the linux-sn2 tree (commit bf4afc53b77a), lines 703 and 704:
  input `slot` for pins A and C, `slot ^ 4` for pins B and D. That is the default; board overrides were not checked.
  The B and D case was added in 2634e5a651e7. Software expectation.
- **OpenBSD XBridge rule.** `sys/arch/sgi/xbow/xbridge.c` at 7011342f6a72, the last commit before bfc185c1fc3 retired
  OpenBSD/sgi, lines 1280 to 1283: odd pin gives device, even pin gives device ^ 4. The code is generic XBridge, not a
  Fuel table. Software expectation.
- **One boot, one slot.** The OpenBSD boot published as "OpenBSD on SGI: a rollercoaster story" prints
  `fxp0 at pci0 dev 2 ... i82550: irq 2` on the widget 14 XBridge (raw page, line 5674). Device 2 used input 2, not 1.
  The print does not show the card's interrupt pin, so this confirms INTA only if the card uses pin A.
- **Not settled.** Board routing for each slot. Which widget 15 slot is device 2 or 3. INTB and INTD on a Fuel, which
  rest on the software rules alone.

The hinv archive (Fuel, Origin 300, Tezro, Origin 350 and Onyx 350 IRIX and PROM records) prints PCI device numbers per bridge widget and bus-slot paths, but no record ties a device number to a physical slot label, so the slot question stays open.
