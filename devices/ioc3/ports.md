# IOC3 peripheral ports: serial receive timer, PS/2, one-wire address, parallel status

Bit meanings and layouts the [chip page](README.md) leaves out for the non-Ethernet ports. Ethernet is on
[ethernet.md](ethernet.md); which board enables which port is on [boards.md](boards.md). Labels follow
[AGENTS.md](../../AGENTS.md); **established** means read in the public IRIX 6.5.7 source (installed IOC3 header and the keyboard,
one-wire and serial drivers) or a published capture, and a driver is established, not a chip measurement.

## Serial receive timer

- **Clock and reload.** The header names the timer clock as 16000 Hz. IRIX loads one hundredth of that, 160, which is 10 ms. The
  reload field is the low 12 bits of the serial receive timer register; the running count reads back in bits 27:16.
  **Established** (header and driver).
- **Arming.** Bit 31 of the serial receive counter-index register arms the timer. The timer starts at the first received byte
  after arming, and an expiry raises the receive-timeout interrupt; the driver then drains the ring and re-arms. **Established**
  (driver order); the exact hardware restart rule is **unknown**, settled by the IOC3 specification or a
  bus trace of an idle line.
- **Zero hold time.** When a program asks the IRIX 6.5.7 serial driver for no input buffering (`SIOC_ITIMER` 0, as Smoke 5.0
  does on its deck port), the driver's receive-timeout routine (`ioc3_rx_timeout` in `sio_ioc3.c`) programs a threshold of one
  ring entry and a timer reload of 0. A ring entry holds four bytes, so a shorter reply reaches memory only through the timer
  or a drain command: a model has to drain promptly with a reload of 0, not treat the timer as off. **Established** for what
  the driver writes; what the chip does with a zero reload is **unknown** (the IOC3 specification would settle it).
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
  ports after three characters, bits 23:22), then sets the timeout-enable bit of each port it finds. A stuck port is freed by
  pulling the clock low for 1.6 ms. **Established** (driver). Bits 20 and 21 hold the keyboard or mouse clock low after one received
  character and bits 22 and 23 after three (`KM_CSR_FORMAT`; the one-character pair is **inferred** from the header names). What two clamps on one port do is **unknown**, settled by the IOC3 specification.
- **Behaviour the Linux serio driver relies on** (`drivers/input/serio/ioc3kbd.c`, Linux `db2ddb87143519e20a95aa36c60b36107b736a58`; established). The controller is a bit-level line engine, not an 8042. It waits for the port's
  write-pending bit to clear before each transmit write; its only initialisation write to the control register sets the keyboard and mouse hold-clock-low-after-three-characters bits, which arms receive; on the one
  shared keyboard and mouse interrupt (status bit 22) it reads both receive registers and dispatches whichever carries valid flags, oldest first; and a read of a receive register drains it: the accumulated
  bytes, their valid and error flags and the fourth-byte overflow flag clear and any clock clamp is released, so the next characters accumulate from empty. Linux assigns the timeout status to bits 16 and 17 and the
  separate timeout interrupt enables to bits 18 and 19 (`KM_CSR_K_TO_EN`, `KM_CSR_M_TO_EN`; header lines 289 to 298) and says a timeout plus its enable can assert the shared source; enable readback, status
  write handling and reset value are not established. The control register also holds an emulation-mode bit and a mode that runs the clock eight times faster, and two pairs of bits that hold the clock low after one or
  three received characters. A PS/2 character is 11 bits, 0.66 to 1.1 ms at a 10 to 16.7 kHz clock, which is the pace a clamped device resumes at after the read that empties the holding; whether the data-available
  line is per character or a level over the holding, and the chip's own resume gap, are unknown (a trace of the gap between a receive read and the next interrupt on a physical IOC3 would settle them).
- **The pending bits are a transmit-busy flag (established).** The register header comments bits 0 and 1 as the keyboard or mouse port "xmitting or resetting", and IRIX's own diagnostic print calls them "write pending". The bit reads set from the data write until the frame has gone out, and while the port is being reset. IRIX's wait routine polls it up to 250 times at 50 microseconds (12.5 ms) and then goes on to write anyway; Linux's driver gives up with a timeout error and does not write. A frame lasts about a millisecond, so neither wait expires in normal use.
- **A transmit write while the pending bit is set (inferred; only the chip can settle it).** No held source or driver depends on the result: IRIX and Linux disagree on what to do after the wait, and neither expects the write to be accepted. Best reading: the header calls the bit a transmitter-busy flag, so a write during it is not a new frame; a model may drop it, and a model that instead overwrites the pending byte would also satisfy every driver. Rated inferred, not a hardware fact.
- **Four-byte wheel packets (inferred).** The receive register has three slots and the fourth character sets the overflow flag if it arrives before a read (header: "4th char recvd before this read"). With the third-character clamp that IRIX attach sets (bits 22 and 23 of `0x9c`, "pull clock low after three characters"), the device is held after the third character until a read of the receive register drains the slots and releases the clamp; the fourth character then arrives into an empty register, so no overflow occurs and the packet is delivered as three characters, then one. IRIX does not meet this case in practice: the kernel's mouse set-up sends only default, resolution and status commands and the stand-alone driver adds one sample-rate command (40 a second), so neither sends the three-rate sequence that switches a wheel mouse to four-byte reports (established, from the absence of that sequence in both drivers). Linux hands each character to its generic mouse layer one at a time, so a wheel mouse works the same way. With no clamp set, a fourth character before a read would set the overflow flag and the oldest three would stay in the slots (inferred from the header comment).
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
   reads `0x91`. **Established** (source, established).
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

Commands the drivers use on this part (established, Linux and OpenBSD): Search ROM `0xf0`; Match ROM `0x55` (OpenBSD `owmac` always uses it); Skip ROM `0xcc` (Linux, with one
part on the bus); plain Read Memory `0xf0`; Read Data with CRC `0xc3` (Linux); and Read Status `0xaa` at address `0x0001`, four redirection bytes (OpenBSD). Per the published part
specification plain `0xf0` carries a leading CRC-8 and a final CRC only at the end of memory, while `0xc3` appends a CRC-8 per 32-byte page (established, Maxim/Dallas). The CRC-8 is the
Dallas polynomial x^8+x^5+x^4+1 (reflected `0x8c`), seed 0, not inverted; the leading CRC over `{0xf0, 0, 0}` is `0x8d`. Family `0x91` is the custom-bit (`0x80`) variant of the DS2501 type `0x11`
(512 bit); Dallas UniqueWare parts are `0x91` (DS2501-UNW) and `0x89` (DS2502-UNW). Linux sizes `0x91` at 64 bytes against 128 for a DS2502 and reads `0x09`, `0x89` and `0x91` through one page-read
routine (established). Page zero: Linux reads 16 bytes and checks 13; OpenBSD reads 32 and uses bytes 0 and 5 to 10. With no one-wire part OpenBSD sets the MAC to `ff:ff:ff:ff:ff:ff`; with
a board-identity part and no table entry it prints "unknown flavour" and returns without attaching. Survey of the 31 published Origin 200 captures: they cover 40 controllers or buses and exactly one
Ethernet-address part (family `0x91`) sits on each, 40 of 40; a board-identity part (families `0x0b` or `0x0f`, read by `owserial`) is never seen (established).

Further facts on the same part (established from the drivers, part specification where stated):

- OpenBSD's `owmac` selects the part by Match ROM with the eight identity bytes it found, never Skip ROM, so a Match ROM carrying a different 64-bit value must leave the part unselected; its match test needs
  the custom-family flag, family byte `0x91` (or plain `0x09`) and the top twelve serial bits `0x5e7`. The remaining 36 serial bits are constrained by neither driver.
- Page zero by byte index (the 32-byte page, not the 14-byte IRIX read above, which has the leading CRC-8 in front): byte 0 is `0x0a`, which Linux and OpenBSD both require; bytes 1 to 4 are unconstrained; bytes 5 to 10 hold
  the station address reversed (the first octet reported is byte 10); bytes 11 and 12 hold the inverted CRC-16 low byte first, so a CRC-16 over bytes 0 to 12 leaves residue `0xb001`; bytes 13 to 31 are unconstrained.
  Only Linux checks the CRC-16 (it asks for 16 bytes and examines 13); OpenBSD reads 32 and uses bytes 0 and 5 to 10.
- Read Status (`0xaa`) at address `0x0001` answers with a redirection table. The part's status field is eight bytes: a write-protect byte at `0x0000`, one page-redirection byte for each of the four pages at `0x0001` to
  `0x0004`, two reserved bytes, a factory-programmed `0x00` at `0x0007`, then a CRC-8 over the bytes read. This is an add-only part, so unprogrammed memory is all ones and a redirection byte of `0xff` means the page is not redirected.
  OpenBSD's `owmac_read_redirect` reads the four bytes at `0x0001` and passes them through `owmem_redirect` only as a validity gate: the loop stops with success at the first `0xff` entry and fails after the
  page count or on a pointer outside the table; the address actually read is recomputed from the page number.
- OpenBSD's `0xf0` read discards one byte after the two address bytes, commenting it as a CRC it does not verify; IRIX requires that byte to be `0x8d` and then reads thirteen data bytes. The IP35 base I/O PROM's
  Ethernet-address diagnostic (`0xc0000000130bfbac` in PROM 6.210) is the same reader; it takes the mapped IOC3 base plus `0x30` and `0x34`, accepts several family codes, uses the `0xf0 00 00` packet and CRC checks for the
  custom `0x91` branch and returns status `0x7f` on failure. It does not show that a part is fitted on an Origin 300: its production Ethernet address comes from the IO8 board-information area through L1.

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

## Parallel port register file and transfer sequence

Established from the IRIX parallel driver and public Linux and NetBSD PC parallel-port drivers; the part behind the registers is described above. The IRIX-only evidence rests on vendor
objects, and neither Linux nor OpenBSD drives the IOC3 parallel port.

| IRIX offset | Register | Bits |
|---|---|---|
| `0x20150` | data | the eight data lines; in compatibility modes also where the IEEE-1284 extensibility request is placed during negotiation; the FIFO path in ECP mode |
| `0x20152` | control (PC layout) | bit 0 nStrobe, 1 nAutoFeed, 2 nInit, 3 nSelectIn, 5 direction (set reads from the peripheral) |
| `0x20158` | FIFO, or configuration A in configuration mode | |
| `0x20159` | configuration B | |
| `0x2015a` | extended control (ECR) | bit 0 FIFO empty, bit 1 FIFO full, bit 2 service interrupt control, bit 3 DMA enable, bit 4 nFault interrupt control, bits 7:5 mode; reads `0x01` with the FIFO empty (**inferred**: the PC-standard layout and Linux's presence check, which wants low bits `01`). Its reset value is **unknown**, like every other SuperIO register's (the chip page's reset section) |

- **Modes (ECR bits 7:5, standard ECP encoding).** `000` SPP, `001` PS/2, `010` compatibility FIFO (value `0x40`, the IRIX driver's default), `011` ECP (`0x60`), `100` EPP, `101` vendor, `110` test
  (`0xc0`), `111` configuration (Linux `parport_pc.c`). The IRIX driver reaches ECP only after IEEE-1284 negotiation (extensibility request on the data register, nAutoFeed, nSelectIn and nStrobe
  driven, Select, paper error and nAck watched) and falls back to compatibility FIFO when the peripheral does not confirm. The shipping driver is output-only. IOC3 support for EPP or the vendor mode is
  not established.
- **Test mode and probes (Linux `parport_pc.c` revision `db2ddb87143519e20a95aa36c60b36107b736a58`, lines 1489 to 1703; NetBSD `atppc.c`).** The ECR presence check wants low bits `01`; the FIFO depth probe writes
  in test mode until ECR bit 1 sets (with a 1024-write software guard, not a hardware depth), and the threshold probes set and clear bit 2 and expect the part to set it when the FIFO reaches a service threshold,
  so bit 2 is not passive storage. Linux enters mode `000` before filling and after testing to flush the FIFO, uses `001` before the reverse-direction test (control bit 5 set) and passes through `001`
  when moving between modes numbered 2 or higher; in configuration mode it reads configuration A bits 6:4 to get the peripheral word size (0, 1, 2 mean 16, 8, 32 bits). The IOC3's FIFO depth, thresholds and whether
  the DMA-state-machine reset also clears the SuperIO FIFO are unknown; TI SLLS222A p. 40 gives the TL16PIR552 a 16-byte parallel FIFO.
- **Double-buffered DMA (IRIX).** Software loads context A's address and count at `0x80` to `0x88`, arms it (bit 30), marks it last (bit 31) only if the chain ends there, loads context B at `0x90` to `0x98`
  for a second descriptor and refills whichever context just drained. It sets direction and engine enable in `0x8c`, sets ECR bit 3, and enables the four parallel interrupt sources (pass-through bit 18, contexts A
  and B bits 19 and 20, PCI error bit 21). Each context raises its own completion bit; the driver acknowledges by writing it back, subtracts the context's byte count from the residual, and clears
  that context's mask bit for the final descriptor.
- **Completion and error.** The context carrying the last flag draining asserts terminal count and raises the pass-through interrupt: the driver quiets the service condition in the ECR first, acknowledges bit 18,
  pulses `0x8c` bit 30 high then low to reset the state machine, and polls the chip-control arbiter diagnostic fields until the parallel master is idle. A PCI error raises bit 21 instead: the driver disables DMA, reads the busy flags to find the
  active context, takes the residual from that context's count register and resets. Bit 18 follows its sub-block (level) while bits 19 and 20 latch.
- **ECR bits 2 and 4.** On the TL16PIR552 bit 2 set disables DMA and every service interrupt, the part sets it itself at terminal count, and bit 4 clear enables the falling-FAULT interrupt in ECP mode ([tl16pir552](../tl16pir552/README.md#interrupts-and-dma), **established** for the part). IRIX holds both set while idle and clears bit 2 to arm DMA. For a board with another part it is **inferred**. Unknown: which IOC3 event stands for the part's terminal count; a register trace of a DMA transfer on hardware would settle it.

