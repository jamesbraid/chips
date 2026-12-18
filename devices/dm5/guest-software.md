# DM5 guest software: what drives the option and how Discreet selects it

## 1. The chain

| Layer | What it does for the DM5 | Grade |
|---|---|---|
| Kernel (VPro driver) | owns the option port's two-wire controller: probes the control chip and the option card at start-up, and carries the X module's two-wire requests (request number 0x6f640021; command 16 writes the chip, 15 reads it). It builds the message framing and, on the option port, first switches the clock part's registers 0 and 5 | software expectation (VPro notes; the framing read again in the VPro page) |
| X module (`odyssey.so`) | on a combination load for a head whose board has the option card, sends the ten loader requests; on input-window changes sends the rectangle; on the blanking control sends the blank request | software expectation |
| `dmconf` | the command-line and Motif tool that picks a VPro format and a DM5 format, writes the combination and loads it; rejects an area not inside the VPro area | software expectation; published (007-4515-001 p. 9) |
| `gfxinfo` | prints the "DM5 attached" lines | software expectation; published (p. 10) |
| VBOB | the box's own firmware and tools (`vbob` package); the box is a separate device the host reaches only by DVI and the two-wire messages | published (007-4515-001, 007-4636-001) |
| Video Library, OpenML | not involved: no node, no transfer, no device in `vlinfo` or `dmquery` | established for the held binaries (no call); the VPro notes found no video path |

### What the loader reads (software expectation, VPro X module and kernel driver, read as listings)

The DM5 loader in the X module reads the combination block at byte offsets `0x1484` (format selector), `0x148c` and `0x1490`
(input rectangle origin), `0x1488`, `0x14a4` to `0x14b8` (six timing words), `0x14bc`, `0x14c0`, `0x14c8` and `0x300`. The
Odyssey board record words are at `+0x1d0` (loader enable) and `+704` (the word that is 4 for "DM5 attached" or a channel number).

The kernel's clock-part prelude (a read of the option card's clock part register 5, then writes of register 0 as 16 and of register 5 with bit 5 cleared, before a
control message to the chip; the presence probe's routing step writes 0x10 or 0x20 and sets or clears bit 5 by channel) runs when the board record word at `+704` is not 4 and is skipped when it is 4, the value the attach-time probe stores for "DM5 attached"; in the skipped case the routine takes a second pair of locks instead
(software expectation: the VPro repository's DM5 page (`devices/display/dm5-option.md` in the odsy repository), which reads `odsy_i2c_cmd` at `0x2914` in full). So for a DM5 found by the attach-time probe the prelude is not run, and for a word of 1 or 3 (a channel of a dual-channel card) it is.

## 2. What a guest needs

- Hardware inventory: nothing for the DM5. `hinv` shows the V12 as an ordinary VPro board; the DCD option is a property of it.
- The VPro board's option card must identify as a dual-channel card, and the control chip must answer the probe, or the X module never sends the requests and `gfxinfo` prints no DM5 line.
- `dmconf` needs the VPro format and the DM5 format; the guide's example is `-vpro format=1920x1154_30f -dm5 format=1080I_5994`.

## 3. How Discreet selects it

Carried from the Discreet application notes; the Discreet programs were not re-read, so every row is **inferred**.

| Item | What the notes say |
|---|---|
| `VideoPreviewDevice` | accepts `dm5`, `gvo`, `hdgvo` and `channel`; `dm5` is "the VPro dual-channel DVI output into the DM5 in the VBOB", output only |
| Flame 9.0 to 9.5.14 on Octane2 | `Video XT-DIGVID, Default, Serial1`, `HiresChannel vpro, 0`, `Sync House`; the DM5 is the graphics-to-video preview, the DM2 the transfer board |
| Detection | not a Video Library or OpenML device, so Discreet's device lists never contain it; it relies on the combination and `dmconf` having been loaded |
| Without it | the preview output is gone; capture and playback are unaffected |

What a guest model needs for Discreet is therefore: the DCD option card, the control chip answering at 0x77, and the genlock lines held
at "reference present" if `Sync House` is configured.
