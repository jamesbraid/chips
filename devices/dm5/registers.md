<!-- generated from devices/dm5/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 67b203561ec67059790b74480c2ec9c48d30696d66237624e57403e5f9d15f80 -->

# DMediaPro DM5 graphics-to-video-out option (VBOB daughterboard): the command set of its control chip, reached over the VPro option port's two-wire bus

The DM5 has no PIO window, DMA or interrupt. The only host access is a message to one two-wire slave (7-bit address 0x77: 0xee to write, 0xef to read) on the VPro Dual Channel Display option port. Each message is: a length byte equal to the payload byte count plus 2, a zero byte, one command byte, then the payload bytes. This unit lists the command bytes the shipped VPro X module sends, as registers of the address space denali_cmd (offset = command byte, one entry per command, width 8; the payload length is in the doc); each denali_cmd entry is write-only and its doc gives the payload layout. It also lists the option card's clock part registers the kernel touches before a message. The same command bytes and framing are used by the InfiniteReality firmware for the HD GVO breakout box (see the TVO unit, devices/tvo/README.md in this repository); the meaning of each command inside the box is unknown. Every item is established read from the shipped X module and kernel driver. No reset value is known. No hardware was read.

Unit `dm5`, macro prefix `DM5`.
Default source: shipped VPro X module and kernel driver, read as listings.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| denali_cmd | byte | Command bytes of the control chip. The offset is the command byte of the message; the payload length is given in each entry's doc. |
| option_clock | byte | Registers of the option card's clock part, a two-wire device at 7-bit address 0x1f (31; bus bytes 0x3e write and 0x3f read), reached through the same option port. Entries here are read-write as marked, unlike the write-only denali_cmd entries. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `probe` | 0x40 | w | 8 |  | denali_cmd | unknown | established | shipped VPro X module and kernel driver, read as listings |
| `format_info` | 0x98 | w | 8 |  | denali_cmd | unknown | established | shipped VPro X module and kernel driver, read as listings |
| `format_select` | 0x99 | w | 8 |  | denali_cmd | unknown | established | shipped VPro X module and kernel driver, read as listings |
| `blank` | 0x9b | w | 8 |  | denali_cmd | unknown | established | shipped VPro X module and kernel driver, read as listings |
| `reg_9d` | 0x9d | w | 8 |  | denali_cmd | unknown | established | shipped VPro X module and kernel driver, read as listings |
| `reg_a0` | 0xa0 | w | 8 |  | denali_cmd | unknown | established | shipped VPro X module and kernel driver, read as listings |
| `reg_a1` | 0xa1 | w | 8 |  | denali_cmd | unknown | established | shipped VPro X module and kernel driver, read as listings |
| `reg_a2` | 0xa2 | w | 8 |  | denali_cmd | unknown | established | shipped VPro X module and kernel driver, read as listings |
| `reg_a4` | 0xa4 | w | 8 |  | denali_cmd | unknown | established | shipped VPro X module and kernel driver, read as listings |
| `input_rect` | 0xa9 | w | 8 |  | denali_cmd | unknown | established | shipped VPro X module and kernel driver, read as listings |
| `clock_ctl` | 0x0 | w | 8 |  | option_clock | unknown | established | shipped VPro X module and kernel driver, read as listings |
| `clock_route` | 0x5 | rw | 8 |  | option_clock | unknown | established | shipped VPro X module and kernel driver, read as listings |

### Register `probe`

Presence probe: sent with no payload (the bytes 2, 0, 0x40) and followed by polling for a status of 10. After a 300 microsecond wait the kernel reads replies up to ten times, ten microseconds apart, until the first reply byte is 10 (a first byte of 5 is read as 10); ten misses mean no DM5.

### Register `format_info`

Payload 14 bytes. Format info block, sent last of the ten requests. 14 bytes: the high and low byte of each of the six raster words at combination block offsets 0x14a4 to 0x14b8, then one byte each from 0x14bc and 0x14c0. The values per format are in the unit README.

### Register `format_select`

One byte, the colour-space code from combination block word 0x1488 (dmconf colorspace: 1 CCIR601 10-bit, 2 CCIR601 8-bit, 3 Rec. 709 10-bit, 4 Rec. 709 8-bit, 5 REC240 10-bit, 6 REC240 8-bit). It is not the format selector word.

### Register `blank`

Blanking: 1 when the screen control asks for blanking, 0 otherwise.

### Register `reg_9d`

One byte, the decimation filter choice from combination block word 0x14c8 (dmconf decimationfilter: 0 off, 1 narrow, 2 SMPTE). What the box does with it is unknown.

### Register `reg_a0`

Payload 2 bytes. Two bytes: an index and a value. The loader sends the index 3 and then the index 2, each with the value 1 for high definition and 2 for standard definition.

### Register `reg_a1`

One byte, sent fourth of the ten requests: the value depends on the sync source (combination block word 0x300: 1 external, 0 internal). High definition sends 176 for external and 128 for internal; standard definition sends 11 for external and 8 for internal.

### Register `reg_a2`

Payload 16 bytes. Sixteen bytes: a leading 5 (6 for standard definition), the same fourteen-byte timing block as the format info command, then a trailing byte (1 for standard definition; otherwise 5 for format selectors 2, 3, 5, 7, 10 and 15 and 4 for the rest; standard definition is selectors 12 and 13). For standard definition the last timing pair is reduced by 1 when the selector is 12.

### Register `reg_a4`

Payload 2 bytes. Two bytes: a value and an index. The loader sends (1, 7) and (3, 10) for high definition and (3, 7) and (1, 9) for standard definition.

### Register `input_rect`

Payload 4 bytes. Input rectangle origin: the high and low byte of the x position, then of the y position. Sent by the loader and again whenever the input window moves.

### Register `clock_ctl`

Clock part register 0: unless the board record says a DM5 was found by the direct probe, the kernel writes 0x10 (0x20 for channel 1) before a message to the control chip and 0x30 after it; 0 or 0x30 is written around other option-port transfers. The presence probe writes 0x10 for channel 0, 0x20 for channel 1 and 0x30 afterwards.

### Register `clock_route`

Clock part register 5: before a message to the control chip the kernel reads it and writes it back with bit 5 cleared for channel 0 and set for channel 1; the presence probe does the same. What the bit does is unknown.

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `CLOCK_ADDR_BYTE` | 0x1f | established | shipped VPro X module and kernel driver, read as listings | Seven-bit two-wire address (0x1f) of the option card's clock part. The driver holds it as 31, shifts it left one and adds one for a read, so the bus bytes are 0x3e and 0x3f. |
| `IOCTL_I2C_CMD` | 0x6f640021 | established | shipped VPro X module and kernel driver, read as listings | Request number 0x6f640021 of the driver's two-wire command interface; request command 16 writes the control chip and 15 reads it. |
| `MSG_OVERHEAD` | 0x2 | established | shipped VPro X module and kernel driver, read as listings | A message's first byte is the payload byte count plus this; the second byte is 0. |
| `PORT` | 0x1 | established | shipped VPro X module and kernel driver, read as listings | Two-wire port number in the request block: the option port, port 1. Port 0 is the main (monitor) port. |
| `REPLY_LEN_FIVE` | 0x5 | established | shipped VPro X module and kernel driver, read as listings | A reply length byte of 5 is treated as 10 by the kernel's reply reader; the reader takes at most 32 bytes. |
| `SLAVE_ADDR` | 0x77 | established | shipped VPro X module and kernel driver, read as listings | Seven-bit two-wire address (0x77) of the control chip. The kernel sends 0xee for a write and 0xef for a read. |
| `SLAVE_READ` | 0xef | established | shipped VPro X module and kernel driver, read as listings | Address byte for a read. |
| `SLAVE_WRITE` | 0xee | established | shipped VPro X module and kernel driver, read as listings | Address byte for a write. |
