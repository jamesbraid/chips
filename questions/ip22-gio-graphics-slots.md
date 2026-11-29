# Indigo2 GIO graphics slots: open questions

Page: [Indigo2 GIO graphics slots](../platforms/ip22/gio-graphics-slots.md).

1. **Which memory-controller slot is the dual-head guide's logical slot 1.** *[route: a backplane schematic, or a `gfxinfo` capture of a two-board system beside the driver's board order]* Inferred to be expansion slot 0 from the driver's board table; the guide gives no addresses.
2. **What the `*_STAT_*` pins of the extended-I/O register carry from an IMPACT board.** *[route: a board schematic; no shipped IMPACT code or Indigo2 kernel source reads them]* Unknown. The Express power-on test is the only reader found.
3. **Where the slot-1 bits of the extended-I/O register live on the `IP22-006` board.** *[route: a board schematic, or the HPC3 specification's peripheral-bus channel six section]* The header says the register is split; the fan-out handlers test the slot-1 bits against the word read from `0x1fbd9900`. Unused by IMPACT.
4. **Effect of the unset EXP0 endian bits on a bus-master board's DMA.** *[route: the MC specification's DMA section, or a DMA capture of a second IMPACT on a little-endian CPU]* No Indigo2 PROM or kernel writes `CPUCTRL1` bits `EXP0_FX` and `EXP0_LITTLE`.
5. **Grant order of the graphics slot against expansion slot 0 among long-burst devices.** *[route: a newer revision of the MC specification]* The held revision's worked example names "Graphics" where its sentence says expansion slot 0.
