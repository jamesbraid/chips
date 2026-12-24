# What IRIX programs on the MACE video channels

How IRIX 6.5.30 uses the capture side on an O2: buffer layouts, default filters, field geometry, how the channels are
enabled, the camera's identity registers and the pixel fill the hardware leaves to software. The registers are on the
[MACE video page](../mace_video_out/mace-video.md).

Sources, all from the 6.5.30 IP32 tree: `mvp.o`, the kernel driver (sha256
`214b4dfbf57dcdc0dd7a71ff45ce79ae5ab09f2243076c6338436d9d684c5431`), and the n32 `mvp.so`, the video library's device
module (sha256 `f27c4fb092655b855155dbd87e4002e021282f9fc6d8167d88e4ea2a5c23ec2c`). Addresses name these two.

## Buffer layouts

- **Established** (`mvp.so` `0x40889c`, `0x409b80`, `0x40e4bc`, `0x4126a0`): a new path is linear. The layout changes
  only when a client sets the VL layout control, whose values linear, graphics and mipmap the library turns into the
  configuration register's memory modes linear, tiled and mipmapped. So IRIX offers all three.
- **Established** (`mvp.so` `0x408910`, `0x4124ec` to `0x412624`): for a mipmapped capture the library picks the
  512 by 256 or 512 by 128 mode from one path size, 256 or 128, and refuses any other. That the size is the field
  height is inferred from the two modes' sizes.
- **Established** (the calls to `vlSetControl`): none of `vidtomem` (sha256
  `f2b31eac47d378e7c05c90c5f1e7cc6418545aaacf5ef6ad3bdc230fb78e872d`), `videoout` (sha256
  `ce38840a50136f181dbe703d68e69d2a6ca40eb89b28a91c061ac10eecaeb5b8`) and `vintovout` (sha256
  `fadeb626f69ae71a79daf2c61a61a1ac76c287368459330e915e329f58a49ea6`) sets the layout control, so they capture linear.
- **Unknown**: what other programs ask for. `videopanel` sends whatever control the user touches; `mediarecorder` and
  `moviemaker` do not call `vlSetControl` themselves, and the libraries they use, `dmrecord` and texture demonstration
  programs were not read. Settled by reading those.

## Scalers and filters on by default

- **Established** (`mvp.so` `0x412848` to `0x4128d4`): on a video source the library turns on MACE's non-square to
  square filter for every square-pixel timing, in NTSC mode for 525 lines and PAL mode for 625 lines. CCIR 601 timings
  leave it off, except that a zoom of exactly one half selects the filter's halving mode (`0x4127e8` to `0x412970`).
- **Established** (`mvp.o` `0x47bc`, `0x5edc`): with no `videotiming` boot variable, composite and S-video inputs start
  at the square-pixel timing of the standard sensed, so **inferred**: a default analog capture runs through the filter.
  `videotiming=ntsc` or `pal` selects the CCIR 601 timing instead. The camera has its own timing code, 6.
- **Established** (`mvp.so` `mvpSetScale`, `0x407d90`): the arbitrary scalers are set only from the zoom control.
  `vidtomem` always sets the zoom control (`0x1000389c` in that program) from its `-z` option. That the value without
  `-z` is one to one, leaving the scalers off, is inferred.
- The flicker filter `videoout` controls belongs to GBE's screen capture, not to MACE
  ([screen capture](../gbe/video-capture.md)).

## First line and field parity

The library holds a table, `mvpTimingTable` (`mvp.so` `0x41a538`, 20 records of 38 bytes, indexed by timing code). Its
columns give, for the odd and even field, a start line and a line count, counted as MACE's vertical clip counts from the
decoded start of field.

| Timing code | Start line odd, even | Lines per field | Source that starts there |
|---:|---|---|---|
| 0 | 17, 17 | 243 | composite or S-video, 525 lines |
| 1 | 22, 23 | 288 | composite or S-video, 625 lines |
| 6 | 17, 17 | 243 | O2Cam |

The CCIR 601 codes, 2 and 3, carry the same start lines and counts as codes 0 and 1.

- **Established**: the table bytes, and that `mvp.o` gives the camera input code 6 (`0x47bc`).
- **Inferred**: these columns are the vertical clip starts. The kernel's own reset-time clip words (`0x10304411` odd
  for 525 lines, `0x13505816` odd and `0x13605c17` even for 625) hold the same starts and counts; its even 525 word,
  `0x10204010`, starts at line 16 and not 17. The library's value is the one a running stream uses if it replaces them.
- **Inferred**: both inputs deliver two fields, the odd and even columns taking the field that the D1 field ID bit in
  the control codes names.
- **Unknown**: which field leads a frame by default, whether the O2Cam alternates parity, and which value of the D1
  field ID is the odd field on input. The route for the first two is the handler of the dominant-field control in
  `mvp.so` and the camera's interlace control. The specification gives 0 for odd in the frame counter's field bit
  ([mace] table 25) and in the output next descriptor's field bit (table 13), but states no input polarity; that needs a
  D1 standard or a capture of a known field.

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
- **Unknown**: what the library or driver puts in those path bytes. The register's valid and field-select bits are
  specified ([mace] table 12, [registers.toml](registers.toml)). Settled by reading the writers of path `+1139` and
  `+1140` in `mvp.o` and `mvp.so`.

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
  format is also unknown. A capture of formats 1 and 4 with a known alpha value would settle both.
- **Unknown**: the alpha byte of a captured YUVA pixel. The specification's input conversion figure predates the
  format and no software read depends on it. A later specification would settle it; until then a
  model has to choose the value itself.
- **Unknown**: the chroma at the two ends of a line. The specification interpolates a missing sample as the average of
  its two horizontal neighbours and filters output chroma over three, and gives no rule where one neighbour is absent.
  None of the software read gives one either. A model that up-samples has to choose; the QEMU model does not
  up-sample, since it takes packed 4:2:2 samples as captured. A later specification revision, or a captured line with
  known end samples, would settle it.
