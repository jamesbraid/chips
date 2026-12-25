# mace_video_in

MACE video input channel registers (two channels, 1 and 2, one register set each).

Also known as: MACE video ports (`mvp`, the IRIX driver and `hinv` name: `Video: MVP unit 0`), the O2's video capture channels, camera and analog video input, the digital camera (O2Cam, "moosecam" in the specification) and D1 capture path.

Source: published MACE 2.0 specification, video chapter, and shipped IRIX software readings.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

What the IRIX driver and library program on these channels, and what they leave at its default, is on [IRIX capture](irix-capture.md).

The notes for both video input channels and the output channel are in [mace_video_out/mace-video.md](../mace_video_out/mace-video.md). The decoder and camera that feed the inputs are set up over I2C, on [O2 media modules](../../platforms/ip32/media-modules.md#module-bring-up-and-control).

## Input channel facts the register file depends on

- The status register clears the causes it returns when read; bit 0 (DMA active) and bit 10 (sync present) are live and stay. A write has no effect (read-only fields; the summary table's "read/write" is taken as a slip). Printed pages 36 and 37.
- In the configuration register bits 0 (channel) and 1 (D1 decoder) are enables, not resets: 1 runs, 0 holds in reset, and the channel powers up in reset. The specification says the channel should be in reset while any other field changes. Printed page 37.
- The alpha registers are defined by the specification (printed page 50, table 19), one copy per field; the IRIX driver writes 0xff to both.
- Reset values: control and status are all zero (section 2.3.5, printed pages 34 and 36). The reset value of every other register is unknown: the specification gives none and no shipped software reads one before writing it; it would be settled by reading an unwritten register on an O2 before the video driver's first write, which needs the repository owner's approval. A model that zero-fills them is making a policy choice.

## Behaviour checklist

All behaviour is described once, with the output channel and the shared configuration register, on [the MACE video page](../mace_video_out/mace-video.md); the input-only facts (capture clip, scaling, alpha, loopback sources, sync present) are in its input sections.

| Section | Answer |
|---|---|
| register map | [Registers](../mace_video_out/mace-video.md#registers), [registers.md](registers.md) |
| reset values | [Reset values](../mace_video_out/mace-video.md#reset-values) |
| bring-up sequence | [Bring-up sequence](../mace_video_out/mace-video.md#bring-up-sequence) |
| interrupts | [Interrupts and status](../mace_video_out/mace-video.md#interrupts-and-status) |
| DMA and descriptor formats | [DMA and descriptor formats](../mace_video_out/mace-video.md#dma-and-descriptor-formats) |
| byte order | [Byte order](../mace_video_out/mace-video.md#byte-order) |
| error behaviour | [Error behaviour](../mace_video_out/mace-video.md#error-behaviour) |
| timing and ordering | [Timing and ordering](../mace_video_out/mace-video.md#timing-and-ordering) |
| revision differences | [Revision differences and the hinv video version](../mace_video_out/mace-video.md#revision-differences-and-the-hinv-video-version) |
| software expectations | [Driver access](../mace_video_out/mace-video.md#driver-access) |
| pixel formats and arithmetic | [Pixel and buffer formats](../mace_video_out/mace-video.md#pixel-and-buffer-formats) |
| algorithms | [Filtering and conversion](../mace_video_out/mace-video.md#filtering-and-conversion) |
| errata and driver workarounds | [Agreement and conflicts](../mace_video_out/mace-video.md#agreement-and-conflicts-with-what-this-repository-already-holds) |
| board wiring | [Ports and routing](../mace_video_out/mace-video.md#ports-and-routing), [External connections and signal polarity](../mace_video_out/mace-video.md#external-connections-and-signal-polarity) |

Checklist: complete

## Cold read

Last read at 3223e009a651 on 2026-12-24: 7 gaps fixed, 2 hardware-only, 13 model approximations listed below.

- Reset: the model zero-fills every channel register; the page gives reset values only for control, status and the channel-reset bit. Partial: reset values of `next_desc`, `fld_offset`, `line_width`, the clip registers, `alpha` and `dma_desc`.
- Alpha: the model stores `alpha_odd` and `alpha_even` but never applies them, since it captures only 8-bit YUV 4:2:2. Partial: whether format 4 takes the alpha, and how the alpha byte reduces to the one bit of format 1.
- Enable store: the model refuses a configuration store that sets the channel enable together with other fields, which IRIX makes at `mvpreg_initmace` 0xb7b8 and the page says a model must accept.
- Formats: the model accepts only 8-bit YUV 4:2:2 in linear memory, with start-of-field count 0, 8-bit D1, no D1 ECC and no dither; other settings are refused. IRIX's default is RGBA 32-bit with a start-of-field count of 2 or 3 ([default pixel packing](irix-capture.md#default-pixel-packing)).
- Filter and scalers: the model refuses `scale_on` and any non-square filter setting. A default square-pixel analog capture runs through the NTSC or PAL filter ([IRIX capture](irix-capture.md#scalers-and-filters-on-by-default)).
- Black fill: the model refuses a black-fill boundary above zero and below the start line, or past the end line; the page says a boundary that does not exceed the start adds no black lines.
- Line width: the model refuses a zero width, a width other than twice the captured pixels, and a captured count that is not a multiple of four. The specification requires a multiple of 8 bytes per line (page 50), so an 8-bit YUV count is a multiple of four, and IRIX crops to it. Partial: what a zero or mismatched width does.
- Field ID: the model treats field ID 1 as the even field. Partial: which D1 field ID value is the odd field.
- Configuration writes: the model refuses every store that changes the configuration while a field is captured, including the one that clears the enable. Partial: whether the silicon accepts a configuration write while DMA is enabled.
- Status bit 9: the model never sets it, though the page says the general-purpose input pin raises it while high.
- FIFO: the model has no FIFO; overflow (bit 7) is raised only by a test hook. Partial: the FIFO depth and when overflow occurs.
- DMA window: the model accepts DMA only at physical 0x40000000 to 0xbfffffff. Partial: which physical addresses the DMA engine reaches.
- Not mapped: no machine maps the block; only `tests/qtest/fixtures/sgi-mace-video.c` wires it (`docs/system/mips/sgi/hardware/mace.rst`, Model limits).
