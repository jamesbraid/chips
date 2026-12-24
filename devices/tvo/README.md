# TVO option board (HD GVO) of the InfiniteReality DG5-2: overview, identity, interfaces and sources

Status: **first pass, not independently reviewed.** This unit is the board-level account of the TVO, the high-definition
graphics-to-video-out daughterboard of the InfiniteReality DG5-2 display generator, as the shipped IRIX 6.5 graphics software
sees it. The display-bus coupling, the serial command packets and the firmware readings are in the InfiniteReality repository's
page on the TVO option; this unit is the part a person modelling the board needs first: what it is, where it sits, what drives it,
and what is not known. No hardware was used.

Also known as: TVO, TVO (HD-GVO), HD GVO, TVO/HDGVO (`setmon`), the DG5-2 option board of part 030-1511.

## Names

"TVO" and "HD GVO" are not two boards. The published guide calls the DG5-2 daughterboard "TVO (HD-GVO)"; the VBOB flashing note calls the
combination "the DG5-2/TVO board set and TOI option for HD GVO"; the shipped `setmon` writes "TVO/HDGVO". The shipped `ircombine` has a
`tvo` channel (combination slot 13) and an `hdgvo` channel (slot 14) and describes the second as "the tvo board combined with vbob
acting as hdgvo". So: **TVO** is the board on the display generator, **HD GVO** is the TVO plus a video breakout box (VBOB) with its `TOI`
daughtercard, joined by TMDS cables. It is an InfiniteReality (KONA) board only. It is not a VPro board and not the DM5, which is the
VPro-side counterpart of a different kind (see [the placement note](../../software/video/discreet-hd-video-boards.md)).

## Grades

| Grade | Meaning |
|---|---|
| **established** | stated by a published SGI document (title, number, printed page) or by a file listing of the shipped media. What a binary does is graded established instead |
| **established** | what a shipped binary requires or does, read in full; it shows what software assumes, not what the board does |
| **established** | printed by a published capture, for that system only |
| **inferred** | reasoned; the reasoning is given |
| **unknown** | not settled; the route is in [questions.md](questions.md) |

No reset value of any TVO register is known; a read after firmware initialisation is not a reset value.

## Pages

| Page | Contents |
|---|---|
| [placement.md](placement.md) | which pipes and systems carry the board, the cabling to the breakout box, identity records |
| [guest-software.md](guest-software.md) | the software chain: firmware, X module, `setmon`, `ircombine`, `gfxinfo`, the VBOB package, and how Discreet selects the output |
| [registers.toml](registers.toml), [registers.md](registers.md) | the display-bus words the firmware uses for the board and its serial controller; the generated C header is `generated/c/tvo.h` |
| [questions.md](questions.md) | every open item with the smallest test |
| the InfiniteReality repository's TVO page | firmware tables, the nine configuration packets byte by byte, the format files and the checker rules |

## Sources

| Tag | Source | Used for |
|---|---|---|
| G | SGI *Onyx 3000 Series Graphics System Hardware Owner's Guide*, 007-4264-002, Table 2-1 on printed p. 43 (PDF page 61, read) | the DG5-2 option list, the name "TVO (HD-GVO)" |
| F | SGI *Flashing the VBOB for Use with HD GVO (DG5-2/TVO)*, 007-4636-001, pp. 1-2 (read) | the board set, TOI, TMDS cabling, the `gfxinfo` line, the VBOB part number and firmware |
| V | SGI *Video BreakOut Box User's Guide*, 007-4243-003 (the cover title; earlier revisions -001 and -002 are titled "Owner's Guide"), printed pp. xi, 8, 9 (read) | the breakout box inputs, genlock, DVI option |
| FW | the display-generator firmware (`arm1.u`, IRIX 6.5.30m), the X module `konal.so`, and the tools `setmon`, `gfxinfo`, `ircombine`, `irsaudit` of the same install | detection, mode and pixel-mux writes, serial packets, rules |
| C | published captures: an Onyx 350 IR4 system (`gfxinfo -vv`, 2021) and an Onyx 3000 two-pipe IR3 system (`hinv -vm`, 2008), described generically in the platform pages | identity word, part number, slot |
| S | Discreet application notes on the hardware map and Inferno's video set-up | Discreet's use (carried; inferred here) |

The Library was searched for the TVO's board documentation; the guides above are the only published text found. No IRIX source was read.

## 1. What the TVO is

| Fact | Value | Grade |
|---|---|---|
| Role | an output-only daughterboard on the DG5-2 that adds two high-definition graphics TMDS video outputs to the DG5-2's two high-resolution outputs | established (G p. 43) |
| Host | the DG5-2 of an InfiniteReality3 or 4 pipe in a G-brick of an Onyx 3000 series system, or the pipe behind an Onyx 350 | established (G p. 43); established (C) |
| Video | TMDS (DVI-style) dual-link output cabled to a VBOB, whose optional dual-link TMDS input and `TOI` daughtercard turn it into HD-SDI. The VBOB needs its HD GVO firmware, version 013-2746-004 or later when shipped as a spare | established (F, V) |
| Identity | what a model reports: option type 3 in bits 21-19 of the display board's identity word, and video-output chip ids 0x5e, 0x5f, 0x60. The option mask 0x40 is the value the pipe firmware hands the X module for this type; the mask 0x7e belongs to the firmware's own option table, which pairs it with the three ids. Neither mask is a field of the board, so a model does not report them | established (FW); inferred for the example word `f9191002` (its bits 21-19 decode to 3; the capture it came from is unknown, see [placement](placement.md#4-identity-records)) |
| One-wire record | name TVO, part 030-1511-004 rev C (one capture); a diagnostic checks name "TVO" and part "030-1511" | established |
| `hinv` | no line; `gfxinfo` prints "TVO option detected" | established (FW) |
| Constraints | two-channel DG5-2 only (not the eight-channel DG5-8); not first-generation Onyx | established (FW) |
| Logic and clock | no logic download exists in any shipped software for it. The IR diagnostic program `irsaudit` carries the text "Programming the TVO PLL for voc %d" beside "Initializing VOC_VOF and VOC_PFD for DGOPT VOCs". The option-board clock routine next to those strings (`dgopt_clock_setup`, image address `0x1003680c`) resets each option video-output chip, sets pixel mux 2 when a pipe flag is set, waits for the chip's PLL interface to be ready, writes 6 to word `(voc << 8) + 625` and 0x448 to word `(voc << 8) + 627`, waits again, then writes 8 to word `(voc << 8) + 624`. The routine is tied to the TVO text by position in the string pool only, and the word numbers are not mapped to the register file in [registers.md](registers.md) | established (absence of a download); inferred (the diagnostic's writes are the TVO's clock set-up); unknown (what those words program, and the board's own configuration) |

## 2. Interfaces

| Interface | What | Grade |
|---|---|---|
| Display bus | no window of its own: the three video-output chips are the common video-output register file at display-bus word `0x200 + 0x100 x id`; an option mode word, a pixel mux word and a serial controller are the only TVO-specific words ([registers.md](registers.md)) | established |
| Serial bus | the controller's data and control words carry command packets to slave 0xee and reply reads from 0xef: the breakout box command set, shared with the DM5 chip's driver | established; inferred (the destination is the breakout box) |
| DMA | none: the board reads the display generator's frame buffer through the video-output chips; the host moves no data to it | inferred (no host DMA setup exists in any shipped software for it) |
| Interrupts | none of its own: the video-output chips raise the pipe's video-output interrupt (host interrupt cause bit 9) and the frame interrupt (bit 3) like the base board's | inferred |
| Firmware or FPGA load | none found (the GVO's `dgo.mcs` download is the GVO's only) | established (absence) |
| Genlock | the HD GVO output requires external sync (`setmon` rule); the format's external sync format is named by the combination | established |

## 3. The firmware's accesses, by address

Addresses are of the firmware image `arm1.u` (IRIX 6.5.30m); each word is established.

| Word | Access | Where in the image |
|---|---|---|
| `option_mode` (bus 0x8400, ARM 0x621000) | write, bits 12-11 = 1 | `dgMakeTvoFetal` 0x0c00a548 (store 0x0c00a584); `DoDGRqstDataFormat` 0x0c00c280 for ids 0x5e-0x60 (store 0x0c00c348) |
| `pixel_mux` (bus 0x6300, ARM 0x618c00) | read, replace bits 5-0 and 6, write | `DoDGRqstLoadFormat`, 0x0c00b6e8 to 0x0c00b74c |
| `i2c_ctl` (bus 0xa001, ARM 0x628004) | write 0x80, 0xc1, 0xc5, 0xc3 (and 0xa0, 0xc0 during initialisation, 0x40 before the last received byte); read status | `i2c_init` 0x0c00d6fc, `i2c_start` 0x0c00de40, `i2c_stop` 0x0c00df58, `i2c_sendbyte` 0x0c00dfb4, `i2c_recvbyte` 0x0c00e054 |
| `i2c_data` (bus 0xa000, ARM 0x628000) | write slave address, bytes, 0x50 at reset; read received bytes | same routines |
| command packets | slave 0xee: nine configuration transactions, data-format packet, phase packets, blank packet; reply read from 0xef | `dgConfigureHDGVO` 0x0c00caa4, `dgSendHDGVOFormatInfo` 0x0c00cea4, `DoDGRqstDataFormat`, the phase handlers at 0x0c011780 and 0x0c011a4c, `DoDGRqstVBOBCommand` 0x0c011d8c, `DoDGRqstGetVBOBReply` 0x0c011e0c |

No kernel code touches these words; the host reaches them only through display requests
([which request does what](guest-software.md#1-the-chain)).

**Phase and blank packets** (display-generator firmware `arm1.u`, IRIX 6.5.30m). Both go to channel 0x5e only, and only
when its record word at +0x180 is 1, which a format load sets when format word 275 is nonzero. Both use the request-91
framing: `ee`, a length of payload count plus 2, a zero byte, the command, the payload. **Established.**

| Packet | Bytes after the address | Sent from |
|---|---|---|
| Blank | `03 00 9b 01` | `dgBlankChannel` 0x0c006e40, call at 0x0c007024 |
| Unblank | `03 00 9b 00` | the same |
| Phase | `07 00 a3 m Vh Vl Hh Hl` | horizontal phase 0x0c01177c to 0x0c011808, vertical phase 0x0c011a4c to 0x0c011aac |

The blank byte is 1 when the caller's flag is nonzero or bit 31 of the record word at +0x184 is set. Display request 31
(payload channel, blank bit; 0x0c007088) stores that bit and calls the routine unless a temporary blank of all channels is
in force; request 60 (0x0c007124) nests such a blank. **Established.**

V is the low 16 bits of the vertical phase and H the low 16 bits of the horizontal phase divided by 100 (it arrives in
hundredths of a pixel), each high byte first. Display request 11 (payload channel, H) sends its new H with the V saved at
record +0x168; display request 13 (one word: channel number plus one in bits 31-22, sign in bit 20, magnitude in bits
19-0; the number field 0 means all channels) sends its new V with the H saved at +0x16c. V counts lines: the video-output
path adds it to a base value and wraps at the total line count. A vertical phase for channel 1 or for all channels is
stored in a shared word rather than at +0x168, so a later horizontal request sends the older per-channel V. The mode
byte m is 2 when the total line count is at most 625 on the horizontal path and at most 600 on the vertical path, otherwise 1. Neither path writes a video-output register for this
channel. **Established.** What the box does with the bytes is **unknown**.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers) and [the firmware's accesses by address](#3-the-firmwares-accesses-by-address) |
| reset values | Unknown: no reset value of any TVO word is known, see [grades](#grades); would be settled by the firmware's own reset code read bit by bit or a capture of the display bus after power-on |
| bring-up sequence | [the chain](guest-software.md#1-the-chain) and [install and selection](guest-software.md#2-install-and-selection-what-a-guest-needs) |
| interrupts | [interfaces](#2-interfaces): none of its own; the video-output chips raise the pipe's interrupts |
| DMA and descriptor formats | Not applicable: inferred, not measured. No shipped software sets up a host DMA for the board and it reads the display generator's frame buffer through the video-output chips, so the host moves no data to it (graded inferred in [interfaces](#2-interfaces)); a hardware description of the board would confirm it |
| byte order | [the firmware's accesses](#3-the-firmwares-accesses-by-address): display-bus words are 32-bit, one word per address; the serial packets are byte-wide |
| error behaviour | Unknown: the firmware has a request that reads a reply from the breakout box (slave `0xef`), but no shipped caller of it for the TVO was found (open question 7) and no software reads an error or lock bit, so error reporting is not known; would be settled by the breakout box's operating firmware or the X module's caller of that request |
| timing and ordering | [the firmware's accesses](#3-the-firmwares-accesses-by-address) and [the chain](guest-software.md#1-the-chain) |
| revision differences | [what the TVO is](#1-what-the-tvo-is) (part 030-1511 rev C in one capture) and [identity records](placement.md#4-identity-records) |
| software expectations | [guest software](guest-software.md#3-how-discreet-selects-it) |
| pixel formats and arithmetic | Not applicable: the board outputs TMDS video from the base board's frame buffer and has no format arithmetic of its own; the format files it loads are in [guest software](guest-software.md#1-the-chain) |
| algorithms | Unknown: what the breakout box does with each command byte and how the board configures its clock are not read; would be settled by the box firmware or a netlist of part 030-1511, see [open questions](questions.md) |
| errata and driver workarounds | [open questions](questions.md) (none recorded: the shipped software shows no workaround) |
| board wiring | [placement](placement.md#1-on-the-pipe) and [cabling](placement.md#3-cabling) |

Checklist: complete

