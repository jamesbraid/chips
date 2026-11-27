# Z85C30 serial communications controller

The Zilog Z85C30 is a two-channel serial controller (an SCC: two independent full-duplex channels, A and B, each with its own baud
rate generator). The Indigo uses three of them behind the HPC1; this page is the chip, [the IP20 serial page](../../platforms/ip20/serial.md)
is how the Indigo wires and drives them. The register map, bit fields and grades are in [`registers.toml`](registers.toml); the generated
reference is `registers.md`.

Labels follow [AGENTS.md](../../AGENTS.md): **established**, **inferred**, **unknown**. Nothing was measured on a board.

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

## Registers and what a qtest can discriminate

The one-line discriminators are in each register's `doc` in [`registers.toml`](registers.toml); the ones that matter most for the Indigo,
in the order the PROM and IRIX exercise them:

| Check | What the guest sees (source) |
|---|---|
| Pointer clears after each second access | write 5 then a value, then a third write lands in register 0 (programming text, page 32) |
| WR9 `0xc0` (hardware reset) then `0x08` (master enable) | both channels return to reset state; no interrupt output until bit 3 is set (IRIX start-up; PROM writes `0xc0` only) |
| WR4 `0x44`, WR3 `0xc0` then `0xc1`, WR5 `0x60` then `0x68`, WR11 `0x50`, WR12/13, WR14 `0` then `1` | the PROM's per-port bring-up; afterwards RR0 bit 2 (transmit buffer empty) reads 1 and the PROM's putchar loop proceeds |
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
