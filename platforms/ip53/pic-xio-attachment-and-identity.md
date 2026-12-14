# How the Origin 350's PIC attaches to the Bedrock and the XIO fabric, and which identities software sees

In an Origin 350 compute module the published block diagram draws one PIC on a 2.4 GB/s link to the Bedrock, two PCI buses of two slots below it, and an Xtown2 channel to the other module's PIC; software sees the PIC as two bridge heads, `0xd102` and `0xd112`, 0x800000 apart in one widget, and the public sources do not say where the crossbar identity `0xd100` sits. Grades follow [AGENTS.md](../../AGENTS.md): **established**, **inferred**, **unknown**.

## What the product guide draws (established as drawn)

*Origin 350 Server System User's Guide*, 007-4566-001, Figure 2-2, printed p. 70 (PDF p. 96), rendered and read:

- Each module, base and expansion, contains one Bedrock and one PIC. The Bedrock and PIC are joined by a link labelled
  2.4 GB/s. The Bedrock has the four processors with their L2 caches, the memory/directory block and, between modules,
  a NUMAlink 3 channel (3.2 GB/s full duplex, 1.6 GB/s each direction).
- The PIC serves four slots drawn as "PCI bus 1 slot 1", "bus 1 slot 2", "bus 2 slot 1", "bus 2 slot 2". In the base
  module the IO9 card is drawn on bus 1 slot 1; the guide's text (printed p. 69) puts it in the lowermost slot and says
  the slot sharing its bus takes a PCI card of 66 MHz or slower.
- An "Xtown2 channel", 2.4 GB/s full duplex (1.2 GB/s each direction), runs between the two PIC boxes.
- No separate crossbar chip is drawn in either module. The drawing is a product block diagram: it shows neither the
  package boundaries nor the widget numbers, so it neither proves nor excludes that the crossbar function lives in the
  PIC package.
- The same guide's text on the Bedrock (printed p. 119, from a prior note, not re-read here) describes the Bedrock's own
  central crossbar, I/O interface and local block, which is a different crossbar from the PIC-side one.

Chip-level pages for the same machines: [PIC](../../devices/pic/README.md), [PXBOW and the crossbar family](../../devices/xbow/family.md),
[option connectors](../ip35/pic-option-connector-map.md), [Tezro widgets](../ip35/tezro-widgets.md).

## The software identities (established, public source read)

| Identity | Value | Source |
|---|---|---|
| Crossbar face of the PIC family, "PXBOW" | part `0xd100`, comment "PIC" | Linux `arch/ia64/sn/include/xtalk/xbow.h` line 277 (linux-mips `c9bace5bce3ea330dec7696e4bf54b2f48b5cba8`); OpenBSD `sys/arch/sgi/xbow/xbowdevs.h` line 39 (`2df91d80c104636deeef8124252ddd5951b55fbf`) |
| PIC bridge heads | `0xd102` (bus 0), `0xd112` (bus 1), manufacturer `0x24` | OpenBSD `xbowdevs.h` lines 57 to 61: "PIC is really a single chip but with two widgets headers ... The second widget register set uses 0xd112"; Linux 2.4 (`8ef7d46c94d54ae907217463caf30ad4de88211b`) `arch/ia64/sn/io/cdl.c` lines 36 to 46 attach both to the PIC driver and `0xd100` to the crossbar driver |
| Second head offset | `+0x800000` from the widget | OpenBSD `xbridge.c` line 680 (`BRIDGE_BUS_OFFSET`); the header comment (line 43) calls them "two contiguous widgets, each supporting 2 PCI-X devices" |
| Crossbar predicate | `IS_PIC_XBOW` tests part `0xd100` and the crossbar manufacturer | Linux `xbow.h` lines 295 to 296 |
| Status source-ID field, bits 9:6 | marked "Xbridge only" | Linux `xbow.h` line 253 |

The 2009 OpenBSD dmesg of a real Origin 350 (part 5 of the OpenBSD on SGI series) names the widget-zero part "Bedrock" (`0xc110`). That agrees with the Bedrock's own part in IP53 captures (see [the Bedrock network interface page](../../devices/bedrock_ni/README.md)), and conflicts with the PXBOW `0xd100` above and with the set of parts the PROM accepts at widget zero (part 0, `0xd000` and `0xd100`; see [the PIC census page](../../devices/pic/facts-outside-census.md)). Observed for the printed text; which identity widget zero shows on the PIC-side crossbar is unknown, and would be settled by reading widget zero's identity register on a real Origin 350.

Nothing here is a statement about silicon: the headers and tables are driver classifications. The OpenBSD header's
"two widget headers" is one chip with two register sets, not two independently enumerated XIO widget numbers. The public
OpenBSD Origin 350 boot report (OpenBSD on SGI, part 5, 2009; carried from a prior note, not re-read here) shows the
software bus `xbow0` attaching a Bedrock of revision 3, then one PIC (`xbridge0`) at widget 15, revision 3, with two PCI
buses under it, both printed as bus 0. It reports no crossbar widget separate from the PIC. Tezro inventories print PICs at widgets 11 and 15
([Tezro topology](../ip35/tezro-io-topology.md)).

## Not settled

| Question | Grade | What would settle it |
|---|---|---|
| Whether the crossbar identity `0xd100` is a separate die, the PIC's own widget-0 face, or a software label, and where widget 0 sits in the Origin 350 address map | unknown | a revision-matched PIC or board schematic, or a read of widget 0 identity on the machine |
| Exact Bedrock-to-PIC and Xtown2 paths inside the ASICs (the drawing gives rates and boxes only) | unknown | the same |
| Whether the PIC's physical package holds both heads | inferred from the two-head register layout; not shown by the guide | the same |

## Sources

- SGI, *Origin 350 Server System User's Guide*, 007-4566-001, printed pp. 69 and 70, Figure 2-2 (read); p. 119 (carried).
- Linux (linux-mips) `c9bace5bce3ea330dec7696e4bf54b2f48b5cba8`: `arch/ia64/sn/include/xtalk/xbow.h`; Linux 2.4
  `8ef7d46c94d54ae907217463caf30ad4de88211b`: `arch/ia64/sn/io/cdl.c`.
- OpenBSD SGI `2df91d80c104636deeef8124252ddd5951b55fbf`: `sys/arch/sgi/xbow/xbowdevs.h`, `xbridge.c`.
- OpenBSD on SGI, part 5, 2009 (Origin 350 dmesg). Carried from a prior note.
