# DMediaPro DM5 (graphics to video out for VPro): overview, identity, interfaces and sources

Status: **first pass, not independently reviewed.** This unit is the board-level account of the DMediaPro DM5, the option that turns the
two DVI outputs of a VPro Dual Channel Display (DCD) board into serial digital video. The byte-level path from the X module to the
video chip is in the VPro repository's DM5 page (`devices/display/dm5-option.md` in the odsy repository, <https://github.com/jamesbraid/odsy>); this unit says what the DM5 is, where it sits, what a model must offer and what is not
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
| **established** | stated by a published SGI document (title, number, printed page), or read in full from a shipped binary; for a binary it is what the software requires or does |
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
| the VPro repository's DM5 page (`devices/display/dm5-option.md` in the odsy repository, <https://github.com/jamesbraid/odsy>) | the request block, the kernel's message framing, the ten requests the loader sends, byte by byte |

## Sources

| Tag | Source | Used for |
|---|---|---|
| G | SGI *DMediaPro DM5 Graphics-to-Video-Out User's Guide*, 007-4515-001, printed pp. 1-2, 4-7, 9-10 (read) | product, hosts, cabling, `dmconf`, `gfxinfo`, troubleshooting |
| V | SGI *Video BreakOut Box User's Guide*, 007-4243-003 (the cover title; earlier revisions -001 and -002 are titled "Owner's Guide"), printed pp. xi, 8, 9 (read) | the box, its DVI option, genlock |
| F | SGI *Flashing the VBOB for Use with HD GVO (DG5-2/TVO)*, 007-4636-001, p. 1 (read) | the box firmware difference between DM5 and HD GVO |
| X | the VPro X module (`odyssey.so`), kernel driver (`odyssey.a`, member `odsy_ddc.o`), and the tools `dmconf` and `gfxinfo` of the IRIX 6.5.30 install | the message framing, the ten loader requests, the strings |
| P | the VPro repository's notes on the published sources (`references/documents/published-sources.md` in the odsy repository), for the DCD hosts | which hosts take the DCD |
| S | Discreet application notes on the hardware map | Discreet's use (carried; inferred here) |

No IRIX source was read.

## 1. Identity and role

| Fact | Value | Grade |
|---|---|---|
| Product | DMediaPro DM5 graphics-to-video-out option: "a set of components that provide either a high-definition or a standard-definition video output channel": the DM5 daughterboard in a VBOB, DVI and BNC cables, a 75-ohm terminator | established (G p. 1) |
| Requirement | a VPro V12 or higher with the Dual Channel Display option; IRIX 6.5.16 or later, with a patch on 6.5.16. Not every VPro workstation can be upgraded | established (G p. 1) |
| Signals | DVI in on two connectors, DVI out (monitor loop-through), SMPTE 259M (NTSC, PAL timing) or SMPTE 292M (720p, 1080i) out on BNC, genlock in on BNC. Both DCD outputs must be the same size | established (G pp. 1-2, 5-7) |
| Formats `dmconf` accepts | on the command line: 1080i 50, 59.94 and 60; 1080p 23.98, 24, 25, 29.97 and 30; 1080psf 23.98 and 24; 720p 59.94 and 60; 525i 59.94; 625i 50 ([selector values](#format-selector-and-the-bytes-taken-from-dmconf)). The Motif menu also labels 1080psf 25 and omits 1080p 29.97 and 30; its format handlers are unimplemented | established (X) |
| Host-visible identity | `gfxinfo` prints "DM5 attached" or "DM5 attached to Dual Channel %d" (and, per the guide, "DM5 connected to port 0") when the control chip answers its presence probe. `hinv` has no line for it | established (X); established (G p. 10) |
| Box | VBOB part 013-2746-004 or later can be upgraded on site; other boxes are exchanged. The box firmware for DM5 differs from the HD GVO firmware | established (G p. 4; F p. 1) |
| Board part numbers | resellers' parts lists name the board `030-1781-003` ("PCA DENALI-VBOB DAUGHTER CARD", a reseller's Octane parts page; "VBOB DM5 digital video ... (Denali) daughter card", a community part-number table), `030-1781-004` ("DM5 Card for VBOB", a third-party part list, not re-read here) and `030-1781-005` ("DM5 Daughter Card", a UK reseller's parts list). "Denali" is the control chip's name in the VPro driver, which supports reading them as this board. No SGI document and no `hinv` capture names the number, so which dash number a given box carries, and what changed between them, is unknown | inferred (the number); unknown (revisions) |

## 2. Interfaces

| Interface | What | Grade |
|---|---|---|
| Pixels | two 2-meter DVI cables from the DCD's DVI (L) and DVI (R) to `DVI IN 0` and `DVI IN 1`; the guide says the DCD option's own DVI cables are not suitable. Pixels never pass through host memory | established (G pp. 4-5); established (no host video path exists for the DM5) |
| Control | two-wire messages to slave address 0x77 (7-bit form; on the bus that is byte 0xee for a write and 0xef for a read, the values the TVO pages give) through the DCD option port: ten requests at format load, one on input-window moves, one for blanking, a presence probe and a reply read. Framing and request set: [registers.md](registers.md) and the VPro page. 16-bit values go high byte first ([byte order](#byte-order-of-payload-words)) | established |
| Monitor | DVI out of the DM5 is cabled to the monitor with the DVI-to-HD15 cable from the DCD kit | established (G p. 5) |
| Genlock | a BNC from the DCD's genlock "T" connector to the box's "Timing Out", terminated; external genlock to the box's HD or SD genlock BNCs | established (G pp. 5-7) |
| DMA, interrupts | none | established (no code path) |
| Firmware or FPGA load | none from the host: the box carries its firmware, flashed by the box's own tools; the host sends configuration messages only | established (F) |
| Presence | the kernel's probe of the control chip fills a board-record word: 4 for the probe without the channel flag ("DM5 attached"), and 2 x channel + 1 for the probe of one channel of a dual-channel card, so 1 for channel 0 and 3 for channel 1. `gfxinfo` prints "DM5 attached" for 4 and otherwise "DM5 attached to Dual Channel N" with N the word shifted right one and masked to one bit, so 0 for channel 0 and 1 for channel 1; it prints nothing for 0. The X module sends the format requests only when its board record's loader-enable word and the format selector are both nonzero | established (`odsy_ProbeDenali` in the kernel driver; `gfxinfo` at `0x1000e184`) |
- The sources agree that 0x77 is the 7-bit slave address and 0xee and 0xef are the bus bytes (write and read). The VPro driver forms the
  whole bus byte itself: the Denali probe hands the transfer-start routine 238 (0xee) for a write and 239 (0xef) for a read, and that routine
  stores the low eight bits of its argument unchanged into the controller's data word. The clock-part helpers do the opposite: they hold the 7-bit
  address 0x1f (31, which the driver's own code calls the address byte), shift it left one and add one for a read before calling the same start routine, so the bus bytes are 0x3e and 0x3f. So the controller adds no direction bit;
  the driver does, in both paths. **Established** (IRIX 6.5.30 IP30 `odyssey.a`, members `odsy_denali.o`, `odsy_ddc.o` and `odsy_i2c.o`, read in full for these routines). What the chip does with a byte is
  the chip's, unknown.
- **The presence probe, re-read.** `odsy_ProbeDenali` (`odsy_denali.o`) takes a flag and probes channel 0, and with the flag set and a board-record halfword equal to 3 (a dual-channel option card) channel 1 as well.
  At attach, `odsyInitDBE` makes the flag-set call first on a dual-channel card (once the DCD reset reports done) and then, if the board-record word at `+704` is still 0 (which covers every other card), the flag-clear call (`odsy_init.o`). With the flag clear it probes the Denali directly. With the flag set and a halfword other than 3 it probes nothing. With the flag set it first routes the option port to the channel through the clock part (address 0x1f): it reads register 5, then for channel 0
  writes register 0 as 0x10 and clears bit 5 of register 5, and for channel 1 writes register 0 as 0x20 and sets bit 5. Both paths then drain the Denali, reading at bus byte 0xef up to 101 times, 100 microseconds apart, until the first
  reply byte is 0. They send the three bytes 2, 0, 0x40 to 0xee, stop, wait 300 microseconds and read replies up to ten times, ten microseconds apart, until the first reply byte is 10 (the reader also maps a first byte of 5 to 10).
  Ten misses mean no DM5, and a failed read ends the probe the same way. On success the result word is 4 with the flag clear, or twice the channel number plus one with it set. After a channel probe on a dual-channel card it writes clock-part register 0 as 0x30.
  **Established** (read in full). What the 10 means inside the chip is unknown.
- **The option card identity read, re-read.** At attach `odsyInitDBE` (`odsy_init.o`) reads register 0 of the two-wire device at address 31 (0x1f) and keeps the low nibble; when it is 3 it stores 3 into the board-record halfword
  that the probe tests and reads register 7 as well. **Established** (read in full for this path). The probe's clock-part accesses use the same address on the same port, so one device is **inferred**; the sources do not say what registers 0 and 7 hold beyond the nibble.

**The ten loader requests, in order** (established; payloads and the standard-definition differences are in [registers.md](registers.md) and the VPro repository's DM5 page above): command byte 0xa4 with the pair (1, 7); 0xa4 with (3, 10); 0xa2 with 16 payload bytes; 0xa1 with one byte; 0xa0 with (3, 1); 0xa9 with the four-byte input origin; 0x9d with one byte; 0xa0 with (2, 1); 0x99 with the colour-space code; 0x98 with the 14-byte format block. The blank request 0x9b is not one of the ten (it comes from the screen control), and 0xa0 and 0xa4 each appear twice with different payloads. The pairs above are the high-definition ones. The loader runs only when two block words are both nonzero: the board record's loader-enable word (`+0x1d0`) and the format selector (`0x1484`), and a failed request ends the sequence, so the later requests are not sent. A format selector of 0 therefore means no DM5 load. The selector also picks the standard-definition payloads and the trailing byte of the `0xa2` request ([below](#format-selector-and-the-bytes-taken-from-dmconf)). No delay or poll between the ten requests is recorded (**established**, `odsyLoadDenali` at `0x16e0390`, and the VPro repository's DM5 page).

## Format selector and the bytes taken from dmconf

`dmconf` writes the combination block words the loader reads, so their meanings follow from its parser and format table. **Established** (IRIX 6.5.30 `usr/gfx/dmconf`: format names at `0x1000d880`, raster table `vfcFillDmxFormatInformation` at `0x10010630`, other parameters at `0x1000e0a0`, copies into the block at `0x10010260` and `0x10010460`; `odsyLoadDenali` in `odyssey.so` at `0x16e0390`).

| Selector (`0x1484`) | `dmconf` format | Raster words `0x14a4`, `0x14a8`, `0x14ac`, `0x14b0`, `0x14b4`, `0x14b8`, `0x14bc`, `0x14c0` | `0xa2` trailing byte |
|---|---|---|---|
| 1 | `1080I_5994` | 2200, 1920, 1125, 540, 564, 540, 20, 20 | 4 |
| 2 | `1080I_60` | 2200, 1920, 1125, 540, 564, 540, 20, 20 | 5 |
| 3 | `1080I_50` | 2640, 1920, 1125, 540, 564, 540, 20, 20 | 5 |
| 4 | `720P_5994` | 1650, 1280, 750, 720, 750, 0, 25, 0 | 4 |
| 5 | `720P_60` | 1650, 1280, 750, 720, 750, 0, 25, 0 | 5 |
| 6 | `1080P_2398` | 2750, 1920, 1125, 1080, 1125, 0, 41, 0 | 4 |
| 7 | `1080P_24` | 2750, 1920, 1125, 1080, 1125, 0, 41, 0 | 5 |
| 8 | `1080P_25` | 2640, 1920, 1125, 1080, 1125, 0, 41, 0 | 4 |
| 9 | `1080PsF_2398` | 2750, 1920, 1125, 540, 564, 540, 20, 20 | 4 |
| 10 | `1080PsF_24` | 2750, 1920, 1125, 540, 564, 540, 20, 20 | 5 |
| 12 | `525I_5994` (standard definition) | 858, 720, 525, 244, 266, 243, 16, 17 | 1 |
| 13 | `625I_50` (standard definition) | 864, 720, 625, 288, 313, 288, 22, 23 | 1 |
| 14 | `1080P_2997` | 2200, 1920, 1125, 1080, 1125, 0, 41, 0 | 4 |
| 15 | `1080P_30` | 2200, 1920, 1125, 1080, 1125, 0, 41, 0 | 5 |

Selector 11 is rejected as an unsupported format. In standard definition (selectors 12 and 13) the `0xa2` request leads with 6 in place of 5, and for selector 12 it sends `0x14b8` reduced by 1. The first three raster words are total samples per line, active samples per line and total lines per frame, and `0x14b0` and `0x14b8` are the active lines of the two fields (**inferred** from the values matching the named rasters). Unknown: what the box takes `0x14b4`, `0x14bc` and `0x14c0` to mean; the box's operating firmware would settle it.

| Request byte | Block word | `dmconf` parameter and values |
|---|---|---|
| `0x99` | `0x1488` | `colorspace`: `CCIR601_10` 1, `CCIR601_8` 2, `REC709_10` 3, `REC709_8` 4, `REC240_10` 5, `REC240_8` 6 |
| `0x9d` | `0x14c8` | `decimationfilter`: `OFF` 0, `NARROW` 1, `SMPTE` 2 |
| `0xa1` (chooses the value) | `0x300` | `syncsource`: `INTERNAL` 0 sends 128 (standard definition 8), `EXTERNAL` 1 sends 176 (standard definition 11) |
| `0xa9` | `0x148c`, `0x1490` | `origin` |

## Byte order of payload words

The 16-bit values the X module puts in a command payload are sent high byte then low byte: the six raster words `0x14a4` to `0x14b8` in the 0x98 and 0xa2 blocks and the x and y origins of 0xa9 are each built as the value shifted right eight, masked to a byte, then the value masked to a byte. The last two words of the 14-byte block, `0x14bc` and `0x14c0`, go as one byte each. **Established** (IRIX 6.5.30 `odyssey.so`, `odsyLoadDenali` at `0x16e0390`: the 0xa9 request at `0x16e06c8` to `0x16e0708`, the raster block at `0x16e04ec` to `0x16e05a8` and `0x16e07d0` to `0x16e08a8`). The other payload bytes have no order. Which byte order the chip's registers hold internally is unknown.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers): the control chip's command set over a two-wire bus, with [the interfaces](#2-interfaces) |
| reset values | Unknown: no reset value of any DM5 register is known, see [grades](#grades); would be settled by the box's operating firmware or a capture of the option port after power-on |
| bring-up sequence | [the chain](guest-software.md#1-the-chain) and [identity records and the probe](placement.md#3-identity-records-and-the-probe) |
| interrupts | Unknown: whether the box can raise an interrupt on the option port; the VPro driver has no interrupt code path for the DM5 (established, see [interfaces](#2-interfaces)), so none is used; would be settled by the DCD option port's hardware description or the box's operating firmware |
| DMA and descriptor formats | Not applicable: pixels pass over the DVI cables and never through host memory, see [interfaces](#2-interfaces) |
| byte order | [Byte order of payload words](#byte-order-of-payload-words): 16-bit values high byte first |
| error behaviour | Unknown: the only reply the shipped software reads is the presence probe's (and a drain before it); nothing reads a lock or error report, so whether the box reports either is not known; would be settled by the box's operating firmware |
| timing and ordering | [interfaces](#2-interfaces) (ten requests at format load, one on window moves, one for blanking) and [the chain](guest-software.md#1-the-chain) |
| revision differences | [identity and role](#1-identity-and-role): three dash numbers of the assembly appear in resellers' parts lists and what differs between them is unknown (would be settled by a board photograph or a `hinv -m` of each); the box firmware differs from the HD GVO's |
| software expectations | [what a guest needs](guest-software.md#2-what-a-guest-needs) and [how Discreet selects it](guest-software.md#3-how-discreet-selects-it) |
| pixel formats and arithmetic | Not applicable: the DM5 is a control-only option; the formats it is asked for are in [identity and role](#1-identity-and-role) and the pixel path is in the VPro repository's DM5 page |
| algorithms | Unknown: what each command byte does inside the box is not read; would be settled by the box's operating firmware, see [open questions](questions.md) |
| errata and driver workarounds | [open questions](questions.md) (none recorded: the shipped software shows no workaround) |
| board wiring | [cabling](placement.md#2-cabling-007-4515-001-pp-5-7-established) and [interfaces](#2-interfaces) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 14 gaps fixed, 6 hardware-only, 0 model approximations listed below. Partial: which `dmconf` state Flame's `dm5` preview needs and what Flame does when `gfxinfo` shows no DM5 (the caller of that command in Flame 9.5.14 was not found).
