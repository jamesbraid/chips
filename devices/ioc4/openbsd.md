# OpenBSD and NetBSD: what drives the IOC4

Question. Which OpenBSD files drive the IOC4, what do they touch, and is there a NetBSD driver? An earlier version of
[the chip page](README.md#against-the-public-drivers-reported-after-the-reading-above) said no OpenBSD or NetBSD IOC4
driver exists while citing OpenBSD's `iof` files for IOC4 behaviour. The first half was wrong. Ratings follow
[AGENTS.md](../../AGENTS.md): **software expectation**, **inferred**, **unknown** (established is kept for a hardware specification page, a capture or a measurement; none held for the IOC4 chip).

## Short answer

- OpenBSD/sgi has an IOC4 driver, `iof(4)`, with the 16550 serial ports, the PS/2 controller and the clock attached beneath it. It has
  **no** driver for the IOC4's ATA channel, serial ring DMA, GPIO pins or external interrupt. Software expectation.
- The files are in the last upstream OpenBSD tree that carried `sys/arch/sgi`, commit `7011342f6a72` (2021-05-01). The next commit
  upstream, `bfc185c1fc3` ("Retire OpenBSD/sgi"), deleted them; later OpenBSD trees do not have them. This repository's `openbsd` pin is that commit.
  A maintained fork continues the port; the IOC4 code in the files named here differs from the pin only by constification, a changed
  keyboard-translation call in `iockbc.c` and an added DMA hook in `xbridge.c` (`ip27_machdep.c` also has unrelated clock changes).
- NetBSD has no IOC4 driver. A search of the whole NetBSD tree (`07004b2a9dac`, 2026-08-09) for the chip name finds nothing about this chip:
  the only hits are a Fusion-MPT header's `Ioc4Sep_t` page type and two test certificates. The `sgimips` port names IP27 and IP35 only in a model table
  (`README.IPn`) and machine-type constants (`include/machtype.h`). Software expectation as absence of any IOC4 code.

## The files

All paths are under `sys/arch/sgi/`; line numbers are at `7011342f6a72`.

| File | What it does for the IOC4 |
|---|---|
| `pci/iof.c` | The `iof` PCI attach. Matches SGI vendor, IOC4 product (lines 82 to 91). Maps BAR0 (line 119), reads `+0x24` once (line 132), writes all ones to both enable-clear words and zero to both enable-set words and acknowledges both status words (lines 138 to 146), establishes the one PCI interrupt at IPL_TTY (line 154). Attaches four `com` children at UART offsets `0x380`, `0x388`, `0x390`, `0x398`, an `iockbc` at `0x200` and a `dsrtc` at `0x80000` (lines 166 to 171). Passes each child the UART clock from `+0x24` bit 0, 66,666,667 or 33,333,333 Hz (line 193). Splits the single interrupt per child with the table at lines 224 to 235 (serial pass-through bits `0x40`, `0x4000`, `0x400000`, `0x40000000`; other-word bits `0x40` for the keyboard, `0x1` for ATAPI). Interrupt service at lines 272 to 314: mask what is pending through the enable-clear words, run the child, acknowledge, re-enable |
| `pci/iofreg.h` | Offsets and bits: status `0x8` and `0xc`, enable set `0x10` and `0x14`, enable clear `0x18` and `0x1c`, `0x20` and `0x24` (named `SIO_CR` and `MCR`), keyboard registers `0x200` to `0x210`, the UART, keyboard and byte bus bases (lines 69 to 77), the ATAPI window `0x100` for `0x100` bytes and the ATAPI interrupt bit (both defined, never used by a driver) |
| `pci/iofvar.h` | The attach structure handed to children (name, bus space, DMA tag, base, device number, UART clock, location) and the `iof_intr_establish` prototype |
| `dev/com_iof.c` | `com(4)` attach for the four UARTs. Plain bus-space accesses from the attach base, clock from the parent, console re-use through the early console handle. Interrupts through `iof_intr_establish` |
| `dev/iockbc.c`, `dev/iockbcreg.h`, `dev/iockbcvar.h` | The PS/2 controller, shared with the IOC3. IOC4 attach at lines 287 to 304; register offset tables `iockbc_iof` and `iockbc_iof_inverted` (lines 251 to 285; the second swaps the keyboard and auxiliary ports); 32-bit accesses only |
| `dev/dsrtc.c`, `dev/dsrtcvar.h` | The clock. The IOC4's byte bus device 0 is used as an M48T35-style clock at its offset `0x7ff0` for `0x10` bytes, year base `POSIX_BASE_YEAR - 2` (1968) on an IP35 system (lines 173 to 174, 213 to 214). See [the byte bus page](bytebus-clock.md). Registered once for the IOC4 in `files.sgi` as `dsrtc_iof` |
| `sgi/ip27_machdep.c` | Early console set-up (lines 250 to 290): a UART offset of `0x380` or more selects an IOC4 and a direct read of `+0x24` bit 0 selects its clock; below that an IOC3 and a fixed 22 MHz divided by 3 |
| `sgi/sginode.c`, `include/mnode.h`, `sgi/autoconf.c` | Hardware-graph support: the IOC4 component types 41 to 46 (`mnode.h` lines 313 to 318), their name table (`sginode.c` lines 210 to 215), and the console location rule for an IOC4 behind a PIC (`sginode.c` lines 655 to 690, "a disgusting hack" by its own comment). The ATA component type is listed in a disabled block (`autoconf.c` line 631) |
| `xbow/xbridge.c` | Device register set-up for a PIC or Bridge: for the IOC3, IOC4 and RAD1 the two swap bits are cleared and an unswapped bus-space tag is chosen, all other devices get them set (lines 1139 to 1147, 2448 to 2467) |
| `conf/files.sgi`, `conf/GENERIC-IP27`, `conf/RAMDISK-IP27` | Kernel configuration: the `iof` device at `pci`, `com`, `iockbc` and `dsrtc` at `iof` (files lines 141 to 171; `GENERIC-IP27` lines 69 to 77). `GENERIC-IP27` is the kernel for Origin, Onyx, Fuel and Tezro (IP27 and IP35); there is no separate IP35 configuration |

## What is not there

- ATA. No `pciide` or other attachment exists for the IOC4's channel; `IOC4DEV_ATAPI` and its interrupt bit exist only as definitions and a
  table row. A guest's DVD on an IO9 is not reachable from OpenBSD. Software expectation (every use of those names was read).
- Serial ring DMA. Only the 16550 registers and the pass-through interrupt bits are used; the ring base, producer and consumer registers are untouched.
- The `0x20` control register: named, never accessed.
- The external interrupt, GPIO pins and transceiver select. Nothing selects RS-232 or RS-422.

## What the OpenBSD files are evidence for

- Interrupt layout: the pass-through bits and the keyboard bit. Already used on [the chip page](README.md#interrupt-registers-0x8-to-0x1c-software-expectation).
- The UART clock register OpenBSD trusts (`+0x24` bit 0): see [the UART clock page](uart-clock.md).
- The year base and the byte bus use: [byte bus page](bytebus-clock.md).
- A bug worth knowing before copying the file: `dsrtc_iof_ca` in `dsrtc.c` (lines 77 to 79) names `dsrtc_attach_ioc`, so
  the IOC4-specific `dsrtc_attach_iof` (lines 189 to 225) is never called. The IOC3 routine runs for the IOC4 and works because
  the two attach structures start with the same five fields and the byte bus base is the same `0x80000` that routine tests for.
- The driver reads and writes all registers at plain offsets on a big-endian processor, which agrees with IRIX ([byte lanes](byte-lanes.md)).
  A reading list for an operating system with its own IOC4 driver is `iof.c`, `iofreg.h`, `com_iof.c`, `dsrtc.c` and the IOC4 parts of
  `iockbc.c` and `ip27_machdep.c`, plus `xbridge.c` for the Device register choice. For the ATA channel, ring DMA and the pin blocks,
  use SGI's Linux ([notes](linux-driver-notes.md), [ATA](ata.md)) and the IRIX objects on [the chip page](README.md).

## Sources

OpenBSD sgi sources at `7011342f6a72`: the files in the table. NetBSD `07004b2a9dac` (`sys/arch/sgimips`, `sys/dev`).
