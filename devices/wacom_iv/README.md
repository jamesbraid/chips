# Wacom IV serial protocol: commands, packet and factory settings (UD-series tablets)

Source: the Wacom software interface manual for the UD, KT and SD tablet series (WTC-1002; page numbers below are its printed pages), and
the public Linux driver `drivers/input/tablet/wacom_serial4.c` at mainline commit `bf4afc53b77a`. A UD-series tablet is a serial digitiser that
reports pen or cursor position, a switch number and (stylus) pressure. The USB PenPartner is a different device, on
[its own page](../wacom_penpartner/README.md). No capture from a real tablet is held, so everything the manual does not state is
**unknown**; where the manual's own example disagrees with its other pages, both are given.

## Line and identity

- **Factory line: 9600 baud, 8 data bits, no parity, 1 stop bit, no handshaking.** Established (WTC-1002 p. 50).
- **The Setting body carries the line.** Bits 2 to 3 are the baud rate (2400, 4800, 9600, 19200), bits 4 to 5 parity, bit 6 data length and
  bit 7 stop bits (p. 47). A Setting sent with `~*` takes effect at once, and the host must then set its own port to match (p. 43).
  Established. What a tablet does while the host side differs is **unknown**; the manual only requires the match.
- **Model query `~#<cr>`** answers `~#Tablet_Model ROM_Version<cr>`; the manual's UD-1212-R example reads `~#UD1212-R00 V1.1-0` (p. 20).
  Established for the form; the example's ROM level is 1.1, so it is not the string of later ROMs. Available on UD and SD series.
- **Coordinate query `~C<cr>`** answers `~Cxxxxx,yyyyy<cr>`: the highest value the tablet will ever send, at 0.02 mm per count; the
  UD-1212-R example is `~C15240,15240` (p. 21). Established. UD series only.
- **Setting query `~R`** answers `~Rdddddddd,ddd,dd,dddd,dddd<cr>` (body, increment, interval, x and y resolution); `~R1` and `~R2` read
  the Settings stored behind menu-strip buttons M1 and M2, and the manual's example returns `E202A000,010,02,1000,1000`, not the factory
  Setting (p. 24). Established.

## Commands

A command ends in a carriage return (pp. 6, 13, 21), except the single-character global resets `#`, `$` and `@`. Established.

| Command | Effect | Page |
|---|---|---|
| `RE` | reset to the factory defaults of the current command set; takes about 10 ms, flushes the command buffer, so a byte sent in that time is lost | 13 |
| `#`, `$` | global reset to the WACOM IV or the WACOM II-S command set's factory defaults, same 10 ms loss window; `#` is not on the SD series | 19 |
| `SP`, `ST` | stop and start transmitting; after `SP` the tablet sends nothing until `ST` or an `RQ` | 14, 15 |
| `RQ1`, `@` | send one coordinate pair whatever the mode and switch state, and enter remote request mode; `ST` cancels it | 13 |
| `SUd1d2` | suppressed mode: send only on a switch change in either direction or when the increment is exceeded; the pair sent is the last one that met the increment | 16 |
| `SR`, `SW`, `PO` | stream, switch-stream and point mode; stream needs increment 0 | 15, 16 |
| `ITd1d2` | transmit once per interval in 5 ms units; 0 is the maximum the line allows (about 136 packets per second at 9600 baud: 9600 / 70 bits) | 10 |
| `NRd1d2d3d4` | logical x and y resolution in lines per inch; physical resolution unchanged; maximum 1270 below ROM 1.2, 2540 from 1.2 | 11 |
| `OCd` | origin: 1 upper left, 0 lower left | 11 |
| `~*` | rewrite the current Setting (UD only); the long form adds increment, interval and x and y resolution | 21, 43 |
| `~W1`, `~W2` | store a Setting in the tablet's permanent memory M1 or M2 (UD only) | 24 |

Established for each row. The manual does not say whether `RE`, `~*` or `SP` produce any reply; no reply is **unknown**.

## Factory (power-up) settings

The manual's Appendix C lists them per tablet family. For the UD-Tablets (C.2, the family the UD-1212-R belongs to): suppressed mode
with increment 0, binary absolute output at the maximum transfer rate, 1270 lpi, upper-left origin, multi-device mode off, pressure
firm; `~R` after `#` answers `E203C000,000,02,1270,1270` (p. 50). The UD-II family (C.1) differs: suppressed with increment 2 and
`E202C100,000,02,1270,1270` after `#` (p. 49). The ArtPad (C.3) answers `E2018000,000,02,1270,1270` on power up and
`E203C000,000,00,1270,1270` after `#` (p. 51). Established as the appendix's factory defaults. That the UD power-up state equals them is
**inferred**: the appendix is headed "Factory (Power Up) default settings", but a footnote says defaults after a global command "may vary
slightly from the power up defaults" (p. 49). No sentence says a tablet starts sending without `ST`.

The Setting body's bit table (p. 47, bit 0 is the most significant): bits 0 to 1 command set (11 WACOM IV, 10 WACOM II-S, 01 MM 1201,
00 Bit Pad), 10 to 11 transfer mode, 12 output format (1 ASCII), 13 coordinates (1 relative), 14 to 15 transfer rate, 16 to 17
resolution (1270, 1000, 508 or 500 lpi only), 18 origin, 20 to 21 terminator (00 carriage return, 01 line feed, 10 and 11 both), 23
Plug and Play, 24 pressure, 26 multi-device mode, 27 tilt, 31 remote mode. Established. The manual contradicts itself on the terminator: the
UD factory listing says carriage return plus line feed (p. 50), but bits 20 to 21 of `E203C000` (and of `E202C000`) are 00, which
the table reads as carriage return only. Which a UD tablet sends is **unknown** until a reply at factory settings is captured.

## Binary packet, ROM 1.2 and later

Seven bytes (pp. 26, 30 to 32). Established. Bit 7 is set in byte 1 and clear in bytes 2 to 7.

| Byte | Bits 6 to 0 |
|---|---|
| 1 | proximity, pointer (1 stylus, 0 cursor), button flag, X15, X14 |
| 2 | X13 to X7 |
| 3 | X6 to X0 |
| 4 | B3 to B0 (switch number), P0, Y15, Y14 |
| 5 | Y13 to Y7 |
| 6 | Y6 to Y0 |
| 7 | Sp (sign), P6 to P1 |

Pressure is an 8-bit two's complement value (-128 to 127) with its low bit P0 in byte 4 bit 2; the no-pressure value is about -120.
Before ROM 1.2 there is no P0 and byte 7 holds P5 to P0 (p. 26). The button flag is set when the switch number is non-zero; switch
numbers 0 to 16 are tabulated (p. 32), and from ROM 1.3 a stylus reports 0 to 5. Which physical button gives which number is
**unknown**: the manual does not say.

## Linux `wacom_serial4`

What the Linux driver does, read in the source and not run on a tablet (**established** for what the driver does; nothing is established about a real tablet from it). It recognises UD-series by the `UD` characters of the `~#` answer and takes the ROM
version from the text after the last `V`. After `~#` it sends `~R` only if it has no resolution, and `~C` only if it has no maximum
coordinates; the `~C` answer is its x and y range. It then sends one setup string and never changes the line. For the default (UD)
model the string is `MU1`, `OC1`, `~M0`, `~M1`, `IT0`, `IN0`, `SR`, `ZF1`, `ST`, each ending in a carriage return. It parses seven-byte
packets by finding a first byte with bit 7 set, reads the x and y values as the manual's packet, and takes the button nibble as
`(byte4 & 0x78) >> 3`. The driver's comment says `\r$\r` makes a Digitizer II send ASCII and `\r#` undoes it.
