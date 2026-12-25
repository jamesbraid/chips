<!-- generated from devices/ds2502/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 2b38f861f7d1e09c0b4eabd5037bff9121aca523abca10f52a7d673a5ba28949 -->

# Maxim DS2502 1 Kbit add-only 1-Wire memory: ROM, commands, memory layout and timing

The add-only 1-Wire part with a factory-lasered 64-bit ROM, 128 bytes of EPROM in four 32-byte pages and eight status bytes. The map covers the ROM, the data memory, the status memory, the scratchpad and the address word of the three-byte memory command frame, plus the constants: family code, sizes, CRC polynomials, the ROM and memory command opcodes and the published timing and programming windows. The part is a serial 1-Wire device, so each register space is addressed by the byte address the memory commands carry, not by a bus offset. Grades: established means the manufacturer datasheet states the value; inferred means arithmetic on a stated value or a reading of the public Linux w1 driver the datasheet does not state. The part fitted to any SGI board, and its contents, are not stated by the datasheet and are not listed here.

Unit `ds2502`, macro prefix `DS2502`.
Default source: Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| rom | byte | The 64-bit lasered ROM, byte 0 first on the wire: family code, six serial bytes, CRC-8. Each byte goes out least significant bit first (datasheet page 3). |
| data | byte | The 1024-bit EPROM data field, addresses 0x00 to 0x7f, read by Read Memory and Read Data/Generate 8-bit CRC and programmed by Write Memory (datasheet pages 5 and 6, Figure 5). |
| status | byte | The eight EPROM status bytes, addresses 0 to 7, read by Read Status and programmed by Write Status (datasheet pages 5 and 6, Figure 5). |
| scratch | byte | The one-byte scratchpad that buffers a byte between the bus and the EPROM during a write (datasheet pages 5 and 6, Figure 5). Not addressable from the bus. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `data_byte` | 0x0 | rw | 8 | 128 | data | 0xff (established; Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 11 (Write Memory: the unprogrammed data field reads as ones)) | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 5, 6, 10 and 11 (Figure 5) |
| `rom_family_code` | 0x0 | r | 8 |  | rom | 0x9 (Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 2 (Family Code (09h)) and page 4 (Figure 3)) | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 2 to 4 (Figure 3) |
| `rom_serial` | 0x1 | r | 8 | 6 | rom | unknown | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 2 to 4 (Figure 3) |
| `rom_crc` | 0x7 | r | 8 |  | rom | unknown | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 3, 4 and 18 |
| `scratchpad` | 0x0 | rw | 8 |  | scratch | unknown | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 3, 5 and 6 (Figures 1 and 5) |
| `status_write_protect` | 0x0 | rw | 8 |  | status | 0xff (established; Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 12 (Write Status: the first seven status bytes read as ones before programming)) | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 5, 6 and 12 (Figure 5) |
| `status_redirect` | 0x1 | rw | 8 | 4 | status | 0xff (established; Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 5 and 12 (an FFh redirection byte means the page is valid; the first seven status bytes read as ones before programming)) | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 5 and 6 (Figure 5) |
| `status_reserved` | 0x5 | rw | 8 | 2 | status | 0xff (inferred; Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 12 (the first seven status bytes read as ones before programming); that byte 5 and byte 6 are among them follows from the count of seven) | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 6 and 12 (Figure 5: byte 5 and byte 6 reserved for future expansion) |
| `status_factory` | 0x7 | r | 8 |  | status | 0x0 (Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 6, 10 and 12 (the eighth status byte is factory-programmed to 00h)) | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 6, 10 and 12 (Figure 5) |

### Register `data_byte`

One byte of the 128-byte EPROM data field, four pages of 32 bytes (page 0 at 0x00, page 1 at 0x20, page 2 at 0x40, page 3 at 0x60). Programming can only change a bit from 1 to 0, and Write Memory stores the logical AND of the byte already there and the byte written. Reset here means the factory-blank part; a fitted part's contents are not stated by the datasheet. A write-protect bit in status byte 0 stops further programming of its page, which stays readable. A Write Memory address above 0x7f is folded to the low seven bits by the part (stated for Write Memory only).

Array of 128 registers, stride 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `value` | established |  | Maxim DS2502 datasheet 19-5075 rev 12/11, page 11 | Data byte, transferred least significant bit first. |

### Register `rom_family_code`

ROM byte 0, the 1-Wire family code, factory-lasered to 09h and first on the wire in a Read ROM reply. Linux's w1_ds250x driver binds family 0x09 to the DS2502 with a 128-byte memory, which agrees.

### Register `rom_serial`

ROM bytes 1 to 6, the unique 48-bit serial number, least significant byte first. Unique per part, so no reset value exists; which serial a given board's part carries is not in any source read.

Array of 6 registers, stride 1.

### Register `rom_crc`

ROM byte 7, the CRC-8 of ROM bytes 0 to 6, polynomial x^8 + x^5 + x^4 + 1, accumulator started at zero. Shifting the CRC byte into the generator after the other seven returns it to zero. The value follows from the part's serial number.

### Register `scratchpad`

The 8-bit scratchpad. Write Memory and Write Status load the byte here, the part returns a CRC over what it received, and the 12 V program pulse then copies the byte to the selected address. It has no bus address and no stated reset value.

### Register `status_write_protect`

Status byte 0. Bits 3:0 are the write-protect bits of pages 3:0: once a page's bit is programmed to 0, the whole 32-byte page can no longer be altered but can still be read. Bits 7:4 are a bitmap of used pages that the datasheet labels as reserved for TMEX, and gives no behaviour for. Like all programmable status bits it only goes from 1 to 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:4 | `used_pages` | established |  | Maxim DS2502 datasheet 19-5075 rev 12/11, page 6 (Figure 5) | Bitmap of used pages, which Figure 5 labels reserved for TMEX. The datasheet defines no bit assignment and the hardware acts on none. |
| 3 | `protect_page3` | established |  | Maxim DS2502 datasheet 19-5075 rev 12/11, pages 5 and 6 (Figure 5) | Write-protect page 3 (data 0x60 to 0x7f). |
| 2 | `protect_page2` | established |  | Maxim DS2502 datasheet 19-5075 rev 12/11, pages 5 and 6 (Figure 5) | Write-protect page 2 (data 0x40 to 0x5f). |
| 1 | `protect_page1` | established |  | Maxim DS2502 datasheet 19-5075 rev 12/11, pages 5 and 6 (Figure 5) | Write-protect page 1 (data 0x20 to 0x3f). |
| 0 | `protect_page0` | established |  | Maxim DS2502 datasheet 19-5075 rev 12/11, pages 5 and 6 (Figure 5) | Write-protect page 0 (data 0x00 to 0x1f): 0 once programmed, which inhibits programming of the page. |

### Register `status_redirect`

Status bytes 1 to 4: the page address redirection bytes of pages 0 to 3, in that order. 0xff means the page's data is valid. Any other value means the page is invalid and its replacement is the page whose number is the ones' complement of the byte, so 0xfd in the byte for page 1 points to page 2. The part's hardware makes no decision from these bytes; software follows the redirection.

Array of 4 registers, stride 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `new_page_complement` | established |  | Maxim DS2502 datasheet 19-5075 rev 12/11, page 5 | Ones' complement of the page that now holds the data; 0xff means no redirection. |

### Register `status_reserved`

Status bytes 5 and 6, which Figure 5 labels reserved for future expansion. The datasheet says nothing else about them, so their blank value is inferred from the seven programmable status bytes reading as ones.

Array of 2 registers, stride 1.

### Register `status_factory`

Status byte 7: factory-programmed to 0x00 and the last byte of the status field, ahead of the CRC that Read Status returns. Write Status programs only the first seven bytes.

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `ADDRESS` | 16 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 5, 10 and 11 (TA1 and TA2) |

### Word `ADDRESS`

The two address bytes after a memory command byte, low byte TA1 (T7:T0) first, then TA2 (T15:T8). For Write Memory the part keeps the low seven bits and forces the nine upper bits to zero, so an address above 0x007f folds into the memory and the CRC the part returns no longer matches the master's (page 11). The datasheet states this under Write Memory only: that the read commands fold the same way, and what an out-of-range status address does, are not stated.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:7 | `forced_zero` | established |  | Maxim DS2502 datasheet 19-5075 rev 12/11, page 11 | The nine most significant address bits, set to zero inside the chip before the CRC is computed (stated for Write Memory, page 11; not stated for the read commands or the status field). |
| 6:0 | `byte_address` | established |  | Maxim DS2502 datasheet 19-5075 rev 12/11, page 11 | Starting byte in the data field (0x00 to 0x7f) or the status field (0 to 7). |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `ADDRESS_MAX` | 0x7f | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 11 | Highest starting address in the data field; the datasheet says a larger Write Memory address folds to the low seven bits (not stated for the read commands). |
| `BLANK_BYTE` | 0xff | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 11 | Value of every unprogrammed data byte and of each programmable status byte. |
| `BUS_LOW_RESET_US` | 0x78 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 14 | A bus left low for longer than this during a suspended transaction may reset one or more devices on it. |
| `BUS_RATE_MAX_BPS` | 0x3fac | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 14 | Maximum data rate at regular speed, 16.3 kbit/s. |
| `CMD_MATCH_ROM` | 0x55 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | ROM command before selection: match the following 64-bit ROM. After selection the same opcode is Write Status. |
| `CMD_READ_DATA_CRC` | 0xc3 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Memory command: read data with a CRC after each 32-byte page. |
| `CMD_READ_MEMORY` | 0xf0 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Memory command after ROM selection: read from a 16-bit address. The same opcode is Search ROM before selection. |
| `CMD_READ_ROM` | 0x33 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | ROM command: read the family code, serial number and CRC. Valid only when one slave is on the bus. |
| `CMD_READ_STATUS` | 0xaa | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Memory command: read the status memory, ending with a CRC over the bytes read. |
| `CMD_SEARCH_ROM` | 0xf0 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | ROM command before selection: enumerate the ROM codes of all slaves. After selection the same opcode is Read Memory. |
| `CMD_SKIP_ROM` | 0xcc | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | ROM command: select every slave for the next memory command, without a ROM sequence. |
| `CMD_WRITE_MEMORY` | 0xf | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Memory command: write one byte to the scratchpad and program it. Programming is outside the read-only contract. |
| `CMD_WRITE_STATUS` | 0x55 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Memory command after ROM selection: program one status byte. The same opcode is Match ROM before selection. |
| `CRC16_POLY` | 0x8005 | inferred | Linux include/linux/crc16.h (polynomial x^16 + x^15 + x^2 + 1) as used by drivers/w1/slaves (w1_ds250x driver) for the DS2505 read path; the DS2502 datasheet says only that a 16-bit CRC is typically stored with each page (page 10) and does not define it | The CRC-16 polynomial a master would check a stored page CRC with. The DS2502 datasheet does not state it: Linux uses it for the DS2505's Read Extended Memory, and the DS2502 reads in the same driver use CRC-8 only. Which CRC-16 a stored page uses is application-note territory (AN114 is cited by the datasheet and is not held). |
| `CRC16_VALID` | 0xb001 | inferred | Linux drivers/w1/slaves (w1_ds250x driver) CRC16_VALID (DS2505 read path) | Residue the Linux driver expects after running the CRC-16 over a page and its two CRC bytes (CRC16_INIT is zero). It applies to the DS2505 path in that driver and is not stated for the DS2502. |
| `CRC8_HEADER_BYTES` | 0x3 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 10 and 18; Linux drivers/w1/slaves (w1_ds250x driver) w1_ds2502_read_page | Bytes of the read-command header (command, TA1, TA2) the part's echoed CRC-8 covers. |
| `CRC8_POLY_REFLECTED` | 0x8c | inferred | arithmetic on the datasheet polynomial x^8 + x^5 + x^4 + 1 (datasheet page 3); the shift-right form that bit-serial software uses for an LSB-first CRC, as the public Linux w1 core does | DS2502_CRC_POLY with its bits reversed, the polynomial for a CRC register that shifts right and takes each byte least significant bit first. The 0x8c form is not printed in the datasheet. |
| `CRC8_ROM_BYTES` | 0x7 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 3 and 18 | Bytes of the ROM (family code and serial number) the ROM CRC covers. |
| `CRC8_STATUS_BYTES` | 0x8 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 10 and 18 | Status bytes, through the factory 00h byte, that the CRC-8 closing a Read Status covers when the read starts at address 0. |
| `CRC_INIT` | 0x0 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Initial value of the CRC-8 accumulator for the ROM and for the command, address and data CRCs. |
| `CRC_POLY` | 0x31 | inferred | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | The CRC-8 polynomial x^8 + x^5 + x^4 + 1 written with its x^8 term implied: bits 5, 4 and 0. The datasheet gives the polynomial; the byte form is arithmetic on it. The CRC register starts at zero and each bit is shifted in least significant bit first. |
| `EPROM_BYTES` | 0x80 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Add-only data memory: 1024 bits, addresses 0x0000 to 0x007f. Programming can only change a bit from 1 to 0. |
| `FAMILY_CODE` | 0x9 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | The 8-bit family code, the lowest byte of the 64-bit ROM, sent first in a Read ROM response. It identifies the part to a reader. |
| `FAMILY_CODE_UNW` | 0x89 | inferred | Linux drivers/w1/slaves (w1_ds250x driver) W1_DS2502_UNW_FAMILY | A second family code the Linux driver treats as a DS2502 with 128 bytes. The datasheet does not mention it. |
| `PAGE0_BASE` | 0x0 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 6 (Figure 5) | Starting address of page 0. |
| `PAGE1_BASE` | 0x20 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 6 (Figure 5) | Starting address of page 1. |
| `PAGE2_BASE` | 0x40 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 6 (Figure 5) | Starting address of page 2. |
| `PAGE3_BASE` | 0x60 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 6 (Figure 5) | Starting address of page 3. |
| `PAGE_BYTES` | 0x20 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Size of one EPROM page. Four pages make up the data memory. Read Data with CRC emits a CRC at the end of each page. |
| `PAGE_COUNT` | 0x4 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 3 and 5 (Figure 5) | Pages in the data field. |
| `PROGRAM_CURRENT_MIN_MA` | 0xa | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 14 and 17 | Supply current the bus master must be able to provide during the program pulse. |
| `PROGRAM_PULSE_US` | 0x1e0 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Length of the 12-volt programming pulse on the bus that copies scratchpad data into the EPROM or status memory. The pulse needs at least 10 mA of supply current. Programming is outside the read-only contract. |
| `REDIRECT_NONE` | 0xff | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 5 | A redirection byte of 0xff means the page is valid. |
| `ROM_BITS` | 0x40 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Bits in the factory ROM: the family code (8), a unique 48-bit serial number and an 8-bit CRC of the first 56 bits. |
| `SERIAL_BITS` | 0x30 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Width of the unique serial number between the family code and the ROM CRC. |
| `STATUS_BYTES` | 0x8 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Bytes of status memory, 64 bits. The first seven are programmable from 1 to 0; the eighth is factory-programmed to 0x00. |
| `STATUS_FACTORY_LAST` | 0x0 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Factory value of status byte 7, the eighth status byte. It is the only status byte with a stated factory value. |
| `STATUS_PROGRAMMABLE_BYTES` | 0x7 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 6 and 12 (Figure 5; Write Status: the first seven status bytes read as ones before programming) | Status bytes a master can program from 1 to 0: bytes 0 to 6. DS2502_STATUS_BYTES minus the factory-programmed byte 7. |
| `STATUS_WP_MASK` | 0xf | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 6 (Figure 5) | Bits of status byte 0 that are write-protect bits, one per page. |
| `T_DP_MIN_US` | 0x5 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 21 | Delay to program: at least 5 us from the end of the CRC read to the program pulse. Programming temperature range -40 C to +50 C (note 10). |
| `T_DV_MIN_US` | 0x5 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 21 | Delay to verify: at least 5 us from the end of the program pulse to the verify read slots. |
| `T_FP_MAX_NS` | 0x1388 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 21 | Program voltage fall time, at most 5 us. |
| `T_FP_MIN_NS` | 0x1f4 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 21 | Program voltage fall time, at least 0.5 us. |
| `T_LOW0_MIN_US` | 0x3c | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Master low time for a write-zero: at least 60 us, held until the slot ends. |
| `T_LOW1_MAX_US` | 0xf | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Master low time for a write-one or a read slot start: less than 15 us. |
| `T_LOW1_MIN_US` | 0x1 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Master low time for a write-one or a read slot start: at least 1 us. |
| `T_LOWR_MAX_US` | 0xf | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 19 (Figure 11) | Read slot: master low time, less than 15 us. |
| `T_LOWR_MIN_US` | 0x1 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 19 (Figure 11) | Read slot: master low time, at least 1 us. |
| `T_PDH_MAX_US` | 0x3c | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Presence detect delay: less than 60 us. |
| `T_PDH_MIN_US` | 0xf | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Presence detect delay after the master releases the line: at least 15 us. |
| `T_PDL_MAX_US` | 0xf0 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Presence pulse low time: less than 240 us. |
| `T_PDL_MIN_US` | 0x3c | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Presence pulse low time: at least 60 us. |
| `T_PP_MAX_US` | 0x1388 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 21 and 22 (note 12) | Program pulse width maximum, 5 ms. Note 12: the accumulated pulse time for one address must not exceed 5 ms. |
| `T_PP_MIN_US` | 0x1e0 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 21 | Program pulse width, at least 480 us. |
| `T_RDV_US` | 0xf | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Read data valid: the slave's read bit is valid 15 us after the slot starts. |
| `T_REC_MIN_US` | 0x1 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Recovery time between slots: at least 1 us. |
| `T_RELEASE_MAX_US` | 0x2d | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 19 and 21 | Release time, less than 45 us. |
| `T_RELEASE_MIN_US` | 0x0 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 19 and 21 | Release time after a read slot: minimum 0 us. |
| `T_RELEASE_TYP_US` | 0xf | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 21 | Release time, typical 15 us. |
| `T_RP_MAX_NS` | 0x1388 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 21 | Program voltage rise time, at most 5 us. |
| `T_RP_MIN_NS` | 0x1f4 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 21 | Program voltage rise time, at least 0.5 us. |
| `T_RSTH_MIN_US` | 0x1e0 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Master high time after a reset pulse, including recovery: at least 480 us. |
| `T_RSTL_MAX_US` | 0x3c0 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Master reset pulse, low time: less than 960 us. The datasheet's timing table gives this maximum. |
| `T_RSTL_MIN_US` | 0x1e0 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Master reset pulse, low time: at least 480 us. |
| `T_SLOT_MAX_US` | 0x78 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Time slot length: less than 120 us. |
| `T_SLOT_MIN_US` | 0x3c | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11 | Time slot length: at least 60 us. |
| `T_SU_MAX_US` | 0x1 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 19, 21 and 22 (note 5) | Read data setup: the bit is valid within 1 us of the falling edge and stays valid for 14 us at least, 15 us in all. |
| `VPP_MAX_MV` | 0x2ee0 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 21 | Programming voltage, maximum 12.0 V. |
| `VPP_MIN_MV` | 0x2cec | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 21 | Programming voltage at 10 mA, minimum 11.5 V. |
| `VPUP_MAX_MV` | 0x1770 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, page 21 | Pullup voltage maximum. |
| `VPUP_MIN_MV` | 0xaf0 | established | Maxim DS2502 1Kb Add-Only Memory datasheet, document 19-5075, revision 12/11, pages 21 and 22 (note 13) | Pullup voltage minimum for a valid EPROM read. Communication is valid from 2.5 V (note 13). |
