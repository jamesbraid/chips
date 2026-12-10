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

## 2. What a guest needs

- Hardware inventory: nothing for the DM5. `hinv` shows the V12 as an ordinary VPro board; the DCD option is a property of it.
- The VPro board's option card must identify as a dual-channel card, and the control chip must answer the probe, or the X module never sends the requests and `gfxinfo` prints no DM5 line.
- `dmconf` needs the VPro format and the DM5 format; the guide's example is `-vpro format=1920x1154_30f -dm5 format=1080I_5994`.

## 3. How Discreet selects it

Carried from the stonewire repository's notes; the Discreet programs were not re-read, so every row is **inferred**.

| Item | What the notes say |
|---|---|
| `VideoPreviewDevice` | accepts `dm5`, `gvo`, `hdgvo` and `channel`; `dm5` is "the VPro dual-channel DVI output into the DM5 in the VBOB", output only |
| Flame 9.0 to 9.5.14 on Octane2 | `Video XT-DIGVID, Default, Serial1`, `HiresChannel vpro, 0`, `Sync House`; the DM5 is the graphics-to-video preview, the DM2 the transfer board |
| Detection | not a Video Library or OpenML device, so Discreet's device lists never contain it; it relies on the combination and `dmconf` having been loaded |
| Without it | the preview output is gone; capture and playback are unaffected |

What a guest model needs for Discreet is therefore: the DCD option card, the control chip answering at 0x77, and the genlock lines held
at "reference present" if `Sync House` is configured.
