# DS1744 nonvolatile timekeeping SRAM

Also called: DS1744P, DS1744W, the M48T35-class Timekeeper, "the IO9 NVRAM", "the IO9 clock", "the Origin 350, Onyx 350 and Tezro time-of-day clock" (whichever package is fitted is unknown).

The DS1744 is a 32 KiB byte-wide battery-backed SRAM with a clock in its top eight bytes. The
register facts the sources state are in `devices/ds1744/registers.toml`, and the generated reference is
`devices/ds1744/registers.md`. This page holds what that unit does not carry.

Each fact carries one label. **Established** means the manufacturer specification states it, as the
source records it; what software does is **established**. **Inferred** means arithmetic on an established fact. **Unknown** means the sources
do not settle it, with the route that would. No fact here was measured on a board.

## Sources

- **Analog Devices/Maxim DS1744 nonvolatile timekeeping SRAM datasheet**, document 19-5502, revision
  6/13, 16 pages. Page numbers are the datasheet's own
  "n of 16" numbers: the package and pin list are on pages 1 to 3, the clock reads on page 4 and the register
  map (Table 2) on page 6.

## Package and interface (established)

- The DS1744 comes in a 28-pin encapsulated package. The DS1744P comes in a 34-pin PowerCap module
  with a separate battery-and-crystal PowerCap.
- Both expose the same byte-wide memory and clock interface.
- Fifteen address inputs select one of 32,768 bytes.
- No DMA request and no interrupt output. The pinout and the register map show no interrupt register. The 34-pin DS1744P adds an open-drain power-fail reset output, RST (pin 4, page 2), which is not a
  register or an interrupt source in the data sheet.

## Clock and calendar (established, with a gap)

- The clock occupies the top eight bytes of the chip (page 1, page 3). The register unit records those
  positions only. Table 2 (page 6) gives the order: `0x7ff8` century with the read bit `R` in bit 6 and
  the write bit `W` in bit 7, `0x7ff9` seconds with the oscillator stop bit `OSC` in bit 7, `0x7ffa` minutes,
  `0x7ffb` hours, `0x7ffc` day, `0x7ffd` date, `0x7ffe` month, `0x7fff` year. The values are BCD in 24-hour form
  (page 3).
- The day register, at `0x7ffc`, carries a battery voltage-level flag in bit 7, `BF`, and a frequency test
  bit `FT` in bit 6 (Table 2, page 6). With FT set and the oscillator running, the seconds register's LSB toggles at 512 Hz (page 5).
- The layout is the DS1742's with the base moved to `0x7ff8`; Table 2 lists the fields in order. Unused bits (`X`) in minutes, hours, day, date and month
  must be written 0 (note under Table 2, page 6):

  | Offset | Content |
  |---|---|
  | `0x7ff8` | Control: bit 7 W, bit 6 R, bits 5 to 0 century, 00 to 39 |
  | `0x7ff9` | Seconds 00 to 59; bit 7 OSC |
  | `0x7ffa` | Minutes 00 to 59 |
  | `0x7ffb` | Hours 00 to 23 |
  | `0x7ffc` | Day 01 to 07; bit 7 BF, bit 6 FT |
  | `0x7ffd` | Date 01 to 31 |
  | `0x7ffe` | Month 01 to 12 |
  | `0x7fff` | Year 00 to 99 |
- The date range is two year digits plus the century byte (`0x7ff8` bits 5:0, 00 to 39), with month-length and
  leap-year correction stated valid to 2100 (page 1; see "Calendar arithmetic").

## Retention and reset (established)

- The specification advertises over ten years of operation without external power (page 1), and gives the life expectancy as 10 years at 25 C with the oscillator running (page 7), from the
  battery. The part ships with its lithium source disconnected, and the source is enabled when `VCC`
  first rises above the power-fail point (page 7).
- The part carries no factory image, checksum, serial number or initial calendar value. The reset
  state of the clock and RAM is therefore unknown.

## Read freeze (established)

- The read freeze bit `R` must stay clear for at least 500 microseconds to guarantee that the visible
  image refreshes, and the image then catches up within one second (page 4).

## IO9 board

What is settled (established): the Origin 350, Onyx 350 and Tezro IO9 carries "NVRAM and time-of-day clock" behind the IOC4 byte bus at select 0 (offset `0x80000`), one part holding both,
and the shipped IP35 PROM keeps its environment in a 32 KiB span there, to `0x7fd0`, with the clock in the top eight bytes at `0x7ff8` to `0x7fff`. That aperture matches a 32 KiB part with a
clock at `0x7ff8` exactly: a DS1744 or an M48T35 fits; a 2 KiB DS1742 would fit only if the board aliases address lines; a 512 KiB DS1747 does not fit (its clock sits at `0x7fff8`). OpenBSD prints
`DS1742W` without probing, so the name identifies nothing. An owner report mentions a replacement "Dallas" part and a SNAPHAT in the IO9, which suits the M48T35 family but names no marking, and a
public photograph of an IO9 (`030-1771-005 Rev A`, labelled -006 in another caption) shows no legible timekeeper marking. The evidence, with the OpenBSD and Linux driver lines and the published
guide pages, is on [the IO9 page](../../platforms/ip53/origin350-io9-nvram-clock.md) and [the IOC4 byte-bus page](../ioc4/bytebus-clock.md).

These are open, and must not be filled from the DS1744 specification alone, or from how a guest's software reads the part:

- Unknown: the fitted package, its native capacity and the board revision; would be settled by a legible close photograph of the package on a labelled IO9 or a revision-matched schematic or parts list.
- Unknown: whether all fifteen address inputs connect directly to the byte bus, and the decode and aliases the board applies inside the 32 KiB span; would be settled by an IO9 schematic or
  continuity evidence for the address lines from select 0 on a labelled board, or a published byte-bus trace.
- Unknown: the contents of fresh physical SRAM and calendar at power-up; would be settled by a measured read after an agreed read-only plan on a revision-specific board.
- Unknown: whether the byte-bus bridge accepts halfword or word accesses to the part. IRIX, the PROM and OpenBSD use bytes only, and [the IOC4 byte-bus page](../ioc4/bytebus-clock.md#byte-lanes) holds no description of the bridge
  that says either way (the IOC4 specification is not held); would be settled by that description or a bus trace.

## Reset values

**Established** (datasheet pages 7, 13 and 14): ships with the lithium source disconnected and connects it when VCC first exceeds VPF; a read after VCC is above VPF waits up to tREC, 35 ms; on the DS1744P
RST is driven active while VCC is below VPF. No initial value is stated for the clock registers, OSC or the RAM. Unknown: the initial register contents of a fresh part; would be settled by the
measured read named under "IO9 board".

## Bring-up sequence

**Established** (pages 4 to 6; the setting-the-clock section was replaced in revision 6/13): to set the clock set W (control bit 7), load the eight registers, then write 00h to the control register,
which clears W, loads the century bits from that write and transfers the new values; to read set R (bit 6), read, then write 00h; to start a stopped oscillator clear OSC (seconds bit 7). A control write that sets W or R ignores the century bits it carries and leaves the stored century alone (page 5). The unused X
bits must be written 0. Unknown: whether a clock register write with W clear, or an OSC write without the W handshake, takes effect; the datasheet loads the registers only between a W set and clear.
Would be settled by writing a seconds value with W clear on a revision-matched part and reading it back. Also unknown: whether the part advances the day-of-week register; the same part would settle it. **Established:** OpenBSD's clock access on the IO9 sets and clears these bits by read-modify-write of the control byte ([DS1742W](../ds1742/README.md#bring-up-sequence)).

**Established**, IRIX 6.5.30 IP35 on the IOC4 (`kernel.o`, IP35boot, sha256 `2e847fdc...`): `rtodc` writes 40h to `0x7ff8`, reads seconds, minutes, hours, date, month and year, then writes 00h (`0x2a65c` to `0x2a720`).
`wtodc` writes 80h to `0x7ff8`, then seconds, minutes, hours, 00h to the day byte, date, month and year, then 00h to `0x7ff8` (`0x2abac` to `0x2ac04`). **Inferred** from page 5: every IRIX set therefore leaves the century at 00.
The day value 00 is outside the 01 to 07 range of Table 2. Unknown: what the part stores and later shows for day 00; would be settled by that write and a read-back on a revision-matched part.
The IP35 PROM monitor first writes bytes `0x0b` and `0x06` to probe the clock layout, which on this part are RAM cells ([PROM clock page](../../software/firmware/ip35/prom-tod-clock.md)).

## Byte order and the byte bus

**Established:** one byte per address, BCD fields, no multi-byte value. **Established:** byte accesses at natural offsets on a big-endian host. **Inferred:** offset XOR 3 on a little-endian host
([IOC4 byte lanes](../ioc4/bytebus-clock.md#byte-lanes)).

## Error behaviour

**Established** (pages 3, 5, 6 and 7): VCC below VPF deselects the part and blocks all access; BF (day bit 7) reads one while the cell is healthy and zero when it is exhausted, and neither clock nor RAM
is then trustworthy; BF is not writable; OSC set means the oscillator is stopped.

## Timing and ordering

**Established** (pages 4, 5, 13 and 14): R or W stays set across the whole access; R must be clear for at least 500 microseconds for the registers to refresh, and the image catches up within a second; W loads on
clear; tREC 35 ms after VPF (5 V and 3.3 V parts); the clock counts on its internal copy while frozen.

## Revision differences

The 5 V DS1744 and 3.3 V DS1744W, in a 28-pin EDIP and a 34-pin PowerCap (DS1744P, DS1744WP) module with a separate battery and crystal cap, share the register map and differ in VPF, supply and
timing (pages 1, 3, 8 to 14). The datasheet's revision history (page 16) records 9/10, 3/12 and 6/13 (the setting-the-clock rewrite); the DS1742 and DS1747 use the same eight-byte block at their own
tops ("Sibling parts"). Which package is on an IO9 is unknown.

## Calendar arithmetic

**Established:** BCD year 00 to 99 with a century byte 00 to 39 and automatic month-length and leap-year correction valid to 2100 (pages 1 and 3). The part counts two year digits, so the year base
is software's: IRIX 6.5.30 and OpenBSD use 1968 on the IP35 byte bus, the PROM monitor 1970 ([year base](../ioc4/bytebus-clock.md#year-base)).
**Inferred** (arithmetic): the datasheet does not state the leap rule. If the part adds a leap day whenever the two-digit year divides by 4, only a base divisible by 4 keeps its leap years on the real ones. 1968 is, and
1970 is not, so 1968 is the base that suits the part, and a clock set by IRIX reads two years late in the PROM monitor. Unknown: whether the century byte enters the leap rule; would be settled by setting 28 February of year
00 with century 19 on a part and reading the date a day later.
Neither number is a property of the chip.

## Errata and driver workarounds

The datasheet lists no errata. Revision 6/13 replaced the setting-the-clock text (page 16); the earlier text is not held. Under the current text a set that ends by writing 00h also writes century 00, as IRIX does; OpenBSD clears W by
read-modify-write and writes back the century bits it read. **Established:** IRIX's `rtodc` and `wtodc` carry no workaround specific to this part on the IOC4: they skip the layout probe used on the IOC3, and `rtodc` replaces the
whole time with 18 May 1998 when a field is above its range ([which map](../ioc4/bytebus-clock.md#which-map)). The IRIX and PROM year-base disagreement is under "Calendar arithmetic".

## Board wiring

Behind the IOC4 byte bus select 0 on the IO9; address-line wiring, aliases and the fitted package are open ("IO9 board"). The part has no interrupt or DMA line to wire. Unknown: whether RST is connected if a DS1744P is fitted; would be settled by an IO9 schematic or continuity
evidence.

## Sibling parts

- The DS1742W, a 2 KiB part in the same family, is described in [DS1742W](../ds1742/README.md). Its clock sits
  at the top eight bytes of its own 2 KiB array and its package and pins differ.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Clock and calendar](#clock-and-calendar-established-with-a-gap) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | Not applicable: the part has no interrupt output or register ([Package and interface](#package-and-interface-established); datasheet pages 1 and 2) |
| DMA and descriptor formats | Not applicable: a byte-wide memory-style part with no bus master or request pin (datasheet page 2) |
| byte order | [Byte order and the byte bus](#byte-order-and-the-byte-bus) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [IO9 board](#io9-board) |
| pixel formats and arithmetic | Not applicable: the part stores calendar fields and RAM, not pixels |
| algorithms | [Calendar arithmetic](#calendar-arithmetic) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 7 gaps fixed, 8 hardware-only, 9 model approximations listed below.

- Part: the machines with an IO9 fit a 32 KiB DS1744, though the IO9 package is unknown.
- Decode: a flat 32 KiB window at IOC4 `0x80000`, with no aliases.
- Fresh part: the oscillator runs, time comes from `-rtc` (year base 1968 where the board policy sets it), BF reads one, RAM is zero.
- Leap rule: Gregorian on century and year digits together.
- Day of week: advanced with the date.
- W release with a bad field or impossible date is rejected; this includes IRIX's day byte 00, so by the model source (not run) an IRIX clock set is dropped.
- While W is set, reads return the staged values; a clock write with W clear is dropped.
- After R clears, the registers catch up at once.
- Accesses wider than a byte are refused.
