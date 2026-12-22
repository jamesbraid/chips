# Shipped SGI binaries with symbol tables

No PROM image carries symbols: the raw images are bare bytes, and the IP27 base I/O monitor nested in the CPU PROM (`io6prom.elf`) is an ELF file with program headers only. Names for PROM routines therefore come from other shipped binaries built from the same libraries, matched by routine body. `promkit build --symbols FILE` and `promkit publish --symbols FILE` do that matching (method `symtab-match`). Every such name is a working label keyed by address (`name_kind = "working-label"`). It never names shipped code.

| Binary | Release | Format | Symbols | Use |
|---|---|---|---|---|
| `sash64` | IRIX 6.5.30 | ELF MIPS-III, relocatable, not stripped | 391 (345 text), of which 31 are defined ARCS entry-vector names (GetChild, GetComponent, Open, Read, Write, Seek, FlushAllCaches, EnterInteractiveMode and others) | the closest match to the PROMs' ARCS layer |
| `rld` | IRIX 6.5.30 | ELF, not stripped | not counted | shares routines with the O2 PROM |
| `unix.IP35` | IRIX 6.5.30 | ELF MIPS-IV, static, with debug information | 14,219 (11,232 text), 9 `arcs_*` helpers | names the kernel's calls into the PROM, not PROM bodies |
| `sashARCS` | IRIX 6.5.30 | ECOFF MIPS-II, not stripped | not counted: host `nm` and `readelf` do not read ECOFF | not used |

Measured at sgi-retools a007608, adding `--symbols` (`sash64`, and `rld` for O2) to a `--source` build adds 10 working labels on O2 4.18 and 10 on IO6 6.156, and none on IP27 6.156 or IP35 6.210. The IO6 symbol match corrects one source-matcher label (a routine labelled `kdmtolocal` has `bzero`'s body).

Not yet read: `symmon` from the IRIX 6.4 Origin, Onyx2 and Octane media (`stand/symmon`, and its 64-bit IP27 build), and the per-board `sash.IP*` builds on the IRIX 5.3 and 4.0.5J diagnostics media. Each needs its bytes fetched and its symbols counted before matching. No `fx` or `ide` binary with symbols has been found. The `sash64` and `unix.IP35` copies used above have not yet been matched by sha256 to a Library holding.
