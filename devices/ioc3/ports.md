# IOC3 peripheral ports: serial receive timer, PS/2, one-wire address, parallel status

Bit meanings and layouts the [chip page](README.md) leaves out for the non-Ethernet ports. Ethernet is on
[ethernet.md](ethernet.md); which board enables which port is on [boards.md](boards.md). Labels follow
[AGENTS.md](../../AGENTS.md); **established** means read in the public IRIX 6.5.7 source (installed IOC3 header and the keyboard,
one-wire and serial drivers) or a published capture, and a driver is a software expectation, not a chip measurement.

## Serial receive timer

- **Clock and reload.** The header names the timer clock as 16000 Hz. IRIX loads one hundredth of that, 160, which is 10 ms. The
  reload field is the low 12 bits of the serial receive timer register; the running count reads back in bits 27:16.
  **Established** (header and driver).
- **Arming.** Bit 31 of the serial receive counter-index register arms the timer. The timer starts at the first received byte
  after arming, and an expiry raises the receive-timeout interrupt; the driver then drains the ring and re-arms. **Established**
  as software expectation (driver order); the exact hardware restart rule is **unknown**, settled by the IOC3 specification or a
  bus trace of an idle line.
- **Ethernet receive timer.** Same idea, different register; its tick is **unknown**, see [ethernet.md](ethernet.md).

## PS/2 keyboard and mouse

Bit tables are the words `KM_CSR_FORMAT` (offset `0x9c`) and `KM_RD_FORMAT` (offsets `0xa0` to `0xa4`) in
[registers-extra.md](registers-extra.md). In prose:

- **Writing a byte.** Put the byte in bits 7:0 of `0xa8` (keyboard) or `0xac` (mouse), then poll bit 0 (keyboard) or bit 1
  (mouse) of the control register until it clears. A set bit means a write is still pending. **Established** (driver).
- **Reading.** A read register holds up to three received bytes. The oldest is in bits 23:16, then 15:8, then 7:0; bits 31:29
  say which of the three slots are valid, bits 26:24 flag a framing error per slot, bit 27 says the line carries a mouse
  byte and bit 28 an overflow. **Established** (header, driver); the public Linux keyboard driver at db2ddb871435 agrees on the
  slot order and flags.
- **Control.** Bits 5:4 and 9:8 read the data and clock lines, bits 7:6 and 11:10 pull them low, bits 15:14 report idle,
  bits 17:16 a timeout, bits 19:18 enable that timeout and bits 23:20 clamp the lines. IRIX attach writes `0xc00000` (clamp both
  ports with the third setting, bits 23:22), then sets the timeout-enable bit of each port it finds. A stuck port is freed by
  pulling the clock low for 1.6 ms. **Established** (driver). The meaning of the three clamp settings beyond that is
  **unknown**, settled by the IOC3 specification.
- **Boards with no external PS/2 ports.** The Origin 300 IO-8 board's IOC3 has no PS/2 connector (Linux's fall-through population for
  that identity enables Ethernet and PS/2 only, and the board has no external ports; inferred). Whether the keyboard and mouse register
  bank still decodes on such a board is **unknown** from a held source; a read of `0x9c` on a real IO-8 would settle it. Also unknown on
  those boards: the floating-pin levels and pulls on the data and clock lines, write-pending timing, timeout generation, and any
  revision-specific reset or status behaviour. No drive or clamp setting is known to produce a self-test or loopback event on an unwired port.
- **Reset values** of `0x9c` and `0xa0` to `0xac` are **unknown**: no driver reads them before writing, and a read taken after
  firmware has run is not a reset value.

## One-wire station address

The Ethernet address of an Origin 200 sits in a Dallas one-wire part on the IOC3's one-wire bus. The bit-level bus protocol
is on the chip page; the part's memory layout is this.

1. Reset the bus and select the part. IRIX accepts family codes `0x09`, `0x89` and `0x91` for the address part, and skips code
   `0x0b`. A programmable family (`0x08`, `0x06`, `0x04`, `0x0a`, `0x0c`) is also accepted. Published OpenBSD captures of 31
   Origin 200 machines print the part as family `0x11` with a serial number starting `5e7`; with the custom bit the family
   reads `0x91`. **Established** (source, observed).
2. Send command `0xf0` followed by two zero address bytes, then read 14 bytes.
3. Layout of the 14 bytes, **established** (source):

| byte | content |
|---|---|
| 0 | CRC-8 of the three command bytes; the value is `0x8d`, which software checks |
| 1 | constant `0x0a` that software does not interpret; no source explains it (it may be a length of the data that follows, but nothing says so) |
| 2 to 5 | four bytes assigned by the part's maker; read and ignored |
| 6 to 11 | the Ethernet address, least significant octet first: address octet *i* is byte `11 - i` |
| 12, 13 | CRC-16 over bytes 1 to 13, low byte first |

The CRC-16 is the reflected `0xA001` polynomial with initial value 0, stored complemented, so running it over bytes 1 to 13 leaves
the residue `0xb001`. Both checks were recomputed for this page. **Established** (source; arithmetic checked).

Commands the drivers use on this part (software expectation, Linux and OpenBSD): Search ROM `0xf0`; Match ROM `0x55` (OpenBSD `owmac` always uses it); Skip ROM `0xcc` (Linux, with one
part on the bus); plain Read Memory `0xf0`; Read Data with CRC `0xc3` (Linux); and Read Status `0xaa` at address `0x0001`, four redirection bytes (OpenBSD). Per the published part
specification plain `0xf0` carries a leading CRC-8 and a final CRC only at the end of memory, while `0xc3` appends a CRC-8 per 32-byte page (established, Maxim/Dallas). The CRC-8 is the
Dallas polynomial x^8+x^5+x^4+1 (reflected `0x8c`), seed 0, not inverted; the leading CRC over `{0xf0, 0, 0}` is `0x8d`. Family `0x91` is the custom-bit (`0x80`) variant of the DS2501 type `0x11`
(512 bit); Dallas UniqueWare parts are `0x91` (DS2501-UNW) and `0x89` (DS2502-UNW). Linux sizes `0x91` at 64 bytes against 128 for a DS2502 and reads `0x09`, `0x89` and `0x91` through one page-read
routine (software expectation). Page zero: Linux reads 16 bytes and checks 13; OpenBSD reads 32 and uses bytes 0 and 5 to 10. With no one-wire part OpenBSD sets the MAC to `ff:ff:ff:ff:ff:ff`; with
a board-identity part and no table entry it prints "unknown flavour" and returns without attaching. Survey of the 31 published Origin 200 captures: they cover 40 controllers or buses and exactly one
Ethernet-address part (family `0x91`) sits on each, 40 of 40; a board-identity part (families `0x0b` or `0x0f`, read by `owserial`) is never seen (observed).

Whether any other board carries a one-wire part with a different layout is covered on the chip page's board and identity-part
tables; no layout other than the Ethernet-address one is read here. **Unknown:** the layout of an identity-only part, settled by
a read of one on hardware.

## Parallel port status values

Registers sit in the IOC3's SuperIO window: data `0x20150`, status `0x20151`, control `0x20152`, extended control `0x2015a` (IRIX
offsets; Linux's header uses the same bytes exclusive-or 3). **Established** (header, Linux).

The part behind them is a TL16PIR552 ([tl16pir552/README.md](../tl16pir552/README.md)). Its device status register (published
TI datasheet SLLS222A, table 16, **established** for that part) is:

| bit | meaning |
|---|---|
| 7 | inverse of the BUSY input |
| 6 | ACK input |
| 5 | PERROR input |
| 4 | SELECT input |
| 3 | FAULT input (active low line) |
| 2 | print interrupt indicator: cleared by a rising ACK, set by a read of the register |
| 1 | reserved |
| 0 | time-out (EPP) |

- A ready printer (not busy, acknowledging, no paper error, selected, no fault) reads `0xd8`, which is the value OpenBSD's
  parallel driver treats as ready. **Established** (published driver, datasheet).
- A bare connector with every input pulled high reads `0x78`. **Inferred**: it follows from the table only if the board pulls
  every input high, and the pull direction on a real IOC3 board is **unknown**, settled by a read on hardware.
- Which status bits the IRIX parallel driver tests is **unknown** here (not traced for this page); Linux registers no parallel
  child for the IOC3 on any board.
