# What public sources name for the PIC, what they leave out, and what a posted Linux series adds

The only public pointer to a PIC specification is a comment in SGI's 2.4-era Linux headers that names a "PCI Interface Chip (PIC) Volume II Programmer's Reference", revision 0.8; no copy has turned up, so every PIC register fact in this repository rests on drivers, shipped binaries and sibling-chip specifications. Grades follow [AGENTS.md](../../../AGENTS.md): **established**, **observed**, **software expectation**, **inferred**, **approximation**, **unknown**.

## The manual the headers cite (established as a citation)

- Linux 2.4 `include/asm-ia64/sn/pci/bridge.h` (linux-mips branch `linux-2.4`, `8ef7d46c94d54ae907217463caf30ad4de88211b`)
  lines 1425 to 1426: "section 5.2.1 Figure 4 of the 'PCI Interface Chip (PIC) Volume II Programmer's Reference'
  (Revision 0.8 as of this writing)". The same header (lines 14 to 31) quotes "the PIC manual" for the word and
  doubleword access rules, and `pic.h` (line 29 on) quotes it again for the device-0 numbering. Neither gives a document
  number or page. This is the missing programmer's reference the PIC README records. The pinned `linux-2.4.37` tree has the same text at the same lines.
- Public hosts of SGI hardware documents list only three ASIC specifications that could be siblings: *Bridge ASIC
  Specification*, revision 4.0 for Rev D silicon (dated 1998-04-26 in its file name), *XBridge ASIC Specification*,
  revision 0.5 for Rev A silicon (1998-06-11) and *Crossbow ASIC Specification*, revision 12.0 (1996-10-18). A bounded
  archive query of that directory for other PDFs returned the same three. No PIC specification and no PIC revision
  table was found there or in the retained SGI technical-publications library (searches by "PCI Interface Controller",
  "PIC ASIC", "PXBOW", widget-identity terms). Carried from prior notes; not repeated here. This is a bounded negative
  result, not a statement that no copy exists.
- The 2.4 header's rule that a word access at a doubleword boundary reads or writes bits 31:0 and that other word
  accesses are unsupported does not conflict with the drivers' 64-bit accessors once the erratum table is read: all
  revisions need 64-bit stores ([revision differences](../README.md#revision-differences-what-the-24-era-sgi-driver-sources-say),
  erratum PV854697).

## PCI identifiers (established, public headers read)

- Linux `include/linux/pci_ids.h` (linux-mips `c9bace5bce3ea330dec7696e4bf54b2f48b5cba8`, lines 1063 to 1066) has the SGI
  vendor `0x10a9` with IOC3 `0x0003`, Lithium `0x1002` and IOC4 `0x100a`, and no PIC entry. OpenBSD `sys/dev/pci/pcidevs`
  (`7011342f6a727cf761a7e4e900ec3923a90ba1ad`, lines 7898 to 7902) lists IOC3, RAD1 `0x0005`, Tigon `0x0009`, IOC4
  `0x100a` and IS1 `0x100c`, and no PIC entry. So the public drivers identify the PIC only by its XIO widget identity (`0xd102`,
  `0xd112`); no public source read here gives it a PCI vendor and device pair.
- A community PCI identifier list (snapshot of 2026-10-01) names SGI `0x0001` "Crosstalk to PCI Bridge" and `0x100a`
  IOC4, with no PIC entry. Carried from a prior note; do not assign the generic bridge name to the PIC.

## How the public OpenBSD driver reaches the identity word and the PIC registers (established, read)

OpenBSD SGI `7011342f6a727cf761a7e4e900ec3923a90ba1ad`: the generic widget helpers add 4 to the address for a 32-bit
access (`widget_read_4` and `widget_write_4` use `a | 4`, `sys/arch/sgi/xbow/xbow.h` lines 109 to 127), so a 32-bit
access reaches the low word of a big-endian 64-bit register slot. The IP35 widget probe reads the identity with a
32-bit load at `WIDGET_ID | 4` of the short window, guarded or unguarded (`sys/arch/sgi/sgi/ip27_machdep.c` lines 605
and 618 to 634), and does this for every widget number, a PIC head included. After the part is identified, a PIC gets
register accessors that only use 64-bit operations: the driver says "due to hardware bugs, PIC registers can only be
accessed with 64 bit operations, although the hardware was supposed to be directly compatible with XBridge on that
aspect" (`sys/arch/sgi/xbow/xbridge.c` lines 329 to 331, installed at line 738 for any PIC revision). A separate wrapper
for the revision 1 interrupt-enable problem is selected at line 751 (`xb_revision <= 1`). The PROM's `bridge_sanity`
and its neighbours use 32-bit accesses at `+4` slots on a PIC
([facts-outside-census.md](../facts-outside-census.md#four-byte-accesses-to-the-pic-window-the-ip35-prom-6210-and-the-irix-6530-kernel)),
as the OpenBSD identity probe does. Whether the Bedrock widens a 32-bit processor access into a 64-bit XIO request, or
the PIC accepts 32-bit requests on some registers, is **unknown**: neither source observes the XIO packet.

## A posted Linux series for the IP35 machines (inferred; carried, patch text not re-read here)

A public linux-mips posting of 2026-10-01 (patches 18 to 30 of 38; its cover letter says it was tested on a Fuel and a
Tezro, and the maintainer's reply records no acceptance) adds IP35 support to mainline Linux. Treat it as a software
expectation by a driver author, not as a landed change and not as a hardware measurement. What it asserts about the parts
on this page:

| Patch | Assertion |
|---|---|
| 18, 22 | The crossbar board is found under a P-brick crossbar kind when the midplane lookup misses; widget part `0xd100` is probed as PXBOW through the crossbar probe, which then finds the widgets behind it. |
| 23 | PIC is one widget with two Bridge-shaped register blocks at offsets 0 and `0x800000`, and one Linux PCI host is created per block; the author says PIC rejects a 32-bit store to half of a 64-bit register, and the accessor reads and writes the containing 64-bit register. |
| 24 | Linux root-bus device number `d` maps to PIC configuration window `d + 1` (device 0 is the bridge itself); PIC interrupt destinations are full XIO addresses with the source number above the low 48 bits (the older `linux-ip35` tree at `9f613a321ea03fb91bd9947cca7dda2888ccb447` puts the software level in bits 63:48 of each per-pin register, `pci-sgipic.c` line 73); Linux clears the no-snoop and relaxed-ordering fields of Control and the three write-request RAM arrays at probe. |
| 21 | In PCI-X mode Linux maps DMA as `0x80000000 + physical address` with a 32-bit device limit, and says the 64-bit direct address form completed commands but moved no data in its setup; it says IRIX does not use this policy. |
| 20 | An IOC3 Ethernet driver must not put the Bridge 64-bit attribute bits into a 32-bit direct-window address, which otherwise produced a malformed address and PCI errors on receive. |
| 26 | IOC4 is matched by PCI product `0x100a`, split into a serial and an other interrupt bank, with serial DMA disabled and the UARTs in 16650 PIO mode; the UART clock is set to 66,666,667 Hz with a comment tying it to an IX-brick; the byte-bus device 0 at `0x80000` is given a 32 KiB RTC resource for an M48T35 driver. |
| 27 | The early-console PCI "type" field is not a reliable IOC3 or IOC4 discriminator (a Tezro IOC4 reads `0x0300fafa`); the UART layout is taken from the console record's base address instead. |
| 30 | The L1 component carrying the board part varies and is undocumented; the driver scans components 0 to 7 and uses the first part-number prefix it recognises, and reuses it for every XBridge or PIC on a multi-brick system. |

Checks that were possible against held sources:

- The M48T35 resource size is the constant the mainline IOC3 driver already uses: `drivers/mfd/ioc3.c` line 35 defines
  `M48T35_REG_SIZE` as 32768 (Linux `db2ddb87143519e20a95aa36c60b36107b736a58`, read). That size is a driver constant;
  [the IOC4 byte-bus page](../../ioc4/bytebus-clock.md) already records that the fitted part and its decode are unknown, and
  OpenBSD touches only the eight clock bytes there.
- `0x0300fafa` is one of the identification dwords the IP35 PROM's configuration check names (the hub UART entry, see
  [the configuration-space check](prom-pci-config-reset-diagnostic.md)), which fits patch 27's remark that it is not a
  PCI identifier of the IOC4 itself. The fit is by value only (**inferred**).
- Patch 26's 66,666,667 Hz agrees with the clock page's record of the same Linux constant
  ([UART clock](../../ioc4/uart-clock.md)); the fixed value is a driver choice, not a board measurement.

## What stays open

| Question | Grade | Route |
|---|---|---|
| PIC revision 3 reset values, widget identity bit 0, cold versus warm reset | unknown | the programmer's reference named above, or a read before firmware writes (needs the owner's approval) |
| How a 32-bit processor access at `+4` reaches a PIC that the drivers say needs 64-bit accesses (Bedrock conversion or a PIC feature) | unknown | a bus capture on both sides of the Bedrock for one identity read |
| Source of PIC status bit 24 in the PROM's diagnostic beyond the public name "invalid address" | inferred (see the `0x7c` write section of [facts-outside-census.md](../facts-outside-census.md)) | the same capture |
| What the PIC does at `+0xb0`: the SN2 Linux map names it `p_ate_parity_err` under the group label "Number In A Can or ATE Parity Error", and OpenBSD's shared Bridge/XBridge/PIC header names `+0xb0` `BRIDGE_NIC`. Neither gives PIC fields, reset or bit-slot completion, and nothing says whether a one-wire bus is shared by the two heads | unknown (the census reads `+0xb0` once, as a parity-error register in the PROM's error dump) | a PIC-revision-matched specification, or a read taken before firmware touches it (needs the owner's approval) |

## Sources

- Linux 2.4 `8ef7d46c94d54ae907217463caf30ad4de88211b`: `include/asm-ia64/sn/pci/bridge.h` lines 14 to 31 and 1425 to 1426,
  `include/asm-ia64/sn/pci/pic.h` line 29.
- Linux (linux-mips) `c9bace5bce3ea330dec7696e4bf54b2f48b5cba8`: `include/linux/pci_ids.h`; Linux
  `db2ddb87143519e20a95aa36c60b36107b736a58`: `drivers/mfd/ioc3.c`; `linux-ip35`
  `9f613a321ea03fb91bd9947cca7dda2888ccb447`: `arch/mips/pci/pci-sgipic.c`.
- OpenBSD SGI `7011342f6a727cf761a7e4e900ec3923a90ba1ad`: `sys/dev/pci/pcidevs`.
- Public linux-mips mailing-list posting of 2026-10-01 ("IP35 support", patches 18 to 30 of 38) and its cover letter.
  Carried from a prior note; not re-read here.
- Linux (linux-mips) `c9bace5bce3ea330dec7696e4bf54b2f48b5cba8`: `arch/ia64/include/asm/sn/pic.h` lines 111 to 113; OpenBSD SGI `7011342f6a727cf761a7e4e900ec3923a90ba1ad`: `xbridgereg.h` line 74.
- Public archive listing of SGI ASIC specifications and a community PCI identifier list (2026-10-01 snapshot). Carried from prior notes.
