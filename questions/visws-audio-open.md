# SGI Visual Workstation 320 and 540: audio open questions

Open points from the [Lithium audio page](../devices/lithium/audio.md). Each entry: question, routes tried, what would settle it.
The only Lithium source held is software (three builds of the NT audio driver, the Linux Visual Workstation driver); no
Lithium specification is held and none was releasable. The AD1843 data sheet is held.

## 1. The serial-slot field in the channel configuration word

[missing source] Linux writes 2 in bits 6:4 of both configuration words; the NT driver's copy starts at zero and no code path
sets the field, so it writes 0. Routes tried: every write site of the configuration word in the Windows 2000 build read; the other
two builds were read for the start path only. Next: the Lithium specification, or a real machine run with the field changed. Until then a model may ignore the field.

## 2. What raises the audio interrupt, and whether line 22 is the audio line

[missing source] Only Linux uses the interrupt (Cobalt line 22, status `+0x10`, mask `+0x14`); the NT driver polls. The bit roles
are Linux's names and the write-one-to-clear behaviour is read from its use. Settled (inferred): the status shows raw conditions,
latched whether or not the mask enables them, because Linux clears bits before enabling and after disabling a source and ANDs the
read with the mask; no code reads the status with the mask at 0 ([audio.md](../devices/lithium/audio.md#4-interrupts)).
Still open: the reset state of the mask, and that line 22 is the audio line. Routes tried: all three NT builds (no use), Linux.
Next: the Lithium specification, or a Linux boot with a log of the status word.

## 3. Trigger pointer and mask, underflow, overflow and the idle state

[missing source] Settled (inferred): the trigger compares the hardware pointer with the trigger pointer on the low (8 minus mask
value) bits, so the period is 2^(8 - value) steps; Linux's code comment states the complement, which its own fragment sizing
contradicts ([audio.md](../devices/lithium/audio.md#4-interrupts)). What the engine does when the
software and hardware pointers meet (stop, repeat the last sample, output the silence word), what the enabled output channel does
between a stop and the next start (the NT driver leaves it enabled), and when the status word's underflow bit sets, are not read
from any binary. Next: the specification; a fake that tracks both pointers can model "stall and repeat" and "output silence" and
the NT driver cannot tell the difference except through the audible result.

## 4. How long the codec busy flag stays set, and link failure

[missing source] The NT driver waits up to 360 ms (one read plus up to 36,000) and Linux 2 ticks; the real duration of a codec register transfer is unknown
(the data sheet sends a control write in slot 1 of the following serial frame, so about a frame, but the engine's own latency is
not stated). What happens to a transfer when the link is down or the codec absent (bit 2 of `+0x00` set) is shown by no driver:
neither retries, and the timeout paths (NT: sticky flag after 0.36 s, load fails; Linux: two ticks, write dropped, read returns
`-EBUSY`) are the only behaviour; a model's choice is the emulator's ([audio.md](../devices/lithium/audio.md#when-the-codec-link-is-not-up)).
Also open: whether the codec's INIT window (400 to 800 microseconds from reset release) is hidden by a busy transfer on real
hardware, since Linux reads register 0 once, microseconds after release, and requires INIT clear (a command still busy after two ticks prints the same message, because `-EBUSY` has bit 15 set; the sequence is in [audio.md](../devices/lithium/audio.md)). Also open: the minimum reset pulse the codec needs to restart INIT, since Linux's pulse is 1 microsecond. Next: the specification.

## 5. The three undocumented words and the other five channel rows

[missing source] `0xff00f000 + 0x500` (silence sample), `0xff010000 + 0x98` and `+0x9c` (copies of the channel pointers) are
named only in Linux comments. The driver's table has seven channel rows; rows 2 to 6 may exist in the silicon (the video capture
driver uses neighbouring time-stamp pairs). Next: the specification; no software read here touches rows 2 to 6 of the audio table.

## 6. DMA reach above 4 GiB

[missing source] The base register holds a shifted 40-bit address with a coherence bit (Linux's comment); the NT driver asks for
memory below 4 GiB. Whether the engine decodes the upper bits is unknown. Matters only for a machine with more than 4 GiB of guest RAM.

## 7. Whether `sgisound.dll` installs and runs on Windows XP

[route: a test boot] The kernel driver imports nothing XP lacks as far as the import list shows (not checked against an XP image),
and asks the HAL for nothing beyond a stall and spin locks. The HAL side of line 22 does not change in XP build 2223: its three vector tables are byte-identical to Windows 2000 SP4's, so line 22 still maps to vector `0xb2` ([xp-2223](../software/visws/hal-builds/xp-2223.md#against-the-other-builds)); how that HAL's interrupt-vector query reads the tables was not re-read. The user-mode driver, which creates the kernel service and issues
the device-control calls, was read for imports and strings only. Next: install the 5.2.2 Windows 2000 pack on an XP guest and
see whether the mixer and wave devices appear; read the DLL's install entry if they do not. A 64-bit XP needs a new kernel
driver in any case.

## 8. Enabling line 22 through the NT HAL

[route: a test boot, or reading the HAL's enable path] `HalGetInterruptVector` on the internal bus with level 22 returns vector
`0xb2` and `HalEnableSystemInterrupt` would write the controller's entry for line 22 with no bridge bit; nobody calls it for
audio, so that it works end to end is a reading of the HAL, not an observation.

## 9. The system time counter: low halfword rule and reset

[missing source] The time driver and the video driver both treat a low word whose low 16 bits are `0xffff` specially when reading the 64-bit counter at `0xff001200`
(the video driver retries, the time driver accepts the re-read high word); the audio driver and Linux read the high word before and after and do not look at the low halfword.
Whether the hardware's two reads can tear near a carry out of bit 15, what the counter's unit and reset value are, and whether zeroing it when the time driver loads
(a write of zero to both words, by `sgiust.sys`) steps the clock for the others are unread: Linux's "microseconds since boot" is its comment, and no binary states a rate. Routes tried: the
three NT drivers that touch it, in both builds, and the Linux driver. Also searched for the address (`0xff001200`, `0xff001204`) as an immediate: not present in PROM 1.1005's self-test and main module (unpacked) or in the NT 4.0 `halborg.dll` and `halbrgup.dll` and the Windows 2000 RTM and SP4 `halborg.dll` (the other builds and PROM 1.0006 were not searched), so none of those reads or writes the counter. Next: the Lithium specification, or a real machine read of the counter twice with a known delay.
