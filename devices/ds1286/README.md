# DS1286 Timekeeper (Indy, Indigo2)

The IP22 and IP28 boards keep their time of day in a Dallas DS1286 Timekeeper: a clock and a
calendar on eight byte-wide registers, mapped four bytes apart in the board's address space. This page
covers only the year: what IRIX adds to and subtracts from the calendar year when it reads and writes
the chip, and whether a century or a correction byte takes part. The register contract is not
transcribed here.

Labels follow the repository's rules. **Established** means the shipped binary's code states it, or a
public driver does. **Inferred** means a reasoned reading of that code. **Unknown** means the sources do
not settle it, with the route that would.

## Sources

- **IRIX 6.5-base, `usr/cpu/sysgen/IP22boot/kernel.o`** (ELF32 big-endian MIPS), routines `rtodc` at
  `0x7e80` and `wtodc` at `0x8104`.
- **IRIX 6.5-base, `usr/cpu/sysgen/IP28boot/kernel.o`** (ELF64), routines `rtodc` at `0x6eb0` and
  `wtodc` at `0x7078`.
- **Linux, `drivers/rtc/rtc-ds1286.c`** (public driver, Library root `linux`, revision not recorded by
  the Library). Its `ds1286_read_time` and `ds1286_set_time` are the cross-check below.
- The IRIX 6.5.30 IP22 and IP28 sysgen trees do not carry these objects (6.5.30 has a one-file
  `IP22boot`, and no `IP28boot`). The 6.5-base objects are the only ones read.
- The DS1286 datasheet is not in the Library, so no register-level fact here comes from it.

Disassembly was made with the MIPS objdump in the toolchain container (`retools/tools/re-run`).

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
  2015 into that form and Linux writes `year - 1940` too. The value of `g` that `wtodc` uses in normal
  operation is **unknown**. The kernel object does not set it, so it must come from its initial data or
  from another object.
- **Unknown.** Whether the kernel as shipped writes a correct year for 2015 and later. With `g = 0`
  the BCD conversion takes a four-digit value and produces an invalid byte, so the answer depends on `g`.
  Route: the writer of the gp word in the other IP22 objects, or a boot with the clock set to a
  known date and the register read back.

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

1. **The gp word that IP22 `wtodc` subtracts.** Its initial value and the other writers are unknown.
   Route: find the word's definition in the other IP22 sysgen objects, or run a read of the year byte
   after a `wtodc` on a known date.
2. **Register names.** The address-to-name mapping above is the order the routines use, not a datasheet
   fact. Route: the DS1286 datasheet, which the Library does not hold.
3. **Control bit 7 at `0x2c`.** The routines use it as a transfer or write-enable. Its exact function
   is inferred from the Linux `RTC_TE` use, and the Linux header that gives its value was not read.
