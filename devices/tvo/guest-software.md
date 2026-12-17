# TVO guest software: what drives the board and how Discreet selects it

## 1. The chain

| Layer | What it does for the TVO | Grade |
|---|---|---|
| Kernel (`kona`, the pipe driver) | nothing: it carries no TVO access and does not detect the option. It moves the display generator's identity word to user space like any other | software expectation (absence; the InfiniteReality repository lists what the driver can reach) |
| Display-generator firmware | detects the option from the identity word and a probe of the chip ids 0x5e-0x60, sets the option mode word, runs the serial controller, configures the breakout box for each loaded format and forwards phase and blank | software expectation A monitor-data request for the first video-output chip resets the serial controller (word `0xa000`) and runs an EDID reader only if the reset succeeded (software expectation, firmware listing). |
| X module (`konal.so`, one of four sibling modules) | adds the option channel (id 0x5e) to the screen record, applies the checker's rules, loads the `HDGVO_*.vfo` formats, sends data-format, phase and command requests | software expectation |
| `ircombine` and the combination files | a combination names the `tvo` (slot 13) or `hdgvo` (slot 14) channel, its source rectangle and the external sync format | software expectation; published (manual page) |
| `setmon` | checks and loads a combination or format: requires external sync for HDGVO, two channels, and the format's sync format | software expectation |
| `gfxinfo` | prints "TVO option detected" | software expectation; published (007-4636-001) |
| `vbob` package (VBOB Execution Environment 1.3 or later) | the flashing tools `vbob_update1` and `vbob_update2` for the breakout box | published (007-4636-001) |
| `irsaudit` | the TVO diagnostic group `-tvo`: boundary scan, VOC register and double-buffer tests, the one-wire record check | software expectation |

### The format record the firmware reads

The TVO's format record is the 383-word load-format payload. The words the nine configuration packets read are word 19
(frame rate times 65536), 20 (fields per frame), 21 (total lines), 22 (total pixels per line), 24 (active pixels per line),
25 (pixel-clock divisor), 275 (the flag that makes the hdgvo channel send the packets), 303 (field 0 line count) and 304
(the next line-count word). Software expectation (display-generator firmware `arm1`, IRIX 6.5.30m, read as a listing; not
re-disassembled in this pass).

The frame-rate comparison constants 3928227, 1964113 and 1571291 are 59.94, 29.97 and 23.976 times 65536, rounded down
(checked by arithmetic). The firmware builds them from base constants in steps: for example `0x3bc000` plus `0x3080`
plus `0x23` gives `0x3bf0a3` = 3928227.

Rules the X module applies to the TVO (read from the module's listing by an earlier pass; the module is not in the registry, so
there is no firmware-registry citation): it refuses a TVO on a first-generation Onyx and on any target whose channel count is not
2; the combination tool needs an external sync source for an hdgvo channel. The display board's channel count is its identity
word bits 18 to 16 plus one: software expectation (a firmware parse); nothing read observes the hardware's channel count.

## 2. Install and selection (what a guest needs)

- The IRIX graphics subsystem for the InfiniteReality pipe (the KONA install) carries every module above; the TVO needs nothing
  more on the host. **Established**: the format files are in `usr/gfx/ucode/KONA/dg4/vfo` (eleven `HDGVO_*.vfo`).
- The VBOB with TOI daughtercard needs its HD GVO firmware, flashed by `vbob_update1` and `vbob_update2` (the `vbob` package 1.3 or later).
  The flash can run through a DM3's LVDS link, which needs the `xtdigvid` package 1.1.1 or later. **Established** (007-4636-001).
- No OpenML or Video Library device is created for the TVO: it is not a transfer device. The published flashing note shows `dmquery`
  listing the DM3 (`xt-digvid`) and `RAD1`, and no TVO entry. **Established** (007-4636-001 p. 2).
- Eleven `HDGVO_*.vfo` format files exist on the 6.5.30 media; the X module and `setmon` name a 625-line file that is not on the
  media: the module's string is `HDGVO_720x576_5994i.vfo`, the media's file is `HDGVO_720x576_50i.vfo`. Whether that load fails is unknown (open question 6).

## 3. How Discreet selects it

Carried from the Discreet application notes; the Discreet programs were not re-read here, so every row is **inferred**.

| Item | What the notes say |
|---|---|
| `VideoPreviewDevice` | accepts `dm5`, `gvo`, `hdgvo` and `channel`. `hdgvo` selects the TVO path; `gvo` the GVO daughterboard; both are output-only and need no Video Library or OpenML device |
| Inferno 6.2.5 samples | on Onyx 3200 and Onyx 350 the `Video` line is `XT-DIGVID` (the DM3) with the DG5-2 TVO as the high-definition graphics preview |
| Combination | the installer builds `<W>x<H>+720x486_30f_hdgvo` (and `+720x576_25f_hdgvo`) combinations only when `HDGVO_720x486_5994i.vfo` exists: an `hdgvo` channel, sync format `640x486_30i` (or `768x576_25i`), external sync, global gamma, colour space `CCIR601_10`, and a source position such as 280+113 at 1280x1024 |
| Detection | Inferno finds its GVO channel by the physical port 0xc6 of the video-control extension's channel records; it has no TVO test of its own in the 4.7.2 reading, so an `hdgvo` preview relies on the combination that names the channel |
| Without the option | the checker rejects the combination ("TVO/HDGVO only works with 2 channel systems", "Onyx does not support TVO/HDGVO option board"); a mismatch disables and re-enables the output |

What a guest needs the model to present, then: a two-channel DG5-2 pipe with identity option type 3 (so `gfxinfo` prints the option line and the
checker accepts an `hdgvo` combination); the serial controller so the firmware's configuration packets complete; and nothing for DMA, interrupts or `hinv`.

## 4. The serial controller initialisation in the pipe firmware

Software expectation, from the pipe controller firmware (registry entry `kona-arm1-6.5.30`, routine at `0x0c00d6fc`): the
routine initialises the serial controller with a pause after every store, in this order: control byte `0x80`, own-address
byte `0x50`, control `0xa0`, clock byte `0x1c` (`0x14` when the controller word is not `0xa000`), control `0x80`, a readback
of the data register whose low byte must be `0x50` or the routine returns -1, then `0x80`, `0x50` and `0xc0`. A stand-in
that answers every byte as acknowledged fails the readback. A monitor-data request for the first video-output chip resets
controller `0xa000` and runs an EDID reader only if the reset succeeded.
