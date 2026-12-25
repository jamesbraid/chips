# Z85C30 serial communications controller

The Zilog Z85C30 is a two-channel serial controller (an SCC: two independent full-duplex channels, A and B, each with its own baud
rate generator). The Indigo has HPC1 windows for three of them (the R3000 board's PROM touches the third; the R4000 board is inferred to fit two, see Board wiring); this page is the chip, [the IP20 serial page](../../platforms/ip20/serial.md)
is how the Indigo wires and drives them. The register map, bit fields and grades are in [`registers.toml`](registers.toml); the generated
reference is `registers.md`. Names askers use: Z85C30, Z8530, 85C30, ESCC, SCC, "duart" or `zduart` (the IRIX driver and diagnostic
name), `zs` (the NetBSD name), the Indigo, Indy and Indigo2 serial controller, the console, keyboard and mouse UART.

Labels follow [AGENTS.md](../../AGENTS.md): **established**, **inferred**, **unknown**. Nothing was measured on a board.

## Short answers (SCC on the Indigo, Indy and Indigo2)

- **Baud-rate input on IP22 and IP24: RTxC, not PCLK (established for the shipped programs; which board net feeds RTxC is unknown).** 3.672 MHz, divided by 16 or 32 per the formula below; WR14 bit 1 (generator source from PCLK) is never set. See [the Indy and Indigo2 section](#indy-and-indigo2-ip22-and-ip24).
- **Registers and byte lanes.** Indigo: HPC1 window `+0xd00`, `+0xd10`, `+0xd20` (channel B control byte `+3`, B data `+7`, A control `+0xb`, A data `+0xf` in each block; [HPC1 page](../hpc1/README.md#serial-windows-keyboard-and-mouse-clock)). Indy and Indigo2: one chip at physical `0x1fbd9830` with the same four byte offsets.
- **Interrupts.** Indigo: all serial blocks OR into INT2 local 0 bit 5 ([interrupt map](../../platforms/ip20/interrupts.md)). The keyboard is channel A and the mouse channel B of the first block ([keyboard and mouse](../../platforms/ip20/keyboard-mouse.md)).

## Sources

- **Zilog, Z80C30/Z85C30 CMOS SCC Serial Communications Controller Product Specification, PS011708-0115 (2015)**, held in the Library.
  Cited by figure: the write register bit figures 15 to 18 (pages 34 to 37), the read register figures 19 and 20 (pages 39 and 40), the
  programming text on page 32, the baud rate generator text (page 26). The specification has no table of register values after reset
  and does not say which read register returns write register 7 prime; the two manuals below cover both.
- **Zilog, SCC/ESCC User's Manual (1992 edition, 324 pages)** and **Zilog, Z8030/Z8530 SCC Technical Manual, 00-2057-03 (September 1986)**: public copies from
  the bitsavers mirror at Stuttgart (`components/zilog/_dataBooks/`), SHA-256 `200c9309...6eb42` and `82401324...0b33a`; not held in the Library. Cited by
  section and printed page: the 1992 manual's reset-value table (Table 2-7, p. 2-15), register enhancements (2.3.5 and 2.3.6), test functions (2.6, p. 2-39),
  baud rate generator and WR14 text (Chapter 5, write register 14); the 1986 manual's reset figure (3-8, p. 3-9). Both describe the NMOS Z8530, the CMOS
  Z85C30 and, in the 1992 manual, the ESCC family, so they are family descriptions; which part the Indigo boards carry is unknown (below).
- **IRIX 6.5 Indigo serial driver object** (`zduart.o` in the IP20 serial archive) and the **Indigo PROM 4.0.5D** (070-8116-004; the
  4.0.5G image 070-8116-005 carries the same initialisation sequence at shifted addresses, checked for the sequences cited here).
- **NetBSD sgimips `zs.c`** (public driver) for the channel layout and the clock constant.

## Access scheme (established)

Each channel has a control port and a data port; there is no address line for the other registers. The programming text (page 32): a
register other than 0 is written by two control-port writes (the register number in the low three bits of write register 0, then the
value) and read by one write (the number) and one read of the control port; the pointer clears after that second access, so the next
control-port access is to register 0 again. A register number above 7 is written as it stands into write register 0 by every Indigo program: 8 to 15 is the point-high command code in bits 5:3 plus the low three bits, so it is that command (figure 15). The programming text also says all registers, the data registers included, can be reached this way, so a control-port write to register 8 is a transmit-buffer write. **Established**, and the PROM's early console relies on it (`0xbfc0270c`). Data bytes otherwise go straight to the data port.

Registers 2 (interrupt vector) and 9 (master interrupt control and reset) are shared by both channels and are reached through either
channel's control port. Read register 3 (interrupt pending) is channel A's only (figure 19), and IRIX's interrupt handler reads it through channel A's control port
(the odd port of the pair), then serves the channel B and channel A causes from the bits it returns. Established (`du_handle_intr`).

## Bus ports on the Indigo (established)

The four bus ports are single bytes in the least significant lane of four consecutive 4-byte words, in the order channel B control, channel B
data, channel A control, channel A data, so a big-endian CPU addresses a chip's block at offsets 3, 7, 0xb and 0xf. Every shipped access is a
byte load or store (`lbu`/`sb` through the port pointers). The QEMU model, the Rust `z85c30` device described in `docs/system/mips/sgi/hardware/z85c30.rst` on the
`sgi-origami` branch of the QEMU repository, decodes a 16-byte block as the four ports of the list above: it answers only byte lane 3 of each 4-byte
slot (address bits 1:0 equal to 3), takes channel A from address bit 3 (B at the low addresses) and data against control from address bit 2. Anything else in the block reads zero and
drops a write with a one-time log (inferred; what the board does for the other three lanes is unknown; would be settled by a bus read of those lanes on a board). Which address bits the board
wires to the chip's A/B and D/C pins is read from the order of the ports, not from a schematic (inferred).

## Indy and Indigo2 (IP22 and IP24)

The same SCC sits at physical `0x1fbd9830` on the IOC behind HPC3: channel B control at `+3`, B data `+7`, A control `+0xb`, A data `+0xf`, each a
byte in the least significant lane (Linux `struct sgioc_uart_regs`, with `CHANNEL_B` 0 and `CHANNEL_A` 1; IRIX `zduart.o` `.data+0x90` and `+0x114` hold
`0xbfbd9833`, `0xbfbd9837`, `0xbfbd983b`, `0xbfbd983f`; PROM 5.3 Rev E `0xbfc23b94`..`0xbfc23ba0`; established).

**Baud generator input: 3.672 MHz (established).** IRIX and the PROM compute the time constant as `(3672000 + 16 x baud) / (32 x baud) - 2` with the
x16 clock (WR4 `0x44` in the PROM): the literal `0x3807c0` is at `zduart.o` `mips_du_config` `0x40b8`..`0x40d8` (6.5.22 IP22 `sduart.a`) and in PROM 5.3 Rev E
`0xbfc242b0`..`0xbfc242f0`; 9600 baud is time constant 10 (WR12), actual 9562.5. Both write WR11 `0x50` (receive and transmit clocks from the generator),
WR12/WR13 time constant, then WR14 `0x01` (generator enabled, source bit clear; `zduart.o` `0x42f8`..`0x431c`, PROM `0xbfc03f6c`..`0xbfc03f88`). The PROM's early
console routine (`0xbfc03e00`..`0xbfc03fec`) writes `9 <- 0xc0`, `4 <- 0x44`, `3 <- 0xc0`, `5 <- 0xe2`, `11 <- 0x50`, `12 <- 0x0a`, `13 <- 0`, `14 <- 1`, `3 <- 0xc1`,
`5 <- 0xea` and never writes 0 to WR14; IRIX writes WR14 `0` before the time constant (`zduart.o` `0x406c`..`0x4080`). Linux
`ip22zilog.c` (`ZS_CLOCK 3672000`, divisor 16, `R14 = BRENAB`) and NetBSD `sgimips/dev/zs.c` (`PCLK 3672000`, "PCLK pin input clock rate") agree. The
frequency is therefore established: what every program assumes. Which pin carries it: every shipped write leaves WR14 bit 1 clear and WR11 bit 7 clear, and the
held data sheet text does not fix the polarity, but the 1992 user's manual does (WR14 bit 1 text, Chapter 5; baud rate generator chapter): clear selects the
RTxC pin (or the crystal oscillator, per WR11 bit 7), set selects PCLK, and hardware reset sets it clear. Established for the Z85X30 family. The public NetBSD `sys/dev/ic/z8530reg.h`
names that bit "BRG clock taken from PCLK" when set and "from RTxC* pin or xtal osc" when clear (WR11 bit 7 chooses between a crystal and a TTL oscillator on RTxC), and
Linux `drivers/net/hamradio/scc.c` sets the same bit with the comment "BRG source = PCLK". By those names the shipped code selects the **RTxC pin, with a TTL
oscillator** (WR11 bit 7 clear) as the generator input, so the 3.672 MHz arrives on RTxC and not on PCLK. The IRIX serial driver's own header names the same WR14 mask "PCLK as baud rate generator source" and the driver never sets it, which agrees: that the shipped IRIX and PROM code select RTxC is **established** (the manual's polarity and the observed writes, which never set bit 1) (the same driver serves the Indigo, Indy and Indigo2; which board net feeds RTxC is a schematic matter, not held). The public driver names also agree,
and NetBSD `sgimips/dev/zs.c` calls 3.672 MHz "PCLK" while programming the bit clear, so that label disagrees with the bit's own name. A model that takes the frequency
is unaffected. Nothing was measured. Re-read: PROM 5.3 Rev E `0xbfc03f6c` to `0xbfc03f88` (WR14 `1`) and `0xbfc242b0` to `0xbfc242f0`
(time constant from `0x3807c0` = 3672000).

IRIX `du_init` also stores `0x30` ORed into its shadow of the IOC write register (`0x1fbd9878`) before touching the chip (`zduart.o` `0x92c`..`0x93c`); Linux
names bits 5 and 4 there "UART mode, 1 = PC, 0 = Mac" for the two ports (`SGIOC_WRITE_U0AMODE`, `U1AMODE`; established for the store, the meaning is
*established* from the Linux name). The interrupt line is mappable interrupt 0 bit 5 of INT3, on
[the INT2 page](../int2/README.md#serial-controller-interrupt-on-the-indy-and-indigo2-ip22-ip24).

## WR14: local loopback and auto echo (Indy, Indigo2 and Indigo)

Ratings here use six levels (established, inferred, unknown); *established*,
*inferred* and *unknown* mean what [AGENTS.md](../../AGENTS.md) says. Page numbers are printed pages of the Zilog specification. A Windows NT
serial driver is reported to run a loopback test when it loads; that was not examined here.

**Bit layout (Figure 18, page 37; established).** Write register 14 is reached by pointer 14 and is write-only here (the extended-read feature is
named on page 2, but the held text does not say which read register returns it: unknown; would be settled by reading each read register on a chip with extended read on).

| Bit | Function |
|---|---|
| D0 | baud rate generator enable |
| D1 | baud rate generator source (RTxC pin or PCLK; see above for the shipped value) |
| D2 | DTR/REQ pin function |
| D3 | auto echo |
| D4 | local loopback |
| D7:D5 | DPLL command: `000` null, `001` enter search mode, `010` reset missing clock, `011` disable DPLL, `100` set source = baud rate generator, `101` set source = RTxC, `110` set FM mode, `111` set NRZI mode |

WR10 bit 1 ("loop mode") is the SDLC loop feature and is unrelated.

**Auto echo (page 28).**
- Everything received is echoed on TxD; the data stream is not decoded first, so NRZI and FM streams repeat with no added delay. Works in asynchronous,
  synchronous and SDLC modes. Established.
- CTS is ignored as a transmitter enable; CTS transitions can still interrupt if enabled. Established.
- The transmitter is bypassed, and the programmer must disable transmit interrupts and WAIT/REQUEST on transmit. Established. What RR0's transmit-buffer-empty
  bit reads, and what a write to the transmit buffer does, while the bit is set: unknown (the text is silent); would be settled by a bare-metal test on a real chip. The 1992 user's manual (2.6.2 and WR14 bit 3 text) adds
  that the transmitter output connects to nothing, so transmitted data is never seen inside or outside the SCC in this mode, and that RxD feeds both TxD and the receiver
  (established for the Z85X30 family).
- Whether the receiver still delivers characters to the CPU: inferred yes (the text says it "echoes everything it receives" and bypasses only the transmitter).

**Local loopback (page 28).**
- The internal transmit data is tied to the internal receive data. The held text says RxD is ignored except to be echoed out through TxD, with one sentence garbled
  ("TxD or RxD is similar to Auto Echo Mode"). The 1992 user's manual (2.6.1 and the WR14 bit 4 text) says the opposite on that point: the transmitter's output is routed
  to the receiver and the TxD pin stays connected to the transmitter, and the DPLL input stays on RxD (so no DPLL in this mode). The manual's wording covers the
  whole family and is stated twice, so TxD carries the transmitted data (established for the family; the product specification's wording disagrees and which text
  is right for the 85C30 die is unresolved).
- What TxD drives when nothing is connected to RxD: the transmitted data, per the manual (a transmitter that is not enabled sends continuous ones, WR5 bit 3 text). WR7 prime bit 3
  ("force TxD high", page 36, 85C30 only; the manual's ESCC layout of that register has no such bit) and how it interacts with loopback: unknown; would be settled by a bare-metal test.
- CTS and DCD are ignored as transmit and receive enables (auto enables); transitions on them can still interrupt. Established.
- Works in asynchronous, synchronous and SDLC modes with NRZ, NRZI or FM coding. Established.
- The transmitter is not described as bypassed, so transmit-buffer-empty, transmit interrupts and all-sent behave as in normal operation: **inferred**.
  The Indigo diagnostic below is consistent with that (established).
- Whether the transmit enable (WR5 bit 3), receive enable (WR3 bit 0) and a running baud rate generator are still required: the text does not say
  (unknown); would be settled by a bare-metal test on a real chip. Every program found sets all three.

**Both bits set.** The product specification does not describe it. The 1992 user's manual does (2.6.2): auto echo is selected, and both CTS and DCD are ignored as auto enables;
it is "not a normal operating mode". Established for the family.

**Reset state of D3 and D4:** both clear, established for the family: the 1992 manual's WR14 bit 3 and bit 4 text says a channel or hardware reset clears them, Table 2-7 agrees
for bit 3 and for bit 4 on a channel reset, and the 1986 manual's figure 3-8 prints 0 for both. Only the 1992 table's hardware-reset cell for bit 4 prints 1, which contradicts
its own text and channel-reset column. Unknown: whether that cell is a misprint; would be settled by a third source or a read of a chip right after hardware reset.

Unknown: the loopback and echo points still marked unknown above (the manuals are silent on them); would be settled by a bare-metal test on a real chip.

**What an emulator has to provide.** Local loopback (WR14 bit 4) is the only mode a held program sets: the `ide.IP20` diagnostic below, in asynchronous mode. No held program sets auto echo (WR14 bit 3), so an
emulator that leaves it out breaks no software found here (the search above covers IRIX 6.5.22 IP22 `zduart.o`, the stock PROMs and `ide.IP20`; not the IP28 PROM or user programs). The QEMU model implements local loopback in asynchronous mode only and leaves
auto echo out, which matches that use; the echo rules above are the chip's, kept for a model that wants the whole part.

### Who uses it

Searched for pointer-14 stores (`li 14` and the control-port byte store that follows) and for every WR14 value written, then read each hit.

- **IRIX 6.5.22 IP22 `zduart.o` (the Indy and Indigo2 serial driver): no user.** Every control-port byte store in the object was listed. Pointer 14 is
  written at `0x4070` (value `0` at `0x4080`), `0x42f8` (value `1` at `0x431c`), `0x487c` (`0` at `0x4890`) and `0x4920` (`1` at `0x4938`); the other
  `li 14` hits are a message-type compare in the output routines and the read of RR14 in `du_init` (`0xb9c`). No WR14 value has bit 3 or 4 set.
- **Stock PROMs: no user.** Each image has exactly three control-port stores of pointer 14 in the whole image: IP22 5.3 Rev E `0xbfc03f70`
  (early console, followed by WR14 `1` at `0xbfc03f88`), `0xbfc2493c` (followed by `0`, `0xbfc24948`) and `0xbfc2499c` (followed by `1`, `0xbfc249ac`);
  IP24 5.3 Rev B10 `0xbfc03b50` (early console, `1` at `0xbfc03b68`), `0xbfc2061c` (`0`) and `0xbfc2067c` (`1`). The other `li 14` hits in Rev E are
  vector-install calls, message-type compares and two stores to other devices (a data array and a peripheral-bus device). Both images'
  SCC accesses go through the port pointers stored at `0xbfc23b94` (Rev E) and `0xbfc1f874` (Rev B10); no reader of those slots other than the routines
  above was found by its RAM offsets. The PROM's `DUART` string is an entry in a bus-error source name table, not a test.
- **A stand-alone IP22 diagnostic and IP22 field diagnostics: not held**, so no answer for them. The field diagnostic directories in the held IRIX 6.5 roots were
  listed only (graphics and bridge programs), not read.
- **Search control.** The same method finds the known baud-rate-generator write (WR14 `1`) in all three binaries above and, in `ide.IP20`, a write
  with bit 4 set, so a negative result is meaningful for what was searched. The 6.5.30 IP22 driver (not held), the IP28 PROM and IRIX user programs were not searched.

**One user, on the Indigo (IP20), the same SCC family:** the `ide.IP20` stand-alone diagnostic (ECOFF, text at `0xa8500000`) has a `duart` command
with `-i` (internal loopback) and `-e` (external loopback) for channels 0 to 5. The port set-up routine at `0xa85550f8` takes (port, baud, mode) and
computes the time constant with the same 3.672 MHz formula as the driver. For mode 1 (internal loopback) it writes, in order: WR9 `0x80` then `0x40`,
WR4 `0x44`, WR3 `0xc0`, WR5 `0x60` (WR4 `0x45` and WR5 `0x62` only in the Apple-compatibility mode 4), WR10 `0`, WR11 `0x50`, WR14 `0`, WR12 and WR13 (time constant), **WR14 `0x11`** (generator enabled, local loopback;
store at `0xa8555554`), WR3 `0xc1`, WR5 `0x68`, then reset external/status `0x10` and drains the receiver. Mode 2 (external) writes WR14 `0x01`
instead (store at `0xa855551c`). The test body (around `0xa85547a8` to `0xa8554ec0`) runs nine baud rates (38400, 19200, 9600, 7200, 4800, 2400, 1200, 300, 600)
by nine bytes (`ff 55 33 0f f0 cc aa 00 01`): it sends a byte, waits for the transmit buffer to empty, reads RR1 (`0xa8554be4`), and requires
`RR1 & 0x70 == 0` and the received byte to equal the sent one. A mismatch prints the baud rate, the expected byte and the actual byte. Auto enables (WR3
bit 5) are off, so the test does not depend on CTS and DCD being ignored. This is *established* for an Indigo and not a check of IP22 or
IP24 wiring; the polling order of the two paths (interrupt and polled) was not traced in full.

**Guest check.** No IP22 or IP24 firmware or IRIX program exercises these bits, so none can be run on an IP22 or IP24 machine. The reproducible check is the
`ide.IP20` register sequence above, driven from a bare-metal program on any model of the chip: pass is every byte returned unchanged with `RR1 & 0x70 == 0`
at every baud rate. On an Indigo, `duart -i<channel>` in the stand-alone diagnostic should do the same (inferred from the command's help text; not run).

## Registers and what a qtest can discriminate

The one-line discriminators are in each register's `doc` in [`registers.toml`](registers.toml); the ones that matter most for the Indigo,
in the order the PROM and IRIX exercise them:

| Check | What the guest sees (source) |
|---|---|
| Pointer clears after each second access | write 5 then a value, then a third write lands in register 0 (programming text, page 32) |
| WR9 `0xc0` (hardware reset) then `0x08` (master enable), or `0xc8` in one write | both channels return to reset state; no interrupt output until bit 3 is set (IRIX 6.5-base `du_init` writes `0xc8` once per chip pair and has a separate `0x08` store; PROM writes `0xc0` only) |
| WR9 `0xc0`, WR4 `0x44`, WR3 `0xc0` then `0xc1`, WR5 `0x60` then `0x68`, WR11 `0x50`, WR12 `0x0a`, WR13 `0`, WR14 `1` | the Indigo PROM's console bring-up (`0xbfc023e0`, [IP20 serial page](../../platforms/ip20/serial.md#console-bring-up-in-the-prom-established); the 0 is write register 13's, the PROM never writes 0 to WR14); afterwards RR0 bit 2 (transmit buffer empty) reads 1 and the PROM's putchar loop proceeds |
| WR12 time constant 10 | about 9562 baud with a 3.672 MHz generator source and x16 clock |
| WR15 `0x01`, WR7 prime `0x60`, then RR14 | reads `0x60` (IRIX 85C30 detection; RR14 is the extended-read register per the 1992 user's manual, **inferred** for the boards) |
| WR15 written, then RR15 | reads the WR15 value with bits 0 and 2 as zero: Figure 20 (page 40) shows those two bits as 0 and bits 1, 3, 4, 5, 6 and 7 as the zero count, DCD, sync/hunt, CTS, transmit underrun and break interrupt enables (established for the figure; the QEMU model masks a WR15 read-back with `0xfa`). The FIFO text on page 29 says bit 2 of RR15 reports the SDLC FIFO enable, which the figure does not show; the part is never put in SDLC mode here, so both readings give 0 (no held software reads RR15) |
| WR15 `0x81` (`0x09` on the mouse channel), WR7 prime `0x40`, WR5 written, then a pointer-5 read | reads back the WR5 value (PROM lamp helper; the product specification does not name the read register, the 1992 user's manual names RR5: **inferred** for the boards) |
| WR9 `0xc0` then WR5 `0x00` on the third chip's channel A (`0x1fb80d2b`) | the only direct accesses to that chip in the R3000-board PROM (Rev C `0xbfc02a00` to `0xbfc02a4c`); the PROM also stores a pointer to it in RAM at `0xbfc215d8`, and no reader of that pointer was traced; WR5 `0x02` (RTS only) after WR9 `0xc0` on the first chip's channel A (`0x1fb80d0b`), and, when bit 15 of the word at `0xbfbd0000` is set, an earlier WR5 `0x6a` there (pointer at `0xbfc00588`, value at `0xbfc00590`) |
| pointer 8 then a byte, both to the control port | the byte is transmitted as a data-port write is (PROM early console, **established**: data sheet programming text, page 32) |
| WR0 command `0x10` / `0x28` / `0x38` | reset external/status, reset transmit interrupt pending, reset highest IUS (IRIX interrupt handler) |
| RR3 | pending bits for the two channels; transmit-pending is set when the transmit buffer empties with WR1 bit 1 set |

## Reset values

The product specification gives no per-register reset table (all 84 pages searched). The 1992 user's manual does, for the whole Z85X30 family (Table 2-7, p. 2-15); the 1986
Z8530 manual's figure 3-8 (p. 3-9) agrees except for two cells (WR14 bit 4 on a hardware reset, and RR1 bit 0, which the 1992 table leaves undefined and the 1986 figure prints as 0). **Established** for the
family; the Indigo boards' part number is unknown, so for the boards it is **inferred**. No shipped program reads a register before writing it, so no value was seen on a board. X is undefined.

| Register | Hardware reset (bits 7 to 0) | Channel reset |
|---|---|---|
| WR0 | `00000000` | `00000000` |
| WR1 | `00X00X00` | same |
| WR2, WR6, WR7, WR12, WR13 | X | X |
| WR3 | `XXXXXXX0` | same |
| WR4 | `XXXXX1XX` | same |
| WR5 | `0XX0000X` | same |
| WR7 prime (ESCC layout, "ESCC only" in the manual) | `00100000` | same |
| WR9 | `110000XX` | `XX0XXXXX` |
| WR10 | `00000000` | `0XX00000` |
| WR11 | `00001000` | X |
| WR14 | `XX110000` as printed; bit 4 is 0 by the text (above) | `XX1000XX` |
| WR15 | `11111000` | `11111000` |
| RR0 | `X1XXX100` | `X1XXX100` |
| RR1 | `0000011X` | `0000011X` |
| RR3 | `00000000` | `00000000` |
| RR10 | `0X000000` (bit 7 cell hard to read in the downloaded copy) | `0X000000` |

What this settles for software: after any reset RR0 bit 2 (transmit buffer empty) and bit 6 (transmit underrun/EOM) read 1 and bits 1 and 0 (zero count, receive character
available) read 0, whether or not the transmitter is enabled, so the PROM's console loop at `0xbfc0270c` (poll RR0 bit 2 straight after enabling the transmitter) is consistent
with the family table. The pointer is clear after any reset (every program writes the number first). WR15 resets to `0xf8`: five of the six external/status interrupt enables on (bits 7 to 3; zero count, bit 1, is off) and bit 2 (SDLC FIFO enable) clear, which
agrees with the specification's own statement that bit 2 is zero after reset or power-on, making the part Z8530-compatible (page 29; **established**). WR14 bit 1 (baud rate generator source) is
clear after a hardware reset (RTxC). The specification also says RR0 bit 7 and RR10 bit 6 "now have reset default values" on the CMOS part without naming them (page 2); the table leaves both X, so
those two defaults are unknown; would be settled by a read of a CMOS chip right after reset. The manual's WR7 prime layout is the ESCC's and differs from figure 17 in bits 3 to 5
(Rx FIFO half full, DTR/REQ timing, Tx FIFO empty against force TxD high, DTR/REQ timing and complete CRC reception), so its reset value `0x20` is not carried to this page's WR7 prime. The WR9 reset
field (`0x40` channel B, `0x80` channel A, `0xc0` hardware reset) is named by the specification; the manual adds (2.3.7) that the other WR9 bits can be written in the same access because only a hardware reset affects them. The status FIFO pointer logic is cleared by a channel or power-on reset (page 29), and WR9 `0xc0` is a force-hardware-reset
(Figure 17, page 37). The wait/request outputs reset to the wait function (pin description).

The QEMU model (`sgi-origami` d21ddde88792, `channel_reset` in `rust/hw/char/z85c30/src/state.rs`) resets a channel's WR15 to `0xf8`, its WR7 prime to `0x20` and its other write registers to zero. Against the table it differs on WR4 bit 2, WR11 (`0x08`), WR14 bit 5, RR0 bit 6 and RR1 (`0x06`); its WR7 prime `0x20` is the table's ESCC value, which this page does not carry. A model that follows the table resets those to the values above.

## Revision differences

Established by the specification (pages 1 and 2): the CMOS part is pin-compatible with the NMOS one and adds the software interrupt acknowledge, the
SDLC status FIFO and byte counter, write register 7 prime with its extended read and other SDLC improvements, a 3 to 3.6 PCLK access recovery time, a
programmable DTR/REQ timing, and defaults for RR0 bit 7 and RR10 bit 6. With the FIFO off the part reads as the NMOS Z8530 (RR4 to RR7 are images of RR0
to RR3, page 29). The 1992 user's manual (2.3.6, Table 2-5 footnote) says that with WR7 prime bit 6 set, write registers 3, 4, 5, WR7 prime and 10 read back as RR9, RR4, RR5, RR14 and RR11 (stated for the ESCC; the product specification names the feature without naming registers). For the Indigo parts that is **inferred**, and it agrees with IRIX's read of RR14 and the PROM's read of RR5. What the Indigo, Indy and Indigo2 software expects of the part is in the next section.

## What a plain NMOS Z8530 would change (inferred)

IRIX probes for the CMOS part's extended features per port at start-up (WR15 bit 0 set, WR7 prime `0x60`, RR14 compare) and records the
result in a driver flag; the flag is set when the read-back differs. The shipped Indigo parts are therefore not assumed to be 85C30 by IRIX,
but the PROM enables extended read unconditionally. The three Indigo chip types are not identified by any held source; this page models the
85C30 because that is what the PROM's use of extended read needs. **Unknown** which part number the boards carry; would be settled by the package marking on a board's chip (the IRIX probe's result would only separate an extended-read part from a plain Z8530).

## Byte order

Established (as for the ports above): each port is one byte in the least significant lane of a 4-byte word on the big-endian bus, so there is
no multi-byte register and no swap rule inside the part; the lane choice is the HPC1 or IOC wiring ([HPC1 page](../hpc1/README.md#serial-windows-keyboard-and-mouse-clock)).

## Bring-up sequence

The PROM's console bring-up and the IRIX driver's sequence are in the Indy and Indigo2 section and the table above; both are software expectations. The public
IRIX 6.5.5 driver source stores force-hardware-reset together with master interrupt enable (WR9 `0xc8`) once per chip pair. The IRIX 6.5-base IP22 and IP20 `zduart.o` objects (the 6.5.22 object is not held in this checkout, so that it matches is inferred) contain both forms in their start-up routine `du_init`: a WR9 store of `0xc8` (pointer 9, then the value, with 1 to 2 microsecond delays) once per chip pair, and a separate pointer-9, `0x08` store gated by a flag and by the port index being 0 or 1. So the driver's own sequence is the one-write `0xc8` plus the gated `0x08`; an earlier description on this page of `0xc0` then `0x08` is superseded. Established (disassembly). Unknown: the flag that gates the `0x08` store; would be settled by following the flag's reference in the IRIX `du_init` disassembly to the code that sets it.

## Interrupts

- Three sources per channel, prioritised channel A over B and, within a channel, receive, then transmit, then external/status (page 20); the pending bits are
  read from RR3, channel A's only, as in Figure 19 (page 39). A special receive condition is receiver overrun, a framing error in asynchronous mode,
  end of frame in SDLC, and optionally parity (page 20). Established.
- The vector comes from WR2 and channel B's read of RR2 is modified with the source (Figure 19, page 39); the Vector Includes Status and No Vector bits of WR9
  pick whether status is placed in it (page 21). The software acknowledge (WR9 bit 5, then a read of RR2, page 20) is a CMOS feature; it and a hardware INTACK
  cycle both need a Reset Highest IUS command afterwards (page 20). Established.
- Board side: INT2 local 0 bit 5 on the Indigo and mappable interrupt 0 bit 5 of INT3 on the Indy and Indigo2 (see Board wiring). The public IRIX 6.5.5
  source for the serial driver is interrupt driven and sets only interrupt-enable bits in WR1 (established).
- Enabling WR1 bit 1 on a channel that is already idle raises no transmit interrupt: **inferred**. The product specification says IP is never set for a source
  whose enable bit is clear (page 19), so an earlier emptying of the buffer leaves nothing latched. The IRIX 6.5.5 serial driver (source, own words) and Linux
  `ip22zilog.c` (`ip22zilog_start_tx`) both write the first character themselves to start transmit interrupts. A bare-metal test on a real chip (set the bit on an idle
  transmitter, read RR3) would settle it.

## DMA and descriptor formats

The part has a block-transfer mode: WR1 bits 7:5 make the WAIT/REQUEST pin a request line for a DMA controller, and the DTR/REQUEST pin gives full-duplex
requests (page 21). It has no descriptor format. The public IRIX 6.5.5 driver never sets the wait/request bits (established), so the serial ports there are
interrupt driven. Unknown: whether the WAIT/REQUEST or DTR/REQUEST pins reach any HPC or IOC input on these boards; would be settled by a board schematic, none held.

## Error behaviour

- RR1 (Figure 19, page 39): D4 parity error, D5 receive overrun, D6 CRC or framing error, D7 end of frame (SDLC), D0 all sent. The Indigo stand-alone
  diagnostic's pass test, `RR1 & 0x70 == 0`, is exactly the parity, overrun and framing bits (established).
- RR1 bit 0 reads 0 while a character waits in the transmit buffer with the transmitter off, since that character has not been sent: **inferred** from the bit's name
  (All Sent, Figure 19) and its use as the drain test by IRIX (6.5.5 source, own words) and the PROM. A bare-metal read of RR1 in that state would settle it.
- Framing and overrun errors are buffered with the character they hit, and a framing error adds half a bit time before the search for the next start bit
  (page 23). Break is detected at both its start and its end (page 22) and raises an external/status interrupt (page 20). Established.
- On a receiver overrun the IRIX driver does nothing special in the interrupt path beyond one step (established). In the IP12 `zduart.o` (the R3000 Indigo; the IP20 object is not held in this checkout and was not compared, so that it matches is inferred) the routine `mips_du_getchar` at `0x10002be4`, which the receive routine `du_rx` calls, reads RR0, and when bit 0 says a character is waiting reads RR1; if any of the parity, overrun or framing bits (mask `0x70`) is set it stores the error-reset command `0x30` to WR0 at once, then reads the data port and returns the RR1 bits above the character (disassembly, that routine read in full). What the receive routine then does with the bits is from the public IRIX 6.5.5 serial driver source (own words; the object's `du_rx` was not read in full): an overrun is counted in a per-port counter, and unless the line has input-parity-ignore set the character is kept as received, so an overrun alone never turns it into a NUL byte (only a parity or framing error does, and only with input-parity checking on). The interrupt handler has no special-receive branch of its own: the receive-pending bit of RR3 calls the same routine for every receive cause. A model that latches overrun in RR1 until the error-reset command is therefore enough.

## Timing and ordering

- Established: accesses to the part must be at least 3 PCLK apart, falling edge of WR or RD to the next such edge, whatever register or channel (page 40);
  the CMOS part's valid access recovery time is 3.5 PCLK (page 57); a hardware reset needs WR and RD held low for at least 75 ns at 16 MHz, 100 ns at 10 MHz and 145 ns at
  8.5 MHz (page 57).
- The public IRIX header issues a 2 microsecond delay before each register access on IP20, IP22, IP26 and IP28 and flushes the bus first on the Indigo and
  IP28 (established). Unknown: the PCLK frequency on each board, so whether that delay always exceeds 3.5 PCLK; would be settled by the schematic.

## Software expectations

IRIX 6.5.5 public source (the serial driver and its Z8530 header, read for this page, own words): baud constant 3672000 with a divide factor of 16; interrupt-driven transmit and
receive with a per-port shadow of WR1 and WR15; the CTS, DCD and break interrupt enables toggled as ports open and close; a CMOS-feature probe through WR15. The
PROM polls RR0 bit 2 to transmit. All are software expectations. The public NetBSD `sgimips` and Linux `ip22zilog` drivers agree on the clock constant and the byte offsets. A model that runs the PROM's lamp helper and IRIX's probe needs write register 7 prime and its extended read (how the two are reached is **inferred** from the shipped code; the specification is silent), and a control-port write to register 8 must transmit a byte as a data-port write does. More in the [IP20 serial page](../../platforms/ip20/serial.md#chip-layout-and-port-checks).

## Errata and driver workarounds

- Workarounds in the shipped software: the access delay under Timing and ordering, the bus flush before an access, and IRIX writing WR14 `0` before changing the
  time constant (the PROM does not). Established.
- Unknown: any Zilog errata for the part beyond the specification's revision history, which notes only a corrected RTSB pin state and a renamed PCLK pin on the
  PLCC package; would be settled by a Zilog errata sheet, none held in the Library.

## Board wiring

- Indigo: HPC1 windows for three chips at `+0xd00`, `+0xd10` and `+0xd20` (the R3000 board's PROM reads and writes the third; shipped code on the R4000 board never does, so two chips is the inference there), all serial interrupts ORed to INT2 local 0 bit 5; Indy and Indigo2: one chip at
  `0x1fbd9830` on the IOC behind HPC3 with its interrupt on INT3 mappable 0 bit 5 ([IP20 serial page](../../platforms/ip20/serial.md), [INT2 page](../int2/README.md#serial-controller-interrupt-on-the-indy-and-indigo2-ip22-ip24)).
  The keyboard is channel A and the mouse channel B of the first Indigo chip.
- Unknown: which board net feeds the RTxC pin and the PCLK pin; would be settled by the Indigo schematic (the polarity of WR14 bit 1 is settled, see the clock section). Unknown: whether the R4000 Indigo board fits the third controller; shipped code never reads it and both PROMs size four
  ports from a routine that always returns 1, so it is inferred absent; would be settled by a hardware read or by the R3000 board's use of it.
- The R3000 Indigo board has no third controller (**established**): schematic sheet 17 draws two Z85C30 chips and INT2's third serial input is tied high, so the PROM's writes to the third block reach nothing ([IP12 keyboard and mouse](../../platforms/ip12/keyboard-mouse.md#which-chip-which-channels), [IP12 audio](../../platforms/ip12/audio.md)). The third chip of the shared PROM and driver is the Personal IRIS's.
- The IRIS Indigo Owner's Guide (007-9065-050, printed p. 83) says the serial connectors on the back are labelled 1 and 2 and warns against using the keyboard connector for serial devices; it gives no mapping from those labels to the chip's channels or to the software's port numbers. Unknown: which of ports 2 and 3 is the connector labelled 1; would be settled by a loopback test on a board or the Indigo schematic.

## Algorithms

- Baud rate: time constant `(clock + 16 x baud) / (32 x baud) - 2` with the x16 clock, as every shipped program computes it (above); the specification's
  generator text is on page 26.
- CRC-16 and CRC-CCITT generation and checking, NRZ, NRZI and FM coding and the digital phase-locked loop belong to the part (page 1); every program found here
  runs asynchronous mode and uses none of them.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Access scheme](#access-scheme-established) |
| reset values | Established for the Z85X30 family by the 1992 user's manual (Table 2-7), inferred for the boards (part unknown); registers with undefined bits (WR1 and others) have only their defined bits. Nothing read on a board. See [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA and descriptor formats](#dma-and-descriptor-formats) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: a serial controller carries no pixels |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 14 gaps fixed, 8 hardware-only, 7 model approximations listed below.

- WR7 prime resets to `0x20`, a value this page does not carry (ESCC layout).
- Reset is zero for WR4 bit 2, WR11, WR14 bit 5, RR0 bit 6 and RR1, where the table has those bits set.
- Local loopback does not put the transmitted byte on TxD, which this page's 1992 text says carries it.
- External and status interrupts are never raised, though the PROM and IRIX enable them on the mouse channel.
- Channel B's RR2 returns WR2 unmodified; this page says status modifies it.
- An arriving character is dropped when the FIFO is full; this page says overrun is buffered with the character it hit.
- The other three lanes of each slot read zero and drop writes; the board's behaviour there is unknown.
