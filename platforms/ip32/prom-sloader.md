# O2 PROM first-stage loader (`sloader`): reset sequence, re-entry, segment finder and serial recovery loader

This page records what the first segment of the O2 (IP32) system PROM does, in the order it does it, read from the shipped flash
images with a MIPS disassembler. The segment layout, the environment, the firmware and the ARCS tables are on
[prom-software.md](prom-software.md); memory sizing and the later power-on code are on [prom-memory.md](prom-memory.md) and
[prom-post1.md](prom-post1.md); the CPU-family tests are surveyed for all 18 images in [prom-r5000.md](prom-r5000.md). Nothing here
is taken from source, from another emulator or from a sibling board.

Images. PROM 4.18 (22 Oct 2002, IRIX 6.5.30 media, image sha256 `11230c35…`): `sloader` segment sha256
`3c8276ac1c5e0ebf4989bdcf4fde341d2bc9e202b33cba0816fc7e0547408c90`. PROM 4.8 (9 Apr 1998, IRIX 6.5 base media, image sha256
`820585be…`): `sloader` segment sha256 `8deb3f0a05e7e268011002a0997dda8a17167b1dbcf07b6b9af61d4c678a5d26`. Both segments are `0x4000`
bytes at flash `0xbfc00000`. Addresses are flash addresses. Everything is 4.18 unless a section says 4.8; the last section lists the
differences. The other sixteen catalogued images were not read for this page.

Grades. **Established**: read in the instructions, whole routine. **Inferred**: what a register, bit or value means, or why the code
does it. **Unknown**: not settled. A model run of the segment is model behaviour, not hardware evidence, and carries no grade.

## Segment

`SHDR` header (`+0x08` magic, `+0x0c` length `0x4000`, `+0x10` name length 7, `+0x11` version length 3, `+0x12` type byte 1, `+0x14`
name `sloader`, `+0x34` version `1.0`, `+0x3c` balance word; the last word of the segment balances the body, both sums verified
for 4.8 and 4.18). The first word branches to `0xbfc00048`, which branches to the reset code at `0xbfc003a8`. The segment ends
with the data its code reads: the segment names `post1` (`0x1de0`) and `firmware` (`0x1de8`), the receiver's state table (`0x1df4`
to `0x1e3c`), the strings `"\n\rSL-"` and `"-8E"`, the serial rate table (`0x1e50`), the flash window descriptor (`0x1e70`) and
the table of UART A register addresses (`0x1e8c`). The reset block, the vectors, the cache routines and the five ARCS routines
are hand-written assembly; the rest is compiler output.

## Addresses other code depends on (established)

| Address | What |
|---|---|
| `0xbfc00000` | reset vector |
| `0xbfc00100` | re-entry: reason code in `a0`, the caller's target address in `t9` |
| `0xbfc00200`, `0x280`, `0x300`, `0x380` | boot-exception vectors (TLB refill, XTLB refill, cache error, general). With `$30` zero: read Status, Cause, CacheErr and EPC into `t0` to `t3` (`0xbfc00390`) and spin; otherwise `jr $30` with `a0` = 0, 1, 2, 3 |
| `0xbfc015f0`, `0x161c`, `0x1648`, `0x1674`, `0x16a0` | five routines the firmware stores into its ARCS firmware vector, each calling `0xbfc00100` with `a1` = 0, `t9` = `0xbfc00100` and `a0` = 2, 3, 4, 5, 6 in that order |

The firmware patcher at `0x81000530` ([prom-software.md](prom-software.md), "ARCS vectors") builds the five addresses with
`lui`/`ori` pairs at `0x81000538` to `0x8100055c` and stores them into its firmware vector at `0x81000560` to `0x81000574`. Vector offset `0x1c` (EnterInteractiveMode) gets `0xbfc015f0` and
reason 2; `0x0c` (Halt) gets `0xbfc0161c` and reason 3; `0x10` (PowerDown) `0xbfc01648`, reason 4; `0x14` (Restart)
`0xbfc01674`, reason 5; `0x18` (Reboot) `0xbfc016a0`, reason 6. The offsets and addresses are read from the stores; the
operation names come from the ARCS vector order and are **inferred** here (the order is not re-read from a public header
in this pass).

The firmware also calls into the segment itself: the routine at `0x8100033c` calls `0xbfc00100` with reason 7 (`jalr` at
`0x81000350`), and the routine at `0x81000820` builds `0xbfc00000` (`lui` only) and calls it with reason 7 (`jalr` at
`0x81000830`), so that call enters the reset vector, not the re-entry address (established). Every call enters with the
firmware's own Status (BEV clear), and the reset vector clears `a0`, so what the second call turns into is the reason-0 path
below. A word-by-word scan of `post1` and the firmware for `jal`/`j` targets, for `lui`/`ori`/`addiu` pairs and for any data
word in `0xbfc00000` to `0xbfc03fff` finds nothing else that names an address in this segment; the flash window descriptor
`{0xbfc00000, 0xbfc80000, 0x100, 0x80000}` appears twice in the firmware data (`0x81054f58` is the base word of the first copy),
followed there by the firmware's own routine pointers, not the loader's. `post1` holds no reference at all.

## Cold reset (established; R10000 order)

1. Read the 64-bit CRIME control register `0x14000008`. Take the warm path when Status bits 20:19 are both set (SR and NMI in the
   R10000 Status layout, naming not re-read here), or when the register's bits 13:12 equal 3. Bits 13:12 are the two `SysADC`
   check controls in [devices/crime/README.md](../../devices/crime/README.md); that page records that the kernel's reset code sets
   them to 3 and that this test reads them.
2. Zero all 31 general registers. Set Status to `0x24000000` (CU1, FR), write `mtc1 $zero` to each of `$f0` to `$f31` (the low
   word of each; the upper halves are not written), zero FCSR (twice), and put the old Status back.
3. Store the low 32 bits of `$t9` (zero after a cold reset) one byte at a time, low byte first, to the clock chip's battery RAM
   bytes `0x37` to `0x3e` through the MACE ISA window (`0x1f3a0007 + 0x100 * n`). The code shifts with `srl`, a 32-bit shift, so
   bytes `0x3b` to `0x3e` are always zero.
4. Clear bits 5:4 of the 64-bit ISA miscellaneous register `0x1f310008` (the two LED enables, active low, in
   [devices/mace/README.md](../../devices/mace/README.md): both lamps on).
5. If Status.BEV is set (power-on and soft resets): read battery byte `0x3f` as a signed byte, write it back plus one, and if
   Status bit 20 is clear write LLAddr := 0 (the start reason 0). If bit 20 is set the byte is read again unsigned and the code
   goes on with the reason the registers hold, which is 0 (the two `addiu $a0` instructions in that path at `0xbfc00728` and
   `0xbfc00734` are never reached). If BEV is clear (re-entry from the firmware): Status := `0x400000`; reasons 2 to 7 go on,
   reason 1 enters the blink loop that writes `0x400`, and reason 0 or any other value the one that writes `0x800`.
6. Status := `0x34410080` (CU0, CU1, FR, DE, BEV, KX); Config bits 2:0 := 3 (K0 cached) with the other bits as read;
   Cause, PageMask, WatchLo and WatchHi := 0.
7. Write 6 to each UART's FIFO control register (`0x1f390207`, `0x1f398207`: clears both FIFOs, FIFO disabled). Write `0x400` to
   the four serial DMA control doublewords `0x1f318000`, `0x1f318020`, `0x1f31c000`, `0x1f31c020`. Write 1 to the ISA ring base
   register `0x1f310000`, wait 256 passes of a two-instruction loop, write 0. Bit 9 of the serial controls is the DMA enable and
   bit 0 of the ring register the reset of the external controller (MACE page, specification bits); that this sequence stops
   serial DMA and pulses the Super I/O reset is **inferred**. Bit 10 of the serial controls is the channel reset and the
   value `0x400` is its reset value (specification, [mace_serial_dma](../../devices/mace_serial_dma/mace-serial-dma.md#channel-control)),
   so the write returns each channel to its reset state.
8. Initialise the caches and TLB (below), then the stack in cache (below), then call the loader main (below) with `a0` = the start
   reason and `a1` = battery byte `0x3f` read as a signed byte. When it returns the code branches back to `0xbfc00000`; the
   loader main does not return in practice (see "Loader main").

## Re-entry (established)

`0xbfc00100`: LLAddr := `a0`; store `a0` as a doubleword at CRIME `0x14000270`; store zero at CRIME `0x14000200`; then run the
reset sequence from step 3 with `t9` as the caller left it, so battery bytes `0x37` to `0x3e` record the caller's `t9`:
`00 01 c0 bf 00 00 00 00` when called through the five routines. The CRIME page names `0x200` the memory control word
(established there) and `0x270` the ECC replacement check bits (inferred there). Why the reason is stored at `0x270`, and what
reads it, is **unknown**: no reader was found in the firmware or the kernel objects the CRIME page covers.

## Warm path (established, instruction reading only)

First pass (LLAddr not `0x7d83`): LLAddr := `0x7d83`; store ErrorEPC at `0x8000040c` and Status at `0x80000404`; Status :=
`0x34410080`. Every pass: read the 64-bit CRIME timer `0x14000038`, add `0x07f28008` (133,333,000) and poll the timer until it
passes the sum. The CRIME page puts the timer at about 66.67 MHz (15 ns per tick; the PROM's own delay routine uses 66 ticks per
microsecond), so the wait is about two seconds, and `0x07f28008` is exactly two seconds of the 66,666,500 Hz clock the public
Linux driver names (**inferred**; the arithmetic is exact, the intent is not stated). Then, if the word at `0x80000400` equals
`0x58464552` (ASCII `XFER`), jump to the address in the word at `0x80000408`; otherwise enter the fast blink loop. What writes
`XFER` is **unknown** (question in [ip32-prom-software.md](../../questions/ip32-prom-software.md)); an NT start-up that overwrites
the word at `0x400` is a possible route and is not read here.

## Blink loops (established; the purpose is inferred)

Two endless loops: one stores `0x400`, the other `0x800`, to the CRIME control register `0x14000008`, then toggles bits 5:4
of ISA miscellaneous (`xori 0x30`) and waits. Those are the same two stores the CRIME page records as `crm_softreset` (bit 10)
and `crm_hardreset` (bit 11), each followed by a loop that never returns in the kernel; here the loop goes on and toggles. The
wait loads `0x80000` into a register, shifts it left 32, then loops on `bgtz` with an `addi $a2, $a2, -1` in the delay slot.
`addi` is a 32-bit operation on the low word, which is zero, so the first pass makes the register `-1` and the loop ends after
one pass. Both patterns therefore toggle as fast as the loop runs (**inferred**; not run on hardware). Whether the CRIME store
resets a real machine, which would end the blink at the first store, is **unknown**: the specification marks bit 10 not used in
CRIME 1.5 and the loop's existence suggests the store does not stop it. Reason 1 selects the `0x400` loop; reason 0, a warm start
without `XFER` and any unlisted reason select the `0x800` loop. The post1 memory failures use a different loop (see
[prom-post1.md](prom-post1.md)).

## Cache and TLB initialisation (established; R10000 read, R5000, RM52xx and RM7000 branches read and run under an emulator)

The routine at `0xbfc019b0` runs itself from its uncached alias (`0xa0000000 | 0xbfc019c8`). `post1` carries a copy that is
word for word the same except for the address of that alias jump (`0xbfc06740`). All paths write PageMask := 0 and TagHi := 0
first and select by PRId bits 15:8: `0x23` and `0x28` the R5000 and RM52xx path, `0x27` the RM7000 path, any other value the R10000
path. [prom-r5000.md](prom-r5000.md) holds the rest of the R5000 route and the per-version tests.

The R5000, RM52xx and RM7000 branches of both the 4.18 and the 4.8 loader were read, and run under an instruction-level emulator against the stock code; never run on a QEMU model or hardware.

- **R10000 path.** TLB entries 63 down to 1 (index 0 is not written): entry `i` gets EntryHi = `0xffffffffa0000000` | (`0x10000000`
  minus `0x2000` per step from entry 63), and EntryLo0 = EntryLo1 = (that address `>> 12`) `<< 6` | `0x11` (global, not valid,
  uncached), written with `tlbwi`. Then zero TagHi, TagLo and the ECC register and run `cache 8` (index store tag, primary
  instruction) over 256 lines of 64 bytes, byte offsets `+0` and `+1` (both ways); the same zeroing and `cache 9` (index store
  tag, primary data) over 512 lines of 32 bytes, both ways. The secondary size comes from Config bits 18:16 as `0x80000 << n`; a
  value of 6 or more spins in a one-instruction loop. Then `cache 0xb` (index store tag, secondary) over the first half of the
  secondary cache in 64-byte steps from the top down to 0, both ways. The code means to test Config bit 13 for a 128-byte line,
  but it tests the size it has just computed, which never has bit 13 set, so the step is always 64. Then, with the three
  registers zeroed again, `cache 0x1d` and `cache 0x1c` over the first `0x4000` bytes in steps of 4, and `cache 0x1f` over the
  first half of the secondary cache in steps of 16, each at `+0` and `+1`. The operation names of `0x1c`, `0x1d` and `0x1f` are
  not decoded here. For a secondary cache of `S` bytes the sequence is `17,920 + 5S/64` `cache` instructions (58,880 for 512 KiB),
  plus the stack-in-cache routine's 66.
- **R5000 and RM52xx path.** 47 TLB entries (47 down to 1) in the cached half (EntryHi base `0xffffffff80000000`, same EntryLo
  formula); Config.SE (bit 12) cleared; `cache 0` (index invalidate, primary instruction) over `0x1000 << Config[11:9]` bytes in
  32-byte steps from the top down, then `cache 9` over the data cache (`0x1000 << Config[8:6]`) with TagLo = (`0x10000000` + offset)
  `>> 12 << 8`.
- **RM7000 path** (4.14 and later): as the R5000 path with Config bits 12 and 3 cleared and the data-cache tag written to TagHi.

## The stack in cache (established)

4 KiB at `0x80000000` is made to behave as RAM before any DRAM is usable, then filled. R5000 and RM52xx: TagHi := 0, and for
each 32-byte line `TagLo := 0xc0` then `cache 9`; the loop runs from `0x80000000` through `0x80001000` inclusive, 129 lines.
RM7000: the same with TagHi written each line (zero). R10000: the line size is 64, or 128 if Config bit 13 is set; for each
line from `0x80000000` through `0x80001000` (the loop runs once past the top) `TagLo := 0xc00 | (address & 0x3000) >> 5` and
`cache 0xb`, so every line below `0x80001000` gets `0xc00` and the line at `0x80001000` gets `0xc80`; then TagHi := `0x40000000`,
TagLo := `0xc8` and one `cache 9` at `0x80000000` (the loop that looks as if it should cover the whole area exits after one
pass, because its test is inverted). The area is then filled with doublewords from `0x80000ff8` down to `0x80000008`, each
holding the 64-bit complement of its own address. The stack pointer is `0x80001000`, and the loader main drops it by `0x20`
(then `post1` runs on it). What the tag values mean (valid and dirty exclusive state, a way choice) is **inferred**.

## Loader main (established)

1. Find `post1`: the first segment of that name whose body sum is good (finder below, `0xbfc01750`).
2. Find `firmware`: the first segment of that name, without a body sum (`0xbfc016d0`).
3. Clear bits 5:4 of ISA miscellaneous as two 32-bit accesses: read the high word (`0x1f310008`), read the low word
   (`0x1f31000c`), write the high word back unchanged, write the low word with bits 5:4 cleared.
4. If both segments were found, call `post1` through its segment base (whose first word skips the header) with `a0` = the start
   reason, `a1` = the `firmware` segment address and `a2` = the battery byte. A return of zero goes straight to the fallback. Any
   other return clears the lamps again first, then goes to the fallback. If either segment is missing the lamps are cleared and the
   fallback runs. The fallback (the serial recovery loader below) is called again each time it returns, so the loader never
   returns to the reset code.

## Segment finder (established)

The window is `{base 0xbfc00000, end 0xbfc80000, step 0x100}`. A header at `a` is valid when `a` is a multiple of the step, the
word at `+8` is `SHDR`, the length at `+0xc` is a multiple of 4, and the sixteen header words sum to zero. The segment after the
one at `a` is the first valid header at or after `a + length` rounded up to the step (an invalid header is skipped in steps of
`0x100`); a valid header with a zero name length ends the list, and running off the window ends it. A name matches when the name
length byte at `+0x10` equals the string length and the bytes at `+0x14` equal the string. The body sum covers the words from
`+0x40` up to the length rounded up to a word and must be zero; a length under `0x40` makes the sum loop run until the address
wraps. On the held 4.18 and 4.8 images the finder returns the segments at `0x4400` (`post1`) and `0x9200` (`firmware`). Answers
to other flash layouts were recorded by instruction-level runs only and are not graded here.

## Serial recovery loader (established)

The fallback the loader main runs when `post1` or `firmware` is missing, or `post1` returns. It uses UART A only (registers one
byte each at `0x1f390007 + 0x100 * n`: data/divisor low `n` 0, interrupt enable/divisor high 1, FIFO control 2, line control 3,
modem control 4, line status 5). Each pass is the routine at `0xbfc00b70`.

**Line-rate search (`0xbfc01168`).** Each prompt step re-initialises the UART: line control := `0x80`; divisor low byte then high
byte, divisor `1,843,200 / (rate * 16)`; line control := `0x1b` (8 data bits, even parity, 1 stop bit, divisor latch closed);
interrupt enable := 0; modem control := 3 (DTR and RTS); FIFO control := 7 (enable and clear). It sends `"\n\rSL-"`, the rate in
decimal, `"-8E"` and `'>'`, then raises DTR (read modem control, set bit 0, write). Rates come from the table 4800, 9600, 19200,
38400, 57600, 115200 and a zero end marker; the search starts at the second entry. After the prompt it receives bytes with DTR up:
a break moves to the next table entry (the zero marker wraps to 4800); any other line error sends the error's letter (`F`, `P` or
`O`) and repeats the prompt at the same rate; otherwise the byte shifts into a 24-bit accumulator, and after three bytes DTR drops and
`SLD` (`0x534c44`) ends the search in download mode (mode 0), `SLH` (`0x534c48`) in hex-check mode (mode 1); anything else repeats
the prompt at the same rate.

**Receiving a byte (`0xbfc01398`).** Read line status once. Bit 4 (break) returns `0x3e00`. Otherwise, if any of bits 3:1 is set:
bit 3 returns `0x4600` (`F`), bit 2 `0x5000` (`P`), else `0x4f00` (`O`); errors win over data and leave the byte unread. Otherwise,
if bit 0 is clear the routine loops forever on the value it already read; if set it reads and returns the data register.

**Transmitting (`0xbfc01408`).** Read line status; if bit 5 (transmit holding empty) is set store the byte. If it is clear, read once
more; if set now store; if still clear spin forever on that stale value. Strings go byte by byte to the NUL; numbers (`0xbfc014a0`) in
decimal without padding. Whether a hardware transmit FIFO makes either spin reachable is **unknown**.

**Record format.** Intel HEX as ASCII, driven by a state table: `:`, length (2 digits), address (4), type (2), then by `type & 7`:
0 (data, and 8): `length` data bytes then the checksum; 1: the checksum only; 2 and 4: a 2-byte extended address, then the checksum;
3, 5, 6 and 7: nothing more, with no checksum byte. Digits are `0`-`9`, `A`-`F`, `a`-`f`; any other character where a digit is
expected repeats the previous digit (the first digit after the colon then repeats a stale stack word). Before the colon every byte
is ignored. Each completed byte is added into the top byte of a 32-bit running sum that restarts at the colon; the record is good
when the word is zero at the end. A zero-length data record still consumes one digit of the data field, shifting the checksum and
the next record. A non-zero sum gives `X` (`0x5800`) and replaces any line error seen mid-record; a good record of type 1 gives `$`
(`0x2400`). In `SLH` mode a good record does not return: before each record the receiver prints the records-applied counter in
decimal and `'>'` and loops, so `SLH` returns only on an error and never applies anything.

**What each type does (`0xbfc01054`).** Type 0: for each byte the address is segment base + linear base + record address + byte
index; if it is outside the buffered page (distance 0 to 255 from the page base) the loader switches pages; then the byte goes to
the page buffer. Type 2: segment base := extended address `<< 4`. Type 4: linear base := extended address `<< 16`. Other types do
nothing. Neither the data area nor the buffer offset is bounds-checked, so a record over 81 data bytes runs over the base and mode
fields, and an unaligned address writes before the buffer.

**Page switch and flash programming (`0xbfc00f08`).** A switch to address `a` fails with `A` (`0x4100`) when `a` is below
`0xbfc04000` or at or above `0xbfc80000`, and does nothing else. Otherwise: if a page is buffered, store its 256 buffer bytes in
order as plain byte stores to the page base upward (four bytes per word, high byte first), with no software-data-protection
command sequence and no wait for completion (the routine called afterwards is empty); in `SLD` mode count a progress dot, send
a newline first when the count is a multiple of 64, then send `.`. The new page base is `a` rounded up to a multiple of 256, and
the first 64 bytes at the new page base are read back one byte at a time into the buffer; the other 192 buffer bytes keep their
earlier stack contents, so a partly filled page overwrites the rest of its flash page with stale data. Flash writes work only
while ISA miscellaneous bit 0 (flash write enable) is up. It is accessed as two 32-bit halves (high at `0x1f310008`, low at
`0x1f31000c`): raise = read low, read high, write low with bit 0 set, write high as read; drop = read high, read low, write low
with bit 0 clear, write high as read. That the byte-store sequence programs the part is **inferred** from the AT29C040A's
page-write rule in [devices/at29c040a/README.md](../../devices/at29c040a/README.md); the loader only issues the stores.

**One pass.** State lives in a `0x17c`-byte frame on the stack: buffered page base (word 0), 256-byte buffer (`+4`), records applied
(`+0x104`), progress dots (`+0x108`), a spare counter never changed (`+0x10c`), nibble index (`+0x110`), running sum (`+0x114`),
record address (`+0x118`), extended address (`+0x11a`), length (`+0x11c`), type (`+0x11d`), checksum byte (`+0x11e`), data
(`+0x11f`), segment base (`+0x170`), linear base (`+0x174`), mode (`+0x178`). A pass sets only the page base, the three counters,
the two bases and the mode; the other fields keep what earlier passes left on the stack.

1. Find the line rate (the result is the mode).
2. Zero the page base, records, dots, spare counter, segment base and linear base; store the mode.
3. Raise the flash-write enable.
4. Receive a record; if it returned a code go to 5. Otherwise apply it; if that returned a code go to 5. Otherwise add 1 to records
   applied and repeat.
5. Call the page switch with address 0. The range check always refuses it, so nothing is written: **the last buffered page is
   never programmed**, only pages that a later record pushes out are.
6. Drop the flash-write enable.
7. Send one status byte, the records-applied counter in decimal, `-`, the spare counter (always 0) in decimal and a newline, and
   return; the next pass starts at the line-rate search.

The status byte is the code's letter: `X` checksum, `$` end of file, `A` address outside the programmable flash. A line error
read inside a record does not print its letter: the receiver returns it shifted down one byte and the pass shifts it down again,
so a NUL is printed. In the prompt phase `F`, `P` and `O` are printed from the raw status (above).

Other points that follow from the instructions: a line error in the middle of a record reports `X`, because the partial sum is
non-zero; types 3 and 5 to 7 skip the checksum digits, so the next record's bytes are read as the checksum and the record is
normally rejected; the page base rounds up, so a record at an unaligned address switches to the next boundary and writes at
negative buffer offsets, and every later byte of that record switches page again. The first 16 KiB of flash (this segment) cannot
be reprogrammed through this loader.

## 4.8 differences (established, from the 4.8 segment against the 4.18 segment)

The 4.8 loader is the 4.18 loader with four changes. Word for word, every other differing word is a branch or call target, a data
address or the segment's last word (the body sum). The header, the version string `1.0`, the reset sequence for the R10000, the
re-entry, the vectors, the blink loops, the finder, the hand-off to `post1`, the cache-and-TLB code on the R10000 path and the
serial recovery loader are the same code.

1. **Addresses.** The vectors and `0xbfc00100` are the same. The five routines the firmware patches in are at `0xbfc01590`,
   `0x15bc`, `0x15e8`, `0x1614` and `0x1640` (same order and reasons). The stack-in-cache routine starts at the same address
   (`0xbfc008f0`) and is `0x60` bytes shorter (no RM7000 variant), so everything after it sits `0x60` lower: loader main
   `0xbfc00a20`, find `0x1670`, find with checksum `0x16f0`, next segment `0x1758`, string length `0x14d4`, string compare
   `0x1504`, cache and TLB initialiser `0x1950`. The initialiser is `0xf8` bytes shorter, so the tables sit about `0x150` lower.
   The 4.8 firmware builds `0xbfc00100` and the five addresses at the same firmware offsets as 4.18, with different constants.
   The same scans of the 4.8 `post1` and firmware find nothing else that names an address in this segment.
2. **Warm path order.** 4.18 reads ErrorEPC and stores it at `0x8000040c`, reads Status and stores it at `0x80000404`, then writes
   Status := `0x34410080`. 4.8 reads Status first, writes Status := `0x34410080`, then stores the old Status at `0x80000404`, then
   reads ErrorEPC and stores it at `0x8000040c`. The stored values are the same. The timer constant is `0x07de2900` (132,000,000)
   in 4.8 and `0x07f28008` in 4.18; at the PROM's 66 ticks per microsecond 4.8's value is exactly two seconds and 4.18's is exactly
   two seconds of 66,666,500 Hz (**inferred** reading: both aim for two seconds and 4.18 uses the exact clock). Why Status is
   written earlier in 4.8 is **unknown**; ErrorEPC is a plain register on an R10000, so the order should not change the stored values.
3. **CPU family selection.** 4.18 tests `0x23` and `0x28` (R5000 path), `0x27` (RM7000 path) and sends anything else down the R10000
   path, in the stack-in-cache routine and in the initialiser. 4.8 tests one value in each: family `9` takes the R10000 path and
   every other value, `0x23`, `0x27`, `0x28` and a value matching no listed CPU included, takes the R5000-style path. There is no
   RM7000 code in 4.8 (no Config bit 3 clear, no data tag in TagHi). The R10000 path (63 entries, sweeps, `cache 0xb` and `0x1f`
   ranges, stack tags `0xc00 | (address & 0x3000) >> 5`, TagHi `0x40000000`, TagLo `0xc8`) and the R5000-style path (47 entries,
   Config.SE cleared, `cache 0` and `cache 9` sweeps, stack tags `0xc0`) are the 4.18 sequences. The same single test is in 4.8's
   `post1`; [prom-r5000.md](prom-r5000.md) surveys which images test which values. That 4.8 predates the O2's RM7000 offering is
   **inferred** from release order and not checked against a dated source: on an RM7000 a 4.8 loader would run the R5000-style
   path without clearing Config bit 3. The PRId values a given CPU returns are not established here.
4. **Everything else** is the 4.18 code at other addresses: the loader main, the lamp clears, the finder, the serial recovery
   loader and the small tables.

## Model-run notes (model behaviour, not hardware evidence)

A model of the O2 with the R10000 offering ran the 4.18 and 4.8 segments from reset to the serial menu and made the request
sequence the reading above predicts. The reading was written from the instructions; the run only shows that a model built from
the reading takes the same path. Nothing in this page depends on it.

## Unknowns that remain

- The meaning of the CRIME stores at re-entry, and any reader of the reason at CRIME `0x270` (route: a read of the kernel's and
  monitor's use of the register, then a hardware read under an agreed plan).
- What writes `XFER` to `0x80000400`, and why the warm path waits two seconds first (route: the NT loader or any caller; the
  firmware's callers of reason 7 are read only as far as the `jalr`).
- Whether a CRIME control store of `0x400` or `0x800` stops the blink loop on hardware.
- Bit 10 of the four serial DMA control registers (route: the MACE specification page, not re-read here).
- How the R5000, RM52xx and RM7000 branches behave on hardware (read, and run under an instruction-level emulator against the stock code; never run on a QEMU model or hardware).
- The decoded operation names of CACHE `0x1c`, `0x1d` and `0x1f` on the R10000 (route: the R10000 manual's operation table).
- Why 4.8 writes Status before it saves ErrorEPC.

## Review (2026-11-23)

The text of this page came from a differential rebuild study of the 4.18 and 4.8 segments and was reviewed independently of its
author. The reviewer extracted both `sloader` segments from the held images, confirmed their sha256 values and header and body
sums, disassembled all of them, and re-read from the instructions: every address in the dependency table (vectors, the five
routines, both reason-7 callers in the 4.18 firmware, a scan of `post1` and the firmware for other references), the cold-reset
steps, re-entry, the warm path and both timer constants, the blink loops, the cache and TLB sequence (R10000 line by line, R5000 and
RM7000 branches by reading), the stack-in-cache tags, the loader main, the segment finder rules, the serial loader (UART setup,
rates, receive and transmit routines, the record state table, the apply and page-switch routines, the refused final flush, the
status letters) and the 4.8 differences (a normalised diff of the two segments). Corrections made to the proposed text: the
slot-to-routine mapping, the second reason-7 caller (it enters `0xbfc00000`), the blink-loop wait mechanism, the warm-path delay
(about two seconds, not half a second), the FPU clearing width, and the battery bytes `0x3b` to `0x3e` always being zero. Not
checked: the model-run request counts quoted in the proposal (one cannot be reproduced from the instruction sequence, since the
cache initialisation alone issues at least 17,920 `cache` instructions) and the instruction-level scenario results for other
CPUs and flash layouts, which are emulator runs of shipped code and not hardware evidence.
