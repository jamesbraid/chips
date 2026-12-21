# IP27 PROM environment: the base I/O Timekeeper NVRAM and the node flash log

Also searched as: PROM log, `ip27log`, `LastModule`, `Origin200Module`, module id storage, `initlog`, inventory records, `NVOFF_PNT`, "Updated new configuration", M48T35 offset `0x14ff`.

Question answered: on an Origin 200, Origin 2000 or Onyx2, where do the PROMs keep their environment variables, how is the store protected, and what
bytes does `setenv` leave behind (the case that matters is `setenv console d`). Ratings follow [AGENTS.md](../../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown.

## Evidence

- IRIX software (source not cited): the standalone-library NVRAM code, its NVRAM header and the flash-log code. Read in full; facts are in our own words.
- `root/firmware/io6prom.img` (segment `io6prom`, load `0x11c00000`) and `root/firmware/ip27prom.img` (load `0x1fc00000`), unpacked from the PROM images and read as a disassembly (objdump) and, for the IO6 routines below, in Ghidra as a flat image at `0x11c00000`. Read and matching the source: the checksum routine
  (`0x11c799e0`), the byte writer (`0x11c7bf8c`), the multi-byte writer (`0x11c7bfe8`), the checksum updater (`0x11c7bf20`), the validity test
  (`0x11c7a32c`), the validity setter (`0x11c7a04c`), the start-up path with the reinitialise message (`0x11c81b40`) and the 42-row variable table
  (`0x11ca7e28`, 48 bytes a row). In the node PROM: the three NVRAM reads (`0x1fc27b58`, `0x1fc3c86c`, `0x1fc3ffe0`) and the log header writer
  (`0x1fc0ab68`).
- Nothing was read from a real machine. The part is in [baseio](../../../devices/baseio/README.md) and the IOC3 window in [ioc3](../../../devices/ioc3/README.md).

## Where it lives

| Store | Part and access | Holds | Rating |
|---|---|---|---|
| Timekeeper NVRAM | ST M48T35, 32 KiB, byte-wide, on the base I/O board's IOC3 byte-bus select 0 (IOC3 base + `0x80000`). The clock is in its top eight bytes (`0x7ff8` to `0x7fff`) | every ARCS-style variable, including `console`; hardware inventory and name tables; all of it behind one checksum | established (source; the part marking is inferred in [baseio](../../../devices/baseio/README.md)) |
| Node boot flash, sectors 14 and 15 (flash offsets `0xe0000` to `0xfffff`) | the 1 MiB flash of each node board, read through the Hub | the node PROM's own variables and its message log | established (source) |
| Base I/O board flash | 1 MiB, code only: the flash command erases sectors 0 to 13 and refuses a larger image | no variables | inferred (source: the flash command touches only sectors 0 to 13 and no log call names this device) |
| Module system controller NVRAM | 2 KiB, behind the controller (`scr`, `scw` commands) | not a PROM environment store; not traced | unknown |

The IOC3 itself has no NVRAM. `console` lives in the Timekeeper NVRAM, at offset `0x0f`, **not** in the flash log. Established.

Offsets `0x00` to `0x0d` are never read, written or checksummed on this part (the header reserves them for a different clock chip). The IO6 PROM
reads and writes the master base I/O board's part; every other base I/O board's part is a slave that the master mirrors (below). Established.

## Layout of the Timekeeper NVRAM

Fixed offset, fixed length, one NUL-padded ASCII field per variable; offsets are into the 32 KiB part. Layout revision 4. Every row below was read
from the shipped IO6 PROM's table and agrees with IRIX software (source not cited), which lacks only `dumpdev` and `tg0mode` at the end. Established.

| Offset | Len | Variable | Default | Offset | Len | Variable | Default |
|---|---|---|---|---|---|---|---|
| `0x000e` | 1 | layout revision | `4` (byte) | `0x0426` | 2 | `diagmode` | empty |
| `0x000f` | 2 | `console` | `d` | `0x0428` | 4 | `netaddr` (raw bytes) | `192.0.2.1` |
| `0x0011` | 128 | `ConsolePath` | `default` | `0x042c` | 1 | `nogfxkbd` | empty |
| `0x0091` | 128 | `SystemPartition` | `dksc(0,1,8)` | `0x042d` | 5 | `keybd` | empty |
| `0x0111` | 128 | `OSLoader` | `sash` | `0x0432` | 6 | `lang` | empty |
| `0x0191` | 128 | `OSLoadFilename` | `unix` | `0x0438` | 17 | `passwd_key` | empty |
| `0x0211` | 128 | `OSLoadOptions` | empty | `0x0449` | 17 | `netpasswd_key` | empty |
| `0x0291` | 6 | `pagecolor` | empty | `0x045a` | 1 | `scsiretries` | empty |
| `0x0297` | 5 | `dbaud` | `9600` | `0x045b` | 3 | `volume` | `80` |
| `0x029c` | 128 | `dbgtty` | `/dev/tty/ioc30` | `0x045e` | 6 | `ef0mode` | empty |
| `0x031c` | 1 | `diskless` | `0` | `0x0464` | 2 | `scsihostid` | `00` |
| `0x031d` | 8 | `TimeZone` | `PST8PDT` | `0x0466` | 1 | `sgilogo` | `y` |
| `0x0325` | 128 | `OSLoadPartition` | `dksc(0,1,0)` | `0x0467` | 1 | `nogui` | empty |
| `0x03a5` | 1 | `AutoLoad` (`Y` or `N`) | `N` | `0x0468` | 1 | `nonstop` | `0` |
| `0x03a6` | 128 | `root` | `dks0d1s0` | `0x0469` | 1 | `fastmem` | empty |
| `0x046a` | 5 | `rbaud` | `19200` | `0x046f` | 8 | restart block (not checksummed) | zero |
| `0x0477` | 50 | `AltOSPath` | empty | `0x04bb` | 1 | `rebound` | empty |
| **`0x04bc`** | 1 | **checksum** | computed | `0x34c0` | 128 | `gConsoleIn` | `default` |
| `0x3540` | 128 | `gConsoleOut` | `default` | `0x35c1` | 1 | `ProbeAllScsi` | `n` |
| `0x35c2` | 128 | `ProbeWhichScsi` | empty | `0x3643` | 128 | `oldConsolePath` | empty |
| `0x36f9` | 128 | `dbgname` | empty | `0x377c` | 128 | `swap` | empty |
| `0x37fc` | 1 | `RestorePartEnv` | `y` | `0x3801` | 1 | stored partition id | not in table |
| `0x3802` | 128 | stored console path | not in table | `0x3883` | 1 | clock leap-cycle marker | not in table |
| `0x3885` | 128 | `dumpdev` | empty | `0x3905` | 32 | `tg0mode` | empty |
| `0x7fcb` | 1 | stored partition id (reinit writes `0xff`) | `0xff` | `0x7fd1` | | end of checksummed area | |

Between the named fields sit the inventory table, name table and error area (4 KiB each, each behind a valid-marker byte) and free space. The part
has no `eaddr` row: the Ethernet address is not kept here. Established for the rows above; the free-space contents are unknown.

## The clock bytes (Origin 200, 2000 and Onyx2 base I/O)

Read in the IRIX 6.5.30 `unix.IP27` (`rtodc` `0xc0000000000487b0`, `wtodc` `0xc000000000048e20`) and the IO6 PROM (`io6prom.img`, load `0x11c00000`, the read routine around `0x11c20468`). **Established** unless marked.

- **Lanes.** Every access is a single byte (`lbu` and `sb`) at a natural address from the IOC3 byte-bus base plus `0x80000`; the processors are big-endian and no lane swap is applied. The registers are
  contiguous bytes, not words on a stride. A little-endian processor's lanes through the IOC3 byte bus are not read and are **unknown**.
- **Map (layout 1, the Timekeeper's).** Control `0x7ff8`, BCD seconds `0x7ff9`, minutes `0x7ffa`, hours `0x7ffb`, weekday `0x7ffc`, date `0x7ffd`, month `0x7ffe`, year `0x7fff`.
  Read: write `0x40` to `0x7ff8`, read the six bytes (the weekday is not read), write 0 to `0x7ff8` (kernel `0xc000000000048c60` to `0xc000000000048d24`; PROM `0x11c204c4` to `0x11c20588`).
  Write (kernel `wtodc`, `0xc0000000000492a0` to `0xc0000000000492d8` and on): `0x80` to `0x7ff8`, the fields, 0 to the weekday byte `0x7ffc`, then 0 to `0x7ff8`. No century byte is read or written.
- **Layout choice.** For an IOC3 (identification word `0x000310a9`) the kernel first probes the byte bus: writes 0 to byte `0xb`, `0xff` to byte 6, `0x80` to byte `0xb` and reads byte 6
  (`0xc000000000048c2c` to `0xc000000000048c3c`). On a Dallas part byte `0xb` is its control register and byte 6 its day register, so the `0xff` does not come back; on a Timekeeper both are plain storage and the `0xff` returns unchanged. A part with RAM at byte 6 answers `0xff` and selects layout 1; otherwise a Dallas DS1286-style map is used (seconds, minutes, hours, date, month, year at bytes 1, 2, 4, 8, 9, `0xa`, as in the 6.5.30 IP35 kernel).
  The branch targets after the probe were matched to the IP35 reading, not traced separately: **inferred**. A window that answered only the top eight bytes, or answered the low bytes as zero, would be taken for the Dallas part and driven through the wrong register set (inferred from the probe). The base I/O board's part is RAM-backed, so layout 1 applies (inferred; the part marking is on the baseio page).
- **Year base: 1970.** The BCD year is added to 1970 on read (kernel `addiu ...,1970` at `0xc0000000000489ac`; PROM `addiu ...,1970` at `0x11c20490`) and 1970 is subtracted on write (`0xc000000000048ed8`).
  There is no pivot: two-digit years 0 to 99 give 1970 to 2069. A field out of range (seconds or minutes 60 or more, hours 24 or more, date 32 or more, month 13 or more) prints a warning and the kernel sets 1998. The IP35 kernel
  uses 1968 and the IP35 monitor 1970 ([IOC4 byte bus](../../../devices/ioc4/bytebus-clock.md)); do not reuse that kernel's base here.

- **Wiring and neighbours.** The Origin 200 wires byte-bus select 0 only. The Dallas DS1687 and DS1386 alternates on selects 1 and 2 belong to other machines and are reached through an address port and a data port. Whether the board routes an interrupt line from this part anywhere is not established by any source held (unknown; the controller's wiring would settle it). OpenBSD's header describes the eight bytes just below the clock as a bank present only on "recenter" models whose purpose its author did not know; they sit where the M48T59's alarm and watchdog registers sit, so they are plausibly the same registers (inferred from position; nothing in the IRIX or PROM paths read here touches them).
- **Part datasheet slip.** The ST M48T35 text in its section 3.5 names the day-of-week register `1FFCh`, a leftover from a smaller sibling part; its register table gives `7FFCh`, which is the offset used here (the part's top eight bytes are `0x7ff8` to `0x7fff`).
- **Byte lanes in Linux.** A Linux commit of 9 January 2020 ("MIPS: SGI-IP27: fix readb/writeb addressing", `10cf8300ecad`) changed the IP27 byte accessor and both register structures together; the 2018 tree at 4.19-rc1 (identity swizzle, ordinary-order structure) predates it. Both combinations put the same plain offsets on the bus, so a Linux byte access to this window or to the serial registers should arrive at the plain offset; an arrival XORed with 3 would mean a swizzle applied somewhere not accounted for (software expectation, prediction not tested).

### The leap-cycle cell at `0x3883`

**Established** for what IRIX does with it, **unknown** for the PROMs: neither the IO6 PROM nor the node PROM names `0x3883` (no load or store of that offset in either image; the IO6 clock routine at `0x11c20468` does not touch it).

- IRIX reads it in `rtodc` (`get_nvreg(0x3883)`, `0xc00000000004897c`) after the clock bytes. The values it accepts are 1 and 2; the accepted values are confirmed in the 6.5.30 kernel as well as in the 6.5.5 and 6.5.7 sources. Any other value prints a warning (`cmn_err`, `0xc000000000048df0`) and `rtodc` then takes the stored cycle to be the current one, so no day is added or removed. In the 6.5.7 source the same branch also marks the time bogus, and `rtodc` then calls `wtodc` with the time it has computed (`0xc000000000048b5c` is the 6.5.30 call), which rewrites the marker and the clock cells.
- IRIX writes it in `wtodc` (`set_nvreg(0x3883, f + 1)`, `0xc000000000048f90`), then updates the NVRAM checksum (`update_checksum`, `0xc000000000048fa0`), and only then writes the clock cells. In that order the marker and checksum are in storage before the part is touched; a reset between them leaves a marker that matches the old clock. Established (IRIX 6.5.7 source; order matched in the 6.5.30 kernel).
- **The rule (established, IRIX 6.5.7 source).** With `yy` the two-digit cell value and `month` the calendar month, the cell holds 2 when (`yy` mod 4 is 2 and `month` is 3 or later), or `yy` mod 4 is 3, or (`yy` mod 4 is 0 and `month` is before 3); otherwise it holds 1. `rtodc` computes the same value for the time it just read and compares it with the stored one: if the current value is greater than the stored one it takes one day off the time it reports, if smaller it adds one day, and either way marks the time bogus so that `rtodc` writes the corrected time back (the 6.5.30 kernel has one exception, below). So 2 marks the cell range from March of a year cell that is 2 mod 4 to February of the next multiple of four. A clock written in one range and read in the other is a day off the true calendar, and the shift corrects exactly that.
- **Why it exists (established, IRIX 6.5.7 source).** The source's own comment says the year cell is counted from 1970, which is not a leap year, so the part's divisible-by-four leap tracking is two years out of step with the true calendar, and the offset cannot be changed without shifting every machine's clock by the difference; the cell records which side of that skew the clock was last written on. The same comment says new machines should use a base such as 1968.
- **Worked consequence (inferred from the rule; not measured on a part).** The cell value 54 is 2024. True 29 February 2024 is not a day the part has, because the part gives its leap day to cell values divisible by four. At true 1 March 2024 the part already shows 2 March, and it falls back into step at its own 29 February in cell 56 (2026). Between those dates the marker is 2. A guest that adds 1970 to the cell and reads the part directly (OpenBSD and Linux do, with no marker) would therefore see a 29 February in 2026 and 2030, which are not leap years, and no 29 February in 2028. Whether a given guest rejects those dates is not tested.
- Because it lies inside the checksummed area (`0x0e` to `0x7fd0`), a HAL that writes the cell must also redo the checksum, or the IO6 PROM reinitialises the variables on the next boot. A HAL that does not write it leaves the value the last IRIX or the factory put there; the IRIX read tolerates that. Neither PROM touches the cell, and the part's contents before the first power-up are unknown. A zero cell is legal but makes IRIX warn at every boot until a path that writes the cell runs, because a rewrite of the clock bytes alone leaves the cell and the checksum unchanged (software expectation).
- **Date decode around a leap boundary (established, read in full in the IRIX 6.5.30 `rtodc`, `0xc0000000000487b0` to `0xc000000000048e1c`, and the 6.5.7 source).** `rtodc` takes the cells as a calendar date in the true Gregorian calendar of the year `1970 + yy`: a leap year there means divisible by 4, except centuries not divisible by 400 (the `div` by 400 at `0xc000000000048a40` and by 100 at `0xc000000000048bdc`). It adds the seconds of the elapsed months, the elapsed days, the hours, minutes and seconds, and the length of every whole year since 1970. It does not ask whether the part itself would have had that day. A cell date that the true calendar lacks therefore rolls forward by arithmetic: cells 2026-02-29 give 1 March 2026, because the true February of 2026 has 28 days. The marker comparison above then shifts the result by a day; both markers come from the cell values, never from the computed date.
  - The part's own rule (leap when the year cell is divisible by 4; software expectation from the IRIX comment quoted above; the part's data sheet states no rule) puts the cell year `yy` = 56 (2026) on a 29 February that 2026 does not have. A clock written at true 28 February 2026 23:58 (marker 2: `yy` mod 4 is 0 and the month is before 3) reads cells 2026-02-29 after midnight. The current marker is 2, equal to the stored one, no shift is applied, the arithmetic above gives 1 March 2026, and nothing is marked bogus. The next midnight the cells read 1 March with marker 1, smaller than the stored 2, so one day is added (true 2 March) and the time is written back with marker 1.
  - A clock written at true 28 February 2024 (`yy` = 54, marker 1) reads cells 2024-03-01 after midnight, because the part has no 29 February in a cell year that is 2 mod 4. The current marker is 2, greater than the stored 1, so one day comes off and `rtodc` reports 29 February 2024, the leap day of the true calendar (the exception below applies, so the clock is not rewritten that morning).
  - **6.5.30 differs from the 6.5.7 source here.** When the cells read 1 March of a year cell that is 2 mod 4 (`yy` mod 4 is 2, month 3, date 1) and the marker moved up, the 6.5.30 kernel takes the day off but does not mark the time bogus (`0xc00000000004894c` to `0xc000000000048974` build the exception flag; `0xc000000000048b24` to `0xc000000000048b2c` apply it). `wtodc` writes true 29 February of such a year as cells 1 March (`0xc0000000000491b8` to `0xc0000000000491d0`, as in the source) and a marker computed before that substitution (1), so without the exception every read of that day would find a marker mismatch and rewrite the clock. Every other marker mismatch, up or down, still rewrites.
  - An out-of-range field takes the preposterous-time path first (warning, cells replaced by 18 May 1998 midnight, time marked bogus). The marker comparison still runs afterwards, on the markers of the cells as read.
- **The marker after an invalid read (established for the call sequence, inferred for the effect on the part).** In the 6.5.30 kernel a marker other than 1 or 2 (`0xc000000000048988` to `0xc000000000048998`, warning at `0xc000000000048df0`) replaces the stored value by the current one in a register, so no day shift follows, marks the time bogus, and `rtodc` reaches `wtodc`, which stores the marker for the time it writes (`set_nvreg(0x3883, ...)` at `0xc000000000048f98`) and then recomputes the checksum. The kernel's own `rtodc` therefore asks for the repair. Whether the part's byte changes is a separate question: `get_nvreg` reads one byte through the pointer set up when the console I/O board is an IOC3 (the NVRAM base initialisation at `0xc00000000004b45c`: base `0x80000` plus the console board's IOC3 memory base). `set_nvreg` (`0xc00000000004af74`) does not write through that pointer. It walks every module the kernel has registered (the counter `module_add_node` increments at `0xc000000000040588`), finds that module's base I/O IOC3 by a hardware-graph path that contains the slot name (see [writes to the time-of-day part](../../../devices/baseio/README.md#writes-to-the-time-of-day-part-irix)), and stores the byte at the same offset in that module's part. A module whose lookup finds nothing is skipped silently, and `update_checksum` (`0xc00000000004b098`) has the same shape. A run that shows the warning and the clock rewrites but no NVRAM store, as the 2026-09-12 model run did, fits a lookup that finds no vertex for the board, for instance because the slot is not named `baseio` (inferred; the model's slot naming was not checked against that path), and does not contradict the call sequence above. If `get_nvreg`'s base was never set (the console I/O board is not an IOC3), it returns 0 and every boot warns.
- **What the model's leap rule should be (software expectation).** The model should give 29 February to a year cell divisible by 4 and count nothing else, because the decode above and the marker table both assume a part that does. The M48T35 model in QEMU `sgi-origami` has done so since `abeec30ce086` (24 September 2026; its manual page rates the rule inferred), so no change is needed. A model that counted true-calendar days would hand IRIX cells 1 March at the midnight in the first example above, with marker 1 against the stored 2, and `rtodc` would add a day and return 2 March. No measurement on a part is available or needed: the rule is a software expectation from IRIX's own comment and code, and only a part measurement could raise it to established. The "clock lost 2 days" line of the 2026-09-24 model run below is printed by the kernel's start-up time check (`clock lost|gained N days`) when the time `rtodc` returned is two or more days away from the file system's last-written time, "lost" meaning earlier. A clock that counted true-calendar days makes `rtodc` add a day, which moves the result later, so the leap logic alone does not explain "lost" (inferred; the cause was not traced), and the model revision of that run is not recorded. Do not read the line as evidence against the part's own rule.
- Model observation of the calendar gap (observed on the model, IRIX 6.5.30, 2026-09-24): with the clock set to 28 February 2026 23:58 and a reset after midnight, the next boot printed "clock lost 2 days" and "CHECK AND RESET THE DATE!", read the date one day late, and then wrote the clock three times, each a day later than the last, once with the cell rewritten to 1. The model revision is not recorded, so the run does not say which calendar rule it counted by. The decode above predicts what a model with the part's own rule gives (1 March, no correction, no write); that prediction is a software expectation and has not been run.

## The checksum

One byte at `0x04bc`. It is a rotating XOR over the area from `0x0e` up to, not including, `0x7fd1`:

1. Start with `c = 0xa5`.
2. For each offset `p` from `0x0e` to `0x7fd0`: if `p` is neither `0x04bc` (the checksum) nor `0x046f` (first byte of the restart block), `c = c ^ byte[p]`.
3. In every case (skipped bytes too), rotate the byte left one bit: `c = ((c << 1) | (c >> 7)) & 0xff`.
4. The result is the checksum byte.

The bytes from `0x7fd1` up (power-fail words, serial area, clock) are outside it. Established: source, and the shipped routine's seed (`-91`),
start (`14`), end (`32721`) and the two skipped offsets (`1212`, `1135`) were read from the image. The source keeps `c` in a signed char; the
rotate is the 8-bit rotate above.

Because XOR then rotate is linear, the result has a closed form, with `N = 0x7fd1 - 0x0e`: checksum = `rotl8(0xa5, N)` xor, for every counted byte
`b` at `p`, `rotl8(b, 0x7fd1 - p)`, rotation counts taken mod 8. Changing one counted byte from `a` to `b` therefore changes the checksum by
`rotl8(a ^ b, (0x7fd1 - p) mod 8)`. Inferred from the algorithm; checked by script against the full loop.

Why the bounds are what they are (inferred): `0x7fd1` is the boundary the NVRAM header itself computes between the persistent record and the free space after it. `0x046f` holds the reason for the last restart, a value a content checksum has reason to leave out. The fourteen bytes below `0x0e` are where a Dallas-style clock chip, which this board does not use, would keep its live registers, so a checksum that started there would be invalidated by a register this part never has. The same routine is in PROM 6.11 and PROM 6.156, byte for byte, in the I/O-board segment the CPU-board PROM inflates at boot; the CPU-board copy of the routine is an unfinished placeholder that returns zero and never runs (software expectation, disassembly of both images). The algorithm reproduced fifteen (content, checksum) pairs taken from PROM runs on the model, and a checksum captured from a live PROM 6.5.30 boot; starting the loop at `0x0` instead of `0x0e` fails the same data (observed).

Self-check vectors for an otherwise zero 32 KiB image, each computed with the loop above:

| Nonzero bytes | Checksum at `0x04bc` | What it exercises |
|---|---|---|
| none | `0x2d` | seed, range and rotation count |
| `0x0e` = 4 | `0x0d` | the layout revision is covered |
| `0x3883` = 1 | `0x6d` | the leap-cycle cell is covered |
| `0x0e` = 4, `0x3883` = 1 | `0x4d` | both together |
| `0x0f` = 1 | `0x29` | an ordinary covered byte |
| `0x7fd0` = 1 | `0x2f` | the last covered byte |
| `0x046f` = `0x5a` | `0x2d` | the restart-reason byte is skipped |
| `0x04bc` = `0x5a` | `0x2d` | the stored checksum is skipped |
| `0x7fd1` = 1 | `0x2d` | the upper bound is exclusive |

## Validity and what the PROM does on a mismatch

- Valid means: the revision byte at `0x0e` is `4`, and the computed checksum equals the stored one. The checksum is computed again before it is
  called bad, so a single bad read is tolerated. Established (source and image).
- On an invalid store the IO6 PROM prints "NVRAM checksum is incorrect: reinitializing.", then rewrites **every table row** with its default
  (including `passwd_key` and `netpasswd_key`, which become empty), writes `0xff` to `0x7fcb`, sets the revision to `4` and recomputes the checksum.
  Bytes outside the table (inventory, names, free space) are not cleared. Established (source and image).
- On a valid store each variable is read into the run-time environment; a few are repaired: `nogfxkbd` must start with `0` or `1`, `volume` with a
  digit, and a first byte of `Y` makes `AutoLoad` read `Yes`, anything else `No`. Then fields whose first byte is not ASCII (an old or erased area)
  get their default and the checksum is redone. Established (source).
- The node PROM does **not** validate the store: its validity function returns true unconditionally, and it reads the raw bytes. Established
  (source; the image's start-up code agrees).

## What each PROM reads at power-on

| PROM | Reads | Default if blank or invalid |
|---|---|---|
| Node PROM (`ip27prom.img`) | NVRAM `ConsolePath` (`0x11`, 128 bytes) to pick which base I/O board is the console; `dbaud` (`0x297`, 5 bytes) for the console baud rate; the stored partition id (`0x3801`) and stored console path (`0x3802`, 128 bytes) when several nodes share a partition. Flash log: `ForceConsole`, `PartitionID`, `LastModule` (`Origin200Module` on an Origin 200), `DisableMemMask`, `DisableMemSz`, `MemDisReason`, `DisableA`, `DisableB`, `EarlyInitCntA`, `EarlyInitCntB`, `NASIDOffset`, `GlobalMaster`, `DisableIO`, `force_coarse`, `DisableExpress` and others | `ConsolePath` `default` means this board is a console candidate (an invalid path is not treated as a match); module and partition default to `0`, counters to `0`, memory-disable size and reason to `00000000`; an absent `ForceConsole` is not forced |
| IO6 PROM (`io6prom.img`) | the whole table above, through the start-up path, and the log keys `LastModule` (default `1`), `PartitionID`, `DomainID`, `ClusterID`, `CellID` (default `0`), `BackPlane` (`000`), `Premium` (`00`) | the table's default column |

`console` is read only by the IO6 PROM. The table default is `d`, but an empty field creates no variable and the PROM then treats `console` as `g`. How
`g`, `d` and `d2` choose the console is in [prom-console-input.md](prom-console-input.md). Established.

## How `setenv` and `resetenv` write

- **NVRAM, in place.** No log, no append, no erase and no wear levelling (battery-backed SRAM). `setenv NAME VALUE` finds the variable by
  case-insensitive name, copies exactly the field length from the string to the NVRAM, byte by byte in ascending order, then recomputes the
  checksum over the whole area and writes it **last**. The copy does not stop at the string's end: bytes after the terminating NUL come from
  whatever follows the string in the PROM's memory. Established (source and image: the writer loops the field length with no end test).
- Consequence for `console`: `setenv console d` stores `64 xx`. `xx` is the byte after the NUL of the typed word. The setenv command hands the
  writer its argument as parsed, a pointer into the token list the parser builds with the arguments packed back to back (`setenv`, `console`, `d`,
  each NUL-ended) in a stack buffer that is never cleared, so `xx` is the stale byte after `d`'s NUL: `00` only when that byte happens to be zero,
  and a non-zero `xx` reads back as a two-letter `console` (`dX`). The default written by `resetenv` and the reinitialise pass is the table's
  two-byte string, `64 00` (read from the image). Established that the byte is copied and where it comes from (public source for the parser; the
  shipped parser was not read); **unknown** what the stale byte is in a given session. An emulator should write `64 00`, which is what a clean run gives.
- `AutoLoad` stores only the first character, upper-cased. `netaddr` is parsed to four raw bytes. `dbaud` is range-checked first. Established.
- `resetenv` writes every row but the two password keys, then sets the revision and the checksum. The password keys are untouched. Established.
- Writes to the master part are mirrored to each slave base I/O board's part, except offsets `0x3885` to `0x7fd0` in IRIX software (source not cited); in the shipped
  IO6 image the byte-copy helper (`0x11c677dc`) skips `0x3926` to `0x7fd0`, the end of `tg0mode` onward (inferred: the helper's bounds, its caller was
  not read); each slave's checksum is recomputed from its own bytes. Single-board machines (Origin 200) have no slave. Established (source).
- **Interrupted write.** There is no journal. A reset after the field bytes but before the checksum byte leaves a stale checksum; the next boot
  fails validation and reinitialises the whole table to defaults (above). Established as the code's consequence; not observed.

### What the PROM does to a fresh or zeroed store

Observed running PROM 6.11 and 6.156 on the model (the PROM code is the shipped code; the part is modelled), 2026-08 to 2026-10; the shipped-image reading is in the previous sections.

- **First boot, three passes.** An all-zero part is not a vendor image the PROM needs. Pass 1 finds no module id, assigns one and resets. Pass 2 uses module id 1, finds the checksum wrong, prints "NVRAM checksum is incorrect: reinitializing.", rewrites the table, finds the stored inventory invalid and rewrites it (two records), and reaches the maintenance menu. Pass 3, after an in-band reset, prints neither message and keeps module id 1 and every default. A new unbacked machine therefore shows one such warning per process; a store the PROM has already built is valid across reset.
- **The PROM validates its own record, IRIX another.** The PROM checks the layout revision (`0x0e` = 4) and the checksum; IRIX checks the cell at `0x3883` while reading the clock. A valid checksum and a valid cell do not make the environment valid while the revision is still 0.
- **The defaults are not a constant image.** The reset writes the table defaults (console mode and path, boot device and loader, serial rates, timezone, root device, autoboot, SCSI host id, diagnostic flags) and the PROM adds detected machine inventory; some values are converted before storing, some empty fields stay zero, and the two 128-byte console fields copy neighbouring firmware data past the end of their short default string.
- **`console` after a reset is `d`.** Established from the PROM 6.156 default table (offset `0x0f`, two bytes, value `d`): the reset loop writes every table default unconditionally except three entries with their own writers, and `console` is not one of them. No keyboard, graphics-pipe or module probe takes part, and the graphics console is installed later only when `console` is neither `d` nor `D`. An Onyx2 with an InfiniteReality pipe therefore comes up on the serial port after an NVRAM reset and its head stays dark until `console g` is set; the Origin2000 and Onyx2 diagnostic roadmap (108-0164-002, section 5.1, "Graphics Subsystem Is Inactive on Boot") tells the technician to check for exactly that, and a fresh `onyx2-deskside` model run (2026-10-27) reached the same value. The roadmap's remark that a missing keyboard makes the system assume a serial console describes boot with `console` set to `g`, not the reset default.
- **`setenv` to the value already stored writes nothing.** Rewriting a variable with its own value left every byte of the part unchanged, including the checksum byte that otherwise moves on each store (observed, PROM 6.11); the firmware skips the store when old and new are equal.
- **Some variables refuse `setenv`.** `cpufreq` was refused for three different R10000 clock speeds and the part did not change, consistent with a value taken from detected hardware at boot (observed; inferred).
- **A variable the table does not know is held only in RAM.** `setenv` of an unknown name appears in `printenv` and changes nothing in the part, the boot flash or low RAM except the clock seconds; after a warm reset it is gone while every table variable survives (observed).
- **`gConsoleIn` and `gConsoleOut`** are two adjacent 128-byte fields (`0x34c0` and `0x3540`, then `0x35c1`). Setting either rewrites a span from about `0x34c0` to `0x35bc` because the generic fixed-length copy behind `setenv` writes all 128 bytes whatever the source string's length, so it runs past the NUL of a short compiled-in default into the strings and two printed messages the compiler placed after it (disassembly of the decompressed I/O-board segment, software expectation). That the same happens for a typed value, where a six-byte value repeated at a fixed sub-offset was measured, is unexplained by direct evidence.
- **Field encodings.** Several fields are fixed-width raw ASCII with no terminator (`dbaud` is five characters, several flags one character); `AutoLoad` is a one-byte code (`N` or `Y`) that `printenv` expands to No or Yes; `netaddr` is four raw bytes, not text (observed; consistent with the table above).
- **The Origin 200 has no separate base I/O flash.** Its node PROM payload carries a gzip-compressed base I/O PROM (member at payload offset `0x75e00`, load base `0xc000000011c00000`, banner built 11:05:48 AM Nov 18, 2003) that holds the environment code. Its checksum routine is at `0xc000000011c0b3d4` (seed `0xa5`, bytes `0x0e` to `0x7fd0`, one left rotation per position, XOR skipped at `0x46f` and `0x4bc`), the caller stores the result at `0xc000000011c73ddc` to `0xc000000011c73df0`, and the reinitialise message is at `0xc000000011c8b619`. Established for the algorithm and addresses; the revision-byte test in this copy was not traced and is inferred to match the external PROM's. The banner's build time differs from the 6.156 `io6prom` segment's 11:26:28 recorded elsewhere; whether that is a different build or a different banner line was not checked (unknown).

## Flash log (node boot flash)

Not used for `console`. Layout from source, with the header layout also matching the image's writer. Established.

| Where | Content |
|---|---|
| Sector 14 and 15, `0x10000` bytes each, one active at a time | active = the sector whose header has the magic and, if both do, the larger sequence number |
| Sector offset `0x00` to `0x0f` | erased (`ff`) |
| `0x10` | magic `0x504c4f47` ("PLOG"), big-endian |
| `0x14` | version `1` |
| `0x18` | sequence number, increases by one at each swap |
| `0x1c` to `0xff` | erased |
| `0x100` onward | entries, each starting on a 4-byte boundary; an erased byte `0xff` where an entry should start is the end marker |

Entry: byte 0 = valid (bit 7, `0` means cancelled), type (bits 6 to 5: `0` variable, `1` list, `2` log, `3` end), CPU slice (bit 4), key length
(bits 3 to 0, at most 15); byte 1 = value length (at most 127, bit 7 zero); then key and value bytes (ASCII `1` to `127`, no NUL); padding to a
multiple of four. Entry size is `(2 + key_len + value_len + 3) & ~3`.

- **Set a variable.** Find the entry. If the new bytes can be had by clearing bits only (flash cannot set a bit), patch it in place. Otherwise
  clear its valid bit and append a new entry at the end. If the sector has no room, erase the other sector, copy the live variable and list
  entries, and write that sector's header last with sequence plus one. Established (source).
- **Interrupted write.** An interrupted compaction leaves the new sector without a header, so the old sector stays active. An interrupted append
  can leave a header and a partly erased key or value; nothing in the code detects it. Established for the order; the append case is inferred.
- **Blank flash.** No magic in either header reads as an uninitialised log: reads return the caller's default and writes fail until the `initlog`
  command erases both sectors and writes a header with sequence `1` (or the larger old sequence plus one). Established.

## Where the PROM keeps the module id, and where its log lives

- **The log is in flash, not RAM.** "The PROM log" is the flash log above: it lives in each node's own boot flash (sectors 14 and 15 of its 1 MiB part, flash
  offsets `0xe0000` to `0xfffff`) and survives resets and power loss. It is not part of a POD session and not held in RAM; POD only reads and writes it through
  `printenv`, `setenv`, `unsetenv`, `initlog` and `clearlog`. A blank flash prints "PROM log appears uninitialized (see initlog command)". Established.
- **The module id after a warm reset** is the log variable whose key is `Origin200Module` on an Origin 200 and `LastModule` on the bigger machines; a missing variable reads as `0`. Each PROM pass reads it back, and when no module controller supplies
  one it stores the value again. A RAM copy of the id (the module field of the node's scratch register 1, which the other nodes read) is rebuilt from it each
  pass. **Why the id differs between the first and second pass:** the first pass reads a blank log (default `0`); the partition-master arbitration then stores
  `1`, so the second pass, after the reset, reads `1`. Established (source); the exact store sites in the shipped 6.156 image were not re-read.
- **Inventory records in the Timekeeper NVRAM.** The base I/O PROM writes a table of boards into the NVRAM's partition-and-node area. Established (source; strings "Updated new configuration. Wrote %d records." present in the shipped IO6 image):

| NVRAM offset | Content |
|---|---|
| `0x04bc` | checksum byte; `0x04bd` the inventory-valid byte (`0x4a` when valid) |
| `0x04be` to `0x14bd` | the older 4,096-byte inventory area |
| `0x14be` | valid byte of the partition-and-node area (`0xaa`) |
| `0x14bf` | table header, 64 bytes reserved; the first 24 hold: magic `0x39`, valid (1), version (2), 32-bit record count at `+4`, 64-bit NIC at `+8`, 64-bit module bit map at `+0x10` |
| `0x14ff` | record 0; record N is at `0x14ff + 32 * N`, so record 1 is at `0x151f`; 126 records fit before the overflow area |
| `0x24bf` | valid byte of the error area (`0xba`); the error data follows at `0x24c0`, the console-input area at `0x34c0` |

  One 32-byte record: flag at `+0` (bit 0 valid, bit 1 daughter board, bit 2 component), board type at `+1`, module number at `+2`, slot at `+3`, diagnostic
  value at `+4`, diagnostic parameter at `+5`, physical id at `+6`, pad at `+7`, 64-bit NIC at `+8`, 32-bit component map at `+0x10` (bit 0 first CPU, bit 1
  second CPU, bits 2 to 9 the memory banks, bits 10 and up the PCI devices), and a 12-byte barcode at `+0x14`. Routers, midplanes, graphics boards and the
  other bricks that carry no node are not recorded. So "two records near `0x14f0`" are the table header (up to `0x14fe`) and then records 0 and 1 at `0x14ff` and `0x151f`.
  The PROM's `zap` command reinitialises the table. Byte order inside the records was not read from a captured NVRAM: unknown, settled by one dump of a real part.

## Worked examples

Rating: **inferred** for the images below. The algorithm is established; the images assume the PROM's strings end exactly at their NUL, but the real PROM copies the whole
field length from the neighbouring memory, so a real freshly reset store has non-zero bytes after most long defaults and a different checksum.
Recompute over the bytes actually present; never reuse a number from here on a real store.

**Smallest store.** Every byte `0`, revision `4` at `0x0e`, `console` at `0x0f`, checksum `0x04bc` computed. Checked by script against the full loop and
the closed form.

| `console` bytes at `0x0f` | Checksum at `0x04bc` |
|---|---|
| `67 00` (`g`) | `0x90` |
| `64 00` (`d`) | `0x9c` |

First steps for `d` (`c`, then XOR byte, then rotate): seed `a5`; `0x0e`: `a5^04 = a1`, rotate `43`; `0x0f`: `43^64 = 27`, rotate `4e`; `0x10`: `4e^00`,
rotate `9c`; the rest are rotations only, 32,704 more, ending at `9c`.

**Reset store, `console` default.** Zero-filled part; each table row written with its default, NUL-padded; `AutoLoad` `4e`; `netaddr` `c0 00 02 01`;
password keys zero; `0x7fcb` = `ff`; `0x0e` = `04`. 106 non-zero bytes. Checksum `0xef`. After `setenv console g` it is `0xe3`; after `setenv console d` it is back
to `0xef`, equal to the delta rule: `0xe3 ^ rotl8(0x67 ^ 0x64, (0x7fd1 - 0x0f) mod 8) = 0xe3 ^ rotl8(0x03, 2) = 0xe3 ^ 0x0c = 0xef`.

So the minimum for iris to match the PROM: write `64 00` at `0x0f`, recompute the rotating XOR over `0x0e` to `0x7fd0` skipping `0x04bc` and `0x046f`, write the
result to `0x04bc`. On a store that is already valid, nothing else changes.

## Unknowns

1. The stale byte after `d` in the parser's token list at `setenv console d` (second `console` byte): `00` on a clean run, otherwise leftovers of earlier
   commands. A captured serial session with a store dump would settle which. It does not affect validity.
2. The part's contents at power-on before any PROM write, and the free-space bytes between the named fields.
3. Whether the module system controller's 2 KiB NVRAM carries anything the PROMs read as environment.
4. The IO6 PROM's variable table in releases other than the shipped image (IRIX 6.5.7 software, source not cited, differs by the last two rows).

## Checked against the IO6 image

Checked against the IO6 image (`io6prom.img`, segment `io6prom`, read in Ghidra as a flat image at `0x11c00000`, decompiles checked against
objdump) and IRIX software (source not cited). Checked and matching:

- Layout. All 42 rows of the shipped variable table (48-byte rows: name, default pointer, offset, length) match the page's offsets and lengths,
  including `console` at `0x0f` (2 bytes), the checksum at `0x04bc`, the restart block at `0x046f` and the added `dumpdev` and `tg0mode`. Defaults match
  (`console` `d`, `AutoLoad` `N`, `dbgtty` `/dev/tty/ioc30`, `nonstop` `0`, `scsihostid` `00`, `volume` `80`, `rbaud` `19200`).
- Checksum (`0x11c799e0`). Seed `0xa5` (`-0x5b` as a signed char), offsets `0x0e` to `0x7fd0`, XOR skipped at `0x04bc` and `0x046f`, rotate left one
  bit applied at every offset including the skipped ones; the result is stored at `0x04bc` last.
- Validity (`0x11c7a32c`): revision byte at `0x0e` equals 4 and the checksum matches, tried twice. Reinitialise (`0x11c81b40`): message, every table row
  from its default (the two password rows from the empty string's neighbourhood, so empty), `0xff` to `0x7fcb`, revision 4, checksum. Writer
  (`0x11c7bfe8`): ascending bytes, the field length with no NUL test, checksum updater (`0x11c7bf20`) last.
- Worked examples, recomputed with an independent script: smallest store `g` `0x90`, `d` `0x9c`; reset store `0xef` with `d`, `0xe3` after `setenv console g`,
  `0xef` again after `d`, and the delta rule gives the same. All reproduce. The page's "106 non-zero bytes" counts the checksum byte (105 plus it).
- Flash-log header writer (`0x1fc0ab68`): a 28-byte erased header, `PLOG` at `+0x10`, version 1 at `+0x14`, sequence at `+0x18`.

Not yet checked: the node PROM's NVRAM reads, the log entry code and the module controller store.
