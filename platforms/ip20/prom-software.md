# Indigo R4000 (IP20) PROM 4.0.5D Rev A: what its own software does

This page records what the shipped IP20 PROM image `SGI Version 4.0.5D Rev A IP20,  Aug 19, 1992` does: part 070-8116-004,
524288 bytes, sha256 `e6e1f1ed90d5979ef5829f823c2a4ff65ea24c3273a2b065a8b71abeba97f82f`. The image is listed in
[prom-images.md](../../references/prom-images.md); the checksum was recomputed on the copy read here and matches. It is read from the
image alone, as MIPS code loaded at virtual `0xbfc00000` (image offset = address minus `0xbfc00000`). Addresses below are image addresses in
that window; the `0x9fc` and `0xbfc` windows are the same bytes.

Grades: **established** (read in full in the disassembly), **inferred** (reasoned from a partial read, a name or a public header),
**unknown**. Disassembly is from the MIPS objdump in the toolchain container, over the whole image; the decompiler was not used. Register
names for the memory controller (MC) come from the public Linux `arch/mips/include/asm/sgi/mc.h` (v5.3), the names for the first peripheral
controller (HPC1) from the public NetBSD `sys/arch/sgimips/hpc/hpcreg.h`. The ARC component and memory-type numbers follow the public ARC
specification and the same NetBSD tree. Cross-references that only name a binary address were each confirmed by finding the `lui` plus
offset pair (or the data word) in the listing; where this page says nothing refers to an address, that is a scan of every
`lui`/`addiu`/`ori`/load/store pair in the image and of every aligned data word, not a proof against computed addresses.

The physical map and the MC initialisation order are on [the address map](address-map.md); the MC registers are on [the MC page](../../devices/mc/README.md).

Companion reading of the same family: [the Indigo2 page](../ip22/prom-software.md) and [the O2 page](../ip32/prom-software.md). The
byte-order survey across all held PROMs is [byte-order.md](../../software/firmware/byte-order.md); this page adds to its IP20 section: the
routine that does the byte-order work the string describes, a fifth NT default entry (`scsihostid`), and the absence of a CPUCTRL0 byte-order
helper in this image.

## Answers first

1. **Windows NT boot defaults.** The four variables `SystemPartition`, `OSLoadPartition`, `OSLoader`, `OSLoadFilename` (and a fifth,
   `scsihostid`) have an alternative default taken from a pointer table at `0xbfc45c40` instead of the record's own empty default, **only
   when a RAM flag at `0xa8741070` is non-zero**. That flag is set in exactly one place, a run-time test of the CPU's own byte order at
   `0xbfc08e00`: it is non-zero only if the CPU is running little-endian when that routine executes. The table is read by the environment
   initialiser (`0xbfc08ec0`, NVRAM invalid path), by `resetenv` (`0xbfc097d8`), by the NVRAM format-migration routine (`0xbfc2b530`) and by the
   validation pass over a valid NVRAM (`0xbfc08ec0`, second half). Established. On the normal path the reset code never lets a little-endian CPU
   reach `0xbfc08e00` (below), so the table is dead on a machine that behaves as the reset code expects. Inferred. A little-endian boot path
   does not complete: the PROM's program loader reads little-endian ECOFF images (and byte-swaps their headers) but then refuses to start
   them with "file loaded but not executed: opposite endian", and it does not recognise a PE image at all. Established.
2. **"Setting endianness."** Nothing in the image refers to that string. The routine that does the work, in the same order position as the
   string among the other start-up progress strings, is `0xbfc08e00`: it measures the CPU's byte order and, if the HPC1 byte at
   `0xbfb800c3` answers, sets or clears its low five bits. The step itself has no MC access, but its helper `0xbfc2a5b0` clears MC `+0xec` and reads MC `+4` (below). The Config.BE test and the byte-order flip are a
   separate, earlier step at the reset vector. Established for the code, inferred for the string-to-routine pairing.
3. **RAM.** The probe code places the first bank at physical `0x08000000` and packs the rest after it (largest first), skipping from
   `0x18000000` to `0x20000000`. Nothing here programs RAM at physical 0 or 6 MiB. Physical `0x0` to `0x1fff` is described as RAM
   and used (exception vectors at `0x80000000`, the ARC block at `0xa0001000`). Established. How far above `0x2000` the low alias reaches is unknown.

## Reset path and the Config.BE test (established)

The first word at `0xbfc00000` is `j 0xbfc003c0`; the next vectors jump to `0xbfc0074c`. The reset routine at `0xbfc003c0`:

1. Status is written with `0x00410000` (BEV and DE bits), Cause, PageMask, WatchLo and WatchHi are cleared, and Config is written with `3`
   (`0xbfc003d8`..`dc`), then read back (`0xbfc003e0`).
2. `andi v0,v0,0x8000` (`0xbfc003e8`) isolates Config bit 15 (BE). A **set** bit branches over the flip (`bnez` at `0xbfc003ec`); a **clear**
   bit does `jal 0xbfc01320` (`0xbfc003f4`). So the flip runs only when the CPU came up with BE clear, that is little-endian by the R4000
   description of the bit. That Config.BE ignores the write (the written `3` has bit 15 clear, yet the test would loop forever if it
   took effect) is inferred; the R4000 manual is the route to settle it.
3. `0xbfc003fc` reads the word at `0xbfb800c0` (HPC1 base plus `0xc0`), and if bit 0 is set writes zero to the whole word. Established as code;
   the name is NetBSD's `HPC1_BIGENDIAN` register (five endian bits, two revision bits; `0xbfb800c3` is the same register's low byte as a
   big-endian CPU addresses it). Inferred: this clears a little-endian request left in the HPC.
4. MC `+0xec` and `+0xfc` are zeroed. CPUCTRL0 (`+0x04`) is written whole with `0x3c002014 | ((line/8 + 4) << 20)`, where `line` is
   16 when Config.SC (bit 17) is set and otherwise `1 << (Config[23:22] + 4)`; CPUCTRL1 (`+0x0c`) gets `0x1016` (`0xbfc004a4`/`a8`, the only CPUCTRL1 store in the image; public header bit `0x1000` FIXEDEHPC set and `0x2000` LITTLEHPC clear, so the HPC is fixed big-endian, inferred from the names); `+0xd4` gets `0x11453433`,
   `+0xdc` gets `0x34332`. The value written to CPUCTRL0 has bit 16 (warm restart) clear, bit 18 (little-endian select) clear and bit 19 (R4000 warm reset) clear;
   bit 17 is reserved. This is the only CPUCTRL0 write that could carry an endianness bit, and it is a whole-register store, not a
   read-modify-write. No routine in 4.0.5D sets or clears `0x40000`, the little-endian select, and the strings "CPUCTRL0" and "Big Endian" are absent (the
   Indigo2 helper that prints them has no counterpart here); every CPUCTRL0 write site found is listed in the device map. Established (the constants are in the listing; the bit names are the MC specification's, section 5.1, pages 26 to 27, and NetBSD `imcreg.h`; the Linux `mc.h` bit names for bits 17 and 18 differ and are wrong against both). A 625-tick wait on the MC
   RPSS counter at `+0x1004` (not the refresh counter) follows: `0xbfc004e8` reads it, then it is read again until the signed difference is at least 625.
5. Then, in order: `0xbfc0089c`, `0xbfc0096c`, `0xbfc008f8` (peripheral set-up in `0xbfb8xxxx`), `0xbfc023e0` with `s8 = 0xbfc020d0`, `0xbfc028b0`
   (a write and read-back test of MC `+0xd4` with a walking one bit, CPUCTRL0 bit 4 cleared around it and restored), `0xbfc02960`, `0xbfc00a00` (memory
   sizing), a test of the bank words, `0xbfc0059c` (CPUCTRL0 low nibble forced to 2) and `j 0xbfc015c0`, the main start-up routine.

## The flip routine and what runs little-endian (established unless marked)

`0xbfc01320`: save `ra` in `k1`; read EEPROM word 0 (`0xbfc01414`, command `0xc000`), `xori a1,v0,0x8400` (`0xbfc0132c`); write it back
(`0xbfc01490`: enable-write `0x9800`, write `0xa000`, disable `0x8000`, with a ready poll at `0xbfc0154c`); then `lui v1,1; sw v1,0(v0)` with
`v0 = 0xbfa00000` (`0xbfc01340`), and `jr k1`. The bit-bang is the standard 16-bit-word microwire read of 16 bits and write of 16 bits through
a 32-bit register at **MC `+0x30`** (bit `0x1` PRE, `0x2` chip select, `0x4` clock, `0x8` data to the chip, `0x10` data from the chip).

- Callers (every `jal` and `j` scanned): the flip routine is called only from `0xbfc003f4`; the word write only from the flip; the word read
  only from the flip. About 27 access sites for `0xbfa00030` all lie in `0xbfc01350` to `0xbfc01570`. No other code writes the EEPROM register or
  stores `0x10000` to MC `+0`.
- **Why `+0x30` and `+0`.** The public header has the EEPROM register at `+0x34` and CPUCTRL0 at `+0x04`, one word above those. Inferred: the R4000
  system bus is 64 bits wide and the MC's 32-bit registers sit on one half of it, so a little-endian CPU, which swaps the word lane, reaches
  the register that a big-endian CPU finds at `+4` at `+0` instead. That explains both addresses; the flip routine is written for the
  little-endian view. The same swap explains the one byte access: the ready-poll loop toggles the byte at `0xbfb801bc` (`lb`/`sb` at
  `0xbfc0158c`, `0xbfc015a4`), whereas the big-endian code toggles the HPC1 auxiliary byte at `0xbfb801bf` (below).
- The value stored is `0x10000`, CPUCTRL0 bit 16, the warm restart of the R4000 (MC specification section 5.1, `WR_ST`; NetBSD `IMC_CPUCTRL0_WRST`). It is not the
  little-endian select (`0x40000`, bit 18) or the R4000 warm reset (`0x80000`, bit 19). Inferred: it restarts the CPU so that the mode stream is re-read from the
  EEPROM word just written. XOR mask `0x8400` changes bits 15 and 10: the firmware source defines `0x8000` as the little-endian select and `0x0400` as the big-endian select
  ([byte-order.md](../../software/firmware/byte-order.md), [the Indigo2 reset page](../ip22/reset-byte-order.md)), so the XOR swaps the two; established, *software expectation*.
- **Code that executes correctly when fetched little-endian.** The path from `0xbfc003c0` to `0xbfc003fc` contains no load or store at
  all, and `0xbfc01320` to `0xbfc01548` use only word loads and stores to the MC plus the single HPC byte pair above; the 32-bit instruction
  words are unaffected by the CPU's byte order because the R4000 fetches instructions a word at a time. So the test, the flip and the
  restart request execute correctly on a little-endian CPU. Inferred (nothing was run; the code shape and the odd addresses support it).
  The next stage does not: after the test the reset path stores to MC `+4`, `+0xc`, `+0xc4` and so on at their big-endian offsets,
  which on the lane-swap reading reach different registers when little-endian. So a CPU that survived the flip without restarting would run
  the rest of the start-up with the MC mis-addressed. Inferred.

## "Setting endianness." and the run-time test at `0xbfc08e00`

The string `Setting endianness.\r\n` is at `0xbfc42bb0`, one of seven progress strings in a block that also holds "Initializing
primary/secondary caches.", "Initializing exception handlers.", "Initializing environment.", "Executing remainder of diagnostic.",
"Initializing software and devices." and "All initialization and diagnostic completed.". **None of the progress strings
(`0xbfc42b60` to `0xbfc42c34`) is referenced** by any address pair, immediate in range, or data word in the image, so nothing prints them in this build.
Established as a scan result. The Config.BE test at `0xbfc003e8` runs before any console exists and cannot be this step.

The main routine at `0xbfc015c0` calls, in order: `0xbfc0753c` (primary and secondary cache set-up, below), `0xbfc01bf8`, `0xbfc08b28` (copies
exception-vector stubs from ROM `0xbfc073e0` and `0xbfc07408` to `0x80000000` and `0x80000080`), `0xbfc36904(0)` (Status = 0), **`0xbfc08e00`**, **`0xbfc08ec0`** (environment
initialisation, below), `0xbfc01f5c`, `0xbfc02fa0`. The order cache, exception, [endianness], environment is the order of the strings, which is
why `0xbfc08e00` is the best match for "Setting endianness" (inferred; the reference itself is missing). `0xbfc08e00` does:

1. Store `0x11223344` to the stack and read back the byte at the lowest address. If it is `0x44` the CPU is little-endian and the word at
   `0xa8741070` is set to 1 (`0xbfc08e1c`..`28`). This is the only store to that word in the image. It is zero on the first call only by argument (memory sizing clears RAM; `0xbfc00798` re-zeroes the PROM data area on restart paths); the cold-start clear was not verified. The flag is only ever set, never cleared. The routine has a second caller, `jal` at `0xbfc079f4` inside `0xbfc07950`, reached through `0xbfc05f04` and `0xbfc05ed0` from `0xbfc01944` and `0xbfc01b80` (the console re-initialisation path), so the step can run more than once.
2. Read the byte at `0xbfb800c3` as a guarded **store**: `0xbfc2a5b0` (only caller `0xbfc08e34`, a0 = `0xbfb800c3`, a1 = 1) writes zero to MC `+0xec`, takes a setjmp (`0xbfc3a780`) as a bus-error guard, then stores zero with `sb`/`sh`/`sw` by size (`sb` at `0xbfc2a660`), reads MC `+4` (`0xbfc0aae0`), and returns 0 if the store took or 1 on a bus error (`0xbfc2a618`). So the step first writes 0 to the HPC1 byte.
3. Store took: if the CPU is little-endian, OR `0x1f` into the byte; otherwise AND it with `0xe0`. So the five endianness bits of the HPC1 register
   are all set for a little-endian CPU and all cleared for a big-endian one (the register's meaning is NetBSD's; the stores are in the listing).
4. Store faulted (no register): if the CPU is little-endian, set the word at `0xa8740da0` to 1. That word is read by the Ethernet driver
   (`0xbfc10fec`, `0xbfc11688`), which then calls slot 5 of the table at `0xbfc54074`, `0xbfc36874`, a 32-bit byte-swap loop, over its packet buffers. Established; the purpose is inferred.

The byte test and the table lookup are therefore the PROM's only checks of its own byte order. **Under the reset path above the flag is 0 on any
CPU that reaches this routine**, because a little-endian CPU is restarted first. The flag can be 1 only if the restart store does not
take effect (or on a mode-pin arrangement not covered by the EEPROM). Inferred; a physical little-endian experiment would settle it.

## Windows NT boot defaults and the loader (question 1)

Table: 24 words at `0xbfc45c40`..`0xbfc45c9f`, indexed by the record number of the 44-byte environment record table at `0xbfc45760`
(index = (record address minus `0xbfc45760`) / 44). Non-zero entries (established, full table dumped):

| Index | Variable | NT value |
|---|---|---|
| 0 | `SystemPartition` | `scsi()disk(1)rdisk()partition(1)` |
| 1 | `OSLoadPartition` | `scsi()disk(1)rdisk()partition(1)` |
| 2 | `OSLoader` | `osloader.exe` |
| 3 | `OSLoadFilename` | `\nt\system\ntoskrnl.exe` |
| 14 | `scsihostid` | `6` |

(byte-order.md lists the first four; index 14 is the fifth, pointer `0xbfc45d10`.) Everything else, including `OSLoadOptions` and `console`, keeps
its record default (empty, `g`, and so on).

Readers, each testing `0xa8741070` first (established):

- `0xbfc08ec0` (environment initialiser, call `0xbfc015f0`). If the NVRAM check `0xbfc2b044` fails it prints "NVRAM checksum is incorrect:
  reinitializing the NVRAM.", tries the legacy-layout migration `0xbfc2b4b4`/`0xbfc2b530` and otherwise walks the records
  (`0xbfc08f44`..) writing the default of each one: the default is `table[index]` when the flag is set and the entry is non-null,
  else the record's own default (`+0x20`). If NVRAM is valid it walks the records again from `0xbfc09098` and **skips an empty stored value**;
  a stored value that fails its check is defaulted the same way. So the NT value lands only on a reinitialised or invalid-valued NVRAM.
- `0xbfc097d8` (`resetenv`, command table) resets every record except keys `203` (`passwd_key`), `220` (`netpasswd_key`) and `250` (`eaddr`) the same way.
- `0xbfc2b530` (legacy NVRAM migration) resets a list of variables (`OSLoader`, `OSLoadFilename`, `OSLoadOptions`, `SystemPartition`,
  `OSLoadPartition`, `TimeZone`, `FWSearchPath`, `scsiretries`, `scsihostid`, `netpasswd_key`, `keybd`, `lang`, `sgilogo`, `nogui`) to defaults at `0xbfc2b70c`..`2b7b8`, with the same table.
- Table length: the table has 24 words but `netpasswd_key` is record 24, so the initialiser's first-pass key-`220` branch (`0xbfc08f94`), the second-pass branch at `0xbfc09164` (flag test `0xbfc09180`, table load `0xbfc091a8`) and the migration routine (key list entry at `0xbfc53c7c`, load at `0xbfc2b780`) read
  index 24 (address `0xbfc45ca0`), which is the first four ASCII bytes of the string `scsi()...` (`0x73637369`), used as a pointer when the flag is set. Arithmetic
  established; the fault that would follow is inferred. Not reachable unless the flag is set.

Boot, the loader and what a little-endian image meets (established unless marked):

- The stock boot variables are the ARC ones: `SystemPartition`, `OSLoader`, `OSLoadPartition`, `OSLoadFilename`, `OSLoadOptions`,
  `ConsoleIn`, `ConsoleOut` (name table at `0xbfc533f0`). The path vocabulary includes `scsi`, `disk`, `rdisk`, `partition`, `serial`, `video`,
  `keyboard`, `pointer`, `network`, `multi`, `eisa`, `cdrom`, `fdisk` (`0xbfc5a668`..). Whether an empty key like `scsi()` is accepted: the component
  parser `0xbfc2bc4c` requires the key text to end exactly at `)` and uses the library number parser `0xbfc3adfc`; with a standard
  parser an empty key passes. Inferred; not traced to the end.
- The loader (Load `0xbfc28714`, header reader `0xbfc28cb4`, Execute `0xbfc28ba4`) takes an ECOFF header. It accepts `0x160`, `0x163`, `0x140`
  (big-endian) and byte-swapped `0x162`, `0x166`, `0x142` (little-endian). For a little-endian magic it sets a flag (`0xa8744ad0`) and swaps the
  file header, a.out header and each section header (`0xbfc28ed4`..`0xbfc290e8`, swap helpers `0xbfc36834`, `0xbfc3684c`), so the image **is
  loaded**. Any other magic prints "Illegal f_magic number 0x%x, expected MIPSELMAGIC or MIPSEBMAGIC." and returns 15. A PE image
  (`MZ`) is therefore rejected; no PE or `MZ` check exists in the loader.
- Execute (`0xbfc28ba4`) calls Load and then, if the little-endian flag is set (`0xbfc28c28`), prints "WARNING: file loaded but not executed:
  opposite endian" and returns success **without invoking** (`0xbfc28c44`). The flag test does not compare with the CPU's byte order, so a
  little-endian file is never executed by Execute even on a little-endian CPU. Invoke (`0xbfc28868`) has no such test; a client that calls Load and Invoke
  separately would reach it. Established.
- The `boot` and `auto` commands (`0xbfc37080`, `0xbfc388e0`) call Execute (`0xbfc37318`, `0xbfc387a4`), as does the start-up autoload below. So **the NT boot path stops at
  the loader**: `osloader.exe` is not an ECOFF file in any NT release this page was checked against (no copy was read; a PE image is the expectation, inferred), and a
  little-endian ECOFF would load but not run. The reset-time restart to big-endian (above) precedes all of it.

What would settle the open parts: a run of this PROM on a little-endian-configured machine or an R4000-and-MC specification (does the restart
take effect, what does Config.BE ignore), and the NT osloader image header (its machine field), neither held here.

## Memory sizing and where RAM sits (established unless marked)

`0xbfc00a00` clears the two bank registers (MC `+0xc4`, `+0xcc`; each holds two 16-bit bank words, banks 0 and 2 in the high half) and for each
of four banks: sets the word to `0x3f20`, probes the size with the pattern routine `0xbfc00d1c` (a loop quadrupling the trial size from 4 to 16 to 64 MiB, `0xbfc00dc8`..`e48`, then a second stage at `0xac000000` after the bank word is set to `0x7f20`; test words at `0xa8000000` and `0xac000000`), programs the size word
(`0xbfc00f1c` emits `((size-1) << 8)`, bit `0x4000` when a sub-bank pattern applies, and base `0xff` in the delay slot at `0xbfc00f58`; the caller's temporary `0x2020` at `0xbfc00a70` gives valid bit and base `0x20` for the test; the final valid bit and base come from `0xbfc00f9c`..`fb0`), runs an address test
(`0xbfc02b50`) over `size << 22` bytes at `0xa8000000`, and clears the word on failure. `0xbfc00f64` then places the banks. Public header field names:
base `0xff` (in 4 MiB units), size `0x1f00`, valid `0x2000`, sub-banks `0x4000`.

- **Placement.** Banks are assigned bases starting at 32 (`32 << 22 = 0x08000000`), largest size first (a 32-unit step, halved each pass), each base
  advancing by that step; when the running base reaches 96 (`0x18000000`) it jumps to 128 (`0x20000000`). So the first window is
  `0x08000000` to `0x17ffffff` (256 MiB) and further memory starts at `0x20000000`. Total memory is the sum over banks of
  `((word & 0x1f00) + 0x100) << 14` for valid banks (`0xbfc010a8`). No base below `0x08000000` is ever programmed.
- Failure messages (`0xbfc01114`, `0xbfc011d4`, `0xbfc01188`): "Memory diagnostic (memory probe) \*FAILED\*: No usable memory found. Make sure you
  have a full bank (4 SIMMs)", "Memory diagnostic (address test) \*FAILED\*", and a per-bank "Bank N memory diagnostics (data test) \*FAILED\*; Check or replace: SIMMn".
  The largest bank allowed by the size field is 32 units of 4 MiB, 128 MiB.
- After the test the PROM programs the MC DMA block (`+0x2004`..`+0x204c`, size from the bank sum, waiting on a busy bit `0x40` at `+0x204c`) and
  zeroes cache tags at `0x88100000`, `0x88200000`, `0x88400000` (index store tag), the memory-clear idiom of the Indigo2 page. Roles inferred from the writes.
- **NT's needs.** It wants RAM at physical 0, and at 6 MiB, below 512 MiB. The PROM never programs a bank at base 0, so a bank-0 base at
  `0x08000000` (128 MiB) is the lowest RAM it leaves mapped. Yet the PROM itself **uses physical 0**: `0xbfc08b28` copies exception stubs to
  `0x80000000` and `0x80000080`; the ARC block is built at `0xa0001000`; the descriptor list (below) calls pages 0 and 1 memory. Established.
  So a low alias of the first bank at physical 0 exists, at least for 8 KiB. Inferred from the PROM writing and reading there. Where it ends
  (6 MiB for NT) is unknown. The first window `0x08000000`..`0x17ffffff` is above 128 MiB; NT's "below 512 MiB" holds for the first
  window (256 MiB) but not for memory placed at `0x20000000` (512 MiB). Inferred from the placement rule.
- The PROM's own working RAM: it zero-fills `0x88740000`..`0x887ffffc` (kseg0 alias of `0x08740000`..`0x087fffff`; `0xbfc00798`) and keeps its
  variables at `0xa8740000` and above, with the stack at `0xa87ffff0` and below. Established from the clear loop and the address constants.

## Caches (established)

`0xbfc0753c` (main routine step 1): primary instruction cache size = `1 << (((Config >> 9) & 7) + 12)` (`0xbfc07564`), primary data cache size =
`1 << (((Config >> 6) & 7) + 12)` (`0xbfc07594`); both lines 16 bytes (`16`, mask `15`), stored in a table from `0xa87c853c` (I size) and `0xa87c8544` (D size). Secondary line
defaults to 128 bytes (mask 127). `0xbfc07660` returns 0 (no secondary cache) when Config bit 17 is set; otherwise it loads one word from
`0x88000000 + size` for `size = 0x100000` (1 MiB; an earlier edition of this page said `0x10000`, a misread of `lui 0x10`) doubling to `0x400000`, stores zero tags (cache ops `8`, `9`, `0xb` at `0x88000000`) and then issues
index-load-tag (op `7`, at `0x88000000 + size`) for each doubling, stopping at the first `size` whose TagLo reads back zero; that size is the
secondary cache size (1 MiB to 4 MiB; the kernel's own copy starts at 128 KiB, see the [board page](README.md#secondary-cache-sizing-established)). If none is found the secondary line values fall back to 16/15. The cache-op numbers are the `rt` field names of the public R4000
manual (op in bits 4:2, cache in bits 1:0). Reset also derives the secondary line size from Config for CPUCTRL0 (above).

## Memory descriptors (established)

Nodes are 20 bytes: `type`, `base page`, `page count`, magic `0x4b45565e` at `+0xc`, `next` at `+0x10`, head pointer at `0xa87410e0`.
`GetMemoryDescriptor` is `0xbfc0ac30` (null returns the head; any other pointer returns its `next` when the magic matches, else 0). The list is
built by `0xbfc081fc`: free memory (type 3) from physical `0x08002000`, `min(total bank size, 0x08000000)` bytes rounded to pages, minus two pages
(the minimum is taken by `0xbfc35f34`; the cap is 128 MiB, half of what the IP22 page records); free pages 0 to 1 (type 3 at base 0). `0xbfc0ac74` then
retypes address `0x1000` (page 1) to type 1 (system parameter block) and address 0 (page 0) to type 0 (exception block), through the retype routine `0xbfc0acb8`, which takes byte addresses. Types are the
SGI numbering of the public NetBSD header (0 exception block, 1 SPB, 3 free memory). Memory above the first 128 MiB, and the second window, never
become descriptors in this routine. Unknown whether another path adds them.

## ARC system parameter block and call table (established)

`0xbfc285f8` skips everything when the ROM word at `0xbfc42e20` is 0 (it holds 1). It copies 136 bytes (34 slots) from `0xbfc53340` to
`0xa0001800` (the firmware vector, length `0x88`) and 40 bytes (10 slots) from `0xbfc533c8` to `0xa0001c00` (the private vector). The block at `0xa0001000`
(`0xbfc28644`): `+0` signature `0x53435241`; `+4` length `0x48`; `+8` version `1`; `+10` revision `10`; `+0xc` restart block 0; `+0x10` debug block 0;
`+0x14` general-exception vector `0xbfc06ab0`; `+0x18` UTLB-miss vector `0xbfc06b84`; `+0x1c` firmware vector length `0x88`; `+0x20` firmware vector
`0xa0001800`; `+0x24` private vector length `0x28`; `+0x28` private vector `0xa0001c00`; `+0x2c` adapter count 0.

The 34 firmware slots (numbers and names from the public ARC layout; only the routines for Load, Invoke, Execute and GetMemoryDescriptor were read, the rest are named by slot order): Load `0xbfc28714`,
Invoke `0xbfc28868`, Execute `0xbfc28ba4`; Halt, PowerDown, Restart, Reboot and EnterInteractiveMode are the stubs `0xbfc005c8`..`0xbfc005e8` (the first
four set `s0` to 1 to 4 and jump to `0xbfc0065c`; the fifth tests whether the caller is inside the ROM and the `0xfeeddead` marker is set); slot 8
(ReturnFromMain) is 0; GetPeer to GetComponent `0xbfc267e8`, `0xbfc267f4`, `0xbfc2681c`, `0xbfc26828`, `0xbfc2687c`, `0xbfc26b60`, `0xbfc2bf88`;
SaveConfiguration `0xbfc26c94`; GetSystemId `0xbfc0a6d4`; GetMemoryDescriptor `0xbfc0ac30`; slot 19 (Signal) 0; GetTime `0xbfc0a5fc`,
GetRelativeTime `0xbfc31d20`, GetDirectoryEntry `0xbfc0a530`, Open `0xbfc09a70`, Close `0xbfc0a384`, Read `0xbfc09ee0`, GetReadStatus `0xbfc0a6e0`,
Write `0xbfc0a1f8`, Seek `0xbfc0a464`, Mount `0xbfc0a7b4`, GetEnvironmentVariable `0xbfc0a88c`, SetEnvironmentVariable `0xbfc0a86c`,
GetFileInformation `0xbfc0a8ac`, SetFileInformation `0xbfc0a950`. There is no FlushAllCaches slot and no TestUnicodeCharacter or
GetDisplayStatus slot. The slot names beyond Load, Invoke, Execute and GetMemoryDescriptor are inferred from slot order and the opcodes the
routines build (`Open` is called by the console opener, `Read`/`Write` by the monitor). The vector is built into RAM, so a client sees RAM pointers.
Private vector (10 entries, names unknown): `0xbfc06428`, `0xbfc09910`, `0xbfc287f4`, `0xbfc28b80`, `0xbfc28c8c`, `0xbfc29e04`, `0xbfc29ea8`,
`0xbfc0e544`, `0xbfc31d08`, `0xbfc285f0` (returns 1).

## Environment and NVRAM (established unless marked)

**Store.** A 256-byte serial EEPROM on the HPC1 auxiliary byte at `0xbfb801bf` (pointer constant at `0xbfc53b00`), the register the NetBSD header names
`HPC1_AUX_REGS` (bit `0x1` console LED / PRE, `0x2` chip select, `0x4` clock, `0x8` data in to chip, `0x10` data out of the chip). It is read and
written as 16-bit words, high byte first (`0xbfc2acac`), with the 3-bit-opcode microwire commands (`0xc000` read, `0x9800` enable-write, `0xa000` write, with
the word number shifted by 5). The 128 words are cached in RAM at `0xa8745270` (valid flag `0xa8745370`). Bit 0 of the register is preserved around every access.

**Layout.** Byte 0 is a checksum and byte 1 is the revision, required to be `6` (`0xbfc2b0b8`..`c0`). The checksum (`0xbfc2a6d0`) starts at `0xa5`; word 0
contributes only its low byte (revision), every other word its high XOR low byte; after each word the accumulator is rotated left by one bit. The
check `0xbfc2b044` tries it twice before declaring the store invalid. A legacy layout (checksum in byte 49, 64 words, word 24 high byte only) is
recognised by `0xbfc2b4b4` and converted by `0xbfc2b530`, which copies old-offset variables (`netaddr`, `dbaud`, `rbaud`, `diskless`, `pagecolor`,
`nogfxkbd`, `passwd_key`, `volume`, `bootmode`, `console`) to the new offsets.

**Records** (44 bytes at `0xbfc45760`: name 28 bytes, default pointer `+0x20`, NVRAM byte offset `+0x24`, length `+0x28`; 25 records, terminated by a zero
length): `SystemPartition`@4/48, `OSLoadPartition`@0x88/48, `OSLoader`@0x34/18, `OSLoadFilename`@0x46/28, `OSLoadOptions`@0x62/12, `AutoLoad`@0xb8/1
(default `Yes`), `TimeZone`@0x80/8 (`PST8PDT`), `console`@2/2 (`g`), `diagmode`@0xb9/2, `diskless`@0x79/1 (`0`), `nogfxkbd`@0xbf/1, `keybd`@0xc0/5,
`lang`@0xc5/6, `scsiretries`@0xed/1, `scsihostid`@0xf1/1, `dbaud`@0x74/5 (`9600`), `rbaud`@0xf4/1, `pagecolor`@0x6e/6, `volume`@0xee/3 (`128`),
`sgilogo`@0xf2/1 (`y`), `nogui`@0xf3/1, `netaddr`@0xbb/4 (`192.0.2.1` default string, stored as 4 bytes), `eaddr`@0xfa/6, `passwd_key`@0xcb/17,
`netpasswd_key`@0xdc/17. The layout differs from the Indigo2 one on the same names (`AutoLoad` here at `0xb8`, there `0xb2`), so the IP22 page's table does not carry over.

The variable-setting wrapper and the RAM environment are the shape of the Indigo2 page's; the check against that page was not repeated here.

## Console (established)

The console opener (`0xbfc06100`..) reads `ConsoleIn` and `ConsoleOut`; each must open (mode 0, mode 1) and the first handle must be 0 and the second 1. On
failure it rebuilds both from the `console` variable (`0xbfc062d0`): when `console` starts with `d` both are `serial(0)`; otherwise `ConsoleOut=video()` and `ConsoleIn=keyboard()`
(strings at `0xbfc44d1c`, `0xbfc44d28`, `0xbfc44d40`). A failed keyboard open prints "Cannot connect to keyboard -- check the cable.", a second failure
falls back to `d` ("Cannot open any console!" if even that fails, `0xbfc062a0`). The serial speed variables are `dbaud` and `rbaud`.

## Configuration tree (established for the three records read)

Root `SGI-IP20` (template `0xbfc451d0`, 9-byte identifier), processor `MIPS-R4000` (template `0xbfc45228`) with `MIPS-R4000FPC` (`0xbfc45240`), cache
nodes from the template at `0xbfc4525c` (used three times, primary I, primary D and secondary; `0xbfc07cac`..`07e1c`). Graphics boards found by string:
GR2 family ("SGI-GR2", "-Elan", "-XS24"), LG1 ("SGI-LG1", "LG1MC"), and `GR1MODE`; Ethernet `ec0` (SEEQ), SCSI `WD33C93`, audio "HAL1". The
sibling order and the remaining types were not walked; unknown.

## Boot flow (established)

After the step sequence above, `0xbfc015c0` tests the result of `0xbfc02fa0` (diagnostics). If they failed it prints "Diagnostics failed. [Press any key to
continue.]" (`0xbfc42c64`), waits for a key and enters the monitor (`0xbfc01c50`). Otherwise it reads `diagmode`; a value starting with `M` runs the manufacturing
autoboot (`0xbfc016a4`, below), and anything else calls `0xbfc09960`: if `AutoLoad` starts with `y` or `Y` it prints "To perform system maintenance
instead, press <Esc>" and calls the loader `0xbfc38530(5, 0, ...)`; if that returns it prints "Unable to boot; press any key to continue:". Every
path ends in the EnterInteractiveMode stub `0xbfc005e8`. The loader builds its path from `SystemPartition`, `OSLoader`, `OSLoadPartition` and
`OSLoadFilename`; the string forms were not traced past the name table.

## Default boot variables from a disk volume header (established unless marked)

A routine at `0xbfc06900` (one caller, `0xbfc05fbc`, in the start-up function `0xbfc05ed0` after the three driver initialisers) walks the configuration
tree to a disk-class child, opens it, obtains its volume header and checks the SGI disk-label magic `0x0be5a941` (at `0xbfc06970`). `SystemPartition`,
`OSLoadPartition`, `OSLoader` and `OSLoadFilename` are each set only where the variable is not set at all: the lookup helper returns null for an absent
variable, and a non-null result skips the assignment. Whether a variable stored with an empty value counts as set is not traced (inferred: it does, since the
lookup finds it). `SystemPartition` becomes `<disk path>partition(N)` where N is the index of the first of the 16 partition entries (label offset 312, 12 bytes
each) with a non-zero block count and type 0; if no entry matches it is left unset. `OSLoadPartition` uses the label's root-partition field, `OSLoader`
becomes `sash`, and `OSLoadFilename` is the label's boot-file field. The field meanings are from the public Linux `sgi.c` partition parser, so which field is
which is inferred; the call sequence is established. The routine opens the disk and never closes it (no call to the Close slot's routine in its body).

## Commands (established)

Command table at `0xbfc42e24`, three words per entry (name, handler, help text), 22 entries followed by a null: `auto` `0xbfc388e0`, `boot` `0xbfc37080`, `.checksum` `0xbfc389a0`,
`.dump` `0xbfc0d0e0`, `exit` `0xbfc38a70`, `.fill` `0xbfc0dab0`, `.g` `0xbfc0dcd0`, `.go` `0xbfc38aa0` (calls a built-in Invoke at `0xbfc38bc4`, which bypasses the opposite-endian check), `help` and `.?` `0xbfc390c4`, `init` `0xbfc00774`, `hinv`
`0xbfc39330`, `ls` `0xbfc39ec0`, `passwd` `0xbfc0def0`, `printenv` `0xbfc3a414`, `.p` `0xbfc0dde0`, `resetenv` `0xbfc097d8`, `resetpw` `0xbfc0e004`, `setenv`
`0xbfc3a1f0`, `single` `0xbfc3a500`, `unsetenv` `0xbfc3a38c`, `version` `0xbfc01e9c`. Names starting with `.` are the table's hidden commands (the help text for them is
`checksum:`, `dump:`, and so on). The manufacturing autoboot list is `ide.IP20`, `bootp()ide.IP20`, `sashIP20`, `bootp()sashIP20`, `unix.IP20`, `bootp()unix.IP20`
(strings at `0xbfc42cb0`..), then "Mfg auto boot failed." There is **no little-endian**, `e2endian` or byte-order command in the table.

## Device map the PROM touches

Only offsets whose use was read are listed.

| Address | Block | Offsets read or written here |
|---|---|---|
| `0xbfa00000` | MC | `+0x04` CPUCTRL0 (reset whole write; low nibble `2`; bit `0x400` pulsed `0xbfc03674`/`0xbfc0f5ec`; bit `0x200` whole-register store then spin at `0xbfc07ed8`; bit `0x04000000` and `0x10e0` at `0xbfc07950`), `+0x0c` CPUCTRL1 (`0x1016`, single store), `+0x30` (little-endian view of the EEPROM register), `+0xc4`/`+0xcc` bank words, `+0xd4`, `+0xdc`, `+0xec`, `+0xfc`, `+0x1004` RPSS counter (not the refresh counter, which is `+0x4c` and never read), `+0x2004`..`+0x204c` DMA |
| `0xbfb80000` | HPC1 | `+0xc0` endian register (`+0xc3` byte), `+0x1bc`/`+0x1bf` auxiliary EEPROM and LED byte, `+0xe00` (NetBSD's battery-backed RAM block, code at `0xbfc2c750`..); many more offsets from `+0x00` to `+0x4ff0` are used (SCSI, Ethernet, serial, audio) and were not decoded |
| `0xbfbd0000` | board id | word read at `0xbfc07c3c`; bits `0x7000` inverted and shifted down (`0xbfc07c44`), a 3-bit board field (meaning unknown) |

Graphics, audio and serial accesses (`0xbfbe0000`, `0xbfb847e8`, `0xbfb84fe8`, `0xbfb80d03`..`0xbfb80d37`) were seen but not read. Unknown.

## 4.0.5G differences

Second image read: `SGI Version 4.0.5G Rev B IP20,  Nov 10, 1992`, part 070-8116-005, 524288 bytes, sha256
`ae35c0971b594c9f028f79e2fd97bf45fbf170697b334d2ca8a4f46349d939bd` (listed in [prom-images.md](../../references/prom-images.md)). Method as above: the
whole image disassembled with the MIPS objdump, then compared with 4.0.5D by function, string and constant. It is a big-endian image, not a pair-swapped
dump: the first word is `j 0xbfc003c0` and the next two vectors are `j 0xbfc0074c`, as in 4.0.5D, and the image holds 1102 `jr ra` against 1059 in 4.0.5D.
Code after the first few hundred bytes moves (the image grows by graphics test code), so the 4.0.5G addresses below are not the 4.0.5D ones; where a 4.0.5D
address is meant it is named as such.

**Answer first.** None of the byte-order or Windows NT machinery changes. Every item in the list below is the same code or data, only relocated. What is
new is an unrelated block of graphics diagnostics, a 35th firmware-vector slot, two 256 MiB clamps in the memory test and memory clear, and one added
call at the end of `resetenv`. Graded established unless marked.

### Byte order and the NT path: unchanged, relocated

- **Reset path.** The reset routine at `0xbfc003c0` is instruction-for-instruction the 4.0.5D one (the reset routine proper, `0xbfc003c0` to `0xbfc00520`, differs
  only in the target of the flip call; the next step's `s8` constant, just past it, is the only other change). Status `0x00410000`, Config written with 3 and read back, the Config bit 15 test
  and the single flip call at `0xbfc003f4`, the HPC1 word at `0xbfb800c0` cleared when its bit 0 is set, MC `+0xec` and `+0xfc` zeroed, CPUCTRL0
  whole-register write of `0x3c002014 | ((line/8 + 4) << 20)`, CPUCTRL1 `0x1016` (still the only store to MC `+0x0c` in the image), `+0xd4` `0x11453433`,
  `+0xdc` `0x34332`, the 625-tick refresh wait. The flip routine itself (now `0xbfc01390`, 4.0.5D `0xbfc01320`) is identical over its whole length: EEPROM
  word 0 read, XOR `0x8400`, write back, store `0x10000` to MC `+0`, via MC `+0x30`.
- **In-memory byte-order probe.** Now at `0xbfc0b9e0` (4.0.5D `0xbfc08e00`), body unchanged: store `0x11223344`, read the low byte, set the RAM flag when it is
  `0x44`; guarded store of zero to the HPC1 byte `0xbfb800c3` through the same helper (now `0xbfc30360`, identical); store took, then OR `0x1f` for a
  little-endian CPU or AND `0xe0` otherwise; store faulted, then set the Ethernet byte-swap word. Two callers as before (`0xbfc01658`, `0xbfc0a5c4`). The RAM
  flag moved from `0xa8741070` to `0xa87410b0` and the Ethernet word from `0xa8740da0` to `0xa8740de0`; the flag still has one store, in this routine.
- **NT default table.** Same five non-null entries (`SystemPartition`, `OSLoadPartition`, `OSLoader`, `OSLoadFilename`, `scsihostid` = `6`) with the
  same strings, now at `0xbfc49630`. The same readers test the flag first (environment initialiser both passes, `resetenv`, legacy migration). The flag is
  still set only by the probe. One real difference: the 24-word table used to be followed directly by the string `scsi()...`, so the
  index-24 reads for `netpasswd_key` (see the table-length note above) fetched `0x73637369`. In 4.0.5G a zero word sits between the table and the string, so
  the same read returns null, the code takes its "entry is null, use the record's own default" branch, and the over-read is harmless. Established as arithmetic
  and from the null test in the code; it is a layout accident, not a deliberate fix (inferred).
- **Environment records.** Same 25 records, names, offsets and lengths. One default differs: `volume` is now `80`, was `128`.
- **Loader.** Load, the header reader, Execute and Invoke are identical in structure over their whole range (only RAM-flag addresses and the vector
  length below differ). The accepted magics are the same six, and the "opposite endian" refusal in Execute still tests the loaded-little-endian flag, not
  the CPU's byte order. `.go` and its built-in Invoke are unchanged. The command table has the same 22 entries and no byte-order command.
- **"Setting endianness."** Still in the progress-string block (now `0xbfc45cd0`), still not referenced by any address pair or data word; none of the seven
  progress strings is. Unchanged.
- **New CPUCTRL0 writer, no endian bit.** A new routine at `0xbfc07cd8` reads CPUCTRL0, ORs `0x2`, sets (argument non-zero) or clears
  ESNOOP `0x4000`, clears `0x40000`, and prints each step. It also writes MC `+0x16c` = `0x2000400d` and zeroes `+0x154` and `+0x15c`. One of its
  messages reads "set CPUCTRL0 = %x (Big Endian)" and is printed right after the `0x40000` clear. `0x40000` is the little-endian select (MC specification
  section 5.1, `LITTLE`, bit 18; NetBSD `IMC_CPUCTRL0_LITTLE`), so clearing it and printing "Big Endian" agrees. Established
  for the code, the string and the bit meaning (the Linux `mc.h` names bit 18 a warm reset; the specification and NetBSD, ranked above it for this register, say otherwise). It is called
  only from the new DMA test code below (inferred from the call graph: one caller, `0xbfc079b0`, itself reached only from the graphics tests). The
  4.0.5D statement that no routine writes the little-endian select (`0x40000`) therefore no longer holds for 4.0.5G, which clears it (it never sets it).

### Memory: placement and descriptors unchanged, two clamps added

- **Probe and placement** (`0xbfc00a00` onwards): identical to 4.0.5D over its whole length except the memory-clear tail below. Banks still start at
  physical `0x08000000`, largest first, skipping `0x18000000` to `0x20000000`; the 128 MiB bank maximum is the same field.
- **Descriptors.** The builder (`0xbfc0adcc` to `0xbfc0ae2c`, 4.0.5D `0xbfc081fc`; the minimum is taken through `0xbfc38fb4`) is identical: free memory type 3 from `0x08002000`,
  `min(total, 0x08000000)` bytes (the 128 MiB cap) minus two pages, plus pages 0 and 1 retyped to exception block and system parameter block. Memory above
  the first 128 MiB still never becomes a descriptor here.
- **Memory-clear DMA.** The tail of the sizing routine (`0xbfc00b6c`..`0xbfc00c30`) used to run one MC DMA over the whole total from physical `0x08000000`.
  It now limits the first run to `0x10000000` bytes (256 MiB, the whole first window) and, if the total is larger, runs a second one for the remainder
  starting at `0x20000000`, which is the second window. In 4.0.5D a total above 256 MiB made the single run cross the hole at `0x18000000`. Established as
  code; that this is why the split exists is inferred.
- **Address test.** The write-then-verify loop (4.0.5G `0xbfc02fa0`) now clamps its size argument to `0x10000000`. Inferred: same reason. Memory at
  `0x20000000` and above is therefore outside that test.

### Other changes

- **New graphics diagnostics.** Several KiB of new code and strings: a graphics-presence stage that now dispatches on a board class
  to two new routines (`0xbfc05f88`, `0xbfc07130`), with GR2-family tests ("GR2: Dac test", "VC1 test", "XMAP test", "CPU to bitplanes DMA test"), power-on
  failure messages for the Bt479 DAC, REX and VC1, "GE7 not responding", "unknown GE configuration", " missing Z" and " missing bitplanes", a VDMA page-table
  helper ("set_dmapte", "VDMA uTLB miss", "mk_dmada") and the DMA setup and go helpers named by their own messages ("basic_DMA_setup", "dma_go"). The
  helper `0xbfc07cd8` above is the one that writes CPUCTRL0. Established that the code exists and what each string says; what a board must answer to pass is not read.
- **Removed text.** " with Z-buffer" and "Video Backend not installed." no longer appear. The Ethernet collision message becomes "ec0: 16 xmit collisions" and the
  driver gains a "Starting receive DMA in eput()" trace. New disk-side messages: "Can't read volume header" and an `ENOSPC` diagnostic. Which routine owns each is
  found by address pair only.
- **Boot variables from a volume header: unchanged, one new call.** The routine is not new; see [its own section](#default-boot-variables-from-a-disk-volume-header-established-unless-marked).
  It is the same 108 instructions at `0xbfc094b8` (4.0.5D `0xbfc06900`; only address constants differ). Callers: `0xbfc08b6c`, in the start-up function
  `0xbfc08a80` (4.0.5D `0xbfc05ed0`, which called it at `0xbfc05fbc`) after the three driver initialisers, and, new in 4.0.5G, `0xbfc0c4c0` at the end of
  `resetenv` (which grows from 78 to 80 instructions). The environment initialiser at `0xbfc0baa0` does not call it. Established. An earlier revision of this
  section called the routine new and placed its call in the environment initialiser; both were wrong.
- **ARC firmware vector.** Its length is now `0x8c` (35 slots, was `0x88`, 34). The new last slot (34), `0xbfc0a0e4`, loads one size word (`0xa87c871c`, stored at `0xbfc0a1e0`) and does a
  range flush from `0x88000000`, a single value rather than a table, so by slot order and body it is FlushAllCaches (inferred). Load, Invoke and Execute, the system parameter block fields and the
  ten private-vector slots are otherwise unchanged. Slots 35 and 36 (TestUnicodeCharacter, GetDisplayStatus) are still absent.
- **Unchanged outright.** NVRAM layout, checksum and the guarded-store helper, the 25-record table apart from `volume`, the 22 commands, the console opener
  and the start-up call order in the main routine (checked by function diff; the compare ignores address constants, so a changed call target would not show). Not diffed function by function: the Ethernet, SCSI and serial drivers and the
  monitor commands; they were compared only by string and by the addresses they touch, so smaller changes there are unknown.

What would settle the open parts: a comparison against a third IP20 revision, the R4000 manual for the CPUCTRL0 label, or a run of this image.

## Unknowns and routes that would settle them

See [questions/ip20-prom-software.md](../../questions/ip20-prom-software.md).
