# IOC4 byte bus: the NVRAM and calendar clock on the IO9

Question. What sits on the IOC4's byte bus on an Origin 350, Onyx 350 or Tezro, which register map does software use, how
are its bytes reached, and which year does the clock count from? Ratings follow [AGENTS.md](../../AGENTS.md):
**software expectation**, **inferred**, **unknown** (established is kept for a hardware specification page, a capture or a measurement; none held for the IOC4 chip). **Observed** and **approximation** are as in [AGENTS.md](../../AGENTS.md). Nothing here was read from a machine.

## Short answer

| Question | Answer | Rating |
|---|---|---|
| Where | Byte bus device 0 at BAR0 `+0x80000`, one part holding both the NVRAM and the clock. Devices 1 to 3 are named at `+0xa0000`, `+0xc0000`, `+0xe0000` and used by nothing held | window and use software expectation; devices 1 to 3 unused |
| Which part | Not named by any source. It is at least 32 KiB as software uses it (the PROM's variable area runs to `+0x7fd0`) and its clock is in the top eight bytes. The M48T35 and DS1744 families fit; a DS1742W (2 KiB) fits only if the board aliases it | part **unknown**; the map a software expectation |
| Which map | Layout 1: control byte `+0x7ff8`, BCD seconds `+0x7ff9`, minutes `+0x7ffa`, hours `+0x7ffb`, weekday `+0x7ffc`, date `+0x7ffd`, month `+0x7ffe`, year `+0x7fff`. IRIX takes it for an IOC4 without probing. The PROM monitor probes at run time and handles layout 2 as well | software expectation as code |
| Byte lanes | Byte accesses only. At natural offsets on a big-endian host; offset XOR 3 on a little-endian host | software expectation (big-endian side); inferred (XOR) |
| Year base | 1968 in the IRIX 6.5.30 IP35 kernel, OpenBSD and the 2015 Linux IP35 port; **1970** in the IP35 PROM 6.210 monitor | software expectation for each; the PROM disagrees with IRIX by two years |

**The M48T35 datasheet.** Searched as M48T35, M48T35Y, ST Timekeeper. ST *M48T35, M48T35Y* (Doc ID 2611 rev 10, pp. 7 and 12) matches layout 1: 32 KiB of byte-wide
battery-backed RAM with the clock in the top eight bytes (`7ff8` control, `7ff9` seconds to `7fff` year), BCD fields, 24-hour, and
the year as a two-digit `00` to `99` with leap handling "valid until 2100" (established, datasheet). The part counts only two
digits, so the base is the software's choice (table below). It is
one byte per address with no wider access mode, so a word access cannot be a hardware feature of the part (the IO9's byte-bus
bridge is another matter: unknown). That the IO9 carries an M48T35 rather than a DS1744 stays **unknown**.

What the NT HAL should do: take layout 1 for an IOC4 without the PROM's probe, use byte accesses at offset XOR 3, and
count years from 1968 (two-digit year `y` is `1968 + y`). The probe writes bytes `0xb` and 6 of the part; IRIX does not do
it for an IOC4, so neither need the HAL.

## The part and the window

- The Origin 350 guide 007-4566-001 (printed p.120), the Tezro guide 007-4564-001 (p.31) and the Altix 350
  guide 007-4660-002 (p.114) each give the IO9 card "NVRAM and time-of-day clock"; the first and third list
  them among what the IOC4 supports, the Tezro guide says the board contains them. None names a part, a size or a battery. Established as the manuals' statements.
- IRIX 6.5.30 `kernel.o` (IP35boot, sha256 `2e847fdc...`) `nvram_baseinit` (`0x2e824`) sets the NVRAM byte pointer to the console
  chip's register base plus `0x80000` for the two ids it knows, `0x000310a9` (the IOC3) and `0x100a10a9` (the IOC4); `get_nvreg`
  (`0x2e318`) is a byte load from it. `rtodc` and `wtodc` use the same base. So the NVRAM and the clock are the same part.
  Software expectation (routines read in full).
- The shipped development header `usr/include/sys/PCI/ioc4.h` (IRIX 6.5.30), the 2.4 Linux header `include/asm-ia64/sn/ioc4.h`
  (lines 711 to 716) and OpenBSD `sys/arch/sgi/pci/iofreg.h` (lines 74 to 77) name the four device windows. Only device 0 is
  used: by IRIX, the PROM, OpenBSD (`iof.c` line 171) and a 2015 out-of-tree Linux IP35 port. SGI's Linux on Itanium (2.4 SN2 tree,
  v5.3, SN2 Linux) defines the constants and never uses them: no SGI Linux code reads the IOC4's clock or NVRAM, and the Altix PROM's
  `early_ioc4_nvram_init` touches neither (see [the Altix PROM section](README.md#what-the-altix-prom-does-to-the-ioc4)).
  Software expectation as absence in the files read.
- Part. The PROM's variable area, checksummed from `+0x0e` to `+0x7fd0` ([PROM environment](../../software/firmware/ip35/prom-environment.md)),
  needs a 32 KiB array. The clock sits in its top eight bytes. The [DS1744 page](../ds1744/README.md) has that family's map. OpenBSD's
  comment (`dsrtc.c` lines 196 to 197) calls the IOC4's part "a DS1747 or compatible (a Mostek MK48T35 clone)" and prints "DS1742W",
  the label it saw on a Fuel (comment at lines 125 to 133); neither is a reading of an IO9. The 2015 Linux port's commit
  title says "DS2742". None is evidence for an IO9 part. **Unknown**; a board photograph or parts list would settle it. The
  shoji design's "DS1744-class" is a fit, not a fact.

## Which map

- IRIX 6.5.30 `rtodc` (`kernel.o` `0x2a2b8`, 1324 bytes) reads the I/O chip's identification word from the master node's
  configuration block. `0x000310a9` (IOC3): run the probe below and cache its answer. `0x100a10a9` (IOC4): layout 1, no probe (store at
  `0x2a72c`). Any other id leaves the layout unset and `rtodc` prints a warning. Software expectation.
- Layout 1, read: write `0x40` to `+0x7ff8` (freeze), read bytes `+0x7ff9`, `+0x7ffa`, `+0x7ffb`, `+0x7ffd`, `+0x7ffe`, `+0x7fff` (seconds,
  minutes, hours, date, month, year; each BCD, high nibble times ten plus low), write 0 to `+0x7ff8` (`0x2a65c` to `0x2a724`).
  Write (`wtodc`, `0x2a7e4`): `0x80` to `+0x7ff8`, the six fields as BCD, 0 to the weekday byte `+0x7ffc`, 0 to `+0x7ff8` (`0x2abac` to `0x2ac04`).
  No century byte is read or written. A field above 59 minutes or seconds, 23 hours, 31 days or 12 months prints a
  warning and sets 18 May 1998. Software expectation.
- Layout 2 (IOC3 probe only): seconds, minutes, hours, date, month, year at bytes 1, 2, 4, 8, 9 and `0xa`, byte `0xb` cleared before a read and set to
  `0x80` after. It matches the Dallas DS1286 map by offsets only (inferred).
- The probe, in the kernel (`0x2a628`) and the PROM monitor (`0xc000000013040510`): write 0 to byte `0xb`, `0xff` to byte 6, `0x80` to byte
  `0xb`, read byte 6; `0xff` selects layout 1, anything else layout 2. The probe writes. Software expectation (both read in full).
  Bytes 0 to `0x0d` of the part are outside the PROM's checksummed area, so the probe does not disturb the variables
  ([PROM clock page](../../software/firmware/ip35/prom-tod-clock.md) has the PROM's full reading).
- What it says about an IO9: a part with RAM at byte 6 answers `0xff`, so the PROM's probe lands on layout 1 for any
  M48T35-family part. The kernel never asks for an IOC4. That the IO9's part is layout 1 is therefore software expectation as what
  IRIX assumes and inferred as hardware fact.

## Year base

| Software | Base | Where | Rating |
|---|---|---|---|
| IRIX 6.5.30 IP35 kernel | 1968 | `rtodc` adds `0x7b0` to the BCD year (`kernel.o` `0x2a434`); `wtodc` subtracts it (`0x2aa5c`, `0x2ab84`) | software expectation |
| IP35 PROM 6.210 BaseIO monitor | **1970** | `cpu_get_tod` (`0xc000000013040560`) adds `0x7b2` (`0xc0000000130405c8`); one addition after both layouts | software expectation; 6.211 not read |
| OpenBSD | 1968 on IP35, 1970 on IP27 | `dsrtc.c` lines 173 to 174 and 213 to 214 (`POSIX_BASE_YEAR - 2` when the system type is IP35) | software expectation (driver) |
| 2015 Linux IP35 port | 1968 | `drivers/rtc/rtc-ioc4.c` adds 68 to the year since 1900 | software expectation (driver) |
| IRIX 6.5.7 IP27 source | 1970 with a correction | the SN kernel clock code | software expectation |

- The IRIX 6.5.7 source explains the choice. The old base of 1970 is not a leap year, so a two-digit-year chip that tracks
  leap years by `year mod 4` drifts one day in every four years from a calendar counted from 1970. The IP27 code keeps a
  correction byte in NVRAM to compensate for clocks written under the old base. Its comment tells new machines with a
  two-digit-year chip to use 1968. The IP35 kernel carries no correction: `rtodc` and `wtodc` call no NVRAM accessor,
  only the `time` variable, `splprof` and `splx`. The leap rule is the full four, hundred and four hundred on the
  full year.
- A clock IRIX set therefore reads two years late in the PROM monitor. The two callers of `cpu_get_tod` were not read, so
  what the monitor does with the value is **unknown**.
- Base 1968 is correct for the chip's own leap logic over its whole two-digit range, 1968 to 2067 (1968 plus a two-digit year divisible by four is a leap
  year).

## Byte lanes

- IRIX, the PROM and OpenBSD use byte loads and stores at natural offsets from `+0x80000` (`lbu` and `sb` at `base + 0x7ff9` and the
  like), on a big-endian processor. Software expectation.
- The 2015 Linux IP35 port writes its offsets as `0x7ff9 XOR 3` and so on. The platform's `readb` XORs byte offsets with 3 again, so the
  access lands at the natural offset (the file's comment says it compensates one layer of mangling). It confirms that the
  byte bus follows the same lane rule as the UARTs; it does not independently measure it.
- A little-endian processor therefore reaches the byte at natural offset `a` with a byte access at `a XOR 3`, as for the
  UART block ([byte-lanes page](byte-lanes.md)). **Inferred.** No Itanium code reads this window, so there is no
  little-endian reading.
- Width. Every access in IRIX, the PROM and OpenBSD is a byte. Whether the window takes wider accesses is **unknown**.

## Unknown

- The part number, size, battery and package on an IO9 (Origin 350, Onyx 350 and Tezro share the board family).
- Reset and first-power contents of the part.
- The year base in PROM 6.211.
- Whether the byte bus decodes halfword or word accesses.

## Sources

- IP35 `kernel.o` (sha256 `2e847fdc...`), IP35 PROM `ip35prom.img` 6.210 (sha256 `d74b4b7e...`, BaseIO monitor ELF at image offset
  `0x8cbb0`, sha256 of the decompressed ELF `f903b3ce...`). Disassembled with the repository's toolchain; no decompiler needed.
- IRIX 6.5.7 source tree: the SN kernel clock code and its header (IP27 clock, for the history), the clock header (`YRREF`).
- OpenBSD sgi sources at `7011342f6a72`: `sys/arch/sgi/dev/dsrtc.c`, `sys/arch/sgi/pci/iof.c`, `iofreg.h`; `sys/dev/ic/mk48txxreg.h`.
- Out-of-tree Linux IP35 port, 2015 (commit `9f613a321ea0`): `drivers/rtc/rtc-ioc4.c`, `mach-ip35/mangle-port.h`.
- Guides 007-4566-001, 007-4564-001, 007-4660-002 (pages above).
