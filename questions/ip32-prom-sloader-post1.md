# O2 PROM first stage and `post1`: what the two pages leave open

Question. What do the parts of the O2 PROM's first-stage loader and `post1` that the code alone cannot settle do on hardware? The
settled parts are on [the first-stage page](../software/firmware/ip32/prom-sloader.md) and [the post1 page](../software/firmware/ip32/prom-post1.md).

Status: **unknown** for everything below. Where a route is software it names the object to read; hardware reads need the
repository owner's agreement and a plan that names each register's side effects.

- **The reason stored at CRIME `0x270` on re-entry, and `0x200` cleared.** The first stage stores its `a0` at `0x14000270` and zero
  at `0x14000200` before it re-runs the reset sequence. No reader of `0x270` was found. Route: search the IP32 kernel and monitor
  objects for loads of `0x270`; then a read of `0x270` after a software-requested restart on hardware.
- **What writes `XFER` (`0x58464552`) to `0x80000400`.** Tracked with the other first-reading items in
  [ip32-prom-software.md](ip32-prom-software.md); the first stage jumps through `0x80000408` when it finds the marker after its
  two-second wait. Route: the IRIX kernel's reset path and any NT loader image.
- **Whether the blink loops' CRIME control store (`0x400` or `0x800`) stops the loop on hardware.** The same stores are the
  kernel's soft and hard reset. Route: the CRIME specification's text for bits 10 and 11 (the specification marks bit 10 not used),
  then hardware.
- **Bit 10 of the four serial DMA control registers** (`0x1f318000`, `0x1f318020`, `0x1f31c000`, `0x1f31c020`), written as `0x400`
  by the reset sequence. Route: the MACE specification's serial channel control table.
- **The R5000, RM52xx and RM7000 branches** of the cache and TLB initialisation, the stack-in-cache routine, the diagnostic's
  prepare routine and the cache-op helper at `0xbfc050bc`: read in the instructions only. Route: a capture from an R5000 or RM7000
  O2, as a last resort.
- **CACHE operations `0x1c`, `0x1d` and `0x1f` on the R10000** that the loader issues over the first 16 KiB and the first half of
  the secondary cache. Route: the R10000 manual's operation table.
- **The memory-transfer engine's status bits and completion** during the 32 KiB clear in `post1`. The code never waits for it.
  Route: the CRIME specification's status page; then hardware.
- **Why `post1` copies its diagnostic to RAM, why the diagnostic's memory tests are not in its table, and whether the overlap test
  in the firmware load is inverted.** All three are source-intent questions; no software route settles them.
- **Whether the serial loader's receive and transmit spin-forever paths are reachable on hardware**, for example with a transmit
  FIFO still draining between characters. Route: the 16550 data sheet's status-bit timing, then hardware.
- **Why 4.8 writes Status before it saves ErrorEPC in the warm path.** No software route.
