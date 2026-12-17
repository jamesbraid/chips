# Cobalt graphics: the display back end

The Arsenic display back end at `0xd0000000`: timing, scan-out, palette, gamma, cursor, I2C and the mode table. The page moved to the cobalt repository: [devices/cobalt-graphics/display-engine.md](https://github.com/jamesbraid/cobalt/blob/main/devices/cobalt-graphics/display-engine.md).

In short (inferred from driver use): 32-bit uncached accesses only; the identity word at `+0x14` must read `0x666` or the NT miniport will not attach; scan-out is a linear buffer (Linux) or a list of 64 KB tiles (NT); depths are 8-bit indexed, 16-bit and 32-bit. The register table is [arsenic's registers](https://github.com/jamesbraid/cobalt/blob/main/devices/arsenic/registers.md).
