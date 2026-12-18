<!-- generated from devices/ds1685/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 41a8edf760502f1b52082ab36ae2642014e9fa8106a99b18efcffce19a8390f6 -->

# Dallas DS1685/DS1687 real-time clock and battery-backed RAM (Octane and Octane2 system boards)

The real-time clock and 242 bytes of battery-backed user RAM on the Octane and Octane2 system boards, reached through the IOC3's byte bus. The DS1687 is the same die in a package with its crystal and cell. The map covers both register banks in full: the ten time, calendar and alarm bytes, Control A to D, the user RAM areas, the silicon serial number, the century and date-alarm bytes, Extended Control 4A and 4B, the SMI recovery stack, the extended-RAM address and data ports and the extended RAM behind them. Offsets are byte addresses within the 7-bit register space; the bank-select bit in Control A decides what answers at 40h to 7Fh. Grades say how each item was derived: established means the Maxim datasheet states it, inferred means a public driver's use of the byte supports it. None of it was measured on a board. Reset values are given only where the datasheet states one; most registers have none because the datasheet says their state is undefined at power-up.

Unit `ds1685`, macro prefix `DS1685`.
Default source: Maxim DS1685 datasheet, document 19-5215 revision 10/12.

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| common | byte | 00h to 3Fh: the time, calendar and alarm bytes, Control A to D and 50 bytes of user RAM. The same storage answers whichever bank is selected (datasheet page 18, Figure 5). |
| bank0 | byte | 40h to 7Fh with Control A bit 4 (DV0) clear: 64 more bytes of user RAM. |
| bank1 | byte | 40h to 7Fh with Control A bit 4 (DV0) set: the serial number, century, date alarm, extended control, SMI stack and extended-RAM ports. Software that selects bank 1 and does not select bank 0 again leaves the chip there. |
| extram | byte | The 128 bytes of extended RAM. Not addressable directly: software loads the extended-RAM address register in bank 1 and moves each byte through the data port. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `user_ram_bank0` | 0x40 | rw | 8 | 64 | bank0 | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 14, 17 and 18 |
| `model_number` | 0x40 | r | 8 |  | bank1 | 0x71 (established; Maxim DS1685 datasheet 19-5215 rev 10/12, page 19 (silicon serial number): the model number is 71h) | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 19 |
| `serial_number` | 0x41 | r | 8 | 6 | bank1 | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 19 |
| `crc_byte` | 0x47 | r | 8 |  | bank1 | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 19 |
| `century` | 0x48 | rw | 8 |  | bank1 | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 9, 10 and 19 |
| `date_alarm` | 0x49 | rw | 8 |  | bank1 | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 9, 10 and 19 |
| `ext_ctrl_4a` | 0x4a | rw | 8 |  | bank1 | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 21 (Extended Control Register 4A) |
| `ext_ctrl_4b` | 0x4b | rw | 8 |  | bank1 | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 22 (Extended Control Register 4B) |
| `reserved_4c` | 0x4c | r | 8 | 2 | bank1 | 0x0 (established; Maxim DS1685 datasheet 19-5215 rev 10/12, page 18: reserved bank-1 bits return 0 if read) | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 18 (Figure 5 and the text below it) |
| `smi_stack` | 0x4e | r | 8 | 2 | bank1 | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 22 and 23 |
| `extended_ram_address` | 0x50 | w | 8 |  | bank1 | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 21 (128 x 8 extended RAM) |
| `reserved_51` | 0x51 | r | 8 | 2 | bank1 | 0x0 (established; Maxim DS1685 datasheet 19-5215 rev 10/12, page 18: reserved bank-1 bits return 0 if read) | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 18 |
| `extended_ram_data_port` | 0x53 | rw | 8 |  | bank1 | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 21 |
| `reserved_54` | 0x54 | r | 8 | 44 | bank1 | 0x0 (established; Maxim DS1685 datasheet 19-5215 rev 10/12, page 18: reserved bank-1 bits return 0 if read) | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 18 |
| `seconds` | 0x0 | rw | 8 |  | common | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 9 and 10 (Tables 2 and 2A); 9 (bit 7 read-only) |
| `seconds_alarm` | 0x1 | rw | 8 |  | common | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 8 and 9 (Table 2A) |
| `minutes` | 0x2 | rw | 8 |  | common | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 9 and 10 (Tables 2 and 2A) |
| `minutes_alarm` | 0x3 | rw | 8 |  | common | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 8 and 9 |
| `hours` | 0x4 | rw | 8 |  | common | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 8 and 9 (Table 2A) |
| `hours_alarm` | 0x5 | rw | 8 |  | common | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 8 and 9 |
| `day` | 0x6 | rw | 8 |  | common | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 9 and 10 |
| `date` | 0x7 | rw | 8 |  | common | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 9 and 10 |
| `month` | 0x8 | rw | 8 |  | common | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 9 and 10 |
| `year` | 0x9 | rw | 8 |  | common | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 9 and 10 |
| `control_a` | 0xa | rw | 8 |  | common | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 11 (Register A), 15 (oscillator control), 18 (bank select) |
| `control_b` | 0xb | rw | 8 |  | common | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 12 (Register B) |
| `control_c` | 0xc | r | 8 |  | common | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 13 (Register C), 14 (flag clearing) |
| `control_d` | 0xd | r | 8 |  | common | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 13 (Register D) |
| `user_ram_common` | 0xe | rw | 8 | 50 | common | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 14 (NV RAM), 17 and 18 (Figure 5) |
| `extended_ram` | 0x0 | rw | 8 | 128 | extram | unknown | established | Maxim DS1685 datasheet 19-5215 rev 10/12, page 14 and 21 |

### Register `user_ram_bank0`

User RAM, 64 bytes from 40h to 7Fh, present only while bank 0 is selected. With the 50 bytes below it, bank 0 holds 114 bytes of user RAM. A RAM clear sets every user-RAM byte to FFh.

Array of 64 registers, stride 1.

### Register `model_number`

Model number byte, the first of the eight silicon-serial-number bytes. The DS1685 and DS1687 carry 71h. Read-only.

### Register `serial_number`

Six serial-number bytes, a unique laser-programmed binary number: no two devices share the value in 41h to 47h. Read-only.

Array of 6 registers, stride 1.

### Register `crc_byte`

CRC byte validating 40h to 46h. Read-only. The datasheet gives no polynomial, and no driver consulted checks it.

### Register `century`

Century counter, 00 to 99 (binary 00 to 63h), read in the format Control B DM selects. Bank 1 only. Linux computes the year as the year byte plus the century times 100.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `value` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 19 | Century in the DM format. |

### Register `date_alarm`

Date alarm, 01 to 31. Only the wake-up alarm uses it: the wake-up fires when this byte and the hours, minutes and seconds alarm bytes all match while WIE is set. The ordinary alarm (AIE, AF) ignores it. Bank 1 only.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `value` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 9 and 10 | Alarm date in the DM format. The datasheet states the don't-care code only for the three time alarm bytes. |

### Register `ext_ctrl_4a`

Extended Control 4A: battery and update status, the power-pin control and the three wake flags. The flags RF, WF and KF are not cleared by a read: each is cleared only by writing 0 to it, and writing 1 sets it, which forces the matching interrupt condition. Bank 1 only.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `vrt2` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 21 | Auxiliary-battery status: 1 while a good cell is on VBAUX; 0 means replace it. NetBSD's header calls bit 7 VRT. |
| 6 | `incr` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 21 | Increment in progress: 1 from 122 us before an update cycle starts to the end of the cycle, while the time is advanced and the alarms checked. Linux polls it before every time or alarm access and once at probe. |
| 5:4 | `reserved` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 21 | Reserved: readable and writable, no effect. On the DS17x85 family bit 5 is the burst-mode enable, which the DS1685 does not have. |
| 3 | `pab` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 20 and 21 | Power-active bar: 0 drives the open-drain PWR pin low, 1 releases it to high impedance. Software may write either. The chip clears it when WF and WIE, or KF and KSE, are both set (page 21), and on a successful wake-up or kickstart power-on (page 20). |
| 2 | `rf` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 20 and 21 | RAM-clear flag: set after a high-to-low edge on RCLR while RCE is 1; also writable to 1 to force an interrupt. Cleared by writing 0. A set RF blocks the next RAM clear. |
| 1 | `wf` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 19 and 21 | Wake-up flag: set when the wake-up alarm matches or when software writes 1. Cleared by writing 0. |
| 0 | `kf` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 19 and 21 | Kickstart flag: set by a low-going transition on KS of at least 2 us, or by writing 1. Cleared by writing 0. |

### Register `ext_ctrl_4b`

Extended Control 4B: the auxiliary-battery and pin enables and the three extended interrupt enables. Bank 1 only. E32K is set when VCC is applied; the datasheet states no other power-up value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `abe` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 22 | Auxiliary-battery enable: 1 powers kickstart, wake-up and the 32 kHz output from VBAUX when VCC is absent. Clear it and ground VBAUX if VBAUX is unused. |
| 6 | `e32k` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 5 and 22 | Enable 32.768 kHz on SQW regardless of SQWE and the rate select. Set when VCC is applied. With ABE and a cell on VBAUX it also runs without VCC. |
| 5 | `cs` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 22 | Crystal select: 0 for a 6 pF crystal, 1 for 12.5 pF. Disabled on the DS1687, where it should be 0. |
| 4 | `rce` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 20 and 22 | RAM-clear enable: 1 lets a low on RCLR set user RAM to FFh; 0 disables RCLR. |
| 3 | `prs` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 20 and 22 | PAB reset select: 0 releases PWR to high impedance on power-fail, 1 keeps PWR active on entering power-fail. |
| 2 | `rie` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 22 | RAM-clear interrupt enable: lets RF drive IRQ low. |
| 1 | `wie` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 22 | Wake-up interrupt enable: arms the wake-up alarm; with VCC absent it drives PWR low and sets WF, with VCC present it drives IRQ and PWR low on WF. |
| 0 | `kse` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 22 | Kickstart enable: with VCC absent a low on KS drives PWR low and sets KF; with VCC present it drives IRQ and PWR low on KF. |

### Register `reserved_4c`

Two reserved bytes, 4Ch and 4Dh. The datasheet says bits in reserved bank-1 locations cannot be written and read 0.

Array of 2 registers, stride 1.

### Register `smi_stack`

SMI recovery stack: RTC ADDRESS-2 at 4Eh and RTC ADDRESS-3 at 4Fh. The chip pushes the address of every access it latches (the falling edge of ALE) into a four-deep stack, whose top two entries are not readable; BIOS code reads these two to recover the address an SMI interrupted. Bit 7 holds DV0 at the time and bits 6:0 the address. The datasheet does not say whether the bytes can be written.

Array of 2 registers, stride 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `dv0` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 22 | Bank-select bit as it was when the address was latched. |
| 6:0 | `address` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 22 | The latched register address. |

### Register `extended_ram_address`

Extended-RAM address: 7 bits, 00h to 7Fh, selecting the byte the data port reaches. It does not advance by itself; the byte can be read or written repeatedly without reloading it. Linux writes it and never reads it back; the datasheet does not say whether it reads back.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6:0 | `address` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 21 | Extended-RAM byte address. |

### Register `reserved_51`

Two reserved bytes, 51h and 52h, between the extended-RAM address and data port.

Array of 2 registers, stride 1.

### Register `extended_ram_data_port`

Data port for the extended RAM: a read or write here reads or writes the byte at the address in the extended-RAM address register.

### Register `reserved_54`

Reserved bytes 54h to 7Fh.

Array of 44 registers, stride 1.

### Register `seconds`

Seconds, 00 to 59. BCD: tens in bits 6:4, units in bits 3:0. Binary: bits 5:0. Bit 7 is read-only and reads 0. Both banks. Software sets SET in Control B before writing and the update cycle advances the byte once a second.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6:0 | `value` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 9 and 10 | Seconds in the format Control B DM selects. |

### Register `seconds_alarm`

Seconds alarm. Same layout as seconds. A value from C0h to FFh (both top bits set) is a don't-care that matches every second.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:6 | `dont_care` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 8 | Both bits set make the byte match any value; the two top bits set the don't-care condition when they are 1. |
| 5:0 | `value` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 8 and 9 | Alarm seconds in the DM format. |

### Register `minutes`

Minutes, 00 to 59, in the DM format. Both banks.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6:0 | `value` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 9 and 10 | Minutes in the format Control B DM selects. |

### Register `minutes_alarm`

Minutes alarm, same layout as minutes; C0h to FFh is a don't-care.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:6 | `dont_care` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 8 | Both bits set make the byte match any value. |
| 5:0 | `value` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 9 and 10 | Alarm minutes in the DM format. |

### Register `hours`

Hours. 12-hour mode (Control B 24/12 clear): 1 to 12 with the PM flag in bit 7; BCD keeps the tens in bit 4. 24-hour mode: 00 to 23, BCD tens in bits 5:4. The format cannot change without rewriting the hours bytes.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `pm` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 8 and 9 | PM in 12-hour mode; 0 in 24-hour mode. |
| 6:0 | `value` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 9 and 10 | Hours in the DM and 24/12 format. |

### Register `hours_alarm`

Hours alarm, same layout as hours. C0h to FFh is a don't-care; in 12-hour mode bit 7 is also the PM flag, so a value with both top bits set is read as a don't-care.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:6 | `dont_care` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 8 | Both bits set make the byte match any value; bit 7 doubles as PM in 12-hour mode. |
| 5:0 | `value` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 9 and 10 | Alarm hours in the DM and 24/12 format. |

### Register `day`

Day of the week, 01 to 07. The datasheet does not say which value is Sunday.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2:0 | `value` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 9 and 10 | Weekday number. |

### Register `date`

Date of the month, 01 to 31. BCD tens in bits 5:4; binary bits 4:0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `value` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 9 and 10 | Date in the DM format. |

### Register `month`

Month, 01 to 12.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4:0 | `value` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 9 and 10 | Month in the DM format. |

### Register `year`

Year within the century, 00 to 99 (binary 00 to 63h). The century is a separate byte in bank 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `value` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 9 and 10 | Year in the DM format. |

### Register `control_a`

Control A. Present in both banks and readable at all times, including during an update. Bit 7 is read-only. DV2:DV1:DV0 reset the countdown chain and gate the oscillator: pattern 01X runs the oscillator and the chain; 11X runs the oscillator with the chain held in reset (the next update comes 500 ms after 01X is written); every other pattern keeps the oscillator off. DV1 is set when VCC is applied and a DS1687 leaves the factory with the oscillator off. DV0 is the bank select (datasheet page 18): write 0 for bank 0, 1 for bank 1. The datasheet gives no value for the other bits at power-up.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `uip` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 11 | Update in progress, read-only. 1 means an update transfer follows soon; 0 means none for at least 244 us. Setting SET in Control B inhibits the transfer and clears UIP. |
| 6 | `dv2` | established | enabled=0, reset=1 | Maxim DS1685 datasheet 19-5215 rev 10/12, page 11 | Countdown chain: 0 enabled, 1 resets the chain, effective only while DV1 is 1. |
| 5 | `dv1` | established | off=0, on=1 | Maxim DS1685 datasheet 19-5215 rev 10/12, page 11 | Oscillator enable. The chip sets it when VCC is applied. |
| 4 | `dv0` | established | bank0=0, bank1=1 | Maxim DS1685 datasheet 19-5215 rev 10/12, page 11 and 18 | Bank select: 0 selects bank 0 (original map), 1 selects bank 1 (extended registers). Not stated to change at power-up. |
| 3:0 | `rs` | established | rate_select (none=0, hz_256_alias=1, hz_128_alias=2, hz_8192=3, hz_4096=4, hz_2048=5, hz_1024=6, hz_512=7, hz_256=8, hz_128=9, hz_64=10, hz_32=11, hz_16=12, hz_8=13, hz_4=14, hz_2=15) | Maxim DS1685 datasheet 19-5215 rev 10/12, page 11 and 16 | Rate select for the SQW pin and the periodic interrupt. |

### Register `control_b`

Control B. Present in both banks. Every bit is read/write and no internal function changes it, except that SET going high clears UIE. The data mode and the 24/12 format apply to all ten time, calendar and alarm bytes; changing either needs the bytes rewritten.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `set` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 12 | 1 freezes the user copy of the time bytes and inhibits the update transfer so software can read or write them; the countdown chain keeps running. Going high clears UIE. |
| 6 | `pie` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 12 | Periodic-interrupt enable: lets PF in Control C drive IRQ. PF still sets when PIE is 0. |
| 5 | `aie` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 12 | Alarm-interrupt enable: lets AF in Control C drive IRQ. |
| 4 | `uie` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 12 | Update-ended interrupt enable: lets UF in Control C drive IRQ. Cleared when SET goes high. |
| 3 | `sqwe` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 12 | Square-wave enable. With E32K clear, 1 drives SQW at the rate-select frequency and 0 holds SQW low. |
| 2 | `dm` | established | bcd=0, binary=1 | Maxim DS1685 datasheet 19-5215 rev 10/12, page 12 | Data mode of every time byte: 0 BCD, 1 binary. |
| 1 | `mode_24_12` | established | hours_12=0, hours_24=1 | Maxim DS1685 datasheet 19-5215 rev 10/12, page 12 | Hours format: 1 is 24-hour, 0 is 12-hour with PM in bit 7 of the hours bytes. |
| 0 | `dse` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 12 | Daylight-saving enable: on the first Sunday in April the time goes from 1:59:59 to 3:00:00 and on the last Sunday in October from 1:59:59 to 1:00:00. The rule is the pre-2007 United States one. |

### Register `control_c`

Control C. Present in both banks, read-only. PF, AF and UF are cleared when the register is read; a flag that sets during the read is held until after the read cycle. Bits 3:0 always read 0 and cannot be written. IRQF is the OR of every enabled flag across Control C and Extended 4A, so it can stay 1 after a read when WF, KF or RF is still set and enabled.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `irqf` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 13 | Interrupt-request flag: 1 whenever IRQ is being driven low by PF&PIE, AF&AIE, UF&UIE, WF&WIE, KF&KSE or RF&RIE. Derived, not stored. |
| 6 | `pf` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 13 | Periodic-interrupt flag: set on an edge of the selected divider tap whatever PIE says. Cleared by reading Control C. |
| 5 | `af` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 13 | Alarm flag: the current time matched the alarm bytes. Cleared by reading Control C. |
| 4 | `uf` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 13 | Update-ended flag: set after each update cycle. Cleared by reading Control C. |

### Register `control_d`

Control D. Present in both banks, read-only. Bits 6:0 read 0 and cannot be written.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `vrt` | established |  | Maxim DS1685 datasheet 19-5215 rev 10/12, page 13 | Valid RAM and time: reads 1 while the battery on VBAT or VBAUX (whichever is higher) is good. 0 means an exhausted cell and questionable clock and RAM data. |

### Register `user_ram_common`

User RAM, 50 bytes from 0Eh to 3Fh, the same in both banks. General purpose; the chip gives it no function.

Array of 50 registers, stride 1.

### Register `extended_ram`

The 128 bytes of extended RAM, battery-backed and reached only through the address and data ports in bank 1. It is distinct from the 114 bytes in bank 0. Whether a RAM clear also sets these bytes to FFh is contradicted within the datasheet; see the open question.

Array of 128 registers, stride 1.

## Enums

### Enum `rate_select`

Control A bits 3:0, Table 3 on datasheet page 16. With E32K clear the value picks the SQW frequency and the periodic-interrupt rate together; with E32K set the SQW pin carries 32.768 kHz whatever this field holds.

| Label | Value | Grade | Source |
|---|---|---|---|
| `none` | 0 | established | Maxim DS1685 datasheet, document 19-5215 revision 10/12 |
| `hz_256_alias` | 1 | established | Maxim DS1685 datasheet, document 19-5215 revision 10/12 |
| `hz_128_alias` | 2 | established | Maxim DS1685 datasheet, document 19-5215 revision 10/12 |
| `hz_8192` | 3 | established | Maxim DS1685 datasheet, document 19-5215 revision 10/12 |
| `hz_4096` | 4 | established | Maxim DS1685 datasheet, document 19-5215 revision 10/12 |
| `hz_2048` | 5 | established | Maxim DS1685 datasheet, document 19-5215 revision 10/12 |
| `hz_1024` | 6 | established | Maxim DS1685 datasheet, document 19-5215 revision 10/12 |
| `hz_512` | 7 | established | Maxim DS1685 datasheet, document 19-5215 revision 10/12 |
| `hz_256` | 8 | established | Maxim DS1685 datasheet, document 19-5215 revision 10/12 |
| `hz_128` | 9 | established | Maxim DS1685 datasheet, document 19-5215 revision 10/12 |
| `hz_64` | 10 | established | Maxim DS1685 datasheet, document 19-5215 revision 10/12 |
| `hz_32` | 11 | established | Maxim DS1685 datasheet, document 19-5215 revision 10/12 |
| `hz_16` | 12 | established | Maxim DS1685 datasheet, document 19-5215 revision 10/12 |
| `hz_8` | 13 | established | Maxim DS1685 datasheet, document 19-5215 revision 10/12 |
| `hz_4` | 14 | established | Maxim DS1685 datasheet, document 19-5215 revision 10/12 |
| `hz_2` | 15 | established | Maxim DS1685 datasheet, document 19-5215 revision 10/12 |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `ALARM_DONT_CARE_MIN` | 0xc0 | established | Maxim DS1685 datasheet 19-5215 rev 10/12, time, calendar and alarm section (page 8) | Lowest time-alarm byte value that is a don't-care: any value from C0h to FFh, the top two bits both set, matches every value of its field. |
| `BANK0_RAM_BYTES` | 0x72 | established | Maxim DS1685 datasheet 19-5215 rev 10/12, NV RAM section (page 14): 14 RTC registers and 114 bytes of user RAM in bank 0; 50 plus 64 bytes in Figure 5 (page 18) | Bank-0 user RAM bytes: 50 common to both banks plus 64 in the bank-0 window. |
| `BANK_WINDOW_BYTES` | 0x40 | established | Maxim DS1685 datasheet 19-5215 rev 10/12, Figure 5 (page 18): 40h to 7Fh depends on the bank | Size of the window at 40h whose contents the bank-select bit switches. |
| `COMMON_BYTES` | 0x40 | established | Maxim DS1685 datasheet 19-5215 rev 10/12, Figure 5 (page 18): 00h to 3Fh identical in both banks | Size of the register space that does not change with the bank-select bit. |
| `COUNTDOWN_START_DELAY_MS` | 0x1f4 | established | Maxim DS1685 datasheet 19-5215 rev 10/12, Register A (page 11) | The first update comes this long after the countdown chain is released with pattern 01X in DV2:DV1:DV0. |
| `EXT_4A_FLAG_MASK` | 0x7 | established | Maxim DS1685 datasheet 19-5215 rev 10/12, Extended Control Register 4A (page 21): RF, WF and KF are bits 2:0 | The three flags in Extended Control 4A that are cleared only by writing 0 to them. |
| `EXT_RAM_BYTES` | 0x80 | established | Maxim DS1685 datasheet 19-5215 rev 10/12, extended RAM section (page 21): 128 x 8 | Extended RAM bytes, addressed by the seven-bit address register. |
| `INCR_LEAD_US` | 0x7a | established | Maxim DS1685 datasheet 19-5215 rev 10/12, Extended Control Register 4A (page 21) | INCR in Extended Control 4A is set this many microseconds before an update cycle starts. |
| `KICKSTART_MIN_PULSE_US` | 0x2 | established | Maxim DS1685 datasheet 19-5215 rev 10/12, wake-up and kickstart timing (page 29): tKSPW, minimum column | Minimum width of a low pulse on KS that sets KF. |
| `MODEL_NUMBER_DS1685` | 0x71 | established | Maxim DS1685 datasheet 19-5215 rev 10/12, silicon serial number section (page 19) | The model byte at 40h in bank 1 on the DS1685 and DS1687. |
| `POWER_ON_TIMEOUT_MIN_S` | 0x2 | established | Maxim DS1685 datasheet 19-5215 rev 10/12, wake-up and kickstart timing (page 29): tPOTO, minimum column | tPOTO: PWR stays active at least this long after a wake-up or kickstart waiting for VCC to rise; after that PWR is released and IRQ stays three-stated. |
| `RAM_CLEAR_RECOVERY_MS` | 0x96 | established | Maxim DS1685 datasheet 19-5215 rev 10/12, RAM clear section (page 20) and power-up timing (page 29) | tREC: all accesses are locked out for this long after RCLR is activated, and after power-up. The page-20 text calls it the minimum recovery time; the timing table lists 150 ms in the typical column. |
| `RAM_TOTAL_BYTES` | 0xf2 | established | Maxim DS1685 datasheet 19-5215 rev 10/12, features list (page 1) and RAM clear section (page 20): 242 bytes | Battery-backed user RAM: the 114 bytes in bank 0 plus the 128 extended bytes. |
| `UPDATE_LEAD_US` | 0xf4 | established | Maxim DS1685 datasheet 19-5215 rev 10/12, Register A (page 11) and update cycle (page 16): tBUC | With UIP clear the update transfer does not occur for at least this many microseconds; after UIP goes high it follows 244 us later. |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `control_a` | 0x30 | vector | dv2=0, dv1=1, dv0=1, rs=0 |
| `control_b` | 0x6 | vector | set=0, dm=1, mode_24_12=1 |
| `control_b` | 0x86 | vector | set=1, dm=1, mode_24_12=1, dse=0 |
