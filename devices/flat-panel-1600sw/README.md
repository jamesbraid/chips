# SGI 1600SW flat-panel adapter board (O2)

The 1600SW adapter is the O2's optional flat-panel board, reached through the flat-panel I2C bus of the GBE graphics chip; this page collects what the repository establishes about how software finds it and the open points about its parts.

Labels as in [AGENTS.md](../../AGENTS.md). Nothing here was read from a running machine. The identification and register-polarity facts live on the pages linked below and are not repeated.

## What is established elsewhere

- The bus: GBE register `I2CFP` (offset `0x10`) carries the flat-panel bus, bit 0 the data line and bit 1 the clock line, both open drain ([GBE page](../gbe/README.md); the polarity the PROM uses and a conflict with the specification's reset state are on [the O2 PROM video i2c page](../../platforms/ip32/prom-firmware-video-i2c.md)).
- Detection by the O2 PROM 4.18: one byte read from an expander at I2C address `0x70` (address byte `0x71`); the top three bits are the panel id, 2 or 3 a Mitsubishi Corona panel, 4 the "ichiban" panel, 5 the "7of9" panel (established, same page). A second one-byte read at address byte `0x7f` reports whether a device at `0x7e` answers.
- The name: 7OF9 is the codename of the 1600SW flat panel and its O2 adapter board in shipped IRIX and IDE binaries ([codename list](../../references/sgi-codenames.md)). The product name in the inventory text of the one release the earlier note read is "1600SW Flat Panel adapter board" (carried from a prior note; not re-read here, and a text search of the binaries held here did not find it).
- The PROM's panel-control code drives the expander at `0x70` and a register chip at address `0x82` (brightness steps, four registers); what those two parts are is **unknown** (same page, Part 1, panel control).

## The backlight part (inferred)

A prior note identified the adapter's backlight potentiometer as an X9221 (the X9221A datasheet, document FN8163, revision 2.00, 15 pages), from the 8-bit I2C address `0x50` and transfers with no data bytes that the note records for the guest's backlight control. The part number rests on that match to the datasheet's slave-byte and instruction-byte formats; the header that names the part and the address `0x50` were not re-read here. **Inferred; carried from a prior note; not re-read here.** It is a different address from the PROM's `0x70` and `0x82`: whether the PROM and IRIX address one board's parts differently, or two board revisions, is **unknown**.

## Not settled

- The adapter's register map beyond the three addresses above, its reset state, and what each expander bit does.
- Whether the id byte's other values (0, 1, 6, 7) correspond to any shipped panel.
- Panel timing the guest programs for the 1600SW: the PROM's own panel timing registers (FP_HDRV, FP_VDRV and the data-enable edges, with the stale-stack read when no panel answers) are on [the PROM GBE page](../../platforms/ip32/prom-firmware-gbe.md); the IRIX values for this panel were not read.

## Sources

- O2 PROM 4.18, `firmware` segment, routines named on the linked pages.
- X9221A data sheet, document FN8163 revision 2.00, 15 pages (not re-read here).
