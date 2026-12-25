# What IRIX programs on the MACE video channels

How IRIX 6.5.30 uses the capture side on an O2: buffer layouts, default filters, field geometry, how the channels are
enabled, the camera's identity registers and the pixel fill the hardware leaves to software. The registers are on the
[MACE video page](../mace_video_out/mace-video.md).

Sources are from the 6.5.30 IP32 tree: `mvp.o`, the kernel driver (sha256
`214b4dfbf57dcdc0dd7a71ff45ce79ae5ab09f2243076c6338436d9d684c5431`), and the n32 `mvp.so`, the video library's device
module (sha256 `f27c4fb092655b855155dbd87e4002e021282f9fc6d8167d88e4ea2a5c23ec2c`). Addresses name these two.

## Default pixel packing

- **Established** (`mvp.so` `mvpSetupPathControls` `0x40888c` to `0x4088b0`): a new video path, input or output, has VL packing 22, MACE format 0, linear memory, alpha 255 and interleaved capture. VL packing 22 is `VL_PACKING_ABGR_8` in the shipped `vl/vl.h`, which notes that it is OpenGL RGBA order. So the default is 32-bit RGBA, memory bytes R, G, B, A, with A taken from the alpha registers, in frames: `LINE_WIDTH` 2560 for 640 pixels, `CONFIG` bit 16 set.
- **Established** (`mvp.so` `mvpfromvlpacking` `0x4090c0`, table `0x418be8`): the formats a client can choose, by VL packing name:

| VL packing | MACE format |
|---|---|
| `ABGR_8` (22, the default) | 0, RGBA 32-bit |
| `ARGB_1555` | 1, 16-bit 5551 |
| `YVYU_422_8` | 2, YUV 4:2:2 8-bit |
| `YVYU_422_10` | 3, YUV 4:2:2 10-bit |
| `RGBA_8`, `RGB_8` | 4, ABGR 32-bit |
| `AUYV_4444_8` | 5, YUVA |

## Buffer layouts

- **Established** (`mvp.so` `0x40889c`, `0x409b80`, `0x40e4bc`, `0x4126a0`): a new path is linear. The layout changes
  only when a client sets the VL layout control, whose values linear, graphics and mipmap the library turns into the
  configuration register's memory modes linear, tiled and mipmapped. So IRIX offers all three.
- **Established** (`mvp.so` `mvpMipmapMode` `0x408910`, `0x4124ec` to `0x412624`): for a mipmapped capture the library picks the 512 by 256 or 512 by 128 memory mode from the lines per field, 256 or 128, and refuses any other. Where each level lands is on the [MACE video page](../mace_video_out/mace-video.md#tiled-and-mipmapped-layouts).
- **Established** (the calls to `vlSetControl`): none of `vidtomem` (sha256
  `f2b31eac47d378e7c05c90c5f1e7cc6418545aaacf5ef6ad3bdc230fb78e872d`), `videoout` (sha256
  `ce38840a50136f181dbe703d68e69d2a6ca40eb89b28a91c061ac10eecaeb5b8`) and `vintovout` (sha256
  `fadeb626f69ae71a79daf2c61a61a1ac76c287368459330e915e329f58a49ea6`) sets the layout control, so they capture linear.
- **Unknown**: what other programs ask for. `videopanel` sends whatever control the user touches; `mediarecorder` and
  `moviemaker` do not call `vlSetControl` themselves, and the libraries they use, `dmrecord` and texture demonstration
  programs were not read. Settled by reading those.

## Scalers and filters on by default

The library works out every clip and padding word itself; the kernel copies them to the registers unchanged (**established**, `mvp.o` `mvpreg_syncpath_controls`, `0xbe74` to `0xc560`). The names of the library's fields below are the ones its debug information gives.

- **Established** (`mvp.so` `mvpSetupPathControls` `0x408640`, `mvpUpdateRegs` `0x411fe0`): the filter follows the path's timing code alone. Codes 0 (525 square) and 1 (625 square) write filter mode 2 (NTSC) and 1 (PAL) on input, and the output modes 11/10 and 11/12 (`0x412848` to `0x4128d4`, `0x413438` to `0x4134c4`). Codes 2, 3 (CCIR 601) and 6 (camera) write mode 0, except that a pixel aspect of exactly one half selects mode 3, halving (`0x4128dc` to `0x41293c`).
- **Established** (`mvp.o` `0x47bc`, `0x5edc`; `mvp.so` `0x4087c4`): with no `videotiming` boot variable, composite and S-video start at the square-pixel timing of the standard sensed, so a default analog capture runs through the filter. `videotiming=ntsc` or `pal` selects CCIR 601 timing, and the camera has its own code, 6.
- **Established** (`mvp.so` `0x412974` to `0x412ae4`): the arbitrary scalers are set only when the path is zoomed. A new path is not (`mvpSetTiming` `0x407c84`), so both scale fields are zero.
- The flicker filter `videoout` controls belongs to GBE's screen capture, not to MACE ([screen capture](../gbe/video-capture.md)).

## Horizontal clip, filter count and line width

**Established** (`mvp.so` `mvpSetTiming` `0x407a10` to `0x407cc0`, `mvpCalcMitch` `0x411da0`, `mvpUpdateRegs` `0x412488` to `0x412f18`, timing table `0x41a538`). A new path takes its window from the timing table: a horizontal offset, and a width that is both the filter's output size and the buffer width.

| Timing | Table start | Offset | Width `W` | Lines per field | Widest active image in the table |
|---|---:|---:|---:|---:|---:|
| 525 square (code 0) | 138 | 8 | 640 | 240 | 654 |
| 625 square (code 1) | 144 | 8 | 768 | 288 | 784 |
| O2Cam (code 6) | 140 | 0 | 640 | 240 | 640 |

The register words are then, with `m(n) = 2 * trunc((n / 2) * k + 0.5)` in single precision:

- `filter_count` = `W`. It is the unconverted width, the pixels wanted from the filter, and is written even with the filter off.
- clip `start` = table start + `m(offset)` - 2, and clip `end` = `start` + `m(W)` - 1.
- `LINE_WIDTH` = `W` times the bytes per pixel.

`k` is 1.1 for 525 square and 0.91666668 for 625 square on chip revision 1, and 1.125 and 0.9375 on revision 0. The index is the revision the kernel read from `VHW_CFG` (`mvp.o` `0xa0e4`), which the environment variable `MVP_USEREV` overrides (`mvp.so` `0x411da0` to `0x411e20`). Without the filter `m(n)` is `n`.

| Path (revision 1) | `start` | `end` | `filter_count` | mode | `HCLIP_ODD` and `HCLIP_EVEN` | `LINE_WIDTH`, default RGBA (YUV 4:2:2) |
|---|---:|---:|---:|---:|---|---|
| 525 square | 144 | 847 | 640 | 2 | `0x00000100280d3c90` | 2560 (1280) |
| 625 square | 150 | 853 | 768 | 1 | `0x00000080300d5496` | 3072 (1536) |
| O2Cam | 138 | 777 | 640 | 0 | `0x00000000280c248a` | 2560 (1280) |

So the clip is 704 pixels for both square timings, and 704 times 10/11 and 12/11 are exactly 640 and 768. On revision 0 the clip is 720 (`start` 146 and `end` 865 at 525 lines, 150 and 869 at 625).

**Rounding.** **Established** (`mvp.so` `mvpSetMemoryControl` `0x40b898` to `0x40ba44`): a width a client asks for is cropped, never padded. The library takes width times bytes per pixel, raises it to at least 8, rounds it down to a multiple of 8, divides back, and reports the value as changed. So the step is 4 pixels for 2-byte formats and 2 pixels for 4-byte ones, and a request for 654 gives:

| Format | Width programmed | `LINE_WIDTH` | `filter_count` | clip at 525 lines, revision 1 |
|---|---:|---:|---:|---:|
| 4 bytes per pixel | 654 | 2616 | 654 | 720 (720 times 10/11 is 654.5) |
| 2 bytes per pixel | 652 | 1304 | 652 | 718 (652.7) |

- **Established**: a filtered, unscaled width need not be an exact product. 784 pixels at 625 lines clips 718, which 12/11 turns into 783.3 pixels, one short of `filter_count`.
- **Inferred**: the filter therefore delivers exactly `filter_count` pixels per line, cutting the surplus and filling a fraction of a pixel. The specification allows a count rounded up to the nearest whole and clips a smaller one (page 51). A model should size the line from `filter_count`, not from the clip width.

**With zoom.** **Established** (`mvp.so` `0x40bb64` to `0x40be6c`, `mvpSetScale` `0x407d90`): `filter_count` stays the width before scaling (`F`, kept even), the clip is `m(F)`, and `LINE_WIDTH` comes from the scaled width. The library picks the ratio `r` (scaled size times 256) so that the scaled width is `2 * (floor((r * (F / 2 - 2) + floor(r / 2)) / 256) + 1)`. **Established** ([mace] PDF 50): that is the number of pixels the block scaler produces; the specification's routine works on chroma pairs horizontally. Vertically the same ratio routine works on lines rather than pairs ([below](#vertical-scale-and-lines-per-field)).

So on IRIX the line width equals the output of the last enabled stage times the bytes per pixel.

## Vertical scale and lines per field

What IRIX programs (**established**, `mvp.so`):

- The client's height is halved for interleaved capture, giving the output lines per field, `N`; an odd height leaves one extra line for the odd field (`0x40b920` to `0x40b988`).
- With zoom, the input lines are `L = trunc(N / zoom)`. If `L` exceeds the timing table's maximum it is set to the maximum and `N` recomputed as `trunc(L * zoom + 0.5)` (`0x40bb1c` to `0x40bb58`, `0x40bc3c` to `0x40bcb0`). Without zoom `L = N` and scaling stays off.
- The vertical clip captures `L` lines, `end = start + L - 1` (`0x412c90` to `0x412da8`).
- The ratio is `mvpSetScale(L, N)` (`0x407d90`): `trunc(N / L * 256 + 0.5)` in single precision, then nudged by the rule below. A size pair with no ratio from 1 to 255 is refused (`0x40bdac` to `0x40bde0`). The odd field's ratio is computed for `N` plus the odd line, the even field's for `N` (`0x412980` to `0x412ae4`).

What the chip delivers:

- **Established** ([mace] PDF 50, section 2.3.5.8.2, whose routine the library follows): the hardware generates `N` lines from `L` with ratio `r` when `r/2 + (L - 2) * r + 256 >= 256 N` and `r/2 + (L - 2) * r + 1 <= 256 N`, with `r/2` rounded down. So `N = floor(((L - 2) * r + floor(r / 2)) / 256) + 1`. For example 240 lines at `r` = 128 give 120. The hardware has no output line count register (PDF 57, item 7).
- **Inferred**: the same formula holds for a ratio the routine would not have chosen for that `L`.
- **Established** ([mace] PDF 21, and PDF 57 item 5): the block filter's first coefficient is fixed at half the ratio, for horizontal and vertical scaling alike. So the first output line starts with the first captured line at weight `r / 512` and each later line adds `r / 256` until the weights reach one; PDF 22 table 2 shows 1/4, 1/2, 1/4 for one half.
- **Inferred**: each field starts afresh with that phase, with no offset between odd and even fields beyond their own ratio registers.
- **Unknown**: the weighting of a last output line that the input does not fill, and the rounding of the averaged pixel values. Searched [mace] PDF 21-22 and 48-50.

## The output filter

- **Established** (`mvp.so` `mvpUpdateRegs` `0x412fc8` to `0x4138f8`): a square-pixel output timing turns the filter on, NTSC 11/10 at 525 lines and PAL 11/12 at 625 ([mace] page 51, table 20). CCIR 601 timings leave it off. `filter_count` is the pixels sent after filtering, `m(W)` in the formula above, and the DMA reads the unconverted width `W`.
- The default words, the same for both fields, are:

| Timing | `filter_count` | `HPAD` pixel-pair fields: EAV to SAV, EAV to EAV, EAV to image | `HPAD_ODD` and `HPAD_EVEN` | `FIELD_SIZE` width and lines |
|---|---:|---|---|---|
| 525 square | 704 | 67, 428, 72 | `0x000002b00486b043` | 2560 bytes, 240 |
| 625 square | 704 | 70, 431, 75 | `0x000001b004b6bc46` | 3072 bytes, 288 |

- The image starts 8 pixels into the 720-pixel active line, so 704 pixels sit centred and the hardware pads the rest black.
- **Established** ([mace] pages 14 and 21, table 1 on page 51): the specification documents the filter as a Mitchell filter with these fixed horizontal ratios. It changes the pixels per line, not the number of lines.
- **Unknown**: the number of taps, the coefficients, the phase and the treatment of the line ends. The specification's text has none (searched for Mitchell, tap, coefficient and polyphase), and neither Linux nor NetBSD nor OpenBSD has a MACE video driver.

## First line and field parity

The timing table `mvpTimingTable` (`mvp.so` `0x41a538`, 20 records of 38 bytes, indexed by timing code) gives, for each field, a start-of-field count, a start line and an active line count.

| Timing code | Start-of-field count odd, even | Table start line odd, even | Active lines | Source |
|---:|---|---|---:|---|
| 0 | 3, 2 | 17, 17 | 243 | composite or S-video, 525 lines |
| 1 | 2, 2 | 22, 23 | 288 | composite or S-video, 625 lines |
| 6 | 3, 2 | 17, 17 | 243 | O2Cam |

- **Established** (`mvp.so` `0x412494` to `0x4124d4`, `0x412c60` to `0x412da8`): the configuration register's start-of-field count is the larger of the two, and each field's vertical clip starts at table start + its own count - that larger count. The end line is the start + the buffer's lines - 1, and the black-fill boundary equals the start. So the even field of code 0 or 6 starts at line 16.
- The default `VCLIP_ODD` and `VCLIP_EVEN` are `0x10004411` and `0x0ff04010` at 525 lines (240 lines, both sources), and `0x13505816` and `0x13605c17` at 625. The 625 pair is what the kernel's own reset-time words hold; the kernel's 525 words take 243 lines.
- **Inferred**: both inputs deliver two fields, the odd and even columns taking the field that the D1 field ID bit in the control codes names.
- **Unknown**: which field leads a frame by default, whether the O2Cam alternates parity, and which value of the D1 field ID is the odd field on input. The route for the first two is the handler of the dominant-field control in `mvp.so` and the camera's interlace control. The specification gives 0 for odd in the frame counter's field bit ([mace] table 25) and in the output next descriptor's field bit (table 13), but states no input polarity; that needs a D1 standard or a capture of a known field.

## Enable bits and the other configuration fields

The specification asks for a channel to be held in reset while other fields change. IRIX does not always do that.

- **Established** (`mvp.o` `0xb7b8`, `0xb8a4`): the initialiser stores each configuration word, enables included, in
  one store.
- **Established** (`mvp.o` `mvpreg_syncpath_controls`, `0xc1e8` to `0xc200`): at stream setup the input path's word,
  which carries both enable bits, is stored whole. Only when the routine is in its setup mode and the clip registers
  changed does it first store the new word with the two enables clear (`0xc480` to `0xc4ac`).

The output path has a similar branch (`0xc3f0` to `0xc420`) that in some cases first stores the word with its enables
clear; its conditions were not fully decoded.

So a model must accept a store that sets an enable bit together with other changed fields.

## Next descriptor and its flag byte

- **Established** (`mvp.o` `mvptransfer_start_dma`, `0x690` and `0x70c`;
  [readings](../mace/readings/IP32-mvp.o.md)): for a video channel the driver writes the next-descriptor register as the
  physical address of a 64-byte block ORed with a flag byte from the path (`+1139` or `+1140`). It returns an error for
  a flag of `0xff` (`0x5cc`).
- **Established** (`mvp.o` `mvptransfer_setup_controls`, `0x3968` to `0x39a8` and `0x3a94` to `0x3aa0`): for
  input capture type 0 (interleaved, [below](#path-bytes-in-this-mode)) `+1139` is 6 and `+1140` is 7, which in the register's bits ([mace] table 12) are a valid
  descriptor for the next odd and the next even field. With the driver variable `mvpcapture_any` set, both are 4,
  either field (`0x397c`, `0x3980`).

## The second field of an interleaved capture

`mvp.o` puts both fields of a frame in one buffer: the buffer's descriptor is queued once with one field's select and
line offset, and at the next VSYNC interrupt again with the other. Which field it believes it is on comes from the
media stream counter (MSC) in the timer block, not from any channel register. Addresses below are in `mvp.o` unless
another file is named.

### The counter it reads

- **Established** (`mvp.o` `mvptransfer_getustmsc`, `0x18cc` to `0x193c`; `a3_dd.o`, the audio driver, sha256
  `d78116d803856ce6f151ea25ce7762fb384911b242ef000dfcb6df1fb6e1ef60`, `a3_get_rb_mscust`, `0x2fc0` to `0x302c`): both
  drivers read the channel's timer doubleword and take bits 63:32 as the MSC and bits 31:0 as UST.
- **Inferred**: the hardware returns that order. The [timer page](../mace_timer/README.md) has UST in bits 63:32, from
  [mace] table 25 (page 56) and section 7.2.1 (page 148), which says so twice. The same section also puts the MSC at
  offset `0x20` and UST at `0x24`, the reverse of table 75 and, on a big-endian link, what the drivers do. A read of a
  running pair on an O2 would settle it.

### The branches

The handler (`mvptransfer_interrupt`, `0x250c`) reads the channel status on entry, then the pair. "Parity" is MSC bit 0.
The dominant field is path byte `+2986`, 0 for odd. A "gap" is an MSC that is not exactly one more than at the previous
interrupt; it is tested from state 5 upward (`0x2634`, `0x2658`).

| Condition | Address | Action |
|---|---|---|
| Gap, status bit 2 (done) set | `0x2688`, `0x2b2c` | MSC is replaced by the previous one plus the UST difference divided by the path's period word `+1480` (`0x36c0`, `0x3790`), at least 1; gap flagged (`0x26a0`) |
| MSC unchanged, done clear | `0x2694`, `0x2b84` | previous MSC plus 2; gap flagged |
| Other gap, done clear | `0x269c` | MSC kept; gap flagged |
| Status bit 1 (VSYNC) set | `0x2708`, `0x2b1c` | dispatch on the state byte `+1127` |
| State 4, first VSYNC | `0x2c8c` | state 7 |
| State 7, parity equals `+2986` | `0x2d48` | wait |
| State 7, parity differs | `0x2e5c`, `0x2dec` | take a buffer and call `mvptransfer_startup` (`0x2310`): queue it for field `1 - parity` (`0x233c`), set `CONTROL` (`0x2384`), queue it again for field `parity` (`0x23c0`), state 8 |
| State 8, done clear | `0x308c`, `0x309c` | no descriptor; state 13 |
| State 8, done set | `0x3328` to `0x3354`, `0x3524` | counted as an error; state 11, which joins state 13 at the next VSYNC |
| State 13, parity differs from `+2986` | `0x2be0`, `0x3028` | take the next buffer (`0x304c`), remember it in `+1532` (`0x35d0`), queue it for field `1 - parity` |
| State 13, parity equals `+2986`, no gap | `0x3028` to `0x3040`, `0x32c8` to `0x3300` | **queue the buffer in `+1532` again for field `1 - parity`** and clear `+1532` |
| State 13, parity equals `+2986`, gap, input path | `0x3038`, `0x303c` | take the next buffer instead |

- **Established**: the reuse needs all of parity equal to `+2986`, no gap, `+1133` not zero (`0x32c8`) and `+1532` not
  zero (`0x32d8`).
- **Established** (`mvptransfer_sendbuff`, `0x16ec` to `0x172c`): a buffer goes back to the client at a VSYNC whose
  parity equals `+2986`, or at any gap. So a gap at every VSYNC returns each buffer with one field, as complete.
- **Established** (`0x2ed4`, `0x2f68`): in state 13 a VSYNC without the done bit is counted as an error
  (`mvptransfer_too_many_errors`, `0x34`). Bit 0 (DMA active) is not tested on the input path; the tests are in the
  stop state (`0x28c0`) and the output path's state 6 (`0x2e0c`).
- **Established** (`0x35a8`, `0x365c`, when path word `+1172` is zero, as it is here): after queuing in state 13 it
  reads the next descriptor register back and counts a clear valid bit as an error.

### Path bytes in this mode

**Established** (`mvptransfer_setup_controls`, `0x3968` to `0x39a8`, `0x3a94` to `0x3aa0`) for the input path with
capture type byte `+2985` of 0 and `mvpcapture_any` clear: `+1133` = 1 (a buffer takes a second field), `+1134` = 0,
`+1139` = 6 (odd), `+1140` = 7 (even), `+1143` = 2.

**Inferred**: `+2985` of 0 is interleaved capture. It is the only input type that puts an odd and an even field in one
buffer.

**Inferred**, from the first descriptor a 6.5.30 `vidtomem` capture writes (field select odd, offset `0xb40`, then even,
offset 0): `+2986` is 0, so odd is dominant, and `+2993`, the field written at offset 0 (`0x61c` to `0x630`), is 1.

### The sequence it expects

**Inferred**, from the branches above, with status bit 10 (sync present) set and the MSC rising by one per field:

| VSYNC | MSC bit 0 | Done bit | Driver queues | Field that takes it | Buffer returned |
|---|---|---|---|---|---|
| first | either | ignored | nothing | | |
| S, the first after it with bit 0 set | 1 | ignored | buffer 0 odd, then buffer 0 even | S+1, S+2 | |
| S+1 | 0 | clear | nothing | | |
| S+2 | 1 | set (field S+1) | buffer 1 odd | S+3 | |
| S+3 | 0 | set (field S+2) | buffer 1 even | S+4 | buffer 0 |

It then repeats from S+2.

- **Inferred**: a descriptor queued by the handler at the VSYNC of field N is meant for field N+1, and MSC bit 0 at
  that interrupt is field N's ID (0 odd). Done clear at S+1 is what rules out the first descriptor landing in field S.
- **Inferred**: the first descriptor is copied out of the register when `CONTROL` enables DMA, or the second one
  overwrites it before any field starts. The specification describes only the copy at the end of a field (pages 34 and
  44). A trace of the valid bit across the enable on an O2 would settle it.
- **Unknown**: whether the silicon's MSC bit 0 names the field that just started or the one that just ended; table 25
  says only that it is a field ID updated at the end of a field. The same hardware read would settle it.

## Camera version and size registers

- **Established** (`mvp.o`, [detection](../../platforms/ip32/media-modules.md#module-chips-and-how-irix-identifies-them)):
  the probe reads camera register `0x0e` and tests nothing about the value.
- **Established** (`mvp.so` strings and `0x40af6c`): the library offers controls named for the camera's vendor id,
  version, width, height and rate, and reads a camera register only when a client asks for a control's value.
- **Inferred**: `videopanel` can show them, as it reads the device's controls generically.
- **Unknown**: any value IRIX accepts or expects. No program among `vidtomem`, `videoout`, `vintovout`, `videopanel`,
  `mediarecorder` and `moviemaker` names the camera. The `0x10` that the Indy's VINO diagnostic expects is for the
  camera on that machine, not evidence for the O2Cam.

## Alpha and the ends of lines

- **Established** (`mvp.o` `0xb790`, `0xb798`, `0xc180`, `0xc1dc`; `mvp.so` `0x408894`): both alpha registers get `0xff`
  at initialisation, a stream's setup rewrites them from the path, and the library's default for that value is 255.
- **Established** ([mace] section 2.3.5.9): the register supplies the alpha byte of RGBA input pixels.
- **Unknown**: whether ABGR (format 4) takes it. Section 2.1.4.3.1 lists 32-bit RGBA and ABGR together, which suggests
  it does, but 2.3.5.9 names only an RGBA format. How an 8-bit value becomes the one alpha bit of the 16-bit 5551
  format is also unknown ([pixel format 1](../mace_video_out/mace-video.md#pixel-format-1-bit-layout-and-alpha)).
- **Established** (`mvp.so` `0x40b6c4` to `0x40b6d8`, `0x40e538` to `0x40e544`, `0x412f54` to `0x412f6c`): the
  `VL_MVP_ALPHA` value is stored as one byte and written to the register unchanged, whatever the packing.
- **Unknown**: the alpha byte of a captured YUVA pixel. The specification's input conversion figure predates the
  format and no software read depends on it. A later specification would settle it; until then a
  model has to choose the value itself.
- **Unknown**: the chroma at the two ends of a line. The specification interpolates a missing sample as the average of
  its two horizontal neighbours and filters output chroma over three, and gives no rule where one neighbour is absent.
  None of the software read gives one either. A model that up-samples has to choose; the QEMU model does not
  up-sample, since it takes packed 4:2:2 samples as captured. A later specification revision, or a captured line with
  known end samples, would settle it.
