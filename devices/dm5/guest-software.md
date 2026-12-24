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

### What Flame 9.5.14 does

Read in `bin/flame_IRIX_6.5_64` of Flame 9.5.14 (from `Flame9514.sw`, sha256 `7b8c8bf073919a187538c7f78357f0aa0c13c9fc114470f65e471f590bc98108`) and in the files of the same package. **Established** unless a sentence says otherwise.

- `video::VideoPreviewSupported()` (`0x116750c0`) is the caller of `/usr/gfx/gfxinfo | grep -q DM5`. It returns true at once if the environment variable `DL_VIDEO_PREVIEW_ALWAYS_SUPPORTED` is set. Otherwise it goes by the platform type that `dlGetPlatformType` in `libDLcommon.so` (`0x567800`) derives from the system name and the hardware inventory. The `gfxinfo` command runs for two types: an IP30 with graphics inventory type 21, and an IP35-named system with that graphics type and an item of inventory class 10, type 5 or 7. Type 21 is taken to be VPro (**inferred**). Both types are supported only if the command finds `DM5`. The same IP35 system without such an item is unsupported, as are IP32 and an IP30 with graphics type 15; other platforms are supported without the command.
- When it returns false, `previewDeviceConfig` (`0x1167f880`) registers no preview device and `previewWindowConfig` (`0x1167ffc0`) does nothing, so there is no video preview.
- The Octane2 sample `cfg/octane2/sample/init_video.cfg` ships its `dm5` lines commented out, for example `VideoPreviewDevice 1920x1080@5994i, dm5, 2, 1920, 1080, 5994i, DTVsync`. The `tweak_video_preview_device` script beside it uncomments them when `gfxinfo` output contains `DM5`.
- Flame does not run `dmconf`: neither the program nor the package's other files name it. With a preview device chosen, it loads a saved format combination by name through `XSGIvcLoadVideoFormatCombination` (setmon helper at `0x11675cc0`, `SetmonLoadFormat` at `0x116fe500`). The name is `DL_<channel>_<width>x<height>+dm5_<width>x<height>_<rate>_<sync>`: the UI channel and screen size, then the preview line's size, rate and sync word.
- The DM5 settings therefore have to be in that saved combination; the X module sends nothing to the DM5 if its format selector is 0 ([what the loader reads](#what-the-loader-reads-established-vpro-x-module-and-kernel-driver-read-as-listings)).
- The combinations are made at install time, not by Flame. The `DLvfo` package in the same distribution installs `/usr/discreet/util/INSTALLGFX` (sha256 `618d596750a1728a4ca04edb1e5491924ba8c36d80f68c1ca50eed67d9b3aa4f`), a C shell script its install entry runs on exit. On a system whose `hinv` shows a V12 and whose `gfxinfo` shows a DM5, it selects 1920x1154 and runs `/usr/gfx/dmconf -destination file` to write combinations into `/usr/gfx/ucode/STINGRAY/cmb`, among them `DL_vpro_1920x1154+dm5_<width>x<height>_<rate>_<sync>.cmb` (for example `DL_vpro_1920x1154+dm5_1920x1080_5994i_DTVsync.cmb`; the standard-definition ones also exist for a 1280x1024 screen). That these are the files Flame asks for, with `vpro` as its channel word, is **inferred** from the matching name pattern.

### From the Discreet application notes

The rows are carried from the notes and are **inferred**.

| Item | What the notes say |
|---|---|
| `VideoPreviewDevice` | accepts `dm5`, `gvo`, `hdgvo` and `channel`; `dm5` is "the VPro dual-channel DVI output into the DM5 in the VBOB", output only |
| Flame 9.0 to 9.5.14 on Octane2 | `Video XT-DIGVID, Default, Serial1`, `HiresChannel vpro, 0`, `Sync House`; the DM5 is the graphics-to-video preview, the DM2 the transfer board |
| Detection | not a Video Library or OpenML device; Flame finds it with `gfxinfo` ([above](#what-flame-9514-does)) |
| Without it | the preview output is gone; capture and playback are unaffected |

What a guest model needs for Discreet is therefore: the DCD option card, the control chip answering at 0x77, a saved combination with the DM5 settings under Flame's name, and the genlock lines held
at "reference present" if `Sync House` is configured.
