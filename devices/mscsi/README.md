# MSCSI: the four-channel SCSI XIO board

The MSCSI is an XIO board for the Origin 2000 and Onyx2, and for the GIGAchannel of the Origin 200. It carries one
Bridge and four QLogic ISP1040 SCSI controllers on the Bridge's PCI bus. The PROM types it as board type `0x22`, the
SCSI type, which the [Crosstown page](../crosstown-ktown/README.md#prom-classification-of-the-origin-200-crosstown-board) lists
with the other classifier prefixes. The controller contract is on [the ISP1040 page](../isp1040/README.md) and the Bridge
contract is on [the Bridge page](../bridge/README.md). This page holds the board's composition, its listed
revisions and placements, what IRIX prints for it and what is unknown.

Also searched as: MSCSI, MSCSI B, 030-0872, 030-1243, 030-1281, "four-channel SCSI XIO board", GIGAchannel SCSI,
KLTYPE_MSCSI, QL1040B board.

Status: draft, imported from published sources. The routine behind the `Probing MSCSI` messages was read in the public
IRIX 6.5.7 source (see Bus type per channel); the shipped 6.5.30 kernel's copy of it was read as strings only.

Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown.

## Composition and part numbers

| Property | Grade | Evidence |
|---|---|---|
| One XIO board: a Bridge and four ISP1040 SCSI controllers on the Bridge's PCI bus | established | real `hinv` listings: an Origin 2000 PROM `hinv -v` shows an `ASIC BRIDGE` and `adapter PCI-SCSI` at `pci id` 0 to 3 under one `MSCSI IO Board` |
| Part `030-0872-004` is the PCA MSCSI, and part `030-1243-001` is the PCA MSCSI B | established | SGI HMM-408-B, *Origin2000/Onyx2 Illustrated Parts Catalog*, printed and PDF page 33, "XIO Options" |
| Part `030-0872-002` is the board of the Ultra SCSI XIO option (marketing code XT-SCSI-4P) | established | SGI 108-0157-001, *Ultra SCSI XIO Board Installation Instructions*, "About This Guide" (printed page xi) and "Option Components" (printed page 1-1); its "Testing the New Installation" example names the board `mscsi` in the hardware graph (printed page 2-15) |
| Part `030-1281-001` is also an MSCSI board part, and it is the part the Octane's MSCSI carries | established | Origin 200 GIGAchannel `hinv -vm` on the Higher Intellect wiki's Origin 200 page, board at `io2`; two Octane `hinv -mv` listings print `MSCSI Board` with this part at `/hw/node/xtalk/10`, rev D and rev G. That the IRIX driver treats this prefix as the Octane board is under Bus type per channel. Part `030-1243-002` rev A also prints as MSCSI, in one Origin 2000 listing |
| The PROM types all three part prefixes `0x22` (`KLTYPE_MSCSI`) | established | [the Crosstown page](../crosstown-ktown/README.md#prom-classification-of-the-origin-200-crosstown-board), prefixes `030-0872-`, `030-1243-` and `030-1281-` |
| Revisions seen: `030-1243-001` revs A, C, F, G, H, J, L and M; `030-1243-002` rev A; `030-1281-001` revs D and G | established, as a set of specimens; other revisions (for example K) unknown | the project's archive of public `hinv` listings (state of 2026-12-17), including the wiki's Origin 200 `hinv -vm` (rev F at `io4`, rev D at `io2`), the Origin 2000 owner's `hinv -vm` (rev M at `io4` and `io6`), the 2016 two-module Origin 200 `hinv -vm` (Nekochan thread 16731033, rev M) and the December 2001 comp.sys.sgi.hardware owner's inventory (rev G). The first two are retained and re-read in the Library; the others were read in the archive |
| Four SCSI controllers at PCI devices 0, 1, 2 and 3 | established | the Origin 2000 PROM `hinv -v` above, and the wiki's Origin 200 listing |

## Placement and printed names

| Property | Grade | Evidence |
|---|---|---|
| `hinv` prints `Origin MSCSI board, module N slot M: Revision R` | established | the wiki's Origin 200 listing (slots 2 and 4, revision 3, parts rev D and rev F); the Origin 2000 owner's listing (slots 4 and 6, revision 4, both parts rev M). The 2016 two-module Origin 200 listing prints `Revision 4` for rev M boards at `module 2 slot 5` and `slot 6`. Across the archive, the 20 distinct barcodes whose listing prints both the part line and this line show `Revision 3` for revs A, C, F, G, H and J of `030-1243-001`, rev A of `-002` and rev D of `030-1281-001` (10 barcodes), and `Revision 4` for rev L (1) and rev M (9) of `030-1243-001`; the 2016 listing's two redacted-barcode rev M boards also print 4 |
| Origin 200 GIGAchannel placements: `io2` and `io4` in one module | established | the wiki listing. The `io5` and `io6` placements in a two-module system are from the 2016 thread |
| Origin 2000 placement: `MSCSI IO Board, Module 1, Slot io7` | established | the Origin 2000 PROM `hinv -v` in the Nekochan thread "Origin is sick", thread 16727716. Other archived Origin 2000 listings place it at `io3` to `io8` and `io12`; no Origin 2000 listing puts it at `io2` |
| An Origin 2000 never takes a SCSI board in XIO slot 2, which is the PCI module's slot | established for the rule; observed for the placements | SGI 007-3456-003 printed page 98: "Never have a SCSI board installed in XIO slot 2". The Origin 200 GIGAchannel is a different cabinet and takes the MSCSI at `io2` to `io6` (listings above) |
| The Octane's MSCSI sits at Crossbow port 10 | established | the two Octane listings above print `/hw/node/xtalk/10` |

## Bridge revision on the board

| Fact | Value | Grade and evidence |
|---|---|---|
| Bridge revision on the Origin 2000 board | Revision 3 | established: the same listing prints `ASIC BRIDGE Rev 3, (widget 14)`. That thread's IRIX `hinv` prints `Origin MSCSI board, module 1 slot 7: Revision 3` for the same slot |
| Board line equals Bridge revision | the number after `Revision` on the board line equals the PROM's `ASIC BRIDGE Rev` for the same slot | established on the three board types in that thread's machine: MSCSI at `io7` (3 and 3), BASEIO at `io1` (4 and 4) and PCI XIO at `io2` (3 and 3); the PROM and IRIX listings are in one thread and name the same slots, but it is not stated that they are one boot |
| Bridge revision on the rev L and rev M boards | Revision 4 | inferred for the reading, observed for the number. The Origin 2000 owner's listing prints `Revision 4` on the board line of both rev M boards, as do the 2016 Origin 200 listing and one rev L board. IRIX 6.5.5 source (`xwidget_inventory_add`, called from the widget walk in `io_init_xswitch_widgets`) builds each I/O board's inventory entry with the revision field of the board's own widget identification word, which for an MSCSI is its Bridge, so the number is the Bridge revision. That `hinv` prints that field as "Revision" on the board line was not read in the source. The match in the row above is the check, on three other boards, and none of the rev L or rev M boards has a PROM Bridge line |
| The wiki's Origin 200 boards | Revision 3 on the board line | inferred to be the Bridge revision, on the same reading and the match above. No Bridge line for those boards is quoted |

## Controller labels

The Origin 2000 PROM listing prints each controller as `adapter PCI-SCSI Rev 5`. The PROM's I/O discovery records, for each
QLogic function it finds, the low byte of the configuration doubleword at offset 8 (the PCI revision ID) as the
component's revision, and the PROM `hinv` prints that byte in hex after `Rev` (established, public IRIX 6.5.7 source for the
IP27 PROM; the shipped 6.156 PROM was not compared). So each controller's PCI revision byte is 5. This is the PROM
line, not the OS `hinv` label `QL1040B (rev. 2)` that [the ISP1040 page](../isp1040/README.md#identity-and-revision) discusses, which names a
version. The two agree with that page's identification of PCI revision 5 as the 1040B version 2.

## Bus type per channel

| Fact | Value | Grade and evidence |
|---|---|---|
| IRIX's `Probing MSCSI/A` and `Probing MSCSI/B` messages name an internal single-ended bus on channel 0 and external buses that are single-ended or differential | established for the public IRIX 6.5.7 source; established for 6.5.30 (its strings match, the routine was not re-read) | The QLogic SCSI driver's attach path identifies an MSCSI from the board's NIC string prefix (`030-0872-` MSCSI A, `030-1243-` MSCSI B, `030-1281-` MSCSI B for Octane). Only controller 0, found by its PIO window (the window base's bits 23:20 equal 2), is probed twice, and only on a board in the first XIO slot (its GPIO3 sense clear): external bus first, then the internal single-ended bus when no disks answer. In other slots only controller 0 has its mode pins set before a single probe; controllers 1 to 3 are probed as they come |
| IRIX learns whether a controller's bus is differential from the chip itself, for every controller | established (public IRIX 6.5.7 source) | The inventory path records the sensed value for each controller, which `hinv` prints as `single ended` or `differential`; the probe path also uses it on MSCSI B and Octane-MSCSI boards. The sense pauses the ISP1040's RISC, switches the register bank with bit 3 of bus configuration 1, and reads bit `0x0200` of the register at `0xf6`: set means differential. On those boards the result selects the external-bus pin setting (differential: GPIO1 and GPIO0, single-ended: GPIO0). MSCSI A is never sensed in the probe and always gets GPIO1 and GPIO0 |
| On `030-0872-002`, SCSI channel 0 is differential or single-ended (autosensing) and channels 1, 2 and 3 are differential only; all four are Fast-20 | established | SGI 108-0157-001, "Option Components", printed page 1-1. It does not say which PCI device serves which channel |
| At least two of the MSCSI controllers are differential | inferred | The wiki's one-module Origin 200 listing prints nine of its fifteen QL1040B controllers as differential. At most seven of the fifteen sit off the MSCSI boards (two on the IP29, four in the cabinet's PCI openings, one PCI card on the IP29 Bridge). Nine differential less at most seven leaves at least two on the MSCSI boards. Both counts were re-read in the retained copy |
| The BaseIO's own two SCSI controllers are single-ended | established | [the BaseIO page](../baseio/README.md#pci-placement-on-a-baseio-g), from an owner's listing. This is a different board and is not evidence for the MSCSI |

## Where each behaviour lives

The board has no register set of its own: its programmable parts are the Bridge and the four ISP1040 controllers.

- **Register map, reset values, bring-up, DMA and byte order:** the controller's mailbox, reset and DMA contract is
  on [the ISP1040 page](../isp1040/README.md#bring-up-order-of-the-prom-driver) and its DMA and byte order on
  [DMA addresses and byte order](../isp1040/README.md#dma-addresses-and-byte-order). The Bridge's registers are on
  [the Bridge page](../bridge/README.md#register-inventory).
- **Interrupts:** each controller raises its PCI interrupt through the Bridge, described on
  [the ISP1040 interrupt section](../isp1040/README.md#interrupts). Each controller's INTA goes to the Bridge pin
  matching its device number, the Bridge's ordinary per-slot rule (inferred: the same rule as the BaseIO and IP29
  ISP1040s; no held source describes other wiring; the QEMU manual page `docs/system/mips/sgi/hardware/mscsi.rst` on the `sgi-origami` branch states the same rule for the model). The board routines program no per-slot enable words of their own (see Board wiring).
- **Error behaviour, errata, software expectations:** the controller's, in the same ISP1040 page.

## Revisions

The parts and revisions listed under Composition and part numbers (`030-0872-002`, `030-0872-004`, `030-1243-001`
revisions A, C, F, G, H, J, L and M, `030-1243-002` rev A, `030-1281-001` revisions D and G) are not compared by any
held source. What changed between them is unknown; it would be settled by
comparing the boards' one-wire records and photographs. The board-line number reads 3 for every board up to rev J and 4 for rev L and rev M (rev K not seen), so the Bridge revision, by the reading under Bridge revision on the board, changes between rev J and rev L; no PROM Bridge line for a rev L or rev M board is held. A PROM `hinv -v` of a rev M board would settle it.

## Board wiring

The four controllers sit at PCI devices 0 to 3 of the board's Bridge (established, listings above).

On the `030-0872-002` board (established, SGI 108-0157-001):

- Two keyed external connectors, the top one carrying channels 0 and 1 and the bottom one channels 2 and 3, with the
  hook actuator at the top (Table 1-1, printed page 1-2). Two Y cables split them into four buses (printed page 1-7),
  each ending in a 68-pin P connector whose differential pinout is Table A-1.
- Figure 1-2 (printed page 1-4) draws a mark `T` on each channel, switched on channel 0 (a terminator on the board,
  inferred: the figure has no legend), a 1 KB flash EPROM and the one-wire part on the Bridge, and 125 KB of SRAM beside
  each SCSI controller.

What the IRIX board code programs for an MSCSI (established, public IRIX 6.5.7 source; the 6.5.30 kernel was
not re-read for this):

- The PROM's board discovery only records a board of the four-channel SCSI type with its slot number. It writes no
  Bridge or controller register for the board.
- The only board-specific Bridge write comes from the QLogic driver's attach path. For every controller on an MSCSI A,
  MSCSI B or Octane MSCSI board it asks for high PCI priority, which sets the real-time bit (`0x200000`, bit 21) in that
  controller's Bridge Device(x) register. On a Bridge revision B the bit is left clear, and on an IP30 the GBR bit
  (`0x4000`) is set with it. Boards without the NIC prefix get no such write. Everything else per slot is the Bridge's
  generic device set-up, which [the Bridge page](../bridge/README.md#register-inventory) covers.
- The controllers' own pin settings (GPIO mode pins) are under Bus type per channel.

## Unknown

- Which PCI device serves which SCSI channel, and the channels' bus types on parts other than `030-0872-002` (see Bus type per channel). The board schematic, or an `hinv` that lists the four `Integral SCSI controller` lines of a single MSCSI, would settle it.
- Whether the number on the board line is the Bridge's revision on the rev L, rev M and wiki boards. It holds on the three board types of one Origin 2000 (Bridge revision on the board). A PROM `hinv -v` Bridge line from a rev M board would settle it.
- What the board's flash window and its second flash select answer. SGI 108-0157-001 draws a 1 KB flash EPROM on the Bridge of `030-0872-002` but gives neither its contents nor its address, and whether the later parts keep it is unknown. A configuration-space dump of the board's Bridge and a read of its widget offset `0xc00000` would settle it.
- A confirmation of the inferred per-slot interrupt wiring. No held source gives other wiring. A trace of the Bridge
  interrupt-enable register on a board with a controller raising an interrupt would settle it.
- Whether `030-0872-004`, `030-1243` and `030-1281` keep the connectors and on-board termination of `030-0872-002` (see
  Board wiring). Their install guides, board schematics or photographs would settle it.

## Sources

Verification note: the parts catalog page, the Origin 2000 listing in Nekochan thread 16727716, the Higher Intellect wiki page and the Origin 2000 owner's listing (mimgfx) were re-read in their retained copies and match the rows above. The wiki listing's fifteen controllers (nine differential) split as eight on its two MSCSI boards, four on a PCI XIO board and three on the base I/O, which supports the differential-count row. Thread 16731033, the 2001 Usenet inventory and the Octane listings were read in the project's hinv archive (2026-12-17), where the 2016 thread's barcodes are redacted to a placeholder.

- SGI HMM-408-B, *Origin2000/Onyx2 Illustrated Parts Catalog*, printed and PDF page 33, "XIO Options".
- SGI 108-0157-001, *Ultra SCSI XIO Board Installation Instructions*.
- Real listings, each a public `hinv` output:
  - the Higher Intellect wiki's Origin 200 page, a one-module GIGAchannel `hinv -vm`;
  - the Nekochan forum thread 16727716, "Origin is sick", an Origin 2000 PROM `hinv -v`;
  - the Nekochan forum thread 16731033, a two-module Origin 200 `hinv -vm`, posted 9 September 2016;
  - a December 2001 comp.sys.sgi.hardware owner inventory with an MSCSI `030-1243-001` rev G.
- The IRIX 6.5.30 IP27 kernel: the three part prefixes and the `Probing MSCSI/A` and `Probing MSCSI/B` messages, read as
  strings only.
- The PROM classifier table in [the Crosstown page](../crosstown-ktown/README.md), which is established from disassembly of the IP27 PROM 6.156.
- Existing reviewed contracts: [ISP1040](../isp1040/README.md), [Bridge](../bridge/README.md) and [BaseIO](../baseio/README.md).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Where each behaviour lives](#where-each-behaviour-lives) |
| reset values | [Where each behaviour lives](#where-each-behaviour-lives) |
| bring-up sequence | [Where each behaviour lives](#where-each-behaviour-lives) |
| interrupts | [Where each behaviour lives](#where-each-behaviour-lives), the interrupts bullet: INTA of each controller on the Bridge pin matching its device number, the Bridge's per-slot rule (inferred; no source describes other wiring). Delivery is on [the ISP1040 interrupt section](../isp1040/README.md#interrupts) |
| DMA and descriptor formats | [Where each behaviour lives](#where-each-behaviour-lives) |
| byte order | [Where each behaviour lives](#where-each-behaviour-lives) |
| error behaviour | [Where each behaviour lives](#where-each-behaviour-lives) |
| timing and ordering | Unknown: no held source gives board-level timing; would be settled by the board schematic |
| revision differences | [Revisions](#revisions) |
| software expectations | [Bus type per channel](#bus-type-per-channel) and [Where each behaviour lives](#where-each-behaviour-lives) |
| pixel formats and arithmetic | Not applicable: a SCSI board carries no pixel data |
| algorithms | Not applicable: the board performs no computation of its own |
| errata and driver workarounds | [Where each behaviour lives](#where-each-behaviour-lives) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 4 gaps fixed, 7 hardware-only, 5 model approximations listed below.

- The model presents Bridge revision 3 and part 030-1243-001 revision F on every board; the rev L and rev M Bridge revision 4 is not modelled.
- The model does not split controllers into single-ended and differential (on `030-0872-002` channels 1 to 3 are differential only); every controller takes the ISP1040 model's bus type.
- The model fits no flash part; SGI 108-0157-001 draws a 1 KB flash EPROM on the Bridge of `030-0872-002`.
- The model does not tell MSCSI from MSCSI B; how the two parts differ is unknown here.
- The model does not enforce the Origin 2000 rule that XIO slot 2 takes no SCSI board, which this page states as established.
