# IP22, IP24, IP26 and IP28 boot chime: how the PROM plays its tune through HAL2

On the Indigo2 (IP22), Indy (IP24), Power Indigo2 (IP26) and Indigo2 Impact (IP28) the boot PROM plays a short tune at power-on, another at shutdown or after a failed boot, and a third when the graphics power-on diagnostic fails. No hardware block makes the tune: the PROM builds a buffer of sample words in main memory, programs HAL2 and two HPC3 channels, and lets HAL2 pull the buffer by DMA. Labels as in [AGENTS.md](../../AGENTS.md); the second rating is the manual-page one. Everything here is a **software expectation**: the behaviour of PROM code, read from the public IRIX 6.5.7 PROM source and from the PROM images listed in [prom-images.md](../../references/prom-images.md). Where a fact is only from an image read it says so. Chip and register contracts are in [HAL2](../../devices/hal2/README.md) and [HPC3](../../devices/hpc3/README.md); the speaker bell is in [beeper.md](beeper.md).

## Which player each machine has

The PROM build picks one of two players. The sampled player (three stored 4-bit ADPCM tunes) is built for the Indy. The synthesised player (a plucked-string model, no stored audio) is built for the Indigo2 and the 64-bit IP28 builds. Established from the PROM build rules in the 6.5.7 source (software expectation).

| Machine | PROM image | Start tune | Stop tune | Bad-graphics tune |
|---|---|---|---|---|
| IP22 Indigo2, 5.3 Rev E | 070-1367-012, sha256 `7b3eb338...` | synthesised | synthesised | synthesised |
| IP22 Indigo2, 5.1 Rev B | 070-8127-002, Sep 16 1993 | sampled | sampled | sampled |
| IP24 Indy, 5.3 Rev B10 | 070-9101-011 | sampled | sampled | sampled |
| IP26 Power Indigo2, 6.0.1 Rev A | 070-1361-003 and -004 | synthesised, three selectable | synthesised, three selectable | synthesised |
| IP28 Indigo2 Impact, 6.2 Rev A | 070-1477-002 | synthesised, four selectable | synthesised, four selectable | synthesised |

The 5.1 Rev B image holds three sampled tunes of 87492, 54700 and 32638 frames (software expectation, image read in an earlier pass). A 1995 comp.sys.sgi.misc post by an SGI engineer (message-id `3q55he$hgc@gazette.engr.sgi.com`, 1995-05-26) says the Power Indigo2 moved from a sampled to a synthesised tune when the PROM ran short of space. It does not mention the Indigo2, so that the Indigo2 followed the same path is inferred. The post also says the Indy tune is 32 kHz ADPCM; the PROM's decoder and the asset frame counts say 44.1 kHz, so that figure is not supported. Which PROM revision between 5.1 Rev B and 5.3 Rev E switched the Indigo2 is **unknown**; the intermediate images would settle it.

## When it plays

| Event | Condition | Waited for? |
|---|---|---|
| Start tune (kind 0) | IP22: only if the early cache diagnostic passed (the PROM runs it early so it can use the caches during the tune). IP24: unconditionally, right after the HPC3 and DMA set-up. IP26 and IP28: after early cache set-up (IP28 also after the diagnostics-pass check) | No: boot continues, and the PROM waits later |
| Stop tune (kind 1) | halt, restart, a failed automatic boot ("Unable to boot"), and on IP24 power-down | Restart and failed boot wait; halt does not (it spins on the power-off dialogue) |
| Bad-graphics tune (kind 2) | the graphics power-on diagnostic fails | Immediately and waited (image read in an earlier pass; the call site is outside the PROM files re-read) |

The wait polls both HPC3 channels at 1 ms steps for up to 5000 ms in the synthesised player and 3000 ms in the sampled player (PROM source). Software expectation.

## What silences the tune, in order

All of these return silently. On IP28 the order is processor revision, HAL2 revision, volume, then `boottune`; on IP22 the HAL2 test precedes the volume test; the order on IP24 and IP26 was not checked.

1. **HAL2 revision word at physical `0x1fbd8020`**: if bit 15 (`0x8000`) is set the machine has no audio board; the player returns (PROM source). The early AES transmitter start-up makes the same test, and the audio device is not added to the hardware inventory.
2. **Volume**: a three-character ASCII string in the NVRAM `volume` slot (offset 232, length 3; [prom-environment.md](prom-environment.md)), parsed by the PROM's string-to-integer routine, which the image read in an earlier pass says is base 10 by default, accepts `0x` and `0b` prefixes, and takes a leading `0` followed by anything else as octal (not verified against the source). Zero is silent (PROM source). Otherwise the value goes to both HAL2 volume words, right at `0x1fbd8800` and left at `0x1fbd8804` (addresses from the HAL2 header). On IP24, on the 5.1 Rev B Indigo2 PROM and on IP28 the value is stored unchanged (the 6.5.7 source also stores it unchanged). **On the IP22 5.3 Rev E image the stored value is `(v>>1) + (v>>2)`, three quarters rounded down by the two shifts, written to the left word (`0x1fbd8804`) and then the right word (`0x1fbd8800`) at `0xbfc034d8` to `0xbfc034f4`.** Software expectation (image disassembled: the value comes from the same string conversion and zero test as the other images, and the shifts are arithmetic). The 6.5.7 source stores `v` unchanged, so the shipped Rev E and that source are different builds of the player. IP26 was not examined.
3. **IP26 only**: hardware semaphore number 13 suppresses a second start tune after the software reset the factory used to rescue a flaky diagnostic (earlier source read).
4. **IP28 only**: the player returns when the CPU revision field (processor ID bits 7:4) is below 2, "old T5" (earlier source read).
5. **IP26 and IP28 only**: the one-character `boottune` setting picks the tune. On IP28 it is NVRAM offset 242 (IP22 NVRAM layout: volume 232, +3 host ID, then logo, GUI, remote baud, autopower, monitor, rebound, and `boottune` at 242; the offset arithmetic checks). '1' to '4' pick that tune; '0' picks the tune given by the low two bits of the 32-bit word at `0xbfa01004`; any other character, '5' included, picks tune 1 (IP28 image `0xbfc034ac` to `0xbfc0350c`, image read in an earlier pass). On IP26 the source describes a modulus of the CPU-board timer; the IP26 player was not examined against an image. IP22 and IP24 have no selector. The counter's rate and its value at that point are **unknown**.

## HAL2 and HPC3 sequence (IP22 Rev E as read; IP24 and IP28 in part; IP26 from source only)

Before the tune, early boot starts the AES transmitter so downstream equipment can lock: HAL2 out of reset (global and codec reset bits, `0x18`), the AES transmit channel on DMA channel 2, bresenham clock 1 and mono, bresenham clock 1 sourced from the 44.1 kHz master with increment 1 and modulus control `0xffff`, and the channel status words (the first `0x04`, the other sixteen zero).

The player then:

1. writes `0x18` to the HAL2 interrupt status register, disables all DMA, sets all ports big-endian, and drives DMA ports 1 and 2;
2. programs codec A: physical DMA channel 1, bresenham clock 1, mono; un-mutes, zero A/D gains, zero left and right output attenuation, digital output bits clear;
3. writes the volume (above);
4. builds the sample buffer and splits it at page boundaries into a descriptor list (4 KiB pages in the sampled player, 8 KiB in the synthesised ones), chains the descriptors and sets end-of-chain on the last;
5. flushes the caches (synthesised players), sets the relay control output to 1 (headphone and MDAC on, indigo mode), and enables DMA for the AES transmitter and codec A (mask `0x4` and `0x8`);
6. starts HPC3 channels 1 and 2 on the same descriptor list: FIFO window four entries, high-water 11, real-time on, memory to device, big-endian.

Inferred: the synthesised player builds the whole sample buffer (step 4) before it enables DMA and starts the HPC3 channels (steps 5 and 6), so audio starts only after the synthesis time. That time depends on cache state and clock, which is why the PROM enables the caches before the player runs (see "When it plays": the IP22 start tune plays only if the early cache diagnostic passed). On the IP22 the start tune is therefore late by the synthesis time. The duration was not measured on hardware. Unknown: the synthesis time on a real Indigo2; would be settled by timing a recording against the PROM's power-on messages, or counting cycles in the player. The sampled player (IP24, 5.1 Rev B) goes through the same step 4 (decode into the buffer, then start), so whether its start is late by a comparable amount is unknown, not settled in the negative.

The audio rate is whatever bresenham clock 1 produces, 44.1 kHz. Each buffer word is one mono frame that HAL2 sends to both outputs: a signed 16-bit sample in bits 23:8, bits 7:0 zero. The two channels read the same list, so each word is consumed twice at the same rate. Playing is one pass, no loop, no interrupts: the PROM polls channel status until both channels are inactive. Not checked: the HPC3 channel register values, the AES channel status words and HAL2's indirect register values beyond those above, and what HAL2 does at the end of the list beyond the last word.

## Synthesised player (IP22, IP26, IP28): a plucked string per voice

The data is a table of voice rows; the algorithm is a plucked-string (Karplus-Strong) model with a loop filter and an all-pass stage (re-read in the PROM source).

**Voice row (eight 32-bit words, big-endian, in the PROM image):** the delay-line length N in frames; the note duration in frames (88200 in every row); the start offset in frames; the amplitude (single precision float); then four floats: decay `rho`, filter coefficient `s` (applied to the previous noise sample), filter coefficient `s1` (applied to the current), and the all-pass coefficient `c`. Re-read in the source for IP22: the start tune has seven rows, the stop tune five and the bad-graphics tune eighteen. Image offsets (image read in an earlier pass): in the Indigo2 5.3 Rev E image start tune `0x5dba4` (7 rows), stop tune `0x5dc84` (5), bad-graphics `0x5dd24` (18); in the 6.2 Rev A Impact image start tune 0 at `0x5b200` (7), stop tune 0 at `0x5b2e0` (5), the Power-Indigo2-style start tunes at `0x4ed48` (9, 7 and 6 rows) with the stop tunes after them (8, 7 and 6 rows), bad-graphics at `0x4f2a8` (18). The IP26 PROM 070-1361-004 holds 61 contiguous rows at image offset `0x50cf8`, byte-identical to the IP28 run at `0x4ed48` (070-1361-003 has the same bytes at `0x50d08`).

**Per voice, in order (PROM source):**

1. Fill a delay line of N floats with noise (below), remove the mean, then scale so the largest magnitude equals the row amplitude.
2. For each of the row's frames: take the current delay-line element `x`; form `t = rho * (s1*x + s*x_prev)`; update the all-pass `y = c*t + t_prev - c*y_prev`; add `trunc(x) << 8` (float to int truncating toward zero, then shift) into the output buffer at start plus frame, as a 32-bit integer add; store `y` back into the delay line at the current position; advance and wrap at N; remember `x_prev`, `t_prev`, `y_prev`. The output taps the delay line before filtering: the value heard is the value read, the filtered value goes back in.
3. Voices sum; the buffer is zeroed first. The play length is fixed per tune: **85000 frames for the start tune, 80000 for the stop tune and 132300 for the bad-graphics tune** (PROM source), shorter than the buffer, so the tail of long notes is cut.

   Software expectation (IP28 image 070-1477-002, tune table at image offsets `0x5b380` to `0x5b43f`, read for this page): the image holds eight tune rows of 24 bytes each, and the fifth word of a row is the play length in frames. The first four rows carry 85000, 85000, 65000 and 71000; the next four carry 80000, 80000, 90000 and 70000. By the page's own count of four start and four stop tunes, the first four are the start tunes and the next four the stop tunes (inferred from the order; the code that maps a row to a kind was not traced for this draft). With the `boottune` mapping above ('1' to '4' pick start tunes 1 to 4) the play lengths are 85000, 85000, 65000 and 71000 frames, so only tunes 1 and 2 share the IP22 start length. The bad-graphics length (132300) is built as an immediate at `0xbfc035d8` to `0xbfc035e0` in this image, not read from the table. These are lengths the PROM asks for; they are not measured playback times.

Arithmetic is IEEE single precision, round to nearest, in the order shown (inferred for the exact association: from the image; an exact reproduction needs the same order). The routine clears the FPU enable and cause bits (mask `0x3ff80`) before and after noise generation because the PROM had no earlier FPU use (PROM source). The FPU flush-to-zero mode is not set (inferred).

**Noise.** A linear congruential generator, `state = ((state * 1103515245 + 12345) >> 1) - 1` in 32-bit signed arithmetic (arithmetic right shift), each output mapped to a float as `2 * (state / 0x7fffffff - 0.5)`; the later mean removal and scaling to the row amplitude cancel any constant factor, so the choice between dividing by 0x7fffffff and by 2^31 does not matter (PROM source; an earlier reading gave 2^31). **The generator state is never initialised** (the source's own comment says so). In the Indigo2 image it lives in a stack slot of the noise routine (image offsets `0x3764` to `0x37e8`, loaded at entry and written back at exit), so the state carries from voice to voice within a tune and its first value is whatever the stack held at that point (inferred; image read in an earlier pass). In the Impact image the first value of every voice is the constant `0x41c60000` (inferred, register leftover). Whether stack residue is zero on a real machine is **unknown**; it affects only the noise-burst timbre, not pitch, spacing or envelope. Only a recording of a real machine with the same PROM settles it.

**Tune content (earlier analysis of the tables; the table rows themselves re-read for IP22).**

- Indigo2 and Impact start tune 1: an A-major arpeggio of seven strings (A, C#, E, then an octave up, then A two octaves up), delay-line lengths from `44100/220` frames down; strings start every 6000 frames from frame 0.
- Stop tune 1: five falling strings, 8000 frames apart.
- Bad-graphics tune: six strings struck together, three times, 22050 frames apart (the second and third strike at frames 22050 and 44100).
- The Power Indigo2 tunes and the other Impact tunes are made of 6 to 9 strings with delay-line lengths 37 to 188 and decay 0.990 to 1.000.

## Sampled player (IP24 Indy, 5.1 Rev B Indigo2)

Each tune is an array of 4-bit codes, two per byte, **high nibble first**, decoded by an adaptive differential decoder built on the public Intel/DVI (IMA) step and index tables (89 and 16 entries, byte-identical to the textbook tables; in the Indy image at `0x55954` and `0x55914`). The arithmetic is not the textbook bitwise form. For a code magnitude `mag` (bits 2:0), the step is `diff = ((mag*step) >> 2) + (step >> 3)`, added or subtracted by bit 3 of the code; the predictor is clamped to 16 bits and the index is updated from the 16-entry table and clamped to 0..88 (image read in an earlier pass of the IP24 image at `0xbfc03408` to `0xbfc03450` and the 5.1 Rev B image at `0xbfc02ee0` to `0xbfc02f20`; not re-verified). It differs from the textbook decode on 84539 of the 87492 samples of the 5.1 Rev B start tune, by at most 52 counts of 16 bits. The predictor and step index start at 0 (inferred: a zero-start decode matches a recording-independent decode; the caller's initialisation was not read). Every decoded 16-bit value is shifted left 8 into a 32-bit word. The play length is twice the stored byte count. In the Indy image the three tunes decode to 92150, 74460 and 30200 frames (2.09, 1.69 and 0.68 s at 44.1 kHz), which equal the frame counts of the recorded source assets. The decode runs from a copy of the decoder in RAM with the tables copied to RAM first, to avoid slow ROM reads.

The 5.1 Rev B Indigo2 tunes are 44.1 kHz, mono, 16 bit: start 87492 frames (1.98 s), stop 54700 (1.24 s), bad-graphics 32638 (0.74 s), from the stored length words 43746, 27350 and 16319 bytes at image offsets `0x55664`, `0x5c140` and `0x60104`, doubled. The start tune's strongest partials are 261, 328, 392, 522, 661 and 785 Hz, a C-major set, with strong 588 Hz segments (an earlier measurement of the decoded tune; the note order was not extracted).

## A real Indigo2 recording

A user's 8-bit mono recording at 11025 Hz of a real Indigo2's start tune (1.46 s; machine PROM revision, CPU module, volume and `boottune` values not recorded) shares pitch peaks near 328, 392, 524, 660 and 786 Hz with the sampled Indigo2 start tune. It is consistent with that tune but not confirmed (inferred), because its strongest peaks include 294 and 589 Hz, it has no 261 Hz peak, and its coarse note order does not match. A log-spectrogram correlation of 0.53 against the sampled start tune was given in one analysis and 0.908 against the whole mirrored recording in a second; the two analyses disagree and neither has been reproduced. So the machine plausibly ran a PROM with the sampled player (inferred, and that the PROM is older than the synthesiser switch). The PROM banner, the CPU module and the volume and `boottune` values would settle it.

## Unknown

1. Which PROM revision between 5.1 Rev B and 5.3 Rev E switched the Indigo2 to the synthesiser.
2. The first noise state on hardware (stack residue).
3. The IP26 player logic (semaphore 13, selector counter, early-cache condition): only the tune tables are checked against an image.
4. The free-running counter's rate and value for `boottune` '0' on IP28.
5. HAL2's behaviour and the exact bresenham divider for modulus `0xffff` with increment 1.
6. Which other IP22 PROM revisions scale the volume. Rev B stores it unchanged and Rev E scales it; the intermediate images, if any exist, are not held.
7. Not checked: the HPC3 channel register values (FIFO window, high-water, endianness), the AES channel status words, the HAL2 indirect register values, every IP24 event condition, the stop-tune callers' conditions, the stop and bad-graphics output of the IP22 image, the 4 KiB descriptor page size on the 5.1 Rev B image.
