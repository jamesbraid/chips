# The HD video boards Discreet Inferno 5.x and 6.x and Flame 9.x drive: what each is and where the facts live

Which board each Discreet high-definition video path reaches, under what names the shipped software and the published manuals
call it, and which repository holds the register-level account. It is the placement note for four names that were handed over as
four boards and turned out to be five boards, two of which have two names each. Grades: **established** (a published document or a
shipped binary read in full, cited in the owning page), **software expectation** (what a shipped binary requires), **observed**
(a published capture), **inferred**, **unknown**; the owning pages give the evidence.

## What the names mean

| Name given | What the evidence says | Grade |
|---|---|---|
| XT-HD, XTHD, XT-HDIO | One board: the SGI HD I/O option for Onyx2 and Origin XIO slots, a Video Library device. `XT-HD` is its marketing code, `XT-HDIO Video` the `hinv` line (inventory class 12, type 13), `XTHD` Discreet's device type and the Video Library header's prefix. It is **not** the DM2 and DM3, whose `hinv` line is `XT-DIGVID` (class 12, type 14); the DM2 driver only keeps `xthd_` names inherited from it | established, software expectation |
| HD GVO and TVO | One thing, not two. "TVO" is the option board on the InfiniteReality DG5-2 display generator (identity option type 3, video-output chip ids `0x5e` to `0x60`); "HD GVO" is the product: the DG5-2/TVO board set plus a video breakout box carrying a `TOI` option, joined by TMDS cables. The shipped `setmon` writes the name as `TVO/HDGVO`. It is InfiniteReality only: no VPro board carries it | established (published guide and shipped tools), software expectation |
| DM5 | Not a host board. It is the video breakout box's option that takes the two DVI outputs of the VPro Dual Channel Display daughterboard and makes SMPTE 259M and 292M serial video. The host sees only an I2C-reached chip, called `Denali` by the shipped driver, behind the DCD2 option port; `gfxinfo` prints `DM5 attached to Dual Channel %d` | established (published guide), software expectation |
| (DM7, found on the way) | The PCI graphics-to-video-out option for VPro, `DMediaPro DM7 GVO option` in `hinv`, with a register window the Odyssey driver calls `Rainier`. A different board from all four; no Discreet release in the held notes selects it | software expectation |

## Coverage

"Held" means the IRIX releases and software sets examined. The last column is the state after this pass.

| Board | Host and slot | Shipped driver held? | Discreet use | Earlier coverage | State now |
|---|---|---|---|---|---|
| HD I/O (XT-HD, XT-HDIO) | Onyx2, Origin 2000, GIGAchannel, X-brick: XIO slot | no kernel driver, no Video Library module, no firmware. One trace: the `hinv` line | Inferno 5.x and 6.x on Onyx2: `Video DIVO` or `XTHD`, Video Library | none (named in the DM2 pages as the older board; the unit called "xthd" described the DM2) | `devices/xthd`: identity, hinv class and type, guides, placement, chain, questions. Stops at the missing driver |
| DM2 and DM3 (XT-DIGVID) | Octane2; Onyx 350, Tezro, Onyx 3000 family: XIO | yes (`xtdigvid.o`, `libdigvid.so`) | Inferno 6.x on Onyx 3200 and 350; Flame 9.x | complete: `devices/dm2`, `devices/dm3`, start-up contract in `devices/xthd` | unchanged; the contract page moved to `devices/xthd/xt-digvid-startup.md` and was corrected |
| TVO (HD GVO) | InfiniteReality DG5-2 option slot (Onyx 3000 G-brick IR3 and IR4, Onyx 350 IR4); not Onyx2 IR2 | firmware (`arm1.u`), X module, diagnostics: no kernel code touches it | `VideoPreviewDevice hdgvo` in Inferno 6.x; `<W>x<H>+720x486_30f_hdgvo` combinations | partial: option ids, mode word and serial calls spread across the InfiniteReality pages; no board page | [`devices/tvo`](../../devices/tvo/README.md) (board level) and the InfiniteReality repository's TVO option page (display-bus coupling, serial packets) |
| DM5 | VBOB daughtercard behind a VPro V12 Dual Channel Display option (Octane2; other VPro hosts unknown) | `odyssey.a` kernel part, `odyssey.so`, `dmconf` | `VideoPreviewDevice dm5` in Flame 9.x on Octane2 | partial: the probe and chip-programming calls in the VPro pages | [`devices/dm5`](../../devices/dm5/README.md) (board level) and the VPro repository's DM5 page (the two-wire path, byte by byte) |

## Order of work

Per the Discreet application notes, Inferno 5.x and 6.x HD drives: the HD I/O board on Onyx2 (`Video XTHD`), the DM3 on Onyx 3200 and 350
(`Video XT-DIGVID`, already covered), and the HD GVO preview (`VideoPreviewDevice hdgvo`). Flame 9.x on Octane2 drives the DM2
(covered) and the DM5 preview. That fixes the order: HD I/O, then TVO, then DM5. The Inferno 5.x and 6.x programs themselves are not
among the media examined, so the Discreet side of every row is carried from the Discreet application notes and is inferred here.
