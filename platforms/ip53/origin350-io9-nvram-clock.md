# IO9 timekeeper and NVRAM: what public evidence says about the part, the aperture and the year base

The IO9's clock and NVRAM sit on the IOC4's byte bus at select 0, but no held source names the fitted package or measures how many of the 32 KiB that software addresses are backed by SRAM. This page collects the public evidence on the part and the aperture; the PROM's own layout and checksum of the environment stored there are on [prom-environment.md](../../software/firmware/ip35/prom-environment.md), and the IOC4 byte-bus registers on [bytebus-clock.md](../../devices/ioc4/bytebus-clock.md).

Grades follow [AGENTS.md](../../AGENTS.md).

## What is settled

| Fact | Grade | Source |
|---|---|---|
| The IO9 holds an IOC-4 and "NVRAM and time-of-day clock". No part, capacity, pinout or decode is given. | established | 007-4566-001, printed pp. 113 (figure 3-2), 119-120 |
| Software addresses the part at IOC4 BAR offset `0x80000` (byte-bus select 0), 32 KiB wide: OpenBSD reads the clock at span offset `0x7ff8` to `0x7fff`; the shipped IP35 PROM's environment area runs to span offset `0x7fd0` and its checksum byte is at `0x04bc`. | established (as software behaviour) | OpenBSD SGI `2df91d80c104` `sys/arch/sgi/pci/iof.c`, `iofreg.h`, `sys/arch/sgi/dev/dsrtc.c`; PROM 6.210 BaseIO monitor as on [prom-environment.md](../../software/firmware/ip35/prom-environment.md) |
| The PROM finds the NVRAM base from the first controller record it searches for: primary search for component type 6, fallback for `0x29`; either adds `0x80000` and stores the sum as the base. One byte read at `0x130db5bc`, one byte write at `0x130dd97c`, no per-offset translation. | established (static, 6.210 BaseIO ELF sha256 `f903b3ce33b86c286f168ba43395f36a0073c24b1d4e703adce240f683b8c2d7`; base lookup `0x130e3964` as read on [prom-environment.md](../../software/firmware/ip35/prom-environment.md)) | matches that page |
| Posted Linux patch for the IOC4 MFD assigns `M48T35_REG_SIZE` (32768, `drivers/mfd/ioc3.c` line 35 at commit `db2ddb87143`) at select 0, offset `0x80000`, and attaches an M48T35-style RTC driver. | software expectation; a posted patch, not landed | public-inbox message, 2026-10-01 |

## The part: candidates, none identified

OpenBSD's attachment comment calls the part "a DS1747 or compatible (a Mostek MK48T35 clone)" and then prints `DS1742W` unconditionally; it neither probes an identity nor tests capacity, so the printed name says nothing about the package.

| Candidate | Native SRAM | Clock registers | Fits a 32 KiB aperture with clock at `0x7ff8`? | Source |
|---|---|---|---|---|
| DS1742 | 2 KiB | `0x7f8` to `0x7ff` | only if the board omits or aliases the upper address lines (no source says so) | Maxim 19-6715 rev 6/13, pp. 1, 5 |
| DS1744 | 32 KiB | `0x7ff8` to `0x7fff` | yes, exactly | Maxim 19-5502 rev 6/13, pp. 3, 6 |
| M48T35 / M48T35Y | 32 KiB, replaceable SNAPHAT battery and crystal cap | top eight bytes | yes | ST Doc ID 2611 rev 10, p. 1 |
| DS1747 | 512 KiB | `0x7fff8` to `0x7ffff` | no: its clock is outside a 32 KiB span | Dallas DS1747 rev 011204, pp. 1, 5 |

Everything in the table is **compatibility evidence**, not an identification of the fitted part. Page numbers are the datasheets' own; the datasheets were not re-read here.

Board evidence:

- A public owner post (IRIX forum thread on a deskside Tezro, "Configuration Oddities") says a new "Dallas replacement" and a new SNAPHAT were fitted in the IO9, other examples of both were tried, and the parts worked in a rack Tezro and an Origin 350 compute module. It gives no marking, part number or board revision. A SNAPHAT cap fits the M48T35 family, which is consistent with, but does not identify, the part.
- A public cover-off photograph of a rackmount Tezro shows an installed card with `IO9 BASE I/O` silkscreen and a white label `030-1771-005 Rev A` (another caption of the same specimen reads -006; the two are not reconciled) with inventory sticker `S00609`. The timekeeper marking is not legible at the original 3940 by 2502 resolution. A separate teardown photograph shows a package marked "DALLAS Timekeeping RAM" but its caption describes a chassis teardown and does not tie it to the IO9; it is not evidence for the IO9. No IO9 schematic, parts list or readable-marking image is held. **Part unknown.**
- A published Origin 350 article discusses replacing `DS1742W-120` packages to change L1 system-serial and security data and labels photographs of such packages in an Origin 350, a Tezro and a NUMAlink router. Those are the L1 controller's own storage, a separate device; they do not establish the IOC4 byte-bus wiring.

## Aperture and aliasing

- Whether any of the span's ordinary SRAM bytes other than the clock are physically backed, and how select 0's address lines reach the part, is **unknown**. The firmware's 32 KiB span (checksummed range `0x0e` to `0x7fd0`) cannot by itself prove that its addresses reach unaliased SRAM; sixteen aliases of a 2 KiB part would be an alternative reading, not a consequence of the printed name.
- The PROM's environment and checksum accesses (`0x0e` to `0x7fd0`) land outside the eight clock bytes, so an implementation that backs only the clock cannot hold them. That is a statement about the PROM's access pattern, not about the board.

## Year base

- OpenBSD interprets the two-digit year register relative to 1968 on an IP35 system clock and ignores the century byte (`dsrtc.c`, documented on [openbsd.md](../../devices/ioc4/openbsd.md)). On a 2026 date the year cell for that base is `0x58` (1968 plus 58 is 2026). A Gregorian seed of `0x26` would read as 1994 under that rule. Whether IRIX uses the same base is **unknown**; the PROM's own clock handling is on [prom-tod-clock.md](../../software/firmware/ip35/prom-tod-clock.md).

## Unknown

| What | Route |
|---|---|
| Fitted package and native capacity | a legible close photograph of the package on a labelled IO9, or a revision-matched manual naming it |
| Address lines from select 0 to the part, aliases | the IO9 schematic or continuity evidence tied to the same board revision |
| Which IO9 part number the Origin 350 carries (-005 or -006) | part-labelled inventories |

## Sources

- SGI, *Origin 350 Server System User's Guide*, 007-4566-001, printed pp. 113, 119-120.
- OpenBSD SGI `2df91d80c104`: `sys/arch/sgi/dev/dsrtc.c`, `sys/arch/sgi/pci/iof.c`, `iofreg.h`; Linux `db2ddb87143` `drivers/mfd/ioc3.c`.
- Maxim/Analog Devices DS1742 (19-6715), DS1744 (19-5502); Dallas DS1747 (rev 011204); STMicroelectronics M48T35 (Doc ID 2611 rev 10).
- Public owner posts and photographs cited above; IP35 PROM 6.210 BaseIO monitor as on [prom-environment.md](../../software/firmware/ip35/prom-environment.md).
