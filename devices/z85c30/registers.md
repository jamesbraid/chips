<!-- generated from devices/z85c30/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 778f4ecd093a6bef47e88db16a17efc05777aee84eedb0dfb74db355431d37fe -->

# Zilog Z85C30 serial communications controller (one dual-channel chip), as wired on the Indigo

One Z85C30: two serial channels, A and B, behind four byte-wide bus ports. The CPU addresses a channel's control port and data port directly. Every other register is reached by writing its number into the low three bits of write register 0 through the control port, then reading or writing the control port once more; the pointer clears after that second access. The window space is bytes from the start of one chip's 16-byte block on the Indigo's peripheral controller (big-endian CPU view); the register spaces are the register numbers. Names and bit layouts are the Zilog product specification's. Grades: established means stated by the Zilog product specification or read in full from the Indigo PROM or IRIX serial driver; inferred means a reasoned reading; unknown means nothing held settles it. Reset values are from the SCC/ESCC User's Manual (1992) Table 2-7 for the Z85X30 family and only where every bit is defined; registers with undefined bits stay unknown (README, Reset values). Nothing was measured on a board. The prose is in devices/z85c30/README.md.

Unit `z85c30`, macro prefix `Z85C30`.
Default source: Zilog Z80C30/Z85C30 CMOS SCC Serial Communications Controller Product Specification PS011708-0115; IRIX 6.5 Indigo serial driver object; Indigo PROM 4.0.5D.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| z85c30_window | byte | Byte offsets from the start of one chip's 16-byte block, big-endian CPU view. Each of the four bus ports is one byte in the least significant lane of its own 4-byte word. |
| z85c30_wr | byte | Write register number: the pointer value written to write register 0 before the second access. Not a bus address. |
| z85c30_wr_prime | byte | Write register 7 prime: pointer 7 as the 85C30 decodes it once write register 15 bit 0 is set. A second space because it shares the pointer value with write register 7. |
| z85c30_rr | byte | Read register number: the pointer value written to write register 0 before a read of the control port. Not a bus address. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `rr0` | 0x0 | r | 8 |  | z85c30_rr | unknown | established | data sheet figure 19; PROM 4.0.5D console polled routines (0xbfc0270c area); IRIX serial driver du_putchar, du_getchar, du_handle_intr |
| `rr1` | 0x1 | r | 8 |  | z85c30_rr | unknown | established | data sheet figure 19; PROM 4.0.5D 0xbfc17f80 (waits for bit 0 before a channel reset); IRIX serial driver du_rx |
| `rr2` | 0x2 | r | 8 |  | z85c30_rr | unknown | established | data sheet figure 19 |
| `rr3` | 0x3 | r | 8 |  | z85c30_rr | 0x0 (SCC/ESCC User's Manual 1992, Table 2-7 p. 2-15 (hardware reset column; Z85X30 family; board part unknown)) | established | data sheet figure 19; IRIX serial driver du_handle_intr (reads it through channel A's control port) |
| `rr5` | 0x5 | r | 8 |  | z85c30_rr | unknown | inferred | PROM 4.0.5D 0xbfc07a44 (lamp helper writes pointer 5, reads the control port, changes bit 1, writes pointer 5 and the value); data sheet printed page 29 (RR5 is an image of RR1 while extended read is off) |
| `rr8` | 0x8 | r | 8 |  | z85c30_rr | unknown | established | data sheet table 1 (read register 8 is the receive buffer) |
| `rr10` | 0xa | r | 8 |  | z85c30_rr | unknown | established | data sheet figure 19 |
| `rr12` | 0xc | r | 8 |  | z85c30_rr | unknown | established | data sheet figure 19 and table 1; NetBSD sgimips zs.c reads it to learn a console channel's speed |
| `rr13` | 0xd | r | 8 |  | z85c30_rr | unknown | established | data sheet figure 20 |
| `rr14` | 0xe | r | 8 |  | z85c30_rr | unknown | inferred | IRIX serial driver du_init (writes write register 7 prime then reads this register and compares); the data sheet lists no read register 14 |
| `rr15` | 0xf | r | 8 |  | z85c30_rr | unknown | established | data sheet figure 20 |
| `ctrl_b` | 0x3 | rw | 8 |  | z85c30_window | unknown | established | IRIX serial driver port table, port B of each chip; PROM 4.0.5D console port; NetBSD sgimips zs.c channel layout |
| `data_b` | 0x7 | rw | 8 |  | z85c30_window | unknown | established | IRIX serial driver port table; PROM 4.0.5D console port |
| `ctrl_a` | 0xb | rw | 8 |  | z85c30_window | unknown | established | IRIX serial driver port table; PROM 4.0.5D keyboard channel |
| `data_a` | 0xf | rw | 8 |  | z85c30_window | unknown | established | IRIX serial driver port table; PROM 4.0.5D keyboard channel |
| `wr0` | 0x0 | w | 8 |  | z85c30_wr | 0x0 (SCC/ESCC User's Manual 1992, Table 2-7 p. 2-15 (hardware reset column; Z85X30 family; board part unknown)) | established | data sheet figure 15 and the programming text |
| `wr1` | 0x1 | w | 8 |  | z85c30_wr | unknown | established | data sheet figure 15; IRIX serial driver (interrupt enable cache); PROM 4.0.5D |
| `wr2` | 0x2 | w | 8 |  | z85c30_wr | unknown | established | data sheet figure 15; NetBSD sgimips zs.c writes it; IRIX serial driver does not use vectored interrupts (write register 9 vector-include bits stay clear) |
| `wr3` | 0x3 | w | 8 |  | z85c30_wr | unknown | established | data sheet figure 15; PROM 4.0.5D 0xbfc02444 area and 0xbfc02560; IRIX serial driver mips_du_config |
| `wr4` | 0x4 | w | 8 |  | z85c30_wr | unknown | established | data sheet figure 16; PROM 4.0.5D serial configure routine (0xbfc17f80); IRIX serial driver mips_du_config |
| `wr5` | 0x5 | w | 8 |  | z85c30_wr | unknown | established | data sheet figure 16; PROM 4.0.5D 0xbfc008e8, 0xbfc023e0 sequence and 0xbfc07a44; IRIX serial driver mips_du_config and du_rs422 |
| `wr6` | 0x6 | w | 8 |  | z85c30_wr | unknown | established | data sheet figure 17 |
| `wr7` | 0x7 | w | 8 |  | z85c30_wr | unknown | established | data sheet figure 17 |
| `wr8` | 0x8 | w | 8 |  | z85c30_wr | unknown | established | data sheet table 2 and the programming text on printed page 32 (all registers, including the data registers, can be reached through the pointer); PROM 4.0.5D 0xbfc0270c |
| `wr9` | 0x9 | w | 8 |  | z85c30_wr | unknown | established | data sheet figure 18; PROM 4.0.5D 0xbfc023e0 sequence; IRIX serial driver du_init |
| `wr10` | 0xa | w | 8 |  | z85c30_wr | 0x0 (SCC/ESCC User's Manual 1992, Table 2-7 p. 2-15 (hardware reset column; Z85X30 family; board part unknown); channel reset leaves bits 6 and 5 undefined) | established | data sheet figure 18; IRIX serial driver mips_du_config writes zero |
| `wr11` | 0xb | w | 8 |  | z85c30_wr | 0x8 (SCC/ESCC User's Manual 1992, Table 2-7 p. 2-15 (hardware reset column; Z85X30 family; board part unknown); channel reset leaves it undefined) | established | data sheet figure 18; PROM 4.0.5D 0xbfc023e0 and 0xbfc183c0; IRIX serial driver mips_du_config and du_extclk |
| `wr12` | 0xc | w | 8 |  | z85c30_wr | unknown | established | data sheet figure 18 and the baud rate generator text; PROM 4.0.5D 0xbfc17978; IRIX serial driver mips_du_config |
| `wr13` | 0xd | w | 8 |  | z85c30_wr | unknown | established | data sheet figure 18; PROM 4.0.5D 0xbfc17978; IRIX serial driver mips_du_config |
| `wr14` | 0xe | w | 8 |  | z85c30_wr | unknown | established | data sheet figure 18; PROM 4.0.5D 0xbfc023e0 and 0xbfc183c0; IRIX serial driver mips_du_config, du_init |
| `wr15` | 0xf | w | 8 |  | z85c30_wr | 0xf8 (SCC/ESCC User's Manual 1992, Table 2-7 p. 2-15 (hardware reset column; Z85X30 family; board part unknown); data sheet p. 29 agrees for bit 2) | established | data sheet figure 18 and SDLC FIFO text; PROM 4.0.5D 0xbfc182a8 area; IRIX serial driver du_init and du_initport |
| `wr7p` | 0x7 | w | 8 |  | z85c30_wr_prime | unknown | inferred | data sheet figure 17 (names the register and its bits); PROM 4.0.5D 0xbfc182a8 area (writes 0x40 on every port after setting write register 15 bit 0); IRIX serial driver du_init (writes 0x60 then reads it back) |

### Register `rr0`

Transmit and receive status and external status. The PROM and IRIX poll bit 2 before writing a data byte and bit 0 before reading one. A qtest can discriminate: bit 2 reads one with the transmitter enabled and idle; writing a byte makes it read zero until sent; a received byte sets bit 0 until the data port is read. After any reset bits 6 (transmit underrun/EOM) and 2 (transmit buffer empty) read one and bits 1 and 0 read zero; the other bits are undefined (SCC/ESCC User's Manual 1992, Table 2-7), so a poll of bit 2 succeeds before the transmitter is enabled.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `break_abort` | established |  | data sheet figure 19; PROM 4.0.5D console polled routines (0xbfc0270c area); IRIX serial driver du_putchar, du_getchar, du_handle_intr |  |
| 6 | `tx_underrun` | established |  | data sheet figure 19; PROM 4.0.5D console polled routines (0xbfc0270c area); IRIX serial driver du_putchar, du_getchar, du_handle_intr |  |
| 5 | `cts` | established |  | data sheet figure 19; PROM 4.0.5D console polled routines (0xbfc0270c area); IRIX serial driver du_putchar, du_getchar, du_handle_intr |  |
| 4 | `sync_hunt` | established |  | data sheet figure 19; PROM 4.0.5D console polled routines (0xbfc0270c area); IRIX serial driver du_putchar, du_getchar, du_handle_intr |  |
| 3 | `dcd` | established |  | data sheet figure 19; PROM 4.0.5D console polled routines (0xbfc0270c area); IRIX serial driver du_putchar, du_getchar, du_handle_intr |  |
| 2 | `tx_empty` | established |  | data sheet figure 19; PROM 4.0.5D console polled routines (0xbfc0270c area); IRIX serial driver du_putchar, du_getchar, du_handle_intr |  |
| 1 | `zero_count` | established |  | data sheet figure 19; PROM 4.0.5D console polled routines (0xbfc0270c area); IRIX serial driver du_putchar, du_getchar, du_handle_intr |  |
| 0 | `rx_available` | established |  | data sheet figure 19; PROM 4.0.5D console polled routines (0xbfc0270c area); IRIX serial driver du_putchar, du_getchar, du_handle_intr |  |

### Register `rr1`

Special receive condition status. The PROM spins on bit 0 (all sent) before resetting a channel. A qtest can discriminate: bit 0 reads one when the transmitter is idle and zero while a byte is being sent (and, inferred, while one waits with the transmitter off).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `end_of_frame` | established |  | data sheet figure 19; PROM 4.0.5D 0xbfc17f80 (waits for bit 0 before a channel reset); IRIX serial driver du_rx |  |
| 6 | `crc_framing_error` | established |  | data sheet figure 19; PROM 4.0.5D 0xbfc17f80 (waits for bit 0 before a channel reset); IRIX serial driver du_rx |  |
| 5 | `rx_overrun` | established |  | data sheet figure 19; PROM 4.0.5D 0xbfc17f80 (waits for bit 0 before a channel reset); IRIX serial driver du_rx |  |
| 4 | `parity_error` | established |  | data sheet figure 19; PROM 4.0.5D 0xbfc17f80 (waits for bit 0 before a channel reset); IRIX serial driver du_rx |  |
| 3:1 | `residue` | established |  | data sheet figure 19; PROM 4.0.5D 0xbfc17f80 (waits for bit 0 before a channel reset); IRIX serial driver du_rx |  |
| 0 | `all_sent` | established |  | data sheet figure 19; PROM 4.0.5D 0xbfc17f80 (waits for bit 0 before a channel reset); IRIX serial driver du_rx |  |

### Register `rr2`

Interrupt vector, modified by status in channel B only. No shipped Indigo code reads it.

### Register `rr3`

Interrupt pending bits, channel A only (always zero from channel B per the figure; IRIX reads it only through channel A's control port). The handler reads it first to see which channel and which cause interrupted. A qtest can discriminate: a received character with receive interrupts enabled sets the channel's receive pending bit; the reset-highest-IUS command and the data read clear it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5 | `a_rx_ip` | established |  | data sheet figure 19; IRIX serial driver du_handle_intr (reads it through channel A's control port) |  |
| 4 | `a_tx_ip` | established |  | data sheet figure 19; IRIX serial driver du_handle_intr (reads it through channel A's control port) |  |
| 3 | `a_ext_ip` | established |  | data sheet figure 19; IRIX serial driver du_handle_intr (reads it through channel A's control port) |  |
| 2 | `b_rx_ip` | established |  | data sheet figure 19; IRIX serial driver du_handle_intr (reads it through channel A's control port) |  |
| 1 | `b_tx_ip` | established |  | data sheet figure 19; IRIX serial driver du_handle_intr (reads it through channel A's control port) |  |
| 0 | `b_ext_ip` | established |  | data sheet figure 19; IRIX serial driver du_handle_intr (reads it through channel A's control port) |  |

### Register `rr5`

With extended read enabled (write register 7 prime bit 6) this returns write register 5 as last written; with it off the data sheet makes it an image of read register 1. The data sheet says only that extended read lets the written value be read back, not which read register returns which, so the mapping is inferred from the PROM's read-modify-write of RTS, which makes sense only if the read returns write register 5. A qtest can discriminate: set write register 15 bit 0, write 7 prime 0x40, write 5 0x6a, then read pointer 5: 0x6a, not the read register 1 image. Without the feature the PROM's helper writes back a status byte as write register 5 and can switch the keyboard channel's transmitter off. The 1992 SCC/ESCC User's Manual names RR5 as the read-back of write register 5 (ESCC; inferred for the board's part).

### Register `rr8`

Receive buffer: the same register as the data port on a read. The Indigo's drivers use the data port.

### Register `rr10`

Miscellaneous status (loop and missing-clock bits). No shipped Indigo code reads it.

### Register `rr12`

Baud rate generator time constant, low byte: reads back what write register 12 holds.

### Register `rr13`

Baud rate generator time constant, high byte.

### Register `rr14`

Read-back of write register 7 prime on an 85C30 with the extended-read feature enabled. The data sheet names the extended-read feature but not this register number; IRIX writes 0x60 to write register 7 prime and expects to read 0x60 here, and otherwise sets a flag that marks the chip as a plain Z8530. A qtest can discriminate: write register 15 gets 0x01, write register 7 prime gets 0x60, read register 14 returns 0x60. The 1992 SCC/ESCC User's Manual names RR14 as the read-back of write register 7 prime when extended read is on (stated for the ESCC; inferred for the board's part).

### Register `rr15`

External/status interrupt enables as written (zero count, DCD, sync/hunt, CTS, transmit underrun, break/abort). Bits 0 and 2 read zero (figure 20).

### Register `ctrl_b`

Channel B control port. A write goes to the register the pointer selects (write register 0 when the pointer is clear); a read returns the register the pointer selects (read register 0 when clear). The pointer is set only by a write to write register 0 and clears after every access. A qtest can discriminate: write 12 then 10 to set the time constant, then write 12 and read: the control port returns 10, and a following read returns read register 0.

### Register `data_b`

Channel B data port: transmit buffer on a write, receive buffer on a read. A read with no character returns the last or an undefined value; no shipped code reads it unless read register 0 reports a character. A qtest can discriminate: a data read clears read register 0 bit 0.

### Register `ctrl_a`

Channel A control port. Write registers 2 and 9 and read register 3 are shared by the pair and are reached through either channel; IRIX reads read register 3 through this port and the PROM writes write register 9 through either channel's port. A qtest can discriminate: a hardware reset written to write register 9 through channel A resets channel B too.

### Register `data_a`

Channel A data port. Same as the channel B data port.

### Register `wr0`

Command and pointer. Bits 2:0 select the register for the next control-port access, bits 5:3 are a command code, bits 7:6 are a CRC command. Every shipped write to a register other than 0 is two control-port writes: the number, then the value. A qtest can discriminate: a pointer written then a second write leaves the pointer clear, so a third write is again to write register 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:6 | `crc` | established |  | data sheet figure 15 and the programming text | 1 reset receive CRC checker, 2 reset transmit CRC generator, 3 reset transmit underrun/EOM latch. Unused by async drivers. |
| 5:3 | `command` | established |  | data sheet figure 15 and the programming text | 0 null, 1 point high, 2 reset external/status, 3 send abort, 4 enable interrupt on next receive character, 5 reset transmit interrupt pending, 6 error reset, 7 reset highest IUS. |
| 2:0 | `pointer` | established |  | data sheet figure 15 and the programming text |  |

### Register `wr1`

Transmit and receive interrupt modes. The IRIX driver keeps a copy and ORs in the external-interrupt enable when a modem line must wake it; the PROM writes 1 on the mouse channel (external interrupt only) and leaves the others polled. A qtest can discriminate: with bit 1 and master interrupt enable set, the channel's interrupt line asserts when a written byte leaves the transmit buffer; setting bit 1 on an already idle channel raises nothing (inferred, README Interrupts).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `wait_dma_enable` | established |  | data sheet figure 15; IRIX serial driver (interrupt enable cache); PROM 4.0.5D |  |
| 6 | `wait_dma_function` | established |  | data sheet figure 15; IRIX serial driver (interrupt enable cache); PROM 4.0.5D |  |
| 5 | `wait_dma_on_rx` | established |  | data sheet figure 15; IRIX serial driver (interrupt enable cache); PROM 4.0.5D | 0 wait/DMA request follows the transmitter, 1 the receiver. |
| 4:3 | `rx_int_mode` | established |  | data sheet figure 15; IRIX serial driver (interrupt enable cache); PROM 4.0.5D | 0 disabled, 1 interrupt on first character or special condition, 2 interrupt on all characters or special condition, 3 special condition only. |
| 2 | `parity_special` | established |  | data sheet figure 15; IRIX serial driver (interrupt enable cache); PROM 4.0.5D | Parity error is a special receive condition. |
| 1 | `tx_int_enable` | established |  | data sheet figure 15; IRIX serial driver (interrupt enable cache); PROM 4.0.5D |  |
| 0 | `ext_int_enable` | established |  | data sheet figure 15; IRIX serial driver (interrupt enable cache); PROM 4.0.5D |  |

### Register `wr2`

Interrupt vector, shared by both channels. The Indigo has no interrupt-acknowledge cycle to the chip: its interrupt output is an ordinary level into the interrupt controller and the handler reads read register 3, so the vector is never delivered. No shipped Indigo code reads read register 2.

### Register `wr3`

Receive parameters. The PROM writes 0xc0 (eight bits, receiver disabled) then 0xc1 (receiver enabled); the IRIX driver builds the value from the character size and ORs in the receiver enable and auto-enables as the port mode requires.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:6 | `rx_bits` | established |  | data sheet figure 15; PROM 4.0.5D 0xbfc02444 area and 0xbfc02560; IRIX serial driver mips_du_config | 0 five bits, 1 seven, 2 six, 3 eight. |
| 5 | `auto_enables` | established |  | data sheet figure 15; PROM 4.0.5D 0xbfc02444 area and 0xbfc02560; IRIX serial driver mips_du_config | DCD gates the receiver and CTS gates the transmitter. |
| 4 | `enter_hunt` | established |  | data sheet figure 15; PROM 4.0.5D 0xbfc02444 area and 0xbfc02560; IRIX serial driver mips_du_config |  |
| 3 | `rx_crc_enable` | established |  | data sheet figure 15; PROM 4.0.5D 0xbfc02444 area and 0xbfc02560; IRIX serial driver mips_du_config |  |
| 2 | `address_search` | established |  | data sheet figure 15; PROM 4.0.5D 0xbfc02444 area and 0xbfc02560; IRIX serial driver mips_du_config |  |
| 1 | `sync_load_inhibit` | established |  | data sheet figure 15; PROM 4.0.5D 0xbfc02444 area and 0xbfc02560; IRIX serial driver mips_du_config |  |
| 0 | `rx_enable` | established |  | data sheet figure 15; PROM 4.0.5D 0xbfc02444 area and 0xbfc02560; IRIX serial driver mips_du_config |  |

### Register `wr4`

Transmit and receive modes. The PROM writes 0x44 (x16 clock, one stop bit, no parity) for every port except the keyboard, which gets 0x45 (odd parity enabled). The IRIX driver derives parity and stop bits from the termios flags and always uses x16 clock mode.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:6 | `clock_mode` | established |  | data sheet figure 16; PROM 4.0.5D serial configure routine (0xbfc17f80); IRIX serial driver mips_du_config | 0 x1, 1 x16, 2 x32, 3 x64. The Indigo drivers write 1. |
| 5:4 | `sync_mode` | established |  | data sheet figure 16; PROM 4.0.5D serial configure routine (0xbfc17f80); IRIX serial driver mips_du_config |  |
| 3:2 | `stop_bits` | established |  | data sheet figure 16; PROM 4.0.5D serial configure routine (0xbfc17f80); IRIX serial driver mips_du_config | 1 one stop bit, 2 one and a half, 3 two; 0 selects the synchronous modes. |
| 1 | `parity_even` | established |  | data sheet figure 16; PROM 4.0.5D serial configure routine (0xbfc17f80); IRIX serial driver mips_du_config | 1 even parity, 0 odd, when enabled. |
| 0 | `parity_enable` | established |  | data sheet figure 16; PROM 4.0.5D serial configure routine (0xbfc17f80); IRIX serial driver mips_du_config |  |

### Register `wr5`

Transmit parameters and modem outputs. The PROM's earliest serial write sets the keyboard channel to eight bits with the transmitter enabled and RTS asserted (0x6a); its later initialisation leaves that channel at 0x02 (RTS only). The PROM reads this register back through the extended-read path to toggle RTS (a lamp helper). IRIX toggles RTS in the RS-422 mode switch. A qtest can discriminate: a write of 0x68 enables the transmitter so read register 0 bit 2 reads one.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `dtr` | established |  | data sheet figure 16; PROM 4.0.5D 0xbfc008e8, 0xbfc023e0 sequence and 0xbfc07a44; IRIX serial driver mips_du_config and du_rs422 |  |
| 6:5 | `tx_bits` | established |  | data sheet figure 16; PROM 4.0.5D 0xbfc008e8, 0xbfc023e0 sequence and 0xbfc07a44; IRIX serial driver mips_du_config and du_rs422 | 0 five or fewer bits, 1 seven, 2 six, 3 eight. |
| 4 | `send_break` | established |  | data sheet figure 16; PROM 4.0.5D 0xbfc008e8, 0xbfc023e0 sequence and 0xbfc07a44; IRIX serial driver mips_du_config and du_rs422 |  |
| 3 | `tx_enable` | established |  | data sheet figure 16; PROM 4.0.5D 0xbfc008e8, 0xbfc023e0 sequence and 0xbfc07a44; IRIX serial driver mips_du_config and du_rs422 |  |
| 2 | `crc16` | established |  | data sheet figure 16; PROM 4.0.5D 0xbfc008e8, 0xbfc023e0 sequence and 0xbfc07a44; IRIX serial driver mips_du_config and du_rs422 |  |
| 1 | `rts` | established |  | data sheet figure 16; PROM 4.0.5D 0xbfc008e8, 0xbfc023e0 sequence and 0xbfc07a44; IRIX serial driver mips_du_config and du_rs422 |  |
| 0 | `tx_crc_enable` | established |  | data sheet figure 16; PROM 4.0.5D 0xbfc008e8, 0xbfc023e0 sequence and 0xbfc07a44; IRIX serial driver mips_du_config and du_rs422 |  |

### Register `wr6`

Sync character or SDLC address. No shipped Indigo code writes it.

### Register `wr7`

Sync character or SDLC flag. No shipped Indigo code writes it as such; the pointer value 7 reaches write register 7 prime instead when bit 0 of write register 15 is set (see wr7p).

### Register `wr8`

Transmit buffer: the same register as the data port on a write. IRIX and the PROM's port driver use the data port, but the PROM's early console (used before RAM is up) writes 8 to the control port and then the character as the next control-port write, so a write through pointer 8 must transmit exactly as a data-port write does. A qtest can discriminate: write 8 then a byte to the control port with the transmitter enabled; the byte leaves the channel and read register 0 bit 2 reads zero until it is sent.

### Register `wr9`

Master interrupt control and reset, shared by both channels. The PROM writes 0xc0 (hardware reset) to channel B of the console chip and channel A of the other two. IRIX writes 0xc8 (hardware reset and master interrupt enable) to each chip it uses at start-up, 0x08 alone to keep an in-use debug chip alive. The PROM's per-port configure writes 0x40 or 0x80 (channel reset B or A, chosen by bit 3 of the control address). Vector-include and status-high bits are never set. A qtest can discriminate: 0xc0 resets both channels' pointer and interrupt state; 0x08 enables the chip's interrupt output; a channel reset leaves the other channel's registers alone.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:6 | `reset` | established |  | data sheet figure 18; PROM 4.0.5D 0xbfc023e0 sequence; IRIX serial driver du_init | 0 none, 1 channel reset B, 2 channel reset A, 3 force hardware reset. |
| 5 | `soft_intack` | established |  | data sheet figure 18; PROM 4.0.5D 0xbfc023e0 sequence; IRIX serial driver du_init |  |
| 4 | `status_high` | established |  | data sheet figure 18; PROM 4.0.5D 0xbfc023e0 sequence; IRIX serial driver du_init |  |
| 3 | `mie` | established |  | data sheet figure 18; PROM 4.0.5D 0xbfc023e0 sequence; IRIX serial driver du_init | Master interrupt enable. Clear, no interrupt output is asserted for any channel. |
| 2 | `dlc` | established |  | data sheet figure 18; PROM 4.0.5D 0xbfc023e0 sequence; IRIX serial driver du_init |  |
| 1 | `nv` | established |  | data sheet figure 18; PROM 4.0.5D 0xbfc023e0 sequence; IRIX serial driver du_init |  |
| 0 | `vis` | established |  | data sheet figure 18; PROM 4.0.5D 0xbfc023e0 sequence; IRIX serial driver du_init |  |

### Register `wr10`

Miscellaneous transmitter and receiver control: NRZ, no loop, as the IRIX driver writes zero after every reconfiguration. The PROM does not write it.

### Register `wr11`

Clock mode. Both the PROM and IRIX write 0x50: receive and transmit clocks from the baud rate generator, TRxC an input. IRIX's external-clock ioctl writes 0x28 instead (both clocks from the TRxC pin). A qtest can discriminate: with 0x50 the channel's baud rate follows the time constant.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `rtxc_xtal` | established |  | data sheet figure 18; PROM 4.0.5D 0xbfc023e0 and 0xbfc183c0; IRIX serial driver mips_du_config and du_extclk |  |
| 6:5 | `rx_clock` | established |  | data sheet figure 18; PROM 4.0.5D 0xbfc023e0 and 0xbfc183c0; IRIX serial driver mips_du_config and du_extclk | As tx_clock. |
| 4:3 | `tx_clock` | established |  | data sheet figure 18; PROM 4.0.5D 0xbfc023e0 and 0xbfc183c0; IRIX serial driver mips_du_config and du_extclk | 0 RTxC pin, 1 TRxC pin, 2 baud rate generator, 3 DPLL. |
| 2 | `trxc_out` | established |  | data sheet figure 18; PROM 4.0.5D 0xbfc023e0 and 0xbfc183c0; IRIX serial driver mips_du_config and du_extclk | 1 TRxC is an output. |
| 1:0 | `trxc_source` | established |  | data sheet figure 18; PROM 4.0.5D 0xbfc023e0 and 0xbfc183c0; IRIX serial driver mips_du_config and du_extclk | TRxC output: 0 crystal, 1 transmit clock, 2 baud rate generator, 3 DPLL. |

### Register `wr12`

Baud rate generator time constant, low byte. Both programs compute the constant as (3672000 + 16 x baud) / (32 x baud) minus 2, integer division: 10 for 9600 baud, 189 for 600, 22 for 4800, 94 for 1200 (computed, not read from a table). A qtest can discriminate: a time constant of 10 with the x16 clock mode and a 3.672 MHz source is about 9562 baud.

### Register `wr13`

Baud rate generator time constant, high byte. Zero for every rate at or above 300 baud.

### Register `wr14`

Miscellaneous control. The IRIX driver writes 0 while changing the time constant, then 1 (generator enabled, source bit clear); the PROM writes only 1, after the time constant (the 0 in its sequence is write register 13). The source bit is never set. Bit 1 clear selects the RTxC pin (or the crystal oscillator, per write register 11 bit 7) and set selects PCLK (SCC/ESCC User's Manual 1992, write register 14 text); which board net carries the 3.672 MHz is not known, and a model needs only the frequency.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:5 | `dpll_command` | established |  | data sheet figure 18; PROM 4.0.5D 0xbfc023e0 and 0xbfc183c0; IRIX serial driver mips_du_config, du_init |  |
| 4 | `local_loopback` | established |  | data sheet figure 18; PROM 4.0.5D 0xbfc023e0 and 0xbfc183c0; IRIX serial driver mips_du_config, du_init |  |
| 3 | `auto_echo` | established |  | data sheet figure 18; PROM 4.0.5D 0xbfc023e0 and 0xbfc183c0; IRIX serial driver mips_du_config, du_init |  |
| 2 | `dtr_req_function` | established |  | data sheet figure 18; PROM 4.0.5D 0xbfc023e0 and 0xbfc183c0; IRIX serial driver mips_du_config, du_init |  |
| 1 | `brg_source` | established |  | data sheet figure 18; PROM 4.0.5D 0xbfc023e0 and 0xbfc183c0; IRIX serial driver mips_du_config, du_init | Baud rate generator source: 0 the RTxC pin or crystal oscillator, 1 PCLK (SCC/ESCC User's Manual 1992). Clear after hardware reset and in every shipped write. |
| 0 | `brg_enable` | established |  | data sheet figure 18; PROM 4.0.5D 0xbfc023e0 and 0xbfc183c0; IRIX serial driver mips_du_config, du_init |  |

### Register `wr15`

External/status interrupt control. IRIX writes 0x01 on every port at start-up, then ORs 0x20 (CTS interrupt) into the mouse channel's copy; the PROM writes 0x81 (break interrupt plus bit 0), or 0x09 (DCD interrupt plus bit 0) on the mouse channel. Bit 0 is labelled zero in the data sheet figure and the Indigo drivers set it before writing pointer 7; see wr7p.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `break_abort_ie` | established |  | data sheet figure 18 and SDLC FIFO text; PROM 4.0.5D 0xbfc182a8 area; IRIX serial driver du_init and du_initport |  |
| 6 | `tx_underrun_ie` | established |  | data sheet figure 18 and SDLC FIFO text; PROM 4.0.5D 0xbfc182a8 area; IRIX serial driver du_init and du_initport |  |
| 5 | `cts_ie` | established |  | data sheet figure 18 and SDLC FIFO text; PROM 4.0.5D 0xbfc182a8 area; IRIX serial driver du_init and du_initport |  |
| 4 | `sync_hunt_ie` | established |  | data sheet figure 18 and SDLC FIFO text; PROM 4.0.5D 0xbfc182a8 area; IRIX serial driver du_init and du_initport |  |
| 3 | `dcd_ie` | established |  | data sheet figure 18 and SDLC FIFO text; PROM 4.0.5D 0xbfc182a8 area; IRIX serial driver du_init and du_initport |  |
| 2 | `sdlc_fifo_enable` | established |  | data sheet figure 18 and SDLC FIFO text; PROM 4.0.5D 0xbfc182a8 area; IRIX serial driver du_init and du_initport | Zero after reset (data sheet, FIFO enable/disable text, printed page 29): the part is Z8530-compatible until the bit is set, so RR4 images RR0, RR5 images RR1, RR6 images RR2 and RR7 images RR3. |
| 1 | `zero_count_ie` | established |  | data sheet figure 18 and SDLC FIFO text; PROM 4.0.5D 0xbfc182a8 area; IRIX serial driver du_init and du_initport |  |
| 0 | `wr7p_enable` | inferred |  | data sheet figure 18 and SDLC FIFO text; PROM 4.0.5D 0xbfc182a8 area; IRIX serial driver du_init and du_initport | Selects write register 7 prime for pointer 7 on the 85C30. The data sheet's figure shows this bit as zero; every shipped driver sets it before using pointer 7 prime. |

### Register `wr7p`

Extended feature and FIFO control (85C30 only). The data sheet names the register and its bits but does not say how it is reached; the shipped drivers set bit 0 of write register 15 first and then write pointer 7, so that is the inferred switch. The PROM writes 0x40 (extended read enable); IRIX writes 0x60 (extended read enable and complete-CRC-reception) and then reads read register 14 expecting the same value, which it uses to tell a 85C30 from a plain Z8530 (see the page). A qtest can discriminate: after write register 15 gets 0x01 and write register 7 prime gets 0x60, a read of read register 14 returns 0x60.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `extended_read_enable` | established |  | data sheet figure 17 (names the register and its bits); PROM 4.0.5D 0xbfc182a8 area (writes 0x40 on every port after setting write register 15 bit 0); IRIX serial driver du_init (writes 0x60 then reads it back) |  |
| 5 | `complete_crc_rx` | established |  | data sheet figure 17 (names the register and its bits); PROM 4.0.5D 0xbfc182a8 area (writes 0x40 on every port after setting write register 15 bit 0); IRIX serial driver du_init (writes 0x60 then reads it back) |  |
| 4 | `dtr_req_fast` | established |  | data sheet figure 17 (names the register and its bits); PROM 4.0.5D 0xbfc182a8 area (writes 0x40 on every port after setting write register 15 bit 0); IRIX serial driver du_init (writes 0x60 then reads it back) |  |
| 3 | `force_txd_high` | established |  | data sheet figure 17 (names the register and its bits); PROM 4.0.5D 0xbfc182a8 area (writes 0x40 on every port after setting write register 15 bit 0); IRIX serial driver du_init (writes 0x60 then reads it back) |  |
| 2 | `auto_rts_deactivate` | established |  | data sheet figure 17 (names the register and its bits); PROM 4.0.5D 0xbfc182a8 area (writes 0x40 on every port after setting write register 15 bit 0); IRIX serial driver du_init (writes 0x60 then reads it back) |  |
| 1 | `auto_eom_reset` | established |  | data sheet figure 17 (names the register and its bits); PROM 4.0.5D 0xbfc182a8 area (writes 0x40 on every port after setting write register 15 bit 0); IRIX serial driver du_init (writes 0x60 then reads it back) |  |
| 0 | `auto_tx_flag` | established |  | data sheet figure 17 (names the register and its bits); PROM 4.0.5D 0xbfc182a8 area (writes 0x40 on every port after setting write register 15 bit 0); IRIX serial driver du_init (writes 0x60 then reads it back) |  |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `CMD_ENABLE_INT_NEXT_RX` | 0x20 | established | Zilog Z80C30/Z85C30 CMOS SCC Serial Communications Controller Product Specification PS011708-0115; IRIX 6.5 Indigo serial driver object; Indigo PROM 4.0.5D | WR0 command code 4: enable interrupt on next received character. |
| `CMD_ERROR_RESET` | 0x30 | established | Zilog Z80C30/Z85C30 CMOS SCC Serial Communications Controller Product Specification PS011708-0115; IRIX 6.5 Indigo serial driver object; Indigo PROM 4.0.5D | WR0 command code 6: error reset (clears the special-receive-condition latches). |
| `CMD_NULL` | 0x0 | established | Zilog Z80C30/Z85C30 CMOS SCC Serial Communications Controller Product Specification PS011708-0115; IRIX 6.5 Indigo serial driver object; Indigo PROM 4.0.5D | WR0 command code 0: null. |
| `CMD_POINT_HIGH` | 0x8 | established | Zilog Z80C30/Z85C30 CMOS SCC Serial Communications Controller Product Specification PS011708-0115; IRIX 6.5 Indigo serial driver object; Indigo PROM 4.0.5D | WR0 command code 1, point high: with it the pointer bits address registers 8 to 15. Data sheet figure 15. The Indigo's drivers write the register number straight into write register 0; for 8 to 15 that value is the point-high code in bits 5:3 plus the low three bits, so it is the same command. |
| `CMD_RESET_EXT_STATUS` | 0x10 | established | Zilog Z80C30/Z85C30 CMOS SCC Serial Communications Controller Product Specification PS011708-0115; IRIX 6.5 Indigo serial driver object; Indigo PROM 4.0.5D | WR0 command code 2: reset external/status interrupts. The IRIX interrupt handler issues it to re-arm the channel's modem-status latch. |
| `CMD_RESET_IUS` | 0x38 | established | Zilog Z80C30/Z85C30 CMOS SCC Serial Communications Controller Product Specification PS011708-0115; IRIX 6.5 Indigo serial driver object; Indigo PROM 4.0.5D | WR0 command code 7: reset highest interrupt-under-service. |
| `CMD_RESET_TX_INT` | 0x28 | established | Zilog Z80C30/Z85C30 CMOS SCC Serial Communications Controller Product Specification PS011708-0115; IRIX 6.5 Indigo serial driver object; Indigo PROM 4.0.5D | WR0 command code 5: reset the transmit-interrupt-pending latch. |
| `RESET_CHANNEL_A` | 0x80 | established | Zilog Z80C30/Z85C30 CMOS SCC Serial Communications Controller Product Specification PS011708-0115; IRIX 6.5 Indigo serial driver object; Indigo PROM 4.0.5D | WR9 reset field 10: channel reset A. |
| `RESET_CHANNEL_B` | 0x40 | established | Zilog Z80C30/Z85C30 CMOS SCC Serial Communications Controller Product Specification PS011708-0115; IRIX 6.5 Indigo serial driver object; Indigo PROM 4.0.5D | WR9 reset field 01: channel reset B. |
| `RESET_HARDWARE` | 0xc0 | established | Zilog Z80C30/Z85C30 CMOS SCC Serial Communications Controller Product Specification PS011708-0115; IRIX 6.5 Indigo serial driver object; Indigo PROM 4.0.5D | WR9 reset field 11: force hardware reset of both channels. |
