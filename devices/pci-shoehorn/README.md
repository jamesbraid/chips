# PCI shoehorn (the single-slot XIO-to-PCI adapter, 030-1275)

The PCI shoehorn is an SGI XIO option board with one Bridge and one PCI slot. Names askers use: PCI shoehorn, PCI-XTALK
adapter (the silkscreen), `XTALK_PCI` (the `hinv` and PROM board name, with an underscore, unlike the Octane module's `XTALKPCI`),
`xtalk_pci` (the IRIX hardware-graph node), XIO PCI adapter, one-slot PCI card carrier, part `030-1275`. It is a separate product from the
three-slot PCI shoebox ([pci-shoebox.md](../pci-shoebox/README.md)) and from the Octane PCI module
([octane-pci-module.md](../octane-pci-module/README.md)). The Bridge's register contract is in
[bridge-family.md](../bridge/family.md) and on [the Bridge page](../bridge/README.md). This page covers the
board: its identity, where it fits, its slot, its interrupt wiring as software expects it, what the PROM and IRIX
print for it, and what is unknown.

Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown. The captures are public forum and Usenet transcripts. They are counted here, not quoted.

Status: draft, not independently reviewed.

## Identity

| Fact | Value | Grade |
|---|---|---|
| Board name | `XTALK_PCI`, in the board record and in IRIX's hinv | established |
| Part and revision | `030-1275-002` rev B, `030-1275-003` rev A, `030-1275-004` rev A, `030-1275-005` rev A. The `-002` rev B is on a label photograph and in one Origin 2000 capture. `-003` rev A is in an Origin 2000 capture. `-004` rev A is in an Origin 2000 capture and an Octane capture, and in the Origin 200 GIGAchannel capture (two boards); the same capture's `-004` rev B is the only listing of that revision, quoted from its transcript and not re-read here. `-005` rev A is in two Octane captures | established per specimen; other revisions unknown |
| Silkscreen | "PCI-XTALK ADAPTER", assembly marking `030-1275-002 REV B`, 1997 copyright line | established (label photograph) |
| Bridge ASIC | One Bridge, an LSI L2A0710 part marked `Bridge Rev D` (SGI part 099-0125-007) on the photographed board | established: the ASIC marking, from the photograph; that the board reports a Bridge at its widget is inferred from the marking |
| Flash ROM | None identified. No source names a flash part or chip select on this board, and no shipped software on any listed platform is known to use one on it. The Bridge's flash window (`0xc00000`) exists in the widget either way; what a read of it returns with nothing fitted is not stated by the Bridge specification either ([Bridge page](../bridge/README.md)). Inferred: on an Octane, probing the window raises no bus error. IRIX 6.5.7 source shows its flash driver storing an identify command to, and reading, offset `0xc00000` (and, on no match, `0xe00000`) of every Bridge in PCI mode with no fault handling, and Octanes carrying this adapter run IRIX | unknown: the fitted part, and so is the value an empty window reads; a photograph of the board's chips, or a read of the window on a real adapter, would settle them |

## Bridge revision

| Platform | Revision | Grade |
|---|---|---|
| Origin 2000 | 4. The PROM prints `ASIC BRIDGE Rev 4` for every `XTALK_PCI` board in four captures (six listings). Revision 4 is the photographed "Rev D" ASIC, in the naming of [bridge-family.md](../bridge/family.md) | established |
| Octane | unknown. Octane `hinv -mv` prints no ASIC line, and no Octane PROM capture of this board is held. See the [open questions index](../../questions/README.md). A model that needs a number can use 4, the only value held for this part; that is inferred, not evidence. Shipped IRIX refuses to map a PCI I/O window on a Bridge below revision 4 ([driver windows](../../software/kernel/bridge-pci-driver-windows.md#the-revision-word-and-what-each-threshold-changes)), which says what software needs, not what the board carries | unknown; a read of the adapter's widget identification register on an Octane would settle it |

## Where it fits

| Platform | Placement | Grade |
|---|---|---|
| Octane and Octane2 | XIO option ports 9 to 12. Observed at widget 10 in three captures, all dual-R14000 Octane2 systems with a V12 graphics board at widget 11. Ports 9, 11 and 12 are not seen in any capture, but the four option ports are interchangeable as far as any source shows: third-party pages say the adapter fits any of them, the stock diagnostic probes 9 to 12 as XIO slots and Linux accepts a Bridge at any of them ([IP30 XIO slots](../../platforms/ip30/xio-slots.md)) | established at widget 10; inferred for 9, 11 and 12 |
| Origin 2000 and Onyx2 | Established at widgets 13, 14 and 15. In two captures XIO slot io5 is widget 13, and in a third it is widget 14, so the slot-to-widget map differs between captures and one capture's map does not carry over to another | established (captures) |
| Origin 200 (GIGAchannel) | The adapter fits the XIO slots of the GIGAchannel (XBOX) cabinet: a public forum inventory titled as an Origin 200 cluster with two GIGAchannel cabinets lists three boards, `030-1275-004` rev A, rev B and rev A, at slots io2, io3 and io4 of module 2, beside an `XBOX_DUALXTOWN` board (part `030-1252-001`) at io7. The Origin 200 base unit has no XIO slot of its own | established for those three slots (one capture); the other two slots unknown |
| Origin 3000 and later | unknown. No source addresses an XIO slot there. The PCI carriers on those machines are XBridge-based and separate ([origin300-pci-expansion-module.md](../../platforms/bricks/origin300-pci-expansion-module.md)) | unknown |


Platform attribution (three sources, reconciled). The 030-1275 board is a cross-platform XIO-to-PCI adapter, used on both Octane and Origin 2000; the reseller's "Origin 200" attribution is the weakest source.

1. Octane: a web parts catalogue lists `030-1275-003`, `-004` and `-005` as "Octane 1 Slot PCI Shoehorn" (type "IP30 Option Board"; a catalogue record, not a capture). A real Octane2 inventory then shows `XTALK_PCI Board: part 030-1275-005 rev A` at `/hw/node/xtalk/10` beside an Octane PCI module at `xtalk/13`, so the Octane fitment is observed.
2. Origin 2000, the strongest evidence: a real PROM 6.156 transcript prints "Found an io Board with nic 030-1275-002" and "...-004"; its PROM `hinv` shows `XTALK_PCI IO Board` at io5 and io6, each on a Bridge Rev 4, and a separate `PCI_XIO IO Board` at io2 on a Bridge Rev 3. The "Origin PCI XIO board, module 1 slot 2: Revision 3" line therefore belongs to the PCI_XIO cardcage (part `030-1062-002`, see [the shoebox page](../pci-shoebox/README.md)), not to a shoehorn. An owner's Origin 2000 `hinv -mv` lists two shoehorns as `XTALK_PCI Board: part 030-1275-004 rev A` at `/hw/module/1/slot/io9/xtalk_pci` and `part 030-1275-003 rev A` at `.../io3/xtalk_pci`.
3. Origin 200: a reseller listing of a `030-1275-002` rev B board labelled Origin 200 by the seller is weak on its own, but the capture in "Where it fits" shows three `030-1275-004` boards in a GIGAchannel cabinet on an Origin 200, so the fitment is observed. A real Origin 200's own Bridge board reports `030-1244-001` or `030-1389-001`, not 030-1275.

`030-1275-004` appears on both an Octane and an Origin 2000, the same revision on both platforms. Which platform a given physical unit came from, and the exact nic-to-board mapping in the Origin 2000 transcript, are unknown (a fuller capture would settle them). On Origin 2000 the reserved PCI-expansion XIO slot is io2, XIO widget 12 (physical port 4) per the Origin/Onyx2 Hardware Quick Reference Booklet and SGI 108-0175-001; a real shoehorn was seen at io5 and, per one listing, io3, so the board fits any empty XIO slot.

The IP27 PROM's board part-prefix table (`ip27prom.img`, version 6.156, list at file offset `0x72008`; the classifier and its types are in [the Crosstown page](../crosstown-ktown/README.md#prom-classification-of-the-origin-200-crosstown-board)) has no `030-1275-` entry, so the classifier returns no type for this board (established, string table read in full). The PROM still prints the board as `XTALK_PCI IO Board`, so that name comes from the board record's own name text, not from the classifier (inferred). IRIX's plain `hinv` lists the board only through its PCI functions, and no "PCI XIO board" line is printed for it. The IP35 PROM (`ip35prom.img`, version 6.210, Origin 300, Fuel and Tezro; string at file offset `0x87290`, image address `0x1fc86290`) does have it: its classifier (`0x1fc494a0`) returns board type `0x85` for the prefix (compare and assignment at `0x1fc49910` to `0x1fc49928`; established). The public Linux SN headers give no name for that type. In the real Origin 2000 hardware graphs a Cad Duo's `pckb` and `pcms` sit at `/hw/module/1/slot/io5/xtalk_pci/pci/1/` and a SCSI card at `.../io5/xtalk_pci/pci/1/scsi_ctlr/0`; IRIX names the board component `xtalk_pci` (established, captures).


## Slot and card

- **One PCI slot, software slot 1.** On Origin 2000, the card behind the board appears in hardware graph paths
  of the form `.../slot/ioN/xtalk_pci/pci/1/`, in more than one capture, including a Cad Duo
  ([cad-duo-pci-card.md](../cad-duo-pci-card/README.md)). Established.
- **Octane.** A card behind the board is listed as `PCI slot 1` in hinv. One Octane capture shows it directly.
  Established for that capture.
- **Configuration device 1 is the software slot.** Inferred from the graph naming, the same step the
  [Octane PCI module](../octane-pci-module/README.md#slots) leaves open. Whether slot N is wired to
  configuration device N is unknown for the module and is not settled here for this board.

## Interrupts

- **Established for the rule; unknown for this board's wiring.** A card at device 1 reaches Bridge input 1 on
  INTA and INTC, and Bridge input 5 on INTB and INTD, if the board follows the rule software assumes. IRIX 6.5.30's `pcibr_intr_bits` (`pcibr.o` 0x7534, read in full) maps INTA and INTC to the slot's input and
  INTB and INTD to `slot ^ 4`, and the OpenBSD `xbridge.c` interrupt comment states the same rule, as [the IP35 IO9 note](../../questions/ip35-io9-pci-wiring.md) records. What this board
  wires to what has not been traced or captured; an interrupt-enable read under IRIX with a card that uses INTB, or a board trace, would settle it. The [Cad Duo page](../cad-duo-pci-card/README.md#interrupts) rates the same
  wiring question unknown. That grade stands there until a trace or capture settles it.
- **No IRIX hint overrides the pin rule for this board (established, IRIX 6.5.7 source and the shipped IP30 kernel).** The kernel's per-part board callbacks (the NIC-string matches) register hints for the BaseIO, MENET, MIO, Origin 200 base board, PCI shoebox, Fibre Channel and VME XIO boards, and the one hint that replaces the interrupt-pin rule is registered only by the VME XIO board; there is no callback for `030-1275-`, which only gets a read-response buffer allocation special case in the Bridge attach. In the IP30 kernel the function that sets that hint (`pcibr_hints_intr_bits`, `0xa8000000200499c8`) has no call site, and the kernel's strings hold `030-1275-` and `030-1062-` but not `030-0952-`. So on IRIX the default rule applies: a card's INTA and INTC reach the input equal to its device number, INTB and INTD reach that number XOR 4.

## Board record, PROM and IRIX output

- **Established, Origin 2000 PROM hinv.** `XTALK_PCI IO Board, Module M, Slot ioN`, then `ASIC BRIDGE Rev 4,
  (widget W)`, then the card as an adapter line with `(pci id 1)` where the PROM prints it.
- **Established, Origin 2000 PROM discovery.** `Found an io Board with nic 030-1275-00x` during local IO discovery.
- **Established, IRIX `hinv -mv`.** `XTALK_PCI Board: barcode ... part 030-1275-00x rev X`, located at
  `/hw/module/M/slot/ioN/xtalk_pci` on Origin 2000 and at `/hw/node/xtalk/10` on Octane.
- **Established, captures.** Plain `hinv` prints no board line for this board. Its card's functions still appear.
- **Established.** The IP27 and IP30 kernels test the board's NIC string for the `030-1275-` prefix and
  then call `pcibr_rrb_alloc_init` ([IP27 routines](../../software/kernel/ip27/bridge-routines.md),
  [IP30 routines](../../software/kernel/ip30/bridge-routines.md)).
- **Board record.** The Bridge's one-wire part carries the board name, part number and revision. The name and part
  are established from hinv. The revision letter is inferred from the label. That the record uses the fixed layout
  described on [the BaseIO page](../baseio/README.md#board-identity-on-the-bridge-one-wire-bus) is inferred.

## Unknown

- The Bridge revision on Octane (see the table above), and whether any flash is fitted (see Identity).
- Revisions of `030-1275` other than those listed.
- Octane ports 9, 11 and 12: inferred to work; only widget 10 is captured.
- The board's own wiring of its slot's interrupt inputs, including whether a card's INTB reaches Bridge input 5
  here.
- Whether the board fits Origin 3000 or later machines (see [Where it fits](#where-it-fits): the IP35 PROM lists the part prefix, but no capture or manual places the board in an Origin 3000 XIO slot; the IP35 classifier's type `0x85` for it does not show a placement; an Origin 3000 capture with the board would settle it).
- The value an empty flash window reads (see [Identity](#identity); a probe on an Octane is inferred not to fault); a read on a real adapter with no flash would settle it.

## Related products

- [pci-shoebox.md](../pci-shoebox/README.md): the three-slot Origin 2000 PCI carrier, a different board with a different part.
- [octane-pci-module.md](../octane-pci-module/README.md): the three-slot Octane PCI card cage.
- [interconnect-naming.md](../../references/interconnect-naming.md): the names the IP27 board list gives the PCI boards.

- XBOX / GIGAchannel: the Origin 200 external XIO expansion enclosure, an external Crossbow reached over Crosstown cables (SGI 007-3708-002). The photographed cabinet's preprinted model number reads CMN A019, it has five XIO slots silkscreened 15 to 11, a Crosstown panel labelled XIO A and XIO B, four PCI openings labelled 0 to 3, a 100 to 240 V, 6 to 3 A, 720 W rating and backplane `030-1250-00x` (last digit illegible); "CRAYLINK" on it is a paper site label, not a port. It is not a shoebox and not a shoehorn.
- The Origin 2000/Onyx2 three-slot carrier is the "PCI Carrier Assembly" (SGI 007-3456-003 printed pages 34 and 98: two full and one half PCI slot in XIO slot 2, 75 W). The word "shoebox" never appears in that manual; a different manual (007-0911-180 printed page 83) ties it to the `io2/pci_xio` board. A preterhuman wiki and an interior photograph show a three-slot XIO PCI card cage that registers in `hinv` as "XIO PCI adapter", in two physically distinct variants (the Octane module and an Origin 2000 variant whose own assembly part number is not established; the one part number in the sources, 040-1358-001, is a bottom-lid bracket).


## Behaviour checklist

| Section | Answer |
|---|---|
| register map | Not applicable: the board has no register of its own; its Bridge's map is [the Bridge register page](../bridge/registers.md) and the one-wire record is under [Board record, PROM and IRIX output](#board-record-prom-and-irix-output) |
| reset values | Unknown: the Octane Bridge revision is unknown ([Bridge revision](#bridge-revision)), so its reset state is not fixed; would be settled by an Octane PROM capture of the adapter's widget, plus the [Bridge reset expectations](../bridge/README.md#reset-expectations) |
| bring-up sequence | [Board record, PROM and IRIX output](#board-record-prom-and-irix-output): the PROM's `Found an io Board with nic` line and its `XTALK_PCI IO Board` hinv line, then the IP27 and IP30 kernels' `030-1275-` prefix test and `pcibr_rrb_alloc_init`. IRIX's `hinv -mv` record lists the board once the system is up |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | Cards DMA through the Bridge and the adapter adds no descriptor: [the Bridge DMA translation section](../bridge/README.md#how-irix-6523-picks-a-dma-translation) |
| byte order | The Bridge's swap rules apply unchanged: [the Bridge byte-order page](../bridge/byte-order.md) |
| error behaviour | Unknown: no capture shows a failed configuration read or a dead link behind the adapter; would be settled by a configuration read at an empty device behind a real adapter, which needs the repository owner's approval |
| timing and ordering | Unknown: no adapter-specific timing is documented; would be settled by a Bridge bus-timeout register read (see [the Bridge register inventory](../bridge/README.md#bridge-block-offsets-0x80-to-0x298)) on a real adapter |
| revision differences | [Identity](#identity) (parts `-002` to `-005`) and [Bridge revision](#bridge-revision) |
| software expectations | [Board record, PROM and IRIX output](#board-record-prom-and-irix-output) |
| pixel formats and arithmetic | Not applicable: a passive PCI adapter has no pixel data |
| algorithms | Not applicable: a passive PCI adapter computes nothing |
| errata and driver workarounds | Unknown: whether any chip erratum applies to the adapter; would be settled by an erratum sheet or owner's guide for the adapter (none held). IRIX registers no Bridge interrupt hint for the part ([Interrupts](#interrupts)) |
| board wiring | Unknown: whether a card's INTB reaches Bridge input 5 on this board (the pin rule is inferred from the drivers); would be settled by a board trace or an interrupt-enable read under IRIX with a card that uses INTB. See [Slot and card](#slot-and-card), [Interrupts](#interrupts) and [Unknown](#unknown) |

Checklist: complete

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 3 gaps fixed, 7 hardware-only, 7 model approximations listed below. Partial: the Octane adapter's Bridge revision; the value an empty flash window reads on the adapter.

- Octane Bridge revision is 4, borrowed from the Origin 2000 adapter; the page calls it unknown.
- Octane board part is `030-1275-004` rev A; two of the three Octane listings show `-005` rev A.
- Origin 2000 board record uses the photographed `030-1275-002` rev B; one capture prints `-002` without a revision letter, and others show `-003` and `-004` rev A.
- Octane empty flash selects read all ones; the page leaves the value unknown.
- Origin 2000 empty flash select fails on read; the page leaves that unknown (its no-bus-error inference covers an Octane only).
- Any card's INTA reaches pin `slot` and INTB reaches pin `slot ^ 4` on this board; the page leaves the board's wiring unknown.
- Octane accepts only PCI device 1; the page leaves the slot-to-device step inferred.
