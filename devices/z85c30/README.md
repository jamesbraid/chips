# Z85C30 serial communications controller

The Zilog Z85C30 is a two-channel serial controller (an SCC: two independent full-duplex channels, A and B, each with its own baud
rate generator). The Indigo uses three of them behind the HPC1; this page is the chip, [the IP20 serial page](../../platforms/ip20/serial.md)
is how the Indigo wires and drives them. The register map, bit fields and grades are in [`registers.toml`](registers.toml); the generated
reference is `registers.md`.

Labels follow [AGENTS.md](../../AGENTS.md): **established**, **inferred**, **unknown**. Nothing was measured on a board.

## Short answers (SCC on the Indigo, Indy and Indigo2)

- **Baud-rate input on IP22 and IP24: RTxC, not PCLK.** 3.672 MHz, divided by 16 or 32 per the formula below; WR14 bit 1 (generator source from PCLK) is never set. See [the Indy and Indigo2 section](#indy-and-indigo2-ip22-and-ip24).
- **Registers and byte lanes.** Indigo: HPC1 window `+0xd00`, `+0xd10`, `+0xd20` (channel B control byte `+3`, B data `+7`, A control `+0xb`, A data `+0xf` in each block; [HPC1 page](../hpc1/README.md#serial-windows-keyboard-and-mouse-clock)). Indy and Indigo2: one chip at physical `0x1fbd9830` with the same four byte offsets.
- **Interrupts.** Indigo: all serial blocks OR into INT2 local 0 bit 5 ([interrupt map](../../platforms/ip20/interrupts.md)). The keyboard is channel A and the mouse channel B of the first block ([keyboard and mouse](../../platforms/ip20/keyboard-mouse.md)).

## Sources

- **Zilog, Z80C30/Z85C30 CMOS SCC Serial Communications Controller Product Specification, PS011708-0115 (2015)**, held in the Library.
  Cited by figure: the write register bit figures 15 to 18 (pages 34 to 37), the read register figures 19 and 20 (pages 39 and 40), the
  programming text on page 32, the baud rate generator text (page 26). **The specification has no table of register values after reset**
  and does not say how write register 7 prime is reached or which read register returns it. Those are marked below.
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
(the odd port of the pair), then serves the channel B and channel A causes from the bits it returns. **Established** (`du_handle_intr`).

## Bus ports on the Indigo (established)

The four bus ports are single bytes in the least significant lane of four consecutive 4-byte words, in the order channel B control, channel B
data, channel A control, channel A data, so a big-endian CPU addresses a chip's block at offsets 3, 7, 0xb and 0xf. Every shipped access is a
byte load or store (`lbu`/`sb` through the port pointers). For QEMU's existing `escc` model this means a register shift of 2 and
the default (non-swapped) channel order, where channel select is address bit 3 with B at the low address: B control at `0x03` falls on
address bit 2 clear, bit 3 clear, and a byte access at offset 3 decodes as offset 0 because the model ignores address bits 1:0.

## Indy and Indigo2 (IP22 and IP24)

The same SCC sits at physical `0x1fbd9830` on the IOC behind HPC3: channel B control at `+3`, B data `+7`, A control `+0xb`, A data `+0xf`, each a
byte in the least significant lane (Linux `struct sgioc_uart_regs`, with `CHANNEL_B` 0 and `CHANNEL_A` 1; IRIX `zduart.o` `.data+0x90` and `+0x114` hold
`0xbfbd9833`, `0xbfbd9837`, `0xbfbd983b`, `0xbfbd983f`; PROM 5.3 Rev E `0xbfc23b94`..`0xbfc23ba0`; established, *software expectation*).

**Baud generator input: 3.672 MHz (software expectation).** IRIX and the PROM compute the time constant as `(3672000 + 16 x baud) / (32 x baud) - 2` with the
x16 clock (WR4 `0x44` in the PROM): the literal `0x3807c0` is at `zduart.o` `mips_du_config` `0x40b8`..`0x40d8` (6.5.22 IP22 `sduart.a`) and in PROM 5.3 Rev E
`0xbfc242b0`..`0xbfc242f0`; 9600 baud is time constant 10 (WR12), actual 9562.5. Both write WR11 `0x50` (receive and transmit clocks from the generator),
WR12/WR13 time constant, then WR14 `0x01` (generator enabled, source bit clear; `zduart.o` `0x42f8`..`0x431c`, PROM `0xbfc03f6c`..`0xbfc03f88`). The PROM's early
console routine (`0xbfc03e00`..`0xbfc03fec`) writes `9 <- 0xc0`, `4 <- 0x44`, `3 <- 0xc0`, `5 <- 0xe2`, `11 <- 0x50`, `12 <- 0x0a`, `13 <- 0`, `14 <- 1`, `3 <- 0xc1`,
`5 <- 0xea` and never writes 0 to WR14; IRIX writes WR14 `0` before the time constant (`zduart.o` `0x406c`..`0x4080`). Linux
`ip22zilog.c` (`ZS_CLOCK 3672000`, divisor 16, `R14 = BRENAB`) and NetBSD `sgimips/dev/zs.c` (`PCLK 3672000`, "PCLK pin input clock rate") agree. The
frequency is therefore established as what every program assumes. Which pin carries it: every shipped write leaves WR14 bit 1 clear and WR11 bit 7 clear, and the
held data sheet text does not fix the polarity ([questions/ip20-serial.md](../../questions/ip20-serial.md)). The public NetBSD `sys/dev/ic/z8530reg.h`
names that bit "BRG clock taken from PCLK" when set and "from RTxC* pin or xtal osc" when clear (WR11 bit 7 chooses between a crystal and a TTL oscillator on RTxC), and
Linux `drivers/net/hamradio/scc.c` sets the same bit with the comment "BRG source = PCLK". By those names the shipped code selects the **RTxC pin, with a TTL
oscillator** (WR11 bit 7 clear) as the generator input, so the 3.672 MHz arrives on RTxC and not on PCLK. The IRIX serial driver's own header names the same WR14 mask "PCLK as baud rate generator source" and the driver never sets it, which agrees: that the shipped IRIX and PROM code select RTxC is **established** (the same driver serves the Indigo, Indy and Indigo2; which board net feeds RTxC is a schematic matter, not held). The public driver names also agree,
and NetBSD `sgimips/dev/zs.c` calls 3.672 MHz "PCLK" while programming the bit clear, so that label disagrees with the bit's own name. A model that takes the frequency
is unaffected. Nothing was measured. Read again for this pass: PROM 5.3 Rev E `0xbfc03f6c` to `0xbfc03f88` (WR14 `1`) and `0xbfc242b0` to `0xbfc242f0`
(time constant from `0x3807c0` = 3672000).

IRIX `du_init` also stores `0x30` ORed into its shadow of the IOC write register (`0x1fbd9878`) before touching the chip (`zduart.o` `0x92c`..`0x93c`); Linux
names bits 5 and 4 there "UART mode, 1 = PC, 0 = Mac" for the two ports (`SGIOC_WRITE_U0AMODE`, `U1AMODE`; established for the store, the meaning is
*software expectation* from the Linux name). The interrupt line is mappable interrupt 0 bit 5 of INT3, on
[the INT2 page](../int2/README.md#serial-controller-interrupt-on-the-indy-and-indigo2-ip22-ip24).

## WR14: local loopback and auto echo (Indy, Indigo2 and Indigo)

Ratings here use six levels (established, observed, software expectation, inferred, approximation, unknown); *established*,
*inferred* and *unknown* mean what [AGENTS.md](../../AGENTS.md) says. Page numbers are printed pages of the Zilog specification. A Windows NT
serial driver is reported to run a loopback test when it loads; that was not examined here.

**Bit layout (Figure 18, page 37; established).** Write register 14 is reached by pointer 14 and is write-only here (the extended-read feature is
named on page 2, but the held text does not say which read register returns it: unknown).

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
  bit reads, and what a write to the transmit buffer does, while the bit is set: unknown (the text is silent).
- Whether the receiver still delivers characters to the CPU: inferred yes (the text says it "echoes everything it receives" and bypasses only the transmitter).

**Local loopback (page 28).**
- The internal transmit data is tied to the internal receive data; RxD is ignored except to be echoed out through TxD. Established as wording. One sentence
  is garbled in the held text ("TxD or RxD is similar to Auto Echo Mode"); the reading that TxD carries the RxD pin and not the transmitter's own output is
  **inferred**.
- What TxD drives when nothing is connected to RxD (marking, or the transmitted data): unknown. WR7 prime bit 3 ("force TxD high", page 36, 85C30
  only) exists; how it interacts with loopback is not stated: unknown.
- CTS and DCD are ignored as transmit and receive enables (auto enables); transitions on them can still interrupt. Established.
- Works in asynchronous, synchronous and SDLC modes with NRZ, NRZI or FM coding. Established.
- The transmitter is not described as bypassed, so transmit-buffer-empty, transmit interrupts and all-sent behave as in normal operation: **inferred**.
  The Indigo diagnostic below is consistent with that (software expectation).
- Whether the transmit enable (WR5 bit 3), receive enable (WR3 bit 0) and a running baud rate generator are still required: the text does not say
  (unknown). Every program found sets all three.

**Both bits set.** The text does not describe it: unknown. The pin level would not differ (both echo RxD on TxD), but which source feeds the receiver
(RxD or the internal transmitter) and whether the transmitter is bypassed cannot be taken from the text.

**Reset state of D3 and D4:** unknown (see the reset section).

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
bit 5) are off, so the test does not depend on CTS and DCD being ignored. This is a *software expectation* for an Indigo and not a check of IP22 or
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
| WR9 `0xc0` (hardware reset) then `0x08` (master enable) | both channels return to reset state; no interrupt output until bit 3 is set (IRIX start-up; PROM writes `0xc0` only) |
| WR9 `0xc0`, WR4 `0x44`, WR3 `0xc0` then `0xc1`, WR5 `0x60` then `0x68`, WR11 `0x50`, WR12 `0x0a`, WR13 `0`, WR14 `1` | the Indigo PROM's console bring-up (`0xbfc023e0`, [IP20 serial page](../../platforms/ip20/serial.md#console-bring-up-in-the-prom-established); the 0 is write register 13's, the PROM never writes 0 to WR14); afterwards RR0 bit 2 (transmit buffer empty) reads 1 and the PROM's putchar loop proceeds |
| WR12 time constant 10 | about 9562 baud with a 3.672 MHz generator source and x16 clock |
| WR15 `0x01`, WR7 prime `0x60`, then RR14 | reads `0x60` (IRIX 85C30 detection, **inferred** path) |
| WR15 `0x81` (`0x09` on the mouse channel), WR7 prime `0x40`, WR5 written, then a pointer-5 read | reads back the WR5 value (PROM lamp helper, **inferred**; the data sheet does not name the read register) |
| WR9 `0xc0` then WR5 `0x00` on the third chip's channel A (`0x1fb80d2b`) | the only direct accesses to that chip in the R3000-board PROM (Rev C `0xbfc02a00` to `0xbfc02a4c`); the PROM also stores a pointer to it in RAM at `0xbfc215d8`, and no reader of that pointer was traced; WR5 `0x02` (RTS only) after WR9 `0xc0` on the first chip's channel A (`0x1fb80d0b`), and, when bit 15 of the word at `0xbfbd0000` is set, an earlier WR5 `0x6a` there (pointer at `0xbfc00588`, value at `0xbfc00590`) |
| pointer 8 then a byte, both to the control port | the byte is transmitted as a data-port write is (PROM early console, **established**: data sheet programming text, page 32) |
| WR0 command `0x10` / `0x28` / `0x38` | reset external/status, reset transmit interrupt pending, reset highest IUS (IRIX interrupt handler) |
| RR3 | pending bits for the two channels; transmit-pending is set when the transmit buffer empties with WR1 bit 1 set |

## Reset values (unknown unless noted)

The specification gives no per-register reset table and no shipped program reads a register before writing it, so **no register reset value
is established**. Two behaviours are relied on: after any reset the pointer is clear (every program writes the number first) and the
transmit buffer reads empty once the transmitter is enabled (the PROM's console loop at `0xbfc0270c` polls RR0 bit 2 straight after
enabling it; **inferred** from that loop). What the specification does state: RR0 bit 7 and RR10 bit 6 "now have reset default values" on the CMOS part, without naming them (page 2); the SDLC FIFO enable, write register 15 bit 2, is zero after reset or power-on, which makes the part Z8530-compatible (page 29; **established**); the wait/request outputs reset to the wait function (pin description). The write register 9 reset field (`0x40` channel B, `0x80` channel A, `0xc0` hardware reset) is named but no table says which bits each reset clears, so every other reset value stays unknown.

## What a plain NMOS Z8530 would change (inferred)

IRIX probes for the CMOS part's extended features per port at start-up (WR15 bit 0 set, WR7 prime `0x60`, RR14 compare) and records the
result in a driver flag; the flag is set when the read-back differs. The shipped Indigo parts are therefore not assumed to be 85C30 by IRIX,
but the PROM enables extended read unconditionally. The three Indigo chip types are not identified by any held source; this page models the
85C30 because that is what the PROM's use of extended read needs. **Unknown** which part number the boards carry.

## Review (2026-11-23)

Independent review against the Zilog specification, both PROMs and the IRIX objects. Corrected: the write register 8 entry said the Indigo
never uses pointer 8, which the PROM's early console contradicts; the PROM's write register 15 values were given as `0x01` (they are `0x81`,
or `0x09` on the mouse channel); the point-high wording; and the reset section now records the one reset value the specification does state
(FIFO enable clear). Added read register 5 as an **inferred** entry. The specification is silent on how write register 7 prime is reached and
on which read register returns it, so those two stay **inferred** from the shipped code; the QEMU model needs both for the PROM's lamp helper
and for IRIX's probe, and needs a control-port write to register 8 to transmit. Details are on the
[IP20 serial page](../../platforms/ip20/serial.md#review-2026-11-23).
