<!-- generated from devices/tvo/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 2bd8ed33f2f1627fb2dfb907b24d93497bfed3abb355a9cddc0f74abd0014721 -->

# TVO option board (HD GVO) of the InfiniteReality DG5-2: the display-bus words and the serial controller the shipped firmware uses for it

The TVO has no register window of its own and no host driver: the display-generator firmware reaches it through the display bus, a space of 32-bit words addressed by word number (the firmware reaches it through a window of its own address space, one word per address). The video-output chips of the board are three instances of the common video-output register file, described in the voc unit of the InfiniteReality repository, at word 0x200 + 0x100 x id for ids 0x5e, 0x5f and 0x60. This unit lists the words that only the TVO paths touch: the option mode word, the pixel mux word, and the two words of the serial-bus controller that carries the breakout-box command packets. Every item is a software expectation read from the firmware image (the display-generator microcode), and the TVO page lists the firmware address of each access. No reset value is known. No hardware was read.

Unit `tvo`, macro prefix `TVO`.
Default source: display-generator firmware, read as a listing.

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| dg_bus | register index | Display-bus words, one 32-bit word per address. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `pixel_mux` | 0x6300 | rw | 32 |  | dg_bus | unknown | software expectation | display-generator firmware, read as a listing |
| `option_mode` | 0x8400 | w | 32 |  | dg_bus | unknown | software expectation | display-generator firmware, read as a listing |
| `i2c_data` | 0xa000 | rw | 32 |  | dg_bus | unknown | software expectation | display-generator firmware, read as a listing |
| `i2c_ctl` | 0xa001 | rw | 32 |  | dg_bus | unknown | software expectation | display-generator firmware, read as a listing |

### Register `pixel_mux`

TVO pixel mux word. The format loader reads it, replaces the low bits from the format's pixels-per-clock divisor and writes it back, for the channels 0x5e-0x60. The read value is not tested by the firmware, so any stored value is accepted.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `bit6` | software expectation |  | display-generator firmware, read as a listing | Cleared by every format load. |
| 5:0 | `mux` | software expectation |  | display-generator firmware, read as a listing | 0x20 for a divisor of 1, 0x0c for 2, 0x1f for any other value. What the values select is inferred to be the pixels per clock. |

### Register `option_mode`

Option mode word. The TVO path keeps a saved copy of it in the firmware's display state, clears bits 12-11, sets the field to 1 and stores the word, in `dgMakeTvoFetal` and again in the data-format request for ids 0x5e-0x60. The GVO writes the same field value; DPLEX and DVP write 2. What the field selects on the board is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 12:11 | `board_type` | software expectation |  | display-generator firmware, read as a listing | 1 for the TVO (and the GVO); 2 for DPLEX and DVP. The other bits are carried from the saved copy unchanged. |

### Register `i2c_data`

Serial-bus controller data word. A byte to send, including the slave address after a start, is stored here; the controller reset stores 0x50 here after the 0x80 reset; a received byte is read from the same word once the status shows ready (the first read of a transfer is a discarded dummy). Only the low 8 bits are used. The initialisation routine later reads it back and requires the low byte to be 0x50.

### Register `i2c_ctl`

Serial-bus controller control and status word. Written with 0x80 (reset), 0xc1 (enable), 0xc5 (start) and 0xc3 (stop); read as the status, bit 7 busy and bit 3 no acknowledge. Before the last byte of a read the firmware writes 0x40, which is ESO with ACK clear in the PCF8584 control byte, so the controller does not acknowledge the last byte. The firmware sleeps 22000 ticks between steps. Inferred from the values to be an I2C controller of the PCF8584 kind: they match the control bits and the initialisation order of the Philips PCF8584 datasheet (Library `datasheets/pcf8584-i2c-bus-controller-philips.pdf`: S1 bits PIN, ESO, ES1, ES2, ENI, STA, STO, ACK; status bit 7 PIN, bit 3 LRB). No source names the part on the board. The controller initialisation routine in the pipe controller firmware (`i2c_init`, `0x0c00d6fc`) is: a pause after every store; control byte 0x80; own-address byte 0x50 in the data word; control 0xa0; the clock byte 0x1c (0x14 when the controller word is not 0xa000); control 0x80; a readback of the data word whose low byte must be 0x50, otherwise the routine returns -1; then 0x80, 0x50 and finally 0xc0. A stand-in that merely acknowledges every byte fails the readback.

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `BOARD_TYPE` | 0x3 | software expectation | display-generator firmware, read as a listing | Board type (option type of the display board's identity word, bits 21-19) the firmware's option table and the X module give the TVO. The option mask the firmware reports to the X module for it is 0x40; the firmware's own option table lists the ids with a separate board-type mask, 0x7e. |
| `I2C_CTRL_ENABLE` | 0xc1 | software expectation | display-generator firmware, read as a listing | Value 0xc1 written to the control word before the slave address. |
| `I2C_CTRL_RESET` | 0x80 | software expectation | display-generator firmware, read as a listing | Value 0x80 written to the controller's control word by the controller reset. |
| `I2C_CTRL_START` | 0xc5 | software expectation | display-generator firmware, read as a listing | Value 0xc5 written to the control word to send the start condition and the slave address. |
| `I2C_CTRL_STOP` | 0xc3 | software expectation | display-generator firmware, read as a listing | Value 0xc3 written to the control word to send the stop condition. |
| `I2C_STATUS_BUSY` | 0x80 | software expectation | display-generator firmware, read as a listing | Bit 7 of the status word: the byte send polls until it is clear, up to 30000 reads. Role inferred from the polling. |
| `I2C_STATUS_NOACK` | 0x8 | software expectation | display-generator firmware, read as a listing | Bit 3 of the status word: read after the busy bit clears; set means the byte was not acknowledged and the send returns 0. Role inferred. |
| `SLAVE_READ` | 0xef | software expectation | display-generator firmware, read as a listing | Serial-bus slave address (0xef) the reply request reads from. |
| `SLAVE_WRITE` | 0xee | software expectation | display-generator firmware, read as a listing | Serial-bus slave address (0xee) every TVO command packet is written to, by the HD GVO configurator, the data-format request, the phase and blank handlers and the command request. |
| `VOC_ID_0` | 0x5e | software expectation | display-generator firmware, read as a listing | First video-output chip id of the TVO (0x5e), the id the X module gives the TVO channel. Firmware option table entry, board type 3. |
| `VOC_ID_1` | 0x5f | software expectation | display-generator firmware, read as a listing | Second video-output chip id of the TVO (0x5f). |
| `VOC_ID_2` | 0x60 | software expectation | display-generator firmware, read as a listing | Third video-output chip id of the TVO (0x60). |
