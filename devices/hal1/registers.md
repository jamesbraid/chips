<!-- generated from devices/hal1/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 3c23f6a0d8782548d354bb261dd06d74e1aa6e6cd719c67e8b7429d9b860f99a -->

# HAL1 audio gate array behind the Indigo's DSP56001 (R3000 and R4000 boards)

The Indigo's audio converter and digital-audio interface logic. The R4000 board's PROM names it HAL1 and gives it the inventory label 'Iris Audio Processor'; the IRIX diagnostics call it the Actel part. It is NOT memory-mapped: the DSP56001 reaches it through its port B pins, and the MIPS only ever sees its effects through the DSP. This unit therefore describes the 16-register file the DSP microcode reads and writes, not a bus address range. Register n is selected by bits 11:8 of a port B word; bit 14 is a write strobe and bit 13 a read strobe (both idle high), and the data byte travels in bits 7:0. A write is three stores of the port word: strobe high, strobe low, strobe high. A read sets port B bits 14:8 to outputs and 7:0 to inputs, drops the read strobe, loads the pins, and raises the strobe again. Grades (established throughout: no HAL1 specification is held): established means the exact port word is in the PROM's shipped DSP program (4.0.5D and 4.0.5G; the register-write constants match the public source of the same program) or in the public IRIX source of the DSP diagnostics; inferred means a reasoned reading of what the value does; unknown means no software shows it. The meaning of each value rests on comments and call order in that software, not on a HAL1 specification, which is not held. Nothing was measured on a board. The prose is in devices/hal1/README.md.

Unit `hal1`, macro prefix `HAL1`.
Default source: PROM 070-8116-004 and -005 DSP boot-tune program (HPC1 DSP SRAM load tables); public IRIX source: the standalone diagnostic source (IP20 DSP tests, including the audio diagnostic DSP program and its include file) and the IP20 PROM source (audio probe DSP program).

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| hal1 | register index | Register index 0 to 15, the value the DSP puts in bits 11:8 of a port B word. Each register is one byte. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `adc_left` | 0x0 | w | 8 |  | hal1 | unknown | inferred | public IRIX source: the audio diagnostic DSP program (gain setup, the two input-select words and the calibrate stores); no shipped binary writes it |
| `adc_right` | 0x1 | w | 8 |  | hal1 | unknown | inferred | public IRIX source: the audio diagnostic DSP program |
| `aes_ctl` | 0x2 | w | 8 |  | hal1 | unknown | inferred | PROM DSP program; public IRIX source: the audio diagnostic DSP program |
| `rx_nonaudio_data` | 0x3 | r | 8 |  | hal1 | unknown | inferred | public IRIX source: the audio diagnostic DSP program (receive non-audio read sequence); no shipped binary reads it |
| `revision` | 0x5 | r | 8 |  | hal1 | unknown | inferred | PROM DSP program (read word 0x4500); public IRIX source: the PROM audio probe (host side) comment and the audio diagnostic DSP program |
| `sim` | 0x6 | w | 8 |  | hal1 | unknown | inferred | PROM DSP program (store of 0x6600, 0x2600, 0x6600) |
| `int_enable` | 0x7 | w | 8 |  | hal1 | unknown | inferred | public IRIX source: the audio diagnostic DSP program (stores 0x0f, 0x0b, 0x07, 0x0e, 0x0d) |
| `int_status` | 0x8 | rw | 8 |  | hal1 | unknown | inferred | public IRIX source: the audio diagnostic DSP program (IRQB handler read at 0x4800, clear and force stores, five mask tests); no shipped binary uses it |
| `adc_ctl` | 0x9 | w | 8 |  | hal1 | unknown | inferred | PROM DSP program (0x00); public IRIX source: the audio diagnostic DSP program (0x00 and 0x01 plus a rate field) and the host-side audio test source (rate code layout) |
| `tx_ctl` | 0xa | w | 8 |  | hal1 | unknown | inferred | PROM DSP program (0x8d); public IRIX source: the audio diagnostic DSP program (0x80 and 0x81 plus a rate field) and the host-side audio test source (rate code layout) |
| `nonaudio_data` | 0xb | w | 8 |  | hal1 | unknown | inferred | public IRIX source: the audio diagnostic DSP program (four consecutive stores for each non-audio block) |
| `nonaudio_type` | 0xc | w | 8 |  | hal1 | unknown | inferred | PROM DSP program (0x00); public IRIX source: the audio diagnostic DSP program (0x00, 0x01, 0x02, 0x40, 0x01 variants) |

### Register `adc_left`

Left analogue input: input select in bits 1:0 and a gain field above it. The diagnostics build the byte as the host's gain value shifted left two bits OR the select, one word for microphone and one for line. The diagnostic also stores 0xfe to this register and then 0xfc and 0xfe to register 1 under the comment 'calibrate the ADC' before anything else (the audio diagnostic DSP program only; the PROM program never writes registers 0 or 1). A model can ignore the register unless it produces sound; a qtest of the DSP-visible side can write and read nothing back (there is no read path). The microcode writes 0x32 at start-up (gain index 12, microphone) and later masks the client's value with 0xfc, so bits 7:2 are the index. The shipped audio diagnostic names the gain part as an AD7118 and expects 1.5 dB of attenuation per index (its expected powers fall by 10^0.15 per index; index 11 is 16.5 dB, index 14 21.0 dB), over 45 indices (0 to 44).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:2 | `gain` | established |  | public IRIX source: the audio diagnostic DSP program (gain setup, the two input-select words and the calibrate stores); no shipped binary writes it | Left input gain; the host value shifted left two. Width of the field is unknown past bit 7. Established by the shipped diagnostic's comments and tables (1.5 dB per index from index 0, AD7118 named) and by the IRIX microcode masking with 0xfc; the part's data sheet is not held. |
| 1:0 | `input_select` | established |  | public IRIX source: the audio diagnostic DSP program (gain setup, the two input-select words and the calibrate stores); no shipped binary writes it | 1 selects the line input, 2 the microphone input (values the diagnostics store); 0 and 3 not seen. |

### Register `adc_right`

Right analogue input gain; the diagnostics write the host gain shifted left two, with no select bits (0xfc then 0xfe in the calibrate sequence, see adc_left). The input select is held by register 0. The microcode writes 0x30 at start-up (index 12) and masks the client's value with 0xfc; the step is 1.5 dB per index as for register 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:2 | `gain` | established |  | public IRIX source: the audio diagnostic DSP program | Right input gain. |

### Register `aes_ctl`

Digital audio (AES/EBU or S/PDIF class) receiver control. Values stored: 0x00 and 0x01 (called 'reset' by the two programs, which disagree on which one is reset), 0x07 ('unreset, do not start'), 0x17, 0x1f and 0x5f ('unreset and start'). Bit 4 is set in every 'unreset and start' value and clear in the 'do not start' ones; the low three bits take the values 0, 1 and 7 in the PROM and the diagnostics (the microcode also writes 6); bits 3 and 6 appear only in the 0x1f and 0x5f test variants. What the individual bits do is unknown. The PROM program stores 0x01 (binary, both builds); the other values are the audio diagnostic DSP program only. A model needs only to accept the writes. The IRIX microcode writes 6 then 7 at start-up and keeps its copy of the register in a variable whose bit 4 it sets when the digital input is selected and clears when an analogue input is, so bit 4 is the receiver go bit it uses (as the diagnostics' values suggest); the microcode changes nothing else.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `go` | inferred |  | PROM DSP program; public IRIX source: the audio diagnostic DSP program | Set in every 'unreset and start' value, clear in the 'do not start' values. |

### Register `rx_nonaudio_data`

Read-only. After a receive non-audio interrupt the DSP reads this register thirteen times to collect the received channel-status bytes; the diagnostics store each byte. Writes not seen. The read address is established from the port word the programs store before the read, whose register field is 3. The IRIX microcode reads it four times per block from its receive non-audio handler; the audio diagnostic reads it thirteen times.

### Register `revision`

Read-only revision key. Both programs read it with the read strobe low and register field 5. The PROM's host loader comments call it register 7 of the Actel part; the address field in the instruction is 5, so the index here follows the instruction and the disagreement is recorded as an open question. Bit 7 clear means the gate array is present; the byte's low 8 bits are the revision number the PROM returns and hinv prints as 'Iris Audio Processor: revision N'. Published hinv captures (Usenet, 2026-11-27) give the value on real boards: R3000 Indigos print revision 3 (38 captures) or 10 (25), R4000 Indigos print 10 in all 70 that show it. The kernel does not read the part; it keeps the state field of the PROM's audio inventory entry (the audio inventory reader in the R3000 Indigo kernel), so the printed value is what the PROM's DSP program read from this register. No board id, PROM or chip revision appears beside any capture, so which board revision gives 3 or 10 is unknown; a model should offer both (R4000: 10). The audio diagnostic refuses to continue unless the revision is above 1 (its message says the revision should be greater than one), so revision 1 or 0 is an old part. The IRIX microcode reads this register once at start-up (p:$ec93 to $ec98) and discards the value, so under IRIX only the PROM's probe depends on it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `absent` | established |  | PROM DSP program (read word 0x4500); public IRIX source: the PROM audio probe (host side) comment and the audio diagnostic DSP program | Reads 1 when the part is not fitted; the PROM then reports no audio. |
| 6:0 | `revision` | inferred |  | PROM DSP program (read word 0x4500); public IRIX source: the PROM audio probe (host side) comment and the audio diagnostic DSP program | Revision number. |

### Register `sim`

Written once with 0x00 early in the PROM's boot-tune program, first of its register initialisations; its own comment calls it a simulation register. A part that has a test or simulation register behind this index would be put in a known state by the zero. Function otherwise unknown.

### Register `int_enable`

Interrupt enable, one bit per interrupt source with the sense inverted: 0x0e enables the receive block interrupt (status bit 0), 0x0d the receive non-audio interrupt (bit 1), 0x0b the transmit block interrupt (bit 2), 0x07 the transmit non-audio interrupt (bit 3), and 0x0f is stored both to enable the soft interrupt and to disable all of the others. The active-low sense for bits 3:0 is inferred from those five values; bit 4 is clear in every value stored, including 0x0f, which the diagnostic uses both to 'enable soft interrupts' and to 'disable all interrupts', so the soft interrupt is either never maskable by this register or enabled by the same bits-3:0-high value; bit 4 itself has no demonstrated role. Basis: the audio diagnostic DSP program only; the PROM program never writes this register. The interrupt output reaches the DSP's IRQB pin. The IRIX microcode writes 0x0f (all four masked) at start-up and 0x02 once its transmit sequence is running; with the active-low sense that leaves the receive block, transmit block and transmit non-audio sources enabled and the receive non-audio source masked, which is what a transmitter-driven microcode needs (it polls and services exactly those). The opposite sense would enable only the one source the microcode has no use for. Bit 4 is never set: the microcode stores only 0x0f, 0x02 and 0x00 here (0x00 in its receive block handler, enabling the receive non-audio source until that handler stores 0x02), and no program stores a value with bit 4 set; its function, and whether the soft interrupt is maskable at all, is unknown.

### Register `int_status`

Interrupt status, bits 4:0 as the INT_STATUS constants. The handler reads with register field 8, then stores 0x1f ('clear interrupts'); a store of 0x00 is commented 'cause soft interrupts'. Polarity is inferred active low: each of the five tests masks the read value with the source's bit and takes the passing branch when the result is zero (AND, then jump-if-equal; the DSP56001 manual sets Z when the 24-bit result is zero), and the error text for a nonzero result is 'interrupt bit missing'. That reads 0 for a pending source, in line with the active-low enable register, and fits 0x1f as 'nothing pending' and 0x00 as 'force'. Whether a 0x00 store forces all five bits or only the soft one is unknown. A qtest cannot decide the polarity from the host side; once a DSP model exists, read after a clear and after a force store and compare with the five tests. The IRIX microcode agrees with the diagnostic on both the read and the write sense: its interrupt routine reads this register and dispatches on the source whose bit reads 0 (tests on bits 2, 3, 0 and 1 that jump when the bit is clear), and each handler acknowledges by writing the source's bit together with bit 4 (0x14, 0x18, 0x11, 0x12), so a written 1 returns a source to idle and the diagnostic's 0x1f clears all five. Two independent programs, one reading each.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `soft` | established |  | public IRIX source: the audio diagnostic DSP program (IRQB handler read at 0x4800, clear and force stores, five mask tests); no shipped binary uses it | Soft interrupt. |
| 3 | `tx_nonaudio` | established |  | public IRIX source: the audio diagnostic DSP program (IRQB handler read at 0x4800, clear and force stores, five mask tests); no shipped binary uses it | Transmit non-audio interrupt. |
| 2 | `tx_block` | established |  | public IRIX source: the audio diagnostic DSP program (IRQB handler read at 0x4800, clear and force stores, five mask tests); no shipped binary uses it | Transmit block interrupt. |
| 1 | `rx_nonaudio` | established |  | public IRIX source: the audio diagnostic DSP program (IRQB handler read at 0x4800, clear and force stores, five mask tests); no shipped binary uses it | Receive non-audio interrupt. |
| 0 | `rx_block` | established |  | public IRIX source: the audio diagnostic DSP program (IRQB handler read at 0x4800, clear and force stores, five mask tests); no shipped binary uses it | Receive block interrupt (the audio diagnostic DSP program only). |

### Register `adc_ctl`

Analogue-to-digital converter control. Both programs store 0x00 to disable the converter before configuration (the PROM's comment and the diagnostics agree). The diagnostics enable it with 0x01 OR the host's receive sample-rate selector shifted left one. The IRIX microcode writes (rate & 0x7e) | 1 for the client's input rate and 0x01 at start-up; the HDSP_RATE_* values of the shipped audio header have exactly the fields below.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6:1 | `rate` | established |  | PROM DSP program (0x00); public IRIX source: the audio diagnostic DSP program (0x00 and 0x01 plus a rate field) and the host-side audio test source (rate code layout) | Receive sample-rate selector, the host test's code shifted left one; same layout as the transmit side (tx_ctl: bit 1 multiply by 2/3, bits 3:2 clock source, bits 6:4 divide). Layout from comments in the public host-side audio test source and the audio diagnostic DSP program, and from the IRIX microcode, which writes (rate & 0x7e) \| 1 with the shipped header's rate value. |
| 0 | `enable` | established |  | PROM DSP program (0x00); public IRIX source: the audio diagnostic DSP program (0x00 and 0x01 plus a rate field) and the host-side audio test source (rate code layout) | 1 enables the A/D converter. |

### Register `tx_ctl`

Transmit control: the digital-to-analogue and digital-output side. The PROM stores 0x8d (binary, both builds; its comment: no diagnostic mode, use the AES clock, go). The diagnostics store 0x80 (no diagnostic mode, 48 kHz clock, do not start) in the dispatch prologue and 0x81 or'd with the host's transmit sample-rate code shifted left one to start a test. The code layout is described in a comment in the public host-side audio test source: bit 0 multiply by 2/3, bits 2:1 clock source (00 is 48 kHz, 01 44.1 kHz, 10 video, 11 AES receiver), bits 5:3 divide; shifted left one that gives the fields below. The PROM's 0x8d is then source 3 (AES receiver), no multiply, no divide, go; the 44.1 kHz crystal value would be 0x85, so 0x8d cannot select it (the shipped header's rate macros, the diagnostic's table and its shift, and the PROM source's comment agree). The tune data the PROM plays is written for a 48 kHz frame rate (decoded from both PROMs); what clock source 3 delivers with no digital input is unknown. Source-only for the layout; the PROM binary shows only the value. The IRIX microcode writes 0x01 at start-up (internal 48 kHz clock, transmit on) and (rate & 0x7e) | 1 for the client's output rate, or 0x0d when the output follows an active digital input; it never sets bit 7 and the PROM program and diagnostics always do, so the sense of bit 7 on the production path is unknown (the name 'no diagnostic mode' sits oddly with a bit that is clear in normal use). The PROM's 0x8d and the microcode's 0x0d (output follows a live digital input) differ only in bit 7. The shipped audio header defines the rate fields exactly as below; the rate is the clock source's rate times 2/3 if bit 1, divided by the field in bits 6:4 plus one (the 2/3 applied first), so 0x05 is 44,100 Hz and 0x01 is 48,000 Hz.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `no_diag` | unknown |  | PROM DSP program (0x8d); public IRIX source: the audio diagnostic DSP program (0x80 and 0x81 plus a rate field) and the host-side audio test source (rate code layout) | Set in every value the PROM program and the diagnostics store; their comments call it the no-diagnostic-mode bit, a name only. The IRIX microcode never sets it on the paths read; function and sense unknown; the gate array's documentation, or a recording of the digital output with the bit set and clear, would settle it. |
| 6:4 | `divide` | established |  | PROM DSP program (0x8d); public IRIX source: the audio diagnostic DSP program (0x80 and 0x81 plus a rate field) and the host-side audio test source (rate code layout) | Scale the rate down (0 none, 1 by 2, 2 by 3, per the host-side test source comment). |
| 3:2 | `clock_source` | established |  | PROM DSP program (0x8d); public IRIX source: the audio diagnostic DSP program (0x80 and 0x81 plus a rate field) and the host-side audio test source (rate code layout) | 0 48 kHz, 1 44.1 kHz, 2 video, 3 AES receiver (host-side test source comment); 3 in the PROM's 0x8d, 0 in the diagnostic's 0x80. The shipped audio header gives 48 kHz as source 0, 44.1 kHz as 1 and the AES receiver as 3 (rates derived from the receiver's input rate, with a header value for a receiver PLL that is not yet locked); the clock the AES source delivers with no input is unknown; the IRIX 6.5 driver builds three master clocks (48 kHz crystal, 44.1 kHz crystal, AES receiver) and no video clock. |
| 1 | `ratio` | established |  | PROM DSP program (0x8d); public IRIX source: the audio diagnostic DSP program (0x80 and 0x81 plus a rate field) and the host-side audio test source (rate code layout) | Multiply the selected rate by 2/3 (host-side test source comment); never set in the PROM value. |
| 0 | `go` | established |  | PROM DSP program (0x8d); public IRIX source: the audio diagnostic DSP program (0x80 and 0x81 plus a rate field) and the host-side audio test source (rate code layout) | 1 starts the transmitter. |

### Register `nonaudio_data`

Transmit non-audio data byte. The DSP writes four bytes in a row for each block of channel-status (type 0), user (type 1) or general-purpose control (type 2) data, after selecting the type in register 12. Byte 0's bit 0 selects consumer (0) or professional (1) channel status; the other byte meanings are the standard digital-audio channel-status layout as the diagnostics' comments quote it and are not otherwise verified.

### Register `nonaudio_type`

Transmit non-audio data type and reset. The PROM stores 0x00 as part of initialisation. The diagnostics store 0x00, 0x01 or 0x02 to select channel-status, user or general-purpose data and 0x40 then 0x00 to reset the sample address clock.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `reset_address_clock` | inferred |  | PROM DSP program (0x00); public IRIX source: the audio diagnostic DSP program (0x00, 0x01, 0x02, 0x40, 0x01 variants) | Pulsed high then cleared to restart the sample address counter. |
| 1:0 | `type` | inferred |  | PROM DSP program (0x00); public IRIX source: the audio diagnostic DSP program (0x00, 0x01, 0x02, 0x40, 0x01 variants) | 0 channel status, 1 user bits, 2 general-purpose control. |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `INT_CLEAR_ALL` | 0x1f | established | PROM 070-8116-004 and -005 DSP boot-tune program (HPC1 DSP SRAM load tables); public IRIX source: the standalone diagnostic source (IP20 DSP tests, including the audio diagnostic DSP program and its include file) and the IP20 PROM source (audio probe DSP program) | Value the diagnostic stores to register 8 to clear pending interrupts (the audio diagnostic DSP program only). |
| `INT_STATUS_RX_BLOCK` | 0x1 | established | PROM 070-8116-004 and -005 DSP boot-tune program (HPC1 DSP SRAM load tables); public IRIX source: the standalone diagnostic source (IP20 DSP tests, including the audio diagnostic DSP program and its include file) and the IP20 PROM source (audio probe DSP program) | Mask for the receive block interrupt bit of the status read. Basis: the audio diagnostic DSP program only, no shipped binary. Polarity: the diagnostic accepts the interrupt when this bit reads 0 (see int_status), so the bit is a position, not a level. |
| `INT_STATUS_RX_NONAUDIO` | 0x2 | established | PROM 070-8116-004 and -005 DSP boot-tune program (HPC1 DSP SRAM load tables); public IRIX source: the standalone diagnostic source (IP20 DSP tests, including the audio diagnostic DSP program and its include file) and the IP20 PROM source (audio probe DSP program) | Mask for the receive non-audio interrupt bit (the audio diagnostic DSP program only). |
| `INT_STATUS_SOFT` | 0x10 | established | PROM 070-8116-004 and -005 DSP boot-tune program (HPC1 DSP SRAM load tables); public IRIX source: the standalone diagnostic source (IP20 DSP tests, including the audio diagnostic DSP program and its include file) and the IP20 PROM source (audio probe DSP program) | Mask for the software-forced interrupt bit (the audio diagnostic DSP program only). |
| `INT_STATUS_TX_BLOCK` | 0x4 | established | PROM 070-8116-004 and -005 DSP boot-tune program (HPC1 DSP SRAM load tables); public IRIX source: the standalone diagnostic source (IP20 DSP tests, including the audio diagnostic DSP program and its include file) and the IP20 PROM source (audio probe DSP program) | Mask for the transmit block interrupt bit (the audio diagnostic DSP program only). |
| `INT_STATUS_TX_NONAUDIO` | 0x8 | established | PROM 070-8116-004 and -005 DSP boot-tune program (HPC1 DSP SRAM load tables); public IRIX source: the standalone diagnostic source (IP20 DSP tests, including the audio diagnostic DSP program and its include file) and the IP20 PROM source (audio probe DSP program) | Mask for the transmit non-audio interrupt bit (the audio diagnostic DSP program only). |
| `PORTB_DDR_READ` | 0x7f00 | established | PROM 070-8116-004 and -005 DSP boot-tune program (HPC1 DSP SRAM load tables); public IRIX source: the standalone diagnostic source (IP20 DSP tests, including the audio diagnostic DSP program and its include file) and the IP20 PROM source (audio probe DSP program) | Port B data-direction value while reading: pins 14:8 outputs, 7:0 inputs. |
| `PORTB_DDR_WRITE` | 0x7fff | established | PROM 070-8116-004 and -005 DSP boot-tune program (HPC1 DSP SRAM load tables); public IRIX source: the standalone diagnostic source (IP20 DSP tests, including the audio diagnostic DSP program and its include file) and the IP20 PROM source (audio probe DSP program) | Port B data-direction value for write cycles: all 15 pins outputs. |
| `PORTB_IDLE` | 0x6000 | established | PROM 070-8116-004 and -005 DSP boot-tune program (HPC1 DSP SRAM load tables); public IRIX source: the standalone diagnostic source (IP20 DSP tests, including the audio diagnostic DSP program and its include file) and the IP20 PROM source (audio probe DSP program) | Both strobes high. |
| `PORTB_RD_STROBE` | 0x2000 | established | PROM 070-8116-004 and -005 DSP boot-tune program (HPC1 DSP SRAM load tables); public IRIX source: the standalone diagnostic source (IP20 DSP tests, including the audio diagnostic DSP program and its include file) and the IP20 PROM source (audio probe DSP program) | Port B bit 13. A read stores the word with it clear, reads the low byte of port B, and stores it set again; the PROM table shows the first and last stores, the diagnostic the same. Basis: PROM binary (both builds) and the audio diagnostic DSP program. |
| `PORTB_REG_SHIFT` | 0x8 | established | PROM 070-8116-004 and -005 DSP boot-tune program (HPC1 DSP SRAM load tables); public IRIX source: the standalone diagnostic source (IP20 DSP tests, including the audio diagnostic DSP program and its include file) and the IP20 PROM source (audio probe DSP program) | Register index sits in port B bits 11:8. |
| `PORTB_WR_STROBE` | 0x4000 | established | PROM 070-8116-004 and -005 DSP boot-tune program (HPC1 DSP SRAM load tables); public IRIX source: the standalone diagnostic source (IP20 DSP tests, including the audio diagnostic DSP program and its include file) and the IP20 PROM source (audio probe DSP program) | Port B bit 14. Software stores the word with it set, then clear, then set again (three stores). Which level or edge latches the byte is unknown and software cannot tell: in the PROM program, the diagnostics and the IRIX microcode only bit 14 changes between the three stores, so the rising edge, the falling edge or the low level give the same register contents. Basis: PROM binary (both builds) and the audio diagnostic DSP program. |
| `REVISION_ABSENT_BIT` | 0x80 | established | PROM 070-8116-004 and -005 DSP boot-tune program (HPC1 DSP SRAM load tables); public IRIX source: the standalone diagnostic source (IP20 DSP tests, including the audio diagnostic DSP program and its include file) and the IP20 PROM source (audio probe DSP program) | Bit 7 of the revision read. The PROM binary (both builds) treats a set bit as no audio. That the pins float high when the part is absent, and that every shipped part reads it clear, is stated only by a comment in the public PROM audio probe source, so that reason is source-only. |
