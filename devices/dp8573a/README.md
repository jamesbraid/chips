# DP8573A: the Indigo's real-time clock and battery-backed RAM

The Indigo (IP12 with a DP8572A per its schematic; IP20 with an unknown marking, driven as a DP8573A) keeps its time of day in a National Semiconductor DP8573A-family real-time clock: BCD counters from hundredths of a
second to years, compare RAM for an alarm, time save RAM for a rollover-free read, three interrupt sources and a handful of free
RAM bytes. It sits behind the first peripheral controller (HPC1) at physical `0x1fb80e00`, on both the R3000 board (IP12) and the
R4000 board (IP20). The register offsets, bit meanings, grades and `ro`/`w1c` masks are in [`registers.toml`](registers.toml);
the generated reference is [`registers.md`](registers.md). This page holds what the register file cannot say: which part it is,
how software reaches it, what the shipped IP20 PROM and kernel do with it, and what a model must provide for the PROM to get past
its clock check.

Labels follow [AGENTS.md](../../AGENTS.md): **established** is a data sheet page, or a shipped object or the public IRIX source read in full (the grades in `registers.toml` use it that way);
**inferred** is reasoned; **unknown** is unsettled. Prose also tags a fact **software expectation** when it states what shipped software does rather than what the chip does; such a fact is established by the
reading, and its toml grade is `established`. Nothing was measured on a board.

Also called: DP8572A, DP8573, "the Indigo RTC", "the TOD clock", "the battery clock", "the NVRAM clock chip" (the part behind HPC1 at `0x1fb80e00`).

## Which part (software expectation for the software contract, unknown for the board)

The software contract is the **DP8573A**, although the R3000 board's schematic names a DP8572A:

- The shipped clock header and structure are named for the 8573 (`dp8573clk.h`, `struct dp8573_clk`), as are the PROM library
  routines. Two kernel comments say "dp8572/8573" without choosing. NetBSD's clock driver for IP12 and IP20 includes `dp8573areg.h`.
- The 8573A data sheet (National 1993 real-time clock handbook, DP8573A section) lists the same address table the header's
  structure follows: main status at 0, mode and control registers at 1 to 4 under a register-select bit, counters at 5 to 11 with
  day of week at 14, compare RAM at 19 to 24, time save RAM at 25 to 29, RAM at 30 and 31.
- The DP8572A section of the same handbook differs in ways no Indigo code touches: a second 31-byte RAM page selected by main
  status bit 7, two Julian-day counters at 12 and 13 (the 8573A has a RAM byte at 12 and an unexplained two-bit byte at 13), two crystal-select
  bits in the mode register, a low-battery flag in the time save control register, a power-fail delay enable bit there, and a
  few more selectable crystals. Shipped software leaves bit 7 of main status clear, never selects a crystal and never touches
  register 12 or 13, so both parts present the same contract to it. A model that implements the 8573A map is sufficient.
- The part number actually soldered on an Indigo board is not stated by any held file. Unknown. Route: a board photograph or parts list.

## Sources

- **Data sheet**: National Semiconductor, 1993 Real Time Clock Handbook, DP8573A section (address table, main status, periodic flag,
  time save control, real time mode, output mode and interrupt control registers, functional description) and the DP8572A section for
  the differences. Held in the reference library as the DP8572A handbook; page references are to the handbook's own numbering
  (8573A pages 2-71 to 2-82, 8572A pages 2-51 to 2-68).
- **IRIX 6.5 public source tree** (read, never copied): the DP8573 clock header (the register structure and the run, register-select
  and time-save masks), `sys/IP20.h` (`RT_CLOCK_ADDR`, physical `0x1fb80e00`), the IP20 kernel board code (kernel clock routines),
  the PROM's standalone library source (DP8573 clock routines) (the PROM library's clock routines of a later release than the 4.0.5D image), and
  the standalone diagnostic source (IP20 real-time clock test) (the diagnostic that checks the clock against the 8254).
- **IRIX 6.5 IP20 boot object `kernel.o`** (base media, `usr/cpu/sysgen/IP20boot/`); addresses are `.text` offsets of the object as linked
  for relocation, as on the [INT2 page](../int2/README.md). Symbols: `inittodr` `0x4a3c`, `resettodr` `0x4bd8`, `rtodc` `0x4bf4`, `wtodc`
  `0x4df8` (its two static helpers, the clock read at `0x50e0` and write at `0x518c`, have no symbols), the bad-clock flag helpers at
  `0x5254`, `0x526c` and `0x5288`, `chktimedrift` `0x529c`.
- **PROM 070-8116-004**, SGI Version 4.0.5D Rev A IP20, Aug 19 1992 (sha256 `e6e1f1ed...ba97f82f`), addresses in the `0xbfc00000` window. The
  4.0.5G Rev B image (070-8116-005, sha256 `ae35c097...d939bd`) was compared routine by routine in the review; see "4.0.5G and IP12".
- **NetBSD sgimips** `dev/dpclock.c` and `dev/dp8573areg.h`: register names, the 4-byte stride and the lane offset (3 on IP12 and IP20),
  and a time-save read sequence. NetBSD matches the clock at `0x1fb80e00` for both boards (and at `0x1fbc0000` for the older IP6/IP10).


## Window and byte lane (software expectation)

The clock occupies 32 four-byte slots from `0x1fb80e00` to `0x1fb80e7f`, inside the `0x1fb80000` block the HPC1 decodes; the HPC1 owns the
decode and bus timing. Chip register `n` is at `0x1fb80e00 + 4n + 3` for a big-endian CPU (the R4000 Indigo runs big-endian; the header's
`CLK_SHIFT` is 0 on the R4000 board and 24 on the older boards, which means the older boards put the register in the *most* significant
byte, an IP6/IP10 layout the R3000 Indigo does not follow, per NetBSD). `registers.toml` offsets are these `4n+3` values from the base.

Software mixes access widths. The PROM and the IRIX kernel read and write the registers with 32-bit loads and stores at `0x1fb80e00 + 4n`
and use the low byte (`andi 0xff`, a `char` truncation, or the written value is at most 0xff). The PROM's start-up RAM test uses byte
accesses at `+4n+3`. Every shipped reader ignores the upper 24 bits of a word read; one shipped sequence does
`status |= 0x40` as a word read-modify-write, so whatever the upper bits read is written back and must be harmless. How the HPC1
turns a word access into the one-byte peripheral cycle is not stated on the [HPC1 page](../hpc1/README.md), which records only that a one-byte register uses one lane of its 32-bit slot
(software expectation); this page only needs the low byte of the word to reach the chip. Every shipped access is a word at `4n` or a byte at `4n+3`. What an access that does not end on the
lane (a byte or halfword at `4n`, or a halfword at `4n+1`) does is **unknown**: no shipped code makes one and no HPC1 specification is held. A model may refuse it; that is its choice, not a hardware fact.
A bus measurement or the HPC1 specification would settle it.

IP12 uses the same address and stride (the IP12 kernel's accessor and NetBSD agree; the kernel uses 32-bit word accesses at `4n`, below).

## Register map

All offsets are `4n+3`; `registers.md` has the bits. "Both" means the register answers in either register block.

| Chip reg | Offset | Block | Name | Notes |
|---|---|---|---|---|
| 0 | `0x03` | both | main status | interrupt status, power fail, periodic and alarm flags, register-select bit 6 |
| 1 | `0x07` | 1 | real time mode | leap years, 12/24 hour, **start/stop**, standby interrupt |
| 2 | `0x0b` | 1 | output mode | MFO pin function |
| 3 | `0x0f` | 0 | periodic flag | rollover flags, oscillator fail, test enable |
| 3 | `0x0f` | 1 | interrupt control 0 | periodic interrupt enables |
| 4 | `0x13` | 0 | time save control | time save enable |
| 4 | `0x13` | 1 | interrupt control 1 | alarm compare enables, alarm and power-fail enables |
| 5 to 11 | `0x17` to `0x2f` | both | counters | hundredths, seconds, minutes, hours, day of month, month, year (BCD) |
| 12, 13 | `0x33`, `0x37` | both | RAM, and a two-bit byte | unused by Indigo software |
| 14 | `0x3b` | both | day of week | 1 to 7, see Counters |
| 15 to 18 | `0x3f` to `0x4b` | | not present | the structure leaves four unused slots; reads unknown |
| 19 to 24 | `0x4f` to `0x63` | both | compare RAM | seconds, minutes, hours, day of month, month, day of week |
| 25 to 29 | `0x67` to `0x77` | both | time save RAM | seconds, minutes, hours, day of month, month |
| 30, 31 | `0x7b`, `0x7f` | both | RAM; RAM or test mode register | |

Registers 1 and 2 have no block 0 meaning (the data sheet lists them N/A there) and registers 3 and 4 swap between the two roles by main
status bit 6. A model needs two register-select-dependent pairs; everything else is flat. What a read of registers 1 and 2 returns with block 0 selected is **unknown**: the data sheet marks them N/A, and a read on a board would settle it.

## Behaviour a model has to get right

All established from the data sheet unless marked.

- **Register select.** Main status bit 6 selects block 1 for slots 1 to 4. The shipped read routines set it with a read-modify-write (`status |= 0x40`) and
  *leave it set* after reading the mode register; the shipped write routines set it with a plain store of `0x40`. Every sequence clears it by
  writing zero to main status first, which is why that write is always the opening step.
- **12/24-hour mode.** Real time mode bit 2 set selects 12-hour mode with the AM/PM flag in hours bit 7 (data sheet, DP8573A real time mode register and the note under Table III, handbook page 2-81 to 2-82). The public IRIX header names the 24-hour value `RTC_24H` as `0`, a no-op (bit clear), and IRIX and the PROM write mode `0x18 | leap`, so bit 2 is always clear (24-hour). NetBSD's `DP8573A_RT_MODE_1224` comment reads "12(low)/24(high)", which contradicts the data sheet, but its driver code treats a set bit as 12-hour (it masks the hours with `0x1f` and uses the AM/PM test), i.e. agrees with the data sheet; the header comment is the stale part. No shipped software sets the bit, so the model need only keep bit 2 as plain storage that selects the 12-hour decode. Field width (inferred from the BCD ranges the data sheet gives, 1 to 12 and 0 to 23, and the AM/PM flag in bit 7; NetBSD masks the same way): 12-hour mode uses bits 4:0 for the BCD hour plus bit 7; 24-hour mode uses bits 5:0.
- **Counters.** BCD, 10 ms per tick, clocked only while real time mode bit 3 is set. Rollovers: hundredths into seconds at 100, seconds and minutes at 60,
  hours at 24 (or 12 with an AM/PM flag in bit 7), day of week 7 to 1, day of month and month roll to 1. The data sheet gives no weekday for any day-of-week value: software picks which day is 1 and the chip only cycles 1 to 7 (established). IRIX never writes it; NetBSD writes the Unix weekday (0 for Sunday, so it can store 0, outside the counter's range; what the counter does from 0 is unknown). A model needs the cycle, and any day-to-value map it picks is its own choice. Year is a free two-digit counter. The leap-year field (mode bits 1:0)
  counts years since the last leap year; it increments on 31 December and February has 29 days while it reads zero.
- **Start/stop.** With bit 3 clear the counters hold and are writable. Software clears it, writes the counters and sets it again (both the kernel and
  the PROM do exactly this). Setting bit 3 with the oscillator running also clears the oscillator-fail flag (periodic flag bit 6).
  Power-up state per the data sheet: oscillator-fail flag set, start bit clear, everything else random.
- **Time save (latched read).** While time save control bit 7 is set, the five time save bytes continuously copy seconds, minutes, hours, day of month and month. A write that clears the bit freezes them. Software
  writes 0x80 then 0x00, then reads the frozen bytes and the year counter. The data sheet says to clear the time save bytes first because only the bits the counters
  use are latched; the PROM does, the kernel does not. The latched bits are those the counter fields use, so a BCD digit range sets the mask (inferred; the data sheet names no bits): seconds and minutes bits 6:0, hours bits 5:0 and bit 7 (the AM/PM flag), day of month bits 5:0, month bits 4:0. Every other bit keeps its RAM contents.
- **Compare RAM.** A compare byte only participates when its enable bit in interrupt control 1 is set; with the bit clear the comparison counts as equal and
  the byte is plain RAM. All six enables clear (what IRIX and the PROM write) means no alarm ever fires and all six bytes are RAM.
- **Periodic flags** (periodic flag bits 0 to 5) set at each rollover whether or not the matching interrupt is enabled, and clear on any read or any write of the register
  (handbook page 2-77; the register description on page 2-82 calls bits 0 to 5 read-only, so a write only clears them). **Established.** The periodic interrupt flag
  (main status bit 2) sets only for a periodic event whose enable bit in interrupt control 0 is set: disabling the periodic interrupts masks it, though not the
  periodic flag register's bits (page 2-77). Once set it stays set, even if the enables are cleared afterwards, until a one is written to it. The alarm flag
  (bit 3) sets when the enabled compares all match, whether or not the alarm interrupt enable is on (page 2-77, and page 2-82 for the unmasked status bits), and also clears
  by writing one. A model that sets bit 2 on every rollover shows a periodic interrupt that never happens on a chip whose enables are clear.
- **Interrupt output.** Raised by an enabled periodic event, an enabled alarm match or the power-fail input, open-drain; main status bit 0 mirrors it. Whether it goes anywhere on the Indigo is unknown (below).

## What the IRIX kernel does (software expectation, `kernel.o`; header and source agree)

- **Read** (`0x50e0`): write 0 to main status; write 0x80 and then 0 to the time save control register; read the five time save bytes (seconds to month),
  the year counter, then OR 0x40 into main status and read the real time mode byte. The clock counts as running when mode bits 3 or 4 are set (`rtodc` `0x4bf4`:
  `(mode & 0x18) != 0`); otherwise it returns time 0.
- **Write** (`0x518c`): write 0 to main status and to the time save control register; write 0 to the periodic flag register; set main status to 0x40;
  write 0x80 to interrupt control 1 and 0 to the output mode register; clear mode bits 3 and 4; write seconds, minutes, hours, day of month, month and year
  (registers 6 to 11) as BCD; write the mode register as `0x18 | (calendar year mod 4)`, the true leap count (software expectation, matches the public source). The hundredths counter is not written. The year counter holds years since 1970, so for the same date this field is the counter plus 2, mod 4, because 1970 mod 4 is 2.
  Hours are written as 24-hour BCD with mode bit 2 clear.
- **Bad-clock flag** (`0x5254`, `0x526c`, `0x5288`): bit 0 of the hours compare RAM byte (offset `0x57`). `inittodr` (`0x4a3c`) compares the clock with a fixed floor of `0x04000000` seconds (`1 << 26`, 16 February 1972 17:21:04 UTC; the public source's comment says "1988" but the constant is not) and with the file system time. Clock below the floor and not behind the file system: warning "lost battery backup clock" and the flag is set. Clock below the floor and behind the file system: warning "lost battery backup clock--using file system time", the file system time is written back and the flag is set. Clock above the floor but behind the file system: warning "time of day clock behind file system time--resetting time", written back, flag set. A successful `wtodc` (and so `resettodr`) clears it, which is why the set follows the write-back. After those checks a clock more than two days from the file system time prints "clock lost/gained N days", and a set flag prints "CHECK AND RESET THE DATE!". Read in `kernel.o` and matched to the public source (the IP20 kernel board code and the clock header, where `TODRZERO` is defined). This is the only battery-RAM use found in the kernel.
- **Drift check** `chktimedrift` (`0x529c`): the kernel compares `rtodc` to its own time and slews when they differ by more than two seconds.

Nothing in the kernel writes interrupt control 0, the compare enables other than the constant 0x80, or reads main status flags 1 to 3.

## What the 4.0.5D PROM does with the clock

Three pieces of code touch `0x1fb80e00..0x1fb80e77`. All addresses are PROM addresses.

### 1. Start-up RAM test (`0xbfc029f8`, software expectation)

Part of the early power-on test sequence: reads the byte at `0x1fb80e57` (hours compare RAM), saves it, writes `0xa5`, then reads and writes `0x5a` to `0x1fb80e5b`
(day-of-month compare RAM), reads both back, and restores the saved bytes. If either read-back differs it sets bit 2 (value 4) in a local result mask (register `t7`); the mask's
reporting path was not followed. Required of a model: the two compare RAM bytes hold what is written, byte accesses at `4n+3`, whatever state main status is in.

### 2. The clock routine (`0xbfc2c73c`, software expectation)

One routine, argument 0 reads and argument 1 writes, with the same register sequences as the kernel's, plus:

- **Read** first writes 0 to the five time save bytes (`0x1fb80e64` to `0x1fb80e74`), then writes 0 to main status, 0x80 and 0 to time save control, reads the five time save bytes,
  the year counter, sets main status bit 6 and reads the mode byte.
- **Write** is the kernel's sequence with the counters written as hundredths, seconds, minutes, hours, day of month, month, year (registers 5 to 11, seven bytes), then
  the mode register as `0x18 | (year counter & 3)`. Unlike the kernel, the PROM takes the leap field from the years-since-1970 counter, not the calendar year. The year it writes is always 0 (1970): see `reset to the epoch` below. (The leap field is then zero, which per the data sheet's leap table says the current year is a leap year; 1970 was two years after one, so the kernel would write 2. It would matter only if the clock ran through February 1970. Inferred, harmless to this model.)

### 3. Get the time of day (`0xbfc2c390`) and the "not moving" test (`0xbfc2c878`), software expectation

The time of day is read through a three-level call chain: the PROM's seconds-since-1970 routine (`0xbfc3616c`) calls the time-structure routine (`0xbfc0a5fc`), which calls the get-time routine
(`0xbfc2c390`); the table of firmware entry points also holds the time-structure routine (data word at `0xbfc53390`) and the seconds routine (`0xbfc540e0`). The get-time routine
reads the clock (above) and then:

1. If mode bits 3 and 4 are both clear, the clock is not running: print `Initializing tod clock.` and reset the clock to the epoch (next step), then try again once.
2. Otherwise, if a RAM flag (`0xa87456a0`) is zero, run the **motion test** (`0xbfc2c878`): write 0 to main status, read the low byte of the **hundredths counter**
   (`0x1fb80e14` as a word, which is the hundredths register at `0x1fb80e17` as a byte), then re-read it up to 1,000,000 times (several million instructions), succeeding as soon as the byte differs from the
   first read. On success the flag is set to 1 and never tested again; on failure the flag stays 0, and the routine reports "not moving", which takes the same path as step 1 (message, reset to epoch, one more try).
3. A second consecutive failure prints `Can't set tod clock.` and returns with the time structure unfilled. The structure is not validated, so the caller sees whatever was there.
4. On success the BCD fields are converted (hours with `& 0x3f` digit decode, year plus 1970) and checked: second and minute 0 to 59, hour 0 to 23, day 1 to 31, month 1 to 12, year 1970 to 2069.
   Any failure resets the clock to the epoch, which prints the `setting` line.

**Reset to the epoch** (`0xbfc2c580`, software expectation): the argument is always 0. It formats 1970-01-01 00:00:00 from the seconds count, prints
`setting secs=%d min=%d hour=%d day=%d month=%d year=%d` (the strings are at `0xbfc53f14`), and calls the clock write routine, so the epoch is stored as hundredths 0, seconds 0, minutes 0, hours 0, day 1, month 1, year 0, then
started.

### What the loop waits for, and why a QEMU run looked hung

The routine at `0xbfc2c878` waits for **the hundredths counter to change**. It does not wait for a seconds change and it does not read a status bit. It reads only the byte at `0x1fb80e17`
(through the word at `0x1fb80e14`), so a model that returns a constant there, or maps the window as plain RAM, fails the test every time.

The failure is bounded per call but not overall: each time the PROM asks for the time, the motion test runs afresh (the flag stays 0), costs up to a million
reads per attempt, prints its messages and writes the epoch again. Several PROM paths ask for the time repeatedly, so a clock that never moves looks
like an endless poll of `0x1fb80e14`. Those paths include the start-up sequence (`0xbfc05fe4`) and the disk and SCSI retry waits at `0xbfc04884` to `0xbfc049f0` (a ready wait: it sends the six-byte command `1b 00 00 00 01 00`, START STOP UNIT with the start bit, held at `0xbfc4462c` (software expectation; message "fails start cmd" when it fails with a sense key other than 5), then records the
time plus 70 (`addiu 0x46`, in seconds) and repeats a 500,000 microsecond delay (`0x7a120` into the delay routine at `0xbfc0a9cc`; inferred microseconds) and a second command while the time is below it and the sense key is 2 with an additional sense code other than `0x3a`; inferred: the bytes at `0xa8740c90` and `0xa8740c91`), which wait on a seconds counter that never advances. This reading is from the disassembly; no QEMU run was
made for this page, so the "forever" is explained but not reproduced.

A model satisfies the PROM when:

1. The hundredths register changes on its own while mode bit 3 is set, at 10 ms of **guest-visible** time or faster (a read of any fixed value, or a counter that ticks only on guest writes, fails). A million
   polling reads take far longer than 10 ms of emulated time at the CPU's clock, so a tick source on the emulated virtual clock passes.
2. The seconds register and the rest advance with it (the SCSI waits need real elapsed seconds).
3. Main status select works, so that writing 0 then reading the counters and time save bytes returns the counters.
4. The time save latch works (write 0x80 then 0 to the time save control register freezes the five bytes); a model with plain RAM there returns zeros, month 0 fails validation and the clock is reset to the epoch on every call.
5. After the PROM writes the epoch the registers read back what was written (mode `0x18`, leap field 0, counters 1970-01-01).

A model that starts running with a valid calendar (mode `0x18` or `0x1a`, counters at a current date) skips the "Initializing" path entirely and only the motion test remains. It should read the oscillator-fail flag (periodic flag bit 6) clear: the data sheet clears it only by starting the clock, so a running part has had it cleared (inferred; no shipped code reads it). A model that starts
with everything zero takes the epoch path once. Either passes.

## What lives in the battery RAM

- The **PROM keeps nothing** of its own in the clock chip beyond the transient RAM test above. The PROM's environment variables and the Ethernet address are in the separate serial
  EEPROM, reached through the HPC1 auxiliary register (see the PROM page), not in the clock.
- **IRIX's bad-clock flag**, bit 0 of the hours compare RAM byte. Survives the PROM's RAM test, which restores the byte.
- The remaining compare RAM bytes (when their enables are clear), the time save RAM (when time save is off), the RAM bytes at registers 12, 30 and 31 and the RAM bits in the mode and control registers are free battery RAM that no Indigo software
  uses. A model that keeps all of it with the counters across restarts is adequate.

## Interrupt routing (unknown)

The chip's interrupt output (INTR) and its programmable second output (MFO) are open-drain. Neither the INT2 page nor the interrupt routing table names a clock source. What is known:

- IRIX and the PROM both write interrupt control 1 as `0x80` (power-fail interrupt enabled, alarm off) and set mode bit 4, which the data sheet says keeps the power-fail enable alive in standby.
  Nothing writes interrupt control 0, so the periodic interrupts are enabled or not according to a power-up value the data sheet calls random.
- INT2 local 1 bit 5 is an AC-failure input whose handler prints "Power failure detected" ([the routing table](../../platforms/ip20/interrupts.md)). A power-fail interrupt from this chip
  is a candidate source, but there is also the case of a separate AC-failure comparator, and no file settles it. Inferred at best; unknown.
- The clock tick, profiling clock and timers all come from the 8254 (INT2), never from this chip; the 8254 is the time base the diagnostic checks this chip against.

A model that never raises INTR is consistent with every shipped reader. A qtest cannot discriminate routing.

## IP12 and 4.0.5G

- **IP12.** The IP12 PROM 070-8086-002 (filed as the 4D/35 image in [references/prom-images.md](../../references/prom-images.md); whether it also served the R3000 Indigo is unknown) (4.0.1 Rev C, sha256 `5fdc6b65...`) contains the same access routine pair (clock routine at `0xbfc0b80c`, read path clearing the five
  time save bytes as the IP20 routine does) and the same RAM test (the `0xe57` byte at `0xbfc02c8c`), so the window, stride and register use are the same. The IP12 PROM routine is read in full in the last bullet of this list. NetBSD uses the same window and lane for both boards.
- **IP12 kernel (software expectation, 2026-11-23 review).** The IRIX 5.3 IP12 kernel's clock routine (`_clock_func`, `kernel.o 0x4e14`, read in full) reaches the chip with 32-bit word loads and stores (`lw`/`sw`) at `0x1fb80e00 + 4n`, the same width the IP20 PROM and kernel use
  (see "Software mixes access widths" above). Read data is truncated to the low byte (`sb` of each word, `andi 0xff` on the status return) and written values are byte values widened to words. Register 0 is changed with a word read-modify-write (`|= 0x40`), so the upper
  bytes of a word read are written back and must be harmless, as on IP20. This settles the access width the R3000 board's software uses; the byte lane (`4n+3`) is still NetBSD's and the shared layout's, not something this routine shows.
  By chip register number (the table above): the read path clears register 0, writes register 4 `0x80` then `0` (time save), reads the time-save RAM registers 25 to 29 and the year (register 11), sets bit 6 of register 0 and returns register 1 masked to eight bits. The write
  path clears registers 0, 4 and 3, sets register 0 to `0x40`, writes register 4 `0x80` and register 2 `0`, clears bits 3 and 4 of register 1, stores seconds, minutes, hours, day of month, month and year into registers 6 to 11, and sets bits 3 and 4 of register 1 again.
  This sequence matches the IP20 routines and the IP12 PROM's (above) register for register; the kernel has no motion test (its `inittodr` only compares the time with the file system, as on IP20).
- **IP12 PROM clock code (read in full, 2026-11-27, 4.0.1 Rev C 070-8088-xxx).** The access routine is at `0xbfc0b6fc` (argument 0 reads, 1 writes; the 070-8086-002 image's `0xbfc0b80c` is the same routine at another address) and the get-time wrapper at `0xbfc0b21c`. They match the 4.0.5D structure: the read path clears the five time save bytes, writes 0 to main status, `0x80` then 0 to time save control, reads the five time save bytes and the year, sets main status bit 6 and returns the mode byte; the write path writes 0 to registers 0, 4 and 3, `0x40` to main status, `0x80` to interrupt control 1, 0 to the output mode, clears mode bits 3 and 4, stores the counters and writes mode `0x18 | (year counter & 3)`. The wrapper treats the clock as stopped when `(mode & 0x18) == 0`, runs a motion test (`0xbfc0c4c8`) otherwise: it sets a RAM flag, writes 0 to main status, then re-reads the hundredths byte through `0x1fb80e14` up to `0xf423f` times and returns 0 as soon as it changes (flag stays set), 1 if it never does (flag cleared); the flag short-circuits later calls exactly as in 4.0.5D. A stopped or non-moving clock prints `initializing tod clock` (`0xbfc331e8`, lower case here), writes the epoch (`setting secs=%d min=%d hour=%d day=%d month=%d year=%d`, `0xbfc3321c`) and retries once; a second failure prints `can't set tod clock` (`0xbfc33204`) and returns 0. Software expectation [binary]. The Rev D image (070-8088-002, swapped) holds both strings (`0xbfc34478`, `0xbfc34494`, the addresses its code passes), the hundredths read at `+0xe14` and a `0xf423f` re-read loop (`0xbfc0cd88`); it was not compared instruction by instruction.
- **4.0.5G (software expectation).** In 070-8116-005 the get-time routine (`0xbfc32140`), the epoch-reset routine (`0xbfc32330`), the clock access routine (`0xbfc324ec`), the motion test (`0xbfc32628`) and the start-up RAM test (`0xbfc02a68`) are instruction for instruction the 4.0.5D routines
  (compared with absolute addresses masked): the only differences are data and string addresses, and the motion-test flag lives at `0xa8747290` instead of `0xa87456a0`. The same two-attempt structure, the same `0xf423f` read budget and the same messages apply, and there is no failure counter, so an unmoving clock repeats the
  messages on every get-time call in both PROMs. The give-up after six (`errcnt++ >= 6`, silent return) exists only in the later public library source (the PROM's standalone library source (DP8573 clock routines)), not in either shipped Indigo PROM. The SCSI ready wait that
  depends on the clock is also unchanged (4.0.5G `0xbfc0496c` to `0xbfc04af0`).

## DP8572A against DP8573A

The HP-1 schematic (R3000 Indigo, sheet 16) names the clock **DP8572A** (U61, 32.768 kHz crystal Y1, battery pin, `RTC.IRQ` sent to the HPC1's sheet). No held file names the part on the R4000 board, so "the IP20 clock is a DP8573A" is the software contract, not an observed fitting. Differences, from the National 1993 RTC handbook (DP8572A pages 2-51 to 2-68, DP8573A pages 2-71 to 2-82), with what the shipped IP12 PROM and kernel do about each (all [binary], read in full for the clock routines):

| Item | DP8573A | DP8572A | Software on either board |
|---|---|---|---|
| Main status bit 7 | general RAM bit | **page select**: 1 maps a second, all-RAM 31-byte page over slots 1 to 31 (main status stays visible) | writes only `0x00` and `0x40` to main status and reads it with word read-modify-write that keeps bit 7 as read; never sets bit 7, so page 1 is never mapped |
| Slots 12 and 13 | slot 12 RAM, slot 13 a two-bit RAM byte | **Julian-day counters**, units and hundreds (0 to 99, then 0 to 3; roll to 1 at 365 or 366) | never read or written |
| Real time mode, bits 7:6 | RAM | **crystal select** XT1:XT0 (`00` 32.768 kHz, `01` 4.194304 MHz, `10` 4.9152 MHz, `11` 32.000 kHz); the handbook says the bits power up random | writes `0x18 | leap` always, so the bits are `00`: 32.768 kHz, which is what the board's crystal is. The write is also what makes the part count correctly; a model that never checks this passes |
| Real time mode, bit 5 | RAM | RAM | never written non-zero |
| Time save control | bit 6 reads 0, bits 5:0 RAM | bit 6 **low battery flag** (read only, valid when the power-fail interrupt is enabled), bit 5 **power-fail delay enable** (480 us lock-out delay), bits 4:0 RAM | writes only `0x80` (save enable) and `0x00`; the delay enable stays 0, so on a power fail the bus locks out after 30 to 63 us; low battery is never read |
| Output mode bit 7 (MFO carries the power-fail interrupt when clear, the buffered crystal oscillator when set), compare RAM, time save RAM, periodic flag, interrupt control, start/stop, hundredths, 12/24 hour, leap counter, oscillator-fail and single-supply bit | as the register map | same layout and behaviour | the whole PROM and kernel contract is here |

So the software contract (every access the PROM and the kernel make) is identical on both parts. What a model must still choose is power-up contents: both parts power up with the oscillator-fail flag set and the start bit clear, and the rest random, but the 8572A's random mode byte can have bit 4 set and bits 7:6 anything. A mode byte with bits 3 and 4 clear is what makes the PROM write the epoch; with bit 4 set and bit 3 clear the PROM treats the clock as running, the motion test fails (the counters do not move), and the epoch path is taken anyway, so a model gains nothing by power-up randomness and should start with mode `0x00` or a valid calendar. Interrupt routing differs from what the IP20 notes guessed for the R3000 board only in that the schematic sends the chip's `INTR` to the HPC1, not to an INT2 input (sheet 16 to sheet 13, from the net `RTC.IRQ` and its sheet reference); nothing in the PROM or kernel handles a clock interrupt, so a model that never raises it is consistent with both boards. The clock's MFO pin is not wired to an INT2 input on the sheets read. Grades: differences [public], software behaviour [binary], schematic routing [public, read from the OCR text of the sheets].

## What a QEMU qtest can discriminate

The register contract tests worth writing (each is one line of the table above):

1. Byte read-write at `4n+3` of a compare RAM byte holds the value; the same through a word access at `4n`.
2. Main status bit 6 swaps register 3 between the periodic flag and interrupt control 0, and register 4 between time save control and interrupt control 1; register 1 and 2 exist only with bit 6 set.
3. Main status bits 2 and 3 clear only on a one written; bits 0 and 1 are not writable.
4. With mode bit 3 set the hundredths byte changes within 20 ms and carries into seconds at 100; with it clear nothing moves and the counters are writable.
5. Time save: write 0x80 then 0; five bytes equal the counters at that instant and stay put while the counters advance.
6. A periodic flag read or write clears bits 0 to 5. With interrupt control 0 clear, a rollover sets the periodic flag bit but never main status bit 2; with the matching enable set it sets both.
7. The oscillator-fail flag is set at power-up and clear after mode bit 3 is set with the oscillator running.
8. Compare RAM with all six enables clear never raises main status bit 3.
9. The PROM's sequence end to end: epoch write, mode readback `0x18`, motion test passes.

## Unknown

- Unknown: the R4000 board's part number (8572A or 8573A) and its crystal; the R3000 board's is the DP8572A with a 32.768 kHz crystal (schematic sheet 16, [public]); would be settled by a board photograph or parts list of an R4000 board.
- Unknown: what reading registers 15 to 18 (`0x3f` to `0x4b`), the two-bit register 13 or the upper 24 bits of a word read returns; would be settled by a read of the unwritten registers on a board (hardware residue, needs agreement first).
- Unknown: power-up contents of interrupt control 0 and the periodic flag test bit (the data sheet says random); would be settled by a capture from a flat-battery board.
- Unknown: INTR, MFO and PFAIL wiring, including whether the power-fail interrupt reaches INT2 local 1 bit 5; would be settled by an IP20 schematic or a boot capture showing INT2 local 1 bit 5 move at power loss.
- Unknown: reset (power-on) values of the counters on a board whose battery has gone flat; would be settled by the same flat-battery capture.
- Unknown: on the R3000 board, where the HPC1 sends the clock's `INTR` after schematic sheet 16 (the IP12 PROM and kernel, read in full for the clock, have no clock interrupt handler); would be settled by the HPC1 interrupt wiring on schematic sheet 13.

## Reset values

The chip has no reset pin (pin list, handbook page 2-74), so "reset" is the first application of power. **Established** (handbook pages 2-75 and
2-80, 2-81): the control registers, counters and RAM read random; the oscillator-fail flag (periodic flag bit 6) is set and the real-time mode
start/stop bit (bit 3) is clear. The same bit 6, written, selects single-supply mode when one and battery-backed mode when zero, and it powers up as
one. The data sheet defines a read of bit 6 as the oscillator-fail flag and says nothing of the written select reading back, so a model returns the flag and keeps the select separately (inferred). Interrupt control bits 5:0 of register 3 and 6:7 of register 4 clear on entry to standby when real-time mode bit 4 is clear (page 2-82).
**Software expectation:** the IP20 PROM reads the mode byte before writing anything (the get-time routine at `0xbfc2c390`) and treats bits 3 and 4
clear as a stopped clock, so the data-sheet state sends it down the epoch-write path. What a flat-battery Indigo board actually reads is **Unknown**
(see "Unknown", last list). A model that starts all zero with the oscillator-fail flag set is making a choice within the data sheet's "random"; the board capture above would settle the real values.

## Bring-up sequence

The data sheet's initialisation procedure for a battery-backed part (handbook pages 2-83 and 2-84, **established**): enter and leave test mode
writing zero to the test register (periodic flag bit 7, register `0x1f`), loop up to about three seconds writing the start bit until the
oscillator-fail flag reads zero, write zero to periodic flag bit 6 to select battery-backed mode (only possible once the fail flag is zero), set
interrupt control 1 bit 7 to enable the power-fail pin and set mode bit 4 to keep it enabled in standby. **Software expectation:** the shipped
kernel and PROM write sequences ("What the IRIX kernel does", above) clear periodic flag bit 6 and bit 7 with their store of zero to the periodic
flag register, store `0x80` in interrupt control 1, and set mode bits 3 and 4 last. They never run the test-register clear, the three-second
oscillator wait or the fail-flag check; the only liveness test is the PROM's hundredths-counter motion test.

## Error behaviour

- **Oscillator failure.** Periodic flag bit 6 reads one after a crystal or battery failure and stays set until the start bit is written one with the
  oscillator running (**established**, handbook pages 2-80 and 2-81). Neither shipped reader reads it; both infer failure from mode bits 3 and 4.
- **Power failure.** When the power-fail pin goes low the chip locks out CS, RD, WR, A0 to A4 and D0 to D7 after 30 to 63 microseconds and floats the
  data pins; the lock-out ends 30 to 63 microseconds after the pin returns high (**established**, pages 2-74 and 2-78). The power-fail status flag
  (main status bit 1) cannot be cleared by software. Nothing on the Indigo is known to drive the pin (see "Interrupt routing").
- **Invalid values.** The data sheet defines no error for an out-of-range BCD write; the PROM validates what it reads (second, minute, hour, day,
  month and year ranges) and rewrites the epoch on failure (software expectation, "Get the time of day" above). The IRIX kernel's own check is the
  bad-clock flag in battery RAM and a floor on the seconds count.
- **Access errors.** The chip is a plain peripheral with no error response; an access to the four unused slots (`0x3f` to `0x4b`) is unknown.

## Timing and ordering

- The counters tick every 10 ms from the 32.768 kHz crystal through the prescaler; a write to a running counter needs the clock stopped, or a write
  made 16 microseconds after the hundredths periodic interrupt, because the chip does not synchronise bus writes (**established**, page 2-76).
- Reads race the counters: use the periodic-flag rollover test, the periodic interrupt or the time save latch (page 2-76).
  **Software expectation:** both IRIX and the PROM use the latch (write `0x80` then `0` to time save control).
- Bus cycle times (read and write strobe widths, address setup) are in the AC characteristics (pages 2-73 and 2-74); the HPC1 generates the cycle, so
  they are the HPC1 page's contract. The write sequences in the kernel are strictly ordered (main status first, mode register last, start bit
  set only after the counters are written), and the register-select bit changes which register a store reaches, so a model must apply stores in order.
- The PROM's start-up RAM test and the motion test are the only code that depends on elapsed time (see "What the loop waits for").

## Errata and driver workarounds

The handbook carries no errata for the DP8573A (the handbook section was read for the list). Workarounds in shipped software, all **software
expectation**: clearing the time save bytes before a latched read (the PROM only); the kernel's bad-clock flag in the hours compare RAM and its
floor on the seconds count; the PROM's motion test and reset to 1970; the PROM's bounded re-read loop of about one million reads. The public
library source's give-up after six failures is absent from both shipped Indigo PROMs ("IP12 and 4.0.5G"). NetBSD's header comment on the 12/24
hour bit contradicts its own code ("Behaviour a model has to get right").

## Board wiring

HPC1 window at `0x1fb80e00`, four-byte stride, register `n` on byte lane 3 ("Window and byte lane"). Crystal: 32.768 kHz on the R3000 board
(schematic sheet 16, public). The chip's `INTR` goes to the HPC1 sheet on the R3000 board; whether `INTR`, `MFO` or `PFAIL` reach INT2 is **Unknown**
on both boards ("Interrupt routing (unknown)"). The part number on the R4000 board is unknown ("Unknown", below).

## Evidence check: firmware listings

Examined revision `d75106aa`. An independent re-read of the claims below against the held images and sources; the 4.0.5D and 4.0.5G listings were produced by a fresh disassembly (Capstone, MIPS64 big-endian) of the images in the Library and compared with absolute addresses masked, `kernel.o` was disassembled with relocations. Nothing ran on a board or in an emulator.

Confirmed: window and lane (`register n` at `0x1fb80e00 + 4n + 3`; the public header's structure puts the counters at words 5 to 14, compare RAM at 19 to 24, time save at 25 to 29, RAM at 30 and 31); main status bit 6 paging of registers 1 to 4 (data sheet Table III, header `RTC_RS`); the clock routine `0xbfc2c73c` (read and write sequences, five time-save bytes cleared first, epoch write of seven counter bytes then mode `0x18 | (year counter & 3)`); get-time `0xbfc2c390` (two attempts, "Initializing tod clock." then "Can't set tod clock." on the second, validation limits, year 1970 to 2069); the motion test `0xbfc2c878` (reads the hundredths byte through `0x1fb80e14`, 1,000,000 re-reads from `0xf423f`, returns 0 when it moved); the start-up RAM test (`0xa5` and `0x5a` at `0x1fb80e57` and `0x1fb80e5b`, restored); the time-save latch (`0x80` then `0` to time save control); mode `0x18`; interrupt control 1 `0x80`; kernel addresses (`inittodr` `0x4a3c`, `resettodr` `0x4bd8`, `rtodc` `0x4bf4`, `wtodc` `0x4df8`, `chktimedrift` `0x529c`, read helper `0x50e0`, write helper `0x518c`, bad-clock helpers `0x5254`, `0x526c`, `0x5288`); the SCSI ready wait at `0xbfc04884` to `0xbfc049f0` (deadline is the clock's seconds plus `0x46`); the entry-point table words at `0xbfc53390` and `0xbfc540e0`; the DP8573A naming (the header, structure and PROM library are 8573; the 8572A section differs by page select in main status bit 7, Julian-day counters at 12 and 13, crystal select in the mode register and the low-battery and delay-enable bits in time save control; the Indigo software touches none of these).

Wrong, fixed in the review commit: (1) the register-select bit is set by read-modify-write in the read routines and by a plain store of `0x40` in the write routines, not the other way round; (2) the kernel's clock floor is `0x04000000` seconds (16 February 1972), not 1988 (the source comment says 1988; the constant is `1 << 26`), and the bad-clock flag is set in three cases, not one (below the floor, below the floor and behind the file system, and above the floor but behind the file system); (3) the open question about 4.0.5G is settled: the clock code is identical, with no six-failure give-up (the give-up exists only in the later public library source).

Added: the 12/24-hour bit 2 conflict (data sheet and NetBSD's code agree: set means 12-hour; only NetBSD's header comment says otherwise; IRIX leaves it clear); the ready wait's first command is START STOP UNIT; the IP12 image has no tod-clock messages.

Grades: the sentence "a million polling reads take far longer than 10 ms of emulated time" is inferred, not measured. At the R4000's clock the loop is about seven instructions per read, so it holds. Under a host-time virtual clock without instruction counting it depends on how fast the emulator serves an uncached register read, so the model's tick source should be the clock the guest's polling advances, and a qtest should check that the hundredths byte changes within 1,000,000 reads. The IP12 routine at `0xbfc0b80c` was read beyond its read path later (see "IP12 and 4.0.5G"); what the upper 24 bits of a word read return stays unknown.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | Unknown: which interrupt input the chip's INTR output reaches on the Indigo boards, and whether a power-fail interrupt is the source of the AC-failure bit; would be settled by the IP20 board schematic or an INT2 status read with the chip's power-fail interrupt forced on a real board, which needs the repository owner's approval. See [Interrupt routing (unknown)](#interrupt-routing-unknown) |
| DMA and descriptor formats | Not applicable: the chip is a byte-wide peripheral with no bus master or request pin (pin list, handbook page 2-74) |
| byte order | [Window and byte lane](#window-and-byte-lane-software-expectation) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [DP8572A against DP8573A](#dp8572a-against-dp8573a) |
| software expectations | [What the IRIX kernel does](#what-the-irix-kernel-does-software-expectation-kernelo-header-and-source-agree) |
| pixel formats and arithmetic | Not applicable: the chip stores calendar fields, not pixels |
| algorithms | [Behaviour a model has to get right](#behaviour-a-model-has-to-get-right) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete
