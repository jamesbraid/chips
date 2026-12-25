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

Last read at 3223e009a651 on 2026-12-24: 3 gaps fixed, 23 hardware-only, 19 model approximations listed below. Partial: whether the silicon accepts one store that sets an enable bit together with other changed fields (`VIN.CONFIG`, `VOUT.CONFIG`); what a 32-bit access to one timer half does; whether the non-square filter follows the exact ratio or the printed count (PAL 785.45 against 786).

- Machine wiring: no machine maps the block; only the qtest fixture instantiates it, and machine accesses read zero with LOG_UNIMP (`docs/system/mips/sgi/hardware/mace.rst`, Model limits).
- Reset: every channel register and `VHW_CFG` reads zero after reset, except the `VHW_CFG` revision field, which reads the supplied code. The page leaves all but control and status unknown.
- Enable with other fields: a store that sets an enable bit with other changed fields is refused with a bus error, so the driver's boot-time `VIN.CONFIG` and `VOUT.CONFIG` stores fail. The page leaves this unknown.
- Output configuration: once the channel or its genlock reset bit is set, only linear YUV 8-bit is accepted. Clamping, the notch filter, tiled memory, and nonzero ECC, 10-bit precision or start-of-field counts are refused, so the driver's default words fail.
- Input capture: only 8-bit YUV 4:2:2 linear, unscaled capture. Tiled, 10-bit, dithered, RGBA, 16-bit and ECC input are refused. The line width must equal twice the captured pixels (the page leaves a mismatch unknown), and the captured pixel count must be a multiple of four (not stated).
- Black fill: a black-fill boundary outside the clip, below its start or past its end, is refused. The page says only that black fill applies when it exceeds the start.
- Scaling and filters: scaling, the non-square filter, mipmaps, the notch filter and output clamping are not modelled, and enabling any of them is refused. The page establishes all of them.
- Ports E and F: only off and YUV are accepted. Genlock pass-through and alpha are refused in a store that sets the channel or genlock reset bit. The page establishes both.
- Genlock delay: zero, or more than one line, is refused when a genlock source is set (the page leaves those values unknown). Writes to `VOUT.GEN_DLY` are refused while the genlock reset is released; the page says nothing about that.
- Clip and pad banks: with the channel enabled, a write to the bank the active field uses, or to either bank when no field is open, is refused with a bus error. The page calls the result undefined.
- FIFO: no FIFO depth and no natural overflow or underflow; cause 7 is raised only by a test hook. The page leaves the depth unknown.
- General-purpose input: cause 9 is never raised and the pin is not wired. The page establishes the cause.
- Timer halves: a 32-bit access to one half reads or writes that half. The page does not say.
- Field counter: the MSC adds one when the parity after the step matches the field, and two otherwise. The page leaves repeated or unexpected field IDs unknown.
- Revision code: a value the machine supplies, with no default; the test fixture sets a synthetic one. The page infers 1 from hinv records.
- DMA reach: only physical 0x40000000 to 0xbfffffff is accepted. A descriptor page outside that range ends the field with cause 8. The page gives no limit.
- Descriptor cut-over: the next-descriptor register is latched at field admission, so a late software write is not used until the next field. The page leaves the race unknown.
- Output raster: a raster whose SAV field is all ones is refused, though `registers.md` says that value disables automatic SAV.
- Ports and sync: ports carry labelled events, not 10-bit D1 words with embedded codes. Sync, lock and field ID come from injected events, not decoded D1.
