# mace_video_out

MACE video output channel registers and the chip-level hardware configuration word (`VHW_CFG`, with the revision code).

Also known as: MACE video ports (`mvp`, the IRIX driver and `hinv` name: `Video: MVP unit 0`), the O2's video output and genlock channel, the analog video encoder feed, the digital camera (O2Cam, "moosecam" in the specification) and D1 video path.

Source: published MACE 2.0 specification, video chapter, and shipped IRIX software readings.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

## Pages

- [MACE video: capture, playback and framelock](mace-video.md)

## Behaviour checklist

The output channel, the chip-level configuration register and the facts shared with the two input channels are all on [the MACE video page](mace-video.md); answers there apply to both directions unless a row says otherwise.

| Section | Answer |
|---|---|
| register map | [Registers](mace-video.md#registers), [registers.md](registers.md) |
| reset values | [Reset values](mace-video.md#reset-values) |
| bring-up sequence | [Bring-up sequence](mace-video.md#bring-up-sequence) |
| interrupts | [Interrupts and status](mace-video.md#interrupts-and-status) |
| DMA and descriptor formats | [DMA and descriptor formats](mace-video.md#dma-and-descriptor-formats) |
| byte order | [Byte order](mace-video.md#byte-order) |
| error behaviour | [Error behaviour](mace-video.md#error-behaviour) |
| timing and ordering | [Timing and ordering](mace-video.md#timing-and-ordering) |
| revision differences | [Revision differences and the hinv video version](mace-video.md#revision-differences-and-the-hinv-video-version) |
| software expectations | [Driver access](mace-video.md#driver-access) |
| pixel formats and arithmetic | [Pixel and buffer formats](mace-video.md#pixel-and-buffer-formats) |
| algorithms | [Filtering and conversion](mace-video.md#filtering-and-conversion) |
| errata and driver workarounds | [Agreement and conflicts](mace-video.md#agreement-and-conflicts-with-what-this-repository-already-holds) |
| board wiring | [Ports and routing](mace-video.md#ports-and-routing), [External connections and signal polarity](mace-video.md#external-connections-and-signal-polarity) |

Checklist: complete
