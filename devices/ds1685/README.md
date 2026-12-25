# DS1685/DS1687 real-time clock and battery-backed RAM

Note: the Origin 200/2000 BaseIO does not carry a DS1685 or DS1687; its time-of-day part is a DS1386 or M48T35 on the IOC3 byte bus, covered with its year base and blank-part behaviour on [the DS1286 page](../ds1286/README.md#ds1386-and-m48t35-on-the-origin-2002000-ip27-year-pivot-and-the-fresh-chip-question).

Also called: DS1687, DS1397, "the Octane clock", "the IP30 RTC", "the O2 calendar clock" (the same family behind the O2's MACE), "the NVRAM clock chip".

The Octane and Octane2 system boards (IP30) carry a Dallas real-time clock with 242 bytes of
battery-backed user RAM. The sources call the die DS1685 and the same die in its sealed package
(with the crystal and cell) DS1687. The sources place it behind two byte-wide ports on the IOC3's byte
bus. This page uses DS1685 for the die.

The register contract that the sources state is in `devices/ds1685/registers.toml`, and its generated
reference is `devices/ds1685/registers.md`. The unit carries every register of both banks with its
bit fields, the periodic-interrupt table, read-only and clear-on-read masks and the sizes and timing
figures the datasheet states. This page holds what the unit does not: bank and update behaviour, the
driver sequences, the interrupt and power paths, the RAM-clear rules and what is still unknown.

Each fact carries one of the labels used across this repository. **Established** means the
vendor datasheet states it, or a cited line of IRIX, OpenBSD or Linux source does it. **Inferred** means a
reasoned reading beyond the cited lines, or a fact that rests on how a driver uses a byte. **Unknown** means
not settled, with the route that would settle it. No fact here was measured on a board.

## Sources

- **Maxim DS1685/DS1687 datasheet**, document 19-5215, revision 10/12 (one document covers both the
  DS1685 die and the DS1687 package). Page numbers below are the datasheet's own "N of 34" page footers.
  Pages 1 to 32 were read in full from the text of the PDF for this page and the register unit: the
  time and alarm tables (pages 9 and 10), Control A to D (pages 11 to 13), Table 3 (page 16), Figure 5 and
  the bank rule (pages 17 and 18), the serial number, century, wake-up and RAM-clear text (pages 19 and 20),
  Extended Control 4A and 4B and the SMI stack (pages 21 to 23) and the timing tables (pages 25 to 32).
  Pages 33 and 34 are package drawings and revision history.
- **Linux `drivers/rtc/rtc-ds1685.c`**, `include/linux/rtc/ds1685.h`, `drivers/mfd/ioc3.c` (the IP30 platform
  data), `arch/mips/pci/pci-xtalk-bridge.c` (the interrupt pin map) and `arch/mips/sgi-ip32/ip32-platform.c`
  (the IP32 platform data), all at `db2ddb871435`.
- **OpenBSD `sys/arch/sgi/dev/dsrtc.c`**, `dsrtcvar.h` and `power.c`, at `2df91d80c104`; the bit names
  come from `sys/dev/ic/ds1687reg.h`.
- **NetBSD `sys/dev/ic/ds1687reg.h`**, a third transcription of the register map, used as a cross-check
  on names and region sizes. It labels bit 7 of Extended Control 4A "VRT" and bit 2 "read clear flag"; the
  datasheet calls them VRT2 and the RAM-clear flag, and the unit follows the datasheet. It also lists bit 5
  as burst-mode enable, which exists only on the DS17x85 family.
- **chips pages**: [bridge-family.md](../bridge/family.md) (Octane Bridge interrupt pin 6) and
  [coverage-mace.md](../mace/coverage.md) and [mace/README.md](../mace/README.md) (the calendar clock on
  the O2's MACE, a directly mapped part of the same family).
- **IRIX 6.5.30 `kernel.o`** for IP30 and IP32, cited by address.

## Placement

- **Established**: the sealed DS1687 carries the crystal and cell; the die is the same (Maxim, as quoted).
- **Inferred**: the part sits on the Octane and Octane2 system board behind the IOC3's byte bus. Linux
  adds the clock as a cell of the IOC3 driver, and OpenBSD's power driver matches the Octane.
- **Established**: the IRIX header calls the parts' decode chip-select only ("hardware checks only the
  chip select; any address within range is ok"). The two selects sit at IOC3 byte-bus offsets `0xa0000` (index
  port) and `0xc0000` (data port), `0x20000` apart (IRIX header; Linux uses the same offsets). IRIX stores
  and loads the bare select address.
- **Established** (public driver source, read at the cited lines): the byte lane a driver's byte access
  reaches. OpenBSD openbsd-sgi `sys/arch/sgi/xbow/xbridge.c` at 2df91d80c104 gives IOC3, IOC4 and RAD1 the plain
  bus-space tag in `xbridge_probe_device_hook`; only the swapping tag applies an exclusive-or with 3 to the byte
  address. `sys/arch/sgi/pci/ioc.c` passes the plain tag to the RTC attach in `sys/arch/sgi/dev/dsrtc.c`, which
  reads and writes at offset 0 of each select, so OpenBSD's byte access lands at select + 0. Linux
  `arch/mips/include/asm/mach-ip30/mangle-port.h` at db2ddb871435 defines the byte swizzle as `port ^ 3`, and
  `arch/mips/include/asm/io.h` applies it to `readb` and `writeb`, so Linux's access lands at select + 3. The two
  drivers reach different bytes of the same select.
- **Inferred**: both drivers work because the part decodes only the select, so the select's window covers both
  bytes. **Unknown**: the true width of one select's decode window (a schematic or an IOC3 byte-bus description
  would settle it) and whether the IOC3 forwards wider accesses.
- **Established**: on the O2 the same part is directly mapped through MACE, one register per 0x100
  bytes in byte lane 7 (IRIX 6.5.30 and Linux both address it that way). That the part is a DS1685-family
  die is **inferred** from the register set. The path is covered in [coverage-mace.md](../mace/coverage.md) and
  the MACE README, not here.

## Banks and the update cycle

- **Established** (page 18, Figure 5): the bank rule. Bit 4 of Register A (DV0) selects the bank: write 0
  for bank 0 and 1 for bank 1. Register addresses 00h to 3Fh are the same storage in both banks: the ten
  time and alarm bytes, Registers A to D and 50 bytes of user RAM, so Register A is reachable to switch
  back. Only 40h to 7Fh changes: bank 0 holds 64 more bytes of user RAM there (114 in all); bank 1 holds the
  serial number, century, date alarm, Extended Control 4A and 4B, the SMI stack and the extended-RAM ports,
  with the reserved locations reading 0 and ignoring writes. The century and date alarm at 48h and 49h
  exist only in bank 1. The datasheet does not give DV0 a power-up value.
- **Inferred**: Linux's `ds1685_rtc_switch_to_bank1` and
  `ds1685_rtc_switch_to_bank0` both read the register, change the bank bit and write it back, so
  every other bit survives. The probe sets the oscillator and selects bank 1 in one write.
- **Established** (page 21): the increment bit (INCR, bit 6 of `4Ah`) reads one from 122 microseconds before an update cycle starts until the cycle ends,
  while UIP in Register A reads one shortly before an update and zero for at least 244 microseconds after a zero read (page 11).
- **Established** (page 11): the update-in-progress bit of Register A is read-only; setting SET in
  Register B inhibits the update transfer and clears UIP. UIP reads 1 shortly before an update and 0 for at
  least 244 us after a read of 0, so a read that sees 0 has that long. Writing back a value just read leaves
  UIP alone.
- **Established** (pages 12 and 16): the countdown chain keeps counting while SET is 1; SET inhibits only the
  transfer into the bytes software sees, and page 16 says the update cycle runs once a second "regardless of
  the SET bit". Page 16 also puts the alarm comparison in that cycle, which suggests AF still sets. **Unknown**:
  whether UF and AF do set while SET is 1; would be settled by polling Register C across a second boundary with
  SET held on a part.
- **Inferred**: OpenBSD selects bank 1 in its clock routines and never selects bank 0 again. Its power
  driver then reads and writes the extended control byte through helpers that do no bank management.
  The bank therefore stays where software left it between accesses, and the sources do not say the part
  resets it.
- **Inferred**: Linux's time read sets SET in Register B, switches to bank 1, polls the increment bit
  (bit 6 of the extended control byte at 0x4A) until it clears, reads the calendar bytes and the
  century, switches back to bank 0 and clears SET. The increment bit must read zero outside an update.
  Linux polls it without a bound, so a bit stuck at one hangs the guest in probe. IRIX on Octane polls it too:
  see [the IRIX access routines](#year-base-and-century-as-irix-reads-them-ip30-ip32). The eight reads are `00h`, `02h`, `04h`, `06h`, `07h`, `08h`, `09h`
  and then the century at `48h`, all in bank 1. The time setter is the same sequence with `DM` written first and the fields written; the alarm paths add `01h`, `03h`,
  `05h` and `49h`, and the alarm setter clears AIE and reads Register C before writing.
- **Established**: when SET goes high it clears UIE (Maxim, page 12). Linux sets SET on every time read
  and alarm access, so an update-ended interrupt enabled by software is cleared by the next read. The
  IP30 platform data declares no UIE support, so Linux never meets this.
- **Inferred**: OpenBSD's read path differs. It selects bank 1, reads the data-mode bit, polls the
  update-in-progress bit of Register A instead of the increment bit, reads six fields and the century,
  and sets no SET. Its set path does set SET, forces 24-hour mode, writes eight fields including the day
  of the week and restores Register B.

## Driver probe (Linux, in order)

Each step is a read-modify-write of the named register.

1. Register A: set DV1 if clear, which starts the oscillator; clear DV2 and the rate-select bits; set DV0,
   which selects bank 1; write it back in one access.
2. Set E32K in the extended enable byte at 0x4B.
3. Set SET in Register B.
4. Poll the increment bit at 0x4A until it clears. Unbounded.
5. Register B: set or clear the data-mode bit from the platform's BCD choice, clear DSE, force 24-hour
   mode, converting both hours bytes first if the part was in 12-hour mode.
6. Clear SET.
7. Warn, and continue, if VRT in Register D is clear or VRT2 in 0x4A is clear.
8. Clear PIE, AIE and UIE; read Register C to clear PF, AF and UF; clear RIE, WIE and KSE in 0x4B;
   clear the wake-up, RAM-clear and kickstart flags in 0x4A; then set KSE alone.
9. Register the interrupt handler, then switch to bank 0.

Probe never reads the model byte, so a wrong model value probes without complaint. Only the sysfs and
proc views show it.

## Calendar format, hours and the century

- **Inferred**: the data-mode bit decides binary or BCD, and a driver must honour the bit on every field.
  The IP30 platform data asks for binary (`bcd_mode = false`). The IP32 data asks for BCD. OpenBSD reads
  the bit and converts to match. Both forms are real uses.
- **Inferred**: Linux forces 24-hour mode at probe and converts both the time hours and the alarm hours
  first if the part was in 12-hour mode.
- **Established**: the DSE bit selects the pre-2007 United States daylight-saving rule: the first Sunday
  in April and the last Sunday in October (Maxim, page 12). Linux clears DSE, because the rule is obsolete.
- **Inferred**: the century is the byte at 0x48 in bank 1. Linux computes the year as the year byte plus
  the century times 100, and restricts the RTC core to 2000 through 2099. OpenBSD does the same arithmetic
  without the restriction.

## Year base and century as IRIX reads them (IP30, IP32)

IRIX 6.5.30 has one `rtodc`/`wtodc` pair per platform. Both pairs read and write the year as a
century byte at bank-1 `48h` plus the year byte at `09h`. Neither applies an offset.

| Platform | Routines (6.5.30 `kernel.o`) | Access path | Data mode | Year on read | Year on write | Rating |
|---|---|---|---|---|---|---|
| IP30 (Octane) | `rtodc` `0x86b0`, `wtodc` `0x8874` (ELF64) | index and data ports behind the IOC3 serial lock (`slow_ioc3_sio`) | binary | `century * 100 + yy` | century = `year / 100` to `48h`; `yy = year % 100` to `09h` | established |
| IP32 (O2) | `rtodc` `0x124c8`, `wtodc` `0x126dc` (ELF32) | MACE ISA window at `0xbf3a0000`, byte at `base + (index << 8) + 7` | BCD | `BCD(48h) * 100 + BCD(09h)` | BCD of `year / 100` to `48h`; BCD of `year % 100` to `09h` | established |

- **Established.** IP30 `wtodc` writes B = `86h` before the fields (SET, data-mode bit set for binary,
  24-hour mode) and B = `06h` after them, which clears SET. `rtodc` writes neither B nor a calendar
  byte; it writes Register A = `30h` and reads. The field bytes are binary.
- **Established. IRIX on the Octane** (`0x88e4`, the access routine behind both): the read path first reads `4Ah`
  and, while INCR is 1, gives up, waits 100 us and retries with no limit (`0x8840`). It then reads `00h`, `02h`,
  `04h`, `07h`, `08h`, `09h`, `48h` and `06h`. The write path, after clearing SET, writes `00h` to `4Ah` (which
  clears PAB, RF, WF and KF) and reads Register C (`0x89d4` to `0x89ec`).
- **Established.** IP32 converts both bytes from BCD (`sra`/`andi` by `0x0f` and a multiply by 10).
  Its write path emits BCD for the century and the year.
- **Established.** Both calendar loops start at 1970 (`li at,1970` at `0x8c8c` on IP30, `li a4,1970`
  at `0x126f4` on IP32) and count the year up from there. Neither subtracts a base.
- **Established.** IP30 uses the Gregorian leap rule (divide by 4, 100 and 400). IP32 tests only
  `year & 3`.
- **Established.** The Linux header `include/linux/rtc/ds1685.h` defines `RTC_CENTURY` as
  `48h`, and `rtc-ds1685` computes `tm_year = years + century * 100 - 1900`. The IRIX read has the
  same form.
- **Datasheet established (pages 11 and 18); IRIX behaviour established.** The Linux header names bit 4 of Register A
  (`0Ah`) as the bank select, and the datasheet confirms it (DV0, pages 11 and 18). Read that way, IP30
  writes Register A = `30h` (bank 1 and oscillator enable) in both routines and never writes it again, so it
  leaves bank 1 selected. IP32 `rtodc` sets bit 4 (`0x12a7c`) and does not clear it. IP32 `wtodc` clears bit
  4 through the helper at `0x12e48`, which then clears bit 0 (mask `01h`) of `0Eh`. On the DS1685, `0Eh` is
  the first of the 50 user RAM bytes that both banks share (datasheet page 18), so that is a RAM-byte update.
  Bit 0 of `0Eh` is IRIX's bad-clock flag: `0x12dd8` clears the bank bit and sets it when the boot-time check
  finds the clock behind the file-system time or before a fixed date, `0x12e48` clears it once the time has been
  rewritten, and `0x12ebc` (called from `inittodr`) returns it so the kernel can warn that the date needs
  resetting. The other seven bits of `0Eh` are untouched by these three routines, which read and write
  the byte at high interrupt priority. **Established**
  (6.5.30 `kernel.o`, read in full; the flag's name and purpose also read in IRIX source).
- **Established.** The MACE 2.0 specification names the O2's clock an external Dallas DS1687 (printed page 121). The
  register set (`0Ah`, `0Bh`, century at `48h`, BCD mode) and the Linux IP32 platform data agree. No held reading of a
  board confirms the part fitted.
- **Established.** The IP32 time read/write routine (`0x129e8`, read in full) checks nothing: it
  has no status test and no retry, and the read path does not look at UIP or the increment bit. Its first call
  runs a one-time setup (`0x121f4`: Register B to BCD, 24-hour, no periodic, alarm or update-ended
  interrupt; bank 1; wake-up and kickstart flags cleared; PRS and KSE set in `4Bh` with E32K, RCE and WIE
  cleared; rate select cleared and bank 0 selected; and bit 8 of the MACE ISA interrupt mask set). A read then sets SET, selects bank 1, reads
  `00h`, `02h`, `04h` (masked `3Fh`), `07h` (`3Fh`), `08h` (`1Fh`), `09h`, `06h` (`07h`) and `48h`, and clears SET. A write
  sets DV1 and DV0, clears DV2, sets SET, writes the same eight bytes, then clears SET. There is no read-back
  check, so a part that ignores writes would go unnoticed except by the next `inittodr`, which re-reads the
  day of the week and rewrites it if it differs from the computed one. Bank 1 stays selected after a read.

## Interrupts

- **Inferred**: Linux's handler reads Register B and Register C. If the interrupt flag is set but none of
  PF, AF or UF is, it is one of the three extended sources, and it goes to bank 1 to find which. It leaves
  the part in bank 0. It is a shared, threaded, one-shot handler, and it returns "not mine" whenever it
  finds no event of the classic kind. On a level line an assertion with no flag and enable actually set
  produces a handler that neither handles nor clears it, which is a storm.
- **Inferred, Linux's account only**: on IP30 the clock is added without the IOC3's interrupt domain, so
  its interrupt number is a Bridge interrupt taken whole. Linux asks the Bridge for pin 6 by mapping
  slot 6, pin 0, and the IP30 table leaves that route at its default. So Linux puts the clock on Bridge
  interrupt pin 6 and the IOC3 on pin 4. Slot 6 is a lookup key and no PCI slot is populated.
- **Established, OpenBSD**: the Octane Bridge's interrupt pin 6 is the power-switch signal, wired to a HEART
  interrupt bit ([bridge-family.md](../bridge/family.md), item 7). That agrees with Linux's pin 6 and suggests
  the power path runs pin 6 to HEART. Neither of these two says the clock drives the pin; the IRIX bullet below is the nearest evidence.
- **Inferred, OpenBSD**: the power button reaches the kernel through HEART's power interrupt, not through
  the clock. Its handler clears the HEART condition first and then reads the clock's kickstart flag.
- **Established, IRIX (IP30)**: the kernel names Bridge interrupt pin 6 the soft power switch and pin 7
  the AC-fail line, and gives pin 6 its own HEART vector and a power handler. It installs no other handler for
  a clock interrupt. The handler acknowledges the event by writing zero to Extended Control 4A with the
  oscillator on, which clears the kickstart, wake-up and RAM-clear flags. So IRIX treats pin 6 as the clock's
  kickstart output, which agrees with Linux's pin 6 and with OpenBSD's power-button path. **Inferred**: that the
  clock's IRQ pin is what drives pin 6. IRIX never states the wire, and a board schematic would settle it.
- **Established** (MACE specification pages 121, 125 and 133, as read on [the IP32 platform page](../../platforms/ip32/mace-base.md#rtc-frontend)):
  on the O2 the calendar clock's interrupt is MACE ISA status bit 8 (mask `0x100`). **Established**:
  IRIX installs its power handler on that bit. The handler checks the clock's interrupt flag, selects bank 1
  and clears the low three bits of 4Ah, the same acknowledgement the Octane uses.
- **Reading**: the kernels agree that the clock records the event. Linux and IRIX put it on Bridge pin 6, and
  OpenBSD reads it through HEART's power bit, which IRIX wires to the same pin. A clock output that nothing
  unmasks is invisible, so OpenBSD's behaviour does not show the clock's line is absent.

## Power, kickstart, wake-up and RAM clear

- **Established** (6.5.30 `kernel.o`): IRIX arms the wake-up alarm for automatic power-on. On IP30
  (`set_autopoweron` `0x8af0`) it writes Register A = `30h`, then `01h`, `03h`, `05h` and `49h`, and sets WIE and
  KSE in `4Bh`. On IP32 (`0x12f20`) it writes `03h`, `05h`, `49h`, `01h` = `C0h` (don't care) and sets WIE.
- **Established** (same object): IRIX powers off by setting PAB. IP30 (`cpu_soft_powerdown` `0x8ee0`) writes
  Register A = `30h`, sets `4Bh` to `(old & 2Ah) | 81h` (ABE and KSE on; CS, PRS and WIE kept; E32K, RCE and RIE
  off), writes `4Ah` = `08h`, then loops: reads `0Eh`, waits 10 s, writes `4Ah` = `08h` again. IP32
  (`cpu_powerdown` `0x11124`) selects bank 1, sets ABE and KSE, clears the three flags, sets PAB, puts the
  bank bit back as it found it, waits 2 s around a console message and repeats.
- **Established**: PAB, bit 3 of 0x4A. Zero makes the PWR pin active low. One makes it high impedance
  (Maxim, page 21). Software may write it either way, and the part clears it whenever WF and WIE, or KF and KSE, are both
  set (page 21), so a power-off write while one of those pairs is set does not stick. The datasheet does not say when the clear
  happens (at the flag event or at the next access): **unknown**, settled by writing PAB with a pair set and reading `4Ah` back on a part.
  Linux's power-off path writes PAB as one, which never returns.
- **Inferred**: Linux's power-off path forces the oscillator on and the countdown chain out of reset,
  checks VRT2, enables ABE, WIE and KSE when the auxiliary battery is good, writes PAB and spins. It leaves the part in bank 1.
- **Established**: a low-going transition on the KS pin while the system is unpowered drives PWR low to
  switch the supply on and sets KF. With VCC present the same pin is an interrupt input (Maxim, pages 5
  and 19 to 20). The vendor says the pin is meant for "such events as a key closure or modem-ring detect".
- **Inferred**: on the Octane the KS pin is the power button. Linux treats a kickstart as a button press:
  it clears KSE, clears KF, sleeps 500 ms, re-enables KSE, then calls the platform's pre-power-off hook
  or powers down. OpenBSD clears KF to debounce a press. Two kernels support this identification, and
  the vendor does not state it.
- **Established**: with WIE set (and the oscillator running, DV2:DV0 = 01X, and an auxiliary battery when VCC is absent), the wake-up alarm matches the date alarm at 0x49 together with the hours, minutes and
  seconds alarm bytes. It drives PWR low and sets WF, whatever AIE says (Maxim, pages 19 and 22). With VCC applied
  the flag sets whatever WIE says: page 14 states that the flag bits are set regardless of their enables, and
  with WIE 0 the flag drives neither PWR nor IRQ (page 22).
- **Established**: a low-going transition on RCLR, with RCE set and RF clear, sets all 242 bytes of user
  RAM to ones and sets RF. An uncleared RF blocks the next clear. All accesses are locked out for the
  recovery time tREC. Page 20 calls it a minimum; the timing table on page 29 lists 150 ms in its typical
  column (Maxim, pages 5, 20 and 29).
- **Inferred**: nothing in the sources drives RCLR on an Octane; RCE, RIE and RF are still ordinary register bits a guest can read back.
- **Inferred**: Linux sleeps 150 ms after servicing a RAM clear. It disables the three extended enables at
  probe and at remove and clears the flags by writing zeros; probe then re-enables KSE alone.
- **Unknown**: whether a RAM clear reaches the extended RAM. The RCLR pin text (page 5) and the RAM-clear
  section (page 20) say the 242 bytes of user RAM go to FFh, and 242 is the 114 bank-0 bytes plus the 128
  extended bytes. The same page 20 paragraph says the clear has no effect on the clock and calendar or on the
  contents of the extended RAM. The datasheet contradicts itself; the extended-RAM unit entry records both. Route: fill the extended RAM with a pattern, pulse RCLR
  with RCE set and RF clear on a part, and read the extended bytes back (or find the DS17x85 sheet's wording of the same function).

## Non-volatile RAM

- **Established** (Maxim DS1685/DS1687 datasheet, printed page 14): the 242 general-purpose NV RAM bytes have no dedicated
  function and are fully available during the update cycle, unlike the time, calendar and alarm registers, which are fully
  available only while UIP reads 0 (page 11).
- **Established** (page 18, Figure 5): bank-0 user RAM is 114 bytes: 50 from 0x0E to 0x3F, present in both
  banks, and 64 from 0x40 to 0x7F, present only in bank 0. Linux's `NVRAM_SZ_TIME` and `NVRAM_SZ_BANK0` agree.
- **Established**: the extended RAM is addressed by a seven-bit address written to 0x50 and read or written at
  0x53. The address does not advance by itself on this part (Maxim, page 21).
- **Established** (pages 14 and 21): 128 extended bytes behind the ports, and 114 plus 128 is the 242 bytes of
  user RAM. The extended RAM is distinct from the 114 bank-0 bytes.
- **Inferred**: Linux's read path rewrites the address before every byte, which the part requires. Its
  DS17x85 path sets burst mode and writes the address once instead, and that is a different part.
- **Inferred, a driver defect**: Linux's write path cannot reach the extended RAM. Its loop over the
  64-byte run writes the bare base every time and never advances the position, so the position sticks
  below the bank-0 total and control never reaches the bank-1 section.
- **Inferred, a second defect**: the read path advances the position, but from the 51st byte of one call on it
  reads register `40h` + position instead of `0Eh` + position. A whole-store read from 0 therefore asks for `72h`
  to `B1h` for positions 50 to 113, the upper part of which is past the 7-bit register space. Nothing here says
  the part behaves so; both are driver slips.
- Linux exposes the 242 bytes as unstructured storage. The layout IRIX gives them is in open question 4
  (established); what a particular Octane's bytes hold is **unknown** until a real part is read.

## Identification

- **Established** (page 19): the model byte is at 0x40 and reads 71h, and six unique serial bytes follow it at
  0x41 to 0x46. All eight bytes are read-only. The sysfs and proc views of Linux show them.
- **Established**: 0x47 holds a CRC byte used to validate the bytes at 0x40 to 0x46 (Maxim, as quoted).
  The sources give no polynomial, so the check cannot be reproduced from this page, and no driver
  consulted validates it.

## Periodic interrupt, square wave, and the other bits

- **Inferred**: Linux clears the periodic rate bits at probe and sets E32K, so no periodic interrupt is
  armed. The RTC core dropped hardware periodic interrupts in favour of timers, and the rate table in the
  Linux header is unused.
- **Inferred**: no source consulted says an Octane consumes the SQW pin, and no driver reads back a
  waveform. Linux sets E32K at probe and prints both E32K and SQWE, so they must read back as written.
- **Established**: the crystal-select bit is inert on the DS1687 (the vendor says so). On the DS1685 it selects
  an analogue setting. It is stored and read back.
- **Inferred**: VRT and VRT2 reading zero means an exhausted cell. Linux prints warnings at probe and carries on.
- **Established** (page 22): PRS 0 releases PWR to high impedance when the part enters power-fail and PRS 1
  keeps PWR active.
- **Established** (pages 22 and 23): the SMI recovery stack at 0x4E and 0x4F is a PC BIOS recovery aid. The
  chip pushes every latched register address into a four-deep stack, and only the third and fourth entries
  (RTC ADDRESS-2 and -3) are readable, one byte each: bit 7 is DV0 and bits 6:0 are the address. No driver
  consulted reads it. **Established**: neither the IRIX kernel nor the IRIX standalone PROM library names
  a register at 4Eh or 4Fh (their clock macros cover only the time, alarm, control, century, extended-control and
  extended-RAM registers), and a search of the shipped Octane PROM image for those two index values finds no store
  of either to the clock's index port. So an Octane's software does not use the stack. The PROM image was
  searched by literal, not traced in full. The datasheet does not say whether the two bytes can be written.

## Parts this page does not cover

The DS17x85 and DS17x87 and the DS1689 and DS1693 have larger extended RAM, burst mode, a write counter and
power-cycle counters, and the Linux driver selects between them at compile time. The DS1685 has none of these.

## Reset values

**Established** (datasheet pages 5, 8 and 9): the state of the registers is not defined when power is first applied ("unless otherwise specified", table 2A note 1),
except that applying VCC sets DV1 (oscillator on) and E32K (page 5), and the oscillator enable bit is set on power-up if it was off (page 8); the part is reachable after tREC, 150 ms typical.
**Established** (pages 20 and 21): PAB (bit 3 of `4Ah`) is cleared to 0 automatically by a successful power-on that a wake-up or kickstart started, and the part also clears it whenever WF and WIE, or KF and KSE, are both set; a power-up by other means gives it no stated value. The model byte at
`40h` reads `71h` and the reserved bank-1 locations read zero. Registers C and D read zero in their unused bits (page 13). There is no reset pin; RCLR is only a RAM-clear input.
**Unknown:** the value of DV0 (bank), the other control bits (PAB included, after a power-up that no wake-up or kickstart caused) and the 242 RAM bytes after a first power-up; would be settled by a measured power-up read or firmware that relies on a state before its
first write. A guest must therefore select the bank itself, as Linux does in probe step 1 and OpenBSD in every clock routine.

## Byte order and the byte bus

**Established** (datasheet pages 9 and 18): every register is eight bits, so no field spans a byte; the century and year are separate bytes and the calendar format (binary or BCD)
is the DM bit. **Established:** the Octane reaches the part through two byte ports on the IOC3 byte bus (an index port and a data port), and the byte lane a driver reaches depends on its accessor: OpenBSD's Bridge reads the select itself (offset 0), Linux's `readb` exclusive-ors the address with 3 (offset 3), both read in source (see Placement), while IRIX uses the bare select address; the O2 reaches it through a MACE window one byte every 0x100, byte lane 7 of
a 64-bit word ("Year base and century as IRIX reads them"). Whether the IOC3 select answers across its whole span is **unknown**, but the IRIX header says only the chip select is decoded, so any address inside a select reaches the part (open question 1).

## Error behaviour

- **Battery.** VRT in Register D reads 0 when the cell is exhausted, and the time and RAM are then questionable; VRT is not writable (**established**, page 13). VRT2 in `4Ah`
  is the auxiliary-battery counterpart (page 21) and the datasheet does not say whether a write to it is ignored (open question 7). Linux warns at probe and carries on.
- **Invalid calendar writes.** Invalid time and date entries give undefined operation, and a calendar read during an update can mix fields (page 8). A caller must hold SET
  or poll UIP/INCR ("Banks and the update cycle").
- **Locked-out access.** With VCC below VPF accesses are ignored and outputs are high impedance (page 8); after a RAM clear all accesses are locked out for tREC.
- **Interrupt flags.** PF, AF and UF clear on a read of Register C; IRQF follows the enabled flags (page 13). A flag that is set but not enabled does not drive IRQ.
- **Established:** an out-of-range or unexpected bank value is not detected by any driver; the Linux write defect and unbounded poll are in "Errata and driver workarounds".

## Timing and ordering

**Established:** the countdown chain updates the time once per second, 500 ms after the oscillator is enabled with DV2 clear (page 11); UIP is high shortly before an update and the
time is stable for at least 244 microseconds after UIP reads 0 (page 11); SET inhibits the update (page 12); tREC after power-up is 150 ms in the typical column of the timing table (pages 5 and 29) and the RAM-clear lock-out is "a minimum recovery time" tREC (page 20); whether 150 ms is a minimum
or a typical value is open (question 9). **Inferred:** the Linux order is SET first, bank switch second, INCR poll third, data fourth, then restore bank and clear SET, or poll UIP in bank 1
with no SET on the read path (OpenBSD); both are listed in "Banks and the update cycle" and "Driver probe (Linux, in order)". The bank bit must be written in the same register
access that preserves the other Register A bits.

## Revision differences

The DS1685 is the die and the DS1687 the same die in a package with the crystal and cell; they share one datasheet, document 19-5215 (revision 10/12 held; Linux cites 4/10; page 34 lists
the 10/12 change as a corrected silicon model number and address formatting). The DS17x85,
DS17x87, DS1689 and DS1693 differ in extended RAM size, burst mode and counters ("Parts this page does not cover"), and the 3 V and 5 V versions differ in VPF and access limits (page 8). IRIX
treats the O2 and Octane parts alike except for the data mode (binary on IP30, BCD on IP32). No per-revision difference of the die itself is stated in the held datasheet.

## Errata and driver workarounds

The held datasheet carries no errata list; its revision history is on page 34. **Established, driver defects and workarounds:** Linux's unbounded INCR poll hangs probe if the bit
reads one; its nvram write path never reaches the extended RAM and its read path uses the wrong registers after
the 50th byte of a call ("Non-volatile RAM"); Linux clears DSE because the built-in United States rule is obsolete; OpenBSD leaves the bank at 1 and
its power driver depends on it ("Banks and the update cycle"); Linux sleeps 150 ms after a RAM clear. **Unknown:** whether the part has undocumented errata; would be settled by a Maxim
errata note for the DS1685, which no held document supplies.

## Board wiring

Octane and Octane2 (IP30): behind the IOC3 byte bus, two selects; the interrupt route to the Bridge is pin 6 (Linux and IRIX; the wire itself is open, "Interrupts", open question 2); KS is the power
button on the evidence of two kernels ("Power, kickstart, wake-up and RAM clear"). O2 (IP32): the part sits in the MACE external ISA block at `0x3a0000`, one register per 256 bytes, and
the calendar clock raises MACE ISA interrupt bit 8 (established in the MACE specification, "Interrupts"; [MACE page](../mace/README.md)); the interrupt wiring above MACE is on [the IP32 platform page](../../platforms/ip32/mace-base.md).

## Open questions

1. **Byte-bus span.** Which byte lane each driver uses is answered ("Placement": OpenBSD reads offset 0, Linux
   offset 3, and the chip-select-only decode lets both work). Still open: how wide one select's decode window is, since
   the selects are `0x20000` apart and the part decodes only the select. Settled by the IOC3's byte-bus
   description or a board schematic.
2. **The Bridge interrupt route.** Linux puts the clock on Bridge pin 6, and OpenBSD takes the power event from
   HEART. IRIX handles pin 6 as the clock's kickstart signal and acknowledges it in the clock
   ("Interrupts"). Whether the clock's IRQ pin or only its KS-driven PWR path reaches pin 6 is unsettled.
   Settled by a board schematic.
3. **The CRC polynomial.** The datasheet gives none, and no IRIX 6.5.7 source consulted (kernel clock and nvram
   code, the standalone clock library, the diagnostic RTC tests) reads registers `40h` to `47h`, so no shipped
   software here checks it. Maxim's 1-Wire ROM numbers use the CRC-8 polynomial x^8 + x^5 + x^4 + 1, which is a
   hypothesis for this serial number, not a fact about this part (inferred by sibling at best). Settled by a Dallas
   or Maxim note on this 64-bit serial number, or by a PROM routine that checks the bytes.
4. **Firmware use of the 242 bytes.** Answered in outline. The IRIX standalone PROM library and kernel treat the
   242 bytes as one table of firmware variables (checksum, layout revision, console selection, baud rates, boot
   and diagnostic flags, a password key and others) addressed by a logical offset n from 0. Offsets 0 to 113 are
   registers `0Eh` + n, read through bank 0 (the 50 shared bytes and the 64 bank-0-only bytes). Offsets 114 to 241
   go through the extended-RAM ports: the address port gets `(0Eh + n) & 7Fh`, so the 128 extended bytes are
   covered in order from address 0. The library reads every byte once into a memory copy and serves later
   reads from it. The Ethernet address is not read from these bytes (the PROM takes it from the one-wire
   part). **Established** (IRIX 6.5.5 source and its nvram header, layout revision 7, read in own words;
   the offsets, defaults and checksum were checked against the 6.5.30 PROM image on
   [the IP30 environment page](../../software/firmware/ip30/prom-environment.md)). The layout, by logical offset n and length in bytes:
   0 is a byte reserved for clock diagnostics; 1 (1) checksum; 2 (1) layout revision; 3 (2) console selection;
   5 (6) text-port background colour; 11 (8) initial baud rate; 19 (1) diskless flag; 20 (1) autoload flag;
   21 (8) diagnostic mode; 29 (20) network address; 49 (1) no-keyboard flag; 50 (5) keyboard map override;
   55 (17) password key; 72 (3) boot volume; 75 (1) logo flag; 76 (8) debugger-port baud rate; 84 (1) AC-fail
   recovery; 85 (8) monitor override; 93 (1) reboot-after-panic; 94 (1) boot-tune select; 95 (6) base Ethernet mode;
   101 (2) CPU-disable word; 103 (1) auto power-on; 104 to 115 three 4-byte flash counts; 116 (4) uptime counter;
   120 (1) uncached-PROM hook; 121 (2) boot-flag word; 123 to 241 (119) free. The sizes sum to 242. The source
   keeps the system partition, loader, load file, load options and fan setting in flash, not in this part.
   A byte-for-byte reading of a real Octane's bytes would settle what a particular machine holds.
5. **Power-up and reset contents.** The datasheet says the register state is undefined at power-up except that
   DV1 and E32K are set when VCC is applied, and PAB clears on a successful wake-up or kickstart power-on and whenever an enabled WF or KF is set
   ("Reset values"). DV0
   (the bank bit) and the other register bits have no stated value, so the unit lists no reset values apart from
   the model byte and the reserved locations. Settled by a measured power-up read, or a firmware path that relies
   on a state before its first write.
6. **The RAM-clear sentence.** The datasheet says both that RCLR clears 242 bytes (114 plus 128) and that the
   extended RAM is unaffected. Settled by the DS17x85 sheet's wording for the same function or a part measurement.
7. **Status bits in Extended Control 4A.** The datasheet calls VRT2 and INCR status bits but never says a write to
   them is ignored, so the unit carries no read-only mask for the register. Whether the extended-RAM address
   reads back, and whether the SMI stack bytes are writable, are not stated either. Settled by a part read or
   a later datasheet revision.

8. **Which day-of-week value is Sunday.** The datasheet gives 01 to 07 only, so the part itself has no
   notion of Sunday: it counts 1 to 7 and wraps, from whatever software loaded. IRIX on both machines writes 1
   for Sunday (**established**: 6.5.30 `wtodc` on IP30 at `0x88b0` to `0x88cc` computes
   `(days since 1 January 1970 + 4) mod 7 + 1`, and the IP32 helper at `0x131d8` returns the same numbering, because
   1 January 1970 was a Thursday and comes out as 5), and NetBSD's header agrees. Nothing here is a read from a
   part.
9. **Whether tREC is a minimum or a typical.** Page 20 calls it the minimum recovery time, but the power-up tables (page 29) list 150 ms in the typical column and leave the minimum empty, for both the 5 V and 3 V parts. Settled by the DS17x85 sheet's wording for the same figure, or a part measurement.

## Not carried here

The sources also cover material that is not a fact about the hardware: software design choices, storage
formats and sizes for saved clock state, and review history. None of it is imported. Restricted source: none.
No vendor source tree was used for this page.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](registers.md#registers) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Driver probe (Linux, in order)](#driver-probe-linux-in-order) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | Not applicable: the chip is a byte-wide peripheral with no bus master or request pin (datasheet pin descriptions, pages 3 to 7) |
| byte order | [Byte order and the byte bus](#byte-order-and-the-byte-bus) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Year base and century as IRIX reads them](#year-base-and-century-as-irix-reads-them-ip30-ip32) |
| pixel formats and arithmetic | Not applicable: the chip stores calendar fields and RAM, not pixels |
| algorithms | [Calendar format, hours and the century](#calendar-format-hours-and-the-century) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 9 gaps fixed, 9 hardware-only, 10 model approximations listed below. Partial: the page changed after this read and needs a fresh one.

- Power-up state: the model starts in bank 0, binary (BCD on O2), 24-hour, RAM zero and VRT/VRT2 set; the datasheet gives none of these.
- Reset: the model keeps bank, SET and RAM and clears PAB, though no PAB value is stated for an ordinary power-up.
- Update cycle: INCR always reads 0, and no UF or AF sets while SET is 1.
- Pins: no KS, RCLR or tREC, so no power-button kickstart, RAM clear or lock-out; KF and RF set only by guest writes.
- Interrupt: the Octane model leaves the clock's output unconnected, against the inferred Bridge pin 6 route.
- Serial number: zero unless the board sets one; then the model uses the one-wire CRC-8, which this page calls a hypothesis.
- SMI stack: not latched; reads zero.
- Daylight saving: DSE is stored and the rule is not applied.
- Byte bus: only the first four bytes of each select answer.
- Address port: the index is masked to 7 bits and a read returns the latch.
