# Creative EMU10K2 audio controller, PCI 1102:0004 (IP35 build driver `emu_dd.o`)

Also known as: Sound Blaster Audigy (the Creative card), Audigy, the "Iris Audio Processor: version EMU" in hinv, the Audigy audio function seen beside the Audigy FireWire and game-port functions on Fuel, Tezro and Origin 300/350.

Mode: **no-spec**. A stub: the probe and the access shape are read, the rest is not.

- **Software expectation.** `emu_init` (`0x0`) in `IP35/usr/cpu/sysgen/IP35boot/emu_dd.o` (SHA-256
  `621698b1da9928b6262022021e17d53d4a86b50e3f637ca6c5f8d4b422d817b4`) registers PCI vendor `0x1102` (4354) and device `0x0004`
  with no flags. `1102:0004` is the Sound Blaster Audigy in the public PCI ID list. The driver exists in the IP35 build and
  not in the IP27, IP30 or IP32 builds. Its object is linked into the IP35 kernel (the string `emu_dd: could not allocate memory
  for subsystem` is in the linked kernel).
- **Software expectation.** `emu_attach` (`0x30`) maps window space 8, 32 bytes, flag word 8192, sets config byte `0x0d` to all ones, sets PCI priority
  1. 32 bytes is the public Audigy's I/O port block size.
- **Software expectation (code read), role unknown.** `emu_ac97_write` (`0x33e0`) polls byte offset `0x1e` bit 7, then stores a halfword
  and a byte in the register block at `0x1c`/`0x1e` and bytes at `0x1c` (the lane arithmetic gives CPU addresses `+0x1c` and
  `+0x1f`), then waits 25 microseconds. The debug dump strings name a STAC97 codec's GPIO register, an AC'97 register
  link-down message, analog input and output, record select, record gain and record mic gain registers, and "voice"
  routines (`emu_voice_*`, `emu_init_efx`, `emu_wrefx`) that load an effects program.
- **Inferred.** The part is the EMU10K2 of the Audigy. The hinv string for it is `Iris Audio Processor: version EMU revision %02X, number %d`,
  with revision the PCI revision byte plus `0xa0` (software expectation: `emu_create_subsys` `0x2f0`). Published hinv captures show it on Fuel, Tezro,
  Origin 300, Origin 350 and Onyx 350 with the Audigy FireWire and game-port functions beside it: an add-in Creative card, not the Tezro tower's
  onboard audio, and absent from IRIX 6.5.22. Detail and sources: [software/kernel/audio-drivers.md](../../software/kernel/audio-drivers.md).
- **Unknown.** Every register meaning, the product that carries it, the DMA programming, the interrupt connection (none is
  imported). Route: read `emu_voice_setup`, `emu_start_dma`, `emu_init_efx` in full against the public Linux `emu10k1`
  driver; find the SGI product name for the card.

## Register map

Software expectation (public Linux `emu10k1` driver, Linux commit `db2ddb871435`, `include/sound/emu10k1.h`; the same port block that the IRIX access shape above matches). The 32-byte I/O window (PCI base address 0) holds a pointer/data pair that reaches a much larger indexed register set (voice, effects and capture registers), plus a few direct registers:

| Offset | Register | Role |
|---|---|---|
| `0x00` | PTR | index into the indexed register set (with a channel number) |
| `0x04` | DATA | data for the indexed register |
| `0x08` | IPR | pending interrupt bits |
| `0x0c` | INTE | interrupt enable bits |
| `0x10` | WC | wall clock counter |
| `0x14` | HCFG | hardware configuration (audio enable, auto-mute, joystick enable) |
| `0x1a` | TIMER | timer terminal count |
| `0x1c` | AC97DATA | 16-bit data for the AC'97 codec access |
| `0x1e` | AC97ADDRESS | 7-bit codec register address; bit 7 reads the codec ready line |
| `0x20`, `0x24`, `0x28`, `0x2c` | PTR2, DATA2, IPR2, INTE2 | the second indexed set for the 24-bit/192 kHz playback engine of later Audigy parts |

The IRIX `emu_ac97_write` shape agrees with `0x1c`, `0x1e` and the ready bit (software expectation, code read above). Whether the IRIX driver uses PTR2 and the rest is unknown; the indexed register set of the Audigy is in the Linux header and is not copied here. Unknown for this SGI card: the register contract of the exact variant; would be settled by reading `emu_voice_setup`, `emu_start_dma` and `emu_init_efx` in full against the Linux header.

## Reset values

Unknown: no document held gives power-on values for the EMU10K2 (Creative publishes no datasheet) and no IRIX path was read for a value it relies on before its first write; would be settled by a register read before first write on a real card, or by reading `emu_init` in full for what it assumes. Software expectation: the Linux driver writes HCFG, INTE and the capture buffer registers first and does not rely on a reset state (see the next section).

## Bring-up sequence

Software expectation (Linux `snd_emu10k1_init`): write HCFG to lock the sound and tank caches and mute-button enable (audio disabled), clear INTE, clear the capture buffer address and size registers and the per-channel interrupt and stop-on-loop enables, initialise every voice, load the page-table base (PTB) and set each channel's map registers to a silent page, then write HCFG with auto-mute, the joystick enable and, on Audigy 2, audio enable. For the SGI card the IRIX order is unknown; would be settled by reading `emu_init`, `emu_attach` (established above as a window and config write) and the code that follows them.

## Interrupts

Software expectation (call list): `emu_dd.o` imports no interrupt allocation or connection call, so the IRIX driver does not take interrupts. The public Linux driver enables sources through INTE and reads IPR (software expectation). Which PCI interrupt pin the card uses on an SGI host is unknown; would be settled by a configuration-space dump of a card.

## DMA and descriptor formats

Software expectation (Linux driver): the part is a PCI bus master. A page table, whose base is written to PTB, maps 4 KiB pages of host memory for the voice engine; each voice has two map registers (MAPA, MAPB) that point at its pages; capture engines (ADC, effects, microphone) use a base address and a size code (ADCBA, FXBA, MICBA with their size registers). For 32-bit page-table entries the Linux driver sets an expanded-memory bit in HCFG when `address_mode` is 0. How the IRIX driver builds its buffers is unknown; would be settled by reading `emu_start_dma` and the voice setup routines.

## Byte order

Software expectation (lane arithmetic from `emu_ac97_write`, above): the CPU is big-endian and the bridge window gives the byte at register `+0x1e` at CPU address `+0x1f`, the same arrangement the [ICE1724 page](../ice1724/README.md#windows-and-byte-lanes) documents. The registers are little-endian PCI registers; that is the Linux driver's assumption (software expectation).

## Error behaviour

Unknown: no error flag or abort behaviour is known for this part; the IRIX driver's error handling was not read. Would be settled by reading `emu_dd.o`'s error registration and handler (strings with `emu_dd:` are in the object) and the Linux IPR bits for fault conditions.

## Timing and ordering

Software expectation (code read): `emu_ac97_write` polls bit 7 of the byte at `0x1e` before touching the codec and waits 25 microseconds after the write (above). Software expectation (Linux): the indexed access is always PTR then DATA; the Audigy IR-enable path holds delays of 500 and 100 microseconds between GPIO steps.

## Revision differences

Software expectation: the hinv revision is the PCI revision byte plus `0xa0` (`emu_create_subsys`, above). Software expectation: the Linux driver changes behaviour by PCI revision and model (Audigy 2 is revision 4: different HCFG bits, second indexed register set). Unknown: the revision the SGI-supported cards carry; would be settled by a published hinv line showing `version EMU revision ..`, none of which the hardware inventory captures held here give beyond the family.

## Software expectations

The IRIX driver (IP35 build only, absent from IRIX 6.5.22) registers `1102:0004`, maps window space 8 for 32 bytes, sets config byte `0x0d` and PCI priority 1, and builds an effects program and voice set from the strings `emu_voice_*`, `emu_init_efx` and `emu_wrefx`. Detail and sources: [audio drivers](../../software/kernel/audio-drivers.md).

## Errata and driver workarounds

No erratum is published. Software expectation: the Linux driver carries per-model and per-revision branches in `snd_emu10k1_init` (above); none has been compared with the IRIX driver.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | Unknown: no document held gives power-on values and the IRIX path is unread; would be settled by a register read before first write or by reading `emu_init` in full |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA and descriptor formats](#dma-and-descriptor-formats) |
| byte order | [Byte order](#byte-order) |
| error behaviour | Unknown: no error flags known and the IRIX error handling is unread; would be settled by reading the driver's error registration and handler |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: an audio controller with no pixels; sample formats are inside the voice engine and not read |
| algorithms | Unknown: the effects (FX8010-class) program the driver loads through `emu_init_efx` and `emu_wrefx` is not decoded; would be settled by reading those routines against the Linux Audigy effects tables |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | Unknown: the card is an add-in Creative board, its subsystem ID, interrupt pin and connectors are not captured; would be settled by a configuration-space dump or a hinv capture of the card |

Checklist: complete
