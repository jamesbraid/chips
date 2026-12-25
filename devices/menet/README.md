# MENET: the four-port Fast Ethernet and asynchronous serial XIO board

The MENET (part 030-0873) is an XIO board for the Origin 2000 and Onyx2. It carries one Bridge and four IOC3s
on the Bridge's PCI bus: four Ethernet interfaces and six asynchronous serial ports. The PROM types it as board
type `0x23`, the Ethernet type, which the [Crosstown page](../crosstown-ktown/README.md) lists with the other classifier
prefixes. The Bridge and IOC3 contracts are on [the Bridge page](../bridge/README.md) and
[the IOC3 page](../ioc3/README.md). This page holds the board's composition, the IRIX words it sets, its
interrupt wiring and its identity record.

Also searched as: MENET, MENET/MSER, 030-0873, "4-port Fast Ethernet adapter with asynchronous serial XIO board",
`ef0` to `ef3`, `tty_1` to `tty_6`, KLTYPE_MENET.

`menet_vmc` was read in `IP27boot/menet.o` (324 bytes at `.text` `0x20`): it calls `pcibr_hints_dualslot` for devices 0 to 3 with
slots 4 to 7 and `pcibr_hints_subdevs` with `0x31`, `0x31`, `0x31` and `0x01`, as the table below says. `ioc3_intb_needed` was also re-read in
`IP27boot/ioc3.o` (6.5.30, `0x13e4`): it returns 1 when no mask is found, otherwise 1 only if mask AND `0xfa` is nonzero, so `0x31` (AND `0xfa` = `0x30`) needs the second interrupt and `0x01` does not (established). `ioc3_attach` was not re-read here; see the [IOC3 page](../ioc3/README.md). The Usenet postings and the
owner's `hinv` pages cited below were checked only for the Onyx2 deskside posting of 5 June 2004.

Grades on this page (the labels of [AGENTS.md](../../AGENTS.md), with this page's reading of each): **established** means a manual states it, a real listing shows it, or a routine read in full or a driver states it; **inferred** means a reasoned reading, including what a public driver expects; **unknown** means no held source settles it.

## Composition

| Property | Grade | Evidence |
|---|---|---|
| One XIO board: a Bridge and four IOC3s on the board's PCI bus, 128 KB of SRAM per Ethernet path | established | 108-0151-001 pages 1-6 and 1-7, component figure and block diagram |
| IOC3s at PCI devices 0, 1, 2 and 3, each vendor `0x10a9`, device `0x0003` | established | real `hinv -v` listings: an Origin 2000 under IRIX 6.5.4m with one board, and an owner's Origin 2000 under IRIX 6.5 with two boards (both at devices 0 to 3); an Octane listing with `ef1` to `ef4` at PCI 0 to 3 |
| IOC3s at devices 0 to 2 each drive a serial transceiver with two ports and a 10/100 transceiver; device 3 drives only a 10/100 transceiver | established | 108-0151-001 Figure 1-5, page 1-7 |
| Four RJ-45 Ethernet ports, labelled ef0 to ef3, and six mini-DIN8 serial ports, labelled tty_1 to tty_6 | established | 108-0151-001 pages 1-9 to 1-11 |
| Each Ethernet port has a socketed NIC that holds its MAC address | established | 108-0151-001 Figure 1-4 callout, page 1-6; the installation guide says so, but it does not say which one-wire bus the NIC sits on, so the IOC3's own bus question under Unknown stays open |
| A MENET adds six serial ports and four Ethernet interfaces to IRIX's inventory | established | 6.5.4m listing: `tty1` to `tty8` with one BaseIO and one MENET; owner's listing: `tty1` to `tty14` with one BaseIO and two MENETs |
| No clock, keyboard, mouse or parallel port | established | the manual lists no such connector; the IRIX words below have bits 3, 6 and 7 clear. Bit 3 is keyboard and mouse ([BaseIO subdevice word](../baseio/README.md#subdevice-enable-word-irix)). The other two names are **inferred** ([IOC3 boards page](../ioc3/boards.md)): bit 6 the parallel port (the BaseIO page calls it only a candidate), bit 7 the real-time interrupt |
| Fits any XIO slot; the manual recommends odd slots before even, and low before high | established | 108-0151-001 pages 2-4 and 2-5 |
| Interface numbering follows `ioconfig`; `ef0` is the master BaseIO's port, so the MENET's ports take later numbers | established | 108-0151-001 page 2-2, which says the MENET's numbers are usually but not always sequential; the owner's listing numbers the two boards' ports non-sequentially |

## IRIX enable words and interrupts

The IRIX 6.5.30 IP27 kernel routine `menet_vmc` is the Bridge-record callback for the prefix `030-0873-`. It
sets the subdevice word for each IOC3 and declares a second slot for each of devices 0 to 3. The word's bits are
the ones the [IOC3 page](../ioc3/README.md) and the [BaseIO page](../baseio/README.md#subdevice-enable-word-irix)
list: bit 0 Ethernet, bit 3 keyboard and mouse, bits 4 and 5 serial A and B. The other names are **inferred**: bit 1 the generic pins, bit 2 the one-wire block, bit 6 the parallel port, bit 7 the real-time interrupt. The [IOC3 boards page](../ioc3/boards.md) leaves bit 2's meaning unknown. The MENET words leave 1, 2, 3, 6 and 7 clear.

| PCI device | Word | Functions | Second slot (SuperIO interrupt) | Grade |
|---|---|---|---|---|
| 0 | `0x31` | Ethernet, serial A and B | slot 4 | established (word and slot, from `menet_vmc`) |
| 1 | `0x31` | Ethernet, serial A and B | slot 5 | established |
| 2 | `0x31` | Ethernet, serial A and B | slot 6 | established |
| 3 | `0x01` | Ethernet only | slot 7 declared, but no SuperIO interrupt is needed | established (word and no interrupt, from the IRIX source below) |

The interrupt rows follow from the table.

- The SuperIO interrupt of device `d` (0 to 2) reaches Bridge pin `d + 4`. **Established** from the IRIX source, 6.5.7: `ioc3_attach` allocates the SuperIO interrupt on the chip's second (guest) connection with line A when the chip is dual-slot, and the Bridge interrupt mapper sends a slot's line A to Bridge pin `slot` and line B to pin `slot ^ 4`; IRIX declares slots 4 to 7 as the second slots of devices 0 to 3, so device `d` uses slot `d + 4`, line A, pin `d + 4`. The 6.5.30 IP27 kernel was not re-read, so the 6.5.30 build is not confirmed. Linux's default mapping, `slot ^ 4`, gives the same pins. The QEMU model's `MENET_SUPERIO_PIN` follows this rule. No capture shows a MENET interrupt register.
- Device 3 raises no SuperIO interrupt. **Established** from the IRIX source: `ioc3_intb_needed` returns true only when the word has a bit set in generic, keyboard and mouse, serial, parallel or real-time interrupt (the mask `0xfa`), and `0x01` has none, so `ioc3_attach` allocates no second interrupt for it. The pin rule (line A to pin `slot`, line B to pin `slot ^ 4`) is `pcibr_intr_bits` in the same source; see also [the IOC3 interrupt rules](../ioc3/boards.md) and [the IP35 IO9 note](../../questions/ip35-io9-pci-wiring.md).
- Each IOC3's Ethernet interrupt uses its own line A, Bridge pin `d`. **Inferred**, from the Bridge's ordinary
  per-slot rule.

The manual's serial example (108-0151-001, page 2-9) lists serial vertices under `.../menet/pci/4`, `pci/5` and `pci/6`, and one `tty` under `pci/7`. IRIX hangs a dual-slot chip's SuperIO functions on its second slot's vertex, so device 0's serial functions sit under `pci/4` (devices 1 and 2 under `pci/5` and `pci/6`), which agrees with the device numbers. Device 3 has no SuperIO interrupt, so the `pci/7` line is **unknown**: it may be a typo in the manual, and a real `find /hw/module` listing would settle it. No device answers PCI configuration at 4 to 7, and no real listing shows the serial vertices. **Inferred** for the vertex placement.

## Board identity

| Property | Grade | Evidence |
|---|---|---|
| The board's one-wire record names `MENET`, part `030-0873-003`, with board revisions `C` and `J` seen | established | owner's `hinv -vm` on an Origin 2000: `MENET Board: ... part 030-0873-003 rev J` at `/hw/module/1/slot/io8/menet`, and `rev C` at io7 |
| Part `030-0873-004`, rev A, also seen | established | an Onyx2 deskside `hinv -m` (comp.sys.sgi.hardware, 5 June 2004) |
| The record prints at the board's slot location, not under a `pci/N` vertex | established | the owner's listing above; a Cad Duo record prints under its PCI vertex (see [the Cad Duo page](../cad-duo-pci-card/README.md)) |
| The record uses the 64-byte, two-page layout described on [the BaseIO page](../baseio/README.md#board-identity-on-the-bridge-one-wire-bus) | inferred | layout inherited from the BaseIO records; not checked byte by byte for this board |
| The PROM types the board `0x23` (`KLTYPE_MENET`) | established | [the Crosstown page](../crosstown-ktown/README.md#prom-classification-of-the-origin-200-crosstown-board), prefix `030-0873-` |
| `hinv` prints `Origin MENET board, module N slot M: Revision R`, with R 3 or 4 on three real boards. R is the revision field of the board's crosstalk widget ID, that is the Bridge's, not the one-wire record's letter (established, IRIX source: the inventory entry is filled from the widget ID revision) | established | 6.5.4m listing (slot 6, revision 3); owner's listings (slot 7, revision 3; slot 8, revision 4) |
| The hardware-graph slot name is `menet` | established | owner's `Location:` lines; the manual's example path `/hw/module/1/slot/io9/menet/...` (108-0151-001, page 1-12) |

## Other software's view

- **Linux** takes each chip's subsystem identity from the Bridge record, as `0xc305` for devices 0 to 2 and `0xc306`
  for device 3. The subsystem list is on [the IOC3 page](../ioc3/README.md). **Inferred**, from the driver.
  The value the chip itself returns at configuration offset `0x2c` is **unknown**.
- **OpenBSD** looks for a DS2505-family record on each IOC3's own one-wire bus and tests it for `030-0873-`. **Inferred**
  for the driver's behaviour. Whether a real MENET carries such a record on its IOC3 buses is **unknown**. IRIX never
  reads those buses for a MENET chip, and no real listing shows a per-chip record.

- OpenBSD gives serial ports only to a MENET chip with `pa_device != 3`, which agrees with the IRIX words (inferred, from the driver).

## Where each behaviour lives

The board has no register set of its own: its only programmable parts are the Bridge and the four IOC3s. Each
behaviour below is the chip's, on the chip's page. The board adds the wiring, the enable words and the identity
record on this page.

- **Register map:** the Bridge ([registers](../bridge/registers.md)) and the IOC3 ([registers](../ioc3/registers.md)),
  with the IOC3 window layout in [the IOC3 page](../ioc3/README.md). Each IOC3 sits at PCI device 0 to 3.
- **Reset values and bring-up:** the Bridge's reset expectations are in [the Bridge page](../bridge/README.md#reset-expectations)
  and the IOC3 Ethernet bring-up order in [the IOC3 Ethernet page](../ioc3/ethernet.md#bring-up-order-established-irix-657-source-the-6530-objects-stores-agree-wherever-the-chip-page-lists-them).
  The board adds only the installation procedure in the manual: power on, configure the `ef` interfaces and
  `tty` ports, check the LEDs and verify with `hinv` and `find /hw/module` (108-0151-001, section 2.8,
  pp. 2-8 to 2-10).
- **DMA, descriptors and byte order:** the IOC3's Ethernet descriptors and the Bridge's DMA translation, on
  [the IOC3 Ethernet page](../ioc3/ethernet.md#transmit-descriptor-established) and [the Bridge page](../bridge/README.md);
  the Bridge's byte rules are in [the Bridge byte-order page](../bridge/byte-order.md).
- **Error behaviour:** the chips'. The board has no error indication of its own; the panel LEDs show link and activity, not faults.

## Panel LEDs

Each RJ-45 connector has a yellow and a green LED: yellow is on while the port receives, green while it
transmits. Some boards also carry a corner LED that is yellow at 100 Mb/s, green at 10 Mb/s and off with no
carrier (established, 108-0151-001, section 1.2.5, p. 1-11). The manual does not say which chip pin drives each LED.

## Revisions

Parts `030-0873-003` (board revisions C and J) and `030-0873-004` (revision A) are seen. The manual notes that
early boards label the Ethernet ports 0 to 3 and the serial ports 0 to 5 where later ones use `ef0` to `ef3` and
`tty_1` to `tty_6` (established, 108-0151-001, section 1.2.5, p. 1-10). What changed in silicon between
revisions is unknown; it would be settled by comparing the one-wire records and the board photographs of the
revisions. The letters C, J and A come from the one-wire record and the `hinv` number 3 or 4 from the Bridge's widget ID, so the two are separate fields and no held source ties a letter to a number (on the owner's machine the C board at slot 7 reads 3 and the J board at slot 8 reads 4; the 6.5.4m board reads 3 with no letter recorded and the A board on an Onyx2 has no number recorded; unknown). Whether either revision differs in any register the QEMU model presents is also unknown; a register dump from boards of different revisions would settle it.

## Errata and driver workarounds

No erratum for the board is recorded in a held source. The Linux and OpenBSD per-chip subsystem handling under
Other software's view is the only driver-specific treatment of it (inferred, from the drivers).

## Unknown

- Whether each IOC3 on a MENET carries its own one-wire record, as the OpenBSD test assumes. A dmesg from a real
  MENET under OpenBSD, or a one-wire search of the board, would settle it.
- Which one-wire bus carries each port's MAC address: the socketed NIC that the installation guide says holds it, or the IOC3's own bus. The QEMU model gives each IOC3 a one-wire identity built from the board serial and its device number, a model choice (inferred). A one-wire search of a real board's four IOC3 buses and its four sockets would settle it.
- Board-level timing: the delay from reset release to the chips answering, and the one-wire read time on the board. No manual or driver states them; a logic analyser capture of a board power-on would settle them.
- Which chip pin drives each panel LED (the manual gives only the colours): a board photograph or schematic.
- The configuration-space subsystem value a real IOC3 returns on a MENET. A read-only configuration read on a real
  board would settle it.
- Whether the `0x31` and `0x01` words hold for every board revision. Three boards are documented; a hardware-inventory or kernel-log capture from a board of another revision (a part `-004` rev A board in particular) would settle it.
- The silicon revision of the IOC3 chips on a MENET: no held source reads it from a MENET (unknown; the IOC3 page records revision C silicon on other boards, and a configuration read at offset `0x08` on a MENET would settle it).
- The MENET board identity record bytes (part `030-0873-`, name `MENET`, revisions C, J and A seen) follow the 64-byte two-page layout of the BaseIO record, whose CRC-16 residue after each page is `0xb001`; the byte-for-byte contents of a real board's record are not captured (unknown; would be settled by a dump of a real MENET's one-wire memory).

## Sources

- SGI 108-0151-001, *IRIS 4-Port Fast Ethernet Adapter with Asynchronous Serial XIO Board Installation Instructions*,
  pages 1-6 to 1-12 and 2-2 to 2-5.
- Real listings: an owner's `hinv -vm` on an Origin 2000 under IRIX 6.5 with two boards (a public owner's page);
  an Origin 2000 `hinv -v` under IRIX 6.5.4m with one board (comp.sys.sgi.admin, 23 August 1999); an Onyx2 deskside
  `hinv -m` (comp.sys.sgi.hardware, 5 June 2004); an Octane `hinv` with a MENET (comp.sys.sgi.hardware, 16 October
  2006); an SGI engineer's statement that GIGAchannel XIO slots take MENET boards (comp.sys.sgi.admin, 18 June 2001).
- IRIX 6.5.30 IP27 kernel: `menet_vmc`, `ioc3_attach` and `ioc3_intb_needed`, as the [IOC3 page](../ioc3/README.md)
  and [the Bridge page](../bridge/README.md) record them. Re-read before relying on it.
- Linux `arch/mips/pci/pci-xtalk-bridge.c` and `drivers/mfd/ioc3.c`; OpenBSD `sys/arch/sgi/pci/ioc.c`. Inferred
  only.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Where each behaviour lives](#where-each-behaviour-lives) |
| reset values | [Where each behaviour lives](#where-each-behaviour-lives) |
| bring-up sequence | [Where each behaviour lives](#where-each-behaviour-lives) |
| interrupts | [IRIX enable words and interrupts](#irix-enable-words-and-interrupts) |
| DMA and descriptor formats | [Where each behaviour lives](#where-each-behaviour-lives) |
| byte order | [Where each behaviour lives](#where-each-behaviour-lives) |
| error behaviour | [Where each behaviour lives](#where-each-behaviour-lives); the board has no error indication of its own |
| timing and ordering | Unknown: no held source gives board-level timing (reset release, one-wire read time); would be settled by the board schematic |
| revision differences | [Revisions](#revisions) |
| software expectations | [Other software's view](#other-softwares-view) |
| pixel formats and arithmetic | Not applicable: an Ethernet and serial board carries no pixel data |
| algorithms | Not applicable: the board performs no computation of its own |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Composition](#composition) and [IRIX enable words and interrupts](#irix-enable-words-and-interrupts) |

Checklist: complete

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 4 gaps fixed, 9 hardware-only, 6 model approximations listed below.

- Board revision J and Bridge revision 4 are fixed in the model, the pairing one real board reports; no held source makes it a rule. Partial: whether every revision J board reads 4, and what revision A reads.
- The model's IOC3 PCI revision is 1, which the [IOC3 boards page](../ioc3/boards.md) carries for a MENET only as inferred; no held source reads it from a MENET. Partial: the IOC3 revision on a real MENET (configuration offset `0x08`).
- Each chip's one-wire identity is the board serial plus the device number. Partial: whether a real MENET chip's own bus carries a record, and which bus carries each MAC address.
- The subsystem values `0xc305` and `0xc306` come from Linux, not from a chip read. Partial: the value a real IOC3 returns at configuration offset `0x2c`.
- The Ethernet PHY part is not taken from a source; the page gives only a 10/100 transceiver. Partial: which PHY a real MENET fits.
- The Bridge carries no flash part in the model; the page is silent on flash. Partial: whether a real MENET's Bridge has a flash part.
