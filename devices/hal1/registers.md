<!-- generated from devices/hal1/registers.toml by defs-gen - do not edit, change the source -->
<!-- defs-gen 4 -->
<!-- input sha256 42aad1ba82c8b45a5c9a7a742e4058e8bc4089cb7727c6ed8b6d9fe5c51de82b -->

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
| `int_status` | 0x8 | rw | 8 |  | hal1 | unknown | established |  |
| `adc_ctl` | 0x9 | w | 8 |  | hal1 | unknown | inferred |  |
| `tx_ctl` | 0xa | w | 8 |  | hal1 | unknown | inferred |  |
| `nonaudio_data` | 0xb | w | 8 |  | hal1 | unknown | inferred |  |
| `nonaudio_type` | 0xc | w | 8 |  | hal1 | unknown | inferred |  |

### Register `adc_left`

Left analogue input: input select in bits 1:0 and a gain field above it. The diagnostics build the byte as the host's gain value shifted left two bits OR the select, one word for microphone and one for line. Which gain steps mean which dB is unknown. A model can ignore the register unless it produces sound; a qtest of the DSP-visible side can write and read nothing back (there is no read path).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:2 | `gain` | inferred |  |  | Left input gain; the host value shifted left two. Width of the field is unknown past bit 7. |
| 1:0 | `input_select` | established |  |  | 1 selects the line input, 2 the microphone input (values the diagnostics store); 0 and 3 not seen. |

### Register `adc_right`

Right analogue input gain; the diagnostics write the host gain shifted left two, with no select bits. The input select is held by register 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:2 | `gain` | inferred |  |  | Right input gain. |

### Register `aes_ctl`

Digital audio (AES/EBU or S/PDIF class) receiver control. Values stored: 0x00 and 0x01 (called 'reset' by the two programs, which disagree on which one is reset), 0x07 ('unreset, do not start'), 0x17, 0x1f and 0x5f ('unreset and start'). The values 0x00 to 0x07 therefore select bits 2:0, bit 4 is a 'go' bit and bit 3 and bit 6 appear in the 0x1f and 0x5f test variants. What the individual bits do is unknown; a model needs only to accept the writes.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `go` | inferred |  |  | Set in every 'unreset and start' value, clear in the 'do not start' values. |

### Register `rx_nonaudio_data`

Read-only. After a receive non-audio interrupt the DSP reads this register thirteen times to collect the received channel-status bytes; the diagnostics store each byte. Writes not seen. The read address is established from the port word the programs store before the read, whose register field is 3.

### Register `revision`

Read-only revision key. Both programs read it with the read strobe low and register field 5. The PROM's host loader comments call it register 7 of the Actel part; the address field in the instruction is 5, so the index here follows the instruction and the disagreement is recorded as an open question. Bit 7 clear means the gate array is present; the byte's low 8 bits are the revision number the PROM returns and hinv prints as 'Iris Audio Processor: revision N'. The numeric revision of any shipped board is unknown (no hinv capture of an Indigo was found); a PROM-pass model returns a small value below 0x80.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `absent` | established |  |  | Reads 1 when the part is not fitted; the PROM then reports no audio. |
| 6:0 | `revision` | inferred |  |  | Revision number. |

### Register `sim`

Written once with 0x00 early in the PROM's boot-tune program, first of its register initialisations; its own comment calls it a simulation register. A part that has a test or simulation register behind this index would be put in a known state by the zero. Function otherwise unknown.

### Register `int_enable`

Interrupt enable, one bit per interrupt source with the sense inverted: 0x0e enables the receive block interrupt (status bit 0), 0x0d the receive non-audio interrupt (bit 1), 0x0b the transmit block interrupt (bit 2), 0x07 the transmit non-audio interrupt (bit 3), and 0x0f is stored both to enable the soft interrupt and to disable all of the others. The active-low sense for bits 3:0 is inferred from those five values; the soft-interrupt bit (bit 4) is inferred to be active low as well, which fits the 0x0f enable store but leaves the end-of-test 'disable all' store at 0x0f unexplained. The interrupt output reaches the DSP's IRQB pin.

### Register `int_status`

Read: interrupt status, bits 4:0 as the INT_STATUS constants (the handler reads with register field 8, then stores 0x1f to clear). Write 0x1f: clear all status bits. Write 0x00: force the soft interrupt (status bit 4). The two writes are the only values stored. A qtest can discriminate: a read after the clear store shows 0 in bits 4:0; a force store then raises bit 4 and IRQB.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `soft` | established |  |  | Soft interrupt. |
| 3 | `tx_nonaudio` | established |  |  | Transmit non-audio interrupt. |
| 2 | `tx_block` | established |  |  | Transmit block interrupt. |
| 1 | `rx_nonaudio` | established |  |  | Receive non-audio interrupt. |
| 0 | `rx_block` | established |  |  | Receive block interrupt. |

### Register `adc_ctl`

Analogue-to-digital converter control. Both programs store 0x00 to disable the converter before configuration (the PROM's comment and the diagnostics agree). The diagnostics enable it with 0x01 OR the host's receive sample-rate selector shifted left one. The width and encoding of the rate field are not shown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3:1 | `rate` | inferred |  |  | Receive sample-rate selector; width not shown. |
| 0 | `enable` | established |  |  | 1 enables the A/D converter. |

### Register `tx_ctl`

Transmit control: the digital-to-analogue and digital-output side. The PROM stores 0x8d ('no diagnostic mode, use the AES clock, go'). The diagnostics store 0x80 ('no diagnostic mode, use the 48 kHz clock, do not start') in the dispatch prologue and 0x81 or'd with a transmit sample-rate selector shifted left one to start a test. Bit 7 is therefore the no-diagnostic bit (set in every value seen), bit 0 'go', and the field in between selects the clock; 6 is the AES clock in the PROM's value 0x8d, and the host's own transmit rate selector fills the same field in the diagnostics.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `no_diag` | inferred |  |  | Set in every value stored; the programs name it the no-diagnostic-mode bit. |
| 3:1 | `clock` | inferred |  |  | Sample clock: 6 selects the AES clock (PROM 0x8d), 0 selects the 48 kHz clock (diagnostics 0x80). Other codes are the host's transmit rate selectors; their meaning is unknown. |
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
| `INT_CLEAR_ALL` | 0x1f | established |  | Value stored to register 8 to clear all five interrupt status bits. |
| `INT_STATUS_RX_BLOCK` | 0x1 | established |  | Interrupt status bit set by the receive block interrupt in the DSP diagnostics. |
| `INT_STATUS_RX_NONAUDIO` | 0x2 | established |  | Receive non-audio data interrupt. |
| `INT_STATUS_SOFT` | 0x10 | established |  | Software-forced interrupt. |
| `INT_STATUS_TX_BLOCK` | 0x4 | established |  | Transmit block interrupt. |
| `INT_STATUS_TX_NONAUDIO` | 0x8 | established |  | Transmit non-audio data interrupt. |
| `PORTB_DDR_READ` | 0x7f00 | established |  | Port B data-direction value while reading: pins 14:8 outputs, 7:0 inputs. |
| `PORTB_DDR_WRITE` | 0x7fff | established |  | Port B data-direction value for write cycles: all 15 pins outputs. |
| `PORTB_IDLE` | 0x6000 | established |  | Both strobes high. |
| `PORTB_RD_STROBE` | 0x2000 | established |  | Port B bit 13. A read stores the word with it set, then clear, reads the low byte of port B, and stores it set again. |
| `PORTB_REG_SHIFT` | 0x8 | established |  | Register index sits in port B bits 11:8. |
| `PORTB_WR_STROBE` | 0x4000 | established |  | Port B bit 14. Software writes the word with it set, then clear, then set again; the register takes the byte on the rising edge or while low (the order three stores of the same word with the strobe bit toggled is what both programs issue). |
| `REVISION_ABSENT_BIT` | 0x80 | established |  | Bit 7 of the revision read. Shipped boards read it clear; it is set when the gate array is not present (the pins float high), so the PROM treats it as the presence test. |
