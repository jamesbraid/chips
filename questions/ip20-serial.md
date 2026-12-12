# Indigo serial controllers, keyboard and mouse: what the first reading left open

Question. What do the Indigo's Z85C30 serial controllers, keyboard and mouse do in the places the shipped IP20 objects and the 4.0.5D PROM
could not settle? The settled parts are on [the IP20 serial page](../platforms/ip20/serial.md) and [the Z85C30 page](../devices/z85c30/README.md).
Route tag for all entries: **software now** unless noted.

Status: **unknown** for everything below.

- **Which pin carries the 3.672 MHz.** Every shipped program writes the baud rate generator source bit clear. The Zilog text does not give
  the bit's polarity. Route: the part's user manual (not held) or the Indigo schematic. NetBSD's `zs.c` names the constant the PCLK pin input rate but programs the same source bit clear, so its label does not settle the polarity.
  Irrelevant to a model that takes the frequency. By the public NetBSD and Linux names for WR14 bit 1 (set is PCLK, clear is the RTxC pin), the clear bit selects RTxC (inferred; see the Z85C30 page). The Indy and Indigo2 programs (IRIX `zduart.o`, PROM 5.3 Rev E, Linux, NetBSD) use the same 3.672 MHz and also leave the bit clear; see [the Z85C30 page](../devices/z85c30/README.md#indy-and-indigo2-ip22-and-ip24).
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
- **Which write register 7 prime and extended-read behaviours the part has.** The Zilog text names the extended-read feature but not which read
  register returns write register 7 prime. Route: the part's user manual.
- **Reset values.** The Zilog text states only that the SDLC FIFO enable (write register 15 bit 2) is zero after reset; no program reads a
  register before writing it. Route: a hardware read, or the part's user manual (not held).
- **Connector order.** Which of ports 2 and 3 is the connector labelled 1. Route: the Owner's Guide wiring text (007-9065-050).
- **Write register 14 local loopback and auto echo.** The specification text (page 28) leaves open what TxD drives in local loopback with nothing on
  RxD, whether the transmit and receive enables and the generator must be running, what the transmit-buffer-empty bit reads in auto echo, what
  happens with both bits set, and which read register returns write register 14 under extended read. No IP22, IP24 or Indigo driver or PROM sets
  either bit; only the Indigo stand-alone diagnostic sets local loopback ([the page](../devices/z85c30/README.md#wr14-local-loopback-and-auto-echo-indy-indigo2-and-indigo)).
  Route: the part's user manual, or a hardware test.
