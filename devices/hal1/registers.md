<!-- generated from devices/hal1/registers.toml by defs-gen - do not edit, change the source -->
<!-- defs-gen 4 -->
<!-- input sha256 b396313e787aa345daede108dd656f8d17c2c6d1f003aec5b858c2de640ffe08 -->

# HAL1 audio gate array behind the Indigo's DSP56001 (R3000 and R4000 boards)

The Indigo's audio converter and digital-audio interface logic. The R4000 board's PROM names it HAL1 and gives it the inventory label 'Iris Audio Processor'; the IRIX diagnostics call it the Actel part. It is NOT memory-mapped: the DSP56001 reaches it through its port B pins, and the MIPS only ever sees its effects through the DSP. This unit therefore describes the 16-register file the DSP microcode reads and writes, not a bus address range. Register n is selected by bits 11:8 of a port B word; bit 14 is a write strobe and bit 13 a read strobe (both idle high), and the data byte travels in bits 7:0. A write is three stores of the port word: strobe high, strobe low, strobe high. A read sets port B bits 14:8 to outputs and 7:0 to inputs, drops the read strobe, loads the pins, and raises the strobe again. Grades: established means the exact port word is in the PROM's shipped DSP program (4.0.5D and 4.0.5G; the register-write constants match the public source of the same program) or in the public IRIX source of the DSP diagnostics; inferred means a reasoned reading of what the value does; unknown means no software shows it. The meaning of each value rests on comments and call order in that software, not on a HAL1 specification, which is not held. Nothing was measured on a board. The prose is in devices/hal1/README.md.

Unit `hal1`, macro prefix `HAL1`.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| hal1 | register index | Register index 0 to 15, the value the DSP puts in bits 11:8 of a port B word. Each register is one byte. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `adc_left` | 0x0 | w | 8 |  | hal1 | unknown | inferred |  |
| `adc_right` | 0x1 | w | 8 |  | hal1 | unknown | inferred |  |
| `aes_ctl` | 0x2 | w | 8 |  | hal1 | unknown | inferred |  |
| `rx_nonaudio_data` | 0x3 | r | 8 |  | hal1 | unknown | established |  |
| `revision` | 0x5 | r | 8 |  | hal1 | unknown | inferred |  |
| `sim` | 0x6 | w | 8 |  | hal1 | unknown | inferred |  |
| `int_enable` | 0x7 | w | 8 |  | hal1 | unknown | inferred |  |
| `int_status` | 0x8 | rw | 8 |  | hal1 | unknown | inferred |  |
| `adc_ctl` | 0x9 | w | 8 |  | hal1 | unknown | inferred |  |
| `tx_ctl` | 0xa | w | 8 |  | hal1 | unknown | inferred |  |
| `nonaudio_data` | 0xb | w | 8 |  | hal1 | unknown | inferred |  |
| `nonaudio_type` | 0xc | w | 8 |  | hal1 | unknown | inferred |  |

### Register `adc_left`

Left analogue input: input select in bits 1:0 and a gain field above it. The diagnostics build the byte as the host's gain value shifted left two bits OR the select, one word for microphone and one for line. The diagnostic also stores 0xfe to this register and then 0xfc and 0xfe to register 1 under the comment 'calibrate the ADC' before anything else (audiotst.asm only; the PROM program never writes registers 0 or 1). Which gain steps mean which dB is unknown. A model can ignore the register unless it produces sound; a qtest of the DSP-visible side can write and read nothing back (there is no read path).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:2 | `gain` | inferred |  |  | Left input gain; the host value shifted left two. Width of the field is unknown past bit 7. |
| 1:0 | `input_select` | established |  |  | 1 selects the line input, 2 the microphone input (values the diagnostics store); 0 and 3 not seen. |

### Register `adc_right`

Right analogue input gain; the diagnostics write the host gain shifted left two, with no select bits (0xfc then 0xfe in the calibrate sequence, see adc_left). The input select is held by register 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:2 | `gain` | inferred |  |  | Right input gain. |

### Register `aes_ctl`

Digital audio (AES/EBU or S/PDIF class) receiver control. Values stored: 0x00 and 0x01 (called 'reset' by the two programs, which disagree on which one is reset), 0x07 ('unreset, do not start'), 0x17, 0x1f and 0x5f ('unreset and start'). Bit 4 is set in every 'unreset and start' value and clear in the 'do not start' ones; the low three bits take the values 0, 1 and 7; bits 3 and 6 appear only in the 0x1f and 0x5f test variants. What the individual bits do is unknown. The PROM program stores 0x01 (binary, both builds); the other values are audiotst.asm only. A model needs only to accept the writes.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `go` | inferred |  |  | Set in every 'unreset and start' value, clear in the 'do not start' values. |

### Register `rx_nonaudio_data`

Read-only. After a receive non-audio interrupt the DSP reads this register thirteen times to collect the received channel-status bytes; the diagnostics store each byte. Writes not seen. The read address is established from the port word the programs store before the read, whose register field is 3.

### Register `revision`

Read-only revision key. Both programs read it with the read strobe low and register field 5. The PROM's host loader comments call it register 7 of the Actel part; the address field in the instruction is 5, so the index here follows the instruction and the disagreement is recorded as an open question. Bit 7 clear means the gate array is present; the byte's low 8 bits are the revision number the PROM returns and hinv prints as 'Iris Audio Processor: revision N'. The numeric revision of any shipped board is unknown (no hinv capture of an Indigo was found); a PROM-pass model returns a small value below 0x80. A 1994 Usenet post (message-id 310u3v$493@fido.asd.sgi.com) quotes hinv on a 4D/35 as 'Iris Audio Processor: revision 3' and says revision 2 would be a problem for the digital input: the same audio board family but not an R4000-board capture, so 3 is the best-supported value without being a reading from this board. Basis for the index: the PROM binary (both builds) stores the read word with register field 5 and the read strobe low before the read.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `absent` | established |  |  | Reads 1 when the part is not fitted; the PROM then reports no audio. |
| 6:0 | `revision` | inferred |  |  | Revision number. |

### Register `sim`

Written once with 0x00 early in the PROM's boot-tune program, first of its register initialisations; its own comment calls it a simulation register. A part that has a test or simulation register behind this index would be put in a known state by the zero. Function otherwise unknown.

### Register `int_enable`

Interrupt enable, one bit per interrupt source with the sense inverted: 0x0e enables the receive block interrupt (status bit 0), 0x0d the receive non-audio interrupt (bit 1), 0x0b the transmit block interrupt (bit 2), 0x07 the transmit non-audio interrupt (bit 3), and 0x0f is stored both to enable the soft interrupt and to disable all of the others. The active-low sense for bits 3:0 is inferred from those five values; bit 4 is clear in every value stored, including 0x0f, which the diagnostic uses both to 'enable soft interrupts' and to 'disable all interrupts', so the soft interrupt is either never maskable by this register or enabled by the same bits-3:0-high value; bit 4 itself has no demonstrated role. Basis: audiotst.asm only; the PROM program never writes this register. The interrupt output reaches the DSP's IRQB pin.

### Register `int_status`

Interrupt status, bits 4:0 as the INT_STATUS constants. The handler reads with register field 8, then stores 0x1f ('clear interrupts'); a store of 0x00 is commented 'cause soft interrupts'. Polarity is inferred active low: each of the five tests masks the read value with the source's bit and takes the passing branch when the result is zero (AND, then jump-if-equal; the DSP56001 manual sets Z when the 24-bit result is zero), and the error text for a nonzero result is 'interrupt bit missing'. That reads 0 for a pending source, in line with the active-low enable register, and fits 0x1f as 'nothing pending' and 0x00 as 'force'. Whether a 0x00 store forces all five bits or only the soft one is unknown. A qtest cannot decide the polarity from the host side; once a DSP model exists, read after a clear and after a force store and compare with the five tests.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `soft` | established |  |  | Soft interrupt. |
| 3 | `tx_nonaudio` | established |  |  | Transmit non-audio interrupt. |
| 2 | `tx_block` | established |  |  | Transmit block interrupt. |
| 1 | `rx_nonaudio` | established |  |  | Receive non-audio interrupt. |
| 0 | `rx_block` | established |  |  | Receive block interrupt (audiotst.asm only). |

### Register `adc_ctl`

Analogue-to-digital converter control. Both programs store 0x00 to disable the converter before configuration (the PROM's comment and the diagnostics agree). The diagnostics enable it with 0x01 OR the host's receive sample-rate selector shifted left one. The width and encoding of the rate field are not shown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6:1 | `rate` | inferred |  |  | Receive sample-rate selector, the host test's code shifted left one; same layout as the transmit side (tx_ctl: bit 1 multiply by 2/3, bits 3:2 clock source, bits 6:4 divide). Layout from comments in the public host-side audio test source and audiotst.asm; no shipped binary writes a nonzero rate here. |
| 0 | `enable` | established |  |  | 1 enables the A/D converter. |

### Register `tx_ctl`

Transmit control: the digital-to-analogue and digital-output side. The PROM stores 0x8d (binary, both builds; its comment: no diagnostic mode, use the AES clock, go). The diagnostics store 0x80 (no diagnostic mode, 48 kHz clock, do not start) in the dispatch prologue and 0x81 or'd with the host's transmit sample-rate code shifted left one to start a test. The code layout is described in a comment in the public host-side audio test source: bit 0 multiply by 2/3, bits 2:1 clock source (00 is 48 kHz, 01 44.1 kHz, 10 video, 11 AES receiver), bits 5:3 divide; shifted left one that gives the fields below. The PROM's 0x8d is then source 3 (AES receiver), no multiply, no divide, go. Source-only for the layout; the PROM binary shows only the value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `no_diag` | inferred |  |  | Set in every value stored; the programs name it the no-diagnostic-mode bit. |
| 6:4 | `divide` | inferred |  |  | Scale the rate down (0 none, 1 by 2, 2 by 3, per the host-side test source comment). |
| 3:2 | `clock_source` | inferred |  |  | 0 48 kHz, 1 44.1 kHz, 2 video, 3 AES receiver (host-side test source comment); 3 in the PROM's 0x8d, 0 in the diagnostic's 0x80. |
| 1 | `ratio` | inferred |  |  | Multiply the selected rate by 2/3 (host-side test source comment); never set in the PROM value. |
| 0 | `go` | established |  |  | 1 starts the transmitter. |

### Register `nonaudio_data`

Transmit non-audio data byte. The DSP writes four bytes in a row for each block of channel-status (type 0), user (type 1) or general-purpose control (type 2) data, after selecting the type in register 12. Byte 0's bit 0 selects consumer (0) or professional (1) channel status; the other byte meanings are the standard digital-audio channel-status layout as the diagnostics' comments quote it and are not otherwise verified.

### Register `nonaudio_type`

Transmit non-audio data type and reset. The PROM stores 0x00 as part of initialisation. The diagnostics store 0x00, 0x01 or 0x02 to select channel-status, user or general-purpose data and 0x40 then 0x00 to reset the sample address clock.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `reset_address_clock` | inferred |  |  | Pulsed high then cleared to restart the sample address counter. |
| 1:0 | `type` | inferred |  |  | 0 channel status, 1 user bits, 2 general-purpose control. |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `INT_CLEAR_ALL` | 0x1f | established |  | Value the diagnostic stores to register 8 to clear pending interrupts (audiotst.asm only). |
| `INT_STATUS_RX_BLOCK` | 0x1 | established |  | Mask for the receive block interrupt bit of the status read. Basis: audiotst.asm only, no shipped binary. Polarity: the diagnostic accepts the interrupt when this bit reads 0 (see int_status), so the bit is a position, not a level. |
| `INT_STATUS_RX_NONAUDIO` | 0x2 | established |  | Mask for the receive non-audio interrupt bit (audiotst.asm only). |
| `INT_STATUS_SOFT` | 0x10 | established |  | Mask for the software-forced interrupt bit (audiotst.asm only). |
| `INT_STATUS_TX_BLOCK` | 0x4 | established |  | Mask for the transmit block interrupt bit (audiotst.asm only). |
| `INT_STATUS_TX_NONAUDIO` | 0x8 | established |  | Mask for the transmit non-audio interrupt bit (audiotst.asm only). |
| `PORTB_DDR_READ` | 0x7f00 | established |  | Port B data-direction value while reading: pins 14:8 outputs, 7:0 inputs. |
| `PORTB_DDR_WRITE` | 0x7fff | established |  | Port B data-direction value for write cycles: all 15 pins outputs. |
| `PORTB_IDLE` | 0x6000 | established |  | Both strobes high. |
| `PORTB_RD_STROBE` | 0x2000 | established |  | Port B bit 13. A read stores the word with it clear, reads the low byte of port B, and stores it set again; the PROM table shows the first and last stores, the diagnostic the same. Basis: PROM binary (both builds) and audiotst.asm. |
| `PORTB_REG_SHIFT` | 0x8 | established |  | Register index sits in port B bits 11:8. |
| `PORTB_WR_STROBE` | 0x4000 | established |  | Port B bit 14. Software stores the word with it set, then clear, then set again (three stores). Which level or edge latches the byte is unknown. Basis: PROM binary (both builds) and audiotst.asm. |
| `REVISION_ABSENT_BIT` | 0x80 | established |  | Bit 7 of the revision read. The PROM binary (both builds) treats a set bit as no audio. That the pins float high when the part is absent, and that every shipped part reads it clear, is stated only by a comment in the public PROM audio probe source, so that reason is source-only. |
