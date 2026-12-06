# Onyx4: which ATI part is on the graphics cards, and what are its PCI resources and interrupt route?

Question. The Onyx4 graphics bricks carry ATI parts that the porting guide calls FireGL X2-256 (R350) and the captures print as `1002:4e47` (R300, FireGL X1) with a companion `1002:4e67`. Which part is fitted when, what are its BAR types and sizes, what function number does each printed ID hold, and which interrupt pin and route does it use?

What is on file. [onyx4-ati-graphics.md](../platforms/ip53/onyx4-ati-graphics.md) holds the captured identities, the IRIX 6.5.30 `fglrx.o` match table (it lists `4e47` and `4e4b` and not `4e67`), its attach sequence, and the Linux R300 driver expectations. [onyx4-fitment.md](../platforms/ip53/onyx4-fitment.md) holds the product topology and the three captures.

## Open items

| Item | State | What would settle it |
|---|---|---|
| Whether a given Onyx4 brick carries an X1-class (`4e47`) or X2-class (`4e4b`) card | the table in `fglrx.o` supports both; the captures show only `4e47` (and `4e67`); the porting guide shows only X2-256 | a listing from an Onyx4 whose card is known to be the X2-256, or a published card-revision sticker table (the Onyx4 guide has a graphics-card version sticker on p. 64) |
| Role and function number of `4e67` | printed twice in a 2021 listing at "PCI slot 1" with no function numbers; the PCI ID database calls it the secondary of the X1; `fglrx.o` does not list it | a PCI configuration dump of a card, or a listing with real function numbers |
| Whether the PROM's printed "function" is the raw PCI function | the PROM 6.210 monitor prints a three-bit field from a component halfword and the producer of that halfword was not found | a trace from the PCI scan to that field, or a configuration capture |
| BAR types, sizes, ROM size, interrupt pin, reset values | published nowhere; `fglrx.o` asks the platform for them and holds no values; Linux numbers are driver expectations | a PCI configuration dump before driver initialisation with BAR size probes, or an ATI specification (none found) |
| Which BAR index the `fglrx.o` register stores use, and the register names behind offsets `0x4018` and `0x429c` | stores read in full; the BAR index is inferred as 2 from the helper's argument | resolve the PIO space numbering of the IRIX PCI services, or the register names from an R300 specification |
| Interrupt route through the graphics-brick bridge to a processor | not shown by any capture or by `fglrx.o`, which allocates and connects an interrupt through the platform | a trace of a driver run, or a board route |
| Whether the 40,960-byte graphics ROM is the image on the captured cards | its PCI data structure names `1002:4e47`; package association only | a ROM dump from a card |
