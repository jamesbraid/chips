# HAL2: the Indy and Indigo2 audio chip

HAL2 is the audio ASIC of the Indy (IP24) and Indigo2 (IP22); `hinv` calls it "A2" (`version A2 revision 4.1.0` on Indy captures, `1.1.0` on
Indigo2 captures). It sits on the HPC3's peripheral bus (PBUS): four PIO windows, and sample data on PBUS DMA channels. Labels as in
[AGENTS.md](../../AGENTS.md): **established**, **inferred**, **unknown**; with no HAL2 specification held, a fact read from a driver, the PROM or a diagnostic is **established**, and "established" below means it only for the HPC3 specification pages cited and for what software demonstrably writes. **Established** and **inferred** are as in [AGENTS.md](../../AGENTS.md). The register contract is [registers.md](registers.md) (the chip) and
[registers-extra.md](registers-extra.md) (the HPC3 registers it uses), generated from [registers.toml](registers.toml) and
[registers-extra.toml](registers-extra.toml).

Also searched as: HAL2, A2 audio, "A2" (the `hinv` name), the Indy and Indigo2 audio chip, `hal2.h`, `a2_dd`, `haltwo`, the Indy audio module, Indy bell
(its only PROM sound is the HAL2 start-up tune).

**No HAL2 specification, schematic or data sheet is held.** Every fact comes from software: the IRIX `a2_dd.o` kernel driver
(IRIX 6.5 base set, `usr/cpu/sysgen/IP22boot/a2_dd.o`, SHA-256 `fec2b34d5e93b0565412c16f9ddb466c8628606e156382c853c6e73e97fea516`), the IP22 PROM
5.3 Rev E (`7b3eb338…`, see [prom-software.md](../../software/firmware/ip22/prom-software.md)), the public IRIX 6.5.7 header and audio diagnostics
(the HAL2 header, the HPC3 header, the peripheral-bus header, the IP22 audio diagnostic source, the standalone diagnostic source (HAL2 tests)), the HPC3 Chip
Specification rev 1.4 (the one part of the system documentation that talks about audio: section 2.6.4), and the public Linux `sound/mips/hal2.c` and
`hal2.h` (commit `db2ddb871435`) and NetBSD `sys/arch/sgimips/hpc/haltwo.c` and `haltworeg.h` (commit `07004b2a9dac`). The `a2_dd.o` objects of the
IP26 and IP28 builds (SHA-256 `1d231649…` and `a698e53f…`, 64-bit) were not read; the IP22 object is 32-bit. The object sits in the 6.5 base set's IP22 directory, not in the 6.5.22 or 6.5.30 trees ([audio-drivers.md](../../software/kernel/audio-drivers.md)).
The converter parts for the Challenge and Onyx Audio/Serial Option's HAL2 module are named by a published manual (below); the Indy and Indigo2
modules are described there as functionally equivalent, but no source names their parts.

## Where it sits

- **Direct registers.** PBUS PIO windows 0 to 3 of the first HPC3 (physical `0x1fbd8000` plus `0x400` per window). Window 0 holds the control
  registers, window 1 the AES transmitter and receiver, window 2 the headphone volume, window 3 the synth. All are accessed as 32-bit words; the
  device registers are 16-bit in windows 0 and 3 and 8-bit in windows 1 and 2, set by each window's PIO configuration word (below).
  **Established** ([registers.md](registers.md); drivers and the PROM agree).
- **Interrupt.** One line from the HPC3, shared by every DMA channel except Ethernet, reaches INT2 or INT3 local-1 status bit 4. **Established** from the public Linux `SGI_HPCDMA_IRQ` (local 1 plus 4); the HPC3 specification does not name the line.
  See [Interrupts](#interrupts).
- **Presence and revision.** Bit 15 of `rev` clear means audio present. The shipped driver stores `rev & 0x7fff` as the inventory state and `hinv` prints
  bits 14:12, 7:4 and 3:0, so `4.1.0` is `0x4010` and `1.1.0` is `0x1010` (**inferred**: no capture shows the raw read). A server board reads `0xffff`
  (**inferred**; a diagnostic comment only). Board values 0, 1 and 4 and major revision 1 are the ones the diagnostics accept.

## Indirect registers

The control window has an address register (`iar`) and four 16-bit data registers (`idr0` to `idr3`). To write an indirect register: put the data in the
data registers (zero the unused ones), write the address, wait for bit 0 of `isr` to clear. To read, write the address with bit 7 set and
wait; the result is in `idr0`, and a register wider than 16 bits is read one word at a time with the low address bits selecting the word. **Established**
(IRIX driver, PROM, Linux, NetBSD agree). All the indirect registers are in [registers.md](registers.md).

| Block | Registers | Grade |
|---|---|---|
| Global DMA (9) | relay, port enable, port endian, PBUS drive | established |
| DMA ports (1) | AES in and out control, codec A and B control one and two (clock, channel, mono or stereo, gains, attenuation, mute) | established; synth control inferred |
| Clock generators (2) | three, each a master select and a rate pair | established |
| Unix timer (3) | one 64-bit register | inferred (header and Linux only, no shipped use) |

Start-up in the shipped code (established, IRIX kernel driver `hal2_init`): write `isr` = `0x18` (that driver does not assert reset first; Linux's `hal2_detect` does, writing 0 and then `0x18` before its first indirect write, read in the Linux tree; the diagnostics
write 0, wait 990 us, write `0x18`, wait 70 us), then port enable `0x1e`, port endian 0, PBUS drive `0xf`, the codec and AES-transmitter control words, the AES-receiver control word, the relay
bit 1, the volume words, then the AES receiver and transmitter probes. The PROM's early start-up does the same for the AES transmitter only; its tune player later enables codec A as well ([boot-chime.md](../../platforms/ip22/boot-chime.md)). No source gives a reset value of any register.

## HPC3 PBUS configuration

The audio path programs four kinds of HPC3 register for channels and windows 0 to 3 ([registers-extra.md](registers-extra.md)):

| Register | Address (first HPC3) | Use |
|---|---|---|
| `cfgdma[n]` | `0x1fbdc000` + `0x200` n | timing and data format of the device on DMA channel n |
| `cfgpio[n]` | `0x1fbdd000` + `0x100` n | timing and data format of PIO window n |
| `pbus_bp`, `pbus_dp`, `pbus_ctrl` (n) | `0x1fb80000`, `+4`, `0x1fb81000`, each + `0x2000` n | buffer pointer, descriptor pointer, control and status |
| `intstat`, `misc` | `0x1fbb0000` and `0x1fbb000c`, `0x1fbb0004` | DMA interrupt status, descriptor endian |

**The word `0x8208844`** is what the Linux and NetBSD drivers write to `cfgdma[0]` and `cfgdma[1]` (Linux comment: ignore the specification, write the
value that works; NetBSD copies it). Decoded with the field layout of [registers-extra.md](registers-extra.md):

| Field | Bits | Value | Meaning |
|---|---|---|---|
| `rd_d3`, `wr_d3` | 0, 9 | 0, 0 | two cycles in state D3 |
| `rd_d4`, `wr_d4` | 4:1, 13:10 | 2, 2 | two cycles in D4 |
| `rd_d5`, `wr_d5` | 8:5, 17:14 | 2, 2 | two cycles in D5 |
| `ds_16` | 18 | **0** | 8-bit device |
| `even_high` | 19 | 0 | the device is on bus bits 7:0 |
| `real_time` | 21 | 1 | real-time (non-preemptible) DMA |
| `burst_count` | 26:22 | 0 | (used by general devices only) |
| `drq_live` | 27 | 1 | the live, unsynchronised request line |

**It is not the word the shipped code uses.** The kernel driver (`hal2_configure_dma`, table at `.data` `0x2678`, written and read back), the PROM
(channels 1 to 4, `0xbfc00a7c` to `0xbfc00ab0`), the IRIX diagnostics and the HPC3 specification (section 2.6.4: "should be set to `0x08248844` for the audio
DMA channels") all use `0x08248844`, which differs in one bit: `ds_16` is **1**, a 16-bit device. Established for both words as to who writes
them. What the chip needs is **unknown**: Linux and NetBSD run on real Indys with the 8-bit setting, while the specification says 8-bit transfers to a 16-bit device
are unsupported. Settling it needs the HAL2 specification, or a play test on an Indy or Indigo2 with each word (a model run does not count). The two
words are listed as test vectors in the register file. The specification and the kernel driver both treat HAL2 as a 16-bit device. Both words put even-address bytes on bits 7:0 (`even_high` 0), but Linux's own comment says
they sit on bits 15:8, and its unused `HAL2_PBUS_DMACFG` macro sets `ds_16` and `even_high`, so the byte position is also unsettled. A model should accept any of these and not fault on `ds_16` or `even_high`.

The PIO words the kernel driver and the PROM write, all established as to what the shipped binaries write (kernel driver table at `.data` `0x26a8` and PROM `0xbfc00a28` to `0xbfc00a74`; the public `pbus.h` carries the same values; the HPC3 specification gives no audio PIO words):
window 0 (HAL2 control) `0x00048a45`, 1 (AES) `0x00088e47`, 2 (volume) `0x00011289`, 3 (synth) `0x000c4a25`. The window 0 word is 16-bit, even bytes low (`ds_16` 1, `even_high` 0);
the AES window is 8-bit on bits 15:8; the volume window is 8-bit on bits 7:0; the synth is 16-bit, even high.

The control word of a channel, as the kernel driver builds it (`hal2_start_dma`, established): `fifo_end` `<< 24`, `fifo_beg` `<< 16`, `highwater << 8`, then real-time, `ch_act_ld`
and `ch_act` (`0x70`), the receive bit for input, flush clear, and the little-endian bit clear. Its FIFO table, indexed by PBUS channel, is `beg` 1, 9, 21, 29, `end` 8, 16,
28, 32 and highwater 16, 16, 16, 8 halfwords for channels 0 to 3 (the codec output uses channel 0, the codec input channel 1, the AES transmitter channel 3; the driver creates a fourth device, "Digital In", on channel 2 and writes 2 into the AES receiver's DMA control, so channel 2 is the AES receiver; established). The specification's own suggestion is four-sample FIFOs of `{4, 8, 8, 12}` rows with the highwater at two samples, and Linux
and NetBSD use a four-sample FIFO per direction; no source says the sizes matter for correctness.

## Clocks and sample rates

- **Master clocks.** Two crystal masters, **44100 Hz** and **48000 Hz** (established: the driver's two internal-clock resources, `Crystal441Mclk` and `Crystal48Mclk`, carry those rates,
  and `kdsp_441xtal_rate_range` and `kdsp_48xtal_rate_range` are the single values 44100 and 48000). A third master is the clock recovered by the AES receiver (the driver's
  `kdsp_aes_rate_range` begins 32000 to 48000; the rest of that table was not decoded). The master is selected per generator by `bres_c1`: 0 is 48 kHz, 1 is 44.1 kHz, 2 is the AES clock.
- **Rate generators.** Three Bresenham generators (`bres_c2`, 16-bit increment in the low word, modulus control in the high word). Established:
  `rate = master * increment / modulus`, with the high word written as `(increment - modulus - 1) & 0xffff`. The kernel driver reduces rate over master to two numbers of at most `0xffff`
  and caps the rate at the master. Linux fixes the increment at 4. The diagnostics' own rate list is a check of the formula:

  | Master | Increment | Modulus | High word | Rate |
  |---|---|---|---|---|
  | 48000 | 4 | 4 | `0xffff` | 48000 |
  | 48000 | 4 | 6 | `0xfffd` | 32000 |
  | 48000 | 4 | 12 | `0xfff7` | 16000 |
  | 48000 | 4 | 24 | `0xffeb` | 8000 |
  | 48000 | 1 | 4 | `0xfffc` | 12000 (the standalone test's rate) |
  | 44100 | 4 | 4 | `0xffff` | 44100 |
  | 44100 | 4 | 8 | `0xfffb` | 22050 |
  | 44100 | 4 | 16 | `0xfff3` | 11025 |
  | 44100 or 48000 | 1 | 1 | `0xffff` | the master rate (PROM) |

  Linux picks the 44.1 kHz master when `44100 % rate < 48000 % rate` and the 48 kHz master otherwise, so it gets 11025, 22050 and 44100 exactly and 8000, 16000, 24000 and 48000 exactly;
  other rates are approximated by the integer modulus (32000 picks the 44.1 kHz master, modulus 5, and plays at 35280; a 48 kHz master with modulus 6 would be exact). NetBSD hard-codes increment 4 and modulus 4 and so plays only 44100 and 48000. The smallest rate the two 16-bit fields allow is the master
  divided by 65535 (**inferred**; no source tries it). The generator numbered 1 to 3 is the software's choice of which codec uses it: the kernel driver gives the DAC generator 2, the ADC generator 1 and the AES
  transmitter generator 3, Linux the DAC generator 1 and the ADC generator 2.
- **Changing a rate.** The kernel driver first writes increment 0 and modulus control `0xffff` (stopping the generator), then the master select, then the new pair. Established.
  The diagnostics write the pair alone when only the divisor changes.
- **Timestamps.** The unix timer (indirect `0x3104`) is **inferred** from the header and Linux; the shipped driver does not use it (a search of `a2_dd.o` for the indirect index and of the `kdsp` objects, which are not in this checkout's `root/`, would confirm that for the framework as well).

## Interrupts

- **Source.** The channel raises the shared HPC3 DMA interrupt when it finishes a descriptor whose `xie` bit is set (**established**, HPC3 specification section 2.2: for a transmit channel
  once the last byte of the buffer is in the FIFO, or at the last byte on the device if `eox` is also set). That interrupt is local-1 status bit 4 (mask `0x10`) of the INT2 or INT3.
- **Clearing.** Reading the channel's control register returns the interrupt flag in bit 0 and **clears it** (specification section 3.4: "cleared after read"; the Linux and NetBSD
  handlers do exactly that). **Established** (HPC3 specification section 3.4 for the clear on read). Reading `intstat` has no effect. The chip's `intstat` cannot be read whole: bits 4:0 at one offset and bits 9:5 at the other (specification
  bug note, handled the same way by the IRIX interrupt dispatcher `hpcdma_intr`). There is no source for what level the line has between the read and the next descriptor. Whether it drops on the read and rises again
  at the next `xie` is **unknown**; settled by reading the control register twice after one `xie` on an Indy or Indigo2.
- **The shipped driver takes none.** `a2_dd.o` imports no interrupt-registration routine and `hal2_init_descriptor` clears `xie` in every descriptor it builds (established). It keeps a pointer
  to each channel's buffer-pointer and descriptor-pointer pair and its update routine reads the first (**inferred**: the driver's framework, `kdsp`, was not read), so progress is polled. Linux and NetBSD use the interrupt, with `xie` on every 1 KiB block (Linux) or on the descriptor that ends each interrupt block (NetBSD) and a shared handler that tests the channel's control word.
- **The chip's own interrupt.** None is known: HAL2 has no interrupt-enable or status register in any source.

## DMA byte order with a little-endian CPU

**Short answer for receive (record) data.** On a big-endian CPU, the only case any shipped software runs, HAL2 receive data lands in memory as big-endian 16-bit stereo samples (the more significant byte at the lower address): the driver sets the HPC3 channel big-endian, writes 0 to HAL2's codec-input endian bit and builds big-endian descriptors (established for the writes, **inferred** for the resulting memory order, item 5). For a little-endian CPU the order is **unknown** (item 4 gives the reading that fits the facts; item 6 says what would settle it).

What the sources establish:

1. HPC3 chooses a byte order per DMA channel (`pbus_ctrl` bit 1: 1 little, 0 big) for the data, and one global bit for descriptors (`misc` bit 1). A descriptor has no endian bit. These are
   the contract of [HPC3 byte order](../hpc3/byte-order.md), rows 5 to 7. **Established.**
2. Every shipped program, the kernel driver, the PROM, the diagnostics, Linux and NetBSD, runs on a big-endian CPU and writes the channel bit **0** and the descriptor bit **0** (the PROM clears `misc`
   bit 1 with the `0xbfc00970` to `0xbfc00980` read-modify-write). None sets either bit. Established.
3. HAL2 has its own endian select for each port (`dma_end`, indirect `0x9108`, bit 3 for the codec output and bit 4 for the codec input). The IRIX loopback diagnostic asks for "little" by writing `0x18` to it
   and leaves the HPC3 channel big; NetBSD sets bit 3 when the sample format is little-endian (its only format is native endian, so that branch has never run on a big-endian CPU). The kernel driver writes 0
   and 16-bit stereo samples are big-endian. Established as to who writes what; what the bit does to the bytes is **inferred** (a halfword swap within each 16-bit PBUS transfer).
4. No program has run HAL2 from a little-endian CPU, so the order for a little-endian host is **unknown**. The reading that fits all the facts (**inferred**) is: the descriptors need `misc.des_endian` = 1,
   or pre-swapped words (as for every other HPC3 channel; the bit is global, so NT sets it once for SCSI, Ethernet and audio); a native little-endian 16-bit sample reaches HAL2 as the same
   halfword value either by setting `pbus_ctrl.little` for the channel with `dma_end` clear, or by leaving the channel big and setting `dma_end` for the port, and the two are the same swap if neither
   reorders anything beyond bytes within a halfword. Evidence for the framing: the memory byte stream is the same whichever CPU wrote it, and the held GIO64, MC and MUX specifications show no lane swap in the DMA path
   ([HPC3 byte order](../hpc3/byte-order.md), unknown list).
5. **The receive direction in the shipped driver (IRIX 6.5 base set, IP22 `a2_dd.o`).** The codec input is PBUS channel 1 (`hal2_init` creates it with channel 1 and the input direction; the output device gets channel 0).
   `hal2_start_dma` (`0x12c0` to `0x17c4`) builds the channel control word for an input device as FIFO end, FIFO beginning and highwater from the table, `0x70` (`real_time`, `ch_act_ld`, `ch_act`), `flush` clear,
   `receive` (bit 2) **set**, and then masks bits 1:0 off (`and` with `-4` at `0x15c8`), so `little` is **0** (`0x15a4` to `0x15d4`). Established (whole function read; no other store to a `pbus_ctrl` register builds a word with `little` set).
   `hal2_init` writes `dma_end` (`0x9108`) once, with 0, at `0xa48` to `0xa68` (the address is loaded at `0xa48`, the data stored at `0xa60`, the address stored at `0xa68`), and no other instruction in the object names `0x9108`, so `codec_rx` (bit 4) is **0**. Established for this object (immediates scanned over the whole file).
   The object makes no access to `misc` (`0x1fbb0004`), so descriptor byte order is left to the kernel's board code, not set by the audio driver. `hal2_init_descriptor` (`0x97c`) writes the three descriptor words with no endian field and clears `xie`.
   The input channel's `cfgdma` word is the same `0x08248844` as every other channel (`hal2_configure_pbus_dma` calls `hal2_configure_dma` for channels 1, 0, 2 and 3 from one table at `.data` `0x2678`; `ds_16` 1, `even_high` 0).
   So the shipped driver asks for **big-endian on every layer** for the record path: HPC3 channel big, HAL2 `codec_rx` big, descriptors big. It has no little-endian branch.
   What follows for memory (**inferred**): with all three big and no software swap, a 16-bit sample reaches memory as a big-endian halfword (more significant byte at the lower address), the order a big-endian CPU reads as a native `short`.
   The inference rests on the driver doing no swap itself and the IRIX audio framework (`kdsp.a`, not read in full; its routine names show no byte-swap for the mapped ring buffer) handing the buffer on as it lands. Reading `kdsp_di.o` for a swap on the mapped ring would settle it (not in this checkout's `root/`).
   The lane mapping inside the chip (which PBUS byte of a halfword is the sample's high byte) is not given by any held source and is the same unknown as the `ds_16` and `even_high` question above.
   The little-endian-CPU order stays **unknown**: the shipped driver never sets either bit for the record channel, no source describes the chip's behaviour with `little` or `codec_rx` set, and the PROM only plays (output). Routes tried: this object, the PROM, the held HPC3 specification (section 1.4), the Library (no HAL2 specification under any title), Linux and NetBSD (both big-endian CPUs only).
6. What would settle it: a play of a known asymmetric 16-bit pattern (for example a full-scale ramp, where a byte swap shows as noise) from a little-endian CPU on an Indy or Indigo2, in each of the
   two arrangements; or the HAL2 specification. A run on iris would only show iris's model.

## Recording, stopping and the volume ranges

From the public HPC3 specification and the Linux and NetBSD drivers. Labels as above; the rating is the manual-page one
(established unless stated).

- **Stop and flush on a receive channel (established, HPC3 specification section 2.2, printed pp. 7 and 8).** Clearing
  `ch_act` makes the channel inactive and "effectively aborts" the operation: nothing is flushed. The `flush` bit is the
  graceful stop for a receive channel: HPC3 stops taking data from the device, writes the bytes still in the channel's FIFO to
  memory through the descriptor chain (continuing to following descriptors if the current buffer fills and `eox` is clear), and
  then deactivates the channel; descriptor interrupts still fire. Linux's `hal2_stop_adc` writes only `ch_act_ld` with
  `ch_act` clear, which is the abort form, so nothing is flushed on Linux's stop. The IRIX driver's `hal2_stop_dma` never touches the channel control register, so it
  neither clears `ch_act` nor sets `flush` (established, whole routine read). It clears the device's running flag, shortens the byte count of the current descriptor
  to the position reached and points that descriptor's next-pointer at one of two spare end-of-chain descriptors that `hal2_init` built over a 16-byte buffer, then zeroes the
  ring buffer. Whether the channel then goes idle by itself on the end-of-chain descriptor is **inferred**; no source shows the control register afterwards.
- **When the buffer pointer moves (unknown for PBUS).** The specification gives the GIO64 trigger rule (a receive channel
  asks for the bus when the FIFO holds at least `highwater` bytes, or when the space left in the current buffer is below the
  FIFO's byte count) and says the Ethernet receive count is written back only after a packet's last byte is in memory. It does
  not say when the current buffer pointer of a PBUS channel advances relative to the stores. Reading it needs an idle
  HPC3 (section 5.3 of the specification). Routes tried: the specification, Linux and NetBSD. Linux's playback and capture
  position callbacks read the pointer back (`pbdma_bptr` in `hal2.c`) and NetBSD's `haltwo.c` does not; neither says when it
  advances.
- **Channel endian semantics (established, specification section 1.4).** A channel's `little` bit changes "the GIO64 DMA
  data transfer and the packing or unpacking of data between the device and the fifo", using the 64-bit byte numbering of
  the section (big endian: byte 0 on bits 63:56; little endian: byte 0 on bits 7:0). It does not describe a 16-bit
  PBUS device's lane order beyond that, so what HAL2 sees for `little` = 1 is still the open point above.
- **Input select (inferred).** Bits 8 and 9 of codec B control 2 (`R_SEL`, `L_SEL`) choose the input per channel. Linux
  never sets them: it writes the control word as zero in `hal2_mixer_create` and names the gain control "Mic Capture
  Volume", so select 0 is the microphone input in Linux's expectation. No source names the jacks behind select 1. A
  labelled-by-one-driver reading, so inferred.
- **Gain and attenuation ranges (established, Linux's use).** The ADC gain fields are 4 bits (0 to 15, Linux's
  `hal2_gain_info` maximum 15); the DAC attenuation fields are 5 bits in indirect register 0x1408 (right in bits 22:18, left in bits 27:23; 0 to 31, and
  Linux presents 31 minus the field). Linux mutes by setting both fields to 31 and the mute bit, 0x400, and writes the ADC
  control (0x1508) as zero at start (gain 0, both selects clear). The
  headphone volume window (PBUS window 2, right at +0 and left at +4, 8-bit; physical `0x1fbd8800` and `0x1fbd8804`) is written by NetBSD once, with 0 ("master volume to zero" in its comment), and by the boot PROM every time it plays a tune, with the NVRAM `volume` value in both words (established, IRIX 6.5.7 PROM source and the HAL2 header; see [boot-chime.md](../../platforms/ip22/boot-chime.md)). The PROM treats a `volume` of 0 as "stay silent" and does not write the window then; the factory defaults are 80 and a live capture shows 128 ([prom-environment.md](../../software/firmware/ip22/prom-environment.md)), so 80 and 128 are values firmware writes. The window's range above that and what the chip does with 0 are **unknown**. No source gives any HAL2 register's reset value.

## Not settled

- The reset value of every register, and the state of `dma_end`, `dma_drv` and the generators before any software runs.
- Which `cfgdma` word the chip needs (see above); what `ds_16` does to HAL2's data path.
- The converter parts of the Indy and Indigo2 modules (named only for the Audio/Serial Option module, above; settled by an Indy or Indigo2 board schematic or a photograph of the module), the AES chips' register bits other than the receiver status bits below, the synth block's function and the unix timer. The synth's registers are named a DOC (a wavetable part) in the header, the kernel driver never touches them, and the only
  software that does is a standalone test that writes 0 to 7 to `synth_c` and reads each back, so it is a 3-bit read-write field (established); no source says what the synth plays or whether any board has the part fitted.
- Whether the audio module on the Indigo2 differs from the Indy's beyond the revision (settled by the HAL2 specification or the two boards' schematics).
- The byte order for a little-endian CPU (above).
- Which jack input select 1 is (the manual below makes it the line input, by elimination), the headphone volume window's range, and when a PBUS channel's buffer pointer advances (see
  "Recording, stopping and the volume ranges"; the first two are settled by the HAL2 specification or by a hardware play test, the third by reading the pointer on an idle HPC3). Routes tried: the HPC3 specification, Linux `hal2.c` and `hal2.h`, NetBSD
  `haltwo.c` and `haltworeg.h`; no HAL2 specification is held.
- The IP26 and IP28 `a2_dd.o` objects, which differ from the IP22 one in word size, were not compared. Would be settled by a function-by-function comparison of those two objects against the IP22 one (the 6.5 base set's `IP26boot` and `IP28boot`; not in this checkout's `root/`).

## What the published manual adds

*Audio/Serial Option User's Guide*, document 007-2645-001 (1995), pp. 3, 9-13 and 40-41, describes an audio module built around HAL2 for Challenge and Onyx
systems, whose audio the manual calls "functionally equivalent" to the Indigo2's and Indy's. It is a published hardware description, so these are
**established** for that module and **inferred** for the Indy and Indigo2 modules (same chip, parts not named for those boards):

- HAL2 is a 1 micron, 28K-gate CMOS gate array holding the data path and control logic between the PBUS and the audio devices.
- Two Crystal CS4216 stereo codecs (A and B; 16-bit 64x-oversampling delta-sigma converters with programmable input gain and input switching), a CS8401
  AES3 transmitter and a CS8411 AES3 receiver, a headphone gain circuit, a microphone input circuit and a four-channel-mode relay. The devices attach
  to HAL2 over three-wire serial interfaces.
- In two-channel mode codec A's DAC is the analog output and codec B's ADC the analog input (line or microphone, by software). In four-channel mode both
  codecs run at one rate, codec A's ADC takes the line input, codec B's ADC the microphone input, and codec B's DAC drives the headphone jack at line level.
- Three independent clock generators (AES out, analog in, analog out), each choosing among a 44.1 kHz master, a 48 kHz master and the clock recovered by the AES
  receiver, and scaling it by a rational fraction (Bresenham's algorithm). Each audio device has its own DMA channel and clock generator.
- Serial digital: up to 24-bit samples; input rates 30 to 50 kHz, the rate carried in the stream and usable as the clock source for analog in, analog out
  and digital out; output rates 32, 44.1 and 48 kHz (or the input rate) and divisors of them.

It gives no register, reset, interrupt or error behaviour, so none of the Unknown items about those is settled by it.

## Sources

HPC3 Chip Specification rev 1.4 (22 January 1993); IRIX 6.5 base set `a2_dd.o` (IP22), `kdsp.a` (IP22, `kdsp_di.o`); IP22 PROM 5.3 Rev E; public IRIX 6.5.7 source files named above;
Linux `sound/mips/hal2.c`, `hal2.h`, `arch/mips/include/asm/sgi/hpc3.h` (`db2ddb871435`); NetBSD `haltwo.c`, `haltworeg.h`, `hpcreg.h` (`07004b2a9dac`).
Read: `a2_dd.o` routines `hal2_probe`, `hal2_init`, `hal2_start_dma`, `hal2_stop_dma`, `hal2_configure_dma`, `hal2_configure_pio`, `hal2_write_dma_config`,
`hal2_write_clockgen`, `hal2_calculate_rate_frac`, `hal2_create_mclks`, `hal2_create_clockgen`, `hal2_init_descriptor`, `hal2_init_aesrx` and `hal2_init_aestx` in full; the codec gain and subcode routines and the
interface-parameter routines were read by their register stores only.

## Reset values

**Unknown.** No source gives a reset value for any register. The shipped IRIX kernel driver does not assert reset before its first write; it
writes `isr` = `0x18` directly, while Linux and the diagnostics assert reset first (Linux writes 0 then `0x18`; the diagnostics write 0, wait 990 microseconds, write `0x18`, wait 70). A model must
therefore not depend on a state before the first write. Settled by the HAL2 specification (not held; the Library has no HAL2 document under
any title, only drivers and an emulator's notes) or by a hardware read before any write (needs the owner's approval; no Indy or Indigo2 audio
module is owned).

## Error behaviour

- **Established** (HPC3 spec pp. 26-27): HAL2's FIFOs overflowing or underflowing because the PBUS did not serve them in time is, by the
  specification's own definition, a failure; the specification's worst-case analysis has the least significant audio channel
  ready about 32 microseconds after the start of the analysis, before the next request at 40, at a 25 MHz GIO clock.
- **Established** (kernel driver, PROM, diagnostics): software polls the busy bit of `isr` after each indirect access with no timeout in the kernel
  driver. If the AES receiver probe does not read back what it wrote (`0xab` and `1`), the driver prints that the receiver is not responding
  and fails. Bit 15 of `rev` set means no audio module and the driver and PROM stop.
- **Unknown**: what HAL2 does on an underrun or overrun (silence, repeat or noise), whether any status bit records it (no register in any source does),
  and what the AES receiver's other status bits mean. The low byte of `aesrx_sr` word 2 is read by a field diagnostic as flags (established): bit 4 weak or noisy
  signal, bit 3 cannot lock, bits 2:1 data errors, bit 0 validity error, with any of bits 4:0 set counted as a failure. Bits 2:1 of word 1 are two flags that show which
  part of the 24-byte channel-status block is current (a stand-alone audio diagnostic polls them every millisecond). The kernel driver never reads either word. Whether the bits are
  sticky or live is unknown; the diagnostic reads twice 5 ms apart and then 10000 times, and requires all reads to match. Settled by the HAL2 specification or a play test
  that starves a channel, on hardware.

## Timing and ordering

- **Established** (kernel driver, Linux, NetBSD): an indirect register write is data registers first, then the address; software waits for
  `isr` bit 0 to clear before touching the data registers again. A rate change writes increment 0 and modulus `0xffff` first, then the master
  select, then the new pair ([Clocks and sample rates](#clocks-and-sample-rates)). A reset sequence has the delays above.
- **Established** (HPC3 spec pp. 26-31, a design analysis, not a measurement): the specification gives the audio sample period as 20 microseconds at 48 kHz (the exact period is 1/48000 s, 20.8 microseconds, so the specification's figure is rounded down); the four
  channels carry samples of 8, 16, 16 and 24 bytes; HAL2 holds one sample on the host side, moves it to the device side and requests PBUS
  service about once per period, so HPC3 has about one period to respond. PIO to a PBUS device is limited to 480 nanoseconds so it cannot
  starve DMA, and PBUS PIO and DMA alternate. The specification says PROM and battery-RAM PIO shall not happen while audio runs in real time.
- **Unknown**: when a PBUS channel's buffer pointer advances relative to the stores (see [Not settled](#not-settled)).

## Revision differences

- **Inferred**: `hinv` prints `A2 revision 4.1.0` on Indy captures and `1.1.0` on Indigo2 captures (`rev` reads `0x4010` and `0x1010`); the board
  value is bits 14:12 and the chip major and minor are bits 7:4 and 3:0 ([Where it sits](#where-it-sits)). The diagnostics accept board values 0, 1 and 4
  and major revision 1.
- **Unknown**: what differs between the Indy and Indigo2 audio modules beyond the revision, and whether the 64-bit IP26 and IP28 `a2_dd.o`
  objects differ from the IP22 one in anything but word size. Settled by comparing those objects (held in the 6.5 base set) and by the HAL2
  specification.

## Software expectations

- **IRIX kernel driver** (read in full for the routines named in [Sources](#sources); established): no interrupts (it clears `xie` in every
  descriptor and polls), the shipped `cfgdma` word `0x08248844`, the shipped PIO words, big-endian on every layer, port enable `0x1e`, PBUS drive
  `0xf`, relay 1. The start-up order is in [Indirect registers](#indirect-registers).
- **PROM**: starts the AES transmitter early, then plays its tune through the AES transmitter and codec A ([boot-chime.md](../../platforms/ip22/boot-chime.md)), with the same `cfgdma` word (channels 1 to 4) and PIO words.
- **Linux and NetBSD**: use the interrupt, a four-sample FIFO per direction, and the word `0x8208844`
  ([HPC3 PBUS configuration](#hpc3-pbus-configuration)). Neither has run from a little-endian CPU.

## Sample formats and arithmetic

- **Established** (drivers): stereo samples are 16-bit; on every shipped big-endian CPU they are big-endian halfwords in memory, left before
  right (the little-endian-CPU order is unknown: [DMA byte order](#dma-byte-order-with-a-little-endian-cpu)). The gain, attenuation and rate
  arithmetic is under [Recording, stopping and the volume ranges](#recording-stopping-and-the-volume-ranges) and
  [Clocks and sample rates](#clocks-and-sample-rates).
- **Established** for the Audio/Serial Option module and **inferred** for the Indy and Indigo2 (manual, below): the codec converters are 16-bit 64x-oversampling delta-sigma and the AES paths carry up to 24 bits per sample; the sample rates a module offers include 8, 11.025, 16, 32, 44.1 and 48 kHz and others, from Bresenham-style rational dividers.
- **Unknown**: the headphone volume window's range and zero (the manual gives no register values).

## Errata and driver workarounds

- Established as to who writes what: Linux's comment says to ignore the specification's `cfgdma` word and use `0x8208844`, which differs from the
  specification and the shipped code in one bit (`ds_16`); NetBSD copies it. What the chip needs is unknown ([HPC3 PBUS configuration](#hpc3-pbus-configuration)).
- **Established** (HPC3 spec pp. 37 and 59): the HPC3 DMA interrupt status reads in two pieces, which the IRIX interrupt dispatcher handles; the
  PBUS FIFO RAM write address is misaligned relative to the read address ([HPC3 errata](../hpc3/README.md#errata-and-driver-workarounds)).
- Linux's receive stop writes only the load-enable bit with `ch_act` clear, which aborts without flushing ([Recording, stopping and the volume
  ranges](#recording-stopping-and-the-volume-ranges)).
- No HAL2-specific erratum is held. A HAL2 specification or an SGI service note would settle it.

## Board wiring

- **Established** ([Where it sits](#where-it-sits)): HAL2 is on PBUS PIO windows 0 to 3 of the first HPC3 (`0x1fbd8000` plus `0x400` each) and uses PBUS DMA
  channels 0 to 3. The kernel driver puts codec output on 0, codec input on 1 and the AES receiver on 2 (the driver's device table and its write of 2 to the receiver's DMA control).
  The AES transmitter is on 3 in the kernel driver (`aestx_c` = `0x21b`) and on 2 in the PROM (`0x10a`, [registers.md](registers.md#register-aestx_c)),
  which also puts codec A on 1: software picks each port's channel in its control word (**inferred** from these values and Linux). Its interrupt is the shared
  HPC3 DMA line, local 1 bit 4 of INT2 or INT3.
- **Inferred**: the relay pin (`relay_c`, written 1 by every driver) is the four-channel-mode switching relay. The manual (below) describes that relay
  for the Audio/Serial Option module and gives no register for it, so the mapping is this page's reading for all three modules. In four-channel mode
  the relay routes codec B's output to the headphone jack at line level and lets the microphone jack carry line-level input. The jack behind codec
  input select 1 is therefore inferred to be the line input (codec B's input is "selectable from either the line or microphone inputs"; Linux's
  select 0 is the microphone; [Not settled](#not-settled) keeps it open). The headphone volume window's range is unknown.
- The audio module is on the Indy and Indigo2 boards; a server board with no module reads `rev` = `0xffff` (inferred, a diagnostic comment). The
  converters and AES chips behind HAL2 on the Audio/Serial Option module are in the next section; the Indy and Indigo2 board schematic is not held.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register file](registers.md#registers) and [HPC3 registers it uses](registers-extra.md#registers) |
| reset values | Unknown: no source gives any register's reset value; would be settled by the HAL2 specification or a hardware read before any write ([details](#reset-values)) |
| bring-up sequence | [Indirect registers](#indirect-registers) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [HPC3 PBUS configuration](#hpc3-pbus-configuration) |
| byte order | [DMA byte order with a little-endian CPU](#dma-byte-order-with-a-little-endian-cpu) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations (IRIX, PROM, Linux) | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | [Sample formats and arithmetic](#sample-formats-and-arithmetic) |
| algorithms | [Clocks and sample rates](#clocks-and-sample-rates) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 4 gaps fixed, 13 hardware-only, 0 model approximations listed below.
