# mace_timer

MACE timer block: the 32-bit counter, the three 32-bit compare registers that set level interrupts, and the audio and video UST/MSC pairs. Offsets are from the block base (constant BASE). The compare registers are numbered 1 to 3, as the register table, Linux and NetBSD number them, while the status bits and latches count from 0: compare1 pairs with latch 0 (status bit 13), compare2 with latch 1 and compare3 with latch 2, by order and inferred ([questions/mace-register-conflicts.md](../../questions/mace-register-conflicts.md)).

Source: published MACE 2.0 I/O ASIC specification (printed pages 63, 147 and 148) and the public Linux mace_timers layout. The word order within a time stamp pair comes from the IRIX 6.5.30 IP32 `mvp.o` and `a3_dd.o`, against both.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

All page numbers below are printed pages of the MACE I/O ASIC Specification, chip revision 2.0, July 16 1996.

## Reset values

Established (page 147): the 32-bit time base and the three interrupt latches reset to zero at power-up, and the counter starts counting at once. The specification does not state the reset value of the compare registers or of the six audio and video time stamp pairs (the register units say so). A test must not assume them.

Unknown: the compare and time stamp pair reset values. A read counts as a reset value only if no firmware writes the register first. The IRIX 6.5.30 PROM image loads the timer base (`lui 0xbf34`) three times, all in its `post1` segment, at image offsets 0x59b0, 0x5a00 and 0x78a0 (each word there reads 0x3c02bf34, `lui $v0, 0xbf34`, in the 431872-byte image), and each of those delay loops only reads the counter (established, by disassembly). The `sloader` and `firmware` segments have no such load; other ways of forming the address were not searched for. No kernel or `symmon` store to one was found (established for the IRIX 6.5.30 IP32 binaries, for the address forms searched): the only `lui 0xbf34` in `kernel.o` is in `update_ust` at 0x4250, which only reads the counter; `symmon.IP32` has none; the one other IP32 kernel object with one is the audio driver `a3_dd.o`, where it forms the addresses of the audio time stamp pairs. The video driver `mvp.o` also holds the block base as a data word, and its two loads of that word feed 64-bit reads, of the counter and of a video pair. Other ways of forming the address were not searched for. The diagnostic `ide.IP32` does store to the compares, through a base pointer kept in the stack frame (see [interrupts](#interrupts)). The power-on value of the compares is hardware-only: no held source gives it. The time stamp pairs are written by the audio and video blocks themselves, so only the MACE logic design (not held) would settle them.

Unknown: whether the counter accepts a write. The specification's feature list and page 147 call it read-only, while its register table (page 148) gives it type RW; the registers file follows the table. Hardware-only: no held source settles it. The census records one read of the counter, in the kernel, and the 6.5.30 diagnostic stores only to the compare registers (its stores through the timer base are at offsets 8, 16 and 24).

## Bring-up sequence

Nothing needs initialising: the counter runs from reset. To arm a compare, software reads the counter, adds the delay, truncates to 32 bits, writes the result to a compare register (established, page 147) and unmasks the matching status bit in the peripheral interrupt mask (page 125) and the CRIME mask (page 147 calls it the master interrupt mask). The longest delay is the counter's full range, 2^32 × 960 ns = 4123.17 s, which is 68.7195 minutes (page 147 prints 68.718; this page uses the exact product).

Established (IRIX 6.5.30 kernel, `update_ust`): reads the 64-bit counter register, keeps the low 32 bits and adds the difference from the previous read into a 64-bit software count, so a caller must read it at least once per 68 minutes.

## Interrupts

Established: each compare sets a level latch when its value equals the counter's low 32 bits, writing that compare clears the latch, and the latch is level sensitive (page 147). The latches are peripheral interrupt status bits 13, 14 and 15 (page 125), read-only, which OR into CRIME interrupt bit 5 together with the RTC and the PS/2 sources (page 179). The pairing of compare 1 to 3 with status bits 13 to 15 is by order only: see the first paragraph of this page. The specification numbers the registers 1 to 3 and the status bits "#0" to "#2" and never ties one to the other; the public Linux and NetBSD headers and the IRIX headers name the registers and bits separately, and no held kernel or driver code arms a compare timer (only the standalone diagnostic below does). Established (IRIX 6.5.7 standalone diagnostics, the IP32 counter test): the test writes compare 3 to the counter plus a step, compare 2 to that plus 0x2000 and compare 1 to that plus 0x4000, through the doubleword registers, then waits in turn for peripheral status bits 15, 14 and 13, which is the order pairing (compare 3 to bit 15, compare 2 to bit 14, compare 1 to bit 13) the page assumes; it also reads each compare back through its alias address. The IRIX 6.5.30 diagnostic monitor `ide.IP32` makes the same kind of writes (established, by disassembly): the counter, masked and with a step, goes to compare 3 at 0xa00c52b8, then 0x2000 and 0x4000 more to compares 2 and 1 at 0xa00c530c and 0xa00c5368, and the status tests 0x8000, 0x4000 and 0x2000 run in that order at 0xa00c558c, 0xa00c56e0 and 0xa00c5834. Before those writes it runs a read-back test that stores patterns from a four-entry table, filled at run time, to the three compares at 0xa00c4e48, 0xa00c4e84 and 0xa00c4eb4. The pairing stays inferred: no specification ties a register to a status bit. Hardware-only: a part would show it, and no held source does. Masking a status bit in the peripheral mask register does not clear the latch (inferred from page 147, which clears it only by writing the compare). The mask and status registers are in [mace_isa](../mace_isa/README.md).

A compare written with a value the counter has already passed fires when the counter next reaches it, after the wrap: up to about 68 minutes later (inferred from the equality rule on page 147; the text does not describe this case). Hardware-only: no held source settles it.

A compare written with exactly the current counter value: the write clears the latch and the compare check of the same 960 ns cycle finds equality, so the latch sets again at once rather than after a wrap (inferred from the equality rule and the four compare-check slots in each cycle; the text does not describe this case). Hardware-only: no held source settles it. The model does not arm this case (see the cold read).

## DMA and descriptor formats

Not applicable: the timer block is programmed I/O only and has no bus master. The audio and video blocks inside MACE snapshot the counter into the pair registers and increment the pair's count; those channels' DMA is on [the audio page](../mace_audio/mace-audio.md#time-stamps) and [the video page](../mace_video_out/mace-video.md#timer-block).

## Byte order

Established (pages 148 and 170): every register is on a 64-bit aligned boundary and is read or written with 64-bit programmed I/O, undefined bits read zero, and the CRIME to MACE link is big-endian. A 64-bit read of a time stamp pair is atomic (page 148). Inferred: it returns MSC in bits 63:32 and UST in bits 31:0, the reverse of the specification's layout ([word order](#time-stamp-pair-word-order)). Unknown: what a 32-bit or narrower access to a timer register returns or does. The specification defines only 64-bit accesses, so this is hardware-only; the model serves 32-bit accesses to the three audio pairs, and other narrow reads return 0 and narrow writes are ignored (see the cold read).

## Time stamp pair word order

Inferred: **MSC is in bits 63:32 and UST in bits 31:0** of a 64-bit read, for all six pairs. Every shipped reader that
interprets a pair takes it that way. The specification says the reverse, so this is what software that runs on the
machine expects, not a published or measured layout.

What the specification (chip revision 2.0, cover 31 May 1996) says for UST in bits 63:32: the video pair table (table
25, page 56, dated 15 July 1996), the audio format figure (page 63, 11 June 1996), section 7.2.1's "UST in the high 32
bits" (page 148, 16 July 1996) and, by offset, the register table (table 75, page 148: UST at the pair base, MSC at base
plus 4). Only the offsets in the last sentence of 7.2.1 (MSC at `0x20`, UST at `0x24`) agree with the drivers, and the
same sentence then puts UST in bits 63:32. Table 25 describes the same timer registers, not a video-block copy (page 56
says so). No held revision history records a change of the order.

The IRIX `sys/mace.h` comment (IRIX 6.5.5 and 6.5.7 source) and the NetBSD `macereg.h` comment also say MSC in bits
31:0, and Linux `struct timer_reg` declares UST first. None of these reads a pair. The IRIX PROM's video register header
contradicts itself: its structure puts MSC in the high word and its comment says a 64-bit read returns UST there.

Addresses are in the IRIX 6.5.30 IP32 `mvp.o` (sha256 `214b4dfb...`) and `a3_dd.o` (`d78116d8...`); PROM offsets are in
the 4.18 `ip32prom.image` (`11230c35...`).

| Reader | Pairs | Bits 63:32 | Bits 31:0 | If the hardware had the other order |
|---|---|---|---|---|
| `mvp.o` `mvptransfer_getustmsc`, read at `0x18cc`, split `0x18d4` to `0x1950` | video in 1 and 2, video out | MSC: extended by a wrap count and returned as the frame counter | UST: `fill_ust_highbits` (`0x1938`), `ust_to_nano` (`0x194c`) | Visible: field parity is tested on every interrupt, the step of one per field from state 5 up (`0x2634` to `0x2638`) ([video capture](../mace_video_in/irix-capture.md#the-branches)) |
| `a3_dd.o` `a3_get_rb_mscust`, `0x2fc0` to `0x302c` | audio in, out 1, out 2 | MSC: extended and added to the device's frame offset (`0x2fe8` to `0x302c`) | UST: `fill_ust_highbits` (`0x2fd4`), `ust_to_nano` (`0x2fe0`) | Visible: the sample position would advance with the 960 ns counter, not the sample rate |
| `a3_dd.o` `a3_update_timestamp_offsets`, `0x25d4` to `0x2608` | audio | counted for wraps | not used | Not visible here alone: it only notices the word going backwards |
| `a3_dd.o` `a3_idbg_dump_hw`, `0x33bc` onward | audio | printed whole | printed whole | No: no interpretation |

`fill_ust_highbits` (`kernel.o` `0x41b0`) picks the high half of a 64-bit UST by comparing its argument with the
kernel's copy of the `+0x0` counter. Both drivers hand it the low word, so the low word is meant to track that counter.

No other reader of a pair was found. `a3_start_dma` writes zero to a whole pair (`0x29cc`), which either order accepts.
The PROM's three timer references (`0x59b0`, `0x5a00`, `0x78a0`) and those of `ide.IP32` use the counter and the
compares only. The user-space libraries were not disassembled. Inferred from their imports: the video module `mvp.so`
(n32, sha256 `f27c4fb0...`), which imports `ioctl` and no `mmap`, gets pairs from the driver. The audio library
`libaudio.so.1` (6.5.30 n32, sha256 `41c4c1c0...`) imports `mmap` as well as `ioctl`, so its imports do not show that it
never reads a mapped pair. Linux, NetBSD and OpenBSD declare or name the pairs at most and read none (Linux 7.2-rc7).

No hardware capture of a pair is held. A 64-bit read of a running audio pair on an O2 would settle the order.

## Error behaviour

The specification defines no error flag, error response or interrupt for the timer block. Writing a compare cannot fail and an equality always sets its latch. The one open case, an access of an unsupported width, is under byte order.

## Timing and ordering

Established (page 148): the block runs from the 33.333 MHz PCI clock divided by 32, so the counter increments every 960 ns. The 32 clocks form a fixed cycle with slots for the PIO access (2), the counter increment (2), the compare checks (4) and each of the six time stamp updates (4 each), so a PIO access never lands in the middle of an update and a pair is read atomically. A compare match is therefore detected within one 960 ns cycle, not instantly (inferred from the four compare-check slots in that cycle).

Alias addresses `0x1f350000`, `0x1f360000` and `0x1f370000` reach compare 1, 2 and 3 (established, page 181).

## Revision differences

Unknown: whether the timer block differs between MACE 1.0 and MACE 2.0; would be settled by a MACE 1.0 specification or a read of the timer on a MACE 1.0 part. The only revision-tagged list in the specification is the host bridge bug list (page 167), which does not mention the timer.

## Software expectations

IRIX reads the counter as a doubleword, extends it to 64 bits in software and takes video time stamps from the snapshot doublewords (see [the video page](../mace_video_out/mace-video.md#timer-block) and the MACE page's [sequences](../mace/README.md#other-sequences-established)). Linux and NetBSD both use the same register offsets: three compares numbered 1 to 3 and the audio and video pairs. The word order within a pair is [above](#time-stamp-pair-word-order).

The diagnostic bit that puts the timer into test mode is bit 7 of the miscellaneous control register (see [mace_isa](../mace_isa/README.md)); what test mode does is not published (unknown; the held specification names bit 7 "Test UST Timer", 0 disabled and 1 "Test mode enabled", and says nothing more, printed page 124, and the timer chapter, printed pages 147 and 148, does not mention test mode). Hardware-only: no held source says what the mode does, and the QEMU model has no test mode: its manual page says a write of one to that bit logs `LOG_UNIMP` (`docs/system/mips/sgi/hardware/mace.rst`, misc control row).

**UST test mode (misc control bit 7): effect unknown, no traced use.** The specification says only "Test mode enabled"
(printed page 124), and the timer chapter has no test mode (printed pages 147 and 148). The misc-control writes traced in
the 4.18 PROM, `ide.IP32` and `symmon.IP32` change bit 0 (flash write enable) or bits 4 and 5 (LEDs) of a value read
first, so bit 7 keeps what it read (inferred; the routines that set bits passed by a caller have no direct caller). The
IRIX headers name no bit 7, and no IRIX routine was found that sets it (inferred; the values written at every kernel site
were not traced).

## Errata and driver workarounds

No timer erratum is published. Driver workarounds: IRIX's 64-bit extension of the 32-bit counter and of the video MSC (a wrap counter incremented when a new value is below the previous one) cover the 32-bit wrap (established, `update_ust` and the video driver's time stamp routine).

## Board wiring

The block has no pins of its own. It is clocked from the 33.33 MHz PCI clock, which the motherboard oscillator supplies (established, page 172, and page 148 for the divide by 32). Its outputs are the three compare latches, which are peripheral interrupt status bits 13, 14 and 15 (established, page 125). Those bits are summed with the RTC and PS/2 sources into CRIME interrupt bit 5, which software sees as "Peripheral Controller, Misc keyboard/mouse/timer Interrupts" (established, page 179); the status and mask registers are in [mace_isa](../mace_isa/README.md) and the route into CRIME and onward is in [the interrupts section above](#interrupts) and [the platform page](../../platforms/ip32/mace-base.md#interrupt-delivery). The timer test mode is bit 7 of the miscellaneous control register (established, page 124).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA and descriptor formats](#dma-and-descriptor-formats) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | Unknown: whether MACE 1.0 differs from 2.0 in the timer; would be settled by a MACE 1.0 specification or a read on a MACE 1.0 part |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: the block holds counters and time stamps, no pixel data |
| algorithms | Not applicable: the only computation is the counter equality compare |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at 3223e009a651 on 2026-12-24: 3 gaps fixed, 7 hardware-only, 6 model approximations listed below. Partial: the page changed after this read and needs a fresh one.

- Compare reset value: the model reads 0 until the first write and logs LOG_UNIMP; the page calls it unknown.
- Compare equal to the current count: the model never arms it and logs LOG_UNIMP; the page infers it sets at once.
- Counter write: the model ignores it and logs LOG_UNIMP; the page leaves writability unknown.
- Access narrower than 64 bits: the model serves 32-bit accesses to the audio pairs, and otherwise reads 0 and ignores the write; the page leaves it unknown.
- Misc control bit 7 (UST test): the model has no test mode; the page leaves its effect unknown.
- Video time stamp pairs at 0x38, 0x40 and 0x48: no machine model maps them (the video block that implements them is instantiated only by a test fixture), so reads return 0 and writes are dropped, both logged LOG_UNIMP; the page lists them as present.
