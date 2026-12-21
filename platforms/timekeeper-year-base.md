# Timekeeper two-digit year base on each SGI platform

Which year does a two-digit year of 0 mean on the Indigo2 and Indy (IP22), the Indigo2 Impact R10000 (IP28), Origin 200 and 2000 (IP27), Origin 300 and 3000 and Fuel (IP35, IP34), Octane (IP30) and O2 (IP32), and where do the PROM and IRIX disagree? This page only collects the answers; each row links the page that read the code and holds the evidence and its grade.

Ratings follow [AGENTS.md](../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown.

| Platform | Chip | IRIX | PROM | Page |
|---|---|---|---|---|
| IP22 (Indigo2, Indy IP24) | Dallas DS1286 | `1970 + yy` when `yy < 45`, `1940 + yy` otherwise (pivot 45); writes `year - 1940` (6.5-base; the write is inferred) | **1940**, no pivot, written as `year - 1940`; an invalid clock resets to 1993 (year byte `0x53`) | [DS1286](../devices/ds1286/README.md#the-year-base) |
| IP28 (Indigo2 Impact R10000) | Dallas DS1286 | **1940** for every `yy`, no pivot | 1940 constant found at `0xbfc2ab70`, not read further | [DS1286](../devices/ds1286/README.md#ip28) |
| IP27 (Origin 200, Origin 2000) | timekeeper NVRAM on the base I/O board | **1970**, no pivot (`yy` 0 to 99 gives 1970 to 2069), plus a stored leap-cycle byte at `0x3883` (the IRIX source calls it a correction for clocks written under the old base) | 1970 (the I/O PROM, `addiu` at `0x11c20490`; the node PROM was not checked) | [IP27 PROM environment](../software/firmware/ip27/prom-environment.md#the-clock-bytes-origin-200-2000-and-onyx2-base-io) |
| IP35 (Origin 300, 350, 3000, Onyx 300, Tezro) | IOC4 byte-bus clock (M48T35 family) | **1968** (IRIX 6.5.30 kernel; no correction byte) | **1970** (PROM 6.210 base I/O monitor; 6.211 not read) | [IOC4 byte bus](../devices/ioc4/bytebus-clock.md#year-base) |
| IP34 (Fuel) | a separate system clock, part unknown | not read | not read | [Fuel system Timekeeper](ip34/system-timekeeper.md) |
| IP30 (Octane) | Dallas DS1687 | no base: the year is `century * 100 + yy` from a century byte at bank-1 `48h` and a year byte at `09h`, binary | not recorded | [DS1685](../devices/ds1685/README.md#year-base-and-century-as-irix-reads-them-ip30-ip32) |
| IP32 (O2) | DS1685-family | the same form, in BCD | not recorded | the same section |

## Where they differ

- **IP35: kernel and PROM disagree by two years.** A clock set by IRIX (1968 base) reads two years late in the PROM monitor (1970 base). What the monitor does with the value is unknown. Base 1968 matches the chip's own divisible-by-four leap logic until 2099; base 1970 does not, which is why IRIX on IP27 keeps a correction byte. Linux and OpenBSD ports of IP35 use 1968; OpenBSD on IP27 uses 1970.
- **IP22: IRIX's two paths.** The normal path rewrites a chip year below 45 as `yy + 30` (which equals `year - 1940`); the miniroot path writes `year - 1970`, so a chip last written by the miniroot reads 30 years early in the PROM. IP28 has no pivot at all.
- **IP30 and IP32 have no two-digit year base**: both read the year as century and year bytes. Neither PROM's clock code has been read here, so whether the PROM treats the century byte the same way is unknown (a read of the PROM's clock routine would settle it).
- **Fuel** keeps a system clock apart from the L1's DS1742W; its part and the base IRIX assumes on it are unknown. The OpenBSD IP35 branch (1968) is the only software reading.
