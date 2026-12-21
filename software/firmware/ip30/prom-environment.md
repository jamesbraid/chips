# IP30 PROM environment: the DS1687 NVRAM and the flash PDS

Question answered: where does the Octane (IP30) PROM keep its environment variables, how is the store protected, and what bytes does a `setenv`
leave behind. Ratings follow [AGENTS.md](../../../AGENTS.md).

## Evidence

- IRIX software (source not cited): the standalone NVRAM and flash code, the IP30 NVRAM and flash headers and the first-stage PROM's read-only copy. Read in full;
  facts are written in our own words.
- `root/firmware/IP30prom.bin` (6.5.30, `platforms/ip30/prom.bin`), read in Ghidra as a flat MIPS image at `0x9fc00000` (decompiles of the four routines named below) and cross-checked with objdump. Image
  offsets below are file offsets; the program address is `0x9fc00000` plus the offset (confirmed by the default-string pointers in the variable table, which are
  `0x9fc00000` plus the offset of each string). The checksum routine (`0x6b200`), the whole-store reader
  (`0x6b280`), the byte writer (`0x6b45c`), the validity test (`0x6b62c`, revision 7) and the variable table (`0xd4de8`, 27 variables and a zero terminator, 48 bytes a row) were read
  and match the source. The reinitialise message and the "old layout" message are present as strings.
- Nothing was read from a real Octane. The clock part itself is in [ds1685](../../../devices/ds1685/README.md).

## Where it lives

Almost all variables sit in the 242 battery-backed bytes of the DS1687, registers `0x0e` to `0xff` of its address space. Established (source,
confirmed in the image).

| Store offset | DS1687 access | Size |
|---|---|---|
| 0 to 49 (regs `0x0e` to `0x3f`) | bank 0, direct register | 50 bytes, byte 0 reserved for clock diagnostics |
| 50 to 113 (regs `0x40` to `0x7f`) | bank 0, direct register | 64 bytes |
| 114 to 241 (regs `0x80` to `0xff`) | bank 1, extended RAM: write `reg & 0x7f` to register `0x50`, then use `0x53` | 128 bytes |

The PROM sets Register A to `0x20` (oscillator on, bank 0) for the first two sets and `0x30` (bank 1) for the third, and does so around every
access. It reads all 242 bytes into a memory copy on first use and serves reads from that copy; writes go to the chip and the copy.

Six variables (`OSLoadOptions`, `SystemPartition`, `OSLoadPartition`, `OSLoader`, `OSLoadFilename`, `fastfan`) are **not** in the NVRAM. They live
in the flash PDS, below. Established.

## Layout

Fixed offsets, fixed lengths, one NUL-padded ASCII field per variable. Offsets are store offsets (register is offset plus `0x0e`). Layout
revision 7. Established (source, with every offset and length in the table below also read from the image's variable table, except where noted).

| Offset | Len | Field | Default |
|---|---|---|---|
| 0 | 1 | diagnostics byte | untouched |
| 1 | 1 | checksum | computed |
| 2 | 1 | layout revision | `7` |
| 3 | 2 | `console` | `g` |
| 5 | 6 | `pagecolor` | empty |
| 11 | 8 | `dbaud` | `9600` |
| 19 | 1 | `diskless` | `0` |
| 20 | 1 | `AutoLoad`, stored as `Y` or `N` (first letter, upper-cased) | `Yes` stored as `Y` |
| 21 | 8 | `diagmode` | empty |
| 29 | 20 | `netaddr` | `192.0.2.1` (the string in the 6.5.30 image) |
| 49 | 1 | `nogfxkbd` (`0` or `1`; anything else is reset to the default on read) | empty |
| 50 | 5 | `keybd` | empty |
| 55 | 17 | `passwd_key` (never reset by `resetenv`) | empty |
| 72 | 3 | `volume` (first byte must be a digit or it is reset) | `80` |
| 75 | 1 | `sgilogo` | `y` |
| 76 | 8 | `rbaud` | empty |
| 84 | 1 | `bootmaster` | empty |
| 85 | 8 | `monitor` | empty |
| 93 | 1 | `rebound` | empty |
| 94 | 1 | `boottune` | `1` |
| 95 | 6 | `ef0mode` | empty |
| 101 | 2 | CPU disable word, big-endian: magic `0xb21` in the high 12 bits, CPU mask in the low 4 bits, and bit `0x0020` of the low byte marks it invalid | `b2 10` |
| 103 | 1 | `autopower` | `y` |
| 104 | 4 | count of first-stage PROM flashes | from the flash header, else 0 |
| 108 | 4 | count of main PROM flashes | from the flash header, else 0 |
| 112 | 4 | count of PDS erases | from the flash header, else 0 |
| 116 | 4 | uptime counter | 0 |
| 120 | 1 | `uncachedprom` | empty |
| 121 | 2 | first-stage PROM flags (low 3 bits verbosity, `0x08` main-PROM validate pending, bits 4 to 6 debug, `0x80` test) | untouched |
| 123 | 119 | free | untouched |

`eaddr` has no NVRAM field: the PROM reads the Ethernet address from the IOC3's serial ID part and treats `eaddr` as read-only. Established.

### How the PROM produces `eaddr` (6.5.30 image, read in the listing)

- **Hook.** The variable table row for `eaddr` (`0xd5238`) carries the pseudo store offset `0xb210` with length 5. The whole-store reader (`0x6b280`) takes that
  pair as a request for the station address, not an NVRAM read: it calls the one-wire routine at `0x6d774` with the IOC3 register addresses `0x1f600030` and
  `0x1f600034` (uncached window) and writes a NUL after the six bytes returned. Established.
- **Text form.** `0x6c11c` formats those six bytes as `%02x:` five times and then `%02x`: lower-case hex, colon separated, 17 characters, no trailing colon. The
  environment loops at `0x6bc7c` and `0x6c45c` store that text as the value of `eaddr`. Established.
- **Which ROM command selects the part.** The walk (`nic_eaddr`, `0x6d498`) resets the bus, then enumerates parts with the Search ROM command `0xf0`
  (`0x6cb68`, `0x6c95c`). It does not send Skip ROM (`0xcc`) and, in this path, does not send Match ROM (`0x55`); the Match ROM routine (`0x6ccd8`) is called only
  from the page-read and manufacturing-record routines (`0x6ce8c`, `0x6d080`). After a family byte is accepted it sends Read Memory `0xf0` with two zero address
  bytes, so the part left selected by the completed search is addressed directly. Established.
- **Parts accepted.** Family byte `0x04`, `0x06`, `0x08`, `0x09`, `0x0a`, `0x0c`, `0x89` or `0x91` (decoded by hand from the compare chain at `0x6d568` to
  `0x6d5a0` and `0x6d6c4` to `0x6d70c`); any other family is skipped and the search continues. The kernel's reader on the same part accepts only `0x91`
  ([ds2502 readings](../../../devices/ds2502/readings/IP30-nic.o.md)). Established for the branch decode, re-derived independently with the branch delay slots: 0x0b is rejected at `0x9fc6d6e0` (the slot at `0x9fc6d588` sets `t0` to v < 12), 0x8a at `0x9fc6d598` (compare against 145), and 0x04 is accepted through the delay slot at `0x9fc6d6c8`.
- **What it reads and checks.** After the three command bytes it reads 14 bytes. Byte 0 must be `0x8d` (the part's own check byte for the command, consistent with
  the DS2502 read-memory reply; inferred), byte 1 must be `0x0a`, and the CRC-16 residue must be `0xb001` (compares at `0x6d650` and `0x6d694`). The station address
  is bytes 11 down to 6 of the 14, which is page bytes 10 down to 5: the reversed order the public Linux and OpenBSD readers use. Established.
- **Failure.** No presence pulse prints "nic_eaddr: No presence pulse from NIC" and "(check for an empty NIC socket)"; no readable part prints "nic_eaddr: Failed to find
  readable MAC NIC, rc %d". Established (strings at `0x9d6f0`, `0x9d718`, `0x9d778`).

A string variable is "unset" when its first byte is NUL. The reader tests only that byte, so everything after the first NUL is invisible to
software but is covered by the checksum. Established.

## One-wire board records the power-on test expects

The Octane and Octane2 carry four board-identity records on three one-wire buses, plus the Ethernet-address part. **inferred** for the physical split (the buses are the registers the test reads, not traced boards); **observed** for what a published inventory prints.

| Record | Bus the test reads | Register | Name the test requires | Source |
|---|---|---|---|---|
| Processor module | HEART MicroLAN | the low word of the 64-bit control register at HEART offset `0xb8`, so a 32-bit access at `0xaff000bc` (kseg1) | text containing `Name:PM10` or `Name:PM20` | IRIX 6.5.7 power-on test, software expectation |
| System board | the Bridge at widget 15 | the Bridge NIC register at offset `0xb0` | text containing `Name:IP30` | same |
| Frontplane | IOC3 | the IOC3 one-wire control register (offset `0x30`) | text containing `Name:FP` | same |
| Power supply | IOC3 | the same register and the same text buffer as the frontplane | text containing `Name:PWR.SP`; a release build also accepts `Name:PWR_SP` | same |
| Ethernet address | IOC3 | the same register, after the GPIO control-set register (offset `0x34`) is written with `0x00200000` to enable the NIC pin | any readable address part; the read is tried twice | same |

How the test uses them (software expectation, IRIX 6.5.7, standalone power-on test revision 1.13):

- It reads the processor-module text first. If it contains neither `Name:PM10` nor `Name:PM20` the test flags a CPU-module failure and prints "Bad/missing CPU Module NIC". Otherwise it reads the HEART status register's processor-active field (bits 7:4, one bit per processor) and demands exactly `0x1` for a `PM10` module and exactly `0x3` for a `PM20` module. A mismatch is the same CPU-module failure. The test therefore accepts both one- and two-processor modules; it checks that the active count agrees with the module name, not that only one processor is active.
- It reads the Bridge record next and requires `Name:IP30`. Failure prints "Bad/missing System Board NIC". There is no processor or HEART revision condition on this check.
- It reads the IOC3 bus once into a single buffer and tests that buffer for `Name:FP` (failure: "Bad/missing Front Plane NIC"). When the HEART revision is B or later it tests the same buffer for the power-supply name (failure: "Bad/missing Power Supply NIC"); the check is skipped on revision A, whose supply carries no record. Because both tests use one buffer, the frontplane and the supply must both answer on the one IOC3 bus read.
- The Ethernet-address read comes last. Failure prints "Bad/missing eaddr NIC".
- Each failure sets its own bit in the test result and the summary line names the test "Number-In-a-Can (NIC)".

How the reader builds the text (software expectation, same release): it enumerates every part on the bus with Search ROM, in turn. For each part whose family byte is `0x0b` (the 16 Kbit DS2505) it reads the first two 32-byte pages. On the IP30 build it skips family `0x09`, which other builds also accept for module identity. A part whose first page does not start with format byte `0x01` produces the text "NIC: page A data not available"; an unreadable part produces "NIC: data not available". The records are appended to one string, each ending in `Laser:<48-bit ROM number>;`. The Ethernet-address part (family `0x91`) is not a board record and is not appended.

**The 6.5.30 PROM carries the same test text (observed).** Its read-only data holds, in this order, `Name:PM10` (`0x1fc93a20`), `Name:PM20` (`0x1fc93a30`), "Bad/missing CPU Module NIC: %s", `Name:IP30` (`0x1fc93a60`), "Bad/missing System Board NIC: %s", `Name:FP` (`0x1fc93a98`), "Bad/missing Front Plane NIC: %s", `Name:PWR.SP` (`0x1fc93ac8`), `Name:PWR_SP` (`0x1fc93ad8`), "Bad/missing Power Supply NIC: %s", "Bad/missing eaddr NIC" and the title "Number-In-a-Can (NIC)" (`0x1fc93b38`). Five "NIC diagnostic *FAILED*" summary lines sit at `0x1fc9355a` to `0x1fc9367a`. That the 6.5.30 predicates (the processor-count test, the HEART revision condition, the buffer reuse for the supply) match the 6.5.7 routine is **inferred** from the identical strings and order; the 6.5.30 code was not traced. **Unknown**: the exact 6.5.30 predicates; would be settled by tracing the PROM routine that references these strings.

### Records published inventories print

Names, part numbers and revisions below are what `hinv -mv` or the PROM `system` command prints, so they are **observed** for each machine named. They are the formatted text, not raw record bytes.

| Machine and source | Processor module | System board | Frontplane | Power supply |
|---|---|---|---|---|
| Octane, OpenBSD 4.3-beta console (Miod Vallat), one R10000 at 174 MHz | `PM20175MHZ`, part `030-1208-002`, a 16 Kbit part on HEART's bus | not printed (OpenBSD does not attach its one-wire driver under the Bridge) | `FP1`, part `030-0891-003`, 16 Kbit part on IOC3's bus | `PWR.SPPLY.SR`, part `060-0028-003`, 16 Kbit part on IOC3's bus |
| Octane, Nekonomicon forum 14 thread 16719393 (dual 195 MHz) | `PM20`, part `030-0890-003`, revision D | `IP30`, part `030-0887-003`, revision G | `FP1`, part `030-0891-003`, revision A | `PWR.SPPLY.SR`, part `060-0028-003`, revision A |
| Octane, a published single 195 MHz inventory (cited as Usenet `3be33f04`; not re-read here) | `PM10`, part `030-0888-004`, revision B | `IP30`, part `030-0887-003`, revision F | `FP1`, part `030-0891-003`, revision A | `PWR.SPPLY.SR`, part `060-0028-003`, revision A |
| Octane, Nekonomicon forum 14 thread 12262 (dual 300 MHz, PCI card cage) | `PM20`, part `030-1356-001`, revision J | `IP30`, part `030-1467-001`, revision D | `FP1`, part `030-0891-003`, revision E | `PWR.SPPLY.ER`, part `060-0035-002`, revision A |

In both Nekonomicon inventories the IRIX hardware graph lists the module under `/hw/node`, the system board under `/hw/node/xtalk/15` and the frontplane and power-supply records under `/hw/node/xtalk/15/pci/2` (the IOC3), which is where the records are read. **observed**. The OpenBSD capture shows the IOC3 bus carrying one 1 Kbit part (the Ethernet address, "1kb EPROM", a part OpenBSD labels the MAC part) and two 16 Kbit parts. OpenBSD's table assigns 16 Kbit to family `0x0b`. The Octane2 records are on `platforms/ip30/system-board.md`. Whether the printed revision of one board differs from another unit's depends on the unit; no revision here is a rule.

## Integrity rule

One byte at store offset 1 (register `0x0f`). Established (source; the image routine at `0x6b200` has the same steps).

1. `sum = 0xa5`.
2. For each store offset `i` from 2 to 241 inclusive: `sum = sum XOR store[i]`, then rotate `sum` left by one bit within 8 bits.
3. The result is stored at offset 1.

The seed makes an all-zero or all-ones store fail. Coverage is the revision byte through the last free byte; offset 0 (diagnostics) and the
checksum itself are not covered. The check is the whole store every time, not per variable.

Validity (the test at `0x6b62c`): the stored byte equals the computed one **and** offset 2 equals 7. One tolerance: if the checksum fails but the
CPU-disable word's invalid bit (`0x0020`, in the second byte, offset 102) is set, the PROM clears that bit in its copy and tests again; if that
passes it prints "Clearing CPU disable mask with diagmode NMI hook.", clears `bootmaster`, and resets the CPU-disable word to `b2 10`. This covers a
crash during a CPU-mask update. Established.

## On a mismatch

At power-on the PROM tests validity once, early (the first-stage PROM only reads; it never repairs). The main PROM, on failure:

1. Tries layouts 2 to 6 (same checksum rule, different revision byte). If one matches it prints "old NVRAM layout; converting to new layout." and
   upgrades field by field (adds `bootmaster`, `autopower`, flash counters, `uncachedprom`, first-stage flags and `boottune`), then continues.
2. If no old layout matches (a wrong checksum always lands here) it resets the CPU-disable word, sets the flash counters from the flash headers and the
   uptime to 0, prints "NVRAM checksum is incorrect: reinitializing.", writes the default of every variable in the table order below, and finally
   writes revision 7, which also rewrites the checksum. Every variable is lost, `passwd_key` included (set to empty). The flash PDS is not touched
   by this path.

The table order the image uses for the defaults pass: `OSLoadOptions`, `SystemPartition`, `OSLoadPartition`, `OSLoader`, `OSLoadFilename`,
`AutoLoad`, `rbaud`, `bootmaster`, `fastfan`, `console`, `diagmode`, `diskless`, `nogfxkbd`, `keybd`, `ef0mode`, `dbaud`, `pagecolor`, `volume`,
`sgilogo`, `autopower`, `monitor`, `rebound`, `netaddr`, `eaddr`, `passwd_key`, `boottune`, `uncachedprom`. Established (image table).

This is the failure the checksum rule exists to avoid: a changed byte with a stale checksum looks like a trashed store and the whole environment is
reset on the next boot.

## What is read at power-on

Every variable above is read into the environment once (the "initialise strings" pass), with these tests: `console` is also forced to `g` (with
`ConsoleWarning`) when the password jumper is pulled; `nogfxkbd`, `volume` and `passwd_key` are validated as in the table. Empty fields stay unset.
`console` starting with `d` selects the serial console; any other first character selects graphics when a board and keyboard are available (see
[prom-console-input](prom-console-input.md)). `diagmode`, `AutoLoad`, `boottune`, `volume`, `autopower`, `nogfxkbd`, `bootmaster`, `uncachedprom`,
the CPU-disable word and the flash counters are consumed by boot code. Established that they are read; the later effect of each is outside this page.

## How a write works

Established (source; the byte writer at `0x6b45c` matches).

- `setenv NAME VALUE` for a name in the table calls the store writer with the value's address and the field's fixed length. The writer copies exactly
  that many bytes from the string, **without stopping at the NUL**, so bytes after the terminator come from whatever follows the string in memory. For a
  typed `setenv` that string is the command's argument, packed back to back with the other arguments in a never-cleared token buffer (see the checks below).
  The PROM then recomputes the checksum over its memory copy and writes it to register `0x0f`.
- Writes are in place, byte by byte, ascending, through the same bank rules as reads. Data first, checksum last. There is no journal, no second
  copy, no wear levelling (the part is battery RAM) and no erase step.
- An interrupted write therefore leaves new data with the old checksum: the next boot fails validation and reinitialises everything (above).
  Inferred from the ordering; nothing records a real interruption.
- `AutoLoad` keeps only the upper-cased first letter. `dbaud` is checked against the eight rates 110, 300, 1200, 2400, 4800, 9600, 19200 and 38400 (table at `0xc73e8`, compare routine at `0x5e4f8`, called from `0x5de44`, `0x5df08` and `0x6c04c`); any other parsed value is replaced by the string `9600` and the PROM prints "Invalid baud rate, setting dbaud to %s" (established, listing). A parse result of 0 returns 0 at `0x9fc5e578` without the fallback, and what the parser at `0x9fc8eb20` returns for malformed text is unknown. 57600 and 115200 are not accepted. The
  values `rbaud`, `monitor` and the others are stored as typed, truncated to the field.
- `resetenv` resets the CPU-disable word, invalidates every flash PDS variable, writes the table default to every field except `passwd_key` (kept)
  and `eaddr`, then writes revision 7 and the checksum (each field write also rewrites the checksum). The flash counters and uptime are not touched.
- Setting a variable to empty writes the empty string, so the first byte becomes 0 (and the rest is whatever followed the terminator).

## Flash PDS variables

The six PDS variables (offset 555, "variable is in flash" marker, never an NVRAM offset) live in the last 64 KiB block of the boot flash at the
selected base plus `0xf0000`. Layout and rules, established from source; the flash chip and its command sequences are in
[flash](../../../platforms/ip30/flash.md) and the Origami `ip30-flash` datasheet.

- Header, 24 bytes: magic `0x46504453` ("FPDS"), 32-bit erase count, a 14-byte timestamp (seven 16-bit fields), and a 16-bit checksum. The
  checksum is the Internet one's-complement sum of the 24 bytes taken with the checksum field zero, complemented and stored; a header validates when
  the complement of the sum over all 24 bytes, including the stored field, is 0. Inferred (the summing routine in the library was not
  read).
- Entries follow, 16-bit aligned. Word 0: type in the high byte (`0x01` environment, `0x10` log, `0x40` and `0x80` data) and data length in
  16-bit words in the low byte. Word 1: valid flag, `0xffff` valid, `0x0000` invalidated. Then the data. An environment entry's data is the
  string `NAME=VALUE` with its NUL, padded to an even length, at most 128 bytes. Word 0 equal to `0xffff` is free space.
- On a bad or missing header, the PDS block is erased if not blank and a fresh header is written (erase count from the NVRAM counter plus one,
  which is also written back to NVRAM offset 112). The message is "WARNING: Bad/Uninitialized Flash Persistant Data Storage Header".
- `setenv` on a PDS variable: if the same name has a valid entry with the same value, nothing is written. Otherwise the old entry's valid word is
  written to 0, and the new entry is appended in two flash writes (word 0, then the data, skipping the valid word). When the block fills, a compress
  pass erases the block and rewrites only the valid environment and data entries. Setting empty just invalidates.
- `resetenv` invalidates every valid environment entry. Load at power-on walks the valid environment entries and splits each at the first `=`.
- Interruption: the old entry is invalidated before the new one is written, so a power loss between the two loses the variable; a loss after
  word 0 but before the data leaves a valid-looking entry with erased data, which load reports as "Bad PDS env entry" and skips. Inferred from the
  order of operations.

## Worked example

Assumptions: layout 7, the 6.5.30 defaults above, every field NUL-padded to its length (the real PROM leaves stray bytes after the terminator, see
unknowns), flash counters 0, offset 0 and the free area 0, first-stage flags 0.

Non-zero bytes of the blank store (offset: value):

```
1: checksum   2: 07   3: 67 ('g')   11: 39 36 30 30 ("9600")   19: 30 ('0')   20: 59 ('Y')
29: 31 39 32 2e 30 2e 32 2e 31 ("192.0.2.1")   72: 38 30 ("80")   75: 79   94: 31   101: b2 10   103: 79
```

Checksum, computed with the rule above (verified with a short script, not committed): offsets 2 to 241 folded with seed `0xa5` give `0x9e`.
So the blank store has offset 1 = `9e`, in register terms register `0x0f` = `0x9e`.

After `setenv console d` the writer copies two bytes into offset 3 and 4: `64 00` (`d`, NUL), recomputes, and writes register `0x0f` = `0x1f`. Only
offsets 1, 3, 4 differ. In register terms: bank 0 register `0x11` = `0x64`, register `0x12` = `0x00`, register `0x0f` = `0x1f`.

If the second byte were some other value `x` (which the real PROM may write) the checksum changes accordingly; both are valid because the checksum
covers whatever is stored.

## Unknowns

1. The second byte the PROM writes after `d` in `console`, when typed at the monitor: it is the byte after the argument's NUL in the token buffer, which is
   stale stack contents, so `00` only if that byte happens to be zero. `resetenv` and the reinitialise pass store `67 00` (`g`, from the default string
   in the image), not a stale byte. The PROM accepts any value in the second byte. A writer should store NUL.
2. The bytes after each terminator in the blank-reset pass. The writer copies the field length from the default string's address, so the real
   result contains neighbouring read-only data (for example `passwd_key` picks up part of the `9600` default's neighbourhood, and the 20 bytes of
   `netaddr` are `192.0.2.1`, seven NULs, then `ff ff ff ff`, so store offsets 45 to 48 hold `ff`). Not exact in the
   example above; harmless to validity. Also not traced: the string the `dbaud` writer copies from.
3. Power-on state of a fresh part with the clock oscillator off or the lithium cell flat: the PROM's clock start and valid-RAM checks were not
   traced here (see [ds1685](../../../devices/ds1685/README.md)).
4. Whether the first-stage PROM (a separate image not in `IP30prom.bin`) ever differs from the shared source; it was read from source only.
5. The diagnostics byte at offset 0: reserved by the header, who writes it was not traced.
6. Flash PDS summing routine and compress/erase timing: source read, library routine for the sum not read, nothing observed on hardware.
7. The main PROM's header word at flash offset `0x3000c` is the body length that the first stage sums; its check is read from the image and described in [the flash page](../../../platforms/ip30/flash.md#the-main-prom-header-and-the-first-stages-check-of-it).

## Checks against the 6.5.30 image

Checked against the 6.5.30 image (read in Ghidra as a flat MIPS image at `0x9fc00000`, decompiles checked against objdump) and the IRIX software (source not cited). Matching, with the grades above unchanged unless noted:

- Store layout: every offset and length in the layout table matches the IRIX software and the image's 27-row variable table (name, default pointer, store offset, length). The six flash variables carry offset 555. Console is offset 3, 2 bytes; the revision byte is offset 2, value 7.
- Checksum (`0x6b200`): seed `0xa5`; for store offsets 2 to 241 inclusive, XOR the byte in and rotate left one bit in 8 bits; the loop reads the in-memory copy. Stored at offset 1 (register `0x0f`). Offsets 0 and 1 are not covered.
- Validity (`0x6b62c`): stored checksum against computed; on a miss, if bit `0x20` of store byte 102 is set it is cleared in the copy and the checksum tried again; success prints the diagmode message, clears `bootmaster` (offset 84, from the empty string) and resets the CPU word. Then offset 2 is compared with the caller's revision.
- Write order (`0x6b45c`, `0x6b280`): the writer refuses ranges past 242 bytes, writes bytes in ascending order through bank 0 (register index equals the register) or bank 1 (`0x50` then `0x53`), updates the memory copy as it goes, then computes the checksum from the copy and writes register `0x0f` last. The copy length is the field length with no NUL test.
- Reinitialise path and `resetenv` order, taken from the public source: the old-layout test tries revisions 2 to 6, always rewrites the CPU word, and reinitialises counters only when none matches; `resetenv` skips `passwd_key` and `eaddr` and does not touch counters.
- Worked example, recomputed with an independent script from the layout and defaults above: the blank store checksum is `0x9e`; after `console` becomes `64 00` it is `0x1f`. Both reproduce.

- The variable table has 27 variables plus a terminator.
- The flash-header checksum is **inferred**.
- The second `console` byte after a typed `setenv console d` is not established as `00` (see below).
- The netaddr tail in a real reinitialised store is `ff ff ff ff` from byte 16, not zeros.
- For a typed `setenv`, the value pointer is the argument inside the monitor's token list (IRIX software, source not cited), a never-cleared stack buffer. The writer copies two bytes from it, so the second byte is whatever follows the argument's NUL.

Not read: the flash PDS routines (source only, as the page says) and the first-stage image.
