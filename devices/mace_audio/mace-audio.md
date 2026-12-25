# MACE audio interface and AD1843 codec

The O2 has no audio chip of its own. MACE, the I/O ASIC, runs a single serial bus
to one Analog Devices AD1843 codec, and three stereo DMA channels move samples
between that bus and main memory. This page covers what the register defs cannot
carry: serial timing, sample formats, codec timing and routing, and the places
where the sources disagree. Register fields live in
[devices/mace_audio/registers.toml](registers.toml) (controller), [devices/ad1843/registers.toml](../ad1843/registers.toml)
(codec), [devices/mace_timer/registers.toml](../mace_timer/registers.toml) (audio time stamps) and
[devices/mace_isa/registers.toml](../mace_isa/registers.toml) (audio interrupt causes).

Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown. Emulator runs are
model behaviour, not hardware evidence.

## Sources

- **[mace]** SGI, *MACE I/O ASIC Specification*, chip revision 2.0, 1996. The
  audio chapter is printed pages 61 to 66, the peripheral registers 122 to 125,
  the timer 147 and 148, and the sub-address map 179. A stored copy is
  [references/documents/specs/mace-specification.pdf](../../references/documents/specs/mace-specification.pdf).
  The pages cited here were checked against that copy.
- **[ad1843]** Analog Devices, *AD1843 Serial-Port 16-Bit SoundComm Codec*,
  REV.0, 1996. Register pages 28 to 50, the register summary on page 52, and the
  serial, reset and routing text. The codec facts were checked against the
  published REV.0 document, and the page numbers cited are its printed pages.
- **[a3]** The IRIX 6.5.30 O2 audio driver object `IP32/usr/cpu/sysgen/IP32boot/a3_dd.o`, read from its
  symbols and disassembly. It shows what software expects of the board and does not prove
  the wiring. Its port table is in [software/kernel/audio-drivers.md](../../software/kernel/audio-drivers.md).
- **[kdsp]** The IRIX 6.5.30 audio framework archive `IP32/usr/cpu/sysgen/IP32boot/kdsp.a`, member `kdsp_di.o`,
  read from its disassembly. Addresses given for it are offsets in that member's text.
- **[linux]** Linux `sound/mips/sgio2audio.c` and `sound/mips/ad1843.c` at `db2ddb87143`.
- **[g711]** ITU-T G.711 (11/1988), tables 1a/1b (A-law) and 2a/2b (mu-law).

## Controller

- The audio registers start at `0x1f300000`. Every register is a 64-bit word
  on a 64-bit boundary, read and written with 64-bit programmed I/O
  (established, [mace] 61 and 62, table 26). The block decodes at the sub-address
  map's block 000 (established, [mace] 179).
- Unknown: what a 32-bit or narrower access does. The specification defines 64-bit access only (table 26 text); would be settled by a 32-bit read and write of a register on a real O2.
- The 64 KiB audio block repeats its registers to fill the block: the specification says
  existing registers are repeated to fill each block ([mace] 181) and does not give the period
  (established for the repeat; the period, 128 bytes or 16 KiB, is unknown). IRIX reads the
  status word through the copy 16 KiB up, at `0x1f304018`, to flush write buffering
  ([the MACE page](../mace/coverage.md)). Settled by: reading a register at 0x80 and 0x4000 above
  its address on a real O2 after changing it.
- Three stereo DMA channels: one stereo input (capture) and two stereo outputs
  (established, [mace] 61). The blocks sit at `0x20` (capture), `0x40`
  (playback 1) and `0x60` (playback 2), each with control, read pointer, write
  pointer and depth at +0, +8, +0x10 and +0x18 (established, [mace] table 26).
- **Channel labels conflict.** The ring IDs in table 35 and the timer table
  call the `0x40` block output channel #1 and the `0x60` block #2. Tables 26 and 27 and the interrupt
  table call them output channels #2 and #3. The block offset, the ring page number and
  the timer pair addresses agree with one another, so this page and the defs
  use the block offset. The printed numbers are not reconciled (unknown which
  label is meant).

### Codec command and response

- The command word repeats on every serial frame until it is replaced. A write
  reloads the codec every frame. A read request makes the codec's reply appear
  in the response register (established, [mace] 63, table 28).
- The command's register address field (bits 23:17) should be left at the codec's channel
  status word register when software is not reprogramming the codec, so the codec keeps
  returning its status word for the interrupt mask to test (established, [mace] 63, table
  28). The reset value reads register 0. The field is seven bits where the AD1843 address is five; what
  the codec does with a nonzero upper pair is unknown (would be settled by writing such an address to a real O2 and reading the response). The IRIX driver does not leave the field at the status word: after every codec register write it parks the repeating command on a read of codec register 1, the underrun and peak register, which clears on read (established, `write_codec_reg`).
- The response register holds the last 16-bit word the codec returned,
  whichever register was addressed (established, [mace] 63, table 30).
- The codec-present bit is set while the serial clock runs, so it shows that
  a codec is attached and clocking, not that it has been configured (established,
  [mace] 62, table 27).

### Interrupts

- Every audio cause is a read-only bit in the peripheral status register at
  `0x1f310010`, bits 0 to 7, and the group drives CRIME interrupt slot 6
  (established, [mace] 125 and 147). Bit 0 is the codec response, bit 1 the volume latch, bits 2, 4 and 6 the capture and playback 1 and 2 thresholds, and bits 3, 5 and 7 the capture overflow and playback 1 and 2 memory errors (established, [the ISA register file](../mace_isa/registers.toml)). The CRIME side is already recorded in
  the CRIME unit in the crime repository as `IP5_CAUSES` bit 6.
- Software reads the peripheral master status, dispatches to the audio
  subsystem, and that subsystem clears its own cause (established, [mace] 61,
  section 3.2.1).
- A threshold cause follows the ring level set by its threshold field. Channel
  reset holds the channel's interrupt output inactive (established, [mace] 64,
  table 33).
- The codec-response cause is set when the masked bits of the last response
  are nonzero (established, [mace] 63 and 125, table 29).
- Capture has its own error cause, bit 3 of the peripheral status register,
  "Audio Stereo Input #1 DMA FIFO Overflow Error": the internal DMA FIFO
  overflowed, DMA has stopped, fatal error (established, [mace] 125, slot 6
  index 3; the bit is `audio_capture_overflow` in the ISA unit). Playback
  channels 1 and 2 have the matching memory-error causes at bits 5 and 7.
- The volume cause is latched on a rising edge of either push-button input. The
  two latches, bits 24:23 of the control register, are ORed into one level-sensitive cause. Software
  clears a latch by writing zero to its bit (established, [mace] 62, table 27); that
  writing one keeps it follows from the bit being read/write (inferred). The table
  does not say which button drives which bit.
- **Bit 24 is volume up and bit 23 volume down** (established from software: `a3_do_volume` in `a3_dd.o` adds a gain step for
  bit 24 and subtracts one for bit 23; OpenBSD `mavbreg.h` names `0x01000000` `VOLUME_BUTTON_UP` and `0x00800000`
  `VOLUME_BUTTON_DOWN`, and its `mavb_button_repeat` lowers DAC1 attenuation for up; Linux `sgio2audio.c` does not handle
  the buttons). The front of the O2 has one pair labelled "Volume down/up" (established, O2 Workstation Hardware Reference
  Guide 007-3275-003, figure 1-1, page 2). That the button marked up is the one wired to bit 24 follows from the drivers
  (inferred); which end of the pair it is, taken from the label's order as the right-hand one, is inferred too.
- Control register bits 8:2, 15:9 and 22:16 read back the capture write pointer and the two playback read
  pointers, the pointers the engines own (established, [mace] 62, table 27).

### What IRIX does with the causes

All addresses are text offsets in `a3_dd.o` unless `kdsp_di.o` is named.

- The driver installs one handler, `a3_err_intr` at `0x2618`, on CRIME slot 6 (`a3_start_subsys` calls
  `setcrimevector` at `0x378`) (established).
- The handler reads the peripheral status register (`0x262c`) and tests only bit 1, the volume latch (`0x2638`).
  With the bit clear it returns (`0x263c` to `0x269c`). With it set it removes bit 1 from the peripheral mask
  (`0x2644` to `0x2668`) and schedules the volume routine `a3_do_volume` (`0x268c`), which adds bit 1 back once
  the buttons are released (`0x21a0` to `0x21c4`). It has no branch for bit 0 or bits 2 to 7, so it does nothing
  for capture overflow or a playback error (established).
- The audio bits the driver adds to the mask at `0x1f310018` are bit 1 alone. The word is `2` in the device
  record's initial data (offset 480), ORed in by `a3_start_subsys` (`0x388` to `0x3b8`), cleared to zero first if
  a volume latch cannot be cleared (`0x420` to `0x430`), and removed by `a3_shutdown` (`0x26e4` to `0x270c`).
  So the threshold causes (2, 4, 6) and the error causes (3, 5, 7) are never enabled (established; the other
  writers of the mask, listed on [the MACE page](../mace/README.md), set bits outside 0 to 7).
- The driver still fills each channel's threshold field: `a3_create_device` picks 6 (full) for capture and 4
  (empty) for both playbacks (`0xc18`, `0xd90`, `0xda8`, stored at `0xcb4`), and `a3_start_dma` writes it with DMA
  enable (`0x2a2c` to `0x2a3c`; `0x2c0` capture, `0x280` playback) (established). With the causes masked this
  interrupts nothing.
- Ring progress is polled. `kdsp_timercallback` (`kdsp_di.o` `0x0`) calls `a3_update_subsys` (`0x2df8`), which
  reads the control register and takes the three engine pointers from its alias fields (`0x2e10` to `0x2e58`),
  then `a3_update_dev` (`0x2e6c`) and `a3_writeback_rb` (`0x2f4c`), which turn them into ring progress and write
  the software-owned pointer (`0x2f8c`). None of these reads the peripheral status register, and `kdsp.a` never
  forms an address in the MACE audio or peripheral blocks (established).
- **Nothing restarts a running channel.** The only channel-reset pulse is in `a3_start_dma` (`0x29dc` to `0x2a04`:
  write `0x400`, wait 5 us, write 0), on the path taken when the driver's running flag is clear. With the flag set
  it re-reads the hardware pointer and rewrites the software pointer (`0x2930` to `0x2990`). `a3_stop_dma`
  (`0x2ab8`) writes 0, which freezes the channel without resetting it. The framework calls start when it makes a
  connection (`connlist_insert`, `kdsp_di.o` `0x89fc`) and stop when it deletes one (`connlist_delete1`,
  `0x91ac`) (established). A channel the engine stopped with a fatal error would therefore stay stopped until its
  connection is closed and another one starts it (inferred from these paths).
- A playback underflow is not detected either: the driver has no test for one, and the specification assigns it
  no peripheral status bit (established for the driver; [mace] 125 lists only threshold and memory-error causes
  for playback).

## DMA rings

- Ring address: the shared base in bits 31:15 of the ring-base register, then
  the ring ID in bits 14:12, then the block index in bits 11:5, then five zero
  bits. Ring ID 0 is capture and IDs 1 and 2 are the two playback channels
  (established, [mace] 65 and 66, table 35). Each ring is 4 KiB and holds 128
  blocks of 32 bytes.
- Empty is read equal to write. Full is write equal to read minus one, so one
  block is never used (established, [mace] 66).
- Ownership: capture owns the write pointer, and each playback channel owns
  its read pointer. Software owns the other pointer of each channel
  (established, [mace] 66). The register tables mark both pointers read/write,
  so whether an engine-owned pointer ignores software writes while DMA runs is
  unknown.
- DMA starts as soon as software moves the software-owned pointer off empty
  or full, provided DMA is enabled (established, [mace] 66).
- Playback reads four 64-bit items from memory in one transaction (established, [mace] 65).
- Playback with an empty ring sends zero stereo pairs to the codec. This holds
  whatever the DMA state is, so the outputs stay quiet until software fills a
  ring (established, [mace] 66).
- A playback underflow, where the ring is not empty and the outgoing FIFO was
  not refilled in time, is fatal. No pointer moves, DMA does not restart on
  late data, and only a channel reset clears it (established, [mace] 66).
- The capture error is the internal DMA FIFO overflowing: "DMA has stopped, fatal error" ([mace] 125, peripheral
  status bit 3) (established). The specification names no latch-clearing write for bit 3; the status register
  is read-only and audio causes are cleared inside the audio block ([mace] 62). Channel reset, which flushes the
  FIFOs and drops the channel's interrupt output ([mace] 64, table 33), is the only documented way out (inferred).
  The Linux driver handles the cause by stopping the channel and starting it again with a reset pulse
  (`snd_sgio2audio_error_isr`, `snd_sgio2audio_dma_start`; established, [linux]).
- **A full capture ring is not that error** (inferred). The specification treats full as an ordinary state: DMA
  starts again by itself when software moves its pointer off full ([mace] 66), and MSC keeps counting pairs
  while the ring is full ([mace] 63). Its fatal FIFO case for playback is likewise a ring that could be serviced
  but was not refilled in time ([mace] 66), and its video FIFO overflow is memory failing to keep up with the
  stream ([mace] 35 and 36). So while the ring is full the write pointer holds one block short of the read
  pointer, the full-threshold condition is true, pairs that do not fit are lost, and capture resumes when the
  read pointer advances. Bit 3 is for the engine failing to drain its FIFO into a ring that has room.
- For the IRIX driver a full ring is harmless apart from the lost samples: it sees 4,064 bytes waiting, copies
  them and moves the read pointer (inferred from the polled path above).
- Unknown: the capture FIFO depth, how long memory must stall to overflow it, and whether pairs that arrive
  during a full ring are dropped or partly held. The audio, peripheral and interrupt chapters of [mace] were
  searched, and no shipped driver read here reads bit 3 other than Linux's handler.
- Channel reset holds the control register at `0x400` and clears the registers,
  the FIFO and the MSC count. Disabling DMA freezes the channel state without
  changing it (established, [mace] 64, table 33).

## Sample words in memory

- A capture word is 64 bits and holds one stereo pair. Bits 55:40 carry the
  left sample and bits 23:8 the right. Bits 63:56 and 31:24 hold the sign
  extension of each sample. Bytes 39:32 and 7:0 are `0xff` tags (established, [mace] 65).
  Capture writes four pairs, 32 bytes, in one memory transaction
  (established, [mace] 65).
- A playback word has the same sample positions. Bits 39:32 and 7:0 are ignored
  (established, [mace] 65).
- Clipping applies to playback only: each 24-bit sample read from a ring is
  clipped to 16 bits on the way to the codec; capture words carry the sign
  extension and have no clip step. The 24-bit sample is bits 31:8 of the right
  slot. The published test compares bit 31 with bits 30:24, and when they
  disagree the 16-bit output is all ones (established, [mace] 65, sections 3.5.2
  and 3.5.2.1). The text names only the right slot's bits; the left slot
  (bits 63:40, test bit 63 against 62:56) is the same rule at the same offset
  (inferred). The test is not an ordinary signed-overflow check. The rule is
  reproduced as printed. Whether silicon behaves this way for every input is
  unknown. The codec's own 16-bit saturation in its mixer is a separate
  codec behaviour, not this rule.

## Serial link

- The codec is the bus master. It supplies SCLK and SDFS, and MACE does not
  generate them (established, [mace] 61 diagram and [ad1843] bus-master pages).
  Master mode is selected by tying the codec's BM pin high; low makes it a slave
  ([ad1843] 10, pin table). So the O2 board ties BM high (inferred from the
  specification's diagram; the strap itself is on the board schematic, not held).
- Each serial slot is 16 bits, most significant bit first. SCLK is 12.288 MHz
  after reset and 16.384 MHz when register 26 bit 7 (SCF) is set
  (established, [ad1843] serial pages).
- Register 26 bit 6 (FRS) sets the frame: 32 slots per SDFS frame when clear,
  16 when set. SDFS is SCLK divided by 16 times the slot count, so 24 kHz for
  12.288 MHz SCLK and 32 slots (established, [ad1843] serial pages).
- Ownership groups are six slots, at slots 0 to 5 and, in 32-slot mode, at
  slots 16 to 21. The group rate is SCLK divided by 256, so 48 kHz at 12.288 MHz
  (established, [ad1843] serial pages).
- Slot roles in each group (established, [ad1843] serial pages):

  | Slot | Into the codec | From the codec |
  |---:|---|---|
  | 0 | address, read/write and DAC valid bits | ADC valid bits and DAC requests |
  | 1 | register write data | delayed register response |
  | 2, 3 | DAC1 left and right | ADC left and right |
  | 4, 5 | DAC2 left and right | reserved, zero |

- The codec takes a playback pair only when it asked for that channel. The
  request depends on how full the codec's four-pair FIFO is, including a valid
  write in the same group (established, [ad1843] serial pages).
- Phase registers report the work still pending at the start of master slot 0.
  Pages 39, 42 and 45 give this (established, [ad1843] 39, 42, 45).
- Unknown: the exact response latency in 32-slot mode, where six-slot ownership repeats halfway through a frame;
  would be settled by a logic analyser on the codec's serial link.

## Reset and startup

- RESET must be held low for at least 100 ns, with the BM pin tied to select
  master or slave mode (established, [ad1843] 52, start-up sequence). RESET powers
  the codec down asynchronously and PWRDWN does it synchronously and quietly.
  Without a crystal, PWRDWN needs a 24.576 MHz clock on XTALI for at least 5 ms
  (established, [ad1843] 10, pin descriptions).
- A hardware RESET or PWRDWN returns every register to its reset value and blocks
  writes (established, [ad1843] register pages 28 to 50).
- INIT usually clears 400 to 800 µs after reset release with the reference
  present (established, [ad1843] 28 and 52; the data sheet gives no maximum).
- Clearing PDNI starts converter startup. PDNO stays asserted until startup or
  power-down completes. Power-down takes 5 ms (established, [ad1843]
  initialisation text).
- Calibration: a hardware reset or power-down clears the calibration, and the
  startup that follows always runs an autocalibration cycle regardless of the
  auto-calibration bit (established, [ad1843] 15 and 52).
- Startup durations: leaving power-down takes approximately 470 ms, 474 ms when
  an autocalibration cycle runs, and the autocalibration cycle takes approximately
  4 ms (established, [ad1843] 10, 15, 49 and 52). The codec figures are typical
  and approximate; the datasheet gives no tolerance (unknown).
- A converter starts on a conversion edge after the sixth SDFS rising edge following its enable
  ([Power and clocks](#further-codec-and-controller-facts)); no time figure beyond that is published.

## PROM start-up codec writes

What the PROM 4.18 chime does to the codec before it plays, in order (established, the shipped image
`prom/ip32prom-4.18.image`: the chime routine `0x81000994` calls the codec set-up at `0x81001590`, which reads with
`0x810017f4` and writes with `0x81001878`; data sheet meanings from [ad1843]). "Command" is the 64-bit value stored in
the codec command register `0x1f300008`, the register number shifted left 17 bits, ORed with the value; bit 16 marks a read.
Saved values come from the PROM's table of codec reset values at `0x81054330`.

| Step | Access | Value | Wait after |
|---|---|---|---|
| 1 | control `0x1f300000` | `1` (codec reset) | 1 µs |
| 2 | control | `0` | none |
| 3 | read register 0: command `0x010000`, then read `0x1f300018` | | 168 µs between the two |
| | while bit 15 (INIT) is set | two more reads, 500 and 300 µs later, then give up | |
| 4 | register 26 (command `0x340595`) | `0x0595`: 16-bit formats, 16.384 MHz serial clock, ADC lock | 84 + 294 µs |
| 5 | register 28 (`0x384400`) | `0x4400`: converter power-down cleared | 64 + 480000 µs |
| 6 | read register 0 | if bit 14 (PDNO) is set, one more read 100 ms later, then give up | |
| 7 | register 25 (`0x324000`) | `0x4000`: DAC mix mode | 64 µs |
| 8 | register 27 (`0x3603d3`) | `0x03d3`: both DACs, ADCs, analog section, analog mix, headphone driver | 64 µs |
| 9 | register 4 (`0x080808`), only with a nonzero `audiopass` variable | `0x0808` | 64 µs |
| 10 | register 28 (`0x387c00`) | `0x7c00`: clock generators 1 to 3 on | 64 µs |
| 11 | register 15 (`0x1e0d0a`) | `0x0d0a`: DAC1 on generator 1 | 64 µs |
| 12 | register 17 (`0x2284d0`) | `0x84d0`: generator 1 at 34000 Hz | 64 µs |
| 13 | register 9 (`0x120000` OR the value) | `n << 8` OR `n`, `n = 17 - volume / 17`: DAC1 gain, both mutes clear | 64 µs |
| 14 | register 10 (`0x140000` OR the value) | the same value | 64 µs |
| 15 | register 8 (`0x108800`) | `0x8800`: the reset table's `0x8860` with bits 6:5 cleared | 64 µs |

- **Yes, the PROM clears the speaker and headphone mutes.** Register 8 bit 6 is MNOM, the mono (speaker) output mute, and
  bit 5 is HPOM, the headphone mute; 1 mutes (established, [ad1843] page 33). Step 15 writes both as 0, after the converters
  are out of power-down, so the write is accepted. No later PROM codec write exists, and the command keeps repeating while the
  tune plays.
- The routine writes nothing to the codec when the codec-present bit is clear or `volume` parses to 0, and stops early when
  step 3 or 6 gives up.
- It never writes the interrupt mask register. After step 15 it programs the ring base, resets playback channel 1, waits 1 ms,
  enables DMA and feeds the ring.
- Step 3 has the IRIX driver's delays and limits, but the PROM sends the read command before each read, where the IRIX
  driver's first read sends none. The first answer is taken 168 µs after the command, sooner than the 400 µs lower bound
  for INIT, so it can be a stale word ([the revision read](#the-revision-hinv-prints)).

## The revision hinv prints

IRIX 6.5.30 reads the number once, in `a3_probe` of `a3_dd.o` (established, the object, `0x10` to `0xe8`): it checks
the codec-present bit, holds the codec reset bit for 1 µs, releases it, writes the command `0x10000` (read register 0),
waits 168 µs, reads the response register `0x1f300018` and passes bits 3:0 to `add_to_inventory`. `hinv` prints them as
`version A3 revision N`. There is no INIT poll, PDNO poll or calibration wait before this read; `a3_init_codec` runs later
and does not update the inventory.

- The data sheet calls bits 3:0 of register 0 the revision, `0001` for the first version of the part (established, [ad1843]
  page 28). No revision `0000` is defined, so a printed 0 is not a value the codec reported for register 0 (inferred).
- A master-mode codec has its serial interface down while initialising, which lasts usually 400 to 800 µs after reset release
  (established, [ad1843] pages 28 and 54). At 168 µs the response register therefore still holds the last word received before
  the reset (inferred: the specification gives the codec reset bit no effect on that register, table 27). So N depends on
  history and timing, not only on the silicon (inferred).
- After a PROM chime the last command is the register 8 write of `0x8800`, which repeats, so the word is `0x8800` and N is 0
  (inferred). The register resets to 0 (table 30), which also gives 0 when nothing has read the codec since system reset.
- N is 1 if the codec has answered by 168 µs, or if the word left over is an earlier register 0 read (`0x4001` or `0xc001`)
  (inferred). Which of these happens on the machines that print 1 is unknown; reading `0x1f300018` just before the reset,
  or a logic analyser on the serial link, would settle it.
- OpenBSD waits 800 µs after reset release before reading register 0 and prints revision 1 on the one public capture
  (established, `mavb.c`, and [the AD1843 page](../ad1843/README.md)).
- For a model (inferred): keep the response register across a codec reset, send nothing from the codec while INIT is set, and
  do not special-case the revision. A boot after the PROM chime then prints 0 and a driver that waits reads 1.

## Sample rates

- Selector 0 is a fixed 48 kHz clock. Selectors 1 to 3 are generators 1 to 3
  (established, [ad1843] register 15, pages 28 to 50).
- Clock generator per converter in the IRIX driver ([a3], established; every `write_codec_reg` call site of
  the object was listed and only the one in `a3_init_codec`, a call of the inner `do_write_codec_reg` at `0x1094` to `0x1098`, names register 15). That one
  write is `0x0d0a`: DAC1 selects generator 1 (registers 16 to 18), both ADC channels select generator 2 (registers 19 to
  21) and DAC2 selects generator 3 (registers 22 to 24); the data sheet's selector table is on page 37. `a3_start_subsys`
  (`0x138`) creates one clock generator per converter device and gives each its mode register: the playback device
  "AnalogOut" (DAC1) gets register 16, the capture device "AnalogIn" gets 19 and "AnalogOut2" (DAC2) gets 22
  (`a3_create_clockgen` calls at `0x2a0`, `0x2b8` and `0x2d0`; the three `a3_create_device` calls at `0x1a4`, `0x220`
  and `0x260` pass those device names, and `a3_create_ifs` puts the "Speaker" port on the second and "LineOut2" on
  the third, which is what ties "AnalogOut" to DAC1 and "AnalogOut2" to DAC2). So the selection and the rate programming agree, and no later code
  moves a converter to another generator. A rate change goes through `a3_set_clockgen` (`0x2b1c`): with the crystal
  as the reference it writes only that generator's hz register (17, 20 or 23), and for a video reference it writes the
  mode register (16, 19 or 22) with the SYNC-reference and video-lock bits instead (`a3_set_video_rate`, `0x2cd8`). The
  right-ADC selector is the one whose table entry the data sheet misprints (code 1 listed twice), so its generator 2 is
  **inferred** from the left channel and the other selectors. Linux selects differently (DAC2 on generator 2, the ADC
  on generator 3; [linux]).
- Normal rates run from 4 to 49 kHz with all resources on. Rates up to 54 kHz
  need the resource-free mode and either one DAC pair or both ADCs off
  (established, [ad1843] register 27 and the rate text).
- The XTALI pin text asks for an external clock of at least 512 times the
  maximum sampling frequency ([ad1843] 10), while also calling a 24.576 MHz
  crystal right for 4 to 54 kHz; 24.576 MHz is only 512 times 48 kHz. The explicit
  rate conditions above govern here (unknown which the silicon follows).
- Phase work is in units of 1/3000 of a conversion cycle, which is 0.12 degrees.
  Direction 0 advances the phase and 1 retards it (established, [ad1843]
  register pages 28 to 50 and the phase section).
- ADC-to-DAC digital mixing needs the same generator on both sides and an SDFS
  rate at least as high as the conversion rate in bus-master mode (established,
  [ad1843] page 36). At 48 kHz with 12.288 MHz SCLK and 32 slots
  the SDFS is 24 kHz, so that combination is ineligible.

### BIT and CONV rate codes

The low nibble of the generator mode is the BIT code and the high nibble the
conversion basis (established, [ad1843] pages 38, 41 and 43). Values in hertz:

| Code | BIT (low nibble) | CONV basis (high nibble) |
|---:|---:|---:|
| 0 | 2400 | 7200 |
| 1 | 4800 | 8400 |
| 2 | 7200 | 9000 |
| 3 | 9600 | 9600 |
| 4 | 12000 | 11200 |
| 5 | 14400 | 12000 |
| 6 | 16800 | 12800 |
| 7 | 19200 | 7200 × 8/7 |
| 8 | 21600 | 9000 × 8/7 |
| 9 | 24000 | 9600 × 8/7 |
| A | 26400 | 12000 × 8/7 |
| B | 28800 | reserved |
| C, D, E | reserved | reserved |
| F | special, only when both nibbles are F | special, only when both nibbles are F |

- For ordinary codes the BIT rate is the table value times the conversion rate
  f, divided by the CONV basis, plus 200 Hz when the P200 bit is set. f includes
  the 8/7 factor when that is selected. The data sheet gives the table values and
  the matching-rate behaviour. The scaling direction and the order of the 200 Hz
  step are this page's reading of them (inferred).
- Code F gives a BIT rate of 128 times f. Whether P200 applies to code F is
  unknown.
- The CONV output is f, or 128 times f when bit 10 (C128) is set. C128 does not
  change BIT (established, [ad1843] pages 38 to 43).
- The BIT and CONV outputs do not pace MACE DMA (established, [ad1843] pages 38 to 43).

## PCM formats and law coding

- Format codes: 0 unsigned 8-bit linear, 1 signed 16-bit two's complement,
  2 mu-law, 3 A-law (established, [ad1843] register 26, page 46 and the format text).
- An 8-bit code occupies serial bits 15:8. Playback ignores the low byte. Capture
  produces zero in the low byte (established, [ad1843] format text).
- Mono DAC mode duplicates the left input and ignores the right (established,
  [ad1843] register 26).
- Mu-law and A-law codes use the G.711 characters, interval by interval, from
  [g711] tables 1 and 2 (inferred: the codec data sheet names G.711 and prints no
  tables).

## Analog routing and levels

- ADC analog source codes 0 to 7 are line, microphone, AUX1, AUX2, AUX3,
  mono input, DAC1 analog output and DAC2 analog output. Each channel selects its
  own source (established, [ad1843] register 2).
- Microphone boost adds 20 dB. ADC gain steps are 1.5 dB per code. Analog mix
  gain is 12 minus 1.5 times the code, in dB. Digital attenuation is 1.5 dB per
  code (established, [ad1843] register 2, the mix registers and the routing text).
- Digital mix attenuation code 63 is a full mute. Digital DAC attenuation code
  63 is finite attenuation, not a mute (established, [ad1843] registers 11 to 14).
- Each mute is separate from its gain (established, [ad1843] registers 3 to 14).
- Line inputs: mode 0 is single-ended and reads the positive input against its
  reference. Mode 1 is differential and reads positive minus negative
  (established, [ad1843] register 28).
- Source 6 reads the DAC1 analog output after its gain and mute. Source 7 reads
  the DAC2 analog output after its gain and mute. The exact physical junction
  relative to the final output stages is not established (inferred).
- The DAC2 contribution into the DAC1 analog mix is taken before the DAC2 output
  gain and mute. The DAC2 mix has its own gain and mute (inferred, [ad1843] page 53
  routing diagram).
- The all-mix mute covers the DAC2, AUX1 to AUX3 and microphone analog
  contributions in the diagram. The prose says it covers more, which conflicts
  with the diagram. The diagram reading is used in the defs as inferred (unknown
  which is right).
- Headphone enable powers only the stereo headphone driver. Its mute is separate
  from the mono-output mute (established, [ad1843] register 27 and the routing text).
- Which codec output serves which stream, as the IRIX driver expects it ([a3],
  established): the `Speaker`/"Speaker/Line Out" port sets DAC1's
  analog gain (register 9) and mutes through register 8, bits 6:5, the mono
  and headphone mutes; the "Line Out 2" port is DAC2's gain and mute
  (register 10). The block diagram on [ad1843] page 53 draws the register 9
  gain stage feeding the LOUT1, HPOUT and MOUT pins and the register 10 stage
  feeding the differential LOUT2 pins (inferred: read from the figure's text,
  the traces not checked against the picture). The two readings agree, which
  makes DAC1 the stream behind the headphone and mono outputs and DAC2 the
  stream behind the LOUT2 pair.
- Inputs: the IRIX line-in port selects ADC source 2 (AUX1), the microphone
  port source 1, and the camera microphone source 0 (the line pins), only on a
  machine with the video board ([a3]; Linux's capture sources `Line`, `Mic`
  and `Cam Mic` use the same codes). So the O2 line input is on the AUX1
  pins (established).
- Start-up register writes the IRIX driver makes ([a3], `a3_init_codec`, `0xef4` to `0x1128`, whole body read;
  established). It resets the codec, copies a 32-halfword default image into its shadow of the
  registers (in the object's `.data`: mixer registers 3 to 7 and the DAC gain registers 9 and 10 muted,
  mono control `0x8868`, ADC-to-DAC mixes muted), waits for the init flag (register 0 bit 15) to clear, then writes,
  in this order: register 26 ORed with `0x595` (format fields set to code 1, serial clock select and ADC transmit lock on),
  register 28 with bit 15 cleared, a 480 ms pause, a wait for register 0 bit 14 to clear,
  register 27 ORed with `0x3d3` (DAC1, DAC2, analog section, **headphone driver**, analog mix and both ADC channels
  enabled), register 4 = `0x0808` only when the `audiopass` boot argument is nonzero (AUX1, the line input, mixed into the
  DAC1 analog path at gain code 8, unmuted), register 28 ORed with `0x3800` (all three clock generators on), register 15 =
  `0x0d0a` (select codes 3 for DAC2, 1 for DAC1, 2 for each ADC channel), registers 9 and 10 with both mute bits cleared
  (gain codes from the default image) and register 8 = 0 (mono-output mute, headphone mute, all-mix mute and mono-input mute
  cleared). So both DACs and the headphone and mono output drivers are live from the first sound; only the mixer
  inputs and the ADC-to-DAC mixes stay muted.
- Port-to-register map in the driver ([a3], `a3_set_analog_out_if_params` `0x1a28`, `a3_write_output_gain` `0x1320`,
  established): the first analog output interface writes its gain to register 9 and its mute parameter to register 8
  bits 6:5 together (mono-output mute and headphone mute), leaving the DAC1 gain mute bits alone; the second writes
  register 10 and its mute sets or clears that register's two mute bits (`0x8080`). A gain write keeps the shadow's mute and reserved bits
  (`& 0xc0c0`), puts the left code in bits 13:8 and the right in 5:0, and sends the framework's minimum-gain sentinel as code 63.
  Nothing else in the object writes an output register: the DAC digital attenuations (11, 12) and the ADC-to-DAC mixes keep the
  default image.
- Published names of the codec outputs and the connectors (O2 Technical Report v1.0, section 5.2.2 and the analog A/V module block
  diagram, printed pages 26 and 31; O2 Workstation Hardware Reference Guide 007-3275-003, printed page 99 and the audio pinout
  figure A-1): the module's codec has four named outputs, Headphone, Speaker, Line Out 1 and Line Out 2, and inputs Line In and
  Microphone. The connectors are a side 3.5 mm stereo headphone jack, side stereo RCA line outputs and a rear 3.5 mm stereo line
  out (the rear jack is absent on the Digital Video Option module, where the report calls it the "rear speaker output jack"), an
  internal speaker output on the rear of the module, side stereo RCA line inputs and a side 3.5 mm mono microphone input. The four
  output names match the four AD1843 output groups by count (LOUT1, LOUT2, HPOUT, MOUT), and the driver's mute pair (mono output and
  headphone together, under the first interface) fits "Speaker" and "Headphone" being the two outputs behind DAC1's pair
  (inferred; the report prints no pin names).
- Output pin to connector. No document held names an AD1843 pin on the board, so the wiring is **unknown** at the
  level of the circuit. The sources point to one reading, **inferred** from four independent clues:
  1. The data sheet's pin list (printed page 9) calls the outputs "Line Output #1" (LOUT1), "Line Output #2" (LOUT2,
     differential), "Headphone Output" (HPOUT) and "Monaural Line Output" (MOUT). The report's codec box lists four
     outputs, Headphone, Speaker, Line Out 1 and Line Out 2 (p. 31, figure 5-3), and the two line-out numbers match the
     data sheet's.
  2. The IRIX driver pairs them with converters. The first output port ("Speaker", "Speaker/Line Out", on the device
     "AnalogOut") drives DAC1's gain and the mono and headphone mutes. The second ("LineOut2", "Line Out 2", on
     "AnalogOut2") drives DAC2's gain only ([a3], `a3_start_subsys` and `a3_create_ifs`). The data sheet's routing
     diagram (page 53) feeds DAC1's stage to LOUT1, HPOUT and MOUT and DAC2's to LOUT2, so Headphone, Speaker and Line
     Out 1 share DAC1 and Line Out 2 is DAC2.
  3. The Digital Video Option module's codec box lists one Line Out (report p. 34, figure 5-5) and the report says it
     lacks the rear speaker output jack (p. 26). The analog modules list Line Out 1 and Line Out 2 and have that jack
     (pp. 26 and 31). The extra output is therefore the rear jack.
  4. The hardware reference guide gives the connectors: side RCA stereo line in and out, a side 3.5 mm headphone jack, and
     a rear 3.5 mm stereo line out (007-3275-003, pp. 99 and 100, figure A-1). The report's specification list also calls
     the internal speaker mono (p. 60), which fits MOUT.

  Reading: side headphone jack on HPOUT, internal speaker on MOUT, side RCA line out on LOUT1, rear 3.5 mm stereo jack on
  LOUT2 (a differential pair, so the board converts it). Not decided by any source: the circuit between pin and
  connector, whether the speaker amplifier takes MOUT or a stereo pair (the report's block text says "stereo" on
  p. 26 and "mono" on p. 60), and whether the side and rear line outs share a DAC (the driver's two ports say they do not).
  Routes tried: the data sheet, the technical report, the hardware reference guide, `a3_dd.o` (whole init, port and
  output paths), the Linux driver's port names, and `libaudio.so` (no jack names in its strings). The audio panel
  binaries (`apanel` and kin) are not in any held install, so their labels could not be read.
- The PDMNFT input, when high with the analog mixer off, lets the MIN input feed
  through to the mono output. When low it mutes that feed-through
  (established, [ad1843] pin text). The board wiring of this input is not
  established.
- Gain changes on a DAC take effect at a zero crossing or after a timeout when
  the timing bit is 0, and at the register write when it is 1 (established,
  [ad1843] register 8). The timeout is 384 conversion samples on page 14
  (8 ms at 48 kHz, 48 ms at 8 kHz) and 10 to 12 ms in the register 8 text on page 33; the two agree only
  near a 32 to 38 kHz rate and the sources do not reconcile them (unknown).
  Settled by: timing a gain step on a real O2 with an input that never crosses zero,
  at two sample rates.
- DAC mix mode combines the two DAC contributions into one stream before
  conversion. Changing the mode needs both DACs off (established, [ad1843]
  register 25 and the constraints text).

## Digital ADC sources and filters

- Register 25 digital ADC sources: 0 is the analog ADC, 1 is reserved, 2 is the
  DAC1 digital stream and 3 is the DAC2 digital stream, selected per channel
  (established, [ad1843] page 46).
- The resample filter and the DAC mix mode change only while the converters
  they affect are off (established, [ad1843] register 25 and the constraints text).
- Enhanced resampling needs DAC2 off (established, [ad1843] register 25 and
  the constraints text).

## Power and register writes

- While converter power-down is set, registers 1 to 15, 25 and 27 hold their reset
  values and reject writes. Registers 16 to 24, 26 and 28 stay writable, subject
  to their own rules (established, [ad1843] register pages 28 to 50).
- Clearing a DAC's enable clears its underrun flag, and clearing an ADC's enable
  clears its peak flag (inferred, from the power-domain notes in [ad1843] pages
  28 to 50).
- Register 1 reads return the status and clear it. A write of any value clears it
  too (established, [ad1843] register 1). It is not write-one-to-clear.
- Peak levels, in increasing order: more than 1 dB below full scale, within
  1 dB below, 0 to 1 dB above, more than 1 dB above. A field keeps the largest level
  since its last clear (established, [ad1843] register 1).

## Time stamps

- MSC is the sample pair count and UST is the 960 ns counter. Each counted
  event snaps UST and increments MSC (established, [mace] 61 and 63; UST is
  the counter on page 147).
- MSC counts when the codec delivers or requests a pair, including when the ring
  is full or empty. It does not count in the channel reset state. MSC is writable
  (established, [mace] 63).
- Playback MSC counts each DA request from the codec (established, [mace] 63
  and [ad1843] pages 20, 22 and 24).
- Pair addresses: capture at `0x1f340020`, playback 1 at `0x1f340028` and playback
  2 at `0x1f340030`. A 64-bit read returns MSC in bits 63:32 and UST in bits 31:0
  (inferred: the IRIX driver reads it so, against the figure on [mace] 63; see
  [the word order](../mace_timer/README.md#time-stamp-pair-word-order)).

## Codec topology

- **Sync inputs.** SYNC1 to SYNC3 are clock inputs to the codec's three phase-locked loops; clock generator n locks only to
  SYNCn, and the pins are ignored while a rate is programmed directly (established, [ad1843] pages 9 and 37 to 43). The MACE
  specification wires Sync[1] to the video output's horizontal sync, Sync[2] to the video input's (A or B) horizontal sync and
  Sync[3] to an external sync source (established, [mace] 66, table 36; its block diagram writes Sync[2:0]).
- Table 36's numbers are the SYNC1 to SYNC3 pin numbers (inferred: the same names, and the driver agrees). `a3_dd.o`
  offers generator 1 "Internal Clock" or "Video Out Clock" and generator 2 "Internal Clock" or "Video In Clock", the video
  choices only with the video board, and offers generator 3 the internal clock alone (established, `a3_create_mclks` and
  `a3_create_clockgen`). What feeds the external input on the board is unknown: the MACE specification, the IRIX driver and
  the O2 hardware guide name no connector; an audio board schematic would settle it.
- **XCTL0 and XCTL1.** Two pins that follow register 28 bits 8 and 9, for "signaling or controlling external logic"
  (established, [ad1843] pages 8 and 50). They reset low. The PROM writes register 28 as `0x4400` and `0x7c00`, and the IRIX
  driver's only register 28 writes are the two in `a3_init_codec`, from a saved word with both bits clear, so O2 software
  leaves them low (established); no Linux or OpenBSD O2 code sets them, and nothing reads them back. What they connect to
  is unknown: searched the data sheet, the MACE specification, the IRIX driver, the PROM, the Linux, OpenBSD and NetBSD
  drivers and the O2 hardware guide. Continuity from the two pins on an audio board would settle it. A model needs no effect
  for them (inferred).
- Board photographs identify an AD1843JS on an analog option board
  (AV1, 030-0728-004, rev C) and a digital board (AV2, 030-1223, rev B). The
  photographs are not stored in this repository. The link from these boards to the O2 board
  is not established (inferred for the chip identity, unknown for the
  connection).

## Byte order

- The bus between CRIME and MACE is big-endian only, with no switch: a 64-bit word is sent as bytes 0 to 7 with
  byte 0 at bit 63, high word first (established, [mace] 170, section 10.1.1.1 and figure 12). Registers are
  64-bit words reached with 64-bit transfers (established, [mace] 62).
- A sample word in a ring therefore holds, from the lowest address: byte 0 sign extension, bytes 1 and 2 the
  left sample (high byte first), byte 3 the `0xff` tag, byte 4 sign extension, bytes 5 and 6 the right sample,
  byte 7 the `0xff` tag (inferred: the sample figure on [mace] 65 mapped onto the byte order of figure 12, [mace] 170; no page prints the memory byte order of a ring word).
- The codec side is not byte ordered: each 16-bit slot is sent most significant bit first (see Serial link).

## Bring-up sequence

- The spec gives no start-up sequence for the block. What software does is below, each established.
- Reset state: the codec reset bit is 1 (the codec is held in reset) and every ring channel is in reset
  (established, [mace] 62 and 64, tables 27 and 33).
- IRIX 6.5.30 probe (`a3_probe`, read in full): read the control register and give up when the codec-present bit
  is clear; write 1 to it, wait 1 microsecond, write 0; write `0x10000` (a read request for codec register 0) to the
  command register, flush the write buffer, wait 168 microseconds; read the response register and keep its low four
  bits as the codec's hardware-inventory value (established, `a3_dd.o`; see
  [the kernel audio-driver survey](../../software/kernel/audio-drivers.md#per-driver-notes)).
- Linux (`sgio2audio.c`, `snd_sgio2audio_create`): check the codec-present bit; pulse the codec reset bit
  (1, 1 microsecond, 0), sleep 1 ms; write the physical ring base into the peripheral ring-base register (see
  [mace_isa](../mace_isa/registers.md)); then program the codec register by register (established, [linux]).
- Linux codec register access: write the command word, read the register back to flush the bus, wait 200
  microseconds, then read the response register for a read (established, [linux]
  `read_ad1843_reg`, `write_ad1843_reg`). The spec says the command repeats every frame, so the wait is the
  driver's margin and not a spec figure.
- Starting a channel (Linux `snd_sgio2audio_dma_start`): set the channel reset bit, wait 10 microseconds, clear it,
  pre-fill a playback ring, then write DMA enable together with a 50 per cent threshold (established,
  [linux]). Stopping writes zero to the control register, which freezes the channel without resetting it.
- The ring base must be set before DMA is enabled: the rings are at the base in the peripheral block plus a
  per-channel page (established, [mace] 65 and 66, table 35).
- The IRIX probe and NetBSD `mavb_attach` read bit 1 before writing the control register and give up when it is
  clear (established), and the audio driver attaches on real O2s (established, public dmesg captures
  dmesgd-2432 and dmesgd-5290). The spec resets the bit to 0, so the serial clock must already run during the
  power-on reset (inferred). Why is unknown.

## Revision differences

- The MACE 2.0 specification describes one audio interface. Its audio chapter, revision history and bug list
  record no difference between MACE 1.0 and 2.0 for audio. The revision-gated items it lists are in the PCI
  host bridge (bug list for revision 0, printed page 167), the Ethernet block (an implementation revision field,
  see [the Ethernet page](../mace_ethernet/mace-ethernet.md)) and a revision code in the video hardware
  configuration word, so no audio difference is documented (established for the document, [mace] 57 to 59 and 167).
- Unknown: whether the audio block of MACE 1.0 differs from 2.0 in behaviour; would be settled by the MACE 1.0
  specification, which is not held, or by a first-revision O2 audio register capture.
- Codec silicon revision: register 0 resets to revision code 1 in the data sheet (established, [ad1843] 28), and a public OpenBSD boot capture of an O2 prints `AD1843 rev 1` (established for that machine, [the AD1843 page](../ad1843/README.md)). Whether other units or later steppings differ is unknown (see Open questions).

## Software expectations and workarounds

- The IRIX audio driver enables and tests the volume cause alone and polls the ring pointers
  ([What IRIX does with the causes](#what-irix-does-with-the-causes)).
- Workarounds: Linux restarts a channel from its error handler by disabling it, pulsing channel reset and enabling
  it again, and pads each codec access with a 200 microsecond wait. No published errata for the audio block exists
  in the MACE 2.0 specification (no errata section, [mace] 167 lists host-bridge bugs only), so the list of
  errata is the two driver behaviours above (established).

## Further codec and controller facts

Ratings: the AD1843 REV.0 data sheet's own statements are established as statements, and orderings derived from them are inferred. Page
numbers are given where they were recorded. The 2026-12-24 cold read re-checked the INIT and register 1 text (AD1843 page 28) and the gain-timing text (pages 14 and 33); the other items were not re-checked against the data sheet text.

**Controller.** The PROM 4.18 start-up chime routine reads control bit 1 (codec present) before writing the control register and gives up if it is
clear, like the IRIX 6.5.30 probe and NetBSD `mavb_attach` (established). The PROM programs ring base `0x01100000` and IRIX `0x032d8000`, both
below `0x40000000`; the PROM leaves audio output 1 enabled when the chime ends and IRIX moves the ring base during early boot while audio DMA is
enabled (inferred from emulator runs of the images, not traced in them, and not hardware evidence). Ring thresholds in channel control bits 7:5 (MACE p. 64, Table 33). Table 33 gives the direction (established): input channels fire at or above the level, output channels below it. It prints 25, 50 and 75 per cent with no block counts, so the block counts are arithmetic on the 128-block ring (inferred):
capture 1, 2, 3 mean depth at least 32, 64, 96 blocks and playback 1, 2, 3 mean depth below 32, 64, 96 blocks; 4 empty, 5 nonempty, 6 full, 7 not full;
the causes are levels recomputed after pointer or control changes and DMA, and channel reset suppresses the output. Unknown whether the MSC sample-pair count
continues while DMA is disabled: the specification says disabling DMA freezes channel state ([mace] 64) and that MSC counts on every codec delivery or request except in
the reset state ([mace] 63), which reads as counting continuing with DMA disabled and only channel reset stopping it, and neither is verified. Would be settled by reading the stamp counter with DMA disabled on
hardware. The interrupt table lists a memory-error cause for each playback channel but none for capture, whose only error cause is the FIFO overflow
([mace] 125; whether a capture memory failure is reported through bit 3 is unknown, settled by faulting a capture ring write on a real O2). Unknown: how a partial ADC-valid pair is stored and stamped; the mono sum
coefficient (the publication gives none); whether the physical codec suppresses the all-zero law code; the physical DMA FIFO depth and playback refill
latency. The last two would be settled by the codec's own data sheet and by underflow timing on a real O2.

**Command path.** A codec register write returns the register's former contents in the delayed slot-1 response, not an echo of the written value, and a
command can return the former value for a read or a write (inferred). Reading the controller's response buffer (offset `0x18`) performs no codec access
and clears no codec status; a register 1 read snapshots and clears at the transaction, not at the host read. The frame sync pulse (SDFS) occurs one
SCLK period before the frame starts; the frame-rate select gives 16 slots per frame with one six-slot ownership group at slots 0 to 5; "following
frame" for register responses is ambiguous in 32-slot mode because ownership repeats halfway through a frame (established, data sheet statements). The
sample-clock-format bit (register 26 bit 7) takes effect at the first safe boundary after the sixth owned slot; a frame-rate change with the
format-lock bit clear takes effect after the current frame and with it set changes the current frame immediately; the exact delay and arbitrary-phase
changes are unestablished (inferred). Ordinary register writes take effect only after the group's six owned slots complete, the command being latched at
the start of the group's control slot (inferred). In master mode the serial interface is unavailable while INIT is asserted, and INIT blocks control
writes (established, data sheet).

**Power and clocks (established as data sheet statements unless marked).** Register 3 stays at default when DAC2 analog mix, DAC2 or analog resources are
off; registers 4 to 7 and register 8's upper mono-mix byte stay at default when analog mixing or analog resources are off; registers 9 and 10 stay at default
when analog resources or the respective DAC are off. A disabled generator holds its phase register at zero while other rate and mode words keep state. A
power-down request cannot reverse an in-progress transition. After one successful start-up a software power-down retains calibration; a later start-up takes
470 ms with autocal clear or 474 ms with it set; a power-down requested during start-up waits for start-up and calibration to finish, so about 479 ms in all;
the reference clock must stay present throughout, and a pending transition can be interrupted only by asynchronous reset (inferred; the data sheet's prose
and less-than labels do not give precise maxima). Converters start only on a conversion edge after the sixth SDFS rising edge. A DAC disable stops requests
immediately; an ADC disable finishes the current group's serial delivery; mixer paths activate in their enabling frame (inferred). Phase adjustment runs at a
3.072 MHz cadence (cadence, not displacement); a new write replaces the remaining magnitude and direction even if identical; direction is kept when magnitude
reaches zero; phase work is held while the generator reference is the SYNC pin, and enabling a converter does not restart its generator (inferred). A generator
locked to SYNC retains its last rate on loss of reference within the stated plus or minus 1 per cent; lock acquisition and exact holdover are not specified. At
24.576 MHz the internal conversion rate is the Hz register times the 8/7 factor when selected (inferred).

**Filters.** The resample-filter selection changes only with all converters disabled, the DAC-mix selection only with both DACs disabled and an individual
filter only while its channel is off. In ordinary filter mode an enabled converter selecting its modem filter must run at an actual conversion rate at or below
24 kHz (multipliers included). Enhanced resampler mode ignores the individual selections; enhanced resampling with DAC2 enabled is unsupported because DAC2's
resources are sacrificed (established, data sheet pp. 16 and 45).

**Routing (inferred from the page-53 diagram and register pages 28 to 50).** The FIFO plus selected ADC digital mix passes digital attenuation and mute
(registers 11, 12), then the DAC-mix selection, then conversion, then the analog output graph. DAC1 passes gain and mute 9 before analog input mixing; DAC2's
contribution into DAC1 is taken before gain and mute 10 and has its own gain and mute 3 and the all-mix mute; gain and mute 10 controls only the separate DAC2
output branch. DAC1 analog mixing also takes AUX1 to 3, MIC, MIN and the external sum inputs. Digital ADC resampling taps follow registers 11 and 12 and precede
cross-DAC mixing. MIN to MOUT needs both the mono mix and the mono output unmuted; with PDMNFT high and the analog mixer off it passes MIN to MOUT and the
headphone enable does not apply. ADC-to-DAC digital mix sums clip at full scale and DAC attenuation follows the mix; DAC output gain uses the same 12 - 1.5 x code
dB formula across its six-bit range, the analog floor and remaining digital attenuation kept distinct (data sheet pp. 33 to 36). A DAC underrun substitutes a zero
sample while an enabled ADC-to-DAC mix continues independently.

**Companding (established, ITU-T G.711 11/1988 tables 1a to 2b, sections 3.2 and 3.6).** A-law decision intervals are 0 to 64 by 2, 64 to 128 by 4, 128 to 256 by 8,
256 to 512 by 16, 512 to 1024 by 32, 1024 to 2048 by 64, 2048 to 4096 by 128; mu-law 0 to 1 by 1, 1 to 31 by 2, 31 to 95 by 4, 95 to 223 by 8, 223 to 479 by 16,
479 to 991 by 32, 991 to 2015 by 64, 2015 to 4063 by 128, 4063 to 8159 by 256. A-law characters are `(128 + n) xor 0x55` positive and `n xor 0x55` negative; mu-law
`255 - n` and `127 - n`; the all-zero character is valid. Unknown: which tie and boundary choice the physical codec makes; would be settled by feeding exact boundary
samples to a real codec.

**Board.** A 24.576 MHz-marked component sits near the codec on the AV1 (030-0728-004 revision C) and AV2 (030-1223 revision B) boards in retained photographs
(established); this establishes population and markings, not the nets or the codec revision register. The PROM and the IRIX driver both poll the INIT flag (register 0 bit 15) before writing register 26, yet emulator runs of
both (not hardware) write it about 100 to 170 us after reset release and replace it 380 to 480 us later. Each takes its first
poll from the response register before a real codec can have answered (168 us after the command in the PROM, 84 us after
reset release with no new command in IRIX), so an early pass is a stale word, not a ready codec (inferred).

## Open questions

- Which MACE channel label is printed correctly (see Controller).
- Whether an engine-owned pointer ignores software writes while DMA runs.
  Settled by: writing the engine-owned pointer while DMA runs and reading it back, on a real O2.
- The DAC gain-change timeout: 384 conversion samples or 10 to 12 ms (see Analog routing and levels).
- The internal rate as a multiple of the reference (512 times, or the explicit
  conditions). Settled by: running a codec at a rate near 54 kHz on a real O2.
- Whether other O2 units or later codec steppings read a revision other than 1 (one public capture
  reads 1). Settled by register 0 from another O2 or an Analog Devices revision history.
- Whether silicon applies the 24-to-16-bit clip rule as printed for every input.
  Settled by: playing boundary samples through a real O2 and capturing the codec output.
- What the codec's XCTL0 and XCTL1 pins and its external sync input connect to; see Codec topology.
- The capture FIFO depth, the stall that overflows it, and what happens to pairs while the ring is full (see
  DMA rings).
- Which codec output pin feeds which O2 connector: a reading exists but no source confirms the wiring (see Analog routing and levels). Settled by an O2 audio-board schematic, or by continuity from each codec output pin to its connector.
