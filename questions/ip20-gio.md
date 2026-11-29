# Indigo R4000 GIO bus and board facts: what the pages leave open

Question. Where do the held sources stop for the Indigo's GIO32 slots and for the processor, cache and memory facts of the board? The
settled parts are on [the GIO page](../platforms/ip20/gio.md) and [the board page](../platforms/ip20/README.md).

Status: **unknown** for everything below.

- **Whether the real MC faults on a read of the graphics window with no board.** The PROM path is traced (review 2026-11-23, [GIO page](../platforms/ip20/gio.md#graphics-boards-no-product-id-probed-by-touching-the-board)):
  both PROMs probe with plain loads, no no-fault jump is set, and a data bus error would stop the PROM, yet no-graphics is a designed result.
  The common LG1 fit reads the GR2 address first, so a non-answering window read most likely completes without an exception
  (**inferred**). Still unknown: whether the MC latches `gio_err_stat.time` and raises its interrupt for it, and how option slots differ.
  Route: a read-only probe of an empty graphics window and an empty option slot on a board (hardware residue).
- **Which `gio_err_stat` bit a reserved-region access sets.** A GIO time-out sets `time`; the MC specification says unused addresses
  in the physical map bus-error without naming a bit. Route: software now for any PROM or kernel path that prints it; hardware residue.
- **What `0x1f800000`–`0x1f9fffff` returns.** The MC decodes it as the upper half of the slot 1 window; the GIO specification reserves it.
  Route: a read on a board (a hardware residue; read-only and without side effects on an empty region).
- **The GIO clock of the R4000 board.** IRIX assumes 33 MHz for its burst and delay estimates; no source names the crystal. Route: the
  board schematic.
- **The secondary cache line size and the strapped primary line sizes of the Indigo R4000 module.** `Config.SB`, `IB` and `DB` are
  boot-mode strapping; the PROM assumes 16-byte primary lines. Route: a console print of the PROM's cache report on a real board, or the
  module's data sheet.
- **What the IRIX kernel does with the secondary cache size.** `boot_sidcache_size` is stored by `config_cache` and read by `initmasterpda` in the os.a member `pda.o`; the colour mask `cachecolormask` has no value in the objects. Route: decode those two routines in the IRIX 6.5 IP20 kernel.
- **Whether an Indigo shipped with an R4000PC (no secondary cache).** Firmware handles `Config.SC` = 1; no capture or manual shows one.
  Route: a configuration list or price book for the Indigo R4000 family.
- **Which SIMM sizes SGI shipped for the R4000 Indigo.** The encoding accepts 256K×36 to 8M×36; the held sources give 4 MB and 32 MB
  SIMMs from users only. Route: the Indigo R4000 configuration guide or the field-replaceable-unit list.
- **Whether the MC's fourth bank has any use on the Indigo.** Three groups of sockets exist; the PROM probes four banks. Route: the
  board schematic.
