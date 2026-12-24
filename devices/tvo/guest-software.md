# TVO guest software: what drives the board and how Discreet selects it

## 1. The chain

| Layer | What it does for the TVO | Grade |
|---|---|---|
| Kernel (`kona`, the pipe driver) | nothing: it carries no TVO access and does not detect the option. It moves the display generator's identity word to user space like any other | established (absence; the InfiniteReality repository lists what the driver can reach) |
| Display-generator firmware | detects the option from the identity word and a probe of the chip ids 0x5e-0x60, sets the option mode word, runs the serial controller, configures the breakout box for each loaded format and forwards phase and blank | established; the serial controller's initialisation and the monitor-data request that resets it are in section 4 |
| X module (`konal.so`, one of four sibling modules) | adds the option channel (id 0x5e) to the screen record, applies the checker's rules, loads the `HDGVO_*.vfo` formats, sends data-format, phase and command requests | established |
| `ircombine` and the combination files | a combination names the `tvo` (slot 13) or `hdgvo` (slot 14) channel, its source rectangle and the external sync format | established; published (manual page) |
| `setmon` | checks and loads a combination or format: requires external sync for HDGVO, two channels, and the format's sync format | established |
| `gfxinfo` | prints "TVO option detected" | established; published (007-4636-001) |
| `vbob` package (VBOB Execution Environment 1.3 or later) | the flashing tools `vbob_update1` and `vbob_update2` for the breakout box | published (007-4636-001) |
| `irsaudit` | the TVO diagnostic group `-tvo`: boundary scan, VOC register and double-buffer tests, the one-wire record check | established |

### Which display request does what

A display request is the token 0x1a6 sequence: the request number, the number of payload words that the dispatch table
gives for it, and a checksum word equal to their sum. The table is `DGDispatchTable` at 0x040412c0 in `arm1.u` (IRIX
6.5.30m, file offset 0x41328), one (word count, handler) pair per number. **Established** (the table; the sender's
checksum is read from `kona.so` 0x5341a0 and is **inferred** to be the same in `konal.so`).

| Request | Payload | Handler | What reaches the TVO |
|---|---|---|---|
| 17 | 1 word, ignored | 0x0c008cb0 | option start-up: builds the channel records, then for option type 3 calls `dgMakeTvoFetal` (0x0c009268): option mode word, controller reset |
| 22 | 383 words | 0x0c00a9b0 | format load: pixel mux, and the nine packets on channel 0x5e |
| 11, 13 | 2 words, 1 word | 0x0c0115c0, 0x0c011b44 | phase packet |
| 31, 60 | 2 words, 1 word | 0x0c007088, 0x0c007124 | blank packet |
| 80 | 1 word, channel | 0x0c00d5cc | monitor-data read ([section 4](#4-the-serial-controller-initialisation-in-the-pipe-firmware)) |
| 88 (0x58) | channel, format code, flag | 0x0c00c280 | option mode word and command 0x99 |
| 91, 92 | 42 words, 1 word | 0x0c011d8c, 0x0c011e0c | a host-supplied command (the X module sends [command 0xa1](#the-format-record-the-firmware-reads) before an HD GVO load); its reply |

Request 88 is the data-format request (`DoDGRqstDataFormat`) for every channel, not one of the TVO's own: it stores the
code in the channel record, and for ids 0x5e to 0x60 it also writes the option mode word and sends `03 01 99` and the
byte for codes 3 to 9 (7, 3, 4, 1, 2, 5, 6). **Established.**

Request 83 (`DoDGRqstXServerVideoInit`, 0x0c009648) does not start the TVO. It pulses a reset word only for option type 6,
and rebuilds only those option channels whose table flags have bit 30 set; the TVO's three entries, {id 0x5e, 0x5f or
0x60, type mask 0x7e, type 3, flags 0} at file offset 0x41618, do not. It never calls `dgMakeTvoFetal`. **Established.**

The firmware also runs request 17's handler on itself at start-up (`dgFetal`, called at 0x0c0041a4). **Established.**

### The format record the firmware reads

The TVO's format record is the 383-word load-format payload. The words the nine configuration packets read are word 19
(frame rate times 65536), 20 (fields per frame), 21 (total lines), 22 (total pixels per line), 24 (active pixels per line),
25 (pixel-clock divisor), 275 (the flag that makes the hdgvo channel send the packets), 303 (field 0 line count) and 304
(the next line-count word). **Established** (`dgConfigureHDGVO` 0x0c00caa4 and `dgSendHDGVOFormatInfo` 0x0c00cea4 in
`arm1.u`, IRIX 6.5.30m, record offsets 0x4c, 0x50, 0x54, 0x58, 0x60, 0x4bc and 0x4c0; word 25 and word 275 at the format
loader's 0x0c00b6e8 to 0x0c00b7a0). The sender emits words 22, 24, 21 and 303 in that order.

The whole 383-word layout is in the InfiniteReality repository's [LoadFormat table](https://github.com/jamesbraid/kona/blob/main/devices/dg/README.md#the-loadformat-request-383-words).
The words that matter here, with the firmware's own reads (**established**, `arm1.u` 6.5.30m; the names of words 0, 23
and 303 to 318 are the host reader's, from that table):

| Word | Meaning | Read at |
|---|---|---|
| 0 | channel (video-output chip id) | 0x0c00a9cc, 0x0c00b770 |
| 19 | frame rate x 65536 | 0x0c00cb74 |
| 20 | fields per frame; "two fields" is the value 2 | 0x0c00cf98, tested only for 1125 total lines |
| 21 | total lines per frame | 0x0c00cb34, sent from 0x0c00cef8 |
| 22 | total pixels per line | 0x0c00ceb4 |
| 23 | active lines per frame | no firmware read found in the format loader or the packet routines |
| 24 | active pixels per line | 0x0c00ced8 |
| 275 | nonzero makes channel 0x5e send the nine packets | 0x0c00b77c |
| 303 | field 0's line count | 0x0c00cf28 |
| 304 | the next line-count word, field 1's in the host's field table | 0x0c00cfbc |

Word 275 is not in general a "copies another channel" word: the host sets it by channel kind. For the HD GVO slot
(combination slot 14) the X module sets it to 1 at `konal.so` 0x1465bf0, whatever the channel copies
([the loader's steps](https://github.com/jamesbraid/kona/blob/main/devices/dg/combination-files.md)). **Established.**

That same step first sends a command of its own with display request 91: `03 00 a1 b` on the wire, sent at `konal.so`
0x1465b18 to 0x1465bdc. b is 0x08 for 525 or 625 total lines and 0x80 otherwise, ORed with 3 (low form) or 0x30 (high
form) when `VbobSyncSource` is set: 08 or 0b, 80 or b0. These are the values the DM5 loader sends with the same command.
**Established.**

The frame-rate comparison constants 3928227, 1964113 and 1571291 are 59.94, 29.97 and 23.976 times 65536, rounded down
(checked by arithmetic). The firmware builds them from base constants in steps: for example `0x3bc000` plus `0x3080`
plus `0x23` gives `0x3bf0a3` = 3928227.

Rules the X module applies to the TVO (read from the module's listing; the module is not in the registry, so
there is no firmware-registry citation): it refuses a TVO on a first-generation Onyx and on any target whose channel count is not
2; the combination tool needs an external sync source for an hdgvo channel. The display board's channel count is its identity
word bits 18 to 16 plus one: established (a firmware parse); nothing read observes the hardware's channel count.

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

Established, from the pipe controller firmware (registry entry `kona-arm1-6.5.30`, routine at `0x0c00d6fc`): the
routine initialises the serial controller with a pause after every store, in this order: control byte `0x80`, own-address
byte `0x50`, control `0xa0`, clock byte `0x1c` (`0x14` when the controller word is not `0xa000`), control `0x80`, a readback
of the data register whose low byte must be `0x50` or the routine returns -1, then `0x80`, `0x50` and `0xc0`. A stand-in
that answers every byte as acknowledged fails the readback. A monitor-data request for the first video-output chip resets
controller `0xa000` and runs an EDID reader only if the reset succeeded.

The reset's stores are all 32-bit: control word 0xa001 takes 0x80, 0xa0, 0x80, 0x80 and 0xc0, data word 0xa000 takes
0x50, 0x1c and 0x50, and the readback falls after the third control store. Request 17 reaches it through
`dgMakeTvoFetal` (0x0c00a548), which branches to it at 0x0c00a5ac; the caller overwrites the result at 0x0c00926c, so a
failed readback does not change option start-up. **Established** (`arm1.u`, IRIX 6.5.30m).

The readback returns the own-address byte: the third control store, 0x80, selects the own-address register again after
the clock register was selected with 0xa0. A model therefore needs one register behind the data word for each selection.

### Which controller part

The access pattern is that of the Philips PCF8584, compared with its product specification of 1997 October 21. **Inferred**
for the part; the comparison itself is **established**.

| Firmware | Datasheet |
|---|---|
| reset: 0x80, own address, 0xa0, 0x1c, ..., 0xc0 | Figure 5: 0x80, own address (example 0x55), 0xa0, 0x1c, 0xc1. The firmware's last byte leaves the acknowledge bit clear; its start writes set it |
| data 0x1c, or 0x14 off 0xa000 | clock register: 12 MHz or 6 MHz input, 90 kHz bus |
| 0xc1, 0xc5, 0xc3 | idle, start, stop with serial output enabled |
| 0x40 before the last byte | acknowledge bit clear, so the last byte is refused |
| one discarded data read before received bytes | the dummy read after the address |
| status bit 7 until clear, bit 3 as no acknowledge | PIN, and last received bit |
| probe gives up on status mask 0x16 | bus error, addressed as slave, lost arbitration |

SGI's pipe diagnostic `irsaudit` runs the same reset on the controller at 0x8800 (`i2c_init` 0x10062358) and its error
text reads "PCF8584 initialization error". **Established** for that controller. Nothing read names the part at 0xa000.

### The monitor-data read

Display request 80 (`DoDGRqstQueryMonitorName`, 0x0c00d5cc) with channel 0x5e, on a display board whose family word is 1,
resets controller 0xa000 and calls `read_edid` (0x0c00da20). **Established**, all from `arm1.u` 6.5.30m:

| Step | What the controller sees |
|---|---|
| Probe, six times | control 0xc1, data 0x9a, control 0xc5, status polled until bit 7 clears, control 0xc3. A status with any of mask 0x16 set resets the controller and starts the six again |
| Address | data 0x9b, control 0xc5 |
| Read | one data read discarded, then 128 bytes, each after a status poll (at most 10000 reads); 0x40 to control after byte 126 |
| Stop | control 0xc3 |

So the bus bytes are 0x9a and 0x9b (7-bit address 0x4d), not the usual display-data address 0xa0, and no offset byte is
sent. The reader keeps the data only when bytes 0 to 7 are `00 ff ff ff ff ff ff 00`. The reply is type 0x19, 68 bytes,
17 words: the handler zeroes words 0 and 1; on a good header words 2 to 4 hold data bytes 9, 10 and 11 and word 5 is 0.
The other words are unwritten stack. The request's one data word is the channel number. What answers at 0x4d is
**unknown**; it is neither the command slave 0x77 nor the usual display-data slaves 0x50 and 0x37.

The X server keeps reply word 0 and copies reply bytes 4 to 67 as the monitor's name with `strncpy`
([sender](https://github.com/jamesbraid/kona/blob/main/devices/dg/display-channels.md)). Byte 4 is the start of word 1, which the handler has zeroed, so the name is always
empty and the bytes from the two-wire read never reach a client. **Established** (both ends).
