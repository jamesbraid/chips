# mace_video_in

MACE video input channel registers (two channels, 1 and 2, one register set each).

Also known as: MACE video ports (`mvp`, the IRIX driver and `hinv` name: `Video: MVP unit 0`), the O2's video capture channels, camera and analog video input, the digital camera (O2Cam, "moosecam" in the specification) and D1 capture path.

Source: published MACE 2.0 specification, video chapter, and shipped IRIX software readings.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

What the IRIX driver and library program on these channels, and what they leave at its default, is on [IRIX capture](irix-capture.md).

The notes for both video input channels and the output channel are in [mace_video_out/mace-video.md](../mace_video_out/mace-video.md). The decoder and camera that feed the inputs are set up over I2C, on [O2 media modules](../../platforms/ip32/media-modules.md#module-bring-up-and-control).

## Input channel facts the register file depends on

- The status register clears the causes it returns when read; bit 0 (DMA active) and bit 10 (sync present) are live and stay. A write has no effect (read-only fields; the summary table's "read/write" is taken as a slip). Printed pages 36 and 37.
- In the configuration register bits 0 (channel) and 1 (D1 decoder) are enables, not resets: 1 runs, 0 holds in reset, and the channel powers up in reset. Changing any other field needs the channel in reset. Printed page 37.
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

Last read at 31e299e75343 on 2026-12-24: 0 gaps fixed, 2 hardware-only, 2 model approximations listed below.

- Reset: the model zero-fills every channel register at reset, but the page gives power-up values only for control, status and the channel-reset bit of the configuration register.
- Alpha: the model stores `alpha_odd` and `alpha_even` but never applies them: it captures only 8-bit YUV 4:2:2, so the RGBA input that takes the value is not implemented.
