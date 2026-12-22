# Origin 300 PCI expansion module

The Origin 300 PCI expansion module adds six PCI buses to an Origin 300 over NUMAlink. Its
NUMAlink end is a Bedrock interface card (BIC). Three XBridge chips, U0, U1 and U2, drive the six
PCI heads. This page records the physical topology, the chip composition, the XBridge modes and
the PCI data width, with what is unknown. It holds no register contract. Register facts for the
chips on the card are in their own pages, linked below. Each fact carries a label as in the rest of
this repository. **Established** means a published guide or specification states it, with the
citation. **Inferred** means reasoned from established facts. **Unknown** means not settled, with
the route that would settle it.

The NUMAlink module that joins base and expansion modules is on [origin300-numalink-module.md](origin300-numalink-module.md).

## Sources

- **PCI Expansion Module User's Guide**, SGI `007-4499-002` (5.0-V and/or 3.3-V support), cited as
  `007-4499-002 p. N` by printed page. Its earlier edition `007-4499-001` is cited by its own number.
- **Origin 300 System with NUMAlink Module User's Guide**, SGI `007-4498-002`, cited as
  `007-4498-002 p. N`.
- **Xbridge ASIC specification rev 0.5**, dated 10/1/98, held here as
  [references/documents/specs/xbridge-asic-specification-rev0.5.pdf](../../references/documents/specs/xbridge-asic-specification-rev0.5.pdf)
  and cited by printed page. It is a design-stage specification, so its statements are plans
  until silicon confirms them.
- **Public Linux SN1 `pcibr.c`**, `arch/ia64/sn/io/sn1/pcibr.c` in the `references/code/linux-2.5.40`
  pin (`7570df54ef8c`), lines 262 to 273, the widget-to-bus table.

The guide page numbers and the Linux table were re-read in a later verification pass against the
retained guide text and the pinned source. The Xbridge pages were read in the held PDF.

Printed pages used: `007-4499-002` pp. 12, 36 to 41, 46, 48, 50 and 52; `007-4498-002` pp. 10 to 11, 96 and 98; `108-0240-002` pp. 2-14, 2-16 and 2-18 (NI
translation and routing, II requester storage on a compute brick). The public owner inventory the six-widget reading rests on is the Nekonomicon thread 11542
(`nekonomicon.irixnet.org/forum/14/11542/1.html`). Linux and OpenBSD consumers are cited in the software-expectation section below.

## Physical topology

**Established** (`007-4499-002 p. 12`, figure 1-8). A compute module's LINK (NI) connector is cabled
straight to the expansion module's NI connection.

**Established** (`007-4499-001` and `007-4499-002`, printed p. 13). Routed operation is supported on
NUMAlink ports 2 to 5. The module does not work on ports 1, 6, 7 or 8. The product-description
chapters give the reason: ports 2 to 5 carry USB signals, and the module has no external USB port, so
it talks to the L2 controller through the NUMAlink module's port and USB hub (`007-4499-001` p. 48,
`007-4499-002` p. 52). The restriction is also on the [NUMAlink module page](origin300-numalink-module.md).

## Chip composition and PCI heads

**Inferred.** The BIC carries a Bedrock and three XBridge chips. U0 has two PCI heads inside the
chip, E and F, and four external widgets, `0x8`, `0x9`, `0xc` and `0xd`. U1 and U2 each carry two
PCI heads, E and F, and each connects to two of U0's external widgets. The basis is the guide's
wiring and a public owner inventory that lists six PCI widgets.

**Established** for the one machine it shows (public owner inventory, Nekonomicon thread 11542): the module's six bus paths are XBridge widgets 8, 9, 12, 13, 14 and 15, under a BIC with part number `030-1740-001` revision F and a motherboard `030-1724-001` revision E, with 0 MB and no processors in the module. The inventory gives no ASIC revision for the BIC or the XBridges (board revisions F and E are not silicon revisions), so those are **unknown**.

The widget-to-bus map below is **inferred** for this product. The Linux table is established, which this page rates as inference. The guide wiring and the owner inventory then
place each widget on a head.

| Widget at U0 | PCI bus | Head and connection |
|---|---|---|
| `0x8` | 2 | U1 head E, through U1 head D to U0 widget `0x8` |
| `0x9` | 1 | U1 head F, through U1 widget `0x8` to U0 widget `0x9` |
| `0xc` | 5 | U2 head F, through U2 widget `0x8` to U0 widget `0xc` |
| `0xd` | 6 | U2 head E, through U2 head D to U0 widget `0xd` |
| `0xe` | 4 | U0 head E, internal |
| `0xf` | 3 | U0 head F, internal |

So U1 serves buses 1 and 2, U0 serves buses 3 and 4, and U2 serves buses 5 and 6.

This is a software-derived map, not a scan of six buses on a machine. A register test of the six
heads has to tell U0's crossbar apart from its two internal heads and its four external heads.

## Processors, memory and the BIC's processor interface

**Established** (`007-4499-002 p. 50`). PI0, PI1 and MD are unused, because the module has no
processors and no memory. The BIC's Bedrock therefore has no CPU and no local memory.

The CPU-present registers, PI A and B at offsets `0x40` and `0x48`, are on the
[Bedrock processor interface page](../../devices/bedrock_pi/README.md). Whether a remote I/O access to
the BIC reaches those words, and what they read, is unknown (see below).

**Inferred.** The remote-window addresses of the CPU-present words, if a remote I/O read reaches them: PI0 CPU-present A and B at `0x40` and `0x48`, PI1 at the same
offsets plus a stride of `0x200000`. For the BIC at NASID 1 the remote physical addresses (NASID shifted left 33 added to the local-block offset `0x1800000` plus
the register offset) are `0x201800040`, `0x201800048`, `0x201a00040` and `0x201a00048`. The guide says only that PI0, PI1 and MD are unused; it does not say the
registers are inaccessible, so what a remote access reads is unknown (a revision-matched register capture or a board specification would settle it).

**Established (address spaces of the two forms).** The remote form above is a 40-bit physical address in I/O space. An R10000-family processor
takes the space from bits 58:57 of an uncached xkphys address, 1 for I/O, so a guest reaches `(1 << 33) + 0x1800000 + register` at
`0x9200_0000_0000_0000` plus that value, and the 40-bit physical address carries no space bits of its own (OpenBSD `mips64/include/cpu.h`
lines 92 to 113 and `sgi/include/mnode.h` lines 46 to 49; linux-ip35 `mach-ip35/spaces.h` lines 17 to 22). The node number is bits 39:33
(seven bits, 8 GB a node; linux-ip35 `sn/sn1/addrs.h` lines 64 to 69). The window is widget 1 of the node's small windows, 16 MB each: the low
8 MB of widget 1 (`0x1000000` to `0x17fffff`) is the position-independent alias of the node's own registers, and `0x1800000` and up is the
node-named form (Linux `REMOTE_HUB_ADDR` and OpenBSD `IP27_RHUB_ADDR` both add `0x800000` to widget 1's base; PI1 adds `0x200000`, OpenBSD `hub.h`
line 114). The form is the same on the Origin 200 apart from the node field width. None of the SN0 and SN1 headers read has a bit-41 or
`0x2 << 40` prefix, or a physical address above bit 39.

**Inferred (the QEMU form).** `0x20001800000` is `(2 << 40) + 0x1800000`: the model's machine-bus encoding, which puts the space above bit 39
as the attribute plus one (Hub special `1 << 40`, I/O `2 << 40`, memory special `3 << 40`; QEMU `hw/mips/sgi/sn1-node.c`), with the node field
already subtracted. It is not a guest-visible address and not a local alias: a guest cannot form it, and with a zero node field it would name
node 0's registers, not the BIC's. The BIC's own registers are `(2 << 40) + (NASID << 33) + 0x1800000 + offset` in that encoding, or
`0x9200_0000_0000_0000 + (NASID << 33) + 0x1800000 + offset` from a processor.

**Inferred.** The BIC's board-identification word. The PROM compares bits 15:12 of the board-identification word with `0xc000` among its classes, and the kernel
treats class `0xc` as the PE-brick class (see [the IP35 board-word page](../../software/firmware/ip35/ip35-board-word-and-config-block.md)). So the BIC's class field is read as `0xc` (bits 15:12), with the low bits unknown. The software inventory of a
module with the BIC lists an I/O-only peer record with zero memory and no CPU entries; its exact discovery fields, NASID assignment and record storage address are
unknown, and an I/O-only peer must be distinguishable from a compute node in memory descriptors, master selection and CPU launch.

## Serial ID EEPROM

**Established** (`007-4499-002 p. 46`). A real module has a serial ID EEPROM. Its part, bus address
and contents are not given in the guide, so they are unknown.

## Power control

**Established** (`007-4499-002` pp. 28 to 33). The module has a rear power switch for its L1 controller and a front On/Off switch for the rest. Setting the rear switch to 1 lights the 12-VDC LED and the L1 shows "L1 running"; the 48-VDC LED (rear) and the On/Off LED (front) light when the module is powered on. Main power is switched three ways: the L2 command `r <rack#> s <slot#> pwr u` or `pwr d` (all slots by default), `ctc pwr u` or `ctc pwr d` at the L1 prompt of a compute module, or the front switch. The shutdown procedure turns the L1 off with the rear switch only after main power is down, so the L1's 12-V supply and the 48-V main supply are separate.

**Unknown.** Rail sequencing, reset masks, hot-plug timing and power-good feedback; the guide gives none. Whether the module's chips keep their state across a main-power cycle; would be settled by a register read before and after a cycle on a real module.

**Established, carried from a prior reading of the selected L1 1.44.0 image (not re-derived here).** An outer command reply can report success without the remote controller having answered, and the local power handler separates a reported completion from an operation error; neither shows an electrical transition.

## What the stock PROM expects of the module

Both items are established from the IP35 PROM 6.210 payload (SHA-256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`); no physical read of either is held.

- **Board windows.** The PROM reaches a peer's board windows at the peer's remote Hub-special offsets `0x34000000` and `0x35000000`, with the NASID shifted left 33 in the address. Remote initialisation reads the first as 64 bits and requires `(value & 0xf000) == 0xc000` (load at `0x1fc57b64`), the expansion class on the [IP35 board-word page](../../software/firmware/ip35/ip35-board-word-and-config-block.md). The rack/bay helper reads the second as an unsigned halfword and takes ten rack bits and six bay bits, `(rack << 6) | bay` (load at `0x1fc57840`). The window addresses come from the public OpenBSD SGI `hub.h` (commit `2df91d80c104636deeef8124252ddd5951b55fbf`). Inferred: the L1 writes the same packing at startup (see the sysco page on the L1 in the PCI expansion chassis), so the second window is a latch the L1 loads. Unknown: the rest of the first word, the latch's power-on contents and its wiring.
- **Configuration storage read.** Discovery recognises the expansion identity and takes its serial path, then a later processor-configuration lookup still reads remote storage. For NASID 1 it loads at `0x900000023a1e0000` (physical `0x23a1e0000`) and copies a 28-byte outer-label candidate with aligned eight-byte loads. The producer builds the address from node-special offset `0x38000000` (the remote boot space, [IP35 boot flash](../../software/firmware/ip35/boot-flash.md)), a stride of `0x02000000` for the second position and label offset `0x001e0000`: `(1 << 33) + 0x38000000 + 0x02000000 + 0x1e0000 = 0x23a1e0000`. Public Linux SN1 `include/asm-ia64/sn/addrs.h` (commit `7570df54ef8cc5b42500d26562ff50fcbe265aa2`, lines 112 to 154) gives the remote-boot class and stride. US 6,751,698 B1 (printed pp. 29 to 30, as cited by the earlier Origami datasheet, not re-read here) describes Bedrock's flash interface and configuration storage in the system it covers. `007-4499-002` p. 46 and p. 50 identify the BIC and its separate serial-ID EEPROM. None names flash on the BIC or says what an absent device returns. Unknown: whether the BIC has such storage and what a read of an unpopulated position returns; would be settled by a board schematic or a capture of the read on a real module.

## XBridge modes

The Xbridge specification rev 0.5 describes two modes. The mode descriptions are **established** as
the specification's statements. Their use on this module is **inferred**: U0 runs in XBridge mode,
and U1 and U2 run in Super Bridge mode.

- **XBridge mode** (section 3.2, p. 44). The chip works like a Crossbow with two Bridge ASICs on
  ports `0xe` and `0xf`. The LLP config and NIC registers have no effect in this mode. The flash is
  reached through a space provided by the bridge on port `0xf`.
- **Super Bridge mode** (section 3.3, p. 45). The internal crossbar is disabled, and no access to it
  is provided. Both PCI bridges connect to external ports. The bridges power up as `0xe` and `0xf`,
  and the spec says they can be changed. The widget number field is control bits 3:0 (see
  [bridge-family.md](../../devices/bridge/family.md#xbridge)), and the register chapter (Table 42, pp. 134 and 135) prints a reset of `0xf` once for
  the PCI Bridge. The spec does not say whether the `0xe` bridge's field resets to `0xe` in this mode or the `0xe`/`0xf` are only the port
  numbers (unknown; the family page names the read that settles it). The port that powers up as `0xf` has access to the
  NIC register, and the other bridge's NIC register is unused. Each bridge's LLP config register
  configures its own link.

The rev 0.5 plan names the XD and X8 ports as the external ports, and says that may change. This
page does not name them.

**Reusable chip facts from the public Linux SN1 headers** (commit `7570df54ef8c`, established; see the XBridge and Bedrock NI pages): XBridge PCI-head part
`0xd002`, manufacturer `0x024`, known silicon revisions 1 and 2; NI link-up bit 1, local-reset bit 2, outgoing warm-reset bit 1 and outgoing link-reset bit 0.
They do not identify the chip revision or reset values this board has.

**Inferred (composition rules).** U0 runs in XBridge mode and forwards four external widgets (`0x8`, `0x9`, `0xc`, `0xd`) to four separate PCI heads, while its internal
E and F heads serve buses 4 and 3. U1 and U2 run in Super Bridge mode and need no nested crossbar register windows in this composition. A processor window selects the six
ordinary U0 widget destinations; it does not select U1 or U2 crossbar identities. In Super Bridge mode the head control (bits 3:0) sets the head's own widget number and the
packet source identity it sends; it does not renumber U0's fixed internal E/F destination routing. The bridge-mode distinction is checked against the specification's printed
p. 45 (the XBridge routing review).

**Established (DMA and interrupt target)** (Linux SN1 `pcibr.c` at `7570df54ef8c`, lines 3730 to 3824; OpenBSD `xbridge.c` at `2df91d80c104636deeef8124252ddd5951b55fbf`,
lines 2030 to 2079): the driver derives the direct DMA target and base from the platform translation and keeps the same target for direct DMA, translated DMA and
interrupts to preserve completion ordering; OpenBSD obtains the target hub widget for the selected compute-memory range. This is the software's expectation for a route
to compute memory. It does not define the expansion module's interchip or NI forwarding transaction.

## PCI data width

**Inferred.** The guide `007-4499-001`, figure 3-5, labels each 66 MHz bus with a 512 MB/s peak. A
32-bit data path at 66 MHz peaks at about 266 MB/s, so the label suggests 64-bit data phases. The label is on printed pages 36 to 37 of `007-4499-001` (PDF pages 54 to 55), the `PCI Expansion Module User's Guide`; each of the six buses is labelled 66 MHz with a rounded 512 MB/s peak.

- The guide does not state which slots wire REQ64# and ACK64#. This is **unknown**.
- The guide says the slots support 32-bit or 64-bit addressing. That does not settle the data width.
- The SGI Gigabit Ethernet guide `007-3819-004` identifies its fiber and copper boards as 32/64-bit
  PCI devices and lists Origin 300 support. It does not give the width negotiated in an installed
  slot. The chip on those boards, and the one bus-width flag it reads, are on [tigon.md](../../devices/tigon/README.md).

## The rear XIO connector and which port it uses

- The Origin 300 User's Guide 007-4365-002 (printed p. 8) describes the rear XIO connector: "This Crosstown2 connector connects an SGI
  Origin 300 server to an InfiniteReality graphics pipeline. This connection is made with a NUMAlink 3 cable at 800 MB/s in each
  direction." Established (manual statement). The same page says a peer-attached PCI expansion module connects through the LINK
  (NUMAlink) connector. No held manual says the connector also takes P-brick and X-brick enclosures; that is unknown.
- Inferred: the XBridge crossbar section serves the connector, since the Bedrock's own XIO port is the host port `0xa`. Unknown: which of
  ports 8 to `0xd` it is wired to. Would be settled by `hinv` or the hardware graph of an Onyx 300 with a graphics brick, or by the
  per-link widget-present status for links 8 to `0xd`.
- Unknown: which host port (A or B) a boot I-brick uses on an Origin 3000, and what revision line it reports. 108-0240-002 names both ports
  without a boot-path rule; [the P-brick page](pbrick.md) states a similar unknown.

## Unknown

| Open item | Evidence that would settle it |
|---|---|
| The BIC's Bedrock and XBridge silicon revisions, and their reset values | A board specification, or register reads from an installed module that match the chip identification words |
| Which slots wire REQ64# and ACK64# | A board wiring document, or a physical transaction capture |
| Whether a remote I/O access reaches the BIC's CPU-present words, and what it reads | A register capture from a real module |
| The serial ID EEPROM's part, bus address and contents | A board specification, or an inventory of a real module |
| The NI packet commands, discovery and L1 control of this module | A published hardware overview, or a public software consumer that addresses the module |

These items are also listed in [open-questions.md](../../questions/README.md).

| NI packet commands, source and destination packet IDs, credits, ordering across links, BIC NI routing-table programming and the remote PIO aperture | A published hardware overview, or a public software consumer that addresses the module |
| Hardware timeout, retry, partial-write result and error code of a transaction to the BIC; whether NI link-up establishes slot power (it does not by itself in the guides) | A register capture from a real module, or a published power description |
| Application of the compute Bedrock's NI translation and II requester roles (`108-0240-002` pp. 2-14, 2-16, 2-18) to the BIC | A BIC specification or a register capture (an inferred source transfer, not a measured route) |

## Related pages

- [origin300-numalink-module.md](origin300-numalink-module.md): the router enclosure that joins base and expansion modules.
- [bedrock-network-interface.md](../../devices/bedrock_ni/README.md) and [bedrock-io-interface.md](../../devices/bedrock_ii/README.md): the Bedrock NI and II registers that the BIC's Bedrock uses.
- [bedrock-processor-interface.md](../../devices/bedrock_pi/README.md): the PI registers named above.
- [bridge-family.md](../../devices/bridge/family.md): the Xbridge register facts and its part and revision.
