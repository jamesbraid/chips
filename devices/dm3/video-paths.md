# DM3 video paths: input, output, timing, formats, genlock, stamps

Status: **first full pass, not independently reviewed.** Grades and sources are defined in the [README](README.md);
tags G3, G2, K35, K30 and L are the ones defined there. Register names are those of
[registers.toml](registers.toml). Where the page says "the library", it means `libdigvid.so` (L), the user-space
module that programs the board for every client (Discreet's video layer, `mlquery`, the diagnostics).

The page describes what software constrains. The video data path inside the FPGAs is **unknown** as hardware
behaviour: no shipped code reads a picture back, and the FPGA images are bitstreams whose function is named only by
their file names and the registers the library programs.

## 1. Block structure and data flow

Established (G3 p. 6 and Figure 1-2; G2 p. 6 and Figure 1-2, which draw the same blocks):

```
host memory <-> XIO bus <-> XG ASIC <-> GIF FPGA <-> local data bus (reaches every other FPGA)

capture:  LVDS-B receive -> CLINK -> VIF -> IXCC -> packer   -> GIF input DMA  (pipe 1) -> host memory
playback: host memory -> GIF output DMA (pipe 0) -> unpacker -> OXCC -> HDOC -> CLINK -> LVDS-A transmit
```

The packer and unpacker names follow the library's use: the **packer** formats captured video into host memory words
and the **unpacker** takes host memory words back to components (established from the file names
`packer_*` and `unpacker_*` and from which pipe the library programs with which block, section 5). The guide draws the
packer on the input side and the unpacker on the output side (G3 Figure 1-2). The order of the stages between the LVDS link
and the DMA engines is as drawn in G3 Figure 1-2 and G2 Figure 1-2; the stage order is established as drawn, not as measured.

- The XG ASIC is the Crosstalk interface; it presents the 16 MiB window of [README](README.md) section 3 and an internal
  100 MHz bus. The same 100 MHz bus is used by the HD I/O board and InfiniteReality (G3 p. 6).
- The GIF FPGA holds the two DMA engines (input and output), the local-bus controller and the PIO unit that reaches
  the other seven FPGAs: packer, unpacker, VIF, HDOC, input and output colour converters (IXCC, OXCC), and CLINK
  (G2 p. 7).
- Two pipes, one per direction. The driver numbers them: **pipe 0 is the output (video-out) pipe, pipe 1 the input
  pipe**; pipe 1's interrupt is "video 0", pipe 0's is "video 1" ([interrupts.md](interrupts.md)).
  Established (K35 and K30 handler assignment, the library's `pipe` path parameter, the driver's "in" and
  "out" labels).

## 2. Paths and jacks

Established (G3 pp. 25 to 27, Table 4-1): the controls are of two kinds. **Path controls** set up a
memory-to-video or video-to-memory transfer; **jack controls** adjust a jack without a transfer. The library's six
path indices (established, L; the names are the library's):

| Index | Path | Direction | Pipe |
|---|---|---|---|
| 0 | HD serial input | input | 1 |
| 1 | HD serial output | output | 0 |
| 2 | HD graphics input | input | 1 |
| 3 | SD serial input | input | 1 |
| 4 | SD serial output | output | 0 |
| 5 | SD graphics input | input | 1 |

The "graphics inputs" take video from the graphics side of the host instead of a serial jack; the library skips the
input-signal check for them (section 7). Jack controls (G3 p. 27): on each input jack `XTDIGVID_LOOPBACK`; on each
output jack the genlock source timing and type, `XTDIGVID_EE_MODE`, and horizontal and vertical phase. Only one input
path and one output path may be open at once (G3 p. 71).

Opening a path (the library's `xhdOpenPath`): open the board node and the pipe node `<n>p<pipe>`, set pipe
ownership with ioctl `0x68647616` twice (set then clear), read the board's identity record (`0x6864760f`), create the
FIFO, flush events (`0x68647607`), set the pipe's event mask to `0x200` (`0x68647606`), start the event thread. When
the path is an input and the output pipe is idle it also stores 1 then 0 to the CLINK UART reset word (register
`clink_uart_reset`). Established (L; `xhdInit` does the same pulse).

## 3. The LVDS links and the breakout box

Established (G3 pp. 2, 6, 9 to 12; G2 p. 6):

- The board has two LVDS connectors and two LEDs, A and B. The LVDS A cable (black with white connectors) carries
  the output ("LVDS-A (Tx)") and the **genlock and field-start LVDS input** (Figure 1-2: "Genlock and Fstart LVDS
  In" is on the A side). The LVDS B cable (black with black connectors) carries the input ("LVDS-B (Rx)").
- The links run at seven times the video link rate: 189 MHz for the 27 MHz link rate and 519.75 MHz for the 74.25 MHz
  link rate. Pixel clocks go up to 74.25 MHz. The board supports HD, SD and serial digital transport interface
  (SDTI) formats.
- All SDI, analogue and genlock connectors are on the video breakout box (VBOB). Each HD or SD genlock-in connector
  that is not looped needs a 75 ohm terminator (G3 p. 11).
- Cabling note: the DM3 guide's section of precautions for rack systems says only to secure the cables to the rack
  sides and to keep doors closed (G3 p. 12).

The control channel on these cables, a 24-byte message in each direction, is in [vbob.md](vbob.md). With no VBOB at
all the library can run the CLINK pattern generator as an on-board clock: when the environment variable
`_XTDIGVID_NO_VBOB_SUPPORT` is set it writes `clink_pgen_lo` = `0xc3f7` and `clink_pgen_hi` = 37 and prints
`Configuring Clink to generate on-board 50Mhz clock` (established, L `xhdInit`). The value is a divider
pair; its meaning is **inferred** from the message.

## 4. Timings

G3 Table 1-1 lists the timings the DM3 supports, and the library carries one row per timing in a 30-row table of 88
bytes (L `.data`; member names from the debug build). The library maps an ML timing number to a row by
`mlToVlTiming`; a wire timing code from the VBOB maps back by `vbobToMLtiming` ([vbob.md](vbob.md)). Established for the rows; the period columns are arithmetic on them.

| ML | Name (G3 Table 1-1) | i/p | Total samples per line | Active width | Lines per frame | Pixel clock MHz | Frame Hz | Field ms |
|---|---|---|---|---|---|---|---|---|
| 2 | ML_TIMING_525 (720 x 487) | i | 858 | 720 | 525 | 13.5 luma | 29.970 | 16.683 |
| 3 | ML_TIMING_625 (720 x 576) | i | 864 | 720 | 625 | 13.5 luma | 25.000 | 20.000 |
| 9 | 1125_1920x1080_60i | i | 2200 | 1920 | 1125 | 74.25 | 30.000 | 16.667 |
| 10 | 1125_1920x1080_5994i | i | 2200 | 1920 | 1125 | 74.25/1.001 | 29.970 | 16.683 |
| 11 | 1125_1920x1080_50i | i | 2640 | 1920 | 1125 | 74.25 | 25.000 | 20.000 |
| 12 | 1125_1920x1080_30p (in the library only) | p | 2200 | 1920 | 1125 | 74.25 | 30.000 | 33.333 |
| 13 | 1125_1920x1080_2997p (library only) | p | 2200 | 1920 | 1125 | 74.25/1.001 | 29.970 | 33.367 |
| 14 | 1125_1920x1080_25p | p | 2640 | 1920 | 1125 | 74.25 | 25.000 | 40.000 |
| 15 | 1125_1920x1080_24p | p | 2750 | 1920 | 1125 | 74.25 | 24.000 | 41.667 |
| 16 | 1125_1920x1080_2398p | p | 2750 | 1920 | 1125 | 74.25/1.001 | 23.976 | 41.708 |
| 17 | 1125_1920x1080_24PsF | PsF | 2750 | 1920 | 1125 | 74.25 | 24.000 | 20.833 |
| 18 | 1125_1920x1080_2398PsF | PsF | 2750 | 1920 | 1125 | 74.25/1.001 | 23.976 | 20.854 |
| 21 | 1125_1920x1080_25PsF | PsF | 2640 | 1920 | 1125 | 74.25 | 25.000 | 20.000 |
| 25 | 1125_1920x1035_5994i | i | 2200 | 1920 | 1125 | 74.25/1.001 | 29.970 | 16.683 |
| 26 | 750_1280x720_60p | p | 1650 | 1280 | 750 | 74.25 | 60.000 | 16.667 |
| 27 | 750_1280x720_5994p | p | 1650 | 1280 | 750 | 74.25/1.001 | 59.940 | 16.683 |

Notes (established unless marked):

- G3 Table 1-1 omits ML 12 and 13; the library has rows for them. The guide groups 1920x1035 as `5994i` only.
- Periods are samples per line times lines per frame divided by the clock. The 525 and 625 rows' table `sampling_rate`
  is 27.0, the multiplexed Y/C rate; the luma clock is half of it (**inferred**). The frame period of ML 2 is 33.3667 ms.
- The 24PsF, 2398PsF and 25PsF rows are interlaced-style rows with two fields of 540 lines; a PsF frame is two fields
  of the same instant (G3 p. 4). The library's `frame_rate` member for the 25PsF row says 24.0 while its counts give
  25.0 Hz.
- The VBOB does not distinguish 25PsF from 50i: input timing 25PsF is detected as 50i; with output and genlock source
  both 25PsF, or output 50i and genlock source 25PsF, the detected genlock signal is 50i (G3 p. 72).
- A custom format: control `XTDIGVID_CUSTOM_VIDEO_FORMAT_INT32_ARRAY` carries twelve values (temporal sampling, width,
  height, lines per frame, samples per line, F-zero and F-one lines, V-zero and V-one of each field, sampling rate
  code 7418 or 7425). The library takes the row of ML 10 and replaces its members through ioctl `0x6864761f`.
  Established (L, `ml_xtdigvid.h` names).
- A change from SD to HD timing, a change of packing, or a change of colour space at the start of a transfer "may
  take several seconds to take effect" (G3 pp. 47, 52, 54). Reason **unknown**; it is consistent with the library
  reloading FPGA images (section 5).

Per-timing formulas the library programs:

| Register | Value | Notes |
|---|---|---|
| `hdoc_format` (`0x802014`) | `(lines_per_frame - 1) << 12 \| (samples_per_line - 1)` masked 23 bits | 1125 and 2200 for 1080 5994i |
| `vif_lines_per_frame` (`0x801894`) | `lines_per_frame - 1` | 1124 for the 1125-line rows |
| `hdoc_xcc_rden` | `(active_width + 41) & 0xfff \| 0x29000` | |
| `hdoc_trs_hblank` | `(active_width + (sd ? 4 : 8)) << 12 \| (sd ? 2 : 4)` | `sd` = the ML 2 and 3 rows |
| `hdoc_data_rden` | `(active_width + (sd ? 1 : 2)) \| (sd ? 0x1000 : 0x2000)` | |
| `hdoc_line_regs` | active-video and blanking line windows per field, two 11-bit numbers per register | formulas in registers.md |
| `hdoc_resync`, `hdoc_resync_wndw` | a sample and a line position, read at initialisation and rewritten | |

All **established** (L `xhdCommitPathControls`, `xhdProgramHdocResyncRegs`). The hardware meaning of the
fields is **unknown**; a model that does not execute the video can accept the stores.

## 5. Pixel packings and how one is chosen

There is no register that says "this is the pixel format". The format is the pair of FPGA images the host loads
behind the GIF: one packer image (video in to memory) and one unpacker image (memory to video out), chosen by name
([firmware-load.md](firmware-load.md) section 5). Every packer and unpacker image has the same size, so the choice
is not visible in size. The only registers the library writes that follow the format are `oxcc_prog_pack8` (1 when
the component size is 8 bits) and the colour converter coefficients (section 6). Established (L).

G3 Table 1-2 lists the supported combinations of `ML_IMAGE_PACKING` and `ML_IMAGE_SAMPLING`; the library names the
image from a 15-row packing table and a 4-column sampling table:

| Library packing constant | ML packing | 4:2:2 | 4:2:2:4 | 4:4:4 | 4:4:4:4 |
|---|---|---|---|---|---|
| `0x1001b108` | `ML_PACKING_8` | `422_8` | | `444_8` | `4444_8` |
| `0x100e4108` | `ML_PACKING_8_R` (reversed) | | | `444_8_r` | `4444_8_r` |
| `0x10093108` | `ML_PACKING_8_3214` | `422_8_3214` | | | |
| `0x1001b10a` | `ML_PACKING_10` | `422_10` | | | |
| `0x1009310a` | `ML_PACKING_10_3214` | `422_10_3214` | | | |
| `0x2111b10a` | `ML_PACKING_10in16L` | `422_10in16l` | | `444_10in16l` | |
| `0x2119310a` | `ML_PACKING_10in16L_3214` | `422_10in16l_3214` | | | |
| `0x2121b10a` | `ML_PACKING_10in16R` | `422_10in16r` | | `444_10in16r` | |
| `0x2129310a` | `ML_PACKING_10in16R_3214` | `422_10in16r_3214` | | | |
| `0x2111b20c` | `ML_PACKING_S12in16L` | | | `444_12in16l` | |
| `0x2121b20c` | `ML_PACKING_S12in16R` | | | `444_12in16r` | |
| `0x4001b001` | `ML_PACKING_10_10_10_2` | | `4224_10_10_10_2` | `4444_10_10_10_2` | `4444_10_10_10_2` |
| `0x400e4001` | `ML_PACKING_10_10_10_2_R` | | | `4444_10_10_10_2_r` | `4444_10_10_10_2_r` |
| `0x40093001` | `ML_PACKING_10_10_10_2_3214` | | `4224_10_10_10_2_3214` | | |
| `0x1001b20c` | (no ML name; library only) | | | | `4444_12` |

Sampling codes: `0x4220` 4:2:2, `0x4224` 4:2:2:4, `0x4440` 4:4:4, `0x4444` 4:4:4:4 (established, L). The
image files are `packer_<name>.xla.mcs` and `unpacker_<name>.xla.mcs`; there are 21 names and so 21 files of each
kind. The guide's Table 1-2 has no `4444_12` row.

Bit layouts, established where the DM2 guide draws them (G2 Appendix C; the DM3 guide gives none). Convention:
bytes ascend in memory left to right; most significant bit first; a `p` bit is padding a reader may treat as a copy of
the component's top bits.

| Format | Bytes | Memory order |
|---|---|---|
| 444 8 natural | 3 per pixel | R (or Cr), G (or Y), B (or Cb) |
| 444 8 reversed | 3 | B (Cb), G (Y), R (Cr) |
| 4444 8 | 4 | R, G, B, A |
| 4444 10_10_10_2 natural | 4, one big-endian word | R bits 31:22, G 21:12, B 11:2, A 1:0 |
| 4444 10_10_10_2 reversed | 4, one big-endian word | A 31:30, B 29:20, G 19:10, R 9:0 |
| 4224 10_10_10_2 | 8 per 2 pixels, two words | word 0 Cb 31:22, Y 21:12, A 11:2, 0; word 1 Cr, Y, A, 0 (the Cb-then-Cr order is **inferred**) |
| 422 8 | 4 per 2 pixels | Cb, Y, Cr, Y |
| 422 10 packed | 5 per 2 pixels | four 10-bit samples back to back |
| 422 10in16 left / right | 8 per 2 pixels | four 16-bit words, sample in bits 15:6 (left) or 9:0 (right) (**inferred** for the natural order) |
| 444 S12in16 | 6 per pixel | three 16-bit words, signed 12-bit samples (the signed range and the right-variant padding are **unknown**) |

No shipped code reads a pixel back, so how the packer treats alpha, padding and the 3214 variants beyond the names is
**unknown**.

## 6. Colour spaces, converters and lookup tables

Established (G3 pp. 53 to 56):

- Three colour models are supported: SMPTE 240M, ITU-R BT.709 and ITU-R BT.601. Within a model there are four colour
  spaces: YCrCb (headroom range), YUV (full range), RGB_H (headroom), RGB_F (full range). Memory buffers may use all
  twelve; the **video paths** support only YCrCb and RGB_H. Conversion happens within a model when memory and video
  colour spaces differ; conversion between models is not supported.
- Blanking output follows the colour space on an output path: YCrCb gives Y = 64, Cr/Cb = 512, A = 64; RGB_H gives
  R = G = B = A = 64 (10-bit codes, SMPTE 274M).
- Three lookup tables, one per component, each 8192 entries of 13 bits (`XTDIGVID_LUT_FULL_SIZE` = 8192, controls
  `XTDIGVID_LUT_YG`, `_UB`, `_VR`). If the application programs no LUT the output LUT passes through and the input LUT
  rounds and offsets.
- The chain on capture is: colour-difference interpolator (4:2:2 to 4:4:4), 3x3 matrix with offsets, optional LUT,
  packer, DMA (G3 Figure 4-3).

Established (L `xhdCommitPathControls`, `xhdLUTDownload`, `xhdLUTCompute`), for the images the library
loads (`ixcc.mcs`, `oxcc.mcs`; the library is built with a programmable colour converter):

- Matrix and filter: ten coefficients per direction from a table of 14-word rows (one row per format id; words 0 to 8
  are a 3x3 matrix, word 9 a scale, words 10 to 13 four offsets), each written as a low 16 bits, a bit 16 and an
  index, in that order (`ixcc_prog_coeflo`, `_coefhi`, `_coefind`; the index is the latch, **inferred**). Matrix word
  `i` goes to index `16 + i/3 + 4*(i%3)`, word 9 to index 28; seven filter taps (`0x285, -200, 0x68, -59, 0x21, -17, 6`)
  go to indices 0 to 6.
- Offsets: written split into a low 16 bits and a bit 16 for the output converter, whole for the input converter.
- LUT download, per component: control `8`; control `2`, `4` or `1` for component 0, 1, 2; 8192 stores of the 32-bit
  entry to the data register; control `0`. The data register is **inferred** to auto-increment, because the diagnostic stores runs of values to one address ([questions.md](questions.md) D6); the 8192 stores carry no index.
- `XTDIGVID_XCC_FILTER` is **inferred** to choose between the values 3 and 1 of the interpolator and decimator selects
  below. The seven taps are loaded after the matrix whatever its setting.

### 6.1 What the library programs for a given memory and video pair

Established (L debug build of `libdigvid.so`, `xhdCommitPathControls`; row numbers are into `xtdigvid_ixcc_reg_values` at
0x42cea8 and `xtdigvid_oxcc_reg_values` at 0x42d228, picked through the byte tables at 0x42ca28 and 0x42cc68). The video
side here is 4:2:2 YCrCb. 16384 is 1.0.

| Memory | Input row | Output row | Input `interp`, output `dec` |
|---|---|---|---|
| 4:2:2 YCrCb, same standard (601, 240M or 709), 8 or 10 bits | 2 | 2 | 0 |
| 4:4:4 RGB_F, 601, 10 / 8 bits | 1 / 4 | 1 / 4 | 3 or 1 |
| 4:4:4 RGB_H, 601, 10 / 8 bits | 3 / 9 | 3 / 9 | 3 or 1 |

- Row 2 is the identity: diagonal 16384, every other matrix word 0, scale word 16384, all four offsets 0 (established).
- The input converter's second `alpha` register (the library's messages call it `ixcc_int`) and `oxcc_prog_dec` are 0 when
  video sampling and memory sampling are both 4:2:2 or both not, else 3 or 1 (established, 0x40e114 to 0x40e170 and
  0x40fb38 to 0x40fb80).
- So for 4:2:2 memory and 4:2:2 video of one standard the converter stays in the data path with an identity matrix and
  the chroma interpolator or decimator off. That the board then delivers the samples unchanged, at 8 and at 10 bits, is
  **inferred** from those settings. The converter FPGA's internal widths and rounding, and what the lookup tables do to
  codes outside the nominal range, are **unknown** (searched: this library, G3, and the Library's text index for DMediaPro
  converter documentation).
- RGB memory always converts, and a round trip through 4:2:2 is not exact in general (**inferred**: the matrix rounds and
  the chroma is decimated). For 601 the rows read as follows (**inferred** from the values). Input, one output per row of
  three words in the order R, G, B, with the factors for Cr, Y, Cb: RGB_F 10-bit is R = (19133 Y + 26226 Cr) / 16384,
  G = (19133 Y - 13359 Cr - 6438 Cb) / 16384, B = (19133 Y + 33148 Cb) / 16384, after subtracting the offsets 64 (Y) and
  512 (Cr, Cb). Output, rows in the order Cr, Y, Cb with the factors for R, G, B: RGB_H is (8379, -7016, -1363),
  (4899, 9617, 1868), (-2828, -5551, 8379) over 16384; RGB_F 10-bit is (7175, -6008, -1167), (4195, 8235, 1599),
  (-2421, -4754, 7175). The rounding rule is **unknown**.

The four 4:4:4 rows for 601, against 4:2:2 YCrCb video. A row is 14 big-endian signed words (56 bytes), so row `n` is at
the table base plus `56 n`. Release library (L, sha256 `aacf8d4a...`): `xtdigvid_ixcc_reg_values` 0x41a3b0 and
`xtdigvid_oxcc_reg_values` 0x41a730. Debug build (sha256 `a6bcd5d2...`): 0x42cea8 and 0x42d228. All sixteen rows of both
tables are identical in the two builds. **Established** (read as data).

| Direction and row | Memory | L address | Debug address | Words 0 to 13 |
|---|---|---|---|---|
| input 1 | RGB_F, 10 bits | 0x41a3e8 | 0x42cee0 | 26226, 19133, 0, -13359, 19133, -6438, 0, 19133, 33148, 19133, 512, 64, 512, 64 |
| input 4 | RGB_F, 8 bits | 0x41a490 | 0x42cf88 | 26149, 19077, 0, -13320, 19077, -6419, 0, 19077, 33050, 19077, 512, 64, 512, 64 |
| input 3 | RGB_H, 10 bits | 0x41a458 | 0x42cf50 | 22458, 16384, 0, -11439, 16384, -5512, 0, 16384, 28384, 16384, 512, 64, 512, 0 |
| input 9 | RGB_H, 8 bits | 0x41a5a8 | 0x42d0a0 | the same as input 3 |
| output 1 | RGB_F, 10 bits | 0x41a768 | 0x42d260 | 7175, -6008, -1167, 4195, 8235, 1599, -2421, -4754, 7175, 14030, 1025, 129, 1025, 129 |
| output 4 | RGB_F, 8 bits | 0x41a810 | 0x42d308 | 7196, -6026, -1170, 4207, 8260, 1604, -2428, -4768, 7196, 14071, 1025, 129, 1025, 129 |
| output 3 | RGB_H, 10 bits | 0x41a7d8 | 0x42d2d0 | 8379, -7016, -1363, 4899, 9617, 1868, -2828, -5551, 8379, 16384, 1025, 129, 1025, 0 |
| output 9 | RGB_H, 8 bits | 0x41a928 | 0x42d420 | the same as output 3 |

The row number is one byte of `xthd_ixcc_config_table` (L 0x419f30, debug 0x42ca28) or `xthd_oxcc_config_table` (L
0x41a170, debug 0x42cc68), 576 bytes each, `0xff` for a combination with no row. With `b` = 1 for 8-bit memory, `v` and
`m` = 1 for 4:4:4 or 4:4:4:4 video and memory (0 for 4:2:2 and 4:2:2:4), `S` and `T` the colour space of video and
memory (0 YCrCb, 1 RGB_H, 3 RGB_F; the switch accepts no code that gives 2) and `M`, `N` the colour model of video and
memory (0 is the 601 codes, **inferred** from the coefficients):

- input byte index: `b + 2m + 4v + 8T + 32S + 64N + 192M`, `S` below 2 (L `xhdCommitPathControls` 0x40aed4 to 0x40af58;
  debug 0x40dc28 to 0x40dcb8);
- output byte index: `b + 2v + 4m + 8S + 16T + 64M + 192N`, `S` below 2 (L 0x40b198 to 0x40b1e4; debug 0x40f5c8 to
  0x40f658).

**Established** for the index arithmetic and the bytes; the colour-space codes decode in the debug build's switch at
0x4159a0 and the sampling codes at 0x416040.

The diagnostic loads a different pair of images (`ixcc_2`, `oxcc_2`) with a different register layout; registers.toml
keeps both in separate address spaces (`xcc_prog` and `xcc_diag`). Nothing but the diagnostic selects the `_2` images.

## 7. Genlock, signal detection and sync loss

Established (G3 pp. 48 to 51):

- Genlock locks the VBOB's output timing to an external reference. SD output: `ML_TIMING_525` to an NTSC reference
  or `ML_TIMING_625` to a PAL reference on the SD video or SD genlock input. HD output: an HD reference of a
  compatible timing; 525 and 625 references are accepted only on the HD genlock input, not the HD video input.
  Table 4-3 of the guide lists the compatible pairs: a 525 reference supports outputs 5994i, 720 5994p, 2398p,
  2398PsF and 1035 5994i; a 625 reference supports 50i, 25p, 25PsF; an HD reference supports the outputs in its own
  frame-rate family (for example 720 60p supports 720 60p, 24p, 24PsF and 60i; 1080 5994i supports 720 5994p, 1035
  5994i, 5994i, 2398p, 2398PsF).
- `ML_VIDEO_GENLOCK_SOURCE_TIMING` set to `XTDIGVID_GENLOCK_TIMING_AUTODETECT` (1024) makes the board identify the
  reference and lock if it is compatible with the output timing.
- Input timing detection: when the detected input does not match the requested timing the application gets a
  `SYNC_LOST` event if it registered for it, otherwise a device error; an error before a transfer prevents the transfer.
- EE mode (`XTDIGVID_EE_MODE`): the serial input is looped through to the serial output; it works only if the LVDS
  output is genlocked to the same source as the input device, and the module does not enforce that. It may be
  enabled during an output transfer.
- Loopback (`XTDIGVID_LOOPBACK`, input jacks only, not for graphics inputs).
- Underflow handling (`ML_VIDEO_OUTPUT_REPEAT`): none (black), field, or frame (the default).

Established, the host side (L, K35):

- The **genlock sources** `XTDIGVID_GENLOCK_SRC_TYPE_` digital jack A, digital jack B, analog, internal map to a
  VBOB nibble ([vbob.md](vbob.md)).
- **Output reference gate.** At the start of an output transfer, when the genlock source is not INTERNAL and the
  handle is not already marked locked, the VBOB sync-state reply decides; an unlocked result abandons the start with
  `Failed to genlock at start transfer`.
- **Input signal gate.** At the start of an input transfer the library reads the VBOB input-signal reply, converts it
  to a timing and compares it with the path timing (a custom format accepts any detected timing but NONE). Absent
  abandons the start; present posts `ML_EVENT_VIDEO_SIGNAL_PRESENT`. The graphics inputs, and any path with loopback
  on, skip the check.
- **Hardware sync flags.** The status ring carries two sync-related flags on the input pipe only: INPUT_OFF (bit 2)
  and IN_CHANGE (bit 5); there is no sync flag for the output pipe. `IN_CHANGE` with `INPUT_OFF` is "signal lost";
  `IN_CHANGE` alone "signal gained". While a transfer runs, signal lost counts as a transfer error
  ([interrupts.md](interrupts.md) section 5).
- **Software watchdog.** Each field interrupt on the input pipe re-arms a timer of `xtdigvid_siglost_timer` ticks
  (default 175). If it fires first the driver posts event 64 (named SYNC_LOST by its position among the driver's event-name strings, **inferred**) and stores error word 3.
- **Start-of-transfer order.** Input: video enable (bit 0 of `vif_enable`) is set before the first slot's valid bit,
  then a 200-tick abort timer starts; output: the first slot's valid bit, then video enable (bit 0 of `hdoc_enable`).
  See [dma.md](dma.md).

A model that reports no lock produced, about 3 s after the memory-to-video thread started, an
`ML_EVENT_VIDEO_SYNC_LOST` and about 2 s later an `ML_EVENT_DEVICE_ERROR`; reporting a locked 525-line reference
removed both. That is an observation of a model run with Flame 9.0, not of hardware.

## 8. UST and MSC

What an application sees per completed buffer: `ML_VIDEO_UST_INT64` and `ML_VIDEO_MSC_INT64`, copied by the library
unchanged from the kernel's transfer-complete event (established, L event thread; the release library imports
no clock function).

- **MSC** is the driver's field counter, incremented once per status entry that carries the field-interrupt flag
  (F_INTR), never a count of entries. It starts at a value the library chooses (100 for a field-1-dominant or
  progressive path, 101 otherwise) and is set by the start ioctl. For an interlaced pipe the driver compares the
  counter's low bit with the flag FIF at each field interrupt and adds one extra when they differ. The library
  expects a step of 1 per buffer for progressive and single-field paths and 2 for interleaved interlaced frames, and
  posts `SEQUENCE_LOST` on a larger jump.
- **UST, board-derived path** (K35 on chimera type 3, the Tezro, and on type 0, which is every node the kernel does not classify, **inferred** to include the Origin 3000 compute node): the
  status entry's word 0 is a 24-bit counter, extended by the driver to 64 bits (`E`); the event's UST is
  `ust_to_nano(E + host_ust_at_zero)`, where `host_ust_at_zero` is a host UST sample taken when the driver stores 0 to
  `ust_msc_counter` (window `0x80008c`) at every transfer start. **The IP35 and IP27 builds apply no scale to `E`; the
  IP30 build multiplies it by 12** (K30 `0x316e0` and `0x3559c`; the two sites have no counterpart in K35 or K27,
  an instruction search of the three objects finds the multiply-by-12 form only at those two sites in K30, equal counts of general multiplies and of loads of 12 in all three, and K35 at 0x31684 and 0x3baf0 passing the counter on unscaled; a scale by another route is not ruled out without a full trace, so this is established). So on an IP35 host the board's counter
  is expected to run at the host UST rate, where on the Octane2 it is one twelfth of it. The absolute rate of either
  is **unknown**, and whether the hardware differs between the DM2 and the DM3 or only the host's UST clock does
  is **unknown**.
- **UST, host-derived path** (K35 on chimera types 1, 2, 4 and 5: Origin 350, Onyx 350 and Onyx 4 nodes): the interrupt
  service takes a host clock sample (`update_ust`, `get_ust_nano`) on entry for the first ring entry of a pass, after
  two type tests, and a fresh one before copying each later entry. At the field interrupt the sample takes the place of
  `E` (`2736(s7)`, previous value in `2744(s7)`), so the completion table of [dma.md](dma.md) section 6 applies to
  these samples, and the event reports the chosen value with no scaling and no board offset. The ring's word 0 is not
  used for UST on these hosts. Established (K35 `0x34f28` to `0x34fdc` and `0x367c8` to `0x36810` the samples;
  `0x353e8` to `0x353f0`, `0x355e4` and `0x3bc88` the stores; `0x31bdc` the completion copy into `2704`; `0x10d68` to
  `0x10d84` the event path in `xtdigvid_post_event`; the `jalr t9` at `0x34f28` is `get_nasid`, resolved from
  relocations, not by running it).
- The completion routine picks among three (MSC, UST source) pairs by the pipe's mode flags (progressive,
  frame-forcing, interleaved), the F flag against the counter's parity, and whether the last field interrupt was less
  than 1 ms ago. The full table, with the formulas `c`, `p`, `E`, `E_p`, `p - 1`, `c + 1`, `2E_p - E` and
  `2E - E_p`, is in [dma.md](dma.md) section 6. Consequence: two buffers completed in one service pass receive the same
  MSC and UST.
- The shipped confidence test expects, per buffer on the 525 timing in interleaved mode, an MSC step of exactly 2 and
  a UST step greater than 0 and at most 33,378,000 ns (the nominal frame is 33,366,667 ns).

## 9. Events

Established (G3 pp. 60 to 62) and established (L): the board reports three exceptional events to the
application plus the automatic ones.

| Event | Meaning | Payload |
|---|---|---|
| `ML_EVENT_VIDEO_SEQUENCE_LOST` | a field or frame was dropped | UST, MSC |
| `ML_EVENT_VIDEO_SYNC_LOST` | genlock or input signal lost | output path: detected timing and the error status below; input path: detected timing |
| `ML_EVENT_VIDEO_SYNC_GAINED` | genlock lock occurred or a valid input signal was found | as above |
| `ML_EVENT_VIDEO_SIGNAL_PRESENT`, `_SIGNAL_LOST` | input signal appeared or disappeared | detected timing |
| `ML_EVENT_DEVICE_ERROR` | transfer error | |

`XTDIGVID_GENLOCK_ERROR_STATUS`: 0 none, 1 no signal, 2 unknown signal, 3 illegal combination, 4 timing mismatch.
`XTDIGVID_GENLOCK_STATE`: 0 unlocked, 1 locked, 2 unknown. Source type: 0 digital jack A, 1 digital jack B, 2 analog,
3 internal (values from the shipped header). Numeric event ids the library uses internally: 0x40300
SEQUENCE_LOST, 0x40301 SYNC_GAINED, 0x40302 SYNC_LOST, 0x40304 SIGNAL_PRESENT, 0x40305 SIGNAL_LOST, 0x40201
DEVICE_ERROR.

The library posts SEQUENCE_LOST only when the MSC of a completed buffer exceeds the previous one by more than the buffer
step (2 for interleaved interlaced frames, 1 for progressive and single-field); a repeated MSC is silent, and UST is not
compared. **Established**, L (sha256 `aacf8d4a64dcd34b523c4b2b7bc66153104b710171d42f7e65a588bcb95bc2ca`):

- `checkForSequenceLost` at 0x40ca20 picks the step (0x40ca20 to 0x40ca38) and, for a completed buffer, is true only when
  `last < msc - step` (`dsubu` 0x40ca44, `slt` 0x40ca50, branch 0x40ca58). Debug build (sha256 `a6bcd5d2...`): 0x4129b0,
  compare 0x412a64.
- The transfer-complete call is at 0x40d42c (debug 0x414470). It is skipped until one buffer has completed with a non-zero
  MSC, and `last` is then set to every completed buffer's MSC (debug 0x4145e4).
- A second call, at 0x40d1dc, tests a field-interrupt event against `last < msc - step - 1`. The library masks that
  event during a transfer ([interrupts.md](interrupts.md) section 7).

What the board must do per field so that the MSC steps by exactly that much is in [dma.md](dma.md) section 6.

## 10. Geometry rules

Established (G3 p. 71) and established (K35 `xtdigvid_configure_raster`, L):

- Progressive: image width equals video width; image height 1 equals video height field 1; image height 2 is 0.
- Interlaced and interleaved: image height 1 equals video height F1 plus F2; height 2 is 0.
- Interlaced single-field: image height 1 equals F1 and height 2 equals F2.
- The driver's raster block is 28 bytes copied to the pipe: `field_size`, `interleaved`, `ffmode`, `line_order`,
  `line_length` (bytes per line divided by 4), `field_length1`, `field_length2`, `interlace_mode`, `progressive`,
  `msc_increment`, `videodominance`. The driver refuses an odd `line_length`, `progressive` without `interleaved`,
  and any of `line_length`, `field_length1`, `field_length2` of 4096 or more (error 22). The start addresses it
  stores must be below `0x1000000` ("start_addr1 out of range").
- Image buffers up to 16 MiB per slot. The driver maps whole 16 KiB pages and ignores the offset in the first page, so a buffer must be 16 KiB aligned to be correct; whether the media layer guarantees that is **unknown** ([dma.md](dma.md) section 2).

## 11. Unknown

| Item | Route |
|---|---|
| What the FPGAs do between the host words and the LVDS bits | FPGA netlists; not shipped |
| Whether the video enable bit starts the pixel clock at once or at the next field boundary | a ring capture across a start |
| What FIF = 1 means in video terms, and what the F flag selects | a capture of the flags against a known source |
| Meaning of the HDOC, VIF and colour-converter control bits | the FPGA configuration |
| Whether the VBOB derives the output raster from the timing record by the arithmetic in section 4 | the VBOB operating code; not shipped |
| The UST counter rate and that `0x80008c` is the counter word 0 samples | a capture of word 0 across the write |
| Why a change of timing, packing or colour space takes seconds | the library reloads images; the board side is unobserved |
