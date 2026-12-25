# DS1742W nonvolatile timekeeping RAM (Fuel IP34 board)

Also called: DS1742, DS1742W-120, M48T35-class Timekeeper RAM (the family OpenBSD's constants call MK48T35), "the Dallas Timekeeping RAM" on the board marking.
Some sources also call it "the Fuel L1 NVRAM" or "the L1 clock chip"; that role is inferred, and the sources disagree about it ("Fuel use (inferred)").

The DS1742W is a 3.3 V, 2,048-byte battery-backed SRAM with a clock, identified on a revision B Fuel
board by its package marking. It is read as the L1 controller's clock RAM (inferred, "Fuel use (inferred)"); the system clock is a second part. The register facts the sources state are in `devices/ds1742/registers.toml`, and
the generated reference is `devices/ds1742/registers.md`. This page holds what that unit does not carry.

Each fact carries one label. **Established** means the manufacturer specification states it, as the
source records it; the data sheet relied on is Maxim (now Analog Devices) DS1742/DS1742W, 19-6715 revision 6/13, held in the Library at root `origami-docs`, path `library/cache/io-chip/analog-devices-ds1742-datasheet.pdf`; what a shipped binary or a cited driver line does is **established**. **Inferred** means a reasoned reading beyond the cited lines, or a board marking. **Unknown** means the sources do not settle it, with the route that would. No fact here
was measured on a board.

## Sources

- **Maxim (Analog Devices) DS1742 Y2KC nonvolatile timekeeping RAM datasheet**, document 19-6715,
  Rev 6/13. Its ordering table (p. 1) lists the DS1742W-120 at 3.3 V. Page numbers below are the printed
  pages, which equal the PDF pages: pin list p. 2, read and write of the clock p. 3 to 4, register map
  (Table 2) p. 5.
- **John Hartley, "SGI NVRAM & Time Keeper Chips"** (web.archive.org snapshot of
  just.graphica.com.au/tips/sgi-nvram, 2024-12-24) and **IRIXNet thread 2535** (posts 1 and 3).
  The article calls the Fuel's DS1742W-120 the L1's own NVRAM and clock. The thread, signed by the same first name and telling the same experiments, so not independent, shows the L1 initialising a blanked chip.
- **L1 firmware**, IRIX 6.5.30 `l1.bin` (sha256 `c355c542...`), the package labelled "Fuel/PE/O300 1MB image" (file offset `0xefdd0`, version 1.44.0; loaded at `0xffe00000`, as on [the Fuel L1 page](../l1/fuel-l1-brick-type.md)).
- **OpenBSD `sys/arch/sgi/dev/dsrtc.c`**, lines 124 to 133, at commit
  `2df91d80c104636deeef8124252ddd5951b55fbf`.
- **Photographs of a Fuel IP34 board** (Hartley's article). A detail view, SHA-256
  `2fd4b83b1da20b51026f67c39072da55548b219ac8b18a6b8f0b05cf11084450`, shows the `DALLAS DS1742W-120
  Timekeeping RAM` package marking beside the "IP34 Assy" legend. The board revision is not readable in
  that view; the whole-board revision B photograph is SHA-256
  `db5249da27cf48739c8e72ac3d850a1eaff6ce97be105d67eed75727155a0a3a`.

## Package and pins (established)

- Eleven address pins, A0 to A10, select one of 2,048 bytes.
- Eight data pins.
- Active-low chip enable, output enable and write enable.
- No DMA request and no interrupt output.
- No external reset input that clears stored RAM or the clock.

## Clock and calendar (established, with a gap)

- The clock occupies the top eight bytes of the chip, offsets `0x7f8` to `0x7ff` (datasheet p. 2 and
  Table 2, p. 5). The register entry records the offsets only. Table 2 gives the layout, in BCD:

  | Offset | Content |
  |---|---|
  | `0x7f8` | Control: bit 7 W (write), bit 6 R (read freeze), bits 5 to 0 century, 00 to 39 |
  | `0x7f9` | Seconds 00 to 59; bit 7 OSC (oscillator stop) |
  | `0x7fa` | Minutes 00 to 59 |
  | `0x7fb` | Hours 00 to 23 |
  | `0x7fc` | Day 01 to 07; bit 7 BF (battery flag), bit 6 FT (frequency test) |
  | `0x7fd` | Date 01 to 31 |
  | `0x7fe` | Month 01 to 12 |
  | `0x7ff` | Year 00 to 99 |

- Leap-year compensation is stated valid up to the year 2100 (p. 1), and the century register runs
  00 to 39 (Table 2).
- Read freeze: R must stay clear for at least 500 microseconds to ensure the visible registers
  update, and updating catches up within a second of R being cleared (p. 3). W set halts updates for
  loading and takes effect when W is written clear (p. 4).
- The datasheet states no factory RAM image, checksum, serial number or initial calendar value, and
  says the lithium cell is disconnected until power is first applied (p. 1). The reset state of the
  clock and RAM is therefore unknown.

## Fuel use (inferred)

- **Fuel L1 storage and clock.** Hartley's article says the L1 has its own NVRAM and clock in the
  DS1742W-120, and thread 2535 reports dumping, copying and clearing the chip and watching the L1's
  log and serial number follow it. Inferred: no capture of the L1's bus traffic was read.
- **OpenBSD labels the part.** The `dsrtc` driver reports a `DS1742W` on Fuel and gives it a software
  address. Inferred: the driver's own comment calls its IOC3 mapping a guess.
- **The Fuel L1 image drives a part with this layout.** It reads and writes clock registers at `0x200007f8` to `0x200007ff`. The read at `0xffe5e338` to `0xffe5e42e` sets and clears bit 6 of the control byte; the write at `0xffe5e5d8` to `0xffe5e740` does the same with bit 7. **Established** for the code. That these are the top eight bytes of a 2 KiB part based at `0x20000000`, and that the part is the marked DS1742W, is inferred.
- **Role.** Inferred: the DS1742W is the L1's storage and clock, since the firmware's clock layout, the marking and the owner's dump-and-blank experiments fit that. OpenBSD's driver comment instead ties the label to the clock it reaches through IOC3 byte-bus select 0; it does not probe the part, and the PROM's variable area there runs to `+0x7fd0` ([PROM environment](../../software/firmware/ip35/prom-environment.md)), more than 2 KiB holds. Inferred: the system clock is another part ("Board wiring").
- **Package marking.** The detail photograph shows a `DS1742W-120` package on an IP34
  board, and the whole-board photograph shows the same marking on a `030-1707-005 Rev B` board. Inferred: this establishes the marking on those boards only, not the address wiring or behaviour on other
  revisions.

## Reset values

**Established** (datasheet, page 7): each part ships with its lithium source disconnected and connects it when VCC first exceeds VPF; there is no reset pin and no stated initial value
for the clock registers, the oscillator-stop bit or the RAM. After power-up, accesses are held off until tREC, 35 ms maximum (pages 13 and 14, the 3.3 V table). **Unknown:** the first
contents of a fresh or flat-battery part, including whether the oscillator is stopped; would be settled by a measured read of a revision-matched board under an agreed read-only plan.

## Bring-up sequence

**Established** (datasheet pages 3 and 4, setting-the-clock section replaced in revision 6/13): to set the clock set W (control bit 7) to halt updates, load all eight
registers, then write 00h to the control register, which clears W and transfers the new values; the century bits are replaced by the value written when W is cleared. A control write that sets W or R ignores the century bits it carries and leaves the stored century alone (page 4).
To read, set R (bit 6), read, then write 00h to release; clearing R does not alter the century. To start a stopped part clear OSC (seconds bit 7). The X bits in the minutes, hours, day, date and month registers must be written 0.
**Established** (OpenBSD `ds1742_gettime` and `ds1742_settime`): the driver reads the control byte, sets `0x40` (read) or `0x80` (write), writes it back, accesses the fields, then reads the control
byte again and clears the bit. Its seconds write is a plain BCD value, which clears OSC, so setting the time starts a stopped oscillator.

## Byte order and the byte bus

**Established:** every register is one byte and BCD, so no field spans a byte. **Established:** on the IOC3 and IOC4 byte buses the processor reaches the part with byte
loads and stores at natural offsets on a big-endian host, and a little-endian host uses offset XOR 3 ([IOC4 byte lanes](../ioc4/bytebus-clock.md#byte-lanes)); no wider access is used.

## Error behaviour

**Established** (pages 2, 3, 4, 6 and 7): below VPF the part deselects and blocks bus access before it switches to the cell, which keeps the clock running and the RAM held; a guest reset that leaves it powered clears neither. With the frequency-test bit (day bit 6) set and the oscillator running, the seconds LSB toggles at 512 Hz (page 4); BF (day bit 7) reads one while the cell is healthy and zero when it is exhausted,
in which case clock and RAM are questionable (the bit itself is not writable); OSC set means the oscillator is stopped; a write that leaves an X bit set can misbehave ("must be written 0", note under table 2).
**Established:** OpenBSD's `ds1742_gettime` never reads the day byte, so not BF, and does not test or mask OSC in the seconds byte.

## Timing and ordering

**Established:** R or W must be set for the whole access; R must be clear for at least 500 microseconds for the registers to refresh, and the image catches up within a second (page 3);
W takes effect when cleared (page 4); the clock keeps counting on its internal copy while frozen; tREC is 35 ms after VPF (pages 13 and 14). A write to the control register in the same
access as a W clear overwrites the century. The byte-bus bridge's cycle timing is not stated by any source ([IOC4 byte lanes](../ioc4/bytebus-clock.md#unknown)).

## Revision differences

The family: DS1742 and DS1742W (2 KiB, 5 V and 3.3 V; "W" is the supply variant, not a larger RAM, datasheet page 1 ordering table), DS1744 (32 KiB), DS1747 (512 KiB, clock at the top eight bytes of 512 KiB;
Dallas rev 011204). The same register layout sits at the top eight bytes of each, so only the base moves ([DS1744](../ds1744/README.md)). The datasheet's own revision history (page 17)
shows 6/13 replacing the "Setting the clock" section and 13 April 2005 updating the note under table 2; no behavioural difference between the 5 V and 3.3 V parts is stated apart from VPF and timing.

## Calendar arithmetic

**Established** (page 1, table 2): BCD year 00 to 99 with a separate century 00 to 39, automatic month-length and leap-year correction valid to 2100; the day-of-week register holds 01 to 07 and the datasheet does not say whether the part advances it with the date (**unknown**: set the day, let midnight pass on a part and read it back). The part
counts only two year digits, so the year base is software's: OpenBSD's IP35 branch reads the two-digit year relative to 1968, ignores the century, and writes the day of week and the year relative to that base when it sets the time ([system Timekeeper](../../platforms/ip34/system-timekeeper.md), [year base](../ioc4/bytebus-clock.md#year-base)). The Fuel L1 image does use the century: it builds a four-digit year from control bits 5 to 0 and the year byte, and writes both (**established**, `0xffe5e338` to `0xffe5e740`).

## Errata and driver workarounds

The datasheet carries no errata. Revision 6/13 rewrote the setting-the-clock text, so a driver written to an older revision may clear the century by writing 00h. **Established:** OpenBSD's
`dsrtc` driver labels the IOC3 byte-bus placement a guess, prints `DS1742W` without probing, and does not read the century field. **Established, IRIX 6.5.30 IP35 kernel** (read in full, [IOC4 byte-bus page](../ioc4/bytebus-clock.md#which-map)): for an IOC3 it first probes the register layout (it writes 0 to byte `0b`, `ff` to byte 6 and `80` to byte `0b`, then reads byte 6) and takes the 32 KiB layout only if it reads `ff`; it
writes 0 to the weekday byte on every set, which also clears the frequency-test bit; it never reads or writes the century; and it replaces a calendar field out of range with a fixed 1998 date. The Fuel L1 image's clock accesses are described under "Fuel use (inferred)"; its NVRAM commands were not traced, and no workaround for this part was looked for beyond the clock routines. L1 releases up to patch 1.48.1 are held ([L1 firmware images](../../software/firmware/l1-sysco/firmware-images.md)). IRIX has no kernel build for the IP34 board: the 6.5.30 media carries kernels for IP22, IP27, IP30, IP32 and IP35 only, and the Fuel question is read from the IP35 kernel above (established).

## IO9 and IOC4 byte-bus use

**Established** (OpenBSD attach and `dsrtc`): the driver's comment names a DS1747 or compatible part; it maps a 32 KiB software span at byte-bus select 0 and takes a subregion at
`+0x7ff0`, accessing the clock at `0x7ff8` to `0x7fff` of that span (`0x87ff8` to `0x87fff` as IOC4 offsets), where a native DS1742 would have it at `0x7f8` to `0x7ff`. The driver's `0x7ff0` to
`0x7fff` subregion is a window, not a second register bank, and the IOC4 child index is an attachment identifier, not evidence for an RTC interrupt. A DS1747 has 512 KiB with its clock at
`0x7fff8`; neither the printed name nor the span fixes the fitted part. The Origin 350, Onyx 350 and Tezro side is the [DS1744](../ds1744/README.md) page.

## Board wiring

Fuel: the DS1742W-120 package is marked on the IP34 board and is read as the L1's clock RAM at the firmware's base `0x20000000` (inferred, "Fuel use (inferred)"). The revision B photograph also shows a second battery, an ST `M4T28-BR12SH1` SNAPHAT, near a corner of the board; ST names that cap for the SOIC M48T35 (document 2611 rev 10, page 5). Inferred: it is the system timekeeper under IOC3; the chip below the cap is not readable. The wiring of either part is **Unknown**; would be settled by a Fuel schematic or a revision-specific board measurement. No interrupt, DMA or reset line exists on the DS1742W.

## Open questions

- Unknown: the part of the system Timekeeper on Fuel. The IP35 IRIX 6.5.30 kernel (`IP35boot/kernel.o`, sha256 `2e847fdc...`; `nvram_baseinit` `0x2e824`, `rtodc` `0x2a2b8`, `wtodc` `0x2a7e4`) takes an IOC3's byte-bus select 0, offset `0x80000`, for both NVRAM and clock, with
  the clock in the top eight bytes of a 32 KiB span (**established**; [the IOC4 byte-bus page](../ioc4/bytebus-clock.md#the-part-and-the-window)). The SNAPHAT cap suggests an ST part ("Board wiring"). A board marking read under the cap or a schematic would settle it. The
  [system Timekeeper page](../../platforms/ip34/system-timekeeper.md) has the driver's byte map and year base.
- Unknown: whether IOC3 can also reach the DS1742W, and how either part's select is decoded (mirrors included). The part has eleven address pins, so a straight-through 32 KiB window would mirror it every `0x800` bytes. A board schematic, a byte-bus trace or a revision-specific measurement would settle it.
- Unknown: the reset state of the clock and RAM; would be settled by a measured read on a revision-specific board after an agreed read-only plan.
- Unknown: what the chip returns when W is released with an impossible calendar date loaded (for example month 13); would be
  settled by reading the clock before and after the release on a revision-matched part.
- Unknown: whether an in-progress R or W latch survives a loss of external power; would be settled by a power-cycle measurement on
  a revision-matched part, or a more specific part specification. The datasheet states only that bus access is blocked before the
  part switches to the cell.
- Unknown: whether a write to a clock register takes effect when W is clear, and whether a write to OSC (seconds bit 7) takes effect without the W handshake. The datasheet describes loading the registers only between a W set and a W clear (page 4);
  it would be settled by writing a seconds value with W clear on a revision-matched part and reading it back before and after the next update.
- Unknown: whether the part advances the day-of-week register (see "Calendar arithmetic"); and what a clock register reads while W is set, which the datasheet does not say either (it describes updates as halted, so the registers should hold their last values);
  would be settled by the same part.
- Unknown: whether the IO9 byte bus passes anything but byte accesses to the clock. IRIX, the PROM and OpenBSD use bytes only, so no
  software held depends on wider accesses; would be settled by the IOC4 byte-bus description or a bus trace.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Clock and calendar](#clock-and-calendar-established-with-a-gap) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | Not applicable: the part has no interrupt output (pin description, Maxim 19-6715 revision 6/13, page 2, Library `library/cache/io-chip/analog-devices-ds1742-datasheet.pdf`; [Package and pins](#package-and-pins-established)) |
| DMA and descriptor formats | Not applicable: a byte-wide memory-style part with no bus master or request pin (datasheet page 2) |
| byte order | [Byte order and the byte bus](#byte-order-and-the-byte-bus) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Fuel use (inferred)](#fuel-use-inferred) |
| pixel formats and arithmetic | Not applicable: the part stores calendar fields and RAM, not pixels |
| algorithms | [Calendar arithmetic](#calendar-arithmetic) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 8 gaps fixed, 8 hardware-only, 9 model approximations listed below.

- Fuel system clock: QEMU fits a flat 32 KiB M48T35-compatible window at IOC3; no machine profile puts a DS1742 on a Fuel.
- IO9 `ds1742` selection: only the eight clock bytes appear, at `0x87ff8`; no SRAM and no mirrors.
- Fresh part: oscillator running, time from `-rtc`, BF one, RAM zero.
- Day of week: the model advances it with the date.
- W release with bad BCD, an out-of-range field or an impossible date is rejected and the old time kept.
- While W is set, reads return the staged values, which start as the current time.
- A clock-register write with W clear is dropped.
- After R clears, the registers catch up at once, not within a second.
- Accesses wider than a byte are refused.
