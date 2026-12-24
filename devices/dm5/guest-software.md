# DM5 guest software: what drives the option and how Discreet selects it

## 1. The chain

| Layer | What it does for the DM5 | Grade |
|---|---|---|
| Kernel (VPro driver) | owns the option port's two-wire controller: probes the control chip and the option card at start-up, and carries the X module's two-wire requests (request number 0x6f640021; command 16 writes the chip, 15 reads it). It builds the message framing and, on the option port, switches the clock part's registers 0 and 5 around a message | established |
| X module (`odyssey.so`) | on a combination load for a head whose board has the option card, sends the ten loader requests; on input-window changes sends the rectangle; on the blanking control sends the blank request | established |
| `dmconf` | the command-line and Motif tool that picks a VPro format and a DM5 format, writes the combination and loads it; rejects an area not inside the VPro area | established; published (007-4515-001 p. 9) |
| `gfxinfo` | prints the "DM5 attached" lines | established; published (p. 10) |
| VBOB | the box's own firmware and tools (`vbob` package); the box is a separate device the host reaches only by DVI and the two-wire messages | published (007-4515-001, 007-4636-001) |
| Video Library, OpenML | not involved: no node, no transfer, no device in `vlinfo` or `dmquery` | established for the held binaries (no call); the VPro notes found no video path |

### What the loader reads (established, VPro X module and kernel driver, read as listings)

The DM5 loader in the X module reads the combination block at byte offsets `0x1484` (format selector), `0x148c` and `0x1490`
(input rectangle origin), `0x1488`, `0x14a4` to `0x14b8` (six timing words), `0x14bc`, `0x14c0`, `0x14c8` and `0x300` ([what each holds](README.md#format-selector-and-the-bytes-taken-from-dmconf)). The
Odyssey board record words are at `+0x1d0` (loader enable) and `+704` (the word that is 4 for "DM5 attached" or a channel number).

The kernel's clock-part steps around a control message run when the board record word at `+704` is not 4. It reads the clock part's register 5, then for a word with bit 1 set (3, channel 1) writes register 0 as 0x20 and register 5 with bit 5 set, and otherwise writes register 0 as 0x10 and register 5 with bit 5 cleared; after the message it writes register 0 as 0x30. A word of 4, which the direct probe stores for "DM5 attached", skips all of this and takes a second pair of locks instead (established: IRIX 6.5.30 `odyssey.a`, `odsy_i2c_cmd` in `odsy_ddc.o` at `0x291c` to `0x2b20` and `0x2c8c`).

## 2. What a guest needs

- Hardware inventory: nothing for the DM5. `hinv` shows the V12 as an ordinary VPro board; the DCD option is a property of it.
- The VPro board's option card must identify as a dual-channel card, and the control chip must answer the probe, or the X module never sends the requests and `gfxinfo` prints no DM5 line.
- `dmconf` needs the VPro format and the DM5 format; the guide's example is `-vpro format=1920x1154_30f -dm5 format=1080I_5994`.

## 3. How Discreet selects it

The table is carried from the Discreet application notes and its rows are **inferred**. The Flame 9.5.14 program (`bin/flame_IRIX_6.5_64`, from `Flame9514.sw`, sha256 `7b8c8bf073919a187538c7f78357f0aa0c13c9fc114470f65e471f590bc98108`) holds the value names `dm5` and `hdgvo` side by side (file offsets `0x4dbe198`, `0x4dbe1a0`) and the command `/usr/gfx/gfxinfo | grep -q DM5` among its video-preview strings (`0x404e8d8`) (**established**). That Flame runs that command to decide whether a DM5 is there, so that with no box it finds none, is **inferred** from the strings; no `dmconf` string is in the program.

| Item | What the notes say |
|---|---|
| `VideoPreviewDevice` | accepts `dm5`, `gvo`, `hdgvo` and `channel`; `dm5` is "the VPro dual-channel DVI output into the DM5 in the VBOB", output only |
| Flame 9.0 to 9.5.14 on Octane2 | `Video XT-DIGVID, Default, Serial1`, `HiresChannel vpro, 0`, `Sync House`; the DM5 is the graphics-to-video preview, the DM2 the transfer board |
| Detection | not a Video Library or OpenML device, so Discreet's device lists never contain it; it relies on the combination and `dmconf` having been loaded |
| Without it | the preview output is gone; capture and playback are unaffected |

What a guest model needs for Discreet is therefore: the DCD option card, the control chip answering at 0x77, and the genlock lines held
at "reference present" if `Sync House` is configured.
