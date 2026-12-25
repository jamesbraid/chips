# Dual-serial PCI card (030-1657)

SGI's dual-serial PCI card carries one IOC3 wired for serial ports A and B and nothing else. It is the PCI
counterpart of the serial pair on the [BaseIO](../baseio/README.md), with no Ethernet, keyboard or clock. The
[IOC3 page](../ioc3/README.md) holds the routines that set its subdevice word and choose its interrupt line.
This page holds the rest. Names askers use: dual-serial PCI card, dual RS-232 PCI card, serial I/O card (UFC), PCI SIO UFC
(`PCI_SIO_UFC`), part `030-1657` (and `030-1664`), "the two-port serial card with an IOC3".

Status: complete (checklist below). Open facts are marked unknown with the route that settles each. In the IP27 `ioc3.o`,
`pci_ioc3_sio_vmc` calls `ioc3_subdev_enables` with `0x30`, `ioc3_init` registers it through `nic_vmc_add` for the strings
`030-1657-` and `030-1664-`, and `ioc3_intb_needed` returns true only when the enable word has a bit in `0xfa`. OpenBSD's
`ioc.c` entry (lines 235 to 240) matches. The PROM routines at `0x1fc3f410`, `0x1fc41e5c`, `0x1fc374bc`, `0x1fc27bdc`,
`0x1fc27ae0` and `0x1fc3f1a8` (IP27 PROM 6.156, unpacked payload loaded at `0x1fc00000`) and the line-B choice in `ioc3_attach` were
re-read and match the rows below.

Grades extend [AGENTS.md](../../AGENTS.md)'s labels. **Established** means a manual, a real listing, a photograph or a stock list states the fact. A routine read in full or a driver's behaviour is **established** here, because it shows what software does, not what the card wires (the [IOC3 page](../ioc3/README.md) grades the same object reads established as reads of the object); **inferred** means a reasoned reading or a public driver's expectation; **unknown**
means no held source settles it.

## Facts

| Fact | Grade | Evidence |
|---|---|---|
| IRIX enables serial A and B and nothing else: subdevice word `0x30` for prefixes `030-1657-` and `030-1664-` | established | `pci_ioc3_sio_vmc`, registered by `ioc3_init` in IRIX 6.5.30 IP27 `ioc3.o`; see [the IOC3 page](../ioc3/README.md) |
| OpenBSD enables the same two ports for the same prefixes | inferred | OpenBSD `sys/arch/sgi/pci/ioc.c` entry for `030-1657-` and `030-1664-`; a public driver's expectation |
| OpenBSD takes the card's SuperIO interrupt on line A, not B: a chip with no Ethernet maps pin A, and the serial ports are then put in pass-through for the generic 16550 driver. IRIX 6.5.30 takes line B for the same card, so the two disagree. No capture says which line the card's board actually drives; an interrupt trace or a continuity check on a real card would settle it | inferred (OpenBSD), established (IRIX); which is right is unknown | OpenBSD `ioc.c` attach (interrupt pin choice after the subdevice mask); IRIX line choice in the next row. Linux's `drivers/sn/ioc3.c` (`ioc3_probe`, linux-mips) also gives the card's serial handler the function's own IRQ, not the second one it takes on a BaseIO (inferred) |
| The interrupt line is B of the card's slot (the object's `ioc3_attach` passes line 2, which is `PCIIO_INTR_LINE_B` in the public header `include/asm-ia64/sn/pci/pciio.h` of Linux 2.5.0) when the chip has no Ethernet and its own record holds either prefix. Any other chip without Ethernet takes line A | established | `ioc3_attach` (6.5.30 IP27 `ioc3.o`, re-read: the line is B when the chip's own record holds either prefix, otherwise A unless Ethernet is enabled; the 6.5.7 source has only the Ethernet rule, so the record test is new in the shipped binary); the rule is stated on [the IOC3 page](../ioc3/README.md) |
| Line B reaches Bridge pin `slot ^ 4` | established for IRIX's routing (`pcibr_intr_bits`), as [the IP35 IO9 note](../../questions/ip35-io9-pci-wiring.md) records; inferred that the card's line B is the one the Bridge routes. The card's own wiring is unknown | the Bridge's line-B rule |
| The PROM recognises the card by its prefix alone. Its record is found by a substring search of the formatted record text | established | the PROM routine at image address `0x1fc3f410`, which enables the chip's one-wire port, reads its record and searches it for either prefix (the search itself is at `0x1fc41e5c`) |
| The PROM never picks the card as its console IOC3 | established | the console-IOC3 search at `0x1fc374bc` skips the card's set-up path at `0x1fc27bdc`. Another caller skips the IOC3 set-up at `0x1fc27ae0`, and a third leaves the chip out of the IOC3 components it builds at `0x1fc3f1a8` |
| The assembly exists: `030-1657-003`, "SERIAL I/O CARD (UFC), PCI" | established that the assembly exists, not that a guest has used one | a stock list (comp.sys.sgi.marketplace, 26 January 2004; [Narkive copy](https://comp.sys.sgi.marketplace.narkive.com/KkyvyYJR/sgi-in-stock)) |
| The photographed card carries an IOC3 marked LSI Logic L2A0366 "IOC3 Rev C" (SGI part `099-0126-003`, 1996), a TI TL16PIR552PH dual UART ([the TL16PIR552 page](../tl16pir552/README.md)), a crystal marked 22.000, two Sipex SP333CT RS-232/RS-422 transceivers (one per port) and two nine-pin connectors that the bracket stamps `PORT A` and `PORT B`, with no Ethernet connector, magnetics or PHY. Its silkscreen reads "PCI SERIAL I/O", the label reads `030-1657-003 REV A`, the fab number reads `034-1657-002 REV A` and the copyright line says 2000 | established for that one card (photograph read for its markings) | photographs of card `030-1657-003`, front and bracket views, in the Library (`photos/bukosek-origin3400`) |
| Unknown: what the unpopulated 26-hole connector footprint `B2D5` (two rows numbered 1 to 13 and 14 to 26, a mounting hole at each end, on the top edge) and the `SIG 1` to `SIG 4` / `GND` pad pairs (one group at the top middle, one at the end away from the bracket) carry. The UART chip also has a parallel port, but no trace to it is shown. A continuity check on a real card would settle it | unknown | photographs of the same card, front and back |
| The record name is `PCI_SIO_UFC` | inferred candidate | OpenBSD's comment on the entry calls the board "PCI_SIO_UFC dual serial board". No capture prints the record |
| The record sits on the card's own IOC3 one-wire bus | established | `ioc3_attach` reads the chip's own record unless the hardware-graph path names `baseio` or `menet`. IRIX and OpenBSD both find the prefix there |

Nothing IRIX-visible depends on the unknowns. IRIX and the PROM match the prefix anywhere in the record text, so the
dash number, revision and name reach only the text that `hinv -mv` prints.

The card has no PCI subsystem ID of its own to model: the IOC3's configuration space repeats `0x00` to `0x1f` at `0x20` to `0x3f`, so `0x2c` returns the latency word (inferred from the repeat on [the IOC3 page's Octane2 register reading](../ioc3/README.md#octane2-register-reading)).

## Unknown

- The record's revision. The stock list gives none, and IRIX matches the prefix whatever it is. A `hinv -mv` listing from a system with the card would settle it.
- Whether the card carries any part besides the one-wire record. A one-wire search on a real card would settle it.
- The traces from the IOC3 to the UART and the connectors, and the line B interrupt wiring. The connectors are two nine-pin ports ([Facts](#facts)); a continuity check on a real card would settle the traces.
- Whether a real guest prints the card's record. A `hinv -mv` listing from a system with the card would settle it.

## Sources

- IRIX 6.5.30 IP27 kernel, `ioc3.o`: `ioc3_init`, `pci_ioc3_sio_vmc`, `ioc3_attach` and `ioc3_intb_needed`. Read as
  the [IOC3 page](../ioc3/README.md) records them.
- IP27 PROM payload shipped with IRIX 6.5.30: the one-wire record routine and its three callers.
- Stock list: comp.sys.sgi.marketplace, 26 January 2004, part 030-1657-003.
- OpenBSD `sys/arch/sgi/pci/ioc.c` and Linux (linux-mips) `drivers/sn/ioc3.c`, public drivers; software expectations only.

## Behaviour checklist

The card adds no register of its own: it is an IOC3 with its serial function enabled, so the chip's pages answer, and this page adds the
card-level facts above ([Facts](#facts)).

| Section | Answer |
|---|---|
| register map | [IOC3 register inventory](../ioc3/README.md#register-inventory); the serial registers the card uses are the serial-port ones on the IOC3 page and [the serial receive timer](../ioc3/ports.md#serial-receive-timer) |
| reset values | [IOC3 reset expectations](../ioc3/README.md#reset-expectations) (the chip's own page records what is and is not known); the card adds none |
| bring-up sequence | [Facts](#facts): the one-wire record read, the `0x30` subdevice word and the interrupt-line choice; the serial sequence itself is [on the IOC3 page](../ioc3/README.md#short-answers) |
| interrupts | [Facts](#facts) (line B rule); the IOC3's interrupt registers are [on the IOC3 page](../ioc3/README.md#register-inventory) |
| DMA and descriptor formats | The serial ring DMA is the IOC3's, unchanged: [IOC3 short answers](../ioc3/README.md#short-answers) |
| byte order | The IOC3's serial ring entries and the Bridge's swap choice are unchanged on this card: [IOC3 short answers](../ioc3/README.md#short-answers) |
| error behaviour | The receive status bits (break, framing, parity, overrun) are the IOC3's: [IOC3 short answers](../ioc3/README.md#short-answers) |
| timing and ordering | [the IOC3 serial receive timer](../ioc3/ports.md#serial-receive-timer) |
| revision differences | Unknown: the card's one-wire record revision is not held (the photographed card's label reads `030-1657-003 REV A` with IOC3 revision C, but the record may differ from the label); would be settled by a `hinv -mv` listing from a real card, as [Unknown](#unknown) says |
| software expectations | [Facts](#facts) |
| pixel formats and arithmetic | Not applicable: a serial-only card has no pixel data |
| algorithms | Not applicable: the card computes nothing beyond the IOC3's serial engines, whose baud-rate arithmetic is on the IOC3 page |
| errata and driver workarounds | Unknown: no card-specific errata or workaround is documented, and which interrupt line the board drives; would be settled by an interrupt trace or a `hinv -mv` listing from a real card. **Established**: the `030-1657-` string occurs only in `ioc3.o` of the IRIX 6.5.30 IP27, IP30 and IP35 kernel sets (so no serial driver tests for the card) and, among the public drivers read, in OpenBSD's `ioc.c` and Linux's `drivers/sn/ioc3.c`; the IRIX and OpenBSD attach code gives the card an enable word and an interrupt line and nothing else, and the two disagree on the line (IRIX B, OpenBSD A; see [Facts](#facts)) |
| board wiring | Unknown: the traces from the IOC3 to the UART and connectors, the line B interrupt wiring and the use of the unpopulated connector footprint and pads; would be settled by a continuity check on a real card. The photographed parts chain (IOC3, TL16PIR552 UART, Sipex transceivers, connectors) is in [Facts](#facts); see also [Unknown](#unknown) |

Checklist: complete

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 5 gaps fixed, 5 hardware-only, 5 model approximations listed below.

- Record revision and name: the model reports revision `A` and name `PCI_SIO_UFC`; no record is held.
- Record serial: the model's barcode is a synthetic placeholder, not read from a card.
- Interrupt line: the model takes line B as IRIX does, not the line A that OpenBSD uses.
- Other parts: the model puts nothing but the board record on the card's one-wire bus.
- Host connection: the fitted card's ports A and B reach no host backend, so no serial data leaves or enters the model.
