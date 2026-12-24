# GBE video capture: what IRIX programs and what it assumes about the pixels

What the O2 video driver and video library do with the capture block (`VC_0` to `VC_8`, `+0x80000` to `+0x80020`).
The register fields are in the [register map](README.md#display-register-map-published-specification) and in the
crime repository's [video capture block](https://github.com/jamesbraid/crime/blob/main/devices/gbe/gbe.md#video-capture-block).

Sources, all from the 6.5.30 IP32 tree: `mvp.o`, the kernel driver (sha256
`214b4dfbf57dcdc0dd7a71ff45ce79ae5ab09f2243076c6338436d9d684c5431`), and the n32 `mvp.so`, the video library's device
module (sha256 `f27c4fb092655b855155dbd87e4002e021282f9fc6d8167d88e4ea2a5c23ec2c`). "Spec" is the GBE specification,
revision 1.1, and "MACE spec" the MACE specification.

## Pixel size, colour conversion and byte order

- **Established** (spec section 2.12.5): a captured field is a stream of pixels in the 64 KiB pages of the descriptor
  list, and the specification sizes it at 32 bits a pixel. `vc_cscbypass` (`VC_2` bit 4) bypasses a colour space
  conversion (section 3.2.8).
- **Established** (spec register table; `mvp.so` `0x4121e8` to `0x4123c0`; `mvp.o` `0xc280` to `0xc2e4` and `0x7bc` to
  `0x7fc`): the conversion has no coefficient registers in the specification, and IRIX loads none. The library computes
  only `VC_0`, `VC_1` and `VC_2`, and the kernel writes only `VC_0` to `VC_8`.
- **Established** (`mvp.so` `mvpSetupPathControls`, `0x408640`; `mvpFindPackingAndCsc`, `0x409290`; the packing-to-format
  map at `0x4090c0`): for a screen source the library sets colour space class 4 and the default memory packing that
  selects MACE DMA format 0 (32-bit RGBA). The capture path programs no MACE channel, so that format code only sizes
  the buffer and selects the bypass bit. Other packings are not refused for the screen source.
- **Established** (`mvp.so` `0x40873c`, `0x4096e0` with its table at `0x418e68`, `0x409810`; the constants in the IRIX
  `dmedia/vl.h`): class 4 is `VL_COLORSPACE_YUV` (4), full-range YUV, not `VL_COLORSPACE_CCIR601` (2). The library's
  colour space control turns the client's constant into its own class and back (RGB 1 and class 3, CCIR601 2 and class 5,
  YUV 4 and class 4, RP175 3 and class 7), and the screen source's default store writes class 4. This is what the
  library tells a client, not a measurement of the range GBE emits.
- **Established** (`mvp.so` `0x4088b0`, `0x4090c0` with its table at `0x418be8`): the default packing is token 22,
  `VL_PACKING_ABGR_8` (`vl.h` notes that it is really OpenGL's RGBA order), which selects MACE format 0. A client that
  asks for `VL_PACKING_4444_8` (57) on a YUV colour space gets token 23, `VL_PACKING_AUYV_4444_8`, instead
  (`0x409538` to `0x409560`), which selects MACE format 5.
- **Established** for the DIVO video option, which is other hardware (DIVO owner's guide 007-3524-004, pp. 81, 92 and
  110): `VL_PACKING_4444_8` is bytes R, G, B, A in an RGB colour space and V, Y, U, A (V is Cr, U is Cb) in a YUV one, and
  is the older `VL_PACKING_ABGR_8` and `VL_PACKING_AUYV_4444_8` respectively. The Digital Media Programming Guide
  007-1799-060 (p. 40) adds only that a packing token does not say whether its data is YUV or YCrCb.
- **Established** (`mvp.o`; `mvp.so` n32 and o32; the server-based `libvl`, sha256
  `2d559bbdccf5c90a94eff2f4a74382472e93e708b31709abe29cc09e4f4ccadb`; the n32 MIPS IV `libdmedia`, sha256
  `16b030f77a5175eab128b8d788361af5e46ad8b9930454451fd46edf87d637d5`): none of them converts or reorders a screen
  source's pixels on the way to the application, which gets the captured block itself from `vlGetActiveRegion`
  (`0x0c404c10`) or `vlDMBufferGetValid` (`0x0c406430`), although `videod` (sha256
  `48b7a41bb90989fa1385f57652fcf384c47e3dd52912013fc42840b6629bf131`) holds software converters between differing
  packings (table at `0x10025c20`) whose use for a screen source was not traced.
- **Unknown**: the byte order of a converted pixel and the conversion matrix. Nothing on that path converts or inspects
  the captured bytes, and the two library defaults above do not settle it: a YUV colour space with the packing token that
  names RGBA order. The candidate, stated as a hypothesis, is V, Y, U, A with chroma in every pixel: it is what the DIVO
  guide gives for that four-byte packing in YUV, and the MACE format 5 layout (MACE spec, DMA pixel formats). The MACE output channel's published RGB to YUV matrix is MACE's and is not evidence for GBE's.
  Routes tried: spec sections 2.12 and 3.2.8, the MACE spec, both binaries, the public IRIX source tree (GBE field
  masks and a register test only). Would settle it: an SGI document for the capture output format, or a shipped
  program that interprets captured screen bytes.

## RGB555 bypass pixel

- **Established** (`mvp.so` `0x412384` to `0x41239c`): the library sets `vc_cscbypass` exactly when the path's memory
  format is MACE code 1, 16-bit RGBA 5551, and clears it for every other format. The specification calls the bit a
  diagnostic mode, but IRIX's screen capture uses it for its 16-bit RGB packing.
- **Established** (`mvp.so` `mvpPixSize`; MACE spec, DMA pixel formats): the library sizes that buffer at 2 bytes a
  pixel, and MACE format 1 is a big-endian halfword with A in bit 15, red in 14:10, green in 9:5 and blue in 4:0,
  leftmost pixel first.
- **Inferred**: in bypass mode GBE writes that halfword, 16 bits a pixel and not 32, because the software hands the
  buffer straight to its consumer as that format.
- **Unknown**: what bit 15 holds. Would be settled by a specification of the bypass mode.

## What IRIX screen capture programs

The screen source is a library path: `mvp.so` computes the `VC_0` to `VC_2` words and `mvp.o` writes them. All
established from the addresses given unless marked.

- `VC_2` (`mvp.so` `0x41223c` to `0x41239c`): `vc_flick` follows the flicker filter control, `vc_fullscreen` the
  full-screen control, `vc_cscbypass` as above. `vc_autofield` is always 0. The kernel keeps `vc_dmavideo` itself and
  copies bits 1 to 4 from the library (`mvp.o` `0xc280` to `0xc2a8`).
- The two controls start off (**inferred**: the path record is zeroed at creation and only the control handlers write
  them for a screen source).
- **Region** (`mvp.so` `0x4121e8` to `0x412354`), inclusive edges, for a capture of W pixels by H field lines at
  origin (x, y): left = x, top = y, right = left + W + 1, bottom = top + 2H. With full screen, W is doubled in the
  right edge (a 2:1 reduction) and the origin is forced to 0. W and H start from the video timing standard.
- **Unknown**: which two of the W + 2 programmed columns do not reach the buffer, and so whether the first captured
  pixel is column `left` or `left + 1`. Neither binary says. The specification (section 2.12) asks only that the
  rectangle enclose the pixels to be captured before filtering. That the chip writes W pixels a line is inferred from
  the library handing the buffer on as an image W wide. A statement of how the capture filter pipeline starts a line
  would settle it.
- **No descriptor DMA** (`mvp.o`): the start routine copies ten tile addresses into `VC_4` to `VC_8` and writes `VC_3`
  with the field bit alone. See [how the buffer reaches GBE](#how-the-buffer-reaches-gbe).
- **Fields**: software selects the field in `VC_3` bit 0 and reads `vc_oddeven` each interrupt (`0x1a4c`, `0x1ad0`).
- **Interrupt**: the screen path is driven by the graphics driver's retrace callback (`mvp.o` `0x98a0`), which is
  GBE line compare 0, 4 lines after vertical blank starts.

A model implements first: programmed tile words, the field bit, `vc_oddeven`, `vc_eof`, the region above, both
filters off, then the flicker and full-screen filters.

**Unknown**: which controls `vidtomem` or `mediarecorder` set for a screen capture. Those programs were not read;
reading their control calls would settle it.

## Field sizes and the ten-tile limit

- **Established** (`mvp.so` `mvpBufferSize`, `0x4089e0` to `0x408c24`; `mvpPixSize`, `0x407cd0`; the defaults set at
  `0x40873c` to `0x4088a4`): for a screen source left at its defaults the library sizes one field as W x bytes a pixel
  x H. A line is W x 4 bytes at 32 bits and W x 2 at 16, lines follow each other with no padding, and nothing is rounded
  to a tile. `mvpBeginTransfer` (`0x406d4c` to `0x406d74`) hands this byte count to the kernel.
- **Established** (`mvp.so` table at `0x41a538`, 38-byte records, width at `+30` and field lines at `+32`; `0x407a8c` to
  `0x407b68`): the default W and H are the timing record's, or a smaller size that the library gets from a query. The
  table below has the sizes of the four records.
- **Inferred** (from the sizes and the specification section 2.12.1): the records are the square-pixel and CCIR 601
  forms of NTSC and PAL.

| Timing | W x H | 32-bit field, bytes (64 KiB tiles) | 16-bit field, bytes (tiles) |
| --- | --- | --- | --- |
| NTSC square | 640 x 240 | 2560 x 240 = 614,400 (9.38, so 10) | 1280 x 240 = 307,200 (4.69, so 5) |
| PAL square | 768 x 288 | 3072 x 288 = 884,736 (13.5, so 14) | 1536 x 288 = 442,368 (6.75, so 7) |
| 525-line 720 | 720 x 243 | 2880 x 243 = 699,840 (10.68, so 11) | 1440 x 243 = 349,920 (5.34, so 6) |
| 625-line 720 | 720 x 288 | 2880 x 288 = 829,440 (12.66, so 13) | 1440 x 288 = 414,720 (6.33, so 7) |

- **Established** (`mvp.o` `0x3c84` to `0x3cb4`, `0xbc4` to `0xc0c`): the kernel allows 10 tiles for a screen source and
  32 for its other transfers. The tile count of a buffer is its size rounded up to 64 KiB, then cut to that limit.
  Buffer registration refuses a size of zero and has no upper bound (`0x7170` to `0x7180`), and the cut raises no error.
  A 32-bit field in three of the four timings therefore gets only its first 655,360 bytes listed: 213 full lines and
  256 pixels of PAL square.
- **Inferred**: `dms_block_get_tile_list`, which the kernel calls with the cut count, returns the first tiles of a
  longer block and does not fail. Its body was not found. If it failed, IRIX would report an error for these captures;
  in neither case do more than ten tiles reach GBE.
- **Inferred** (`mvp.so` size control, `0x40d1cc` to `0x40d4e8`, read in part; record words `+26` and `+28`): a client
  can ask for more than the default. The handler limits the source window to 778 x 261, 934 x 311, 856 x 261 or
  860 x 311 (table order above) and rejects an output larger than its window. At PAL square that bounds a 32-bit field
  at 934 x 311 x 4 = 1,161,896 bytes, 18 tiles. `mvpMaxBufferSize` (`0x408c60`) returns the larger of the requested and
  the record size in each direction, so it does not cap a request.

## How the buffer reaches GBE

- **Established** (`mvp.o` `0xc04` to `0xd54`): the kernel builds a list in its own memory, in the specification's entry
  format: 16-bit entries, each a tile's physical address bits 31:16, first tile first. Each buffer slot has 64 bytes,
  unused entries up to the limit are zero, and the data cache is written back.
- **Established** (`mvp.o` `0x7a4` to `0x7e4`; the word at `.data+8` is 1): for a screen source the start routine reads
  the first five words of that list uncached and writes them to `VC_4` to `VC_8` (entry 0 in `VC_4` bits 31:16), then
  writes `VC_3` with the field bit alone. The screen interrupt calls it for each field (`0x1cd4`). GBE is never given
  the list's address and `vc_discdmaenb` is never set.
- **Established** (`mvp.o` `0x36e4` to `0x38f4`, `0x690`): the driver has the other path. With `.data+8` zero the start
  routine writes `VC_3` with the list's physical address, `vc_discdmaenb` and the field bit. No store to `.data+8` was
  found, so it is **inferred** that shipped IRIX never takes it. The specification says list DMA does not work on
  revision 1.1.

## A field longer than ten tiles

**Unknown**: what GBE does after the tenth tile when no list is loaded. It might stop, wrap, write through a zero or
stale entry, or set `vc_fieldcorrupt`. Searched: the specification (section 2.12.5 pp. 28 to 29, which only says that
GBE moves to the next descriptor after filling a page, and the `VC_3` to `VC_8` table pp. 47 to 48, which gives no
entry count, terminator or cause of a corrupt field), and the driver, which neither refuses the size nor treats these
captures specially. A corrupt field is counted and `vc_dmavideo` is cleared and set again (`mvp.o` `0x1f94` to
`0x1fec`). A hardware PAL capture into a marked buffer longer than 640 KiB would settle it.

## VC_3 status bits and latching

- **Established** (`mvp.o`): the screen interrupt reads `VC_3` and tests `vc_fieldcorrupt` (`0x1cb4`, `0x1d10`) and
  `vc_eof` (`0x1e80`), counting corrupt fields. Every later `VC_3` write (`0x1c34`, `0x1ca0`, `0x1f2c`, `0x7e4`)
  carries 0 in both bits, and nothing writes 1 to either.
- **Inferred**: writing 0 clears them, and they are not write-1-to-clear. Under write-1-to-clear IRIX could never
  clear them and would read every later field as corrupt. Model them as bits that hardware sets and a register write
  replaces. **Unknown**: whether writing 1 sets them; a specification of the write behaviour would settle it.
- **Established** (spec section 2.12.5): GBE examines the `VC_3` descriptor pointer only at the start of vertical
  blanking.
- **Unknown**: when `VC_4` to `VC_8` are latched, and whether `vc_field` is latched with the pointer. The
  specification says nothing about them, and IRIX writes them from the retrace interrupt, after blanking has started
  and before the next field, which does not tell a latch at blank start from use when capture begins. A model can read
  them when the first captured line is reached, which may not be what the chip does. Would be settled by a specification statement, or
  by a full reading of the driver's buffer completion order showing which field it credits to a tile list.
