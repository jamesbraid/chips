# PCI shoebox: the Origin 2000 PCI carrier assembly

The PCI shoebox is an XIO board for the Origin 2000 and Onyx2. It takes one XIO slot and gives three PCI slots,
built around one Bridge. Names askers use: PCI shoebox, PCI carrier assembly, PCI cardcage, Origin 2000 PCI XIO board,
`PCI_XIO` (the PROM's board name), `PCI-XIO` (the `hinv -mv` board name), `pci_xio` (the IRIX hardware-graph node), part
`030-1062`. The PROM types it as board type `0x26`, the PCI shoebox type, through the `030-1062-`
prefix ([the Crosstown page](../crosstown-ktown/README.md#prom-classification-of-the-origin-200-crosstown-board)). The Bridge
contract is on [the Bridge page](../bridge/README.md), and the PROM's `pciiox` routine that registers the
prefix is in the same page's kernel-routine section.

The Octane's three-slot PCI card cage is a different assembly. It has its own Crossbow port and its own IRIX name.
Its page is [the Octane PCI module page](../octane-pci-module/README.md).

Status: draft, imported from published sources, not independently reviewed. It adds no register contract.

Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown.

## Composition and identity

| Property | Grade | Evidence |
|---|---|---|
| The carrier assembly houses up to three third-party PCI boards, two full-size and one half-size, with up to 75 watts of power | established | SGI 007-3456-003, *Origin2000 Rackmount Owner's Guide*, "PCI Carrier Assembly" and Figure 2-11 (printed page 34), re-read. The page calls it the "PCI carrier assembly", not the shoebox. |
| The carrier takes one XIO slot and is built around one Bridge | inferred | the carrier page does not say either. The Bridge follows from the PROM's `pciiox` routine and the real `hinv` listings cited elsewhere in this repository; the single XIO slot follows from the board being an XIO board. |
| The guide's "PCI module" goes in XIO slot 2 (`io2`), which the PROM calls widget 12 | established for the guide's rule, for `io2` (both listings) and for widget 12 (the PROM listing) | SGI 007-3456-003, "XIO Board Slots", printed page 98: "Have the PCI module installed in XIO slot 2". Both real listings below put the board at `io2` and the PROM names its Bridge widget 12. That the guide's "PCI module" is this carrier is inferred, as in the row above; the QEMU model fits the carrier at `io2` on this basis. |
| The PROM types the board as `0x26` through the `030-1062-` prefix | established | [the Crosstown page](../crosstown-ktown/README.md#prom-classification-of-the-origin-200-crosstown-board); the IP27 `pciiox_init` routine registers the same prefix ([the Bridge page](../bridge/README.md)) |
| Part `030-1062-002` is the board named `PCI-XIO` on the `hinv -mv` board line | established | IRIXnet post 32252 (an Onyx2 on IRIX 6.5.30, PROM 6.156), quoted under What real captures show. That it is the Origin 2000 PCI cardcage (`PCI_XIO`) is inferred from the third-party part list alone. The community PCA table transcribes it (see [the Crosstown page](../crosstown-ktown/README.md#prom-classification-of-the-origin-200-crosstown-board)). The import source calls this "SGI's part-number table", but no SGI primary part list was held here. |
| SGI's driver guide calls the Origin 2000 board at `io2/pci_xio` the "PCI shoebox" | established | SGI 007-0911-180, *IRIX Device Driver Programmer's Guide*, printed page 83, Example 4-1: the comment reads "Path assumes O2000/Onyx2 PCI shoebox installed in first CPU module" above `/hw/module/1/slot/io2/pci_xio/pci/2/base/0`. Re-read: the comment matches, but the example's own text puts the device in PCI slot 1 of an Origin200, so it is a programming example with a path in it, not a statement about this board's hardware. The IRIX source row below is the firmer basis. |
| The `030-1062-` part prefix is the Origin 2000 PCI shoebox | established | the public IRIX 6.5.7 source: the board-part-number table labels the `030-1062-` prefix "O2K PCI Shoebox", a kernel board-type comment calls that board type "PCI shoe box", and the kernel's own PCI-board driver registers its callback for exactly this prefix. The source's board-type name is an internal one and is not repeated here. The PROM's `pciiox` routine ([Bring-up and identity](#bring-up-and-identity)) is the shipped-binary side. |
| That the owner's guide "PCI carrier assembly" is this shoebox | inferred | the guide uses its own name and gives no part; it describes no other PCI option for the module, and part `030-1062-002` is the board at `io2` on a real machine. |
| The IP27 kernel's board list names PCI shoebox for `IP27_BRD_PCI1` and PCI shoehorn for `IP27_BRD_PCI3` | established | OpenBSD `sys/arch/sgi/include/mnode.h` comments. The shoehorn is a separate product; see [the interconnect naming page](../../references/interconnect-naming.md) for the names. |
| A card read at PCI device 2 behind the carrier is addressable | inferred | the same Example 4-1 reads one card's configuration space at `pci/2`. It is a programming example, not a capture, so it shows only that device 2 is reachable. |

## The QEMU model

QEMU builds the carrier as `sgi-pci-carrier` (module layer `pci-carrier.yaml` on `sgi-origami`; manual page `docs/system/mips/sgi/hardware/pci-expansion.rst`, anchor `sgi-pci-expansion-carrier`). It puts one Bridge behind the XIO slot and leaves the three slots empty; the user fits cards with `-device`. Devices 0 to 2 are a choice, not evidence: the model refuses a card at device 3 and up. It reports the part, revision `C` and name `PCI-XIO` from the real listings below and reports Bridge revision 3 in the widget identification register while its Bridge model implements the revision D behaviour set, the only one it has. That is the model's simplification, not a claim about the board: the held sources give only what software does differently below revision 4 ([the Bridge family page](../bridge/family.md)). The manual page rates the shoebox name for this board *inferred*; the IRIX source row above would let it say *established* for the part prefix.

## Not the Octane PCI module

The Octane module and this carrier share a shape (three slots, one Bridge) and not an attachment.

| Property | Grade | Evidence |
|---|---|---|
| Part `030-0952-005` is the Octane PCI card cage, named `XTALKPCI`, on Crossbow port 13 | established, per [the Octane page's identity table](../octane-pci-module/README.md#identity-and-revisions) (37 of 40 public `hinv -mv` barcodes); port 13 from the same captures (`/hw/node/xtalk/13`) | The Octane page owns this row. The shoebox page does not re-read those listings. |
| The two assemblies carry different hinv names | established | `XTALKPCI` for the Octane module ([the Octane page](../octane-pci-module/README.md#identity-and-revisions)), `PCI_XIO` for the Origin 2000 carrier ([What real captures show](#what-real-captures-show)). |
| Components transfer between machines, topology does not | project rule, not a hardware fact | the project's component rule, stated in the import source's terminology. Nothing here transfers the carrier's Bridge revision or device wiring to the Octane module. |

## What real captures show

All rows are **established** on the machines captured; a generalisation to other carriers is inferred.

| Surface | What it prints | Source |
|---|---|---|
| IRIX `hinv -mv` | `Location: /hw/module/1/slot/io2/pci_xio`, then `PCI-XIO Board: barcode EMR505 part 030-1062-002 rev C` | IRIXnet forum post 32252 (an Onyx2 on IRIX 6.5.30, PROM 6.156) |
| IRIX `hinv` | `Origin PCI XIO board, module 1 slot 2: Revision 3`; each card as `PCI Adapter ID (vendor V, device D) PCI slot N` | the same post |
| PROM `hinv -v` | `PCI_XIO IO Board, Module 1, Slot io2`, then `ASIC BRIDGE Rev 3, (widget 12)`, then one `adapter ID (Vendor V Device D class C subclass S)` line per populated device, here `(pci id 0)` for a Broadcom part and `(pci id 1)` for an Emulex part; no line for an empty position | Nekonomicon thread 16727716 |

The two listings are from different machines (the IRIXnet Onyx2, and the Nekonomicon Origin, which has MSCSI at `io7`). Both carriers sit at `io2` and print `Revision 3`. Only the Nekonomicon listing also has the PROM line, `ASIC BRIDGE Rev 3` at widget 12 (the widget number follows from the XIO slot, not from the carrier). In that listing the IRIX board-line number equals the PROM's Bridge revision for all three board types ([MSCSI page](../mscsi/README.md#bridge-revision-on-the-board)), so the IRIXnet carrier's Bridge revision 3 is inferred from its board line. Only the Nekonomicon PROM listing ties cards to a carrier: Broadcom at PCI id 0 and Emulex at id 1. The IRIX `hinv` listings print every board header first and the adapter lines after them, so an adapter cannot be tied to a board from those lines alone. Part `030-1062-002` revision C is from the IRIXnet listing only; the Nekonomicon listing prints no part for the carrier. A third card position is not shown by either capture. Whether every carrier reports Bridge revision 3 is unknown; more captures would settle it.

## Bring-up and identity

- The IP27 PROM types the board through the part-number prefix `030-1062-`: `pciiox_init` registers the callback `pciiox_vmc` for it, and the callback stores whole words
  `0x00999888` and `0x888` at Bridge widget offsets `+644` and `+652` (inferred to be read-response-buffer settings, the same words as the BaseIO callback writes). **Established**, read from the 6.5.30
  IP27 `pciiox.o`; what the hardware does with the words is not shown. The routine is on [the Bridge page](../bridge/README.md#routines-in-the-ip27-io6o-pciioxo-and-xbridgeo-builds).
- Slot number: the board's slot name (`io2`) and the Bridge's widget number (12) come from where the carrier is plugged in; the Bridge answers at its widget like any XIO widget
  ([the Bridge page](../bridge/README.md#what-identifies-the-chip-and-what-irix-does-with-the-answer)).
- Identity record: the carrier's name, part and revision are inferred to sit on the Bridge's one-wire part, whose record fields are in [the one-wire record section](../bridge/routing-and-diagnostics.md#one-wire-nic-register-fields-commands-and-record-contents). That the carrier's record holds `030-1062-002` rev C is inferred, as [the Octane module page](../octane-pci-module/README.md#identity-and-revisions) also infers for its module: the captures print the name and part, and no dump of the carrier's record is held.
- Interrupts: IRIX's Bridge interrupt-bit routine maps pin A or C of device N to Bridge input N and pin B or D to input `N ^ 4`, **established** ([Octane PCI module page](../octane-pci-module/README.md#interrupt-wiring)
  records the same routine). The shoebox's callback sets no interrupt-bit hint, so this default routine applies to it (**established** from the IRIX source, below). The carrier's own traces are not held, so the wiring is **inferred**; a card that uses INTB (an add-in IOC3's SuperIO) is where a wrong rule would show.
- Bridge driver hints: the shoebox callback sets exactly one hint, "fix the read response buffers", so the Bridge driver leaves the callback's buffer split alone. It sets no dual-slot, sub-device, interrupt-bit or hands-off hint
  (the BaseIO, multi-port Ethernet and VME board callbacks do set some of those). No other IRIX 6.5.7 source routine registers a hint for the `030-1062-` part. **Established** from the public IRIX 6.5.7 source; the 6.5.30 `pciiox.o` stores above are the shipped-binary side.

## Not yet settled

- **Device-number wiring.** Which Bridge configuration device each carrier slot uses is not in any held source.
  The three-slot device 0 to 2 layout is a model choice, so it is not a hardware fact here. What would settle it: a
  configuration read or `hinv -v` capture from a real carrier that names the device of each slot.
- **Slot map from a fully populated carrier.** Both listings are in the project Library and were re-read. The one that ties cards to the
  carrier shows two cards. A PROM `hinv -v` from a carrier with all three slots filled, with each card's `pci id`, would settle the slot map.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | Not applicable: the carrier has no register of its own; its Bridge's map is [the Bridge register page](../bridge/registers.md). Its identity record is in [Bring-up and identity](#bring-up-and-identity) |
| reset values | Unknown: the carrier's Bridge reset state is the Bridge's, but a carrier-specific value after the PROM callback is not captured; would be settled by a PROM capture of the carrier's Bridge before the callback runs, plus the [Bridge reset expectations](../bridge/README.md#reset-expectations) |
| bring-up sequence | [Bring-up and identity](#bring-up-and-identity) |
| interrupts | [Bring-up and identity](#bring-up-and-identity) (pin rule) and [Not yet settled](#not-yet-settled) (wiring) |
| DMA and descriptor formats | Cards DMA through the Bridge and the carrier adds no descriptor of its own: [the Bridge DMA translation section](../bridge/README.md#how-irix-6523-picks-a-dma-translation) |
| byte order | The Bridge's swap rules apply unchanged: [the Bridge byte-order page](../bridge/byte-order.md) |
| error behaviour | The PROM's `hinv -v` lists no adapter for an empty device position ([What real captures show](#what-real-captures-show)); the Bridge's PCI bus time-out and abort bits are in [the Bridge register inventory](../bridge/README.md#bridge-block-offsets-0x80-to-0x298) |
| timing and ordering | Unknown: no carrier-specific timing is documented beyond the PROM's read-response-buffer words; would be settled by a Bridge widget-offset 644 and 652 read-back on a real carrier |
| revision differences | [What real captures show](#what-real-captures-show) (part `030-1062-002` rev C, Bridge rev 3). Unknown: revisions of other carriers; would be settled by an IRIX `hinv -mv` capture from each carrier |
| software expectations | [Bring-up and identity](#bring-up-and-identity) and [Composition and identity](#composition-and-identity) |
| pixel formats and arithmetic | Not applicable: a passive PCI carrier has no pixel data |
| algorithms | Not applicable: a passive PCI carrier computes nothing |
| errata and driver workarounds | The Bridge driver's only hint for the part is the fixed read response buffers ([Bring-up and identity](#bring-up-and-identity)). Unknown: whether the part has errata; the owner's guide (007-3456-003) has no errata or known-problem list and no other source is held; would be settled by a service bulletin for the part |
| board wiring | Unknown: which Bridge device and interrupt pin each carrier slot uses (the QEMU model's devices 0 to 2 are a choice, [The QEMU model](#the-qemu-model)); would be settled by a `hinv -v` capture from a real carrier naming each slot's device, plus a trace or an INTB interrupt read. The PCI id positions seen are in [What real captures show](#what-real-captures-show); see [Not yet settled](#not-yet-settled) |

Checklist: complete

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 5 gaps fixed, 4 hardware-only, 6 model approximations listed below.

- Slot devices: the model puts the three slots at PCI devices 0 to 2 and refuses device 3 and up; the page calls each slot's device unknown.
- Bridge revision: the model fixes revision 3 on every carrier; the page calls whether every carrier is revision 3 unknown.
- Bridge behaviour: the model runs the revision D behaviour set under the revision 3 identity; the held sources give only what software does differently below revision 4 ([Bridge family page](../bridge/family.md)).
- Identity: the model gives every carrier part `030-1062-002` rev C, name PCI-XIO; the page infers that these are this carrier's values from one real `hinv -mv` listing.
- Barcode: the model makes a synthetic barcode from the serial; the page holds one real barcode and no rule for others.
- Interrupts: the model connects an add-in IOC3's SuperIO output to Bridge pin device XOR 4; the page calls the carrier's interrupt wiring inferred and unsettled.
