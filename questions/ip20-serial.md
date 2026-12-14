# Indigo serial controllers, keyboard and mouse: what the first reading left open

Question. What do the Indigo's Z85C30 serial controllers, keyboard and mouse do in the places the shipped IP20 objects and the 4.0.5D PROM
could not settle? The settled parts are on [the IP20 serial page](../platforms/ip20/serial.md) and [the Z85C30 page](../devices/z85c30/README.md), which also holds the chip's own unknowns (clock pin, extended read, reset values, loopback).
Route tag for all entries: **software now** unless noted.

Status: **unknown** for everything below.

- **The third controller at `+0xd20`.** The PROM resets it and writes write register 5 zero; IRIX never initialises or services it. Both PROMs
  size their port loop from a routine that always returns 1, which selects four ports, and nothing reads the chip, so it is inferred absent.
  Whether the R4000 board fits it is not shown. Route: a hardware read, or the R3000 board's use of it.
- **Keyboard behaviour the published page does not give.** Settled by the published keyboard reference page and both PROMs, see
  [the keyboard and mouse page](../platforms/ip20/keyboard-mouse.md): the control byte layout, the `0x10` request and the id byte. Still
  open: what a keyboard sends at power-up, which keyboards answer `0xaa`, the effect of group-1 bit 1, how a hardware repeat looks on
  the wire, whether a lone control byte is accepted by every keyboard, and the DIP values of the non-US layouts (IRIX and the PROM
  disagree with OpenBSD from id 6). Route: a keyboard capture or the keyboard's own documentation.
- **Mouse resolution and packet rate.** The wire format is settled (4800 baud, 8N1, five-byte packets; see
  [the keyboard and mouse page](../platforms/ip20/keyboard-mouse.md#mouse)). The mouse's counts per unit and how often it sends, and the
  IRIX pointer transform defaults (`idev.o`, not decoded), are not given by any source. Route: decode `idevDfltAccel` and
  `idevDfltScale`, or the mouse's documentation.

- **Why the mouse channel enables CTS and external/status interrupts, and what the keyboard channel's RTS drives.** Route: handler
  reading in `du_handle_intr`'s modem-status branch, or the schematic.
- **Connector order.** Which of ports 2 and 3 is the connector labelled 1. Route: the Owner's Guide wiring text (007-9065-050).
