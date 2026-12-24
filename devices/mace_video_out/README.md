# mace_video_out

MACE video output channel registers and the chip-level hardware configuration word (`VHW_CFG`, with the revision code).

Also known as: MACE video ports (`mvp`, the IRIX driver and `hinv` name: `Video: MVP unit 0`), the O2's video output and genlock channel, the analog video encoder feed, the digital camera (O2Cam, "moosecam" in the specification) and D1 video path.

Source: published MACE 2.0 specification, video chapter, and shipped IRIX software readings.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

## Pages

- [MACE video: capture, playback and framelock](mace-video.md)
- [What IRIX programs on the video channels](../mace_video_in/irix-capture.md)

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

## Cold read

Last read at 31e299e75343 on 2026-12-24: 10 gaps fixed, 14 hardware-only, 13 model approximations listed below.

- Reset: every register reads zero after reset except the revision field of `VHW_CFG` (`mace_video_reset` clears the channel registers); the page leaves unwritten registers unknown.
- Output configuration: a store that sets the enable bit with other changed fields is refused, so the driver's single-store `VIN.CONFIG` and `VOUT.CONFIG` writes fail; the defaults 0x980e35 and 0x980a35 also fail on legal clamping, genlock error correction, SOF counts and the RGBA pixel format. Partial: whether the silicon accepts a same-store enable.
- Output ports E and F: only off and the YUV source are accepted once a reset is released, and only YUV is emitted; genlock pass-through and alpha are refused on write.
- Input format: only 8-bit YUV 4:2:2 linear capture; tiled, 10-bit, dithered, RGBA and 16-bit input are refused.
- Scaling and filters: horizontal and vertical scaling, the non-square filter, the notch filter and output clamping are not modelled; enabling with them set is refused.
- Genlock delay: zero or more than one line is refused whenever a genlock source is selected; the page leaves those values unknown.
- Clip register banks: with the channel enabled, a write to the bank the active field uses, or to either bank when no field is open, is refused with a bus error; the page calls the result undefined.
- FIFO: no FIFO depth and no natural underflow or overflow; the cause is raised only by an explicit test hook.
- General-purpose input: cause 9 is never raised.
- Descriptor cut-over: the next descriptor table is read when a field is admitted at start of field; the page leaves the race with a late software write unknown.
- Timer halves: a 32-bit access to one half reads or writes that half only; the page does not say.
- Revision code: the test fixture sets it to a synthetic value with no default; the page's value 1 comes from hinv records.
- Machine wiring: no machine maps the block; accesses read zero and log LOG_UNIMP (`docs/system/mips/sgi/hardware/mace.rst`, Model limits).
