# MSCSI: the four-channel SCSI XIO board

The MSCSI is an XIO board for the Origin 2000 and Onyx2, and for the GIGAchannel of the Origin 200. It carries one
Bridge and four QLogic ISP1040 SCSI controllers on the Bridge's PCI bus. The PROM types it as board type `0x22`, the
SCSI type, which the [Crosstown page](../crosstown-ktown/README.md#prom-classification-of-the-origin-200-crosstown-board) lists
with the other classifier prefixes. The controller contract is on [the ISP1040 page](../isp1040/README.md) and the Bridge
contract is on [the Bridge page](../bridge/README.md). This page holds the board's composition, its listed
revisions and placements, what IRIX prints for it and what is unknown.

Also searched as: MSCSI, MSCSI B, 030-0872, 030-1243, 030-1281, "four-channel SCSI XIO board", GIGAchannel SCSI,
KLTYPE_MSCSI, QL1040B board.

Status: draft, imported from published sources. The IRIX kernel strings are read as strings only; the routine that
prints them was not read, so the bus-type rows below are software expectations.

Grades follow [AGENTS.md](../../AGENTS.md): **established** means a manual states it; **observed** means a real listing
shows it; **software expectation** means a routine read in full states it; **inferred** means a reasoned reading, including what a kernel string or a driver implies; **unknown**
means no held source settles it.

## Composition and part numbers

| Property | Grade | Evidence |
|---|---|---|
| One XIO board: a Bridge and four ISP1040 SCSI controllers on the Bridge's PCI bus | observed | real `hinv` listings: an Origin 2000 PROM `hinv -v` shows an `ASIC BRIDGE` and `adapter PCI-SCSI` at `pci id` 0 to 3 under one `MSCSI IO Board` |
| Part `030-0872-004` is the PCA MSCSI, and part `030-1243-001` is the PCA MSCSI B | established | SGI HMM-408-B, *Origin2000/Onyx2 Illustrated Parts Catalog*, printed and PDF page 33, "XIO Options" |
| Part `030-1281-001` is also an MSCSI board part | observed | Origin 200 GIGAchannel `hinv -vm` on the Higher Intellect wiki's Origin 200 page, board at `io2` |
| The PROM types all three part prefixes `0x22` (`KLTYPE_MSCSI`) | software expectation | [the Crosstown page](../crosstown-ktown/README.md#prom-classification-of-the-origin-200-crosstown-board), prefixes `030-0872-`, `030-1243-` and `030-1281-` |
| Revisions seen: `030-1243-001` rev F, rev G and rev M; `030-1281-001` rev D | observed | the wiki's Origin 200 `hinv -vm` (rev F, rev D); a December 2001 comp.sys.sgi.hardware owner's inventory (rev G); a two-module Origin 200 `hinv -vm` posted to the Nekochan forum on 9 September 2016, thread 16731033 (rev M) |
| Four SCSI controllers at PCI devices 0, 1, 2 and 3 | observed | the Origin 2000 PROM `hinv -v` above, and the wiki's Origin 200 listing |

## Placement and printed names

| Property | Grade | Evidence |
|---|---|---|
| `hinv` prints `Origin MSCSI board, module N slot M: Revision R` | observed | the wiki's Origin 200 listing (`module 1 slot N`, revision 3); the 2016 Origin 200 listing (`module 2 slot 5`, revision 4) |
| Origin 200 GIGAchannel placements: `io2` and `io4` in one module; `io5` and `io6` in a two-module system | observed | the two listings above |
| Origin 2000 placement: `MSCSI IO Board, Module 1, Slot io7` | observed | the Origin 2000 PROM `hinv -v` in the Nekochan thread "Origin is sick", thread 16727716 |

## Bridge revision on the board

| Fact | Value | Grade and evidence |
|---|---|---|
| Bridge revision on the Origin 2000 board | Revision 3 | observed: the same listing prints `ASIC BRIDGE Rev 3, (widget 14)` |
| Bridge revision on the rev M boards | Revision 4 | software expectation for the reading, observed for the number. The 2016 listing prints `Revision 4` on the board line. IRIX 6.5.5 source (`xwidget_inventory_add`, called from the widget walk in `io_init_xswitch_widgets`) builds each I/O board's inventory entry with the revision field of the board's own widget identification word, which for an MSCSI is its Bridge, so the number is the Bridge revision. That `hinv` prints that field as "Revision" on the board line was not read, and the board line does not name the Bridge, so no Bridge line on that board checks it |
| The wiki's Origin 200 boards | Revision 3 on the board line | software expectation as the Bridge revision, on the same reading. No Bridge line for those boards is quoted |

## Controller labels

The Origin 2000 listing prints each controller as `adapter PCI-SCSI Rev 5`. [The ISP1040 page](../isp1040/README.md) explains
that the revision label on SGI inventory output names a version, not the PCI revision byte, so this label is not
read as that byte here. What each controller's revision byte is: **unknown**.

## Bus type per channel

| Fact | Value | Grade and evidence |
|---|---|---|
| IRIX's `Probing MSCSI/A` and `Probing MSCSI/B` messages name an internal single-ended bus on channel 0 and external buses that are single-ended or differential | software expectation | inferred. Five messages in the IRIX 6.5.30 IP27 kernel name these buses. The routine that prints them was not found or read, so the mapping of channels to bus types is not established |
| At least two of the MSCSI controllers are differential | inferred | The 2016 Origin 200 listing prints nine of its fifteen QL1040B controllers as differential. At most seven of the fifteen sit off the MSCSI boards (two on the IP29, four in the cabinet's PCI openings, one PCI card on the IP29 Bridge). Nine differential less at most seven leaves at least two on the MSCSI boards. The count is from the listing as the source record gives it, not re-read here |
| The BaseIO's own two SCSI controllers are single-ended | observed | [the BaseIO page](../baseio/README.md#pci-placement-on-a-baseio-g), from an owner's listing. This is a different board and is not evidence for the MSCSI |

## Where each behaviour lives

The board has no register set of its own: its programmable parts are the Bridge and the four ISP1040 controllers.

- **Register map, reset values, bring-up, DMA and byte order:** the controller's mailbox, reset and DMA contract is
  on [the ISP1040 page](../isp1040/README.md#bring-up-order-of-the-prom-driver) and its DMA and byte order on
  [DMA addresses and byte order](../isp1040/README.md#dma-addresses-and-byte-order). The Bridge's registers are on
  [the Bridge page](../bridge/README.md#register-inventory).
- **Interrupts:** each controller raises its PCI interrupt through the Bridge, described on
  [the ISP1040 interrupt section](../isp1040/README.md#interrupts). Each controller's INTA goes to the Bridge pin
  matching its device number, the Bridge's ordinary per-slot rule (inferred: the same rule as the BaseIO and IP29
  ISP1040s; no held source describes other wiring; QEMU `mscsi` manual page). The per-slot enable words are unknown.
- **Error behaviour, errata, software expectations:** the controller's, in the same ISP1040 page.

## Revisions

The part numbers `030-0872-004`, `030-1243-001` (MSCSI B) and `030-1281-001` and the board revisions D, F, G and M
are listed under Composition and part numbers. What changed between them is unknown; it would be settled by
comparing the boards' one-wire records and photographs. The Bridge on the rev M boards is revision 4
against revision 3 on the older boards, by the software-expectation reading under Bridge revision on the board.

## Board wiring

The four controllers sit at PCI devices 0 to 3 of the board's Bridge (observed, listings above). The
per-slot enable words and the SCSI connector and termination wiring per channel are unknown;
see Unknown.

## Unknown

- Which of the four controllers on a given MSCSI is differential, and how IRIX learns that. A capture of one MSCSI
  with its controllers' bus types, or the IRIX routine behind the `Probing MSCSI` messages read in full, would settle it.
- Whether the number on the board line is the Bridge's revision on the rev M and wiki boards. A Bridge line from one
  of those boards would settle it.
- What the `Rev 5` label means on the controllers. The PCI revision byte of each controller on a real MSCSI is not held.
- The slot rules and per-slot enable words of the MSCSI, and a confirmation of the inferred per-slot interrupt wiring. No source held here gives them. They belong
  on a board page that holds the IRIX board routine, which this checkout does not have.

## Sources

Verification note: the parts catalog page and the Origin 2000 listing in Nekochan thread 16727716 were re-read in their retained copies and match. The Higher Intellect wiki page, thread 16731033 and the 2001 Usenet inventory were not reachable when this page was checked, so the Origin 200 rows, the revision list and the differential-bus count that rest on them are unverified.

- SGI HMM-408-B, *Origin2000/Onyx2 Illustrated Parts Catalog*, printed and PDF page 33, "XIO Options".
- Real listings, each a public `hinv` output:
  - the Higher Intellect wiki's Origin 200 page, a one-module GIGAchannel `hinv -vm`;
  - the Nekochan forum thread 16727716, "Origin is sick", an Origin 2000 PROM `hinv -v`;
  - the Nekochan forum thread 16731033, a two-module Origin 200 `hinv -vm`, posted 9 September 2016;
  - a December 2001 comp.sys.sgi.hardware owner inventory with an MSCSI `030-1243-001` rev G.
- The IRIX 6.5.30 IP27 kernel: the three part prefixes and the `Probing MSCSI/A` and `Probing MSCSI/B` messages, read as
  strings only.
- The PROM classifier table in [the Crosstown page](../crosstown-ktown/README.md), which is a software expectation from disassembly of the IP27 PROM 6.156.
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
