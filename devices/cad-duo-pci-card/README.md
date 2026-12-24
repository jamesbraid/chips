# Cad Duo PCI card (030-1155-002)

Also known as: CadDuo, CADduo, the SGI Cad Duo PCI Card, the `PCI_ENET` board in `hinv -vm` listings, the IOC3 keyboard and mouse card, the IOC3 "CAD DUO" population, option board 030-1155-002 (assembly prefix `030-1155-`).

The Cad Duo is an SGI option board, part 030-1155-002. It is a PCI card with its own IOC3, which gives it one Ethernet
interface and one PS/2 keyboard and mouse pair, and no serial ports. The chip's side of the card is on the
[IOC3 page](../ioc3/README.md): the `CAD DUO` population, the `030-1155-` callback that sets subdevice mask
`0x09`, and the absence of serial ports are all read there from IRIX and the public drivers (established). This page holds
what that page does not.

Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown.

## Identity and board record

- **Established.** A real card reports the board name `PCI_ENET`, part `030-1155-002`, revision `D`. An owner's
  `hinv -vm` listing from an Origin 2000 prints it at `/hw/module/1/slot/io3/xtalk_pci/pci/1`, which is PCI device 1
  behind a crosstalk-to-PCI adapter, and lists the card's Ethernet interface on the same slot. Source: the owner's
  listing on the mimgfx Origin 2000 page (formerly mimgfx.homeunix.net). The barcode on that listing names one unit
  and is not recorded here.
- **Inferred (community part list).** The community SGI part-number list ([happy-yapph.github.io/sgi-pca-numbers](https://happy-yapph.github.io/sgi-pca-numbers/)) gives `030-1155-002` as an IOC3 part named "PCI CADduo I/O expansion board, PCI-FE-TX-MK". It is not an SGI document. The second name is the only board-level hint found, and nothing explains it.
- **Inferred (index only).** The category "Option Board" and the name "SGI Cad Duo PCI Card" for part number `030-1155-002` rest on a retained index entry; the part number itself is established by the hinv capture above. The entry appears in a retained index of a web-catalogued SGI parts listing (Library `library/graphics-missing-acquisition-20260813-metadata/kona-missing-4dwm-root-disposition.tsv`, record 93). It is not a page of an SGI manual, and the index's own provenance was not fully retraced, so the name and category stay inferred until the source chain is shown.
- **Established.** SGI itself used the name: IRIX 6.4 graphics patch release notes (patches SG0003366 and SG0003662) describe "Octane CADduo dual-head operation" as a supported configuration beside the SI, SI+TX, SSI and MXI boards. That is the configuration name, not a statement that this PCI card is part of an Octane.
- **Inferred (one owner's forum report, not a capture).** A second-seat owner used a "CadDuo PCI keyboard/mouse" card in PCI slot 5 of an Origin 2000 beside a graphics board in another slot, and configured "CadDuo input for Xsgi" (Nekonomicon thread 5749, "Origin 2000 Deskside + SI-Tram Graphics"). The report names no register or identity.
- **Inferred.** The card's IOC3 one-wire bus holds two parts: the station-address part, family code `0x91`, which
  IRIX skips when it formats the board line, and the board record, family `0x0b` or `0x09`. IRIX formats a record only
  from those two families (the IP30 build only from `0x0b`, per [the one-wire NIC note](../../questions/v12-nic.md#what-the-board-nic-is)). The family is inferred, not captured. The reader for a family `0x0b` part is described in
  [the one-wire NIC note](../../questions/v12-nic.md), and the 64-byte record layout is the one in
  [the BaseIO page](../baseio/README.md#board-identity-on-the-bridge-one-wire-bus). The note's reading comes from the IP30 and
  IP35 builds; the IP27 build this card's IOC3 uses is the one read in [Board-identity record](#board-identity-record) below.
- **Unknown.** Whether the card carries exactly these two parts. An IRIX `hinv -mvvv` listing or a one-wire search on
  a real card would settle it.

## Interrupts

- **Established.** The card's keyboard and mouse interrupt leaves the card on PCI pin INTB. OpenBSD's IOC3 driver takes
  an add-in IOC3's SuperIO interrupt from INTB and an on-board IOC3's from INTD. That fits the BaseIO page, which puts
  the system-board IOC3's SuperIO sources on pin D. Source: OpenBSD `sys/arch/sgi/pci/ioc.c` at the `references/code/openbsd` pin (`7011342f6a72`), lines 406-422: the super-I/O interrupt uses pin D when the IOC3 is on board and pin B otherwise, when the Ethernet interrupt takes pin A. The earlier commit `2df91d80c104` was not re-read.
- **Established (IRIX routine).** IRIX's `ioc3_intb_needed` returns 1 for any subdevice mask with a bit
  outside bits 0 and 2 (see the IOC3 page). Mask `0x09` has bit 3 set, so IRIX asks for the second interrupt line.
- **Established (Bridge drivers).** Three Bridge drivers route a slot's INTA and INTC to Bridge interrupt pin `slot` and its INTB and INTD to pin `slot ^ 4`: OpenBSD `sys/arch/sgi/xbow/xbridge.c` (`xbridge_intr_map`, even interrupt pins to `device ^ 4`), Linux `arch/mips/pci/pci-xtalk-bridge.c` (`int_mapping[slot][1] = slot ^ 4` on IP27) and the Linux 2.5.0 SN Bridge driver (`arch/ia64/sn/io/pcibr.c`). Together with the INTB rule above, a Cad Duo's Ethernet is expected on pin `slot` and its keyboard and mouse on pin `slot ^ 4`.
- **Established (IRIX source).** The IOC3 attach asks for a second interrupt line when any of the generic, keyboard and mouse, serial, parallel or real-time subdevices is enabled; mask `0x09` has the keyboard and mouse bit, so IRIX allocates it. With the Ethernet subdevice also enabled, as here, it takes that second (SuperIO) interrupt from line B of the chip's slot (see [the IOC3 boards page](../ioc3/boards.md#which-functions-a-board-enables-and-which-bridge-input-its-superio-interrupt-uses)); the Ethernet driver routes its own interrupt. That fits the OpenBSD rule above: the keyboard and mouse leave on INTB. Which Bridge input INTB reaches is the next bullet.
- **Software expectation, not hardware evidence.** QEMU's manual page for the adapter records the IRIX 6.5.30 kernel enabling both Bridge pins for a card at device 1 (pins 1 and 5), read from the kernel; that matches the line rule above.
- **Unknown.** Whether a real Cad Duo behind a PCI-to-crosstalk adapter arms those two Bridge inputs. A driver that expects the Ethernet on pin `slot` and the keyboard and mouse on pin `slot ^ 4` would arm two pins, and the keyboard and mouse source cannot share the Ethernet's pin (the Ethernet service routine would find no cause). The interrupt-enable register of the adapter's Bridge on a real machine with the card fitted would settle it.
- **Unknown.** Which Bridge input a card's INTB reaches. Software that treats INTB as Bridge input `slot ^ 4` is
  described in [the IP35 IO9 note](../../questions/ip35-io9-pci-wiring.md), and that rule is a software convention, not board
  wiring. No capture of a Cad Duo in an option slot shows the wiring.

## Board-identity record

Established (IRIX 6.5.30 IP27 kernel; the printed record is established by the capture above). The card carries its own record, read from its IOC3 one-wire bus, not from the Bridge line:

- `ioc3_attach` hands the chip's one-wire control register (BAR offset `0x30`) and pin-control set register (`0x34`) to `nic_ioc3_vertex_info`, which sets pin-control bit 21 (the one-wire enable) and attaches what it finds to the card's own vertex. It skips this when the IOC3's hardware-graph path contains `baseio` or `menet`, whose records sit on their Bridge's line.
- IRIX walks every part on the bus and formats a record only from family `0x0b` (DS2505) or `0x09` (DS2502); the station-address part (`0x91`) contributes nothing, which is why a card with both shows one record.
- For a `0x0b` part it selects the part by Match ROM (command `0x55`), issues Read Status (`0xaa`) at address `0x0100`, and reads the redirection map in eight groups of eight bytes, each followed by a two-byte check (CRC-16 residue `0xb001`; the first group's check also covers the command and address bytes; else the message `nic_read_mfg: invalid crc16 reading redirection map page`). It then reads pages 0 and 1: a redirection byte other than `0xff` names page `~byte`; the routine selects the part again, issues Read Memory (`0xf0`) at address `page * 32`, reads thirty-two bytes and requires the CRC-16 over them to leave `0xb001`. A `0x09` part skips the status read and one leading byte instead (established, from the disassembly of the IRIX 6.5.30 IP27 kernel's one-wire reader and its one-page helper). The record layout is the one on [the BaseIO page](../baseio/README.md#board-identity-on-the-bridge-one-wire-bus).
- The string becomes the vertex's `_nic` label, which `hinv -mv` prints as the board line, and is offered to the vendor-match callbacks. `ioc3_init` registers `pci_ioc3_enet_vmc` for the prefix `030-1155-` (subdevice mask `0x09`: Ethernet and keyboard/mouse, no serial) and `pci_ioc3_sio_vmc` for `030-1657-` and `030-1664-` (mask `0x30`).
- The PROM 6.156 carries the same reader and strings, with no `030-1155-` string; whether a real PROM prints the card's record is not captured.

The subdevice mask is `0x09`: bit 0 is the Ethernet (established: `if_efattach` calls `ioc3_subdev_enabled` for bit 0 before anything else and returns -1 when it is clear; IRIX 6.5.30 IP27 `if_ef.o` at `0x2fc` to `0x310`) and bit 3 the keyboard and mouse (established, IRIX source: the subdevice disable bits are numbered ether 0, generic 1, nic 2, kbms 3, ttya 4, ttyb 5, ecpp 6, rt 7, so `0x09` is ether plus kbms; OpenBSD gives the same card keyboard/mouse and Ethernet). IRIX classifies the card from this record, not from the PCI subsystem ID: the default population for an IOC3 with no record includes two serial ports (the enable word defaults to all ones, [BaseIO page](../baseio/README.md#subdevice-enable-word-irix)), so without the record IRIX would list two serial ports the card does not have (established). That the real card has no serial ports rests on the `0x09` mask. The owner's machine lists fourteen ports, which its BaseIO and two MENET boards account for, but `hinv` gives no port locations, so that attribution is inferred. `hinv -mvvv` prints the record as semicolon-separated `Part`, `Name`, `Serial`, `Revision`, `Group`, `Capability`, `Variety` and `Laser` fields, the last being the one-wire part's ROM serial.

Public drivers agree on the bus and the prefix: OpenBSD's IOC3 attach reads the record from the IOC3's own bus and names `030-1155-` the CADDuo with keyboard/mouse and Ethernet; OpenBSD's `owserial` (`sys/arch/sgi/dev/owserial.c`) matches families `0x0b` and `0x0f` (DS2506) where IRIX accepts `0x0b` and `0x09`, reads the redirection bytes at `0x0100` as IRIX does, and checks the layout fields the BaseIO page lists (format byte `0x01`, a digits-and-dashes part number, `0xff` in bytes 42 to 47, a printable name); OpenBSD refuses an unknown record, but `030-1155-` is in its table and IRIX's callback list; mainline Linux does not read it and only picks the address part by family `09`, `89` or `91`. Inferred, not captured: that the record part's family is `0x0b` rather than `0x09`, and that the card carries exactly these two parts.

## Reset values

Unknown: nothing gives a power-on state for this card beyond the chip's; the IOC3 page says no routine reads a reset value ([reset expectations](../ioc3/README.md#reset-expectations)), and no capture of the card's registers or configuration space is held. Would be settled by a configuration-space dump of a real card.

## Bring-up sequence

The card needs no board-specific sequence: it is an IOC3 populated as in the table on [the IOC3 page](../ioc3/README.md), brought up by the Ethernet and PS/2 sequences there ([Ethernet bring-up order](../ioc3/ethernet.md#bring-up-order-established-irix-657-source-the-6530-objects-stores-agree-wherever-the-chip-page-lists-them)). The one board-level step is the record read in [Board-identity record](#board-identity-record), which decides which sub-devices IRIX enables.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [IOC3 register inventory](../ioc3/README.md#register-inventory); the card adds no registers of its own |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [IOC3 transmit descriptor](../ioc3/ethernet.md#transmit-descriptor-established) and [receive ring](../ioc3/ethernet.md#receive-ring-and-receive-buffer-established); the keyboard and mouse path has no DMA |
| byte order | [IOC3 byte lane question](../ioc3/coverage.md#the-byte-lane-question-settled-at-the-pci-level-one-residue) |
| error behaviour | [IOC3 error address registers](../ioc3/coverage.md#error-address-registers-config-0x40-0x44-established-decode); the card adds no error path |
| timing and ordering | [IOC3 Ethernet bring-up order](../ioc3/ethernet.md#bring-up-order-established-irix-657-source-the-6530-objects-stores-agree-wherever-the-chip-page-lists-them) and the record read in [Board-identity record](#board-identity-record) |
| revision differences | Unknown: whether other revisions of 030-1155 differ; the one captured card is revision D (see [Identity and board record](#identity-and-board-record)); would be settled by a capture of another revision's `hinv -vm` line |
| software expectations | [Board-identity record](#board-identity-record) and [Interrupts](#interrupts) |
| pixel formats and arithmetic | Not applicable: no display or pixel data; the card is an Ethernet and keyboard and mouse adapter |
| algorithms | [IOC3 multicast hash](../ioc3/ethernet.md#multicast-hash-filter-established) and the record check in [Board-identity record](#board-identity-record) |
| errata and driver workarounds | Unknown: no erratum or card-specific workaround is published; the record that sets the IRIX sub-device mask for this card is in [Board-identity record](#board-identity-record); would be settled by a vendor errata sheet for 030-1155 |
| board wiring | Unknown: the card's physical connectors, silkscreen and bill of materials; would be settled by a photograph of the card or SGI's parts list for 030-1155. The interrupt lines (INTA, INTB) are in [Interrupts](#interrupts) |

Checklist: complete

## Unknown

- **Inferred.** The card has no PCI subsystem ID of its own: an Octane2's IOC3 repeats configuration `0x00` to `0x1f` at `0x20` to `0x3f`, so `0x2c` reads the latency word ([Octane2 register reading](../ioc3/README.md#octane2-register-reading)). A configuration dump of a card would confirm it. IRIX classifies the card from the one-wire record. The QEMU IOC3 model presents no subsystem register and gives the card the id `0xffff` only as a population key, which its table does not name, so it falls through to the Cad Duo population (`docs/system/mips/sgi/hardware/pci-expansion.rst` and `include/hw/misc/sgi-ioc3.h` at `sgi-origami` `d21ddde88792`).
- The card's IOC3 PCI revision byte. Revision 0 turns IRIX's transmit checksum offload off ([IOC3 revision differences](../ioc3/README.md#revision-differences)). Would be settled by an `hinv -v` or configuration dump of a card.
- Whether a real PROM prints the card's board record. The PROM 6.156 image carries the reader but no `030-1155-` string, and a Library search for the part number found no PROM console capture with a Cad Duo fitted (searched; the hits are our own pages and a parts catalogue). Would be settled by a PROM console capture with the card installed.
- The card's physical connectors, silkscreen and bill of materials. Would be settled by a photograph of the card or SGI's parts list for 030-1155.
- Whether SGI listed the card for the Origin 300 or Origin 3000. The Origin 3000 Technical Configuration guide's supported PCI card table (007-4311-002, Table 4-7, p. 51) has no card of this kind. The Origin 300 user's guide (007-4365-002, p. 45) points to SGI's online support list. Would be settled by that list, which is not in the Library.
- The card's PHY part and MII address. See [the PHY by board list](../ioc3/boards.md#pci-revision-and-the-phy). Would be settled by an OpenBSD or Linux boot log of a machine with the card attached.

## Cold read

Last read at 31e299e75343 on 2026-12-24: 6 gaps fixed, 8 hardware-only, 5 model approximations listed below.

- The model gives the card subsystem id `0xffff`, a population key with no hardware counterpart that no guest reads.
- The model's card is IOC3 PCI revision 1; the card's revision byte is unknown.
- The model fits a family `0x0b` record part beside the station-address part; the part list and family are only inferred.
- Which Bridge input a card's INTB reaches is unknown; the model takes it to be pin `slot ^ 4`, the software convention, with the wire inferred.
- An `sgi-ioc3` placed on an Origin 300 head E with `board-part=030-1155-002` is a model configuration; no Origin 300 Cad Duo has been observed, and the head E input map is itself an approximation.
