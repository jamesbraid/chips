# Fuel (IP34) board: evidence, population, option slots and L1 identity

What published manuals, public captures and public driver sources establish about the Fuel system board (IP34, IP35 architecture): its population, the PCI slots and their device numbers, the L1 identity it reports, the interrupt indices software sees, and the PROM's configuration lookup. Register behaviour of the Bedrock, XBridge, IOC3, L1 and processors is on their own pages; this page owns the Fuel's population and wiring. Related: [Fuel PROM class paths](../../software/firmware/ip35/prom-fuel-class-paths.md), [Fuel timekeeper](system-timekeeper.md), [IOC3 masks](ioc3-masks-and-driver-expectations.md).

## Evidence

- SGI, *Silicon Graphics Fuel Visual Workstation Hardware User's Guide*,
  `007-4480-001`, printed pages 6, 28, 30–32, 35–38, 42–43, 60, 111–112
  and 127–130. 
- The public Fuel OpenBSD capture (Miod's story page), HTML lines 5519–5541
  and 5664–5688. The capture reports a Fuel with an R14000 CPU, two XBridge heads and
  the PCI devices behind them. At lines 5548–5552 the operator identifies
  the Intel 82550 at widget 14 as an add-in card. 
- The public Fuel IRIX capture (Tingo's console page), lines 107–152,
  426–525. It reports board inventory and shows a serial login on IRIX
  6.5.22. The operator sets `console` to `d` later, during a separate
  installation attempt, so that setting cannot explain the earlier login.
  Its `hinv -vm` at lines 139–146 reports an `IP34` node board, part
  `030-1707-003`, revision G, barcode `MET945`. The same board line appears
  at widgets 14 and 15. These are that machine's reported fields, not raw
  EEPROM contents or a default identity for another Fuel.
- Public Fuel USB records
  separate the photographed revision B `OPTi FireLink 82C861`, Miod's
  OpenBSD `1045:c861` device on an unlabelled board revision, and Tingo's
  revision G `11c1:5802` device. The SGI guide names USS-312. These
  records do not establish one USB controller for every Fuel revision.
- Public serial-console records
  tie the Fuel guide's lower connector labelled Serial 1 to OpenBSD's
  `console=d` setup and a real PROM 6.210 maintenance menu captured on that
  connector at 9600 baud. That PROM run had `console=g`; it does not test a
  6.210 menu with `console=d`.
- The public Fuel L1/L2 session (Graphica's O350 and Fuel notes). Lines
  2027–2041 and 2189–2343 after stripping markup with BeautifulSoup's
  `get_text('\n').splitlines()` distinguish the internal L1 connection from
  an external system serial port and show a stock IP34 PROM 6.211 banner
  through L1/L2. Raw HTML lines 1904–1905 and 2029–2030 place the Fuel
  Bedrock at crossbar widget `0xa`. Near raw HTML line 2025, the author says
  a Fuel board photograph shows a DS1742W-120 package. The
  retained photograph
  has since been checked: its sticker reads `030-1707-005 Rev B`, and the
  package reads `DS1742W-120`. Another caption in the same page says
  `DS1724-120`, at odds with the visible marking. The photograph does not
  identify the processor option.
- The same public Fuel PROM 6.211 capture, raw HTML lines 1904–1921 and
  1957–1963, reports Bedrock module `1 (001c01)` from the system controller
  and the global-master path `/hw/rack/001/bay/01`. The captured board
  revision is unstated. The transcript does not include an L1 `brick`
  response or the encoded I/O brick type.
- Wilhelm Greiner, public `comp.sys.sgi.hardware` message
  `<slrndfs77l.6o9.wilhelm.greiner@sammy.erwo.net>`, 2005-08-13,
  "FUEL Problems?": an IP34 030-1707-003 revision F Fuel with a 600 MHz
  R14000 and 512 MiB reports two 256 MiB standard memory banks numbered
  0 and 1 in `hinv -v`. This is a software inventory, not a DIMM socket
  or raw SPD dump.
- A real Fuel repair session,
  reports
  a 600 MHz R16000, Bedrock revision 2, two 256 MiB software memory
  banks, XBow revision 2, Bridge revision 2 at widgets 14 and 15, SCSI
  at PCI device 1, IOC3 at device 4, and OHCI at device 5 in PROM 6.201
  `hinv -v`. The same owner later names a `030-1707-003` revision H
  motherboard. The capture has CPU configuration and graphics faults;
  neither its part list nor its software inventory exposes raw board
  wiring or register reset values.
- OpenBSD `2df91d80c104636deeef8124252ddd5951b55fbf`,
  `sys/arch/sgi/sgi/ip27_machdep.c` lines 251–290 and `pci/ioc.c` lines
  310–343: the port takes its console UART from firmware configuration and
  enables both IOC3 serial channels on its default IP35 path. This records a
  public software consumer, not a measurement of IRIX or the board wiring.
- At the same OpenBSD revision, `sys/arch/sgi/sgi/ip27.h` lines 43–46
  assigns Fuel product code `0x04`. `sgi/ip27_machdep.c` lines 165–185
  reads bits 15:12 of the board-identification register and applies that
  code. `pci/ioc.c` lines 307–359 and 482–502
  configures a keyboard controller and RTC through an onboard IOC3 when its
  IP35 fallback applies. `dev/iockbc.c` lines 199–225 maps the keyboard and
  mouse registers. `dev/dsrtc.c` lines 124–133 records a DS1742W package
  label seen on Fuel hardware and calls its clock mapping a guess.
  `pci/ioc.c` lines 530–546 asks L1 for the onboard IP35 IOC3's Ethernet
  address. `sgi/l1.h` lines 75–79 and `sgi/l1.c` lines 997–1014 request a
  Fuel DIMM's SPD EEPROM as L1 component `4 + dimm`.
- Public Linux-MIPS `c9bace5bce3ea330dec7696e4bf54b2f48b5cba8`,
  `arch/ia64/include/asm/sn/l1.h` lines 12–21, defines the IP34 L1
  brick-type response code as `0x61` (ASCII `a`). This is a published
  protocol constant, not a captured Fuel L1 reply or a complete I/O
  module ID. The newer public Linux IP35 series (Imre Kaloz, linux-mips,
  2026-10-01), patch 35 ("identify the machine by the L1 brick type"),
  maps brick type `A` (`0x41`) to Fuel and `4` to Origin 300. PROM 6.210's
  type converter accepts raw `4` or `A` and rejects `0x61` in its I/O type
  lookup (see [L1 identity](#l1-identity)).
- Mainline Linux `arch/mips/pci/pci-xtalk-bridge.c` assigns subsystem
  device code `0xc30a` to the IP34 system board when it creates the IOC3
  PCI device. This is a public driver expectation, not a captured Fuel
  configuration-space value; see [the IOC3 board-variant contract](../../devices/ioc3/README.md).
- Public configuration-record sources
  identify board and component flags in Linux
  `db2ddb87143519e20a95aa36c60b36107b736a58`,
  `arch/mips/include/asm/sn/klconfig.h` lines 85–108, and the I/O-brick
  class in published Linux `v2.6.0` at
  `67e9bb60cdf60c3ead23020c96090e722895f47a`,
  `include/asm-ia64/sn/klconfig.h` lines 330 and 387–395. The
  bounded BaseIO 6.210 analysis
  records the software lookup and a replay that stopped on the model. This
  software-path evidence does not measure a physical Fuel record.

## Selected product and supported population

| Property | Evidence-backed value | Boundary |
|---|---|---|
| Board and architecture | Fuel uses the IP34 system board and IP35 architecture. IRIX uses the IP27 kernel family. | These three identifiers have different meanings. |
| Board identity | OpenBSD reads bits 15:12 of a board-identification register and classifies `0x04` as Fuel. | The rest of the word, its reset value and its physical producer are unverified. Origin 300's `0x8001` response cannot simply become `0x4001`. The PROM uses the low nibble to select a row of its CPU-configuration table (established from the PROM 6.210 disassembly). That the nibble is a code the PIMM supplies, which the L1 calls the PSC, is inferred from a public repair account in which L1 1.14.4 reported "Unknown PSC: 9" with a 700 MHz PIMM fitted (the public Fuel repair account). For the `0x4000` product branch, PROM 6.210 adds `0x20` to the nibble and indexes its CPU-configuration table with the result (PROM CPU boot reading, PSC fallback reading). In that table, read from the PROM 6.210 payload, nibbles 4 and 6 both select row 9, the 500 MHz R14000 with 2 MiB secondary cache that the initial configuration fits (established), and every `0x4000`-branch row carries machine type 2. A 500 MHz PIMM would therefore present 4 or 6 (which of the two is unknown; the PROM behaves identically for both). Nibble 1 would select an 800 MHz, 4 MiB row, which disagrees with a fitted 500 MHz processor and makes the PROM report a CPU configuration mismatch. A healthy real Fuel on PROM 6.210 reaches its maintenance menu with no such warning (Tristram Scott, comp.sys.sgi.admin, 2007-07-18, Message-ID `Dkkni.12$r21.11@newsfe6-win.ntli.net`). A real Fuel's `flash -f` prompts "Enter machine type (0)SN1 (1)SN10 (2)SN11 (3)SN12" and its owner enters 2, and the same page lists the shipped Fuel speeds, 500 MHz with 2 MB through 900 MHz with 8 MB, each matching a `0x4000`-branch row (the Graphica Fuel notes, raw lines 721–731 and 751–779). The physical value of the word is unknown. |
| Node board identity | A real IRIX 6.5.22 Fuel inventory names the node board `IP34`, part `030-1707-003`, revision G. | The public inventory does not expose the chassis or board EEPROM bytes. On a guest run, the installed Fuel `olusb` diagnostic aborts before USB testing without a node `_nic` record and reports `Name:IP34` once one is supplied (observed on the model); that shows what the diagnostic reads, not a factory image. The exact `IP34` comparison remains inferred; the `olusb` listing does not resolve it. |
| Processor | One PIMM with one R14000A at 500 MHz and 2 MiB secondary cache is the initial configuration. A public software inventory of a `030-1707-003` revision G Fuel reports R14000 revision 2.3 and a 250 MHz secondary cache (the 500 MHz part; a 600 MHz Fuel prints 2.4 in an OpenBSD boot line). | The manual also names 600 MHz and 4 MiB. A second CPU is not a Fuel option. Public Linux encodes revision 2.3 as PRId low byte `0x23` for an R14000, so `0x00000f23` is an inferred value, not a captured CP0 word. |
| Memory | Four DDR SDRAM sockets take equal-density pairs. Pair 1 occupies sockets 0 and 2 (guide Figure 3-4 and printed page 60). Two 256 MiB DIMMs give the documented 512 MiB minimum. A 512 MiB revision F board reports software banks 0 and 1 as 256 MiB each. OpenBSD requests socket 0 and 2 SPD through L1 component indices 4 and 6. | The manual permits up to 4 GiB and accepts Origin 300 compatible DIMMs. The observed bank inventory does not prove the physical socket-to-Bedrock bank mapping or raw Fuel SPD bytes. Origin 300's bank indices and L1 component mapping do not transfer. |
| Node ASIC | The Fuel power-on test list names Bedrock; a real PROM 6.201 inventory reports Bedrock revision 2 on a machine whose owner later named a `030-1707-003` revision H board. A separate IRIX 6.5.22 `hinv -v` reports `HUB` revision 2 for a `030-1707-003` revision G Fuel (public capture, HTML lines 132–145). | The revision G line is a software label, not a Bedrock register read. Neither specimen establishes a universal revision or a measured register reset value; revision 2 is inferred from those two software labels. |
| XBridge | The public OpenBSD run reports two XBridge revision 2 heads at widgets 14 and 15, and an XXBow revision 2 crossbar. A separate Fuel account places Bedrock at crossbar widget `0xa`. The Fuel hardware guide's rear-panel inventory (007-4480-001, printed page 6, Figure 1-4) shows no external XIO connector. | The board revision in the crossbar account is unidentified. These observations do not establish every Fuel revision or whether an unused internal XBridge port decodes at widget `0xb`. The Origin 300 rear XIO connector cannot establish a Fuel connector or port reset response. |
| PCI at widget 14 | The OpenBSD capture finds an Intel 82550 at device 2. Its owner identifies that card as an addition to a PCI slot. | This position is a slot, not a fixed Ethernet device. |
| PCI at widget 15 | Public Fuel captures place ISP12160 SCSI at device 1, IOC3 at device 4 and OHCI USB at device 5. The pictured `030-1707-005` revision B board has `ISP12160A` and `OPTi FireLink 82C861` markings. A `030-1707-003` revision G IRIX inventory reports USB PCI identity `11c1:5802`, named USS-312 in a public PCI database. | Miod's Fuel OpenBSD capture reports Opti `1045:c861` revision `0x10` at device 5, but does not name its board revision. The SGI guide also calls the USB chip USS-312. The photo alone does not establish PCI mapping or revision. The USB controller differs between board revisions, so a revision's PCI identity must come from evidence for that revision. |
| IOC3 external ports | The manual lists two serial ports, PS/2 keyboard and mouse, ECP parallel and integrated 10/100 Ethernet. OpenBSD maps them through IOC3 in its Fuel fallback. OpenBSD's port map and a public Fuel capture support selecting UART A for the lower Serial 1 connector. The real Fuel IRIX inventory calls its integrated network `ef0` at PCI device 4, the IOC3 position. A later real Fuel OpenBSD boot reports a DP83843 revision 0 at IOC3 MDIO address 1 and Ethernet address `08:00:69:10:54:96`. Linux assigns subsystem code `0xc30a` when creating the IP34 IOC3 PCI device (inferred as the Fuel value). | The Serial 1 to UART A relation is inferred from software and a capture, not a board trace. The PHY identity applies to a Fuel of unstated board revision. Its Ethernet address is that specimen's own. The physical PCI subsystem identity and interrupt wiring remain unverified. |
| Parallel controller | A public photograph shows `TL16PIR552PH` on Fuel board `030-1707-005` revision B. A retained Origin 200 board photo shows the same marking. The [TI part contract](../../devices/tl16pir552/README.md) specifies a 16-byte parallel FIFO and test-mode counter wrap. | The `030-1707-003` revision G has no photographed chip marking here; applying the TI contract to revision G or H is an assumption from visually similar boards. The IOC3 address decode, reset and interrupt wiring to this part remain unverified. |
| RTC and NVRAM | OpenBSD expects a Fuel RTC at IOC3 bytebus 0. Its driver author observed a DS1742W package label on Fuel. A revision B board photograph visibly carries `DS1742W-120`, a 2 KiB part. | A caption in the photo account instead says `DS1724-120`. The package marking resolves that discrepancy for the pictured board only. The driver calls its clock mapping a guess. Full bytebus decode and aliases remain unverified. |
| L1 | The manual labels an L1 diagnostic port on its rear-panel drawing and describes a USB-B maintenance port elsewhere. One real Fuel PROM 6.211 run reports module `001c01`, rack 1 and bay 1 from its system controller. Public Linux-MIPS defines `0x61` as IP34's L1 brick-type response code, and the Linux IP35 series maps `0x41` to Fuel. | The manual does not explicitly say whether its L1 and USB-B descriptions denote the same connector. The capture does not expose the L1 reply, persisted I/O brick type, factory console setting or IRIX login routing through L1. The published response codes do not establish a physical reset value or the full I/O module ID. |
| Graphics | The physical product fits VPro at widget 13 in the OpenBSD capture. | The VPro board is optional. |

The retained Fuel PHY and MAC capture
identifies the IOC3 transceiver on one physical board. OpenBSD reads the
onboard Ethernet address from the L1 logic-board EEPROM area when no
one-wire MAC part is found (`pci/ioc.c` lines 530–546 and `sgi/l1.c` lines
665–675, 849–925 at `2df91d80c104636deeef8124252ddd5951b55fbf`).
The capture reports a MicroLAN controller but no one-wire MAC child.
It does not expose the EEPROM bytes. This OpenBSD path does not establish
the station-address source used by the PROM or IRIX. The [L1 controller
contract](../../devices/l1/README.md) records an IP34 IRIX Ethernet driver request for
the system serial number. A PROM 6.210 run on the model also issued L1 request `0x0008` during network boot when no system serial was configured; that did not settle the conversion. The captured physical machine's address is that machine's own.

For the held BaseIO PROM 6.210 binary, the `0x4000` board-code path sends
L1 task 6, request `0x0008`. It expects one text field containing twelve
hexadecimal address characters, with colons also tolerated at the usual
byte-pair positions. It converts the character pairs directly into six
Ethernet-address bytes, with no added OUI. A failed L1 request falls back
to `OSLoadOptions`. Its input validation is weak. A PROM run on the model that
was given a MAC text through that request reached BOOTP. Neither
source establishes where a physical Fuel persists this text or whether
other PROM and IRIX releases use the same conversion.

The public *Number In a Can* page (raw lines
162–171) says Fuel's system serial is stored in a DS1742W-120 and
that this part works with an Atmel chip to form the system ID. Graphica's
revision B Fuel board detail identifies the nearby serial EEPROM
as an Atmel 24C04-family part. Its separate board photo shows the
DS1742W-120 marking. This is a secondary account and photographed package
identification, not a byte-level identity record or board schematic. SGI's
*L1 and L2 Controller Software
User's Guide*, `007-3938-001`, printed pages 77–78, says the L1 `serial`
command displays system serial settings stored in NVRAM and that `serial all`
also shows the brick serial. It does not identify the Fuel package, offsets,
or brick-serial storage. Graphica's real Fuel L1
session (raw lines 1751–1784) prints a brick serial separately from a redacted,
MAC-shaped system serial. The Atmel AT24C04 family specification (page 1) specifies
512 bytes on a two-wire interface but says nothing about Fuel's stored
contents. A reading of the L1 1.44.0 binary selects
platform value `0x41` from an `IP34` board-identity prefix, then reads a
MAC record from a two-wire EEPROM descriptor with 512-byte capacity and
mirrors its text in NVRAM. Request `0x0008` returns a RAM copy of the
record's MAC text. That software path supports the Atmel-package
hypothesis. It does not prove that the captured Fuel running L1 1.48.1
selects the same path or establish board wiring. The physical Fuel record
bytes, package-to-controller connections and recovery behavior remain open.

## PCI option slots

Which of the Fuel's four PCI slots an add-in card can use, and what numbers
the hardware and IRIX give them. Labels: *established*, *inferred*, *unknown*.

**What the guide says** (SGI, *Silicon Graphics Fuel Visual Workstation Hardware
User's Guide*, 007-4480-001, printed pages 28, 38 and 39, Figure 3-9):

| Property | Value |
|---|---|
| Slots | Four, on two buses named E and F, each numbered 1 and 2. All 3.3 V only, at most four boards. |
| Bus E | 66 MHz, 64-bit. A 33 MHz card in either E slot drops both to 33 MHz. |
| Bus F | 33 MHz only, 32- or 64-bit. The card in F slot 1 must be half length for clearance. |
| Supported boards listed | Digital Audio I/O board; 1-port copper gigabit Ethernet; 1-port 1000Base-SX gigabit Ethernet; dual-port Ultra3 SCSI. |
| Audio slot rule | None. The guide names no slot for the audio board and no board part number. |

All *established* from the guide. The onboard devices do not use these slots: the
board feature list (p. 28) separates the four slots from the SCSI adapter,
Ethernet and USB, and a real Fuel was fitted with four option cards at once (below).

**What the hardware and IRIX call them.** The guide's bus letters do not give a
widget or a device number; these come from real captures.

| Fact | Label | Source |
|---|---|---|
| Widget 15 carries the onboard ISP12160 at device 1, IOC3 at device 4 and USB at device 5. | Established (established) | Fuel OpenBSD boots in the public device evidence and the retained story page cited there. |
| An add-in Intel 82550 sits on widget 14 at device 2, interrupt 2. | Established (established), one machine | The later boot in the retained story page (the OpenBSD story page, line 5674: `fxp0 at pci0 dev 2 ... i82550: irq 2`); the owner calls it a card he put in a PCI slot (lines 5548-5552). The Fuel device-evidence record omits the device number; it is in the family closure record. |
| IRIX's `PCI slot N` in `hinv` is the configuration device number. | Inferred | The onboard IOC3 prints `pci 4` and the USB `PCI slot 5`; on a Tezro the IO9 BCM5701 prints `PCI bus 1 slot 4` at PROM configuration device 4. |
| A real Fuel fitted with a gigabit Ethernet card, an LSI SAS board, an ICE1724 audio board and a TI FireWire board lists them at `PCI slot` 1, 2, 2 and 3, with the Ethernet card at `PCI bus 2 slot 1`. | Established (established), one machine | The Fuel section, "Fuel with 800 Mhz CPU, V12 & PCI cards", of a public inventory page retained at `docs/library/cache/graphics/odyssey-kona-service-search-20260815/graphica-hinv.html`. The author describes the machine as his own; board `030-1707-003` rev -H, PROM 6.211. |
| Bus E is widget 14 and bus F is widget 15. | Inferred | The letters match the XBridge head names the Origin 300 captures use, where head E is the 66 MHz option bus at widget 14 and head F the 33 MHz on-board bus at widget 15 ([XBridge registers](../../devices/bridge/registers.xbridge.md)); the Fuel's 82550 is on widget 14. |
| Bus E's slots are devices 1 and 2; bus F's are devices 2 and 3. | Inferred; the bus E assignment of the first card is established by elimination | The Origin 300 option bus uses devices 1 and 2. The inventory's four add-in cards are at `PCI slot` 1 (a gigabit card), 2, 2 and 3. Widget 15 already has onboard devices 1, 4 and 5, so the card at device 1 is on widget 14; the guide gives each bus two slots, so the card at device 3 cannot be on a bus whose slots are devices 1 and 2 and is on widget 15; the two cards at device 2 are one per widget. The OpenBSD capture's 82550 at widget 14 device 2 is the other bus E position. Which F slot is device 2 and which is 3 is **unknown**. |

The guide's Figure 3-9 (printed page 38) orders the slots on the board, top to
bottom: F slot 1, F slot 2, E slot 1, E slot 2. The inventory prints the gigabit
card as `PCI bus 2 slot 1`. Those are the words the Origin 350 guide prints for
its slots, so reading them as the guide's label (inferred) puts the card in E slot
1, device 1 on widget 14. For F the
guide's slot numbers cannot be device numbers, because F device 1 is the onboard
ISP12160.

| Guide label | Widget (bus) | Device | INTA / INTC pin | INTB / INTD pin | Grade |
|---|---|---|---|---|---|
| E slot 1 | 14 | 1 | 1 | 5 | Device inferred by elimination; widget by the bus letters (inferred) |
| E slot 2 | 14 | 2 | 2 (established: XBridge interrupt 2 for the 82550) | 6 | Device and INTA observed on one machine; which slot label it was in is unrecorded, so the label is inferred |
| F slot 1 | 15 | 2 or 3 | 2 or 3 | 6 or 7 | Devices inferred; assignment **unknown** |
| F slot 2 | 15 | 3 or 2 | 3 or 2 | 7 or 6 | same |

INTA and INTC reach the pin equal to the device and INTB and INTD the pin
device ^ 4 (inferred, see the [Bridge routing page](../../devices/bridge/routing-and-diagnostics.md)). The host interrupt is
programmed by software, so no slot has a fixed host line. The slot's PCI
interrupt pin is whatever the card reports.

The free positions are therefore bus E, widget 14, devices 1 and 2 (a real
Fuel's add-in card was observed at device 2, on the 66 MHz bus), and bus F,
widget 15, devices 2 and 3, whose slot labels are unknown.

Which guide label (F slot 1 or 2) is device 2 is **unknown**, and no held
capture settles it. The adapter list of the same real Fuel does fix what sits
where: it prints in widget order, bus E first and each bus by ascending device
(the onboard QLogic at widget 15 device 1 follows the two bus E cards, and the
onboard IOC3 and USB at devices 4 and 5 come last). On that reading the ICE1724
audio card is on bus F device 2, the SAS board is bus E device 2 and the
FireWire board is bus F device 3 (inferred, one machine).

**Audio on a real Fuel.** The same page's Fuel inventory lists `Iris Audio
Processor: version MAD revision 1, number 1` with adapter `1412:1724` (the
ICE1724 on the owner's M-Audio Revolution 7.1), so IRIX drives that card in a
Fuel (established, one machine). The guide's "Digital Audio I/O board" has no part
number, so which SGI product it is stays unknown. SGI's RAD PCI board (parts
`030-1649-001` and `030-1441-001`) is documented for "all platforms, except as
noted" (007-3502-003, printed page 8, Table 1-2), is a half-size board (page 2)
and ships in the Onyx 3000 I-brick, an XBridge machine (page 7). The guide
(copyright 2000) predates the Fuel, names neither it nor the Tezro, and does not
state its signalling voltage, so whether a RAD
fits and works in a Fuel slot is **unknown**. The DM8 audio note (007-4077-001,
printed page 1) tests the DM8 in Onyx4, Origin 350 and Onyx 350 and recommends
against other SGI systems.

The DMA, byte-swap and interrupt behaviour a bus-master card gets in these
slots is on the [Bridge routing page](../../devices/bridge/routing-and-diagnostics.md).

## L1 identity

The local L1 request `0x0003` returns rack, bay and a stored brick-type
character. No checked Fuel capture contains this request and reply. A real
Fuel PROM 6.211 report gives rack 1 and bay 1. It does not expose the stored
type. The complete I/O brick identity remains unknown and must not be derived
from the IP34 product name.

The type letter is inferred to be `0x41` (`A`). Patch 35 of the Linux IP35 series
maps `A` to Fuel, but its test on a Fuel would not catch a wrong letter,
because an unlisted code silently keeps the generic IP35 name. PROM 6.210's
type converter accepts both raw `A` and `4` and rejects `0x61`, the older
Linux-MIPS constant, in its I/O type lookup (below), so it does not tell `A`
from `4`. The Fuel Customer Diagnostics 2.6 monitor accepts only `0x51`, `0x39`
or `0x41` from local request `0x0003` and rejected `0x34` (from disassembly and a
breakpoint run); Linux names those letters for Tezro, Tezro and Fuel. That is
the most discriminating evidence for `A`, but what the three values mean is
unresolved, and none of it is a captured Fuel L1 reply. The Origin 300 answers
`0x34`, which the same Linux patch also supports.

The L1 1.44.0 package's `0x0003` reply uses stored controller state. Its
type-name parser maps `ip45` to raw `4` but has no `ip34` entry, and a public
Fuel capture reports L1 1.48.1, so that package cannot establish a Fuel type.

The PROM 6.210 I/O type lookup shows why the letter matters: with board class
`0x4`, the PROM sends an I/O type request to the local L1 address. It parses
`0x61` but rejects it in the lookup, and its converter maps raw `4` or `A` to
accepted `I`. A run on the model with raw `4` passed that lookup but entered
POD before external serial output. Neither result establishes the reply of a
physical Fuel.

## Interrupt indices

The later public OpenBSD Fuel capture reports XBridge interrupt indices:
ISP12160 `1`, IOC3 Ethernet `4`, IOC3 SuperIO `0` and OHCI `5`. An earlier boot
reported SuperIO `6` and lost a serial transmit interrupt. The published driver
maps PCI pin A to a device's index and chooses onboard IOC3 SuperIO through its
first-empty-slot rule. These are software mappings and handler reports on a
Fuel of unstated board revision, not a measured trace or verified delivery. The
physical wiring and its board-revision dependence are unknown. Wiring the
widget-15 ISP12160 INTA to head F interrupt 1, IOC3 Ethernet INTA to 4, IOC3
SuperIO to 0 and OHCI INTA to 5 reproduces the reported indices (inferred; it
does not measure revision G traces).

## What public readers look for in the L1 identity records

- IRIX builds the node board's `_nic` label from L1 component 0 and the XBridge
  labels from component 1.
- The public Linux IP35 series, patch 30, scans L1 components 0 to 7, area 2,
  for a fourth record beginning `030-1707-`. Without it Linux sets up the IOC3
  without its serial and RTC cells, so a Fuel has no `ttyS0`.
- The same series, patch 29, and OpenBSD take the onboard Ethernet address from
  component 1, area 2, as twelve ASCII hexadecimal digits behind tag `0xcc` in a
  zero-sum area.
- The only direct public statement on the stored form of an SGI assembly number
  is a comment in the Linux series (patch 30) that the L1 stores them with
  underscores, `030_1707_003`.
- Nothing says what a Fuel holds in components 2 and 3 (unknown). OpenBSD and
  IRIX put memory SPD from component 4 up.

The manual gives two PCI buses, E and F, with different slot speeds and widths.
The captures establish widgets 14 and 15 and their PCI functions. The mapping
between the manual's bus letters and widget numbers is inferred and must not be
used as an interrupt or timing contract without another source.

## L1 firmware revision

The Graphica Fuel L1 session (raw lines 1752–1755) reports revision `1.48.1`.
The public Fuel repair account reports `1.14.4`. Neither capture establishes a
revision for a revision G board or a universal Fuel factory version, and the
repair account's later revision H identification is not tied to its earlier L1
transcript by an unchanged-board record. Observed on the model with IRIX 6.5.30:
with no revision the kernel raises a `-112` L1-version alert; with `1.14.4` the
alert goes but `numastatd` reports the firmware as too old; with `1.48.1` the
boot reaches serial login with neither warning. That shows what IRIX checks; it
does not show the daemon's exact threshold or a physical firmware.

## Real-time clock

The DS1742W package marking and Fuel's IOC3 bytebus wiring are separate
questions. The chip has 2 KiB of storage and eleven address pins. OpenBSD
addresses its clock at bytebus-0 offsets `0x7ff8` to `0x7fff`, while the chip's
clock occupies `0x7f8` to `0x7ff` internally. Neither the driver nor the public
Fuel captures establish which bytebus addresses assert chip enable (unknown;
a published bytebus trace, a Fuel schematic or a measurement on an identified
board would settle it).

## Firmware configuration lookup

BaseIO 6.210 derives the IOC3 UART and NVRAM bases through one configuration
search. It selects an I/O-brick-class board (`0x70` in the high type nibble)
with board flag `0x10`, then an IOC3 component (type `6`) with component flag
`0x20`. The public Linux headers call those flags local master IO6 and install
driver. The lookup returns zero before a UART or RTC access when a required
record or flag is absent. This is a software requirement of the tested BaseIO
release, not a measurement of Fuel's stored record bytes. In a synthetic run on
the model, a type-`6` component with flag byte `0x11` lacked the `0x20` bit,
the lookup returned zero and BaseIO reported no IOC3 UART or NVRAM base. Which
physical board produces those records, the full flag value, the resulting bus
address and the RTC's address decode are unknown.

## Console selection on a fresh flash

A fresh flash holding only the PROM image puts the PROM's maintenance menu on
the L1 and leaves both IOC3 serial streams empty (observed on the model with
PROM 6.210). A later `console ioc3` moved the next boot to IOC3 UART A, and
`console sc` moved it back. The PROM keeps the console choice in the boot flash,
so it is firmware state, not a board property. That is a model observation, not
a physical Fuel's factory setting.
