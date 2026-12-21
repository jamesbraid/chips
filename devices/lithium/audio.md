# Lithium audio engine and the AD1843 codec: what a Windows driver needs

Mode: **no-spec** for the Lithium (no specification is held), spec-backed for the codec (the AD1843 data sheet, revision 0,
1996). The register map and the DMA ring are on the [Lithium page](README.md#audio-engine-the-linux-driver-the-nt-driver-is-checked-below)
and in [registers.md](registers.md); this page adds what a person writing or hosting an NT-family audio driver needs on top:
the codec programming, the per-period traffic, the ordering rules and what the driver asks of the HAL. Open points:
[questions/visws-audio-open.md](../../questions/visws-audio-open.md).

Sources, each read in Ghidra with the vendor's symbol file applied, whole functions:

- `sgisound.sys` 5.2.2 for Windows 2000 (27,168 bytes, build time 2001-10-29 01:43 UTC, sha-256 `289a9c5f7104...`), the build an
  XP port would start from. Addresses below are this build's, image base `0x10000`.
- The same driver for NT 4.0 (25,360 bytes, 2001-10-29 02:05 UTC, `e791a846d7a1...`) and the 1999 build from the recovery
  disc (28,720 bytes, 1999-04-27, `396c0f4daf6d...`). Both were compared with the Windows 2000 build for the whole hardware path
  (section 7); the mixer and registry code was not compared line by line.
- The AD1843 data sheet, revision 0, 1996 (pages 28-29, 32, 37-42, 45-49, 52), for register names and reset values.
- Linux 2.6.33, `sound/oss/vwsnd.c` (the Visual Workstation driver) and `Documentation/sound/oss/vwsnd`; `sound/mips/ad1843.c` and
  `include/sound/ad1843.h` (a later user of the same codec on another machine, used only as a second reading of the codec
  start-up). Linux is a software expectation, as everywhere in this repository.

Grades: software expectation (what shipped or Linux code defines or assumes), inferred and unknown, as defined at the top of the [Lithium page](README.md); [registers.md](registers.md) also uses established where Linux and a shipped binary agree.

## Summary: what is software expectation for an NT or XP driver

- **Software expectation (from the shipped driver):** the engine's three register pages and the offsets the driver uses (host control, codec command and data words, per-channel ring registers, time counters); the codec access sequence and busy wait (section 2); the codec start-up register writes in order, including register 15 = `0x0205` (ADC left and right on clock generator 1, DAC1 on generator 2, DAC2 on the fixed 48 kHz); the ring format (flat 8 KiB ring, 32-byte steps, base register address shifted right 8 with bit 29) (section 3); that the shipped NT driver uses no interrupt and no PCI configuration, only a 4 ms timer (section 4); and the kernel exports it needs (section 6).
- **Inferred:** that the engine consumes the ring at the selected generator's sample rate; that the three odd words behave as plain storage; the interrupt bit roles and line 22 (from the Linux driver); that the 32-bit-x86 driver loads on 32-bit XP.
- **Unknown:** the serial-slot field's role, the trigger and underflow behaviour at pointer meet, the codec busy time and link failure, the six unused channel rows, DMA above 4 GiB and the time counter's unit and reset value. Each is a numbered open point in [the open-questions list](../../questions/visws-audio-open.md) with what would settle it. No Lithium specification is held.

## 1. Where the engine sits

| Fact | Grade | Source |
|---|---|---|
| The engine is a block of registers at fixed physical addresses, not a PCI function. The driver never calls a PCI or bus-data routine; it maps three 4 KiB pages at `0xff001000`, `0xff010000` and `0xff00f000` as non-cached with `MmMapIoSpace` and uses nothing else to find the device. | software expectation (as the driver's behaviour) | `HwInitialize` `0x10fdf`, all three builds |
| The three pages lie outside both bridge windows (`0xfc000000`, `0xfd000000`). That the audio engine therefore appears in no PCI configuration space is a reading from absence: neither the driver, the Linux code nor the NT HAL's slot tables mention an audio function. | inferred | the same, plus [nt-hal.md](../../software/visws/nt-hal.md) |
| Page `0xff001000` holds every register the driver uses except three undocumented words: host control `+0x00` (16-bit), interrupt status `+0x10` and mask `+0x14`, codec command `+0x18` (16-bit) and data `+0x1c` (16-bit), DMA register sets from `+0x100` (12 bytes each, seven rows in the driver's table, two used), the system time counter `+0x200` and `+0x204` (this driver reads only the high word `+0x204`; the low word is used by the NT time and video drivers, which map `0xff001200` themselves), time-stamp and counter pairs from `+0x300`. | software expectation for the offsets the driver uses; interrupt words inferred (it never touches them) | [registers.md](registers.md), `HwAssignDmaOffsets` `0x11210` |
| Page `0xff00f000`: the word at `+0x500` is written with the silence sample before DMA starts. Page `0xff010000`: the words at `+0x98` and `+0x9c` are zeroed when output starts (Linux zeroes them when output stops). The registers' meaning is a name in a Linux comment ("undocumented"); behaviour unknown. | software expectation as accesses, unknown as hardware | `sndStartDMA` `0x10b62`; Linux `li_deactivate_dma`, `li_shutdown_dma` |
| Windows 2000 and NT 4.0 hard-code these addresses; there is no resource list, no `HalTranslateBusAddress`, and the driver treats the processor's physical address as the engine's bus address. | software expectation | imports and `HwInitialize` |

## 2. How the AD1843 is reached, and what the driver programs

The codec sits behind a serial link controlled from the engine. A codec register access is two 16-bit accesses to the command
and data words, no indirect window of any other kind (`CODECRegisterWrite` `0x10ef2`, `CODECRegisterRead` `0x10f4a`,
`CODECWaitForReady` `0x10e96`; software expectation):

- Write: wait until command bit 15 (busy) is clear, store the data word at `+0x1c`, then store the register number (0 to 28
  used; bit 7 clear) at `+0x18`.
- Read: wait for busy clear, store `0x80 | register` at `+0x18`, wait for busy clear again, read the data word at `+0x1c`.
- The wait polls the halfword at `+0x18`, one initial read, then one read per 10 microseconds of `KeStallExecutionProcessor`, at most 36,000 more; on
  timeout the driver sets a flag and never waits again, and every later codec access is skipped. The driver keeps a copy of every
  register it writes and never reads codec registers back except register 0.

Start-up (`HwInitializeCodec` `0x1109c`, software expectation; register names from the data sheet):

| Step | Access | Value | Meaning |
|---|---|---|---|
| 1 | host control `+0x00`, 16-bit: write, wait (NT: one tick plus 1 ms; Linux: 1 microsecond), write, write | `0x8000`, then `0`, then `0x4000` | codec reset, release, link enable; link good when bit 2 of `+0x00` reads 0 (`HwCheckLink` `0x10fc2`) |
| 2 | codec reg 0 (read-only status) | until bit 15 (INIT, clocks not stable) is 0; up to 3 reads, 1 ms apart | data sheet: INIT clears 400 to 800 microseconds after the codec's RESET pin is released (pages 28 and 52). See the timing note below |
| 3 | reg 26 write | `0x0195` | ADC left and right format 16-bit signed, ADC transmit lock, SCLK 16.384 MHz, DAC1 format 16-bit signed; DAC1 stereo |
| 4 | wait 6 ms; reg 28 write | `0x4400` | clears converter power-down (PDNI), keeps autocalibration and clock-output enable |
| 5 | wait 480 ms; reg 0 read | bit 14 (PDNO) must be 0, else wait 100 ms and read once more, else fail | data sheet: about 470 ms to leave power-down |
| 6 | input ring base `+0x100` | the input ring's address shifted right 8, bit 29 set | needed even for output-only use (Linux documents the same) |
| 7 | reg 27 write | `0x01d3` | DAC1, analog channels, headphone, analog mix, ADC left and right on; DAC2 and the DAC2-to-DAC1 mix off |
| 8 | reg 28 write | `0x5c00` | clock generators 1 and 2 enabled; generator 3 off |
| 9 | reg 15 write | `0x0205` | ADC left and right take clock generator 1, DAC1 takes clock generator 2, DAC2 stays on the fixed 48 kHz |
| 10 | reg 9 write; reg 8 write | `0x0808`; `0x8848` | DAC1 output level 0 dB and unmuted; headphone unmuted, mono output left muted |

**Where the INIT timer starts (settled as far as software shows).** The data sheet counts the 400 to 800 microseconds from the
RESET pin deassertion (page 28, and start-up step 3 on page 52), so a model starts the timer when software clears bit 15 of host
control, and link enable only gates the command port. The drivers cannot tell the two apart (inferred): `HwInitializeCodec`
writes `0x8000`, sleeps one tick plus 1 ms, writes `0` and `0x4000` back to back with nothing between them, and then reads
register 0 at once; Linux's `li_init` writes `0x8000`, waits 1 microsecond, writes `0x4000` (which clears reset and enables the link in
one store) and waits 1 microsecond. Neither waits on a timer: NT polls bit 15 of register 0 on three reads, 1 ms apart, and
accepts only a value with bit 15 clear, so INIT must be gone within about 2 ms of the first read. Linux makes one read of
register 0 and fails the load ("AD1843 won't initialize") if bit 15 is set, with no retry other than the 2-tick busy wait of the
transfer. Real hardware must therefore either return INIT already clear a few microseconds after release or hold the transfer busy until
it is (unknown which). A model that clears INIT 400 to 800 microseconds after release satisfies NT with its retries; to satisfy Linux it
must keep the command busy until INIT clears. Control register writes made while INIT is set are blocked by
the codec (data sheet page 28), which NT avoids by reading register 0 first.

**What Linux 2.6.0-test2 expects, in order. Software expectation (`sound/oss/vwsnd.c`, `probe_vwsnd`, `li_init`, `ad1843_init`, `li_read_ad1843_reg`, `li_ad1843_wait`).**

1. `probe_vwsnd` runs first. It stores `0x4000` to host control once, then reads host control until it differs from exactly `0x4000`, for at most `jiffies + 2`
   (between one and two ticks, so no less than 1 ms at the `HZ` of 1000 that `include/asm-i386/param.h` sets for the kernel). It gives up with "audio codec not found" if the word is still
   `0x4000` or bit 1 (`LI_HC_LINK_CODEC`) is set, and with "can't init audio codec" if bit 2 (`LI_HC_LINK_FAILURE`) is set. So the link must report a status bit within that window.
2. Attach then calls `li_init`: store `0x8000`, wait 1 microsecond, store `0x4000`, wait 1 microsecond. The second store is reset release and link enable in one write; there is no gap between them.
3. `ad1843_init` reads register 0 once, through `li_read_ad1843_reg`: poll the busy bit (bit 15 of `+0x18`) clear for at most two ticks, store `0x80 | register` to `+0x18`, poll busy clear again
   for at most two ticks, read `+0x1c` once. The first poll happens about 1 microsecond (the one `udelay` after the release store) plus bus time after the release.
4. It fails with "AD1843 won't initialize" if bit 15 of the returned value is set. A busy timeout returns `-EBUSY`, which is negative, so its bit 15 is set too: a command that stays busy for the whole wait
   prints the same message. One read of register 0 and no retry; a busy that lasts too long and an INIT that lasts too long look the same to the driver.

So the first read is no earlier than about 1 microsecond after release (later by the busy wait and the command), against an INIT of 400 to 800 microseconds from release (data sheet). Linux works only if either INIT is already clear at that read, or the command is held busy
until INIT clears and for less than the poll limit (no more than about 1 ms to be safe at `HZ` 1000, whatever the poll start within a tick). Which of the two real hardware does is unknown (the Lithium specification, or a timed read of host control and codec register 0 on a real machine, would settle it; [question 4](../../questions/visws-audio-open.md#4-how-long-the-codec-busy-flag-stays-set-and-link-failure)). One possibility the data sheet might settle:
the probe already enabled the link before attach, so INIT had cleared once, and whether a reset pulse of 1 microsecond restarts the codec's initialisation is not stated by any page held here. A model
that restarts INIT on any reset pulse and never reports busy fails this read; one that holds busy from release until INIT clears (400 to 800 microseconds) or ignores a pulse that short passes.

Around the table:

- `HwInitialize` reads the host control halfword (`HwCheckLink` `0x10fc2`) before the `0x8000`, `0`, `0x4000` sequence and
  fails the load if bit 2 is set, so a model must not hold bit 2 set before link enable. It ignores the return value of
  `HwInitializeCodec`: if INIT never clears, the driver still loads, without codec set-up; only the busy-timeout flag fails the load.
- After the table, `SoundCardInstanceInit` `0x116a5` calls `SoundMixerInit` `0x11b40`, which always runs `HwInitMixerControl` for the
  ADC source: with no stored settings that is two writes of register 2 with the value 0. If a `Mixer Settings` registry value exists,
  every control is replayed (regs 4, 5, 7, 9, the mutes, reg 25, reg 2), including a two-step write of reg 9 that overwrites the `0x0808` above.
- `DriverEntry` does nothing unless `Services\sgisound\Parameters` has at least one subkey (it returns an error otherwise).
- `SoundDelay` is `KeDelayExecutionThread` and does nothing at IRQL 2 or above; each wait is a minimum, quantised to clock ticks.

The driver's own initial copy of the register file equals the data sheet's reset values wherever the data sheet gives one
(register 0 `0xc001`, mix registers `0x8888`, clock generator rates `0xbb80`, channel power `0x00c0`), so a reset codec model
meets its assumptions. Linux's Visual Workstation driver gives DAC1 clock generator 1 and the ADC generator 2, the opposite of the NT driver, and sets the
speaker swing bit; its later O2 helper uses all three generators. Each is valid against the data sheet, so a codec model must honour
any assignment (inferred; the engine paces itself from whichever generator register 15 selects).

Run-time writes (`software expectation`, from the functions named):

| When | Register and value | Source |
|---|---|---|
| sample rate change | reg 17 (generator 1) for input, reg 20 (generator 2) for output; the value is the rate in hertz, written only when rate, size or channels changed and the stream is not already started | `HwSetWaveFormat` `0x1155e`; data sheet p. 39 (reg 17) and p. 42 (reg 20): one LSB is one hertz |
| the engine converts 8-bit and mono | register 26 is never rewritten after step 3, so the codec always runs 16-bit stereo and the engine's configuration word (format, stereo bit) does the conversion | whole-driver search for writes to 26 |
| mixer volume, mute | regs 4, 5, 7 (mix gain and mute for the three inputs), 9 (DAC1 level); mute is bits 7 and 15 | `MixSetVolume` `0x102e0`, `MixSetMute` `0x1051e` |
| record source and gain | reg 2: source `0x4040`, `0x6060` or `0x2020` (both channels: auxiliary 1, auxiliary 2, microphone); gain in bits 11:8 and 3:0; microphone boost toggles bits 12 and 4; reg 25: `0x00a0` is digital loopback from DAC1. The selector writes reg 2 as the absolute value, so it also clears microphone boost, and writes reg 25 as `0` for the three analog sources | `MixSetADCSelector` `0x1071e`, `MixSetADCHardware` `0x1043e`, `MixSetMicBoost` `0x106e0`; `sndIoctlSetLoopbackMode` `0x107b6` only writes reg 25 = `0x00a0` and ignores its input |
| video-locked sampling (only when an application selects a sync source) | reg 16 (input) or 19 (output): top two bits set, low byte a base-rate and divisor code (NTSC rates 8000, 11025, 16000, 22050, 32000, 44056, 44100, 48000; 44056 only in mode 0) | `HwSetClkSyncSrc` `0x11282`, `HwSetClkVideoLockRate` `0x1130c`; data sheet pp. 37-38 (reg 16) and pp. 40-41 (reg 19) |

Data sheet registers the driver never touches: 1 (channel status and overrange), 3, 6, 10 to 14, 18, 21 to 24. Reading
register 1 clears it on any access (data sheet p. 28), which is moot since nothing reads it.

## 3. DMA: ring format and addressing

Everything here is already on the [Lithium page](README.md#the-dma-engine-as-the-nt-driver-programs-it); only the
additions are listed (all software expectation, `sndInitializeWaveSpec` `0x11954`, `sndStartDMA` `0x10b62`):

- Each channel has one ring, flat and contiguous, 8 KiB (`0x2000`) fixed: the driver sets the size unconditionally, so the
  size code written is always 7. The 4 KiB branch in `sndStartDMA` is dead code in the shipped configuration.
- The ring comes from `MmAllocateContiguousMemory` with a ceiling of `0xffffffff`, so it is below 4 GiB, and is moved up to a 256-byte boundary by adding `0x100` minus its low byte in the Windows 2000 and NT 4.0 builds, so an
  already aligned block moves by `0x100` (the 1999 build's arithmetic differs but its odd branch is never reached). The base register gets that physical address shifted right 8 with bit 29 set. The register can hold more (Linux's
  comment: a 40-bit address, bit 37 selecting coherence), but the NT driver never uses it, so the engine's reach above 4 GiB is unknown.
- There is no descriptor list: the engine reads (output) or writes (input) the ring between two byte-wide pointers in 32-byte
  steps, wrapping at the ring size. Hardware owns one pointer, software the other.
- Data for output is copied into the ring by the CPU (`memmove` from the caller's buffer). There is no scatter-gather and no
  second buffer.
- The configuration word's serial-slot field (bits 6:4) is never set by the NT driver: its register copy starts at zero and no
  code path writes the field, so it stays 0 for both channels. Linux writes 2. Both drivers work on hardware, so either the field
  is unused for these channels or the engine ignores it (unknown; question 1).

## 4. Interrupts

| Fact | Grade | Source |
|---|---|---|
| The NT driver never connects an interrupt in any of the three builds: no interrupt-connect call is imported, it never reads `+0x10` or `+0x14`, and it never sets the trigger pointer or mask. | software expectation | import tables, whole-driver search |
| It is timer driven instead: when a stream starts it arms a periodic kernel timer (due almost at once, period 4 ms) whose DPC does the copy; a periodic timer cannot fire faster than the clock tick, which the HAL sets to 10 ms by default, so about 100 DPCs per second per running stream. | software expectation for the call; the 10 ms is the HAL's default | `sndStartTransferDpc` `0x13160`; [nt-hal.md](../../software/visws/nt-hal.md) |
| The engine's interrupt is Cobalt controller line 22 (Linux's constant; that this is the audio line is a reading of Linux plus the HAL table index, not seen in any NT use). Cause is `+0x10` (bits: input trigger, input overflow, output trigger, output underflow, link error), enable `+0x14`; Linux reads the status then writes ones back to clear, and re-arms by clearing then or-ing the mask. | line, bit roles and write-one-to-clear: inferred | Linux `vwsnd_audio_intr`, `li_enable_interrupts`; [registers.md](registers.md) |
| In the NT HAL the vector for line 22 is `0xb2`, (entry 22 of the HAL's vector table, which has the same value in all three generations' tables). A driver would obtain it with `HalGetInterruptVector` on the internal bus with level 22; for lines 16 and up the HAL only writes the controller's redirection entry and touches no bridge enable. | vector table value: software expectation; that it is the audio line or that a driver doing so works: inferred | `CobaltInt2Vec` in `halborg.dll` 1.3; [nt-hal.md](../../software/visws/nt-hal.md#interrupt-level-to-cobalt-entry) |
| The status register shows raw conditions, not only the enabled ones. Linux clears the bits it is about to enable before setting the mask (`li_enable_interrupts`), clears them again after clearing the mask (`li_disable_interrupts`), and its handler (`li_get_clear_intr_status`) writes all ones to the status and returns the read ANDed with the mask. None of that is needed if masked conditions stayed clear. No code reads the status with the mask at 0 and none relies on a masked bit staying clear; the NT driver never reads it. A model should latch a condition into the status regardless of the mask, clear on a written one, and drive the line from status AND mask. | inferred (software expectation) | Linux `vwsnd.c` 2.6.33 and the 2.4 branch |
| The trigger rule. The engine compares the hardware pointer with the trigger pointer on the low (8 minus trigger-mask) bits only, so the mask value `t` gives an interrupt every 2^(8-t) 32-byte steps: `t` = 0 once per pass of an 8 KiB ring, `t` = 7 every 2 steps. Linux writes the trigger pointer 0 and the trigger mask 13 minus log2 of its fragment size (1 for a 4 KiB fragment), so its triggers fall every fragment and agree with this reading only. The vendor text Linux quotes says a value of 0 implies a mask of 0xff and 7 a mask of 0x01. The formula in Linux's comment, which compares the complement of that mask, would make `t` = 0 trigger on every step and contradicts the sentences beside it. The NT driver leaves both fields 0, so a status bit it never reads would see one trigger per ring pass. | inferred | Linux `li_setup_dma` and the DMA notes before it |

A polling model is enough for the shipped driver. A new driver that wants real interrupts would have to find out what the
engine actually raises, which no software read here does (questions 2 and 3).

## 5. Per-period traffic and ordering (the cost of hosting)

Per DPC with a stream running (`SoundOutTransferDpc` `0x12e10`, `sndLoadDMABuffer` `0x122be`, `GetCurrentWaveOutPosition`
`0x12f48`, `SoundInTransferDpc` `0x12dd4`, `sndFillInputBuffers` `0x127b4`; software expectation):

| Stream | Register accesses per DPC | Width |
|---|---|---|
| output | read of the hardware read pointer (control `+1`), once for the free-space test; when buffers are outstanding, two more pointer reads for the position; one write of the software pointer (control `+0`) after data was copied; the position ioctl, the peak meter and `GetCurrentWaveOutPosition` also read the pointers | all 1 byte |
| input | read of the hardware write pointer (control `+0`) and of the software pointer (control `+1`); one write of the software pointer (control `+1`) after data was copied | all 1 byte |

So three to four byte accesses per stream per tick, about 400 per second for playback alone at the default 10 ms clock, none of
them to the codec. Under a hypervisor where each access leaves the guest, that is a few hundred exits a second; the cost is
dominated by the byte-wide pointer accesses, not the codec. The ring is 8 KiB, which is about 43 ms of 48 kHz 16-bit stereo,
so a DPC late by a few tens of milliseconds underflows.

One-off traffic:

- Start of a stream (`sndStartDMA`): for output, a control-word write to clear enable, two writes to page `0xff010000`
  (`+0x98`, `+0x9c`); then for both directions the base, the configuration, the control word (size and enable in one store), the
  silence word at `0xff00f000 + 0x500` before that store. The counter zeroing (`+0x30c` output, `+0x304` input) and the four
  reads of the time-stamp pair happen in the first DPC that moves data (`sndLoadDMABuffer`, `sndFillInputBuffers`), not in
  `sndStartDMA`. All 32-bit except the pointers.
- The shadow copy of the control word has its low 16 bits (both pointers) and trigger fields always 0, and every 32-bit control
  store sends the whole shadow. So the output start, the output clear-enable before it and the input stop each reset both
  pointer bytes to 0; the pointers are otherwise written only as single bytes. A model must treat a 32-bit control write as
  setting the pointers. Linux first writes the channel-reset bit (`0x80000000`); the NT driver never does.
- Stop: `sndStopDMA` first runs one more fill or load pass (for input that reads the hardware pointer and writes the software
  pointer); then input clears the enable bit with one control-word write; output writes nothing to the engine, it only cancels the
  timer. The output channel therefore keeps its enable bit until the next start clears it (`sndStopDMA` `0x10d24`, all three
  builds). What the engine does with an enabled channel whose pointers are equal is unknown (the Linux comment says it repeats
  the last sample after an underflow).
- Codec accesses (`CODECRegisterWrite`): one status read, two writes, per register: `HwInitializeCodec` makes 7 writes and 2 to 5 reads of
  register 0 and spends about 490 ms of guest time in waits; a rate change makes 1; a volume change 1 to 4.

Ordering that matters (software expectation unless marked):

1. The link-enable write (`+0x00`) must precede every codec access.
2. The configuration and base must be written before the control word, which carries the size and the enable together; the silence word before the
   enable; the input channel's base before anything starts, even for output.
3. The data copy into the ring precedes the software-pointer write; the driver issues no barrier. On x86 the stores arrive in
   program order, so a model may read the ring at or after the pointer write (inferred).
4. A time-stamp pair is read as the channel's counter word first, then its time-stamp word; the high word of the system
   time stamp (`+0x204`) is read before and after and the sequence repeated until equal. Linux's comment says the hardware keeps the two reads consistent when taken in that order; the NT
   order is the same (`GetLiUstMscPair` `0x1393a`).
5. The busy flag must clear on its own: the driver never clears it. A model that never sets it satisfies the driver.

## 6. What the driver needs from the HAL and the NT driver model

| Need | Grade | Source |
|---|---|---|
| Kernel exports, all long-standing: `MmMapIoSpace`, `MmAllocateContiguousMemory`, `MmGetPhysicalAddress`, `MmMapLockedPages`, `IoCreateDevice`, `IoCreateSymbolicLink`, `IoRegisterShutdownNotification`, `IoSetShareAccess`, `IoReportResourceUsage` (once, on unload, with an empty list), `KeInitializeTimerEx`, `KeSetTimerEx`, `KeCancelTimer`, `KeInitializeDpc`, `KeInitializeMutex`, `RtlQueryRegistryValues`, `Zw` registry calls, `ExAllocatePoolWithTag`, `_allshr`. From the HAL: `KeGetCurrentIrql`, `KeStallExecutionProcessor`, `KfAcquireSpinLock`, `KfReleaseSpinLock`. | software expectation (import table) | all three builds |
| All of these exist in Windows XP's kernel and HAL interfaces. Not checked against an XP image. | inferred | n/a |
| Nothing from the bus layer: no `HalGetBusData`, `HalAssignSlotResources`, `HalTranslateBusAddress`, `HalGetInterruptVector`, `IoConnectInterrupt` or `HalGetAdapter`. So the HAL needs only to leave `0xff001000`, `0xff00f000` and `0xff010000` unclaimed by RAM and mappable, to provide a working microsecond stall, and to tick the clock. | software expectation | imports |
| Legacy model, not WDM: `DriverEntry` (`0x1165c`) installs create, close, read, write, device-control, cleanup and shutdown handlers and an unload routine; no `AddDevice`, no PnP or power handlers. It reads `Services\sgisound\Parameters` subkeys, creates `\Device\SGIMixer`, `\Device\SGIWaveOut` and `\Device\SGIWaveIn` (per device) and links under `\DosDevices`, and keeps its mixer settings in the registry. Windows XP still starts such a driver as an automatic or boot-start service with no PnP stack involvement (a general property of the driver model, not read from XP). | software expectation (handlers and names); inferred (XP behaviour) | `entry`, `SoundCardInstanceInit` `0x116a5`, `sndCreateDevice` `0x118da` |
| Both builds are 32-bit x86. The kernel of XP x64 cannot load them; a driver for it is a rewrite from the register contract above. | software expectation (PE machine type) | file headers |
| The user side is `sgisound.dll`, a legacy multimedia driver that issues `DeviceIoControl` calls against the device names and whose imports include `CreateService`, `StartService`, `ChangeServiceConfig` and `mmTaskCreate`; it creates the kernel service when installed. Whether Windows XP's multimedia layer accepts it, and what its install entry creates, were not read (the DLL was inspected for imports and strings only). | software expectation (imports); unknown (XP behaviour) | `sgisound.dll` 5.2.2, Windows 2000 build |
| It would load without the SGI HAL in principle: nothing in it asks the HAL for a bus or an interrupt. What it does need from a machine is the engine at those addresses and a codec that answers register 0. | inferred | follows from the rows above |

## What a host model has to provide for the shipped driver

The minimum set for `sgisound.sys` to initialise and play (all of this is software expectation from the code except where marked):

- Host control: accept the `0x8000`, `0`, `0x4000` sequence, and the 32-bit `0x4100` that PROM 1.1005 stores on Lithium generation 5
  ([boot-path.md](../../software/firmware/visws/boot-path.md#older-releases-and-reset)): bit 14 is link enable as the NT driver uses it, bit 8 is unknown; bit 2 reads 0 before and after. Linux's `li_init` (2.4 branch and 2.6.33) reads no host-control bit after
  link enable, so no ready bit is needed for it; bits 1:0 are only named (`LI_HC_LINK_CODEC`, `LI_HC_LINK_READY`).
- Codec port: command word busy bit that is 0 (or clears at once), 16-bit write and read of data and command; register 0 reads
  `0xc001` for a short time after the reset release (timer note in section 2), then bit 15 clears (within 2 ms: the driver reads at 0, 1 and 2 ms; Linux reads once, so hold the transfer busy until INIT clears if Linux is to load), then after the clear of PDNI in register 28
  bit 14 clears within 580 ms (a model may clear it at once). The value of registers 1 to 28 can be a plain array with the
  data sheet reset values; no reads except register 0.
- DMA channels one and two: the three registers each, byte-granular access to the control word's two low bytes, the enable bit;
  the engine consumes or fills the ring at the sample rate of the selected clock generator (inferred) and advances its pointer.
- The two time-stamp words and counters, and the three odd words in pages 1 and 2, as plain storage (inferred; the driver only
  writes them and the pairs read back).
- A 32-bit write to a channel's control register must load both pointer bytes (see above).
- Registry: `Services\sgisound\Parameters` with at least one device subkey, or the driver does not start.
- No interrupt, no PCI function.

## 7. The 1999 and 5.2.2 NT 4.0 builds against the Windows 2000 build

Read for this page: the 1999 build from Recovery CD-2 (`sgisound.sys` 28,720 bytes, `396c0f4daf6d...`, with its public-symbol
file; 47 of its 157 public names would not become functions, so some routines are unnamed there) and the 5.2.2 NT 4.0 build from
`SGIDMediaSW522nt4.exe` (25,360 bytes, `e791a846d7a1...`, with its full symbol file), each against the Windows 2000 5.2.2 build
(27,168 bytes, `289a9c5f7104...`). Whole functions were read for every routine that touches the engine or the codec. Software expectation as
differences or the lack of them:

| Item | 1999 NT 4.0 | 5.2.2 NT 4.0 | 5.2.2 Windows 2000 |
|---|---|---|---|
| Register traffic: every offset read or written, widths, the three page addresses, the silence and `+0x98`/`+0x9c` words | one set | the same set | the same set; no register is new in any build |
| `HwInitializeCodec` (1999: unnamed routine at `0x115e0`; 5.2.2 NT 4.0 `0x1192c`; Windows 2000 `0x1109c`) | host control `0x8000`, delay 1 ms, `0`, `0x4000`; reg 0 up to 3 reads 1 ms apart; reg 26 `0x0195`; 6 ms; reg 28 `0x4400`; 480 ms; reg 0 PDNO check with one 100 ms retry; input base; reg 27 `0x01d3`; reg 28 `0x5c00`; reg 15 `0x0205`; reg 9 `0x0808`; reg 8 `0x8848` | identical values and delays | identical |
| `SoundDelay` | one clock-tick wait, then the requested milliseconds | the same | the same |
| Codec busy wait (`CODECWaitForReady`) | 10 microsecond polls, 36,000 at most, sticky timeout flag | the same | the same |
| `HwCheckLink` before the link sequence | present (bit 2 clear required, load fails otherwise) | the same | the same |
| Channel register table (`HwAssignDmaOffsets`: the driver's own table has seven rows of 14 bytes; the register sets the rows describe are 12 bytes apart) | same bytes | same bytes | same bytes |
| `sndStartDMA` order and values | pre-clear of enable and `+0x98`/`+0x9c` on output, base, configuration, silence word, control with size 7 and enable | the same | the same |
| Polling | periodic timer, due at once, period 4 ms, DPC copies | the same | the same |
| Ring | 8 KiB. The 1999 build allocates and keeps the block as is when its low byte is zero, otherwise reallocates 8 KiB plus 255 and adds the block's low byte (which does not align it; the branch is not reached with page-aligned blocks) | allocates 8 KiB plus 255 and adds 0x100 minus the low byte, so an aligned block moves up by 0x100: the ring base is never page aligned | the same as 5.2.2 NT 4.0 |
| Per-buffer media-stream history | none | 256 entries of (buffer, counter value) filled as buffers finish in `sndLoadDMABuffer`; software only | the same |
| Sample rates accepted (`sndQueryFormat`) | 4000, 8000, 11025, 16000, 22050, 32000, 44056, 44100, 44144, 47952, 48000, 48048, 56000 Hz; 8 or 16 bits, one or two channels | the same list | the same list |
| Wave capability words (`sndWaveOutGetCaps`) | driver version `0x11`, structure size clamp `0x53` | version `0x402`, clamp `0x54` | version `0x402`, clamp `0x54` |

So nothing in register sequences, rates, ring size, codec start-up values, polling interval or register map separates the 1999
build from the 5.2.2 builds as far as a device model can observe; the visible differences are the ring base alignment (a model
must not assume page alignment) and the capability words. Two builds of one driver agreeing on every access does not settle the
open questions: it shows only that SGI did not change how the driver uses the engine between April 1999 and October 2001. Addresses cited in
this page are the Windows 2000 build's unless a section says otherwise; the 1999 build's are `HwCheckLink` `0x114c0`, `HwInitialize` `0x114f0`,
`sndStartDMA` `0x10f80`, `CODECWaitForReady` `0x11340`, `sndLoadDMABuffer` `0x12ad0`; the 5.2.2 NT 4.0 build's are `CODECWaitForReady` `0x11726`,
`HwCheckLink` `0x11852`, `HwInitialize` `0x1186f`, `sndStartDMA` `0x113f2`, `sndLoadDMABuffer` `0x12b6c`.

### When the codec link is not up

No driver shows what the engine does with a codec command while the link is in reset or not enabled, and neither retries:

- NT: `HwInitialize` (`0x10fdf`) calls `HwCheckLink` before it writes host control; bit 2 set fails the load with
  `0xc000009a` (`SoundCardInstanceInit` `0x116a5`). After that no code tests the link again. A command that leaves busy set is polled for
  36,000 steps of 10 microseconds (about 0.36 s), after which a sticky flag (`CODECWaitForReady` `0x10e96`) is set: every later
  write is dropped without touching the engine and every later read returns `0xff` without a transfer. `HwInitialize` returns failure if the flag is
  set when `HwInitializeCodec` finishes, so a stuck busy bit fails the load.
- Linux: every access waits up to two ticks for busy to clear (no sticky flag); a write that times out is dropped and a read
  returns `-EBUSY` in place of the value (`li_ad1843_wait`, `li_read_ad1843_reg`, `li_write_ad1843_reg`).
- What the real chip does (completes with stale data, drops the command, holds busy, raises the link-error status bit 15) is **unknown** ([question 4](../../questions/visws-audio-open.md#4-how-long-the-codec-busy-flag-stays-set-and-link-failure); the Lithium specification or a link-down test on a real machine would settle it).
  Treat the choice as the emulator's. The least harmful model, which both drivers survive, is to drop a write and return the
  data word unchanged for a read, with busy clear, while the link is disabled or in reset; a busy that never clears makes NT
  stall about 0.36 s and then fail to load.

## The system time counter and the public driver's line references

Read from the public driver (linux-mips 2.4 branch `8ef7d46c94d5`, `drivers/sound/vwsnd.c`, 3,477 lines; the same
file as in 2.6.33). The line numbers below were rechecked against the pinned `references/code/linux-2.4.37` tree, whose copy of the file also has 3,477 lines. Linux is a software expectation. Nothing here comes from the NT binaries.

**The counter at `0xff001200` (`ust_low` `+0x200`, `ust_high` `+0x204`).**

- Width: 64 bits as two 32-bit words, low word first (lines 422-423, 787: the high word shifts left 32 over the low word). Software expectation as Linux's
  definition; the NT drivers use the same two words ([nt-drivers.md](../../software/visws/nt-drivers.md#unadjusted-system-time-sgiustsys-522)).
- Rate: the driver calls it "microseconds since boot" (lines 422-423, 518-519) and says the high word "increments every 2^32
  microseconds" (lines 767-768). The shipped time driver multiplies the read by 1000, which matches a microsecond count scaled to nanoseconds.
  So a 1 MHz free-running count is the best reading (inferred: two software statements agree, no measurement and no clock source named).
  The counter's clock is not named anywhere; "since boot" says it starts near zero at reset (inferred), and the time driver's zero write at load shows it is writable.
- Use by the audio side: it exists to time-stamp media. A channel's time stamp (`+0x300`/`+0x308`) and sample counter (`+0x304`/`+0x30c`) are read as a pair
  (`li_read_USTMSC`, lines 755-788): high word, low word, counter, channel time stamp, high word again, retry until the two high reads agree. The channel
  time stamp is only 32 bits; Linux supplies the upper half from the system counter's high word (line 787). Linux reads the low word and discards it
  (`now_low` is never used); the comment at lines 774-778 says the counter and channel-stamp reads are atomic ("ust will not increment after msc is read").
  Whether the discarded read is what latches the pair is unknown; the NT driver reads counter then stamp without the low-word read, and works.
- What happens in a model that does not count: the NT audio driver reads only `ust_high` (and the channel pair), and uses the result only to
  stamp the media stream counter that the position and A/V-sync calls report. Playback and the driver load do not depend on the count advancing.
  Anything reading `sgiust.sys` (the A/V sync control panels, video capture time stamps) will see time standing still. Minimum model: a 64-bit
  counter that advances from the host's clock at 1 MHz and accepts writes. A counter that stays at zero is enough to load the audio driver.
  Carry between the words and the torn-read behaviour near a carry are unknown ([question 9](../../questions/visws-audio-open.md#9-the-system-time-counter-low-halfword-rule-and-reset)).

**Interrupt routing, with the number 38.** `the_hw_config` (lines 3445-3448) registers the address `0xFF001000` and
`CO_IRQ(CO_APIC_LI_AUDIO)`; kernel interrupt numbers on this machine are 16 plus the Cobalt line ([interrupts](../../platforms/visws/interrupts.md)),
so 38 is Cobalt line 22 (software expectation as Linux's arithmetic; the header defining the audio constant was not re-read here). The handler (`vwsnd_audio_intr`, lines 2241-2251) calls
`li_get_clear_intr_status` (lines 822-829): read `+0x10`, write all ones back, read `+0x14`, return status AND mask. It then runs the read and write halves
on the bits `COMM1_TRIG | COMM1_OVERFLOW` and `COMM2_TRIG | COMM2_UNDERFLOW` (lines 380-384, 1421-1422). A model that never raises the line is safe for the
NT driver, which does not connect it.

**Sample rates.** Linux accepts 4,000 to 49,000 frames a second (`MIN_SPEED`, `MAX_SPEED`, lines 1551-1552; clamp at 2490-2493) and writes the
rate in hertz to codec register 17 (DAC1, `ad1843_setup_dac`, line 1293) and register 20 (ADC, line 1321); the formats are 8-bit signed and unsigned,
16-bit little endian, mu-law and A-law (lines 129-135, 1277-1281). The NT driver writes the same two registers with the roles swapped (register 17 for input, 20 for output; see section 2), and the guides offer 44.1 and 48 kHz
([documents](../../platforms/visws/documents.md)). The rates the NT driver accepts are the `sndQueryFormat` list in section 7 (4000 to 56000 Hz, 13 values). The list its multimedia DLL advertises was not read: unknown (route: `sgisound.dll`'s format table).

**MIDI and game port: none.** Neither drivers' register files nor the Linux driver (no MIDI or joystick code in 3,477 lines) touch one; the guides call the audio hardware a codec
with no MIDI synthesis and bundle a software synthesiser (`yamaha`). Software expectation as absence from the software read; whether the ASIC has an unused one is unknown.
