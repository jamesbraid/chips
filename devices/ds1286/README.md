# DS1286 Timekeeper (Indy, Indigo2)

The IP22, IP24 and IP28 boards keep their time of day in a Dallas Timekeeper: a clock and a
calendar, an alarm, a watchdog and battery RAM on byte-wide registers, mapped four bytes
apart in the board's address space. The IP28 Indigo2 carries the 64-register DS1286 (50 bytes of RAM), the IP22 Indigo2 is inferred to, and the Indy carries the DS1386
with 8 KiB ([Revisions and board variants](#revisions-and-board-variants)). This page gives the register map and behaviour from the data sheet,
how IRIX and the PROM drive the chip, and in most detail the year: what IRIX adds to and subtracts from
the calendar year when it reads and writes the chip, and whether a century or a correction byte takes part.

Also called: Dallas Watchdog Timekeeper, "the Indy clock", "the Indigo2 clock", "the IP22 RTC", "the TOD chip", "the battery NVRAM clock". The DS1386 is a different, larger part with the same register layout; see
[Revisions and board variants](#revisions-and-board-variants).

The first sections describe the IP22, IP24 and IP28 clock, whose registers are the DS1286's; the next section covers the Origin 200/2000 DS1386 and M48T35, which have their own year rules.

Labels follow the repository's [AGENTS.md](../../AGENTS.md). Here **established** has two scopes. For the chip it is a fact the data sheet states. For the software it is a fact a shipped binary, public IRIX source or a public driver shows, and says what the software does, not what the chip does. **Inferred**
means a reasoned reading. **Unknown** means the sources do not settle it, with the route that would. Only the data sheet sections
(register map, reset values, behaviour, error behaviour, timing) are established; every reading of IRIX, the PROMs or Linux is established.

## DS1386 and M48T35 on the Origin 200/2000 (IP27): year pivot and the fresh-chip question

Also called: DS1386, the Origin 200/2000 BaseIO Timekeeper, the M48T35. These boards keep the time of day in one byte-wide part on the IOC3 byte bus (select 0, a 32 KB non-volatile RAM with the clock in its top bytes; see the [IOC3 page](../ioc3/README.md)). The part is either a Dallas DS1386 or an SGS-Thomson M48T35; IRIX and the PROM tell them apart at run time. There is no DS1687 on these boards (the DS1687 is on the Octane, see [DS1685](../ds1685/README.md)).

- **Year pivot: none.** Both the PROM and the IRIX 6.5.7 kernel read a two-digit BCD year byte and add 1970, so 00 to 99 mean 1970 to 2069; the kernel writes `year - 1970`. There is no century byte and no window. The kernel then compensates for the chip's own leap-year counting (its two-digit year 0 is 1970, which the chip counts as a leap year but 1970 was not) using a one-bit record in non-volatile memory of which part of the leap cycle the chip was last written in; if that record is missing it assumes the current cycle, prints a warning telling the operator to check the date and keeps the time. A later IP35 kernel uses 1968 instead (see [the IOC4 clock page](../ioc4/bytebus-clock.md)). The IP27 6.5.30 kernel agrees for the year: its `rtodc` (`0xc0000000000487b0`) decodes the BCD year byte at offset `0xa` and adds 1970 (`addiu` at `0xc0000000000489ac`), and its `wtodc` (`0xc000000000048e20`) starts its calendar loop at 1970 and writes `year - 1970` (`addiu` at `0xc000000000048ed8`). The routines were read for the year only, not in full. **Established** (IRIX 6.5.7 source; PROM source; 6.5.30 `unix.IP27`).
- **How the part is told apart.** With updates frozen (control byte, offset `0xb`, set to 0) a value of `0xff` is written to the day byte (offset 6) and updates are re-enabled (`0x80`); if `0xff` reads back the part is an M48T35 (a plain RAM byte there, its clock registers are at `0x7ff8` to `0x7fff`), otherwise a DS1386 (whose day register keeps only three bits). Seconds, minutes, hours, date, month and year sit at offsets 1, 2, 4, 8, 9 and 10 on the DS1386 (day of week at 6); the M48T35 reads are bracketed by setting and clearing a read-protect bit (`0x40`) in its control byte at `0x7ff8`, writes by a write-enable bit (`0x80`). **Established.**
- **Fresh or blank part.** No image is needed. The PROM and kernel read the time registers raw: there is no validity or battery-flag check on the DS1386 path. Reading a zeroed part gives seconds, minutes and hours of 0, and day and month of 0, which pass the kernel's range checks (it only rejects seconds or minutes above 59, hours above 23, day above 31 or month above 12 and then substitutes 18 May 1998 with a warning). A part with a bad time is therefore harmless to boot. The datasheet leaves register contents undefined at power-up. **Established** for the software side; the contents of a new part are **unknown** (settled by a power-up read on hardware).
- **Part on the IP29 (Origin 200) board.** A published component-side photograph of the Origin 200 IP29 board (The Retro Web, "sgi-origin-1" image, SHA-256 `e954e6e3b8389e75c3decdda1f53cadfeb21add85e24da673126bac61621be8d`; https://theretroweb.com/motherboard/image/sgi-origin-1-6a784d737f602597049387.jpg) shows a part whose marking is read as `M48T35-70PCI`, most likely `M48T35-70PC1`, the 70 ns PCDIP28 part of ST's ordering table (M48T35 data sheet, Doc ID 2611 rev 10, p. 25). That the Origin 200 board carries an M48T35 rather than a DS1386 is therefore **inferred** from a marking read off a photograph, not read from a board; the other boards' parts, capacities and wiring are **unknown**. A close photograph of the part, or its removal, settles it.

## Sources

- **IRIX 6.5-base, `usr/cpu/sysgen/IP22boot/kernel.o`** (ELF32 big-endian MIPS), routines `rtodc` at
  `0x7e80` and `wtodc` at `0x8104`.
- **IRIX 6.5-base, `usr/cpu/sysgen/IP28boot/kernel.o`** (ELF64), routines `rtodc` at `0x6eb0` and
  `wtodc` at `0x7078`.
- **Linux, `drivers/rtc/rtc-ds1286.c`** (public driver, Linux 5.3, commit `4d856f72c10e`). Its `ds1286_read_time` and `ds1286_set_time` are the cross-check below.
- The IRIX 6.5.30 IP22 and IP28 sysgen trees do not carry these objects (6.5.30 has a one-file
  `IP22boot`, and no `IP28boot`). The 6.5-base objects and the 6.5.22 IP22 object are the ones read, and the three stock PROMs.
- **Dallas Semiconductor DS1286 Watchdog Timekeeper data sheet**, revision 033197, 12 pages (held in the reference library). Page numbers below are its own "n/12"
  footers. The register map, command register, reset, interrupt and timing facts come from it.
- **IRIX 6.5.7 public source**, the DS1286 clock header and the IP22 and IP28 board code (clock access
  function, power-down, auto power-on, bad-clock flag) and the IP22 PROM start-up assembly. Read in my own words.
- **HPC3 Chip Specification**, revision 1.4 (held in the reference library), section 2.6.3.4, for the two clock parts the chip supports.

Disassembly was made with a MIPS objdump.

## Access window (established, from the code)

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
| IRIX 6.5-base, IP22 | `1970 + yy` when `yy < 45`; `1940 + yy` when `yy >= 45` | `year - g` (see below); on the non-miniroot path a `yy < 45` read rewrites `yy + 30`, which is `year - 1940` | established |
| Linux `rtc-ds1286` | `yy + 70` when `yy < 45`; `yy + 40` otherwise, as `tm_year` | `year - 1940`, minus 100 when that is 100 or more | established |

### IP28

- **Established.** `rtodc` adds 1940 to the decoded year (`addiu a6,a7,1940` at `0x6f64`; the leap
  test starts from it, and the loop counts down from `year - 1`, `addiu ...,1939` at `0x7008`).
  `wtodc` writes `year - 1940` as BCD (`addiu v1,a5,-1940` at `0x7240`). The round trip is consistent.
- **Established.** There is no pivot and no stored correction. Neither routine reads a century or a
  gp-relative word for the year.
- **Established.** For calendar year 2040, `wtodc` computes `year - 1940 = 100` and emits BCD `0xa0`
  with no wrap. `rtodc` decodes `0xa0` as 100, so the code round-trips 2040. Linux wraps to `yy = 0`
  instead, which Linux reads back as 1970 and the IP28 kernel as 1940. What the chip does with `0xa0` is **unknown**: the data sheet gives the year as 00 to 99 and does not cover a larger BCD byte; a write of `0xa0` and a read-back on a DS1286 would settle it.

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
- **Established.** In normal operation the chip holds `year - 1940`: a read rewrites years before
  2015 into that form and Linux writes `year - 1940` too. The `.sdata` image of this object holds `0x794`
  (1940) at the word `wtodc` loads (offset `0x64`, from the object's gp value `0x7ff0` and the displacement
  `-32652`), the same place and value as in the 6.5.22 object (next section). The object is in the reference
  root as `6.5-base/usr/cpu/sysgen/IP22boot/kernel.o`.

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
- **Naming.** Other pages call the part a DS1386, which is what the Indy carries. The clock registers above are the DS1286's (the register map below is from its data sheet); the two parts differ only in the RAM after the registers ("Revisions and board variants").

## Leap years and the epoch

- **Established.** Both routines count years from 1970. The leap test is `year & 3` only. There is no
  divide-by-100 or divide-by-400 step on either platform.
- **Inferred.** Inside the windows above, `mod 4` and the Gregorian rule agree, because 2100 lies
  outside them. The mismatch starts at 2100.
- **Established.** The epoch of 1970 is the same as the Unix epoch. The calendar loop starts there, and
  so does the year that `wtodc` counts up from.

## Public drivers and the IP35 base

- **Linux.** The read path matches IRIX on both platforms (table above). The write path matches IRIX
  IP28 and the IRIX IP22 normal-mode rewrite for 1970 to 2039; Linux refuses a year before 1970 and writes 2040 as `yy = 0`, which IRIX IP28 does not. Linux's
  `ds1286_set_time` also writes 0 to the hundredths register and leaves the day of week alone, and both its time routines set TE (command bit 7) around the access
  rather than clear it, so they do not freeze the external registers (established, `drivers/rtc/rtc-ds1286.c`). Linux writes `year - 1940` without the gp word, so Linux
  never depends on `g` (established).
- **OpenBSD and NetBSD** (public drivers, **established**). NetBSD's sgimips clock driver reads a chip year below 45 as `yy + 1970` and otherwise as `yy + 1940`,
  and writes `year - 1970` for calendar years before 1985 and `year - 1940` from 1985, so it follows the IRIX read rule (it has no per-board base). OpenBSD's sgi driver
  picks its base at attach by comparing the firmware's year with the chip's year byte: 1970 or 1940, falling back to 1940 for any other result, and then reads and writes
  `year - base` with no pivot at 45. OpenBSD's comment records that an older Indy PROM (5.1) used 1970 and the 5.3 PROM uses 1940, consistent with the IP22 and IP24 5.3 PROM read above.
- **IP35 (for comparison, not a DS1286 part).** The IP35 IOC4 base of 1968 is on
  [the IOC4 clock page](../ioc4/bytebus-clock.md). The `rtodc` constant is 1968 (established: `addiu a5,v0,1968` at 6.5.30 IP35 `kernel.o` `0x2a434`), and `wtodc` subtracts it (`addiu` of -1968 at `0x2aa5c` and `0x2ab84`, established).

## Register map (data sheet)

**Established** (data sheet figure 2, page 4, and the register text, pages 5 and 6). 64 byte-wide registers, address inputs A0 to A5. On IP22 and
IP28 register `n` is at `0xbfbe0000 + 4n` as a 32-bit word with the data in the low byte (established, "Access window"), which agrees with
every offset in that table.

| Reg | IP22 offset | Content |
|---|---|---|
| 0 | `0x00` | hundredths of a second, BCD |
| 1, 2 | `0x04`, `0x08` | seconds, minutes, BCD |
| 3 | `0x0c` | minutes alarm, bit 7 = mask |
| 4 | `0x10` | hours: bit 6 = 12/24, bit 5 = AM/PM or second ten-hours bit |
| 5 | `0x14` | hours alarm, bit 7 = mask |
| 6 | `0x18` | day of week 1 to 7 |
| 7 | `0x1c` | day alarm, bit 7 = mask |
| 8 | `0x20` | date 01 to 31 |
| 9 | `0x24` | month: bit 7 EOSC (1 stops the oscillator), bit 6 ESQW (0 drives 1024 Hz on SQW, 1 floats it) |
| A | `0x28` | year 00 to 99 |
| B | `0x2c` | command: bit 7 TE, 6 IPSW, 5 IBH/LO, 4 PU/LVL, 3 WAM, 2 TDM, 1 WAF (ro), 0 TDF (ro) |
| C, D | `0x30`, `0x34` | watchdog alarm hundredths, seconds, BCD 00.01 to 99.99 s |
| E to 3F | `0x38` to `0xfc` | 50 bytes of user RAM |

Unused bits read zero whatever is written (page 5). In the time registers, figure 2 shows eleven such bits: bit 7 of registers 1, 2 and 4, bits 7 to 3 of register 6, bits 7 and 6 of register 8 and bit 5 of register 9 (the page's text says "ten"; this count is from the figure). In the day alarm register they are bits 6 to 3. The IRIX header's structure orders the
registers the same way, so the earlier open question about register names is settled.

## Behaviour (data sheet)

- **Update and freeze.** The external time registers refresh every 10 ms from an internal copy unless TE (command bit 7) is zero or the oscillator is
  off. Writing TE zero freezes the external copy while the internal counters keep running; setting it again loses no time (page 5). This is the
  bit IRIX clears before a read or write and sets after (established, `0x2c` in the access table).
- **Time-of-day alarm.** Mask bits are bit 7 of registers 3, 5 and 7: all zero matches minutes, hours and day, mask the day for a daily alarm,
  mask hours and day for hourly, all three for once a minute (figure 3, page 6). TDF sets when the alarm matches and clears when any alarm register is
  read or written.
- **Watchdog.** Registers C and D hold a countdown from 0.01 to 99.99 s. Any access to either register reloads the count and clears WAF and the
  interrupt; at zero the output goes active and then repeats; writing zero to both disables it (page 5).
- **Interrupt outputs.** INTA and INTB are open drain. TDM and WAM (command bits 2 and 3) mask the two sources; PU/LVL selects a 3 ms pulse or a
  level; IBH/LO makes INTB source or sink; IPSW (bit 6) says INTA is the time-of-day output when one and the watchdog output when zero, and
  swaps them live when changed (page 6).
- **Oscillator.** EOSC is shipped set (oscillator off) and the user turns it on at initialisation (page 5).

## Reset values

**Established** (page 5): only one initial state is stated, the oscillator-off bit EOSC in the month register, set as shipped. The data sheet gives no
power-up value for any other register, TDF, WAF or the user RAM. There is no reset pin. On power-up normal operation resumes once VCC has been above 4.5 V for 150 ms
(pages 2 and 10).
**Established:** IRIX clears EOSC before every time write and the PROM treats a bad time as "time invalid, resetting clock to epoch"
(see the PROM section above). **Unknown:** the contents of a new or flat-battery part; would be settled by a read of a power-cycled part on hardware.

## Bring-up sequence

**Established** (IP22 kernel clock access function, `wtodc` path): clear EOSC in the month register, clear TE, store seconds, minutes,
hours masked `0x3f` (24-hour mode), date, month, year and day of week, set TE. The store to the month register is the BCD month, so it also leaves
EOSC and ESQW zero. The PROM's write routine (`0xbfc0dba8` on IP22, the store loop at `0xbfc0e084`; IP22 5.3 Rev E, read in full) uses the same order, with one difference at the start: it clears
EOSC in the month register first, then TE, then stores seconds, minutes, hours (masked `0x3f`), date, month, year and day of week, sets TE, and finally rewrites user RAM
byte 0 with only bit 0 kept, leaving the bad-clock flag and clearing the other bits. IRIX's write path matches up to and including setting TE (IRIX 6.5.7 source) and then clears the flag instead. The read path clears TE, reads the seven fields, sets TE.
Nothing else is configured: the alarm, watchdog and interrupt control bits are touched only by the power-down and auto power-on code below.

## Interrupts and the alarm

**Established:** the IP22 and IP28 board code touches the command register in three places, and a search of those files found no interrupt handler for the chip.
Power-down: set WAM and zero registers C and D ("so the machine knows it was turned off"), then repeat a store to the front-panel power register
while polling TDF; if the alarm has fired, set TDM, read the hours alarm register to clear it and try again. Auto power-on (`syssgi` auto power-on
request): write the minutes, hours and day alarm registers, set IPSW (INTA is the time-of-day output) and clear TDM. The PROM's reset code does the
same watchdog and alarm cleanup on a power switch interrupt. Where INTA and INTB go is **Unknown** ("Board wiring").

## Error behaviour

**Established** (pages 2 and 7): below about 4.25 V the chip write-protects the registers and ignores all inputs; the oscillator, alarms and
interrupt outputs keep running on the lithium cell; pull-ups on INTA and INTB must not exceed 3.0 V in battery backup. TDF and WAF are read-only. There is no battery-low flag
on this part. Reads or writes made while the counters transfer can return mixed data unless TE is used (page 5). **Established:**
the kernel flags a bad clock in user RAM byte 0 bit 0 ("Battery RAM use") and prints a warning; the PROM validates the fields and rewrites 12 July
1993.

## Timing and ordering

**Established:** 10 ms update period, alarm check at the 99 to 00 hundredths transition, 150 ms after VCC rises above 4.5 V before the first access,
interrupt pulse of at least 3 ms in pulse mode, access time 150 ns (pages 5, 6, 8 and 10). **Established:** the kernel brackets every
access with TE and runs it at raised interrupt priority; a store to TE must reach the chip before the field stores, so the sequence is
order-sensitive. The HPC3 generates the bus cycle.

## Errata and driver workarounds

The data sheet lists no errata. Workarounds in IRIX, all **established**: the year is stored as years since 1940 so that the chip's own
leap-year logic, which the data sheet only says is correct to 2100, lines up with real leap years (the IRIX source comment says a 1970 base made
the chip treat 1994 as a leap year); the one-time rewrite of a year byte below 45 to the 1940 base, skipped in the miniroot; the hour read masked
to `0x3f` and written in 24-hour form; the day of week repaired at boot when it disagrees with the calendar; and, for the R4400, the PROM's
reset-loop guard in battery RAM ("Battery RAM use"). The year details are in "The year base" and "IRIX 6.5.22 and the stock PROMs".

## Battery RAM use

**Established** (IRIX 6.5.7 board code and IP22 PROM assembly): user RAM byte 0 bit 0 is the "clock date invalid" flag the kernel sets on
a lost battery or a file-system time ahead of the clock and clears on a successful write; user RAM byte 2 is the PROM's "reset in progress" flag
that stops the R4400 workaround reset from looping. The 6.5.7 source agrees with the PROM reading: its header names byte 0 bit 0 the invalid flag, byte 1 the IP26 secondary-cache size record and byte 2 a "resetting the system" marker, so the 5.3 PROM and the 6.5.7 source use the bytes the same way (established). On boards without the 93CS56 EEPROM the PROM environment also lives in the battery RAM (the DS1386 path on the
[IP22 PROM environment page](../../software/firmware/ip22/prom-environment.md)).

## Revisions and board variants

The DS1286 is the 64-register part. The DS1386 is the same part with up to 32 KiB of battery RAM, and the HPC3 has a separate chip select
for the 32 KiB window (HPC3 spec revision 1.4, p. 26, **established**). The IRIX clock header says it is register-compatible and puts its
extra RAM after the 64 registers (**established**, 6.5.7 source). No DS1386 data sheet is held, so the behaviour on this page is the DS1286's.

| Board | Part | Evidence |
|---|---|---|
| Indy (IP24) | DS1386-8K-150 | Marking on a published photograph of an Indy board (eBay listing 147405357044, Library `photos/ebay-indy-motherboard-147405357044/i1-01.jpg`); the IP24 PROM keeps its environment at offset `0x100`, past the DS1286's 64 registers ([IP22 PROM environment](../../software/firmware/ip22/prom-environment.md#ds1386-path-in-the-ip24-image)). **established** for that board |
| Indigo2 IP28 (030-0978-002) | DS1286 | Marking on a published photograph (Library `photos/ordispare-indigo2-ip28-motherboard/16840-top.jpg`). **established** for that board |
| Indigo2 IP22 | DS1286 | **inferred**: like IP28 it keeps the environment in the serial EEPROM; a close photograph of the chip on an IP22 board would settle it |

The Origin 200 and 2000 part is covered in the IP27 section above.

## Board wiring

IP22, IP24 and IP28 reach the chip through the HPC3 external bus at physical `0x1fbe0000`, word stride, low byte lane (the PROM's path test uses byte
accesses at `+4n+3`). **Unknown:** where INTA, INTB and SQW go (the power-supply or reset logic on the evidence of the power-down code, an
inference); would be settled by an IP22 or IP24 schematic.

## Open questions

1. **The gp word that IP22 `wtodc` subtracts.** Settled for the 6.5.22 object (above) and the 6.5-base object: both hold 1940 in `.sdata` at offset `0x64`, and the miniroot read path stores 1970 there. The 6.5.7 source initialises it the same way (established, source).
2. **Register names.** Settled by the data sheet register map above; the routines' offsets match it.
3. **Control bit 7 at `0x2c`.** Settled: it is TE, the transfer enable (data sheet page 5). IRIX clears it to freeze the
   external registers and sets it to release them.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map (data sheet)](#register-map-data-sheet) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts and the alarm](#interrupts-and-the-alarm) |
| DMA and descriptor formats | Not applicable: the chip is a byte-wide memory-style peripheral with no request pin or bus master (pin list, page 1) |
| byte order | [Access window](#access-window-established-from-the-code) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revisions and board variants](#revisions-and-board-variants) |
| software expectations | [The year base](#the-year-base) |
| pixel formats and arithmetic | Not applicable: the chip stores calendar fields, not pixels |
| algorithms | [Leap years and the epoch](#leap-years-and-the-epoch) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 4 gaps fixed, 5 hardware-only, 0 model approximations listed below.
