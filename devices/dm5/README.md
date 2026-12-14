# DMediaPro DM5 (graphics to video out for VPro): overview, identity, interfaces and sources

Status: **first pass, not independently reviewed.** This unit is the board-level account of the DMediaPro DM5, the option that turns the
two DVI outputs of a VPro Dual Channel Display (DCD) board into serial digital video. The byte-level path from the X module to the
video chip is in the VPro repository's DM5 page; this unit says what the DM5 is, where it sits, what a model must offer and what is not
known. No hardware was used.

Also known as: DM5, DMediaPro DM5, the VPro DCD video-out option, "DM5 attached" in `gfxinfo`; its control chip is called Denali in the VPro driver.

## What it is, and what it is not

The DM5 is **not a host board**. It is a daughterboard inside a video breakout box (VBOB): the VPro host sees no widget, PIO window, DMA
or interrupt for it. The VPro graphics board's DCD option sends the pixels over two DVI cables to the DM5's `DVI IN 0` and `DVI IN 1`, and
the host controls the DM5 only by sending messages to one two-wire (I2C) slave through the DCD option port, which the VPro driver calls
"Denali". So the board-level facts are the cabling, the box, the control messages and the software that sends them.

It is also **not the TVO** (HD GVO), which is the InfiniteReality counterpart and a board on the DG5-2, and **not the DM7**, the PCI
graphics-to-video option for VPro (`DMediaPro DM7 GVO option` in `hinv`, register window `Rainier`), which the shipped `dmconf` and
`gfxinfo` also handle. See [the placement note](../../software/video/discreet-hd-video-boards.md).

## Grades

| Grade | Meaning |
|---|---|
| **established** | stated by a published SGI document (title, number, printed page), or read in full from a shipped binary; for a binary this is what the software requires or does, a **software expectation** |
| **inferred** | reasoned; the reasoning is given |
| **unknown** | not settled; the route is in [questions.md](questions.md) |

No reset value of any DM5 register is known.

## Pages

| Page | Contents |
|---|---|
| [placement.md](placement.md) | the hosts and the cabling: VPro V12 with DCD, the VBOB, genlock |
| [guest-software.md](guest-software.md) | the software chain and how Discreet selects the DM5 preview |
| [registers.toml](registers.toml), [registers.md](registers.md) | the control chip's command set as registers of a byte-addressed space; the generated C header is `generated/c/dm5.h` |
| [questions.md](questions.md) | every open item with the smallest test |
| the VPro repository's DM5 page | the request block, the kernel's message framing, the ten requests the loader sends, byte by byte |

## Sources

| Tag | Source | Used for |
|---|---|---|
| G | SGI *DMediaPro DM5 Graphics-to-Video-Out User's Guide*, 007-4515-001, printed pp. 1-2, 4-7, 9-10 (read) | product, hosts, cabling, `dmconf`, `gfxinfo`, troubleshooting |
| V | SGI *Video BreakOut Box User's Guide*, 007-4243-003 (the cover title; earlier revisions -001 and -002 are titled "Owner's Guide"), printed pp. xi, 8, 9 (read) | the box, its DVI option, genlock |
| F | SGI *Flashing the VBOB for Use with HD GVO (DG5-2/TVO)*, 007-4636-001, p. 1 (read) | the box firmware difference between DM5 and HD GVO |
| X | the VPro X module (`odyssey.so`), kernel driver (`odyssey.a`, member `odsy_ddc.o`), and the tools `dmconf` and `gfxinfo` of the IRIX 6.5.30 install | the message framing, the ten loader requests, the strings |
| P | the VPro repository's notes on the published sources, for the DCD hosts | which hosts take the DCD |
| S | Discreet application notes on the hardware map | Discreet's use (carried; inferred here) |

No IRIX source was read.

## 1. Identity and role

| Fact | Value | Grade |
|---|---|---|
| Product | DMediaPro DM5 graphics-to-video-out option: "a set of components that provide either a high-definition or a standard-definition video output channel": the DM5 daughterboard in a VBOB, DVI and BNC cables, a 75-ohm terminator | established (G p. 1) |
| Requirement | a VPro V12 or higher with the Dual Channel Display option; IRIX 6.5.16 or later, with a patch on 6.5.16. Not every VPro workstation can be upgraded | established (G p. 1) |
| Signals | DVI in on two connectors, DVI out (monitor loop-through), SMPTE 259M (NTSC, PAL timing) or SMPTE 292M (720p, 1080i) out on BNC, genlock in on BNC. Both DCD outputs must be the same size | established (G pp. 1-2, 5-7) |
| Formats `dmconf` offers | 1080i 50, 59.94 and 60; 1080p 23.98, 24 and 25; 1080psf 23.98, 24 and 25; 525i 59.94; 625i 50; 720p 60 | software expectation (X, strings) |
| Host-visible identity | `gfxinfo` prints "DM5 attached" or "DM5 attached to Dual Channel %d" (and, per the guide, "DM5 connected to port 0") when the control chip answers its presence probe. `hinv` has no line for it | software expectation (X); established (G p. 10) |
| Box | VBOB part 013-2746-004 or later can be upgraded on site; other boxes are exchanged. The box firmware for DM5 differs from the HD GVO firmware | established (G p. 4; F p. 1) |
| Board part numbers | no held document or capture names a DM5 assembly number | unknown |

## 2. Interfaces

| Interface | What | Grade |
|---|---|---|
| Pixels | two 2-meter DVI cables from the DCD's DVI (L) and DVI (R) to `DVI IN 0` and `DVI IN 1`; the guide says the DCD option's own DVI cables are not suitable. Pixels never pass through host memory | established (G pp. 4-5); software expectation (no host video path exists for the DM5) |
| Control | two-wire messages to slave address 0x77 (7-bit form; on the bus that is byte 0xee for a write and 0xef for a read, the values the TVO pages give) through the DCD option port: ten requests at format load, one on input-window moves, one for blanking, a presence probe and an optional reply read. Framing and request set: [registers.md](registers.md) and the VPro page | software expectation |
| Monitor | DVI out of the DM5 is cabled to the monitor with the DVI-to-HD15 cable from the DCD kit | established (G p. 5) |
| Genlock | a BNC from the DCD's genlock "T" connector to the box's "Timing Out", terminated; external genlock to the box's HD or SD genlock BNCs | established (G pp. 5-7) |
| DMA, interrupts | none | software expectation (no code path) |
| Firmware or FPGA load | none from the host: the box carries its firmware, flashed by the box's own tools; the host sends configuration messages only | established (F); software expectation |
| Presence | the kernel's probe of the control chip fills a board-record word (4 means "DM5 attached"; a dual channel number otherwise); the X module sends the format requests only when the option card is present | software expectation |
- The sources agree that 0x77 is the 7-bit slave address and 0xee and 0xef are the bus bytes (write and read). They do not show whether
  the VPro driver or its controller adds the direction bit. Unknown; settled by the kernel's option-port byte-send routine.
- The DM5 presence probe (bytes 2, 0, 0x40, then a poll for status 10) and the option card identity read at address byte 0x1f are
  carried from an earlier reading of the VPro driver and were not re-read: inferred.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers): the control chip's command set over a two-wire bus, with [the interfaces](#2-interfaces) |
| reset values | Unknown: no reset value of any DM5 register is known, see [grades](#grades); would be settled by the box's operating firmware or a capture of the option port after power-on |
| bring-up sequence | [the chain](guest-software.md#1-the-chain) and [identity records and the probe](placement.md#3-identity-records-and-the-probe) |
| interrupts | Unknown: whether the box can raise an interrupt on the option port; the VPro driver has no interrupt code path for the DM5 (software expectation, see [interfaces](#2-interfaces)), so none is used; would be settled by the DCD option port's hardware description or the box's operating firmware |
| DMA and descriptor formats | Not applicable: pixels pass over the DVI cables and never through host memory, see [interfaces](#2-interfaces) |
| byte order | Unknown: the byte order of multi-byte payload words in the command messages is not read; would be settled by the box's operating firmware or a capture of the option port |
| error behaviour | Unknown: no shipped software reads a reply for the DM5, so whether the box reports lock or an error is not known; would be settled by the box's operating firmware |
| timing and ordering | [interfaces](#2-interfaces) (ten requests at format load, one on window moves, one for blanking) and [the chain](guest-software.md#1-the-chain) |
| revision differences | [identity and role](#1-identity-and-role): no assembly number or revision is known, and the box firmware differs from the HD GVO's |
| software expectations | [what a guest needs](guest-software.md#2-what-a-guest-needs) and [how Discreet selects it](guest-software.md#3-how-discreet-selects-it) |
| pixel formats and arithmetic | Not applicable: the DM5 is a control-only option; the formats it is asked for are in [identity and role](#1-identity-and-role) and the pixel path is in the VPro repository's DM5 page |
| algorithms | Unknown: what each command byte does inside the box is not read; would be settled by the box's operating firmware, see [open questions](questions.md) |
| errata and driver workarounds | [open questions](questions.md) (none recorded: the shipped software shows no workaround) |
| board wiring | [cabling](placement.md#2-cabling-007-4515-001-pp-5-7-established) and [interfaces](#2-interfaces) |

Checklist: complete

