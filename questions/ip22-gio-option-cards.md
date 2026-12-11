# Indigo2 and Indy GIO option cards: open questions

Page: [GIO option cards](../platforms/ip22/gio-option-cards.md).

1. **What an empty GIO option slot returns on an Indigo2 or Indy.** *[route: hardware residue, read-only]* Linux guards against a pipelined phantom read that returns the transfer size; whether the option slots fault or phantom-read is not in any held source. See [the Indigo page](../platforms/ip20/gio.md#what-an-empty-slot-does) for the Indigo's expectation.
2. **The EDT addresses IRIX gives `if_xpi`, `if_gfe` and `if_eg2`.** *[route: missing source: the IP22 kernel configuration files; software now if they are among installed files]* The drivers' checks are read; the slot each one is given is not.
3. **What a board at `0x1f980000` is.** *[route: missing source; software now: a Challenge S or mezzanine hardware inventory]* Both `if_eg2.o` unit 2 and `wd93_init` address it; neither names the board.
4. **Which GIO name goes with product IDs `0x35` to `0x37` as IRIX sees them.** *[route: software now: a driver for a Phobos card, if one is held]* Linux and NetBSD name them; no held IRIX object tests them, so the low byte with bit 7 set is inferred.
