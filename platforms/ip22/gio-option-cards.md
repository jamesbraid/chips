# Indigo2 and Indy (IP22, IP24) GIO option cards: slot bases, the product-ID word and who reads it

How the PROM and IRIX find a GIO card that is not a graphics board on the Indigo2 (IP22) and the Indy (IP24): which addresses, which word, and the ID values that known cards answer. The
graphics slots, interrupts and arbitration are on [gio-graphics-slots.md](gio-graphics-slots.md); the ID-word layout and the empty-slot behaviour of the older Indigo are on
[the IP20 GIO page](../ip20/gio.md) and apply here unchanged. Labels as in [AGENTS.md](../../AGENTS.md), with *software expectation* for what public drivers do and *observed* reserved for hardware reads (there are none).

Read from the IRIX 6.5.22 IP22 objects (the one `IP22boot` set serves both the Indigo2 and the Indy, told apart by the Full House test): `kernel.o` (sha256
`f41fddca9da2e0888aeef95383ec785fd7c4b4feb63df00a684b2f9ce61e7c80`), `if_xpi.o` (`e5ccb06addd57654dfc634266f92dc118911f935dc2118cadba04ce522aa6dc2`), `if_gfe.o`
(`93243503aea6eccf33aef7ef7ac816a90b163139450c80dbd777b9a491926658`) and `if_eg2.o` (`d20778bd5aa9cdeb4377fbf0263529228cb087013b2177e8bd5d1f81441d486d`); the IP22 5.3 Rev E and IP24 5.3 Rev B10 PROMs
([prom-images.md](../../software/firmware/prom-images.md)); the public Linux `arch/mips/sgi-ip22/ip22-gio.c` and `arch/mips/include/asm/sgi/gio.h`; NetBSD `sys/arch/sgimips/gio/giodevs` and
OpenBSD `sys/arch/sgi/gio/gio.c`; and the GIO bus specification v1.1 draft (printed pp. 2-12, 2-13).

## Short answer

- **The PROMs read no product-ID word.** They probe graphics boards only, at `0x1f000000` and `0x1f400000`, by touching board registers; they never address `0x1f600000`. **Established** for the address tables and
  `lui` constants found, **inferred** that no other path builds those addresses.
- **IRIX has no generic slot scan.** Each GIO network driver's `*edtinit` routine is passed a structure whose address field it reads, and validates the card itself: `if_xpi.o` reads the word and
  accepts a low byte of `0x01`; `if_gfe.o` accepts `0xb8`; `if_eg2.o` does not use an ID at all (write and read-back, below). **Established.**
  That the kernel configuration fills the address field is **inferred**; the configuration entries are not among the objects held, so *which* slot base each driver is given is **unknown** from binaries.
- **Linux and BSD do read the word**, at the slot bases below, with one 32-bit load (Linux also tries a byte and a halfword, below). **Software expectation.**

## Slot bases and numbers

| Slot | Physical base | Window | IRIX hwgraph node (`gio_hwgraph_lookup`) | Present on |
|---|---|---|---|---|
| Graphics (GFX) | `0x1f000000` | 4 MB | `node/io/gio/2` | Indigo2 (an option slot there); on an Indy it is the graphics board's own window |
| Expansion 0 (EXP0) | `0x1f400000` | 2 MB | `node/io/gio/0` | Indigo2 and Indy |
| Expansion 1 (EXP1) | `0x1f600000` | 4 MB decoded, 2 MB defined | `node/io/gio/1` | Indy and Challenge S; **not** on an Indigo2 base board before the `IP22-006` revision (see the graphics-slot page) |

- `gio_hwgraph_lookup` (`kernel.o` `0x2105c` to `0x21100`) compares its argument with `0xbf000000`, `0xbf400000` and `0xbf600000` and picks slot number 2, 0 and 1; for any other address it calls
  `hpc_hwgraph_lookup`. It formats the hwgraph path `node/io/gio/<slot>` (format string at `kernel.o` `.rodata` `0x2318`). **Established.** It is the only code in `kernel.o` that holds the three slot bases
  as constants (a search of every `lui` of `0xbf00`, `0xbf40`, `0xbf60`).
- `wd93_init` (`kernel.o` `0x72fc`) also probes inside the EXP1 window: `badaddr(0xbfb02000, 4)` and then `badaddr(0xbf9801c0, 4)` (`0x738c`, `0x73d8`), and ORs `0x1024` or `0x2028` into the shared `gio64_arb` word
  (`gio64_arb_reg`) and writes it to the MC (`0x73f0` to `0x7410`) depending on whether the second probe answers, then starts two wide-SCSI controllers (`wd95_earlyinit(4)` and `(5)`). **Established** for
  the addresses and the arbitration words; the probe is for a second HPC3 and its SCSI, on the base board or on a mezzanine in the GIO window, is **inferred**. This is the one place the kernel finds a
  GIO-window device by address without a driver's product-ID test.
- Linux (`ip22_gio_init`) probes slots 0 (GFX) and 1 (EXP0) on an Indigo2, and on an Indy slot 0 (only if the second HPC3's DMA word `pbdma[1]` reads without a bus error), slot 1 (EXP0) and slot 2 (EXP1). OpenBSD
  (`slot_bases`) adds GFX only for an Indigo2 and EXP1 only for an Indy or Challenge S. **Software expectation.** Its comment: three or four physical connectors on an Indigo2 but only two electrically
  distinct slots, GFX and EXP0; on an Indy both slots sit on the graphics board or the Challenge S mezzanine.
- The numbering differs by source: IRIX hwgraph and `setgiovector` count EXP0 as 0, EXP1 as 1 and GFX as 2; Linux counts GFX as 0, EXP0 as 1, EXP1 as 2.

## The product-ID word, as software reads it

The layout is on [the IP20 page](../ip20/gio.md#probing-a-slot-the-product-identification-word): bits 6:0 product, bit 7 "32-bit ID valid", 15:8 revision, 16 64-bit interface, 17 ROM present, 31:18 vendor.

- **IRIX reads only the low byte it needs.** `if_xpiedtinit` (`if_xpi.o` `0x6a44`) first calls `badaddr(addr, 4)` (non-zero means no board), then loads the word and compares `word & 0xff` with `1` (`0x6acc` to `0x6ad8`);
  on a mismatch it prints "no board" only when `showconfig` is set. `if_gfeedtinit` (`if_gfe.o` `0x330c`) calls `badaddr`, loads the word and requires `word & 0xff == 0xb8` (`0x3388` to `0x3398`), for unit 0 or 1 only. **Established.**
- **`if_eg2.o` probes without the ID.** `if_egedtinit` (`0x270c`) takes unit 1 and 2 (unit 0 is skipped; the on-board Ethernet belongs to another object) from a table of three bases in `.data` (`0xbfb80000`, `0xbfb00000`,
  `0xbf980000`). For each base it writes `0xaaaa` at `+0x10` and `0x5555` at `+0x50` with `wbadaddr_val`, reads `+0x10` back and requires `0xaaaa`, writes 1 to `+0x3c`, waits 10 microseconds, reads the word at `+0x11c`, writes 0 to `+0x3c`, and requires the low byte read to be `0x80`; it then reads the Ethernet address from NVRAM bytes 125 to 127 (`get_nvreg`). **Established** for the sequence. Unit 1's base is in the HPC window (Linux names `0x1fb00000` the second HPC3); unit 2's
  base `0x1f980000` is in the upper, reserved half of the EXP1 window, the same window `wd93_init` probes at `0x1f9801c0`. Which board answers there is **inferred** to be a second HPC3 on a mezzanine; no held source says.
- **Linux** reads the word with a 32-bit load. A bus error means no card. A pipelined bus, which the Indigo2 graphics slot cannot disable, may return the transfer size as data instead, so Linux also reads the byte at
  `+3` and the halfword at `+2` and accepts the card only if the byte, halfword and word agree where they overlap. Before the ID read Linux tests for a GR2 board (`base + 0x6a07c` reads `0xdeadbeef`), and when the word read finds nothing it tries the Newport status register at
  `base + 0xf133c`. **Software expectation**, and a model note: an empty pipelined slot may read as a small constant, not fault.
- **The word's bit 7 is part of the ID.** Linux and the BSDs name boards by `word & 0x7f`; IRIX compares the whole low byte, so `0xb8` is product `0x38` with the 32-bit-ID bit set.

## IDs seen in the held software

Column "low byte" is `word & 0xff` as a driver sees it (bit 7 set for boards that supply a 32-bit ID).

| Product ID | Low byte | Card | Source and grade |
|---|---|---|---|
| `0x01` | `0x01` | XPI low-cost FDDI | accepted by IRIX `if_xpi.o` (**established**); name from Linux and NetBSD (**software expectation**) |
| `0x02` | `0x02` | GTR Token Ring | Linux, NetBSD (**software expectation**) |
| `0x04` | `0x04` | Synchronous ISDN | same |
| `0x05` | `0x85` | ATM | same; Linux marks it a 32-bit-ID board |
| `0x06` | `0x06` | Canon interface | same |
| `0x07` | `0x87` | 16-bit SCSI | same |
| `0x08`, `0x09` | `0x08`, `0x09` | JPEG, double and single wide | same |
| `0x0a`, `0x0b` | `0x0a`, `0x0b` | XPI mezzanine FDDI devices 0 and 1 | same |
| `0x0c` | `0x8c` | SMPTE 259M video | same |
| `0x0d` | `0x8d` | Babblefish compression | same |
| `0x0e` | `0x0e` | E-Plex 8-port Ethernet | same; the IRIX `eg` driver does not test it |
| `0x10` | | SGI IMPACT (graphics) | Linux table only; the IRIX IMPACT objects probe by board table, not by this word ([gio-graphics-slots.md](gio-graphics-slots.md)) |
| `0x30` | `0x30` | Lyon Lamb IVAS | Linux, NetBSD (**software expectation**) |
| `0x35`, `0x36`, `0x37` | `0xb5`, `0xb6`, `0xb7` | Phobos G160, G130, G100 Ethernet | NetBSD, Linux; the low-byte column assumes bit 7 set as for `0x38` (**inferred**) |
| `0x38` | `0xb8` | Set Engineering GFE 10/100 Ethernet | accepted by IRIX `if_gfe.o` as `0xb8` (**established**); name from Linux and NetBSD |
| `0x7e`, `0x7f` | | "Newport", "GR2/GR3" | Linux's own stand-ins for boards with no ID word (not hardware IDs) |

Linux notes that IDs above `0x50` (and `0xd0` with bit 7) belong to third-party boards. The ID range and the 8-bit versus 32-bit rule are from the GIO specification (printed p. 2-12); the
Newport and GR2 graphics boards have no ID word.

## What the PROM does

- **Graphics only.** IP22 5.3 Rev E keeps a table of board bases `0xbf000000`, `0xbf400000`, `0` at image offset `0x71338` (IP24 at `0x75e0c`) and walks it from `0xbfc1b3f8` (a lookup is at `0xbfc1a274`) and probes each
  base with a graphics probe (`0xbfc1a000`; the roles are **inferred**, see [gio-graphics-slots.md](gio-graphics-slots.md)). The GR2 XMAP test at `0xbfc0662c` compares its base with `0xbf400000` to choose
  the slot's `STAT_0` pin in the extended I/O register `0x1fbd9900` (mask `0x04` for EXP0, `0x01` otherwise). **Established** for the table and the compare.
- **The hidden `gio` monitor command** (IP22 `0xbfc02b28`, IP24 `0xbfc02884`; table entry `.gio`, help text "gio info") prints only "gio speed %dMhz": 33 if bit 7 of the extended I/O register `0x1fbd9900`
  is set on a Full House board, else 33 if bit 3 of the IOC2 general-control register `0x1fbd984c` is set on a Guinness board, otherwise 25 (`0xbfc0cb28`; IP24 `0xbfc0c500`). **Established** for the code; that the
  bits mean 33 MHz is the command's own text. It lists no cards.
- **`hinv` and the ARCS tree** name graphics and the on-board devices; no GIO adapter node was found in either image's component strings. **Inferred** (string search, no full trace of the tree builder).

## Open

- The EDT addresses the IRIX configuration gives `if_xpi`, `if_gfe` and `if_eg2` (not in the held objects).
- What an empty option slot returns on an Indigo2 or Indy: bus error as on the Indigo, or the pipelined phantom read Linux guards against. No hardware read is held; Linux's own comment is the only source.
- Which board answers at `0x1f980000` (`if_eg2.o` unit 2 and the `wd93_init` probe), and what unit 1's `0x1fb00000` is on a board with no second HPC3.

These are listed in [questions/ip22-gio-option-cards.md](../../questions/ip22-gio-option-cards.md).
