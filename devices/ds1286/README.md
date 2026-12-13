# DS1286 Timekeeper (Indy, Indigo2)

The IP22 and IP28 boards keep their time of day in a Dallas DS1286 Timekeeper: a clock and a
calendar on eight byte-wide registers, mapped four bytes apart in the board's address space. This page
covers only the year: what IRIX adds to and subtracts from the calendar year when it reads and writes
the chip, and whether a century or a correction byte takes part. The register contract is not
transcribed here.

Labels follow the repository's rules. **Established** means the shipped binary's code states it, or a
public driver does. **Inferred** means a reasoned reading of that code. **Unknown** means the sources do
not settle it, with the route that would.

## DS1386 and M48T35 on the Origin 200/2000 (IP27): year pivot and the fresh-chip question

Also called: DS1386, the Origin 200/2000 BaseIO Timekeeper, the M48T35. These boards keep the time of day in one byte-wide part on the IOC3 byte bus (select 0, a 32 KB non-volatile RAM with the clock in its top bytes; see the [IOC3 page](../ioc3/README.md)). The part is either a Dallas DS1386 or an SGS-Thomson M48T35; IRIX and the PROM tell them apart at run time. There is no DS1687 on these boards (the DS1687 is on the Octane, see [DS1685](../ds1685/README.md)).

- **Year pivot: none.** Both the PROM and the IRIX 6.5.7 kernel read a two-digit BCD year byte and add 1970, so 00 to 99 mean 1970 to 2069; the kernel writes `year - 1970`. There is no century byte and no window. The kernel then compensates for the chip's own leap-year counting (it assumes the chip treats 1970 as year 0, which is not a leap year) using a one-bit record in non-volatile memory of which part of the leap cycle the chip was last written in; if that record is missing it assumes the current cycle, prints a warning telling the operator to check the date and keeps the time. A later IP35 kernel uses 1968 instead (see the year-base table above); the IP27 6.5.30 kernel was not read here. **Established** (IRIX 6.5.7 source; PROM source).
- **How the part is told apart.** With updates frozen (control byte, offset `0xb`, set to 0) a value of `0xff` is written to the day byte (offset 6) and updates are re-enabled (`0x80`); if `0xff` reads back the part is an M48T35 (a plain RAM byte there, its clock registers are at `0x7ff8` to `0x7fff`), otherwise a DS1386 (whose day register keeps only three bits). Seconds, minutes, hours, date, month and year sit at offsets 1, 2, 4, 8, 9 and 10 on the DS1386 (day of week at 6); the M48T35 reads are bracketed by setting and clearing a read-protect bit (`0x40`) in its control byte at `0x7ff8`, writes by a write-enable bit (`0x80`). **Established.**
- **Fresh or blank part.** No image is needed. The PROM and kernel read the time registers raw: there is no validity or battery-flag check on the DS1386 path. Reading a zeroed part gives seconds, minutes and hours of 0, and day and month of 0, which pass the kernel's range checks (it only rejects seconds or minutes above 59, hours above 23, day above 31 or month above 12 and then substitutes 18 May 1998 with a warning). A part with a bad time is therefore harmless to boot. The datasheet leaves register contents undefined at power-up. **Established** for the software side; the contents of a new part are **unknown** (settled by a power-up read on hardware).

## Sources

- **IRIX 6.5-base, `usr/cpu/sysgen/IP22boot/kernel.o`** (ELF32 big-endian MIPS), routines `rtodc` at
  `0x7e80` and `wtodc` at `0x8104`.
- **IRIX 6.5-base, `usr/cpu/sysgen/IP28boot/kernel.o`** (ELF64), routines `rtodc` at `0x6eb0` and
  `wtodc` at `0x7078`.
- **Linux, `drivers/rtc/rtc-ds1286.c`** (public driver, Linux 5.3, commit `4d856f72c10e`). Its `ds1286_read_time` and `ds1286_set_time` are the cross-check below.
- The IRIX 6.5.30 IP22 and IP28 sysgen trees do not carry these objects (6.5.30 has a one-file
  `IP22boot`, and no `IP28boot`). The 6.5-base objects and the 6.5.22 IP22 object are the ones read, and the three stock PROMs.
- The DS1286 datasheet is not in the Library, so no register-level fact here comes from it.

Disassembly was made with a MIPS objdump.

## Access window (established from the code)

The IP22 kernel reaches the chip through kseg1 at `0xbfbe0000`. Each register is a 32-bit word on a
four-byte stride. The offsets the write routine stores to, with the byte it stores in the
`rtodc`/`wtodc` buffer:

| Offset | Buffer byte | Content |
|---|---|---|
| `0x04` | 0 | seconds |
| `0x08` | 1 | minutes |
| `0x10` | 2 | hours (masked with `0x3f` on write) |
| `0x18` | 6 | day of week |
| `0x20` | 3 | day of month |
| `0x24` | 4 | month |
| `0x28` | 5 | year, two digits |
| `0x2c` | none | control: `wtodc` clears bit 7 before the writes and sets it after |

The year is one BCD byte. There is no century register in this window and the routines never read a
century.

## The year base

| Software | Read: chip year to calendar year | Write: calendar year to chip year | Rating |
|---|---|---|---|
| IRIX 6.5-base, IP28 | `1940 + yy`, for every `yy` in 0 to 99 | `year - 1940`, then BCD | established |
| IRIX 6.5-base, IP22 | `1970 + yy` when `yy < 45`; `1940 + yy` when `yy >= 45` | `year - g` (see below); on the non-miniroot path a `yy < 45` read rewrites `yy + 30`, which is `year - 1940` | read established; write inferred |
| Linux `rtc-ds1286` | `yy + 70` when `yy < 45`; `yy + 40` otherwise, as `tm_year` | `year - 1940`, minus 100 when that is 100 or more | established as software |

### IP28

- **Established.** `rtodc` adds 1940 to the decoded year (`addiu a6,a7,1940` at `0x6f64`; the leap
  test starts from it, and the loop counts down from `year - 1`, `addiu ...,1939` at `0x7008`).
  `wtodc` writes `year - 1940` as BCD (`addiu v1,a5,-1940` at `0x7240`). The round trip is consistent.
- **Established.** There is no pivot and no stored correction. Neither routine reads a century or a
  gp-relative word for the year.
- **Established.** For calendar year 2040, `wtodc` computes `year - 1940 = 100` and emits BCD `0xa0`
  with no wrap. `rtodc` decodes `0xa0` as 100, so the code round-trips 2040. Linux wraps to `yy = 0`
  instead and reads 1940. What the chip does with `0xa0` is **unknown**.

### IP22

- **Established.** `rtodc` tests `yy < 45` (`sltiu at,a4,45` at `0x7f50`). Below 45 it sets the
  decoded year to `yy + 30` and counts years from 1970, so the result is `1970 + yy`. At 45 and above
  it counts from 1940, so the result is `1940 + yy`. Linux's read path (`tm_year < 45` gets `+30`,
  then `+40` for all) gives the same two results. The two kernels agree on every read.
- **Established.** The pivot is 45. Calendar years 1970 to 2039 are readable. Years 1985 to 2014 come
  from two byte values (`yy` 15 to 44 through the 1970 base, `yy` 45 to 74 through the 1940 base);
  1970 to 1984 and 2015 to 2039 come from one each.
- **Established.** On the path where the miniroot flag byte is zero, a `yy < 45` read rewrites the year
  byte as `yy + 30` in BCD (`addiu a5,a4,30`, then the write-back at `0x80b8`). That is `year - 1940`
  for those years, the same convention IP28 and Linux write.
- **Established.** On the path where the miniroot flag is set, `rtodc` stores the constant 1970 into a
  gp-relative word (`sw at,-32652(gp)` at `0x7f70`). The word has no name in `kernel.o`.
- **Established.** `wtodc` writes `year - g`, loading the gp-relative word (`lw v1,-32652(gp)` at
  `0x8334`, then `subu v1,a5,v1`). Both it and the miniroot store at `0x7f70` carry a `.sdata`
  relocation. The same immediate also appears at `0xaba8`, `0xabd8` and `0xad48` with a `.sbss`
  relocation, where it holds a clock-interrupt pointer. Whether those are the same word depends on
  the link, which this object does not show.
- **Inferred.** In normal operation the chip holds `year - 1940`, because a read rewrites years before
  2015 into that form and Linux writes `year - 1940` too. The 6.5.22 object settles the value of `g`
  (next section): it is 1940 outside the miniroot.

## IRIX 6.5.22 and the stock PROMs

- **IRIX 6.5.22 IP22 `kernel.o`** (`IP22boot`, sha256 `f41fddca9da2e0888aeef95383ec785fd7c4b4feb63df00a684b2f9ce61e7c80`), `rtodc` at `0x7b4c`,
  `wtodc` at `0x7da4`. **Established.** The code matches the 6.5-base reading: `yy < 45` (`sltiu` at `0x7c08`) gets `+30`, the
  year is `yy' + 1940` (`addiu` at `0x7c5c`), and with the miniroot flag clear a `yy < 45` read writes `yy + 30` back as BCD (`0x7d64` to `0x7d88`).
  With the flag set it stores 1970 into the gp word instead (`0x7c40`).
- **`g` is 1940 outside the miniroot.** The word `wtodc` subtracts (`0x7f94`, then `subu` at `0x7f98`) is `.sdata` offset `0x64`: the gp-relative
  displacement `-32652` plus the object's gp value `0x7ff0` (`.reginfo`). The initialised `.sdata` image holds `0x00000794` there. So
  `wtodc` writes `year - 1940` as BCD in normal operation and `year - 1970` in the miniroot, and a year of 2015 or later writes a valid byte
  (2015 to 2039 give 75 to 99). **Established** for 6.5.22. The clock-interrupt pointer that shares the displacement
  is in `.sbss`, so it is a different word. This closes the first open question and the 2015 question above for 6.5.22.
- **The two bases agree after the first read.** A chip byte below `0x45` that IRIX reads as `1970 + yy` is rewritten to `yy + 30`, which the
  PROM reads as `1940 + (yy + 30)`: the same year. A clock set by the PROM or by Linux (`year - 1940`) reads the same under IRIX for 1985 to 2039.
  A chip last written by the miniroot holds `year - 1970`; the PROM reads a byte below `0x45` of that kind 30 years early.
- **PROMs (IP22 5.3 Rev E, IP24 5.3 Rev B10, IP28 6.2 Rev A).** **Established** for IP22 and IP24; IP28 has the matching `1940` constant at `0xbfc2ab70`
  and was not read further. The clock window is `0xbfbe0000`, a 32-bit store or load per register, the same word offsets as above.
  - Read (IP22 `0xbfc0dfe8`, caller `0xbfc0d980`): the year register is read whole, decoded as BCD and added to **1940** (`addiu` at `0xbfc0db00`).
    There is no pivot and no rewrite. IP24 has the same code (`0xbfc0d4e0`).
  - Write (`0xbfc0dba8`): `year - 1940` (`addiu` at `0xbfc0dbc4`), then BCD. A year of 2040 or later gives a value of 100 or more and an invalid byte.
  - Reset of an invalid clock ("Warning: time invalid, resetting clock to epoch.", routine `0xbfc0df90`): writes 12 July 1993 10:00:00 with year byte `0x53`
    (53 + 1940 = 1993). This is the PROM's evidence that its base is 1940.
  - The `date [mmddhhmm[ccyy|yy][.ss]]` command (handler `0xbfc125f8`; it calls the parser `0xbfc12260` at `0xbfc12688`, then the write routine `0xbfc0dba8`).
    **Established** (whole parser read). A four-digit year is used as typed (`cc * 100 + yy`, no base added). A two-digit year `yy` is compared with 70 by `slti at,a0,70`
    (`0xbfc12538`, in the delay slot of the `beqz` at `0xbfc12534`). The `beqz at` at `0xbfc125b4` carries `li v0,1900` in its delay slot (`0xbfc125b8`), which runs
    whether or not the branch is taken. At 70 or above the branch goes to `0xbfc125c4` with v0 = 1900. Below 70 it falls through to the `b` at `0xbfc125bc`, whose delay slot
    (`li v0,2000`, `0xbfc125c0`) overwrites 1900. The code then adds v0 to `yy`: 00 to 69 become 2000 to 2069 and 70 to 99 become 1970 to 1999. IP24 has the same layout
    (`slti` at `0xbfc11c28`, `li` 1900 in the `beqz` delay slot at `0xbfc11ca8`, `li` 2000 in the `b` delay slot at `0xbfc11cb0`).
- **Naming.** Other pages call the part a DS1386. The clock registers above are the DS1286's; no datasheet was used for this pass.

## Leap years and the epoch

- **Established.** Both routines count years from 1970. The leap test is `year & 3` only. There is no
  divide-by-100 or divide-by-400 step on either platform.
- **Inferred.** Inside the windows above, `mod 4` and the Gregorian rule agree, because 2100 lies
  outside them. The mismatch starts at 2100.
- **Established.** The epoch of 1970 is the same as the Unix epoch. The calendar loop starts there, and
  so does the year that `wtodc` counts up from.

## Cross-checks

- **Linux.** The read path matches IRIX on both platforms (table above). The write path matches IRIX
  IP28 and the IRIX IP22 normal-mode rewrite for 1940 to 2039. Linux wraps 2040 to 1940 and IRIX IP28 does not. Linux writes `year - 1940` without the gp word, so Linux
  never depends on `g`.
- **OpenBSD and NetBSD.** Not checked in this pass. Route: their DS1286 or Timekeeper drivers for the
  base they use on IP22 and IP28.
- **IP35 (for comparison, not a DS1286 part).** The IP35 IOC4 base of 1968 is on
  [the IOC4 clock page](../ioc4/bytebus-clock.md). This pass confirmed its `rtodc` constant
  (`addiu a5,v0,1968` at kernel.o `0x2a434`). It did not re-check the `wtodc` subtraction.

## Open questions

1. **The gp word that IP22 `wtodc` subtracts.** Settled for the 6.5.22 object (next section). The 6.5-base
   object was not re-read, so that it agrees is inferred.
2. **Register names.** The address-to-name mapping above is the order the routines use, not a datasheet
   fact. Route: the DS1286 datasheet, which the Library does not hold.
3. **Control bit 7 at `0x2c`.** The routines use it as a transfer or write-enable. Its exact function
   is inferred from the Linux `RTC_TE` use, and the Linux header that gives its value was not read.
