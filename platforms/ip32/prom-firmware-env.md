# O2 PROM `firmware` segment: environment store code, flash segment finder, ID chip, CPU clock and power-request poll

What the 4.18 `firmware` segment does to find, read and write the `env` flash segment, how it reads the board's Ethernet
address from the one-wire ID chip, how it measures the CPU clock, and what its idle-time RTC poll reads. The flash layout,
both checksums, the default list as stored, byte-exact examples and the on-flash write sequence are on
[prom-environment.md](prom-environment.md) and are not repeated here. The segment layout and load map are in
[prom-software.md](prom-software.md); the start-up sequence that calls these routines is in
[prom-firmware-start.md](prom-firmware-start.md).

Sources and grades:

- **PROM 4.18**, the `firmware` segment of `ip32prom.image` (sha256 `11230c35...`), read as flat code at `0x81000000`.
  Addresses are run-time addresses; strings and tables in the data chunks sit 8 or 16 bytes below their file positions (see the
  load map in [prom-software.md](prom-software.md)). 4.8 (sha256 `820585be...`) was spot-checked where a claim says so.
- The text came from a differential rebuild study. It was independently reviewed (see Review below). **Established** means read in
  the instructions of the whole routine or table and re-read in that review. A statement the review did not re-read carries the
  grade **inferred** and says so. **Model behaviour** marks what a run of the stock code on a QEMU model showed; it says what the
  shipped code does against the model's answers and is not hardware evidence.

## Flash segment finder (`0x810253f0`, `0x81025470`, `0x810254d8`, `0x81025594`, `0x81025614`; established)

The flash area is a four-word descriptor at `0x81054f58`: start `0xbfc00000`, end `0xbfc80000`, step `0x100`, size `0x80000`.

- **Header valid** (`0x81025614`): the header's address is a multiple of the step; the word at `+8` is `SHDR`; the length at `+12`
  is a multiple of 4; the sixteen words from `+0` to `+0x3c` sum to zero modulo 2^32.
- **Body valid** (`0x81025594`): the words from `+0x40` up to the segment end rounded up to 4 sum to zero. There is no guard
  on a length below `0x40`; the sum then runs backwards past the segment.
- **Next header** (`0x810254d8`) after `cur`: with no `cur`, the area start; with a `cur` whose header is not valid, `cur` plus one
  step; with a valid one, `cur` plus its length rounded up to the step. The walk repeats until the position is at or past the area
  end or has a valid header. At the end, or when the name length byte at `+0x10` is zero, the answer is none.
- **Match** (`0x810253f0`): the name length byte at `+0x10` equals the wanted name's length and the bytes at `+0x14` equal the
  wanted name for that length. A third argument names where to start (none for the first call).
- **Find with body check** (`0x81025470`): the first match whose body also sums to zero, continuing from each rejected one.

The only caller of the finder in the start-up path is `env_init`. The first-stage loader has its own finder (see
[prom-sloader.md](prom-sloader.md)).

## Tables and statics

**Default table** (`0x810552f4`; established). Twenty-six rows `{name, default pointer, 0}` in the order `OSLoadOptions`,
`SystemPartition`, `OSLoadPartition`, `OSLoader`, `OSLoadFilename`, `AutoLoad`, `rbaud`, `console`, `diagmode`, `diskless`,
`nogfxkbd`, `keybd`, `lang`, `scsiretries`, `scsihostid`, `dbaud`, `pagecolor`, `volume`, `sgilogo`, `nogui`, `monitor`,
`passwd_key`, `netpasswd_key`, `TimeZone`, `netaddr`, `crt_option`. Ten rows have a default (the list on
[prom-environment.md](prom-environment.md)); the others point at an empty string, so a lookup of a known name with no default
yields the empty string, not none. A freshly created segment stores the defaults in the order they are applied: `AutoLoad`,
`console`, `diskless`, `dbaud`, `volume`, `sgilogo`, `monitor`, `TimeZone`, `netaddr`, `crt_option`. In 4.8 the table has 25 rows
(no `crt_option`, nine defaults), read from the 4.8 image.

**Mirror and read-only table** (`0x81055438`; established). Rows `{name, word address, flags}`, ended by a row with no name.
Names match without regard to case. Flag 1: read-only; a set returns 2 unless forced. Flag 2: the value is parsed into the word,
or the word is zeroed for an empty value. `DEBUG`, `VERBOSE` and `_udpcksum` (words at `0x810720d0`, `0x810720d4`, `0x810720d8`)
carry flag 2; `gfx`, `cpufreq` and `eaddr` carry flag 1 and no word. The variable is also kept in the string table either way.
The number parser accepts decimal, `0x` hex, a leading-zero octal and `0b` binary, with a leading minus (inferred: parser
not re-read).

**String table** (`0x81072438`; established for the layout the code uses). `0x470` bytes: 47 pointer slots (the list ends at the
first null), a 940-byte pool from `+0xbc`, the pool's next free byte at `+0x468` and the entry count at `+0x46c` (the count word is
`0x810728a4`). Entries point into the pool. Three more words: the segment pointer (`0x81060a30`), the mirror row being examined
(`0x81060a34`) and the pointer `getenv` reads the table through (`0x81072430`, set after `env_init` has loaded the table, so
a `getenv` during the load finds nothing). The `eaddr` text lives at `0x8105548c`, 18 bytes, initially `ff:ff:ff:ff:ff:ff`.

## Routines

**`env_init`** (`0x8100a710`; established, steps in order):

1. Initialise the string table; find the segment named `env` (finder, start none); store the pointer.
2. No segment, or a first body byte of zero: the defaults path (`0x8100ac80`). Otherwise the load path (`0x8100ad5c`).
3. Store the table pointer for `getenv`; call the console selector with 0 (`0x81016d30`, see
   [prom-firmware-console.md](prom-firmware-console.md)).
4. Ask the clock routine for the `cpufreq` text (`0x81003314`); when non-null, force-set `cpufreq` to it.
5. Format the ID chip's address (`0x81002d68`) and force-set `eaddr` to it.

**Load path** (`0x8100ad5c`): asserts that the segment pointer is set and the table is empty (`env.c` lines 512 and 513). It clears
the segment pointer so the sets that follow cannot rewrite the flash, then sets each stored string in normal mode (a failure prints
`Could not set environment variable %s`), restores the pointer, and force-sets every default whose name is missing from the table.

**Defaults path** (`0x8100ac80`): force-sets every default in table order, then creates the segment at `0xbfc04000` with name
`env`, version `v1.0`, the table's pool as the body and a 940-byte pool (`0x3ac`) by calling `0x810394d0`; a failure prints
`Could not save environment variables in FLASH.` The factory image's `env` segment has an empty body, so this is the path a first
boot takes. A model run that seeds a body takes the load path instead, so the defaults path has not been run on a model.

**`env_set`** (`0x8100a560`; arguments name, value, mode; established). Empty means a null pointer or a first byte of zero. Modes:
0 normal, 1 force, 2 keep unknown.

1. An empty value for `passwd_key` or `netpasswd_key` in mode 0 does nothing and returns 0.
2. Scan the mirror table for the name. On a hit, a read-only row returns 2 unless the mode is 1; a flag-2 row parses the value into
   its word (zero when empty).
3. An empty value removes the name from the string table; otherwise the name is replaced and the new entry is appended at the end,
   so a changed variable moves to the last position.
4. Return the result of the save.

**`env_save`** (`0x8100aa64`; established). Returns 0 when there is no segment. Asserts the segment length less `0x40` is at least
940 (`sizeof(evbuf) <= bodySize(flashSeg)`, `env.c` line 374) and that the body buffer is word aligned. Looks the name up; when it
is unknown and the mode is not 2, or when the new value equals the looked-up one (case-sensitive compare), it returns 0. Otherwise
it packs a 940-byte body from the string table in table order. An entry is kept according to four conditions: A the mode is 2; B its
name starts (case-blind, the length of the set name) like the set name and the call is a delete; C its name is known (the
lookup finds it in the body or the defaults); D it is exactly the entry being set. With A as bit 0, B as bit 1, C as bit 2 and D as
bit 3, the code tests the mask `0x3230` against that value: the entry is kept for the combinations 4, 5, 9, 12 and 13. So known
names are always kept, an entry being deleted is dropped (as is any entry whose name merely starts with the deleted name), the entry
being set is kept when known or in mode 2, and unknown names are dropped unless they are the one being set in mode 2. Each kept
string is copied with its terminator, followed by an empty string. The bytes after it are not cleared (stale stack). The body goes to
the flash update routine `0x810396f0` (area descriptor, segment pointer, body); a non-zero result prints `Error updating
environment variables in FLASH`. The result is returned.

**`env_lookup`** (`0x8100a928`; established). Asserts the name is non-null (`evn`, `env.c` line 305). The segment body first, when a
segment is set: the first string whose first (name length) bytes equal the name without regard to case and which has `=` next gives
the text after the `=`. Then the default table, by case-blind match, returning the row's default (possibly empty). Otherwise none.
A stored value therefore wins over a default.

**`getenv`** (`0x81040850`) and **`env_entry_compare`** (`0x810408b4`; established). `getenv` returns null when the table pointer is
null; otherwise it walks the entry slots to the null and returns the first non-null result of the compare. The compare upper-cases
both sides. When the name ends (a zero byte or a `=`) at a position where the bytes so far matched, the answer is the pointer after
the entry byte at that position; otherwise it answers the pointer after the entry's `=` only if the name has ended and the consumed
entry byte is `=`; else none. So a name matches `NAME=VALUE` and yields `VALUE`; a name that is a prefix of the entry's name does not.

Other routines (inferred, not re-read): `0x8100a854` splits the name part of an entry into a buffer and returns the pointer after the
`=` (it asserts both arguments non-null); `0x8100a7e4` returns the pointer after the first `=`; `0x8100aa38` reports whether the lookup
finds the name of an entry. No code and no table pointer refers to `0x81040974`, `0x810409b4`, `0x81040a48` or a second table at
`0x810728a8` in the 4.18 image (inferred: dead code).

## DS2502 ID chip and the Ethernet address (established)

The part and its command set are on [devices/ds2502/README.md](../../devices/ds2502/README.md); this section is the firmware's use of it.

The chip sits on one wire. Two bits of the MACE ISA control word (`0xbf310008`, 64-bit loads and stores through the pointer at
`0x81055140`): bit 2 drives the line (clearing it pulls the line low) and bit 3 reads it. The same word holds the two lamps in bits
5:4 and the flash write enable in bit 0 (see [prom-environment.md](prom-environment.md)). Every access is a doubleword
read-modify-write that keeps the other bits. Delays use the CRIME timer (`0x81006fd0`, same as `delay_us` in
[prom-firmware-memory.md](prom-firmware-memory.md)).

- **Low slot** (`0x81004fe0`, argument microseconds): read the word, write it with bit 2 cleared, delay, read the word, write it with
  bit 2 set.
- **Reset and presence** (`0x81005028`): low slot of 500 us, delay 15 us, then read the word up to 150 times, stopping at the first
  read with bit 3 clear (the presence pulse) and delaying 1 us after each read with bit 3 set. After 150 reads with no answer it
  prints `ds2502_init: presence pulse not detected` and fails. On success it delays 1000 us and succeeds.
- **Write bytes** (`0x810050b8`): each byte least significant bit first; a one is a low slot of 8 us then a delay of 60 us; a zero is a
  low slot of 90 us.
- **Read bytes** (`0x81005170`): the buffer is zeroed first. Each bit: low slot of 8 us, delay 1 us, one read of the word, the bit is
  bit 3 of it, delay 100 us. Bits go in least significant first.
- **CRC-8** (`0x8100354c`): the Dallas register, polynomial x^8 + x^5 + x^4 + 1, bits fed least significant first (xor `0x8c` on
  a shift when the input bit differs from the low bit). Read through; the polynomial constant is inferred from the shape of the
  update, not re-derived bit by bit.
- **Read ROM** (`0x81005280`): write `0x33`; read one byte, which must be 9 (the family code); read six serial bytes (always six);
  read one CRC byte. The CRC over the family byte, the first n serial bytes (n is the argument) and the CRC byte must be zero.
- **Read memory** (`0x810053d4`, buffer, n, address): zero the first n bytes of the buffer. Write the command bytes `0xf0`, the
  address's low byte and its high byte (CRC over them); read one byte, which must equal that CRC; read `128 - address` bytes and one
  more CRC byte; copy the first n bytes to the buffer. The CRC over the data bytes and its CRC byte must be zero.
- **Get address** (`0x81005674`): reset, read ROM (6), read memory (6 bytes at address 0); the six address bytes are the memory
  bytes in reverse order. Failures print `ds2502_get_eaddr: ds2502_read_rom failed!` or `ds2502_get_eaddr: ds2502_read_ram failed!`
  (a failed reset prints its own message) and the address is `ff:ff:ff:ff:ff:ff`.
- The stock PROM's Ethernet-open path fetches the address again and requires its first byte to be `0x08` before it sets the MAC up; a failed identity read returns six `0xff` bytes (software acceptance rule, PROM disassembly; not evidence of what a fitted O2 holds). It uses the memory bytes, not the ROM serial, as the address and does not read the status bytes. The older IRIX 6.5.7 standalone source reads in the same order.
- **Text** (`0x81002d68`): `xx:xx:xx:xx:xx:xx` in lower-case hex into an 18-byte buffer. The terminator is not written; the
  buffer's last byte is zero from its initial value.

Model behaviour: the stock boot runs the address read twice (once from `env_init`, once from the Ethernet controller code), the
model answered the board address `08:00:69:e1:02:a0`, and the presence loop read the word 13 times before the line dropped; the
read count follows the model's timing.

## CPU clock (established)

- **Measure** (`0x81004f40`): write Count 0; then four runs of: write Count 0, write the CRIME timer (`0x14000038`, 64-bit) 0, read
  the timer and Count until the timer's low word is at least `0x5bc8` (23,496). Sum the final timer values and the Count values;
  the average Count is the result and the average timer value goes to the output word (the code divides each sum by four).
- **Rate** (`0x81003208`): the count rate in hertz is `(0x3f94004 / ticks) * count` in 32-bit arithmetic, where `0x3f94004` is
  66,666,500 and `ticks` is the averaged timer value. The known-rate table (`0x81054e70`, 58 signed 32-bit values from 1,000,000
  to 501,130,000 Hz) is searched for the entry nearest the rate, the first on a tie. When the rate is above the last entry by
  3,999,745 (`0x3d0901`) or more it is returned unrounded; otherwise the nearest entry is returned. A zero tick count traps
  (`break 7`).
- **`cpufreq` text** (`0x81003314`): twice the rate's whole megahertz (rate divided by 1,000,000, then doubled), printed with `%d`
  into a four-byte field at `0x81060010`; the function returns its address. The model reported 180 for its R10000.
- **GetRelativeTime** (`0x81003360`, ARCS vector entry 21): state words at `0x81060014` seconds, `0x81060018` residue, `0x8106001c`
  last Count, `0x81060020` rate. The first call measures the rate, stores Count and returns 0. Later calls add the Count elapsed
  (one less than the wrapped difference when Count has wrapped) to the residue and, while the residue exceeds the rate, subtract
  the rate and add a second. It returns the seconds.
- **Clock-rate vector** (`0x81017e1c`, private vector entry 12): the rate doubled, divided by 1,000,000. The `hinv` processor line
  uses it ([prom-software.md](prom-software.md)).
- No caller and no table refers to `0x81004ed8` (a routine that sets bits in the ISA control word and spins on the CRIME timer) or
  `0x81017e50` (inferred: dead code).

## RTC power-request poll (established)

The clock chip is on [devices/ds1685/README.md](../../devices/ds1685/README.md).

- `0x81002e7c` is an empty routine, called once from the firmware-services initialiser.
- `0x81002e84`, the set-up, is the first-stage ISA reset (see [prom-sloader.md](prom-sloader.md)), with byte read-modify-writes through
  the ISA window (register n at `0xbf3a0007 + 0x100 * n`): register `0x0a` AND `0xbf`, OR `0x20`, OR `0x10`; a bus sync (three
  doubleword reads: CRIME control, CRIME memory control at `0x14000200`, the ISA control word); register `0x4b` clear bit 1; register
  `0x4b` set bits 7 and 0; register `0x4a` clear bits 1:0; register `0x0a` clear bit 4; sync; set the flag word at `0x81054264`
  to 1.
- `0x81003130`, the poll: does nothing while the flag is zero. Otherwise it reads register `0x0c`; when bit 7 is clear it returns (the
  common case, one byte read). When set: set register `0x0a` bit 4 (**inferred** from the DS1685's layout: selects the bank with the
  extended registers), sync, read register `0x4a`, read it again, write it with bits 1:0 cleared, clear register `0x0a` bit 4,
  sync, and when bit 0 of the first read of `0x4a` was set call the power-off routine `0x81002f60` with 0. Bits 1:0 of `0x4a` are the
  kickstart and wake-up flags (**inferred**). The idle routine reaches the poll every call; the stock boot never takes the set path
  (model behaviour: 31 polls, register `0x0c` read once as `0x10`, then 0).

## 4.8

Spot checks against the 4.8 `firmware` segment: the env save routine has the same 940-byte assertion; the default table has 25 rows;
the CPU clock measure uses the same `0x5bc8` threshold (at `0x81004d54`); the ISA set-up's first access is at the same address (`0x81002e88`); the
other routines sit at shifted addresses. The rest was not compared.

## Unknown

- Whether the defaults path's creation call behaves as read when it overwrites the empty factory segment; not run on any model or
  hardware.
- Who else calls `getenv`, `setenv` or the ID-chip routines; the author's call-site counts were not re-checked and are not kept.

## Review (2026-11-23)

The text came from a differential rebuild study of the 4.18 `firmware` segment (traces of a QEMU model run and instruction-level
emulator runs of stock routines) and was reviewed independently of its author. The reviewer extracted the `firmware` segments of
the held 4.18 and 4.8 images (sha256 `11230c35...` and `820585be...`), rebuilt the run-time address map from the load records, and
disassembled the code. Re-read from the instructions: the finder's four routines (header and body sums, next-header rule, name
match, the none answer), the default table and its ten defaults, the mirror table rows and flags, the string-table statics, every
step of `env_init`, the load path's assertions, the defaults path's creation call, `env_set` (the password rule, the mirror and
read-only rules, remove or replace), `env_save` (the 940-byte assertion, the `0x3230` keep mask, the early returns, the error text),
`env_lookup`, `getenv` and its compare, the one-wire routines (low slot, presence loop of 150 reads, write and read timings, ROM
read, memory read, address assembly, text format), the clock measure (loop count, the `0x5bc8` threshold, the averages), the
rate arithmetic and rounding, the `cpufreq` text, GetRelativeTime (state words, wrap rule, residue loop), the clock-rate vector,
the ISA set-up and the poll. About thirty claims were checked: none was wrong.

Corrections and regrades made to the proposed text: the author's "established" for items seen only in a model trace or an emulator
run is now either established from the instructions (where re-read) or marked model behaviour; the 4.8 note was added (4.8 has no
`crt_option` row), where the proposal said 4.8 was not checked; the model's access and request counts, the call-site counts and
the rebuild's own test counts were dropped. Not re-read, and therefore not graded
established: the number parser's accepted syntaxes, the helper routines at `0x8100a854`, `0x8100a7e4` and `0x8100aa38`, the dead-code
list, the defaults path on an empty existing segment, the call-site counts, the Ethernet code's use of the ID chip, and the CRC
routine bit by bit. Open items are in [questions/ip32-prom-firmware.md](../../questions/ip32-prom-firmware.md).
