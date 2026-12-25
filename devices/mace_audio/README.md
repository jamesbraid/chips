# mace_audio

MACE audio block: the codec reset, presence and command registers, and the three stereo DMA channels (one input, two output) with their ring control, read and write pointers and depth. Offsets are from the block base (constant BASE). The codec's own registers are in the [AD1843 page](../ad1843/README.md), the MSC/UST pairs are on the [MACE timer page](../mace_timer/README.md) and the audio interrupt causes are on the [MACE ISA page](../mace_isa/README.md). Channel index 0 is the capture channel, 1 is playback 1 (block 0x40) and 2 is playback 2 (block 0x60).

Also known as: O2 audio controller, MACE audio interface, a3 audio, `mavb`, `sgio2audio`, the ring-buffer audio DMA, audio codec command register, volume button latch.

Source: published MACE 2.0 I/O ASIC specification: audio chapter (printed pages 61-66), register tables 26-35, the sub-address map (printed page 179).

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

## Pages

- [MACE audio interface and AD1843 codec](mace-audio.md)

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) |
| reset values | [Registers](registers.md#registers) (Reset column, MACE tables 27 to 34); [Bring-up sequence](mace-audio.md#bring-up-sequence) for what software finds |
| bring-up sequence | [Bring-up sequence](mace-audio.md#bring-up-sequence) |
| interrupts | [Interrupts](mace-audio.md#interrupts) |
| DMA and descriptor formats | [DMA rings](mace-audio.md#dma-rings), [Sample words in memory](mace-audio.md#sample-words-in-memory) |
| byte order | [Byte order](mace-audio.md#byte-order) |
| error behaviour | [DMA rings](mace-audio.md#dma-rings) (FIFO underflow and overflow are fatal until channel reset; a full or empty ring is not an error) |
| timing and ordering | [Serial link](mace-audio.md#serial-link), [Reset and startup](mace-audio.md#reset-and-startup), [Time stamps](mace-audio.md#time-stamps) |
| revision differences | Unknown: whether MACE 1.0 audio differs from 2.0 (the 2.0 specification records no audio change); would be settled by a MACE 1.0 specification (none held, Library search found none) or a first-revision O2 register capture - see [Revision differences](mace-audio.md#revision-differences) |
| software expectations (IRIX, PROM, Linux) | [Software expectations and workarounds](mace-audio.md#software-expectations-and-workarounds), [Bring-up sequence](mace-audio.md#bring-up-sequence) |
| pixel formats and arithmetic | [Sample words in memory](mace-audio.md#sample-words-in-memory) (sample layout and the 24-to-16-bit clip rule; the block has no pixels) |
| algorithms | [PCM formats and law coding](mace-audio.md#pcm-formats-and-law-coding), [Sample rates](mace-audio.md#sample-rates) |
| errata and driver workarounds | [Software expectations and workarounds](mace-audio.md#software-expectations-and-workarounds) |
| board wiring | [Analog routing and levels](mace-audio.md#analog-routing-and-levels), [Codec topology](mace-audio.md#codec-topology) |

Checklist: complete

## Cold read

Last read at 5fc579d8fb4f on 2026-12-25: 4 gaps fixed, 17 hardware-only, 17 model approximations listed below.

- Registers repeat every 0x80 bytes; the page leaves the period (128 bytes or 16 KiB) unknown.
- A 32-bit access to the word at offset 0 reads zero and drops writes, and offset 4 reads and writes the register; the page leaves narrower access unknown.
- The codec-present bit reads 1 from machine reset, against a specification reset of 0; why it is set before the serial clock runs is unknown.
- Engine-owned pointers ignore software writes only while DMA is enabled; the page leaves this unknown.
- MSC keeps counting while DMA is disabled and only channel reset stops it; the page leaves this unknown.
- Capture staging holds 4 pairs; a fifth is dropped, raises bit 3 and stops the channel. A full ring should not take this path ([DMA rings](mace-audio.md#dma-rings)). The FIFO depth is unknown.
- Capture memory failures do not set bit 3; only the staging overflow does. The page leaves this unknown.
- A capture frame with only one channel valid stops the capture channel without raising any cause; the page leaves partial pairs unknown.
- Playback never underflows: each block is fetched at the codec request, so the fatal underflow is not modelled.
- Clipping follows the printed rule on every input; whether silicon does is unknown.
- A codec register address of 32 or more is ignored; the page leaves what the codec does with the upper address bits unknown.
- A delayed DAC gain change with no zero crossing applies after 384 conversion samples; the data sheet also says 10 to 12 ms.
- The codec command is latched once per six-slot group and a read answer appears one group later, 16 slots in 32-slot mode; the exact latency is unknown.
- INIT clears 400 us after reset release, the low end of the 400 to 800 us range.
- Start-up takes exactly 470 ms (474 ms with autocal) and power-down 5 ms; no tolerance is published.
- A tie at an exact companding decision picks the lower code, and the all-zero law code is valid; the codec's choice is unknown.
- A 64-bit read of a time stamp pair returns UST in bits 63:32 and MSC in 31:0, the reverse of the order the page infers from the IRIX driver.
