# O2 PROM `post1` segment: what it does, in order

`post1` is the second segment of the O2 (IP32) system PROM. The first-stage loader ([prom-sloader.md](prom-sloader.md)) calls it
after the caches and a stack are up. It sizes memory, tests the first page of RAM, runs a short diagnostic from RAM, loads the
firmware segment into RAM and jumps to it. This page orders those steps and records what each does and what it does not do. The
parts already settled elsewhere are summarised and linked: memory sizing, the first-page test and the memory-transfer-engine clear in
[prom-memory.md](prom-memory.md); the firmware load map and the segment layout in [prom-software.md](prom-software.md); the R5000
and RM7000 cache details in [prom-r5000.md](prom-r5000.md).

Images. PROM 4.18 (image sha256 `11230c35…`): `post1` segment sha256
`3c6959b2d398d8ee8e12a9ab911815adb31882e292dedad0937dd44eaf08506e`, flash `0xbfc04400`, `0x4d44` bytes. PROM 4.8 (image sha256
`820585be…`): `post1` segment sha256 `ce7988abe296bd9d392b1428eeed336ea4c0b2f8d11b000903d07d972492807b`, `0x4c34` bytes. Addresses
are flash addresses (`0xbfc04400 +` offset) unless a RAM address is named; the diagnostic runs from RAM at `0xa0004000`. Everything is
4.18 unless a section says 4.8.

Grades. **Established**: read in the instructions, whole routine. **Inferred**: what a register or value means, or why the code does
it. **Unknown**: not settled. A model run is model behaviour, not hardware evidence, and carries no grade.

## Segment

`SHDR` header at `+0x08`, length `0x4d44` at `+0x0c`, name length 5, version length 3, type byte 1, name `post1`, version `1.0`, balance
word at `+0x3c`; the last word (`0xbfc09140`, value `0x6c91c641`) balances the body. The first word branches to `0xbfc04448`, the
entry. The segment holds, in order: the entry function and the helpers around it (`0xbfc04448` to `0xbfc06fd0`), `0x2150` bytes of
diagnostic image (`0xbfc06fd0` to `0xbfc09120`) that the code copies to RAM and runs there, and `0x20` bytes of data (the word
`0xb5000000`, the memory-transfer-engine base, is at `0xbfc09130`) followed by the balance word. The code and the diagnostic hold
printing code, strings ("Bank%d = %dM", "pass 1: Copy bootstrap", "This is the end of post1", the test names `mem_scache1` to
`mem_scache10`, `pcache_init`, `scache_init`, `mem_init` and their `*_verify` routines, found at `0xbfc08b40` to `0xbfc090f8`
inside the diagnostic image) and one UART test, which is in the diagnostic image.

**Every print call is an empty function in this build** (established): the routine at `0xbfc04d74` in the sizing code and
`0xa0005034` in the diagnostic only spill their argument registers to the stack and return. The formatting code at
`0xbfc04790` to `0xbfc04d70` and the character output at `0xbfc04f40` (it polls `0x1fd00503` and stores to the `0x1fd00000`
window, not to an O2 serial port) have no caller in the segment, by `jal`, `jalr` or `j`. So none of the strings is ever written to a console, and the PROM's own "no simm installed" and "ECC off"
lines never appear. 4.8 has the same stub. Of the diagnostic's tests only the UART test is in the table it walks; the memory tests are
never entered (below).

## Calling convention and return (established)

The loader calls the entry with `a0` = the start reason, `a1` = the firmware segment's flash address, `a2` = the battery-RAM reset
counter (byte `0x3f`, read as a signed byte), and the stack in the cache-resident page `0x80000000` to `0x80001000`, Status as the
loader left it (`0x34410080`: BEV, KX). The entry returns 1 when it cannot go on: the firmware segment's type byte is not 3, a chunk
is refused, the word sum is wrong, or the diagnostic damaged the saved stack pointer. The loader then clears the lamps and runs its
serial recovery loader. Otherwise it jumps to the firmware's entry `0x81000000` with `a0` = the start reason and `a1` = the battery
byte and does not return. The failures the PROM does not report (bank 0 empty, a bad first-page test) blink the lamps forever instead
of returning.

## Steps, in order (established)

1. **Memory sizing** (`0xbfc05ad4`). Clears bit 0 of the 64-bit CRIME control register `0x14000008` (read, write), then for each of
   eight banks: map 128 MiB with four TLB entries of two 16 MiB pages each (PageMask `0x01ffe000`, TLB entries 0 to 3, EntryHi = bank address + `i * 0x02000000`,
   EntryLo0 = ((`0x40000000` + that address) `>> 6`) | `0x17`, i.e. uncached, EntryLo1 = EntryLo0 + `0x40000`), where bank `n` sits at
   user address `n * 0x08000000`; write the bank-control doublewords of this bank and every later bank (`0x14000208 + 8 * i`) with
   `((address >> 25) & 0x1f) | 0x100`; write the 64-bit patterns (the offset in the low word, its complement in the high word) at
   offsets `0`, `0x01fffff8`, `0x02000000`, `0x07fffff8`; write zero at `+0x10`, `+0x18`, `+0x20`; read the four back in that order.
   The bank is a 32 MiB part when the reads at `0` and `0x02000000` both return the pattern of `0x02000000` and those at `0x01fffff8`
   and `0x07fffff8` both return the pattern of `0x07fffff8`; a 128 MiB part when every read returns its own pattern; otherwise empty.
   An empty bank 0 sets bits 5:4 of `0x1f310008` (lamps off) and toggles them with a wait of 500,000 MACE-timer ticks, for ever (the
   MACE page gives a 960 ns tick, so each half-period is about 0.48 s, **inferred**). An empty bank anywhere else is recorded as 0.
   After each bank the four TLB entries are read back one at a time (`tlbr`, PageMask first set to 0) and rewritten with the valid
   bit (bit 1) of both EntryLo values cleared. After bank 7 the control registers are reprogrammed so the memory is contiguous: every
   128 MiB part in bank order first (`((total >> 25) & 0x1f) | 0x100`, total += `0x08000000`), then every 32 MiB part
   (`(total >> 25) & 0x1f`, total += `0x02000000`), then every empty bank copies bank 0's current value, reading bank 0's register after
   each such write. The routine returns the total. The probe's assumptions and the bank-size arithmetic are in
   [prom-memory.md](prom-memory.md). Each bank's control doubleword is also read back once after classification (for the printing
   that does not happen).
2. **Memory-transfer-engine clear** (`0xbfc061f0`, address `0x40000000`, length `0x8000`). Only when the low nibble of the CRIME
   identification register (`0x14000000`) is non-zero. The routine loads the engine's page-translation entries at `0x15001700` for at most `0x20000` bytes at a
   time, one doubleword per pair of 4 KiB pages: the upper word is `0xffffffff` and the lower word is `0x80000000 |` the page
   number of the second page of the pair (the code builds the upper word from the first page number but ORs in a sign-extended
   value that sets every bit of it, so the first page number does not reach the entry; the intent is **unknown**), after waiting for free queue slots (the engine's status word at `0x15004000` holds a used-slot count in bits 24:18,
   **inferred**; the wait is a loop of 66-tick delays on the CRIME timer, zeroed first). It then stores, as 32-bit words, `0x15003030`
   (destination start), `0x15003038` (destination end, inclusive), `0x15003018` (value 0), `0x15003008` (value `0xffffffff`) and the
   command `0x11` at `0x15003800`, then reads the status word once. The CRIME page names those registers: `0x3018` is the value a clear
   writes into every destination pixel (`MTE.fgValue`), `0x3008` the byte-lane mask (`MTE.byteMask`), `0x3030` and `0x3038` the
   destination start and end, and `0x3800` the alias of the mode register that starts a transfer. So this is a clear of 32 KiB to zero
   with every byte lane enabled. It does not wait for completion (the status test at `0xbfc06400` never loops). The page-translation
   entries are the engine's linear TLB at `0x15001700`. The meaning of the status bits beyond the slot count is **unknown**.
3. **First-page test and stack move** (`0xbfc05110`, which calls `0xbfc0518c`, with address 0 and length `0x1000`; then the move at
   `0xbfc060a0`). Through the uncached alias of physical RAM `0` to `0xfff`: for each of the four doubleword offsets `0x18`, `0x10`,
   `0x08`, `0` and each of 64 bit positions, store a walking one (bit 0 first), read the CRIME identification register, read back and
   compare; the same with a walking zero. Then for each word `0x5a5a5a5a` is stored and its complement stored at the next word (the
   last word's neighbour wraps to the first) and the word is read back and compared. Then every doubleword is filled with its own
   address in the high word and the complement in the low word, checked, inverted in place and checked again inverted. Any mismatch
   enters the lamp loop that sets then toggles bits 5:4 of `0x1f310008` with a 500,000-tick wait, for ever. After the test the
   `0x1008` bytes at `0x80000000` (the cache-resident stack and the word above it) are copied doubleword by doubleword to the same
   offsets in uncached RAM (`0xa0000000`); the entry saves the stack pointer at `0xa0001008` and switches the stack pointer to its
   uncached alias.
4. **Cache and TLB initialisation** (`0xbfc06b28`, which calls `0xbfc06740`). The same instruction sequence the loader runs (see the
   loader page), including the R5000, RM52xx and RM7000 variants selected by PRId bits 15:8 (`0x23`, `0x28`, `0x27`); the two copies
   differ in one word, the address of their uncached jump. On the R10000 path one pass is `17,920 + 5S/64` `cache` instructions for a secondary cache of `S` bytes (58,880 for 512 KiB; the count is derived on [the loader page](prom-sloader.md#cache-and-tlb-initialisation-established-r10000-read-r5000-rm52xx-and-rm7000-branches-read-and-run-under-an-emulator)). Its first call here discards the cached stack contents, so the stack is
   DRAM from now on.
5. **Diagnostic copy** (`0xbfc060f8`). Clears CRIME control bit 0 again (read, write). Copies seven words (a doubleword copy loop, its
   return and a nop) from `0xbfc04fc4` to `0xa0010000` and runs them at `0x80010000` to copy `0xbfc06fd0` up to `0xbfc09120`
   (exclusive) into `0xa0004000`; the entry then calls `0xa0004000`. Why the stub is copied to RAM and run there is **unknown**. The
   copier chain is also in [prom-memory.md](prom-memory.md).
6. **The diagnostic** (RAM, entered at `0xa0004000`, flash `0xbfc06fd0`). It calls a table walker at `0xa000542c`. The table at
   `0xa0005b60` holds two entries, the UART test (`0xa00042c0`) and a routine that only returns -1 (`0xa0005404`), then a zero. The
   walker runs the prepare routine, the UART test, the prepare routine, the second entry (which stops the walk), and the prepare
   routine once more, then returns 1. The ten memory tests, `pcache_init`, `scache_init`, `mem_init` and the `*_verify` routines
   named in the strings are not in the table and have no caller reached from it (established by reading the table and the callers);
   so none of them runs.
   - **Prepare** (`0xa000528c`): clears Status bit 0 (interrupt enable); zero to the CRIME doublewords `0x14000200`, `0x14000018`,
     `0x14000020`, `0x14000028`, `0x14000050` (the same five stores the cold start has in the CRIME page); PageMask 0; writes TLB
     entries 0 to `n - 1` (`n` = 48 for PRId family `0x23`, else 35) with EntryHi = `i * 0x2000`, EntryLo0 = `0x15 + i * 0x80`,
     EntryLo1 = EntryLo0 + `0x40` (the valid bit is clear, so every entry is invalid); then over the primary data cache size
     (`0x1000 << Config[8:6]`) in 32-byte steps from `0x80000000`: `cache 0`, TagLo := (address `>> 12`) `<< 8`, `cache 9`; then, if
     Config bit 17 is set, it sets Config bit 12, runs `cache 3` at `0x80000000` and clears bit 12 again. The Config bit tests are the
     R5000's (secondary present, secondary enable) and the routine does not test the CPU family for them; on an R10000 bit 17 is part
     of the secondary-size field ([prom-r5000.md](prom-r5000.md) has the R5000 reading).
   - **UART test** (`0xa00042c0`). Writes zero to the MACE ISA ring register `0x1f310000`; runs a scratch-register test of the two
     UARTs (`0x1f390000` and `0x1f398000`, one byte per register on the last lane, registers `0x100` apart). Port A: write `0x55`, read
     B's scratch register, read A's, compare with `0x55` (failure sets bit 0 of the result); `0xaa` likewise (bit 1); then `0xf0` and
     `0x0f` with the cross-reads and no compare; then a read of registers 0 to 6. Port B: `0x55` (bit 2), `0xaa` (bit 3), then `0xf0`
     twice with no compare, then reads of registers 0 to 6. A non-zero result lights the lamps (`0x20`, a wait of 1,000,000 MACE ticks,
     about 0.96 s, then `0x30`) and the test goes on. Then each port in turn (`0xa0004494`) goes into modem-control loopback: line
     control `0x80`, scratch `0x18`, divisor 12, line control 3 (8N1), FIFO control 1, interrupt enable 0, modem control `0x13`;
     drains up to 32 stale received bytes into a stack buffer; sends bytes 0 to 254 one at a time (polling transmit-empty up to 10,000
     times with a 100-tick wait, collecting any received byte after each send); waits 10,000 ticks; collects what is left (each extra
     byte after a 10,000-tick wait); and checks that the first three bytes are 0, 1, 2 and that byte `i` equals `i` after that. The
     result is 0, `0x100`, `0x101` or `0x102` for a wrong byte among the first three, `0x100` plus the index of the first wrong later
     byte, or `0x200` for a port number other than 1 and 2. A port-A failure lights `0x20`, waits one second and writes `0x30`; a
     port-B failure lights `0x20` twice. Port B's test reuses the same stack buffer as port A's and nothing clears it between the
     ports, so port B passes with no echo at all when port A passed just before (established by reading the frame use). A model run
     of this segment sent and received 255 bytes on each port with every wait ending at the first poll; that is model behaviour.
7. **Firmware load** (`0xbfc04448`, after the diagnostic returns). Checks that the saved stack pointer at `0xa0001008` equals the
   uncached form of the stack pointer; clears bits 5:4 of `0x1f310008` (read, write); reads the load map: the firmware segment's type
   byte (`+0x12`) must be 3, CRIME `0x14000200` is zeroed, and `{address, length}` records follow from segment `+0x40` (the layout is
   in [prom-software.md](prom-software.md)). For each record: unless it is the first, add the record's two words to a running sum;
   length 0 ends the list; refuse the record (the entry returns 1) when the address or the length is not a multiple of 4, or when the
   previous chunk's end (for the first chunk, the type byte, 3), masked to 29 bits, is below the stack page's start and the chunk's
   start is above the stack page's end, or the same test against `0xbfc0456c` to `0xbfc04780` (a range of this segment); otherwise
   copy the chunk to `address | 0xa0000000`, 16 bytes at a time, adding every word to the sum. The final record's address is the
   entry point, and the word after the record (at `+8`) joins the sum, which must be zero. Then Config bits 2:0 := 3 (cached), the
   cache and TLB initialisation again, and the jump.

## Failure paths (instruction reading; instruction-level runs agree)

An empty bank 0 or a stuck bit in the first page blinks the lamps with no return. A 32 MiB or an empty bank 1 or 2 changes only the
bank-control writes and the RAM stores. An identification register with a zero low nibble skips the engine. The R5000, RM52xx and
RM7000 families take the short cache paths. A firmware segment whose type byte is not 3, with an unaligned address or length, or with
a bad word sum returns 1 (the bad sum only after every chunk is copied). A UART that fails the scratch or echo test lights the lamps
and the boot goes on. The overlap test refuses a chunk only when its physical start is above `0x1fc04780` and the previous chunk
ended below `0x1fc0456c`; its stack-page half never fires, because the page's lower bound is 0 here, so a chunk lying over the stack
page is not refused. Instruction-level runs of the stock segment on a scripted board are emulator runs of shipped code: they show what
the code does, not what hardware does.

## 4.8 differences (established, normalised instruction comparison)

The 4.8 segment is `0x4c34` bytes. Apart from addresses (pointers to code, strings and tables after the helper move down by `0x110`, and the
diagnostic code, which runs at fixed RAM addresses, is identical) it is the 4.18 code with two changes: the CPU family test in the
cache and TLB initialisation, and the cache-op helper at `0xbfc050bc`. In 4.8 the initialisation tests family `9` only (the R10000
path) and has no RM7000 code, so an R5000 and an RM7000 both take the R5000-style path; in the 4.18 code the same tests are `0x23`,
`0x28` and `0x27`. The helper (it has no caller by `jal`; the 4.18 prom-r5000 reading calls it the line flusher) issues `cache 0x15`
and `cache 0x17` in 4.18 only for families other than `0x23`, `0x27` and `0x28`. In 4.8 it issues `cache 0x15` for every family
(that instruction sits in a branch delay slot) and `cache 0x17` only for family `9`. Of 4,945 words in 4.18, 4,871 match 4.8 after
branch and call targets and address immediates are masked. The print stub, the sizing, the transfer-engine, first-page, diagnostic and
load code are otherwise word for word the same.

## Model-run notes (model behaviour, not hardware evidence)

A model of the O2 with the R10000 offering reports eight 128 MiB banks (bank-control values `0x100` to `0x11c` from `0x14000208` on)
and runs the 4.18 segment to the serial menu. A re-implementation written from the reading above made the same request sequence in
that model. This shows the reading is self-consistent, nothing about the hardware.

## Unknowns that remain

- What the engine's status bits mean beyond the slot count, and whether a real engine finishes before the next stage runs.
- Which of the four UART scratch-failure bits is which beyond the pattern that failed (they all give the same lamp pattern).
- How the R5000, RM52xx and RM7000 branches (both cache initialisations, the diagnostic's prepare routine, the helper at `0xbfc050bc`)
  behave on hardware. They were read, and run under an instruction-level emulator against the stock code; never run on a QEMU model
  or hardware (the model run is R10000 only).
- The 128 MiB, 32 MiB and empty classification on real memory (see [prom-memory.md](prom-memory.md), "Question 2").
- The overlap test's intent: it refuses a chunk only when the previous chunk ended below a range and this chunk starts above it, which
  looks inverted.
- Why the diagnostic stub is copied to RAM.
- What the table walker's second entry and the unused memory tests were for in the source this segment was built from.

## Review (2026-11-23)

The text of this page came from a differential rebuild study of the 4.18 and 4.8 segments and was reviewed independently of its
author. The reviewer extracted both `post1` segments from the held images, confirmed their sha256 values and header and body sums,
disassembled the code and the diagnostic image, and re-read from the instructions: the entry and return convention, the firmware load
and its overlap test, memory sizing (bank-control writes, patterns, classification, the three reprogramming passes and the TLB
tidy-up), the print stub and its callers, the first-page test and the stack move, the cache and TLB initialisation against the
loader's (one differing word), the diagnostic copy, the prepare routine, the table and its two entries, the UART scratch test and
loopback test, the transfer-engine call and its register values, and a normalised instruction comparison of 4.8 against 4.18.
Corrections made to the proposed text: the engine registers (the proposal named `0x3018` the mode and `0x3008` the fill word; the
CRIME page names them the fill value and the byte mask, so the clear is to zero), the claim of a second UART test in the flash image
(the only copy is in the diagnostic image), the second port's second pattern write (`0xf0`, not `0x0f`), the first wrong value in
the loopback result (it is the index), the 4.8 helper (one of its two cache operations sits in a delay slot and always runs), and a
one-second wait being about 0.96 s at the MACE tick. Not checked: the model-run bank values and byte counts (model behaviour), and
the instruction-level failure scenarios and counts (emulator runs of shipped code, not hardware evidence); the failure paths above
were re-derived from the instructions.
