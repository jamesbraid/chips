<!-- generated from devices/hal2/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 62da40ba2b12dc2a89d25687b674d734cbfcab9488a053beaff8439f8f512cab -->

# HAL2 audio chip (Indy and Indigo2): direct window and indirect registers

The audio ASIC of the Indy and Indigo2 (hinv 'A2'). It sits on the HPC3 peripheral bus: four PIO windows (control, AES chips, headphone volume, synth) and a small set of indirect registers reached through an address register and four 16-bit data registers. Sample data moves by HPC3 peripheral-bus DMA, whose registers are in registers-extra.toml (unit hal2_hpc3). Offsets of the direct registers are bytes from the first PIO window; indirect registers are listed at their write address, and the read address is the write address with bit 7 set. No HAL2 specification is held, so every grade comes from shipped software (the IRIX kernel driver, the Indigo2 PROM, the public IRIX diagnostics and header) and from the public Linux and NetBSD drivers; none comes from a measurement. Reset values are unknown: every shipped sequence writes the state it wants instead of relying on one.

Unit `hal2`, macro prefix `HAL2`.
Default source: IRIX 6.5 base set IP22 a2_dd.o (SHA-256 fec2b34d5e93b0565412c16f9ddb466c8628606e156382c853c6e73e97fea516); IP22 PROM 5.3 Rev E (070-1367-012, SHA-256 7b3eb33889bcc40c3dadc7093c06d3e221b6e2a5073acc556f62932b08b6cd8a); IRIX 6.5.7 source: the HAL2 header and the IP22 audio diagnostic source and the standalone diagnostic source (HAL2 tests); public Linux sound/mips/hal2.c and hal2.h at db2ddb871435; public NetBSD sys/arch/sgimips/hpc/haltwo.c and haltworeg.h at 07004b2a9dac.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| pio | byte | Byte offset from the first PBUS PIO window of the HPC3 (physical 0x1fbd8000 on the first HPC3). Window 0 is the control registers, window 1 the AES chips, window 2 the headphone volume, window 3 the synth, each 0x400 bytes after the last. Every register is a 32-bit word whose low 8 or 16 bits are the device register. |
| indirect | byte | Indirect address as written to the address register. Bits 15:12 select a functional block, bits 11:8 an instance, bits 3:2 a parameter and bits 1:0 a read-back word. Bit 7 set means read. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `synth_c` | 0x1104 | rw | 16 |  | indirect | unknown | inferred | IRIX 6.5.7 source: the HAL2 header; public Linux hal2.h H2I_SYNTH_C |
| `aesrx_c` | 0x1204 | rw | 16 |  | indirect | unknown | established | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xae0-0xaf8 (writes 2 at start: the data store at 0xae4-0xae8, then the address 0x1204 = 4612 at 0xaec-0xaf8); public Linux hal2.h H2I_AESRX_C |
| `aestx_c` | 0x1304 | rw | 16 |  | indirect | unknown | established | IRIX 6.5 IP22 a2_dd.o hal2_write_dma_config .text 0x1cf8-0x1d08 (writes 0x21b); IP22 PROM 5.3 Rev E 0xbfc00b58-0xbfc00b70 (0x10a); IRIX diagnostics (0x213) |
| `dac_c1` | 0x1404 | rw | 16 |  | indirect | unknown | established | IRIX 6.5 IP22 a2_dd.o hal2_write_dma_config .text 0x1c78-0x1c90; IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 endian loopback test); public Linux hal2.h H2I_DAC_C1 and hal2_setup_dac; public NetBSD haltwo_set_format |
| `dac_c2` | 0x1408 | rw | 32 |  | indirect | unknown | established | IRIX 6.5.7 source: the IP22 audio diagnostic source and the standalone diagnostic source (HAL2 field diagnostics); IRIX 6.5 IP22 a2_dd.o hal2_set_analog_out_if_params; public Linux hal2.h H2I_DAC_C2 and hal2_gain_put |
| `adc_c1` | 0x1504 | rw | 16 |  | indirect | unknown | established | IRIX 6.5 IP22 a2_dd.o hal2_write_dma_config .text 0x1cb8-0x1ccc; IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 endian loopback test); public Linux hal2.h H2I_ADC_C1 and hal2_setup_adc |
| `adc_c2` | 0x1508 | rw | 32 |  | indirect | unknown | established | IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 endian loopback test); public Linux hal2.h H2I_ADC_C2 and hal2_gain_put |
| `synth_map_c` | 0x1604 | w | 16 |  | indirect | unknown | inferred | IRIX 6.5.7 source: the HAL2 header (address 0x1604); public Linux hal2.h lists 0x1104 for the same name, which looks like a copy of the synth control address |
| `bres_c1` | 0x2104 | rw | 16 | 3 | indirect | unknown | established | IRIX 6.5 IP22 a2_dd.o hal2_write_clockgen .text 0x20b8-0x2114 (the address written is generator number times 0x100 plus 0x2004 for this word and plus 0x2008 for the next); IRIX 6.5.7 source: the standalone diagnostic source (HAL2 field diagnostics); public Linux hal2.h H2I_BRES1_C1 to H2I_BRES3_C1 |
| `bres_c2` | 0x2108 | rw | 32 | 3 | indirect | unknown | established | IRIX 6.5 IP22 a2_dd.o hal2_write_clockgen .text 0x2098-0x20c0 and 0x2150-0x219c; hal2_calculate_rate_frac .text 0x1ec0; IRIX 6.5.7 source: the standalone diagnostic source (HAL2 field diagnostics); public Linux hal2_set_dac_rate |
| `utime` | 0x3104 | rw | 64 |  | indirect | unknown | inferred | IRIX 6.5.7 source: the HAL2 header; public Linux hal2.h H2I_UTIME and its load masks |
| `relay_c` | 0x9100 | rw | 16 |  | indirect | unknown | established | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xb20-0xb2c (writes 1); public Linux hal2_detect; public NetBSD haltwo_attach |
| `dma_port_en` | 0x9104 | rw | 16 |  | indirect | unknown | established | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xa24-0xa34 (writes 0x1e: the data store at 0xa24-0xa28, then the address 0x9104 at 0xa30-0xa34), hal2_write_dma_config; IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 DMA-enable test) (writes and reads back all 32 values of five bits); public Linux hal2.h H2I_DMA_PORT_EN |
| `dma_end` | 0x9108 | rw | 16 |  | indirect | unknown | established | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xa48-0xa68 (writes 0: the address 0x9108 is loaded at 0xa48, the data store is at 0xa5c-0xa60, the address store at 0xa64-0xa68); IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 endian loopback test) (writes 0x18 for the 'little' choice, 0 for big, with the HPC3 channel bit left at big); public NetBSD haltwo_set_format (sets bit 3 for a little-endian encoding); public Linux setup (clears bits 3 and 4) |
| `dma_drv` | 0x910c | rw | 16 |  | indirect | unknown | established | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xa7c-0xaa0 (writes 0xf: the address 0x910c is loaded at 0xa7c, the data store is at 0xa94-0xa98, the address store at 0xa9c-0xaa0); IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 endian loopback test) (writes 3 for channels 0 and 1); public Linux hal2_setup_dac and hal2_setup_adc (set bit n for PBUS channel n) |
| `isr` | 0x10 | rw | 32 |  | pio | unknown | established | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xa14-0xa1c (writes 0x18); IP22 PROM 5.3 Rev E 0xbfc00b44-0xbfc00b50 (writes 0x18), 0xbfc00b74-0xbfc00b84 (polls bit 0); IRIX diagnostics; public Linux hal2.c hal2_detect |
| `rev` | 0x20 | r | 32 |  | pio | unknown | established | IRIX 6.5 IP22 a2_dd.o hal2_probe .text 0x68-0xb8 (bit 15 tests presence, state = value and 0x7fff goes to the inventory); IP22 PROM 5.3 Rev E 0xbfc00b2c-0xbfc00b3c; /sbin/hinv 6.5.30 type 3 line; public Linux hal2_detect |
| `iar` | 0x30 | w | 32 |  | pio | unknown | established | IRIX 6.5 IP22 a2_dd.o hal2_write_clockgen .text 0x20b8-0x20c4; IP22 PROM 5.3 Rev E 0xbfc00b64-0xbfc00b70; public Linux hal2.h and hal2_i_read32 |
| `idr` | 0x40 | rw | 32 | 4 | pio | unknown | established | IRIX 6.5 IP22 a2_dd.o hal2_write_clockgen .text 0x2098-0x20a8 (first two data registers), hal2_write_dma_config; public Linux hal2.h struct hal2_ctl_regs and hal2_i_write32 |
| `aesrx_sr` | 0x400 | r | 32 | 2 | pio | unknown | inferred | IRIX 6.5.7 source: the HAL2 header; public Linux hal2.h struct hal2_aes_regs (rx_stat) |
| `aesrx_cr` | 0x408 | rw | 32 | 2 | pio | unknown | established | IRIX 6.5 IP22 a2_dd.o hal2_init_aesrx .text 0x38b8-0x390c (writes 0xab to the second word and 1 to the first, reads both back and compares the low 8 bits) |
| `aesrx_ud` | 0x410 | r | 32 | 4 | pio | unknown | inferred | IRIX 6.5.7 source: the HAL2 header; public Linux hal2.h struct hal2_aes_regs (rx_ud) |
| `aesrx_cs` | 0x420 | r | 32 | 24 | pio | unknown | inferred | IRIX 6.5 IP22 a2_dd.o hal2_process_aesrx_subcode (reads the channel-status words); public Linux hal2.h struct hal2_aes_regs (rx_st) |
| `aestx_sr` | 0x480 | r | 32 |  | pio | unknown | inferred | IRIX 6.5.7 source: the HAL2 header; public Linux hal2.h struct hal2_aes_regs (tx_stat) |
| `aestx_cr` | 0x484 | rw | 32 | 3 | pio | unknown | established | IRIX 6.5 IP22 a2_dd.o hal2_init_aestx .text 0x3918-0x3a0c (writes 0 to the first word, 9 to the third and 0x83 to the second, reading each back and comparing the low 8 bits); IP22 PROM 5.3 Rev E 0xbfc00c84-0xbfc00ca8 (the same three values) |
| `aestx_ud` | 0x490 | w | 32 | 4 | pio | unknown | established | IRIX 6.5 IP22 a2_dd.o hal2_init_aestx .text 0x3924-0x3950 (clears the four words) |
| `aestx_cs` | 0x4a0 | w | 32 | 24 | pio | unknown | established | IRIX 6.5 IP22 a2_dd.o hal2_init_aestx .text 0x3954-0x3998 (loop of 24 byte stores from the driver's default channel-status block); IP22 PROM 5.3 Rev E 0xbfc00c0c-0xbfc00c80 (word 0 gets 4, the rest 0) |
| `volume` | 0x800 | w | 32 | 2 | pio | unknown | established | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xb58-0xb7c (two stores, the second word from soft state offset 364 and the first from 368); public NetBSD haltworeg.h (right at +0, left at +4); public Linux hal2.h struct hal2_vol_regs |
| `synth` | 0xc08 | rw | 32 | 6 | pio | unknown | inferred | IRIX 6.5.7 source: the HAL2 header; public Linux hal2.h struct hal2_syn_regs (page, register select, data low, data high, interrupt status, DRAM access) |

### Register `synth_c`

Synth DMA control. The kernel driver never touches it; a stand-alone diagnostic writes 0 to 7 and reads each back, so it is a 3-bit read-write field (established). No source says what the synth plays or whether any board has the part. The read address is 0x1184.

### Register `aesrx_c`

AES receiver DMA control. Bits 5, 6 and 7 are timestamp enable, timestamp format and sign extension (Linux); the diagnostics write 0x28 plus the channel number to enable timestamping. The kernel driver writes 2 at start. The read address is 0x1284.

### Register `aestx_c`

AES transmitter DMA control: the DMA channel in bits 2:0, the clock generator id in bits 4:3 and the data type in bits 9:8 (1 mono, 2 stereo). The kernel driver writes 0x21b (channel 3, generator 3, stereo), the PROM 0x10a (channel 2, generator 1, mono) and the field diagnostic 0x213 (channel 3, generator 2, stereo). The read address is 0x1384.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 9:8 | `data_type` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_write_dma_config .text 0x1cf8-0x1d08 (writes 0x21b); IP22 PROM 5.3 Rev E 0xbfc00b58-0xbfc00b70 (0x10a); IRIX diagnostics (0x213) | 1 mono, 2 stereo, 3 four-channel. |
| 4:3 | `clock_id` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_write_dma_config .text 0x1cf8-0x1d08 (writes 0x21b); IP22 PROM 5.3 Rev E 0xbfc00b58-0xbfc00b70 (0x10a); IRIX diagnostics (0x213) | Bresenham clock generator 1 to 3. |
| 2:0 | `dma_channel` | inferred |  | IRIX 6.5 IP22 a2_dd.o hal2_write_dma_config .text 0x1cf8-0x1d08 (writes 0x21b); IP22 PROM 5.3 Rev E 0xbfc00b58-0xbfc00b70 (0x10a); IRIX diagnostics (0x213) | PBUS channel number. Inferred from the diagnostic value 0x213 and from the same layout of the codec registers. |

### Register `dac_c1`

Codec A (DAC) control one: the PBUS channel in bits 2:0, the clock generator id in bits 4:3 and the data type in bits 9:8. In the Indigo arrangement codec A is the DAC and codec B the ADC. The kernel driver writes 0x210 (channel 0, generator 2, stereo) here and 0x209 to adc_c1 (channel 1, generator 1, stereo); Linux and NetBSD use generator 1 for the DAC, so the assignment of generators to codecs is software's choice. The read address is 0x1484.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 9:8 | `data_type` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_write_dma_config .text 0x1c78-0x1c90; IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 endian loopback test); public Linux hal2.h H2I_DAC_C1 and hal2_setup_dac; public NetBSD haltwo_set_format | 1 mono, 2 stereo, 3 four-channel. |
| 4:3 | `clock_id` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_write_dma_config .text 0x1c78-0x1c90; IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 endian loopback test); public Linux hal2.h H2I_DAC_C1 and hal2_setup_dac; public NetBSD haltwo_set_format | Bresenham clock generator 1 to 3. |
| 2:0 | `dma_channel` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_write_dma_config .text 0x1c78-0x1c90; IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 endian loopback test); public Linux hal2.h H2I_DAC_C1 and hal2_setup_dac; public NetBSD haltwo_set_format | PBUS channel number. |

### Register `dac_c2`

Codec A (DAC) control two, written as two data words. Left and right output attenuation (zero is loudest, 31 quietest), a mute bit and two digital output port bits. Linux mutes with both attenuations at 31 and the mute bit set. The read address is 0x1488 for the low word and 0x1489 for the high word.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:23 | `att_left` | established |  | IRIX 6.5.7 source: the IP22 audio diagnostic source and the standalone diagnostic source (HAL2 field diagnostics); IRIX 6.5 IP22 a2_dd.o hal2_set_analog_out_if_params; public Linux hal2.h H2I_DAC_C2 and hal2_gain_put | Left output attenuation, 0 to 31. |
| 22:18 | `att_right` | established |  | IRIX 6.5.7 source: the IP22 audio diagnostic source and the standalone diagnostic source (HAL2 field diagnostics); IRIX 6.5 IP22 a2_dd.o hal2_set_analog_out_if_params; public Linux hal2.h H2I_DAC_C2 and hal2_gain_put | Right output attenuation, 0 to 31. |
| 17:16 | `digital_out` | established |  | IRIX 6.5.7 source: the IP22 audio diagnostic source and the standalone diagnostic source (HAL2 field diagnostics); IRIX 6.5 IP22 a2_dd.o hal2_set_analog_out_if_params; public Linux hal2.h H2I_DAC_C2 and hal2_gain_put | Digital output port bits 1:0. |
| 10 | `mute` | established |  | IRIX 6.5.7 source: the IP22 audio diagnostic source and the standalone diagnostic source (HAL2 field diagnostics); IRIX 6.5 IP22 a2_dd.o hal2_set_analog_out_if_params; public Linux hal2.h H2I_DAC_C2 and hal2_gain_put | Mute. |

### Register `adc_c1`

Codec B (ADC) control one, same layout as dac_c1. The read address is 0x1584.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 9:8 | `data_type` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_write_dma_config .text 0x1cb8-0x1ccc; IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 endian loopback test); public Linux hal2.h H2I_ADC_C1 and hal2_setup_adc | 1 mono, 2 stereo, 3 four-channel. |
| 4:3 | `clock_id` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_write_dma_config .text 0x1cb8-0x1ccc; IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 endian loopback test); public Linux hal2.h H2I_ADC_C1 and hal2_setup_adc | Bresenham clock generator 1 to 3. |
| 2:0 | `dma_channel` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_write_dma_config .text 0x1cb8-0x1ccc; IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 endian loopback test); public Linux hal2.h H2I_ADC_C1 and hal2_setup_adc | PBUS channel number. |

### Register `adc_c2`

Codec B (ADC) control two, written as two data words: left and right input gain, left and right input select and a mute bit. The read address is 0x1588 and 0x1589.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `mute` | established |  | IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 endian loopback test); public Linux hal2.h H2I_ADC_C2 and hal2_gain_put | Mute. |
| 9 | `select_left` | established |  | IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 endian loopback test); public Linux hal2.h H2I_ADC_C2 and hal2_gain_put | Left input select. |
| 8 | `select_right` | established |  | IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 endian loopback test); public Linux hal2.h H2I_ADC_C2 and hal2_gain_put | Right input select. |
| 7:4 | `gain_left` | established |  | IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 endian loopback test); public Linux hal2.h H2I_ADC_C2 and hal2_gain_put | Left input gain. |
| 3:0 | `gain_right` | established |  | IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 endian loopback test); public Linux hal2.h H2I_ADC_C2 and hal2_gain_put | Right input gain. |

### Register `synth_map_c`

Synth DMA handshake control. No shipped software here writes it, so its access is not shown by any source. The read address is 0x1684.

### Register `bres_c1`

Clock generator 1 to 3 control one (the three generators sit 0x100 apart): the master clock select. 0 selects the 48 kHz master, 1 the 44.1 kHz master and 2 the clock recovered by the AES receiver. The read address is the write address plus 0x80.

Array of 3 registers, stride 256.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1:0 | `master` | established | bres_master (master_48k=0, master_44k1=1, aes_rx=2) | IRIX 6.5 IP22 a2_dd.o hal2_write_clockgen .text 0x20b8-0x2114 (the address written is generator number times 0x100 plus 0x2004 for this word and plus 0x2008 for the next); IRIX 6.5.7 source: the standalone diagnostic source (HAL2 field diagnostics); public Linux hal2.h H2I_BRES1_C1 to H2I_BRES3_C1 | Master clock select. |

### Register `bres_c2`

Clock generator 1 to 3 control two, a Bresenham rate generator. The output rate is the master rate times the increment divided by the modulus. The driver reduces rate over master to two numbers of at most 16 bits: the increment goes in the low word and (increment minus modulus minus one), masked to 16 bits, in the high word. Linux fixes the increment at 4 and uses modulus = 4 times master over rate, the diagnostics use 4 with modulus 6, 12 and 24 for 32, 16 and 8 kHz from the 48 kHz master, and the PROM uses increment 1, modulus 1 (written as 0xffff) for the master rate itself. Before a change the kernel driver writes increment 0 and the high word 0xffff, then the new master select, then the new pair. The read address is the write address plus 0x80 for the low word (the increment) and plus 0x81 for the high word.

Array of 3 registers, stride 256.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `mod_control` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_write_clockgen .text 0x2098-0x20c0 and 0x2150-0x219c; hal2_calculate_rate_frac .text 0x1ec0; IRIX 6.5.7 source: the standalone diagnostic source (HAL2 field diagnostics); public Linux hal2_set_dac_rate | Increment minus modulus minus one, as a 16-bit value. |
| 15:0 | `increment` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_write_clockgen .text 0x2098-0x20c0 and 0x2150-0x219c; hal2_calculate_rate_frac .text 0x1ec0; IRIX 6.5.7 source: the standalone diagnostic source (HAL2 field diagnostics); public Linux hal2_set_dac_rate | Increment. |

### Register `utime`

Unix timer, four data words: microseconds (word 0, and the low four bits of word 1), tenths of a microsecond (high four bits of word 1) and seconds (words 2 and 3). Loading it arms the timer (status bit 1). The shipped IRIX kernel driver does not use it (its timestamps come from the kernel); only the layout from the public header is recorded. The read address is 0x3184.

### Register `relay_c`

State of the relay pin. Written 1 at start by every driver; the diagnostic comment calls it headphone mode. The read address is 0x9180.

### Register `dma_port_en`

Global DMA port enable, one bit per port. The kernel driver writes 0x1e at start (everything but the synth input) and Linux and NetBSD set and clear single bits around a transfer. Reads back what was written (five bits). The read address is 0x9184.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `codec_rx` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xa24-0xa34 (writes 0x1e: the data store at 0xa24-0xa28, then the address 0x9104 at 0xa30-0xa34), hal2_write_dma_config; IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 DMA-enable test) (writes and reads back all 32 values of five bits); public Linux hal2.h H2I_DMA_PORT_EN | Codec receive port, the ADC. |
| 3 | `codec_tx` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xa24-0xa34 (writes 0x1e: the data store at 0xa24-0xa28, then the address 0x9104 at 0xa30-0xa34), hal2_write_dma_config; IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 DMA-enable test) (writes and reads back all 32 values of five bits); public Linux hal2.h H2I_DMA_PORT_EN | Codec transmit port, the DAC. |
| 2 | `aes_tx` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xa24-0xa34 (writes 0x1e: the data store at 0xa24-0xa28, then the address 0x9104 at 0xa30-0xa34), hal2_write_dma_config; IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 DMA-enable test) (writes and reads back all 32 values of five bits); public Linux hal2.h H2I_DMA_PORT_EN | AES transmitter port. |
| 1 | `aes_rx` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xa24-0xa34 (writes 0x1e: the data store at 0xa24-0xa28, then the address 0x9104 at 0xa30-0xa34), hal2_write_dma_config; IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 DMA-enable test) (writes and reads back all 32 values of five bits); public Linux hal2.h H2I_DMA_PORT_EN | AES receiver port. |
| 0 | `synth_in` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xa24-0xa34 (writes 0x1e: the data store at 0xa24-0xa28, then the address 0x9104 at 0xa30-0xa34), hal2_write_dma_config; IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 DMA-enable test) (writes and reads back all 32 values of five bits); public Linux hal2.h H2I_DMA_PORT_EN | Synth input port. |

### Register `dma_end`

Global DMA endian select, one bit per port with the same bit numbers as dma_port_en. 0 is big endian and 1 little endian. Every shipped sequence runs on a big-endian CPU and leaves the HPC3 channel and descriptor bits big, so this register is the only place a shipped program asks for little-endian samples (NetBSD, for a little-endian encoding; the IRIX loopback diagnostic, for its 'little' choice). What it does to the bytes of each 16-bit sample is not documented: see the byte-order section of the chip page. The read address is 0x9188.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `codec_rx` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xa48-0xa68 (writes 0: the address 0x9108 is loaded at 0xa48, the data store is at 0xa5c-0xa60, the address store at 0xa64-0xa68); IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 endian loopback test) (writes 0x18 for the 'little' choice, 0 for big, with the HPC3 channel bit left at big); public NetBSD haltwo_set_format (sets bit 3 for a little-endian encoding); public Linux setup (clears bits 3 and 4) | Codec receive port, 1 little endian. |
| 3 | `codec_tx` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xa48-0xa68 (writes 0: the address 0x9108 is loaded at 0xa48, the data store is at 0xa5c-0xa60, the address store at 0xa64-0xa68); IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 endian loopback test) (writes 0x18 for the 'little' choice, 0 for big, with the HPC3 channel bit left at big); public NetBSD haltwo_set_format (sets bit 3 for a little-endian encoding); public Linux setup (clears bits 3 and 4) | Codec transmit port, 1 little endian. |
| 2 | `aes_tx` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xa48-0xa68 (writes 0: the address 0x9108 is loaded at 0xa48, the data store is at 0xa5c-0xa60, the address store at 0xa64-0xa68); IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 endian loopback test) (writes 0x18 for the 'little' choice, 0 for big, with the HPC3 channel bit left at big); public NetBSD haltwo_set_format (sets bit 3 for a little-endian encoding); public Linux setup (clears bits 3 and 4) | AES transmitter port, 1 little endian. |
| 1 | `aes_rx` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xa48-0xa68 (writes 0: the address 0x9108 is loaded at 0xa48, the data store is at 0xa5c-0xa60, the address store at 0xa64-0xa68); IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 endian loopback test) (writes 0x18 for the 'little' choice, 0 for big, with the HPC3 channel bit left at big); public NetBSD haltwo_set_format (sets bit 3 for a little-endian encoding); public Linux setup (clears bits 3 and 4) | AES receiver port, 1 little endian. |
| 0 | `synth_in` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xa48-0xa68 (writes 0: the address 0x9108 is loaded at 0xa48, the data store is at 0xa5c-0xa60, the address store at 0xa64-0xa68); IRIX 6.5.7 source: the IP22 audio diagnostic source (HAL2 endian loopback test) (writes 0x18 for the 'little' choice, 0 for big, with the HPC3 channel bit left at big); public NetBSD haltwo_set_format (sets bit 3 for a little-endian encoding); public Linux setup (clears bits 3 and 4) | Synth input port, 1 little endian. |

### Register `dma_drv`

Global PBUS DMA enable: one bit per HPC3 peripheral-bus channel, bit n lets the chip drive its request line for channel n. The kernel driver writes 0xf (channels 0 to 3); Linux sets the bit of each channel it uses. The read address is 0x918c.

### Register `isr`

Status and reset. Software writes 0x18 to release the chip and the codec from reset (Linux and the diagnostics first write 0 to assert both; the IRIX kernel driver does not). Bit 0 is polled after every indirect-register access and reads 1 while the access is in progress; the kernel driver polls it with no timeout. The meaning of bit 1 (the timer is armed) and bit 2 (codec mode) comes from the public header and Linux only; no shipped binary uses either.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `codec_reset_n` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xa14-0xa1c (writes 0x18); IP22 PROM 5.3 Rev E 0xbfc00b44-0xbfc00b50 (writes 0x18), 0xbfc00b74-0xbfc00b84 (polls bit 0); IRIX diagnostics; public Linux hal2.c hal2_detect | Codec and synth reset, active low. |
| 3 | `global_reset_n` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xa14-0xa1c (writes 0x18); IP22 PROM 5.3 Rev E 0xbfc00b44-0xbfc00b50 (writes 0x18), 0xbfc00b74-0xbfc00b84 (polls bit 0); IRIX diagnostics; public Linux hal2.c hal2_detect | Chip reset, active low. |
| 2 | `quad_mode` | inferred |  | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xa14-0xa1c (writes 0x18); IP22 PROM 5.3 Rev E 0xbfc00b44-0xbfc00b50 (writes 0x18), 0xbfc00b74-0xbfc00b84 (polls bit 0); IRIX diagnostics; public Linux hal2.c hal2_detect | Codec mode, 0 the Indigo arrangement, 1 four-channel. Public header and Linux only; the driver and the PROM leave it 0. |
| 1 | `ustatus` | inferred |  | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xa14-0xa1c (writes 0x18); IP22 PROM 5.3 Rev E 0xbfc00b44-0xbfc00b50 (writes 0x18), 0xbfc00b74-0xbfc00b84 (polls bit 0); IRIX diagnostics; public Linux hal2.c hal2_detect | Read-only. 1 while the unix timer is armed. Public header and Linux only. |
| 0 | `tstatus` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_init .text 0xa14-0xa1c (writes 0x18); IP22 PROM 5.3 Rev E 0xbfc00b44-0xbfc00b50 (writes 0x18), 0xbfc00b74-0xbfc00b84 (polls bit 0); IRIX diagnostics; public Linux hal2.c hal2_detect | Read-only. 1 while an indirect access is in progress. |

### Register `rev`

Presence and revision. The inventory state is the low 15 bits, which hinv prints as board.major.minor. Indy captures print 4.1.0 and Indigo2 captures 1.1.0, so the registers read 0x4010 and 0x1010 (inferred from the printed decode; no capture shows the raw read). The field diagnostic reads the register forty times and expects the same value each time, and knows boards 0, 1 and 4 and major revision 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `audio_absent` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_probe .text 0x68-0xb8 (bit 15 tests presence, state = value and 0x7fff goes to the inventory); IP22 PROM 5.3 Rev E 0xbfc00b2c-0xbfc00b3c; /sbin/hinv 6.5.30 type 3 line; public Linux hal2_detect | 1 means no audio module; the driver and the PROM stop when it is set. |
| 14:12 | `board` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_probe .text 0x68-0xb8 (bit 15 tests presence, state = value and 0x7fff goes to the inventory); IP22 PROM 5.3 Rev E 0xbfc00b2c-0xbfc00b3c; /sbin/hinv 6.5.30 type 3 line; public Linux hal2_detect | Audio module revision. |
| 7:4 | `chip_major` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_probe .text 0x68-0xb8 (bit 15 tests presence, state = value and 0x7fff goes to the inventory); IP22 PROM 5.3 Rev E 0xbfc00b2c-0xbfc00b3c; /sbin/hinv 6.5.30 type 3 line; public Linux hal2_detect | Major chip revision. |
| 3:0 | `chip_minor` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_probe .text 0x68-0xb8 (bit 15 tests presence, state = value and 0x7fff goes to the inventory); IP22 PROM 5.3 Rev E 0xbfc00b2c-0xbfc00b3c; /sbin/hinv 6.5.30 type 3 line; public Linux hal2_detect | Minor chip revision. |

### Register `iar`

Indirect address. Writing it starts the access: with bit 7 clear the four data registers are written into the indirect register, with bit 7 set the indirect register is read back into the data registers (word chosen by bits 1:0). Software waits for the busy bit in the status register to clear before using the data registers. For a write all four data registers are meaningful (software zeroes the ones it does not use).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:12 | `block` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_write_clockgen .text 0x20b8-0x20c4; IP22 PROM 5.3 Rev E 0xbfc00b64-0xbfc00b70; public Linux hal2.h and hal2_i_read32 | Functional block: 1 DMA ports, 2 clock generators, 3 unix timer, 9 global DMA control. |
| 11:8 | `instance` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_write_clockgen .text 0x20b8-0x20c4; IP22 PROM 5.3 Rev E 0xbfc00b64-0xbfc00b70; public Linux hal2.h and hal2_i_read32 | Instance inside the functional block. |
| 7 | `read` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_write_clockgen .text 0x20b8-0x20c4; IP22 PROM 5.3 Rev E 0xbfc00b64-0xbfc00b70; public Linux hal2.h and hal2_i_read32 | 1 selects a read. |
| 3:2 | `param` | inferred |  | IRIX 6.5 IP22 a2_dd.o hal2_write_clockgen .text 0x20b8-0x20c4; IP22 PROM 5.3 Rev E 0xbfc00b64-0xbfc00b70; public Linux hal2.h and hal2_i_read32 | Parameter select inside a block: 1 is the first control word and 2 the second in every block that has two (offsets 4 and 8 in the address). Inferred from the address pattern. |
| 1:0 | `read_word` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_write_clockgen .text 0x20b8-0x20c4; IP22 PROM 5.3 Rev E 0xbfc00b64-0xbfc00b70; public Linux hal2.h and hal2_i_read32 | Read only: which 16-bit word of the indirect register lands in the first data register (0 is the low word). |

### Register `idr`

The four indirect data registers, 16 bits each (only the low 16 bits count: Linux masks reads with 0xffff). The first holds the low word of an indirect register, the second the next word. An indirect register wider than 16 bits is written by filling the registers before the address write. IDR0 to IDR3 sit 0x10 apart.

Array of 4 registers, stride 16.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `data` | established |  | IRIX 6.5 IP22 a2_dd.o hal2_write_clockgen .text 0x2098-0x20a8 (first two data registers), hal2_write_dma_config; public Linux hal2.h struct hal2_ctl_regs and hal2_i_write32 | Data word. |

### Register `aesrx_sr`

AES receiver status words 1 and 2 (the second is at the next word). The kernel driver never reads them; two shipped diagnostics do. A field diagnostic reads the low byte of word 2 as flags (established): bit 4 weak or noisy signal, bit 3 cannot lock, bits 2:1 data errors, bit 0 validity error, any of bits 4:0 set counting as a failure. A stand-alone audio diagnostic polls bits 2:1 of word 1, which show which part of the 24-byte channel-status block is current. Whether the bits are sticky or live is unknown. The AES rate code that RAD-class drivers read is a different chip.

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
| `master_48k` | 0 | established | IRIX 6.5 base set IP22 a2_dd.o (SHA-256 fec2b34d5e93b0565412c16f9ddb466c8628606e156382c853c6e73e97fea516); IP22 PROM 5.3 Rev E (070-1367-012, SHA-256 7b3eb33889bcc40c3dadc7093c06d3e221b6e2a5073acc556f62932b08b6cd8a); IRIX 6.5.7 source: the HAL2 header and the IP22 audio diagnostic source and the standalone diagnostic source (HAL2 tests); public Linux sound/mips/hal2.c and hal2.h at db2ddb871435; public NetBSD sys/arch/sgimips/hpc/haltwo.c and haltworeg.h at 07004b2a9dac |
| `master_44k1` | 1 | established | IRIX 6.5 base set IP22 a2_dd.o (SHA-256 fec2b34d5e93b0565412c16f9ddb466c8628606e156382c853c6e73e97fea516); IP22 PROM 5.3 Rev E (070-1367-012, SHA-256 7b3eb33889bcc40c3dadc7093c06d3e221b6e2a5073acc556f62932b08b6cd8a); IRIX 6.5.7 source: the HAL2 header and the IP22 audio diagnostic source and the standalone diagnostic source (HAL2 tests); public Linux sound/mips/hal2.c and hal2.h at db2ddb871435; public NetBSD sys/arch/sgimips/hpc/haltwo.c and haltworeg.h at 07004b2a9dac |
| `aes_rx` | 2 | established | IRIX 6.5 base set IP22 a2_dd.o (SHA-256 fec2b34d5e93b0565412c16f9ddb466c8628606e156382c853c6e73e97fea516); IP22 PROM 5.3 Rev E (070-1367-012, SHA-256 7b3eb33889bcc40c3dadc7093c06d3e221b6e2a5073acc556f62932b08b6cd8a); IRIX 6.5.7 source: the HAL2 header and the IP22 audio diagnostic source and the standalone diagnostic source (HAL2 tests); public Linux sound/mips/hal2.c and hal2.h at db2ddb871435; public NetBSD sys/arch/sgimips/hpc/haltwo.c and haltworeg.h at 07004b2a9dac |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `AESRX_BASE` | 0x400 | established | IRIX 6.5.7 source: the HAL2 header; IRIX 6.5 IP22 a2_dd.o hal2_init_aesrx .text 0x38c4 and hal2_update_dev .text 0x3cc4 | pio offset of the AES receiver block |
| `AESTX_BASE` | 0x480 | established | IRIX 6.5.7 source: the HAL2 header; IRIX 6.5 IP22 a2_dd.o hal2_init_aestx and hal2_write_aestx_csbyte .text 0x3b08; IP22 PROM 5.3 Rev E 0xbfc00c10 | pio offset of the AES transmitter block |
| `BRES_FIELD_MAX` | 0xffff | established | IRIX 6.5 IP22 a2_dd.o hal2_calculate_rate_frac .text 0x1f08 and 0x1f58 (limit argument 0xffff to kdsp_reduce_frac) | Largest value of the increment or the modulus: the driver reduces rate over master to two 16-bit numbers |
| `MASTER_44K1` | 0xac44 | established | IRIX 6.5 IP22 a2_dd.o hal2_create_mclks .text 0x5d8 and kdsp_441xtal_rate_range (kdsp.a kdsp_di.o .data 0x520) | Rate in hertz of the 44.1 kHz master clock (resource 'Crystal441Mclk', '44100 Hz Internal Clock'); the indirect-register select value is 1 |
| `MASTER_48K` | 0xbb80 | established | IRIX 6.5 IP22 a2_dd.o hal2_create_mclks .text 0x630 and kdsp_48xtal_rate_range (kdsp.a kdsp_di.o .data 0x570) | Rate in hertz of the 48 kHz master clock (resource 'Crystal48Mclk', '48 kHz Internal Clock'); the indirect-register select value is 0 |
| `PBUS_CHANNELS` | 0x4 | established | IRIX 6.5 IP22 a2_dd.o hal2_configure_pbus_dma .text 0x35e8-0x3630 (channels 1, 0, 2 and 3 configured); HPC3 Chip Specification rev 1.4 section 2.6.3.2 and 2.6.4 (audio uses four real-time channels, PBUS 0 to 3) | Peripheral-bus DMA channels the audio path uses, numbered 0 to 3 |
| `PIO_BASE` | 0x1fbd8000 | established | IRIX 6.5.7 source: the HAL2 header; IP22 PROM 5.3 Rev E 0xbfc00b2c; IRIX 6.5 IP22 a2_dd.o hal2_probe .text 0x68-0x70 | Physical address of the first PBUS PIO window, the base of the pio space |
| `RESET_ASSERT_US` | 0x3de | established | IRIX 6.5.7 source: the standalone diagnostic source (HAL2 field diagnostics) SetupHAL2 (us_delay 990 between clearing the status register and writing the unreset value) | Microseconds the field diagnostic holds the chip in reset. A 50 us hold appears in the standalone loopback test; the shipped kernel driver and the PROM never assert reset and write the unreset value directly |
| `RESET_RELEASE_US` | 0x46 | established | IRIX 6.5.7 source: the standalone diagnostic source (HAL2 field diagnostics) SetupHAL2 (us_delay 70 after writing the unreset value) | Microseconds the field diagnostic waits after releasing reset before it uses the indirect registers |
| `REV_SERVER` | 0xffff | inferred | IRIX 6.5.7 source: the standalone diagnostic source (HAL2 revision check) comment ('this is a server model') | Value the diagnostic treats as a machine with no audio module; only the diagnostic's comment says so, no shipped binary compares it. The binaries test bit 15 alone |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `bres_c2` | 0xfffd0004 | vector | increment=4, mod_control=65533 |
| `isr` | 0x18 | vector | tstatus=0, ustatus=0, quad_mode=0, global_reset_n=1, codec_reset_n=1 |
| `rev` | 0x4010 | example | audio_absent=0, board=4, chip_major=1, chip_minor=0 |
