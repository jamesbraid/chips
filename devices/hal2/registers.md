<!-- generated from devices/hal2/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 7351beb4687d84d6e47371b82692d8166139fbb06cf6bb435736b2e07c8aa7b2 -->

# HAL2 audio chip (Indy and Indigo2): direct window and indirect registers

The audio ASIC of the Indy and Indigo2 (hinv 'A2'). It sits on the HPC3 peripheral bus: four PIO windows (control, AES chips, headphone volume, synth) and a small set of indirect registers reached through an address register and four 16-bit data registers. Sample data moves by HPC3 peripheral-bus DMA, whose registers are in registers-extra.toml (unit hal2_hpc3). Offsets of the direct registers are bytes from the first PIO window; indirect registers are listed at their write address, and the read address is the write address with bit 7 set. No HAL2 specification is held, so every grade comes from shipped software (the IRIX kernel driver, the Indigo2 PROM, the public IRIX diagnostics and header) and from the public Linux and NetBSD drivers; none comes from a measurement. Reset values are unknown: every shipped sequence writes the state it wants instead of relying on one.

Unit `hal2`, macro prefix `HAL2`.

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| pio | byte | Byte offset from the first PBUS PIO window of the HPC3 (physical 0x1fbd8000 on the first HPC3). Window 0 is the control registers, window 1 the AES chips, window 2 the headphone volume, window 3 the synth, each 0x400 bytes after the last. Every register is a 32-bit word whose low 8 or 16 bits are the device register. |
| indirect | byte | Indirect address as written to the address register. Bits 15:12 select a functional block, bits 11:8 an instance, bits 3:2 a parameter and bits 1:0 a read-back word. Bit 7 set means read. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `synth_c` | 0x1104 | rw | 16 |  | indirect | unknown | inferred |  |
| `aesrx_c` | 0x1204 | rw | 16 |  | indirect | unknown | established |  |
| `aestx_c` | 0x1304 | rw | 16 |  | indirect | unknown | established |  |
| `dac_c1` | 0x1404 | rw | 16 |  | indirect | unknown | established |  |
| `dac_c2` | 0x1408 | rw | 32 |  | indirect | unknown | established |  |
| `adc_c1` | 0x1504 | rw | 16 |  | indirect | unknown | established |  |
| `adc_c2` | 0x1508 | rw | 32 |  | indirect | unknown | established |  |
| `synth_map_c` | 0x1604 | w | 16 |  | indirect | unknown | inferred |  |
| `bres_c1` | 0x2104 | rw | 16 | 3 | indirect | unknown | established |  |
| `bres_c2` | 0x2108 | rw | 32 | 3 | indirect | unknown | established |  |
| `utime` | 0x3104 | rw | 64 |  | indirect | unknown | inferred |  |
| `relay_c` | 0x9100 | rw | 16 |  | indirect | unknown | established |  |
| `dma_port_en` | 0x9104 | rw | 16 |  | indirect | unknown | established |  |
| `dma_end` | 0x9108 | rw | 16 |  | indirect | unknown | established |  |
| `dma_drv` | 0x910c | rw | 16 |  | indirect | unknown | established |  |
| `isr` | 0x10 | rw | 32 |  | pio | unknown | established |  |
| `rev` | 0x20 | r | 32 |  | pio | unknown | established |  |
| `iar` | 0x30 | w | 32 |  | pio | unknown | established |  |
| `idr` | 0x40 | rw | 32 | 4 | pio | unknown | established |  |
| `aesrx_sr` | 0x400 | r | 32 | 2 | pio | unknown | inferred |  |
| `aesrx_cr` | 0x408 | rw | 32 | 2 | pio | unknown | established |  |
| `aesrx_ud` | 0x410 | r | 32 | 4 | pio | unknown | inferred |  |
| `aesrx_cs` | 0x420 | r | 32 | 24 | pio | unknown | inferred |  |
| `aestx_sr` | 0x480 | r | 32 |  | pio | unknown | inferred |  |
| `aestx_cr` | 0x484 | rw | 32 | 3 | pio | unknown | established |  |
| `aestx_ud` | 0x490 | w | 32 | 4 | pio | unknown | established |  |
| `aestx_cs` | 0x4a0 | w | 32 | 24 | pio | unknown | established |  |
| `volume` | 0x800 | w | 32 | 2 | pio | unknown | established |  |
| `synth` | 0xc08 | rw | 32 | 6 | pio | unknown | inferred |  |

### Register `synth_c`

Synth DMA control. The kernel driver never touches it; a stand-alone diagnostic writes 0 to 7 and reads each back, so it is a 3-bit read-write field (software expectation). No source says what the synth plays or whether any board has the part. The read address is 0x1184.

### Register `aesrx_c`

AES receiver DMA control. Bits 5, 6 and 7 are timestamp enable, timestamp format and sign extension (Linux); the diagnostics write 0x28 plus the channel number to enable timestamping. The kernel driver writes 2 at start. The read address is 0x1284.

### Register `aestx_c`

AES transmitter DMA control: the DMA channel in bits 2:0, the clock generator id in bits 4:3 and the data type in bits 9:8 (1 mono, 2 stereo). The kernel driver writes 0x21b (channel 3, generator 3, stereo), the PROM 0x10a (channel 2, generator 1, mono) and the field diagnostic 0x213 (channel 3, generator 2, stereo). The read address is 0x1384.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 9:8 | `data_type` | established |  |  | 1 mono, 2 stereo, 3 four-channel. |
| 4:3 | `clock_id` | established |  |  | Bresenham clock generator 1 to 3. |
| 2:0 | `dma_channel` | inferred |  |  | PBUS channel number. Inferred from the diagnostic value 0x213 and from the same layout of the codec registers. |

### Register `dac_c1`

Codec A (DAC) control one: the PBUS channel in bits 2:0, the clock generator id in bits 4:3 and the data type in bits 9:8. In the Indigo arrangement codec A is the DAC and codec B the ADC. The kernel driver writes 0x210 (channel 0, generator 2, stereo) here and 0x209 to adc_c1 (channel 1, generator 1, stereo); Linux and NetBSD use generator 1 for the DAC, so the assignment of generators to codecs is software's choice. The read address is 0x1484.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 9:8 | `data_type` | established |  |  | 1 mono, 2 stereo, 3 four-channel. |
| 4:3 | `clock_id` | established |  |  | Bresenham clock generator 1 to 3. |
| 2:0 | `dma_channel` | established |  |  | PBUS channel number. |

### Register `dac_c2`

Codec A (DAC) control two, written as two data words. Left and right output attenuation (zero is loudest, 31 quietest), a mute bit and two digital output port bits. Linux mutes with both attenuations at 31 and the mute bit set. The read address is 0x1488 for the low word and 0x1489 for the high word.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:23 | `att_left` | established |  |  | Left output attenuation, 0 to 31. |
| 22:18 | `att_right` | established |  |  | Right output attenuation, 0 to 31. |
| 17:16 | `digital_out` | established |  |  | Digital output port bits 1:0. |
| 10 | `mute` | established |  |  | Mute. |

### Register `adc_c1`

Codec B (ADC) control one, same layout as dac_c1. The read address is 0x1584.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 9:8 | `data_type` | established |  |  | 1 mono, 2 stereo, 3 four-channel. |
| 4:3 | `clock_id` | established |  |  | Bresenham clock generator 1 to 3. |
| 2:0 | `dma_channel` | established |  |  | PBUS channel number. |

### Register `adc_c2`

Codec B (ADC) control two, written as two data words: left and right input gain, left and right input select and a mute bit. The read address is 0x1588 and 0x1589.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `mute` | established |  |  | Mute. |
| 9 | `select_left` | established |  |  | Left input select. |
| 8 | `select_right` | established |  |  | Right input select. |
| 7:4 | `gain_left` | established |  |  | Left input gain. |
| 3:0 | `gain_right` | established |  |  | Right input gain. |

### Register `synth_map_c`

Synth DMA handshake control. No shipped software here writes it, so its access is not shown by any source. The read address is 0x1684.

### Register `bres_c1`

Clock generator 1 to 3 control one (the three generators sit 0x100 apart): the master clock select. 0 selects the 48 kHz master, 1 the 44.1 kHz master and 2 the clock recovered by the AES receiver. The read address is the write address plus 0x80.

Array of 3 registers, stride 256.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1:0 | `master` | established | bres_master (master_48k=0, master_44k1=1, aes_rx=2) |  | Master clock select. |

### Register `bres_c2`

Clock generator 1 to 3 control two, a Bresenham rate generator. The output rate is the master rate times the increment divided by the modulus. The driver reduces rate over master to two numbers of at most 16 bits: the increment goes in the low word and (increment minus modulus minus one), masked to 16 bits, in the high word. Linux fixes the increment at 4 and uses modulus = 4 times master over rate, the diagnostics use 4 with modulus 6, 12 and 24 for 32, 16 and 8 kHz from the 48 kHz master, and the PROM uses increment 1, modulus 1 (written as 0xffff) for the master rate itself. Before a change the kernel driver writes increment 0 and the high word 0xffff, then the new master select, then the new pair. The read address is the write address plus 0x80 for the low word (the increment) and plus 0x81 for the high word.

Array of 3 registers, stride 256.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `mod_control` | established |  |  | Increment minus modulus minus one, as a 16-bit value. |
| 15:0 | `increment` | established |  |  | Increment. |

### Register `utime`

Unix timer, four data words: microseconds (word 0, and the low four bits of word 1), tenths of a microsecond (high four bits of word 1) and seconds (words 2 and 3). Loading it arms the timer (status bit 1). The shipped IRIX kernel driver does not use it (its timestamps come from the kernel); only the layout from the public header is recorded. The read address is 0x3184.

### Register `relay_c`

State of the relay pin. Written 1 at start by every driver; the diagnostic comment calls it headphone mode. The read address is 0x9180.

### Register `dma_port_en`

Global DMA port enable, one bit per port. The kernel driver writes 0x1e at start (everything but the synth input) and Linux and NetBSD set and clear single bits around a transfer. Reads back what was written (five bits). The read address is 0x9184.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `codec_rx` | established |  |  | Codec receive port, the ADC. |
| 3 | `codec_tx` | established |  |  | Codec transmit port, the DAC. |
| 2 | `aes_tx` | established |  |  | AES transmitter port. |
| 1 | `aes_rx` | established |  |  | AES receiver port. |
| 0 | `synth_in` | established |  |  | Synth input port. |

### Register `dma_end`

Global DMA endian select, one bit per port with the same bit numbers as dma_port_en. 0 is big endian and 1 little endian. Every shipped sequence runs on a big-endian CPU and leaves the HPC3 channel and descriptor bits big, so this register is the only place a shipped program asks for little-endian samples (NetBSD, for a little-endian encoding; the IRIX loopback diagnostic, for its 'little' choice). What it does to the bytes of each 16-bit sample is not documented: see the byte-order section of the chip page. The read address is 0x9188.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `codec_rx` | established |  |  | Codec receive port, 1 little endian. |
| 3 | `codec_tx` | established |  |  | Codec transmit port, 1 little endian. |
| 2 | `aes_tx` | established |  |  | AES transmitter port, 1 little endian. |
| 1 | `aes_rx` | established |  |  | AES receiver port, 1 little endian. |
| 0 | `synth_in` | established |  |  | Synth input port, 1 little endian. |

### Register `dma_drv`

Global PBUS DMA enable: one bit per HPC3 peripheral-bus channel, bit n lets the chip drive its request line for channel n. The kernel driver writes 0xf (channels 0 to 3); Linux sets the bit of each channel it uses. The read address is 0x918c.

### Register `isr`

Status and reset. Software writes 0x18 to release the chip and the codec from reset (Linux and the diagnostics first write 0 to assert both; the IRIX kernel driver does not). Bit 0 is polled after every indirect-register access and reads 1 while the access is in progress; the kernel driver polls it with no timeout. The meaning of bit 1 (the timer is armed) and bit 2 (codec mode) comes from the public header and Linux only; no shipped binary uses either.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `codec_reset_n` | established |  |  | Codec and synth reset, active low. |
| 3 | `global_reset_n` | established |  |  | Chip reset, active low. |
| 2 | `quad_mode` | inferred |  |  | Codec mode, 0 the Indigo arrangement, 1 four-channel. Public header and Linux only; the driver and the PROM leave it 0. |
| 1 | `ustatus` | inferred |  |  | Read-only. 1 while the unix timer is armed. Public header and Linux only. |
| 0 | `tstatus` | established |  |  | Read-only. 1 while an indirect access is in progress. |

### Register `rev`

Presence and revision. The inventory state is the low 15 bits, which hinv prints as board.major.minor. Indy captures print 4.1.0 and Indigo2 captures 1.1.0, so the registers read 0x4010 and 0x1010 (inferred from the printed decode; no capture shows the raw read). The field diagnostic reads the register forty times and expects the same value each time, and knows boards 0, 1 and 4 and major revision 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `audio_absent` | established |  |  | 1 means no audio module; the driver and the PROM stop when it is set. |
| 14:12 | `board` | established |  |  | Audio module revision. |
| 7:4 | `chip_major` | established |  |  | Major chip revision. |
| 3:0 | `chip_minor` | established |  |  | Minor chip revision. |

### Register `iar`

Indirect address. Writing it starts the access: with bit 7 clear the four data registers are written into the indirect register, with bit 7 set the indirect register is read back into the data registers (word chosen by bits 1:0). Software waits for the busy bit in the status register to clear before using the data registers. For a write all four data registers are meaningful (software zeroes the ones it does not use).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:12 | `block` | established |  |  | Functional block: 1 DMA ports, 2 clock generators, 3 unix timer, 9 global DMA control. |
| 11:8 | `instance` | established |  |  | Instance inside the functional block. |
| 7 | `read` | established |  |  | 1 selects a read. |
| 3:2 | `param` | inferred |  |  | Parameter select inside a block: 1 is the first control word and 2 the second in every block that has two (offsets 4 and 8 in the address). Inferred from the address pattern. |
| 1:0 | `read_word` | established |  |  | Read only: which 16-bit word of the indirect register lands in the first data register (0 is the low word). |

### Register `idr`

The four indirect data registers, 16 bits each (only the low 16 bits count: Linux masks reads with 0xffff). The first holds the low word of an indirect register, the second the next word. An indirect register wider than 16 bits is written by filling the registers before the address write. IDR0 to IDR3 sit 0x10 apart.

Array of 4 registers, stride 16.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `data` | established |  |  | Data word. |

### Register `aesrx_sr`

AES receiver status words 1 and 2 (the second is at the next word). The kernel driver never reads them; two shipped diagnostics do. A field diagnostic reads the low byte of word 2 as flags (software expectation): bit 4 weak or noisy signal, bit 3 cannot lock, bits 2:1 data errors, bit 0 validity error, any of bits 4:0 set counting as a failure. A stand-alone audio diagnostic polls bits 2:1 of word 1, which show which part of the 24-byte channel-status block is current. Whether the bits are sticky or live is unknown. The AES rate code that RAD-class drivers read is a different chip.

Array of 2 registers, stride 4.

### Register `aesrx_cr`

AES receiver control words 1 and 2. The probe in the shipped driver writes 0xab and 1 and expects them back; if either differs it prints 'AES receiver not responding' and fails. A write of 0 to the first resets the receiver chip (diagnostic comment). Bit meanings are unknown.

Array of 2 registers, stride 4.

### Register `aesrx_ud`

AES receiver user-data window, four words.

Array of 4 registers, stride 4.

### Register `aesrx_cs`

AES receiver channel-status bytes, one byte per word, 24 words. The driver reads them to build the received subcode.

Array of 24 registers, stride 4.

### Register `aestx_sr`

AES transmitter status word.

### Register `aestx_cr`

AES transmitter control words 1 to 3, at the next three words. The shipped driver and the PROM write 0, 0x83 and 9 to words 1, 2 and 3 (the driver in the order 1, 3, 2) and the driver expects each back; a mismatch prints 'AES transmitter not responding'. Bit meanings are unknown.

Array of 3 registers, stride 4.

### Register `aestx_ud`

AES transmitter user-data window, four words. The driver clears all four at start.

Array of 4 registers, stride 4.

### Register `aestx_cs`

AES transmitter channel-status bytes, one byte per word, 24 words. The PROM writes 4 to the first and zero to the rest.

Array of 24 registers, stride 4.

### Register `volume`

Headphone and speaker output volume, right then left. NetBSD stores 0 to both at attach and treats 0 as the quiet end. The value range is not given by any source read here. This window is an 8-bit device with its own PBUS PIO timing.

Array of 2 registers, stride 4.

### Register `synth`

Synth block registers (the header calls the part a DOC): page, register select, data low, data high, interrupt status and DRAM access, in that order from the first offset. Neither the shipped IRIX kernel driver nor the PROM touches this window, so only the layout is known.

Array of 6 registers, stride 4.

## Enums

### Enum `bres_master`

| Label | Value | Grade | Source |
|---|---|---|---|
| `master_48k` | 0 | established |  |
| `master_44k1` | 1 | established |  |
| `aes_rx` | 2 | established |  |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `AESRX_BASE` | 0x400 | established |  | pio offset of the AES receiver block |
| `AESTX_BASE` | 0x480 | established |  | pio offset of the AES transmitter block |
| `BRES_FIELD_MAX` | 0xffff | established |  | Largest value of the increment or the modulus: the driver reduces rate over master to two 16-bit numbers |
| `MASTER_44K1` | 0xac44 | established |  | Rate in hertz of the 44.1 kHz master clock (resource 'Crystal441Mclk', '44100 Hz Internal Clock'); the indirect-register select value is 1 |
| `MASTER_48K` | 0xbb80 | established |  | Rate in hertz of the 48 kHz master clock (resource 'Crystal48Mclk', '48 kHz Internal Clock'); the indirect-register select value is 0 |
| `PBUS_CHANNELS` | 0x4 | established |  | Peripheral-bus DMA channels the audio path uses, numbered 0 to 3 |
| `PIO_BASE` | 0x1fbd8000 | established |  | Physical address of the first PBUS PIO window, the base of the pio space |
| `RESET_ASSERT_US` | 0x3de | established |  | Microseconds the field diagnostic holds the chip in reset. A 50 us hold appears in the standalone loopback test; the shipped kernel driver and the PROM never assert reset and write the unreset value directly |
| `RESET_RELEASE_US` | 0x46 | established |  | Microseconds the field diagnostic waits after releasing reset before it uses the indirect registers |
| `REV_SERVER` | 0xffff | inferred |  | Value the diagnostic treats as a machine with no audio module; only the diagnostic's comment says so, no shipped binary compares it. The binaries test bit 15 alone |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `bres_c2` | 0xfffd0004 | vector | increment=4, mod_control=65533 |
| `isr` | 0x18 | vector | tstatus=0, ustatus=0, quad_mode=0, global_reset_n=1, codec_reset_n=1 |
| `rev` | 0x4010 | example | audio_absent=0, board=4, chip_major=1, chip_minor=0 |
