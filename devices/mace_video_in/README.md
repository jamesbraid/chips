# mace_video_in

MACE video input channel registers (two channels, 1 and 2, one register set each).

Also known as: MACE video ports (`mvp`, the IRIX driver and `hinv` name: `Video: MVP unit 0`), the O2's video capture channels, camera and analog video input, the digital camera (O2Cam, "moosecam" in the specification) and D1 capture path.

Source: published MACE 2.0 specification, video chapter, and shipped IRIX software readings.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

The notes for both video input channels and the output channel are in [mace_video_out/mace-video.md](../mace_video_out/mace-video.md).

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
