# Indigo serial controllers, keyboard and mouse: what the first reading left open

Question. What do the Indigo's Z85C30 serial controllers, keyboard and mouse do in the places the shipped IP20 objects and the 4.0.5D PROM
could not settle? The settled parts are on [the IP20 serial page](../platforms/ip20/serial.md) and [the Z85C30 page](../devices/z85c30/README.md).
Route tag for all entries: **software now** unless noted.

Status: **unknown** for everything below.

- **Which pin carries the 3.672 MHz.** Every shipped program writes the baud rate generator source bit clear. The Zilog text does not give
  the bit's polarity. Route: the part's user manual (not held) or the Indigo schematic. NetBSD's `zs.c` names the constant the PCLK pin input rate but programs the same source bit clear, so its label does not settle the polarity.
  Irrelevant to a model that takes the frequency.
- **The third controller at `+0xd20`.** The PROM resets it and writes write register 5 zero; IRIX never initialises or services it. Both PROMs
  size their port loop from a routine that always returns 1, which selects four ports, and nothing reads the chip, so it is inferred absent.
  Whether the R4000 board fits it is not shown. Route: a hardware read, or the R3000 board's use of it.
- **Keyboard commands other than the lamp, bell and the reset handshake.** The state byte's bit 0 and bit 7 meaning, and what a real
  keyboard answers to commands other than `0x10`. Tried: `keyboard.o`, `kern_kb.o`, the PROM's keyboard code was not followed past the
  baud and format. Route: the PROM keyboard routines (`0xbfc188xx` onward) and the keyboard's own documentation.
- **Mouse line format on the wire.** IRIX programs 4800 baud, 8N1 (the consumer was followed through `du_tcset` and `mips_du_config`), but
  that is the host's setting, not a measurement of the mouse. Route: the PROM's mouse path or the mouse's documentation.

- **Why the mouse channel enables CTS and external/status interrupts, and what the keyboard channel's RTS drives.** Route: handler
  reading in `du_handle_intr`'s modem-status branch, or the schematic.
- **Which write register 7 prime and extended-read behaviours the part has.** The Zilog text names the extended-read feature but not which read
  register returns write register 7 prime. Route: the part's user manual.
- **Reset values.** The Zilog text states only that the SDLC FIFO enable (write register 15 bit 2) is zero after reset; no program reads a
  register before writing it. Route: a hardware read, or the part's user manual (not held).
- **Connector order.** Which of ports 2 and 3 is the connector labelled 1. Route: the Owner's Guide wiring text (007-9065-050).
