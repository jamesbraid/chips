# IP30 PROM 6.5 Rev 4.17: the boot tune and the one read that checks it

What the Octane PROM does to the RAD audio chip at power-on, in what order, and why a single read of one register ends the
story. Labels as in [AGENTS.md](../../../AGENTS.md). Image: `SGI Version 6.5 Rev 4.17 IP30 Jan 20, 2004` (sha256 `ee4722ca...a49972`,
the Rev 4.17 image in `root/firmware/IP30prom.bin`, which also holds a Rev 4.9 banner at `0x190f8`; the page does not show why 4.17 is the image read, and the 4.9 image was not read here); addresses are physical, file offset plus `0x1fc00000`. Nothing was run and no real
Octane was read. Register meanings are on the [RAD1 page](../../../devices/rad1/README.md).

## Order of work (established, read in full)

Boot path `0x1fc32d20` to `0x1fc32da4`:

1. **Play tune 0** (the argument is set in the delay slot of the call). The routine reads the PCI identity of the RAD once and
   caches it, reads the `volume` and `boottune` settings, programs the chip (table below), decodes a 4-bit stored tune into a RAM
   buffer, writes the buffer back from the cache and sets `0x58` bit 0. It returns at once; its only waits are the 1 ms and 10 ms
   delays in the table.
2. **Run the power-on diagnostics** (`0x1fc37364` to `0x1fc378e0`), in this order: graphics; the console banner and output set-up
   (before graphics when `console` starts with `d`); the memory-bank check; the identity chips (skipped when `nicok` exists);
   SCSI controller 0; SCSI controller 1; the Ethernet test; keyboard and mouse; a pass over crossbar ports 15 down to 8 (15 and 8
   configured only, the other six probed when their link is up, `0x1fc37538` to `0x1fc375b4`). The failure lines follow.
3. **Read the `fastfan` setting** and write the fan control byte. That store sits in the delay slot of the call in step 4
   (`sb` at `0x1fc32d90`, call at `0x1fc32d8c`).
4. **Check the tune once** (`0x1fc34dac`): read register `0x58` (`lw` at `0x1fc35494`), treat bit 0 set as failure (return -1,
   `0x1fc354b4`), write `0x88 = 2` whatever it read. On failure print "Boottune on RAD Audio Processor *FAILED*" and "Check or replace:
   System board (IP30)" (strings `0x1fc93078`, `0x1fc930b0`) and set a failure bit in the diagnostic result (`0x1fc32d9c`).

There is no loop and no delay before that read; the argument 6000 the caller passes (`0x1fc34dd4`) is never read by the routine.
So the time from the start to the check is the sum of the diagnostics' durations. That the PROM's authors relied on the diagnostics
outlasting the tune, and that SCSI dominates (the SCSI diagnostic, not the tune routine, waits 500,000 units of 0.96 microseconds, about 0.48 s, up to ten
times, about 4.8 s in all, with no disk on controller 0: `0x7a120` passed at `0x1fc38814`, the loop bound 10 at `0x1fc38804`; the unit is 12 HEART ticks, `0x1fc392ec`), are **inferred**. The real elapsed time is **unknown**.

## Register sequence of the play routine (established; the step 1 stores `0x7c`, `0x70`, `0x80`, `0x78` and `0x74` are at `0x1fc35338` to `0x1fc35360`, the rest at `0x1fc3536c` to `0x1fc35474`; all aligned 32-bit stores to BAR0)

| Step | Store | Note |
|---|---|---|
| 1 | PCI command `0x6`, `0x7c` (four gain bytes; `0xc0` at volume 80), `0x70 = 0x480`, `0x80 = 0xfffffffe`, `0x78 = 0x00fac688`, `0x74 = 0x08000010` | setup |
| 2 | `0x80 = 0xffffcbfc` (`0x1fc353a0`), `0xa4 = 0xffff` (`0x1fc353a8`) | releases reset bits |
| 3 | `0x58 = 0x40000000` (`0x1fc353b4`) | idle, bit 30 set |
| 4 | `0xa0 = 0x40000405` (`0x1fc353c0`) | generator load (divisor 6) |
| 5 | `0xac = 1` (delay slot of the next call, `0x1fc353cc`) | master select, straight after the load |
| 6 | delay 1000 (1 ms) | |
| 7 | `0x80 = 0xffff8bfc` (`0x1fc353dc`) | clears reset bit 14 |
| 8 | helper `0x1fc35218` (writes `0x8c = 2` and `0x4c = 0x03000000`), then delay 10000 (10 ms) | effect unknown |
| 9 | `0x524 = 0`, `0x4f8` = buffer PCI address, `0x4fc` = control word | the ring |
| 10 | `0x88 = 3` (helper `0x1fc351c8`, which writes only this) | effect unknown |
| 11 | `0x58 = 0x40000001` (`0x1fc35474`) | start |

The control word is `(-(count >> 5) << 7) & ~0x78 | 4`; tune 0 gives `0xfff73404`. Bits 31:7 as a negated length in 128-byte
units and bits 6:3 as a descriptor index follow the IRIX 6.5.30 driver's and the public Linux driver's words (**inferred**; bit 2
is set by neither driver and its meaning is not stated by any held source). The PROM never writes `0x5c`, never reads a position
register and never writes the descriptor RAM.

## What the model-facing readings rest on

- **`0x58` bit 0 is what the PROM tests, and set means failure** (established). That hardware clears bit 0 at the end of a pass whose
  control word has bit 2 set is **inferred**: the failure text makes sense only if the bit stays set while a transfer runs or
  hangs. The alternative, that bit 0 is a start strobe that reads back clear at once while the ring keeps running, fits the same code
  and is **unknown** until `0x58` is read on real hardware during the tune.
- **Descriptor links.** IRIX 6.5.30 names descriptor entry 1 and the public Linux driver entry 7, each filling the entry it names
  with its own working descriptor, which is a self-linked ring under the link reading (**inferred**; both drivers depend on it).
  The PROM sets bit 2 with index 0 and programs no entry. A link to an entry nobody programmed is **unknown**; no shipped software
  does it.
- **Generator and rate.** The PROM loads generator 2 only and writes `0x58` with bit 30; generator 2 for bit 30 is **inferred**
  from the Linux driver's pairing of its output controls with generators. With divisor 6 on the 192 kHz master the rate is 32000 Hz
  (**inferred** from the Linux register layout). A model that applies `0xa0` before `0xac` computes a different rate until the
  select is written.
- **`0x88`, `0x8c` and `0x4c`.** The values and their order are established (`0x8c` is 2 and `0x4c` is `0x03000000`: the helper's `lui` loads `0x0300` at `0x1fc3523c`, read from the image against an earlier `0x00300000` here, both written by helper `0x1fc35218` before the 10 ms delay; `0x88` is 3 before the start and 2 after the check);
  Linux's header names `0x88` general-purpose I/O 1. What they do to the audio path is **unknown**. The IRIX board-12 start writes
  the same values ([RAD1 facts](../../../devices/rad1/facts-outside-registers.md)).
- **When the tune is skipped.** The PROM reads the PCI identity of device 3 function 0 and plays only on vendor `0x10a9`, device
  `0x0005`; it also skips it when `volume` or `boottune` is zero. No failure message appears in those cases.

Open: whether the tune is audible on a real Octane and its real duration (the pass is 72,064 frames, 2.252 s at 32 kHz if the rate
is right); a timed console capture from start of tune to the end of diagnostics would settle the check's timing.

## Control word, tune buffer and decoder (established arithmetic from the image)

- Control word: the play routine takes a count the caller passes, shifts right 5, negates, shifts left 7, clears bits 6:3 and sets bit 2
  (`0x1fc35408` to `0x1fc35434`). The IRIX driver builds its word at `0x34b0` to `0x3504` of the IP30 object as index x 8 plus the negated
  length times 128, so its bits 2:0 are zero. Neither driver sets bit 2, and no source states its meaning. A transfer that stops after one pass
  is the reading under which the PROM's single read can pass (**inferred**).
- Count: the decoder returns its output size in bytes, padding included, shifted right 2 (words); the play routine's shift right 5 makes a unit
  32 words, 128 bytes (the hardware unit is **inferred** from the drivers). Tune 0 is 31,941 bytes of 4-bit codes (length word at `0x1fcab488`),
  two samples per byte and 8 bytes per stereo frame: 63,882 frames plus 8,192 frames of padding is 144,148 words, which the shift truncates to 4504
  units, so the ring is 72,064 frames (ten short of the data). One pass is 2.252 s at 32 kHz; the voiced 63,882 frames are 1.996 s. The rate is
  **inferred**, the frame count **established** arithmetic.
- Decoder (`0x1fc34f78` to `0x1fc35130`): high nibble of each byte first, each decoded signed 16-bit sample shifted left 8 and stored as a 32-bit
  word twice in a row (left equals right), then a 64 KiB clear of the buffer past the last sample (`0x1fc35128` to `0x1fc35130`; the clear is known
  by its arguments only, so the zero fill is **inferred**).
- Buffer: physical RAM `0x21000000` (`0x1fc34c94`), flushed from cache before the start and reached by the RAD through the Bridge's direct-mapped
  DMA window. The PCI address it appears at is not read from the image.
- Skip rules: volume 0 to 80 scales onto gain byte 0 to 192 (`0xc0` at 80) and 81 to 255 onto about 192 to 254; zero volume or zero `boottune`
  skips the tune with no message. On the IP30 PROM any nonzero `boottune` plays it, and its NVRAM initialisation and upgrade both set it to 1;
  the `volume` and `boottune` bytes are at NVRAM offsets `0x48` (three characters) and `0x5e`.
- Check and failure: the single read of `0x58` is at `0x1fc35478` to `0x1fc354b4`, preceded by the caller's 6000 at `0x1fc34dd0` to `0x1fc34dd4`
  that the routine never reads (its purpose is **unknown**). `0x88 = 3` is written by the helper at `0x1fc351c8` to `0x1fc351ec` and the post-check
  `0x88 = 2` by `0x1fc351a0` to `0x1fc351c4` and `0x1fc34dd8`. The failure text sits at `0x1fc93078` and `0x1fc930b0` and the routine spans
  `0x1fc34dac` to `0x1fc34e8c`. A second Rev 4.17 caller runs the same read without printing.
- Graphics failure: the diagnostics play tune 2 and call the silent wait (`0x1fc37434` to `0x1fc3743c`). The play routine first writes
  `0x80 = 0xfffffffe` (**inferred**: puts the blocks back in reset) and `0x58 = 0x40000000` before reloading the generator, which stops tune 0 if it is
  still running (**inferred**). The silent wait reads `0x58` once, ignores it and writes `0x88 = 2`. Index 1 is played from three other call sites.
- Timing of the tune start: the PROM's microsecond delay multiplies its argument by 1000 for nanoseconds (`0x1fc6c5c0` to `0x1fc6c5e0`) and counts a
  loop down by a per-pass cost, measured once against the HEART count register (`0x0ff20000`, 80 ns ticks) over 512 passes (`0x1fc6c6c0` to
  `0x1fc6c720`) and scaled as ticks x 160 / 1024 ns (`0x1fc6c53c` to `0x1fc6c570`); a zero count falls back to 40 ticks, and a second cost 999/1000
  of the first is chosen on a condition not traced (`0x1fc6c5f4` to `0x1fc6c690`). The delays are about 1 ms and 10 ms; the delay adds a `sync` and
  rounds up by up to one pass, a bias that was not measured. The diagnostics use a direct HEART wait of 12 ticks per unit (0.96 us, 4 percent short;
  `0x1fc392ec` to `0x1fc39328`).
- Other waits between start and check (the graphics, memory-bank, identity-chip, console banner, port-loop helpers and most of the SCSI diagnostic
  were not read in full): SCSI controller 0 with no disk waits 500,000 units up to ten times, about 4.8 s, unless `diskless` is present and not 0
  (`0x1fc387d8` to `0x1fc38830`; entry conditions **inferred**); 400,000 units (about 384 ms) in the code beside the Ethernet test (`0x1fc3984c`;
  that the test reaches it is **inferred**); a 300,000 microsecond delay (300 ms) in the keyboard and mouse code (`0x1fc3a314`; the condition not
  read); and SCSI target probes, 16 IDs per pass through an untraced helper (`0x1fc38728` to `0x1fc387d0`), one selection timeout per absent ID if the
  PROM waits for each completion (**inferred**).
- Whether the check can pass: it passes if bit 0 is clear when read. If bit 0 stays set while the transfer runs, the read must come after 2.252 s;
  the sum of the diagnostics' durations, not any loop in the check, decides that, and the real elapsed time is **unknown**. If bit 0 is a start strobe
  that reads back clear at once, the check passes at any time and `0x88 = 2` ends the tune. The two readings are **unknown** apart; a read of `0x58`
  on a real Octane during and after the tune settles it. IRIX's stop routine reads the control register back twice after clearing the enable bit and
  discards the value (driver object `0x3a34` to `0x3a48`); Linux never reads `0x58`.

## What the other registers in the PROM sequence mean (software expectation, answers carried over)

- Writing `0x58` bit 0 clear stops a running channel (**inferred** from IRIX, Linux and the PROM all using it). Bits 6:3 of the control word name a
  descriptor RAM entry (**inferred**): IRIX names entry 1 and programs `0x40c` to `0x414`, Linux names entry 7 and programs `0x454` to `0x45c`, each
  filling the entry it names with its own working descriptor, which is a self-linked ring. A link to an entry nobody programmed, and whether the
  index is ignored when bit 2 is set, are **unknown**; no shipped software depends on either.
- The chip pairs output control `0x20000000` with generator 1 and AES3 output control `0x40000000` with generator 2 in Linux; the PROM writes
  `0x58` with bit 30 and loads only generator 2, so generator 2 for bit 30 is **inferred**. `0xa0 = 0x40000405` loads generator 2 with divisor 6,
  `0xa4 = 0x0000ffff` is no fraction, `0xac = 1` picks the 192 kHz master (offset `0xa8 + 4 x (3 - 2)`), so 192000 / 6 = 32000 Hz (**inferred**).
  Linux holds a generator in reset (`0x80` bit 8 + n) while loading it; the PROM loads generator 2 with bit 10 already clear and writes the master
  select after the load. Whether the master select acts without a reload is **unknown**. A decoder that applies the load before the select computes
  29400 Hz until `0xac` arrives (same layout).
- `0x88` and `0x8c` (IP30 IRIX 6.5.30 `rad_dd.o` offsets): `0x88 = 3` is the last step of a successful subsystem start (`0xe94` to `0x1000`),
  after a delay of 1,000,000 microseconds (`0xe54` to `0xe60`), and `0x88 = 2` then 0 on halt (`0x4f44` to `0x4f74`). The start clears `0x80` bit 14 on
  every board (`0xaa8` to `0xab8`); on the IP30 board alone it then writes `0x8c = 2` (`0xac0`, `0xed8` to `0xee4`) having stored
  `0x4c = 0x03000000` (`0x92c` to `0x948`, `0xecc` to `0xed4`), the pairing of PROM steps 7 and 8. Linux writes `0x88 = 3` once and `0x8c = 2`
  and names them general-purpose I/O 1 and 2. Their effect is **unknown**; a mute or enable role is a guess from timing. The update routine writes
  `0x8c` (`0x2f7c` to `0x2fb8`) and the MediaIO multiplexer routine writes `0x88 = 2` then 3, modes not read. No source links `0x88 = 2` to the
  transfer (no effect on it, **inferred**).
- Descriptor writes by the IRIX driver (binary reading, **software expectation**): the link field is `device[0x2e0] & 0xf` (`0x34b4`, `0x34c0`), set
  once per channel type in the creation blocks (`0x13dc` to `0x1600`) and equal to the type: analog output 1, AES3 output 3, ADAT output 5,
  AES3-input subcode 6. The same word goes to the working control register (`0x34b8` to `0x34d4`) and to the channel's own entry (`0x34f8` to
  `0x3504`). Only `rad_start_dma` (`0x3334` to `0x37f0`) writes a descriptor; the entry offsets `0x2d4`, `0x2d8`, `0x2dc` and tag `0x2e0` are stored
  nowhere else. Each channel therefore programs its own entry; starting AES3 or ADAT output writes entry 3 or 5 while analog output may run, never the
  analog entry. `rad_stop_dma` (`0x39b4` to `0x3bd8`) skips a channel whose running flag `device[0x274]` is clear (`0x39bc`, `0x39dc`), else clears
  the enable bit in the shadowed enable register (`0x3a08` to `0x3a2c`), reads it back twice discarding the value (`0x3a30` to `0x3a4c`), clears the
  flag (`0x3a54`), writes no entry and does not wait for a busy bit. Whether every caller stops a running channel before restarting was not traced.
- What the chip does when software writes a descriptor RAM entry a running channel uses, or when an analog descriptor links to entry 3 or 5 while
  that digital output runs, is **unknown**: no source says whether the RAM is one array every engine reads, whether an engine caches the next
  descriptor, or whether a write to a live entry takes effect. The RAM is 16 entries of 12 bytes at `0x400` (established); its sharing between channels
  is not. Settled by running the analog output on a self-linked entry on a real Octane, writing that entry's address or length mid-stream, and
  reading `0x4f8`, `0x4fc` and the output.

## Unknown

- Whether control-word bit 2 ends a transfer, or the ring runs on until the `0x88 = 2` write (the start-strobe reading above), and what it does
  with chained descriptors or reprogramming while running. A read of `0x58` on a real Octane during the tune would settle it.
- Whether the master select takes effect without a reload of the generator. A capture of the output rate with the select written before and after the load would settle it.
- Which bits of `0x58` other than 0, 25 and 31:29, and bit 9 of `0xa0`, do anything (see [the RAD1 page](../../../devices/rad1/facts-outside-registers.md)).
- Whether the tune is audible on a real Octane, and its real duration.
