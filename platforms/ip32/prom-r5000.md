# O2 PROM and the R5000: which Config bits the firmware reads, writes and assumes

The O2 (IP32) system PROM reads the R5000's cache-size and secondary-cache Config fields, writes only K0 and SE, and
measures the CPU clock against the CRIME timer instead of reading EC or EP. This page records how far the PROM depends
on the R5000's reset-time Config fields, how it finds the clock and what it does differently from the R10000 path.
Everything here is read from shipped flash images. No R5000 hardware, no boot capture and no emulator run was used.
Findings about the IRIX 6.5.30 kernel on the same CPU are in the crime workspace
(`software/kernel/r5000.md`); this page is the firmware half.

Images. All 18 IP32 images in the public PROM catalogue were fetched and their sha256 values matched the catalogue
(2.3, 3.3, 4.0, 4.3, 4.4, 4.7, 4.8, 4.9, 4.10, 4.11 twice, 4.12, 4.13, 4.14, 4.15, 4.16, 4.17, 4.18; list in
[../../references/prom-images.md](../../references/prom-images.md)). Versions 4.8 and 4.18 were read routine by routine.
The other sixteen were surveyed only for the signs named below (segment layout, which CPU numbers the first stage
compares, the number of Config writes per stage, and the CPU clock table), so a statement about them is **inferred**.
Addresses are 4.18 unless a version is named. `0xbfc0xxxx` is the flash address of the first stage and `post1`;
`0x81xxxxxx` is the run-time address of the `firmware` segment ([prom-software.md](prom-software.md) has the layout).
Config bit numbers follow the NEC VR5000 user manual (table 6-12 of the 200104 edition): K0 2:0, bit 3 reserved, DB 4,
IB 5, DC 8:6, IC 11:9, SE 12, EB 13, EM 14, bit 15 BE, bit 16 reads 1, SC 17, EW 19:18, SS 21:20, SB 23:22, EP 27:24,
EC 30:28. PRId is the CP0 PRId register, implementation byte in bits 15:8
(`0x23` R5000, `0x28` RM52xx, `0x27` RM7000, `0x09`/`0x0e` R10000/R12000).

Grades: **established** (the whole routine read), **inferred**, **unknown**.

## Short answer

- EC (bits 30:28) and EP (bits 27:24): **established** for PROM 4.8 and 4.18 that no code on the R5000 route reads
  them. The only Config fields the R5000 route masks out are the primary cache sizes and line sizes, SC, SS and (to
  clear or set) SE and K0. The one raw copy of Config in the firmware is a diagnostic save into an exception frame
  (`0x810179d8`) that is not interpreted. In those two versions EC and EP are therefore inputs that nothing checks
  (the other sixteen images were not read). The CPU clock is measured, not derived from Config.
- The firmware writes Config in exactly two ways on an R5000: it forces K0 to 3, and it clears SE before touching the
  caches (and the POST secondary-cache test sets then clears it when SC is set). Nothing else in Config is written.
- Count is assumed to run at half the pipeline clock when the PROM prints the CPU speed. The PROM measures the Count
  rate against the CRIME timer and prints twice that. The CRIME timer rate it assumes is 66 000 000 Hz in 4.8 and
  66 666 500 Hz from 4.9.

## Where the PROM reads Config on the R5000 route

| Field | Code | Use | Grade |
|---|---|---|---|
| K0, bits 2:0 | first stage `0xbfc0063c` | read-modify-write, see the write table | established |
| IC, bits 11:9 | first stage `0xbfc01b40`; `post1` `0xbfc068d0`; firmware read `0x8100578c`, extraction `0x81005b14` (4.8: `0x8100557c`) | I-cache size is `0x1000 << IC`: index-invalidate loop bound in the first stage, size variable in the firmware | established |
| DC, bits 8:6 | first stage `0xbfc01b70`; `post1` `0xbfc06900`; firmware `0x81005b50` | D-cache size is `0x1000 << DC`: tag-clear loop bound, size variable | established |
| IB, bit 5 / DB, bit 4 | firmware `0x81005b2c`, `0x81005b68` | primary line is 32 bytes when the bit is set, 16 when clear; also the line masks | established |
| SC, bit 17 | firmware `0x810057c4` | set means no secondary cache: sizes stay 0 and the secondary-cache variables are not written | established |
| SS, bits 21:20 | firmware `0x810057d4` | secondary size is `0x80000 << SS`; a value above 2 is treated as no secondary cache | established |
| SE, bit 12 | first stage `0xbfc01b30`; `post1` `0xbfc068c0`, POST test `0xbfc08384` | read to be cleared; the POST test reads SC, and when SC is set writes SE (see the write table) | established |
| SB, bits 23:22 / DB, SC | `post1` range flusher `0xbfc046f8` (4.18; 4.8 equivalent not located) | reads DB, SC and SB with no PRId test and issues CACHE `0x19` and `0x1b`; nothing calls it, so it looks dead | inferred (no caller found) |
| whole word | exception-frame save `0x810179d8` | stored for display, not decoded | established |

Not read on the live R5000 route, by this search of every Config read site in 4.8 and 4.18: EC, EP, EB (bit 13), EM,
BE (bit 15), EW and the reserved bits. SB (23:22) is read only by the uncalled `0xbfc046f8` range flusher above. The
R5000 firmware path hard-codes a 32-byte secondary line (`0x81005804`). The R10000 path of the same routines does read
bit 13 (secondary line size on that CPU) and the fields at 31:26, but it is chosen by PRId and never runs on an R5000. The routines are `0x810062b0` (R10000/R12000) and the
first-stage `0xbfc009c0` branch.

## Where the PROM writes Config

| Writer | Address (4.18) | Field and value | When | Grade |
|---|---|---|---|---|
| first stage, reset path | `0xbfc0063c` read, `0xbfc00650` write | K0 := 3; other bits kept | every CPU, before any cache or RAM use | software expectation (disassembly; 4.8 and 4.18); inferred for the sixteen other images, which show the same first-stage Config write count (two before 4.14, three from 4.14) |
| first stage, cache and TLB initialiser (`0xbfc019b0`, called at `0xbfc006d4`) | `0xbfc01b3c` (4.8: `0xbfc019e4`) | SE := 0 | PRId `0x23` or `0x28`; in 4.8 and earlier every CPU except `0x09` | software expectation |
| same, RM7000 branch | `0xbfc01a64` | SE := 0 and bit 3 := 0 | PRId `0x27` only (4.14 and later) | software expectation |
| `post1` copy of the same initialiser | `0xbfc068cc`, `0xbfc067f4` | as above | when the POST code re-runs the cache initialiser | software expectation |
| `post1` POST secondary-cache test, via the setter at `0xbfc0712c` | calls at `0xbfc08390` (SE := 1) and `0xbfc083a4` (SE := 0) (4.8: `0xbfc08280`, `0xbfc08294`) | SE := 1, one Index Writeback Invalidate S at `0x80000000` (`0xbfc07268`), SE := 0 | during POST, only when SC is **set** (the code shifts Config left 14 and skips the block when bit 17 is clear) | software expectation |
| `post1`, just before it jumps into the firmware | `0xbfc0462c` read, `0xbfc04644` write | K0 := 3 again | every CPU, after the firmware segment checksum passes | software expectation |
| firmware | none on the R5000 route | | | software expectation (4.18 and 4.8) |

The `post1` setter `0xbfc0712c` is called only by the POST test above. The firmware has a setter (`0x81004df0`; 4.8:
`0x81004c00`) and getters (`0x81004de0`, `0x81022ba8`; 4.8: `0x81004bf0`); no call or data pointer to the firmware setter
was found, so it looks unused (**inferred**). The RM7000 initialiser
(`0x81006b0c`) has its own three Config writes, but it runs only on PRId `0x27`.

Result: the R5000 leaves the PROM with K0 = 3, SE = 0 and every other Config bit exactly as the reset input supplied
it. IRIX turns SE on later (see the kernel page). A model that makes only K0 and SE writable (mask `0x1007`) loses
nothing the PROM does.

## What else the reset path does on an R5000 (4.18; 4.8 is the same except for the CPU test)

- Status is set to `0x34410080` (CU0, CU1, FR, DE, BEV and KX) at `0xbfc0062c`, then Cause, PageMask, WatchLo and
  WatchHi are zeroed (`0xbfc00654`..`0xbfc00660`). **Established.**
- TLB: after the first-stage initialiser, `post1` also writes TLB entries in a loop at `0xbfc082c8`; its count comes from
  `0xbfc07050`, which returns `0x30` for PRId `0x23`, so `post1` writes 48 entries on an R5000 (**established**).
  The first-stage initialiser at `0xbfc019b0` writes indices 47 down to 1 (not index 0) with a distinct kseg0 virtual page
  pair per entry, PageMask 0 and EntryLo values with the valid bit clear. The other branch writes 63. **Established**
  for 4.18: PRId `0x23`, `0x27` and `0x28` get 48 entries and every other value gets 63 (the R10000 shape). In 4.8
  PRId `0x09` gets 63 and everything else gets 48.
- Primary caches: I-cache by Index Invalidate over the whole size from IC, D-cache by Index Store Tag over the whole
  size from DC with the state field clear. The secondary cache is not touched, because SE was just cleared.
  **Established.**
- Cache used as RAM (`0xbfc008f0`..`0xbfc00a58`): on `0x23` and `0x28` only (4.8: any CPU but `0x09`) the first stage
  clears TagHi, then for each 32-byte line of the 4 KiB at `0x80000000` writes an Index Store Tag on the D-cache with
  TagLo = address-derived tag (zero for this range) | `0xc0`, that is state 3. The stack is then at `0x80001000`
  and the 4 KiB is filled with a pattern. The R10000 path instead writes secondary-cache tags first and a second
  primary-tag pass. **Established.** The model's cached-RAM-before-DRAM behaviour therefore needs only D-cache tags
  to be writable and hit for physical `0x0`..`0xfff` at kseg0 with state 3. What the state bits mean in hardware is
  **inferred** (R4000-style dirty exclusive).
- Firmware entry: PRId `0x23` goes to `0x81005770`, which reads Config once (`0x8100578c`), fills the cache-size
  variables, and registers its cache-flush routines in the table at `0x810600c8`. PRId `0x28` is first rewritten to
  `0x23` by the PRId reader at `0x81004e04` (4.14 to 4.18; first present in 4.11 at `0x81004c14`), so the firmware sees one
  R5000-class number. In 4.8, 4.9 and 4.10 that reader is a bare read of PRId, so `0x28` reaches the firmware unchanged.
  **Established** for 4.18 and 4.8, inferred for 4.11 to 4.17 by a direct read of 4.10, 4.11 and 4.14.
- Cache operations on the R5000 route, encoded as the CACHE instruction's 5-bit field: the firmware's routines
  (`0x810058a0`, `0x81005950`, `0x81005a40`) use Index Invalidate I (`0x00`), Index Writeback Invalidate D (`0x01`) and
  S (`0x03`), and Index Load Tag D (`0x05`, to probe whether a line is present). The first stage and `post1` initialiser
  use `0x00` and Index Store Tag D (`0x09`). The `post1` line flusher at `0xbfc050bc` issues CACHE `0x15` and `0x17` only for CPUs other than `0x23`, `0x27` and
  `0x28`. On the R5000, `0x17` is Page Invalidate S (as the kernel page reads it), not a hit operation. No
  flash-invalidate or hit-invalidate operation appears on the R5000 route. **Established** for 4.18.
- Memory-size state, `0x81003cec`: independent of the CPU. **Established** (no PRId read on that path).

## Where the cache-as-RAM phase ends (R5000 route; 4.18, 4.8 the same except the addresses in brackets)

Images: 4.18 `11230c35...`, 4.8 `820585be...` (sha256 of the shipped `ip32prom.image`). All of this is **established**
from the first stage and `post1` code, read as flash addresses.

The phase starts at `0xbfc008f0` (4.8: same). On PRId `0x23` and `0x28` the routine writes one Index Store Tag D
(CACHE `0x09`) per 32-byte line from `0x80000000` through the line starting at `0x80001000` (129 lines, because the loop
tests the stack pointer after the increment), each with TagLo = `0xc0` (physical tag zero, state 3) and TagHi zero
(`0xbfc00984`..`0xbfc009b4`; 4.8 `0xbfc00910`..`0xbfc00940`, taken by every PRId except `0x09`). The stack pointer is `0x80001000`, then 8 lower after the loader's frame. The routine fills
the page with a pattern from `0x80000ff8` down. Every tag store uses a 32-byte-aligned address, so on a two-way primary
cache it only reaches way 0 (**inferred**: way select by address bit 0 is the VR5000 manual's rule, not re-read here).
Everything the loader and `post1` then keep on the stack is held only in those D-cache lines. DRAM at physical
`0`..`0xfff` is not used for it.

The cached stack stays live through the whole of memory sizing. The routine at `0xbfc05110` (4.8: `0xbfc050f4`) then tests
DRAM at physical `0`..`0xfff` through the uncached alias (`0xa0000000 + offset`: walking one and zero, `0x5a5a5a5a`
pattern, address-in-address pattern and its complement), so DRAM there ends holding test patterns, not the stack. That is
safe only because cached loads and stores to `0x80000000`.. hit the tagged lines and never reach DRAM.

The phase ends in three steps, in this order (4.8 addresses in brackets):

1. **Explicit copy** (`0xbfc060a0`, 4.8 `0xbfc06080`, called at `0xbfc04490`). After the 4 KiB test it copies 4104
   bytes (offsets `0`..`0x1000` inclusive, 513 doublewords; the loop is `0xbfc060bc` to `0xbfc060dc`, its offset counter
   running from 0 to `0x1000` in steps of 8, with `0x1008` as the exit bound) with a helper (`0xbfc05070`) that loads a doubleword
   through `0x80000000 | offset` (a cache hit, so the stack bytes) and stores it to `0xa0000000 | offset` (DRAM, uncached).
   The offsets `0x1000`..`0x1007` come from the 129th tagged line, whose data was never written. This is the only
   point that moves cache contents into DRAM. It is a plain load and store pair: there is no writeback instruction.
2. **Stack switch** (`0xbfc04498`..`0xbfc044ac`). The old stack pointer is stored uncached at physical `0x1008`
   (`sd sp,0x1008(0xa0000000)` at `0xbfc0449c`), and in the delay slot of the next call the stack pointer is OR-ed with
   `0xa0000000`. So the stack keeps its address and moves to the uncached alias of the same low page (the stack top is
   below `0x1000`; physical `0x1008` holds the saved pointer). The caller later checks that word against the new
   pointer (`0xbfc044e0`..`0xbfc044f4`: saved value xor `0x20000000` must equal the uncached pointer).
3. **Cache re-initialisation**, entered at `0xbfc044a8` (`jal 0xbfc06b28`, 4.8 `0xbfc06a10`), which saves registers
   on the now-uncached stack and calls `0xbfc06740` (4.8 `0xbfc06720`). That routine jumps to its own uncached
   address, rewrites the TLB, clears Config.SE (`0xbfc068cc`; 4.8 `0xbfc067b4`), runs Index Invalidate I over the
   I-cache size from IC, then runs Index Store Tag D (CACHE `0x09`) over the D-cache size from DC with TagLo =
   `((0x10000000 + index) >> 12) << 8`, so the state bits are zero (`0xbfc06920`..`0xbfc0693c`). That discards every
   line without writing it back. This is the event that ends cache-as-RAM. 4.8 selects the same branch for every
   PRId except `0x09`.

The window between steps 2 and 3 is short: the stack pointer's alias bit is set in the delay slot of the call that starts step 3, and no code in the window reads the low page through its cached address. So the only cached-address reads of the low page that could see tagged lines after the switch are those before the tag stores reach them; once step 3 has stored state 0 over a line, a cached read of that page misses and reads DRAM, which then holds the step 1 copy plus the stack writes made since the switch (inferred from the sequence; no trace reads the low page cached in that window). Whether a physical R5000 could return a stale line to a cached read inside the window is unknown; a trace of cached reads of `0x80000000` to `0x80000fff` across step 3 on the real part would settle it.

Nothing after step 3 expects a writeback. The stack lives on in the uncached low page and holds exactly what step 1
copied. There is no Index Writeback Invalidate or Hit Writeback anywhere before step 3 on this route. So a model needs: cached accesses to
`0x80000000`..`0x80001007` to hit tagged lines and stay out of DRAM while the uncached test writes DRAM; and Index Store
Tag with state 0 to drop a line with no DRAM update. A flat model where cached and uncached accesses share storage fails
on the return from the 4 KiB test itself: the test routine saves its registers on the cached stack, the test then
overwrites that DRAM, and the reloads come back as test patterns.

This confirms the earlier note that the copy is `0x1008` bytes from `0x80000000` to `0xa0000000`. It adds that the copy is
a loop of doubleword loads and stores with no writeback, and that the stack switch does not put the stack pointer at
`0x1000`: it sets the KSEG1 bit on the old pointer, and only the saved copy of that pointer sits at `0x1008`.

## Watch registers on the R5000 route

- **Written:** exactly once. The first-stage reset path writes zero to WatchLo and WatchHi (`0xbfc0065c`, `0xbfc00660`;
  4.8 same addresses), after Status, Config, Cause and PageMask, on every CPU. **Established.**
- **Read back:** never on an R5000. The only other `mfc0` and `mtc0` sites for CP0 18 and 19 in 4.18 are the four
  accessor routines (`0x8100e080` get low, `0x8100e0e0` get high, `0x8100e140` set low clearing bit 2, `0x8100e1c0` set
  high masked to 8 bits) and the exception-frame save and restore (`0x81017990`, `0x81017ce0`; 4.8 `0x81016f08`,
  `0x81017240`; the 4.8 accessors start at `0x8100d710`). Every one starts with a PRId test that skips the access for
  `0x20`, `0x21`, `0x23`, `0x27` and `0x28` in 4.18 (for `0x20`, `0x21` and `0x23` only in 4.8). On an R5000 the save
  stores zero in the two frame slots and the restore does nothing. **Established.**
- **No caller** of the four accessors in either version: no `jal` to them, no pointer or `lui` and `addiu` pair
  forming their addresses in the firmware image. **Inferred** (a byte search, not a data-flow proof).
- **No watch exception expected:** the only code that names a watch exception is the exception reporter, which prints
  "Watchpoint-Reference exception at address" (string `0x8104cdf8`, case at `0x81018d04`) and carries on to the common
  exit. Nothing else tests for one. **Established** for the print path; no handler was found that depends on a watch
  exception (**inferred**, absence).

A model can treat WatchLo and WatchHi as write-ignored zero (or leave them unimplemented) without changing any PROM
behaviour on an R5000. The kernel does the same: `start` skips them for these CPUs (crime workspace,
`software/kernel/r5000.md`).

## Accesses to the VICE window

Neither image has a constant that builds a `0xb7xxxxxx` or `0x17xxxxxx` address (all `lui` immediates in the first
stage, `post1` and firmware of 4.18 were tabulated: CRIME, rendering engine, GBE and MACE windows only). The PROM
does not store to the VICE window. The stores at `0x1700e014` and `0x170001bc` come from the kernel's VICE probe (crime
workspace, `software/kernel/r5000.md`). **Established** for the constant scan, **inferred** that no other construction
reaches it.

## Finding the CPU clock

Established in both 4.18 (`0x81004f40` measures, `0x81003208` converts, `0x81003314` prints) and 4.8 (`0x81004d2c`
measures, same addresses for the other two). The routines differ only in the constant and the table: 4.8 uses 66 000 000
(`0x03ef1480`, built at `0x8100321c`) and a 23-entry table ending at 137.5 MHz; 4.9 and later use 66 666 500 and longer
tables:

1. Write Count with 0 and the CRIME timer (`0x14000038`) with 0.
2. Poll the low 32 bits of the CRIME timer until it reaches 23 496 (`0x5bc8`) ticks, then read Count.
3. Repeat four times and average both numbers.
4. Count rate = (constant divided by the CRIME tick average, integer division) multiplied by the Count average. The
   constant is the CRIME timer rate the PROM assumes: 66 000 000 in 4.8, 66 666 500 from 4.9.
5. Round to the nearest value in a built-in table of nominal Count rates. A measured value more than about 4 MHz above
   the table's last entry is used unrounded.
6. Print twice the rounded Count rate in MHz (`0x81003344` formats with a doubled argument; 4.8 doubles before dividing
   by 1 000 000, 4.18 after).

So the PROM's only assumption about Count is that the pipeline clock is twice its rate, for every CPU. **Established.**
There is no Config-based path: EC is not consulted. The table grows by release: 2.3 to 4.0 end at 120 MHz, 4.3 and 4.4
add one entry, 4.7 and 4.8 end at 137.5 MHz, 4.9 to 4.13 at 225 MHz, 4.14 to 4.16 at 250.565 MHz and 4.17 and 4.18 at
501.13 MHz (**inferred** from the entry counts for the sixteen unread images). Every version's table contains 87.37,
90, 97.5 and 100 MHz, so a nominal 100 MHz Count (200 MHz R5000) rounds to exactly 100 000 000 in all of them.

The PROM also appears to keep its own elapsed-time counter from Count at that rate (`0x81003360` reads Count and
accumulates against the stored rate; **inferred**), so a Count that does not match the CRIME timer ratio would skew the
firmware's delays.

## Which versions carry R5000 support, and RAM

- **Banner text** (the version string in each image): 2.3, 3.3, 4.0, 4.3, 4.4 and 4.7 name R4600, R5000 and R10000;
  4.8 to 4.16 name R5000 and R10000; 4.17 and 4.18 name R5K, R7K, R10K and R12K. The banner is a label, not behaviour.
- **First-stage CPU tests** (surveyed for all 18, read in 4.8 and 4.18): 2.3 to 4.8 test only for `0x09`, so any other
  CPU, R5000 included, takes the non-R10000 route. 4.9 and 4.10 test for `0x23`; 4.11 to 4.13 for `0x23` and `0x28`;
  4.14 to 4.18 for `0x23`, `0x27` and `0x28`. **Inferred** for the unread images.
- The firmware CPU-init dispatch (`0x810040c0` in 4.18) prints "Not supported CPU type" and asserts for PRId values it
  has no routine for. The R5000 (`0x23`) has a routine in every version read.
- **RAM:** the memory sizing (CRIME bank registers, see [prom-software.md](prom-software.md)) and the memory
  descriptors contain no CPU test, and no PRId read sits on those paths in 4.8 or 4.18. Nothing in the firmware
  refuses or special-cases an R5000 for any RAM size. Bank 0 must hold a module (the "no SIMM in bank0" error).
  **Established** for 4.8 and 4.18.

## Unknown or not read

- What the POST secondary-cache test does with its result: the body is one index operation with no check, so likely
  nothing (**inferred**).
- The sixteen other images were not read routine by routine. Differences in the R5000 routine bodies between 4.8 and
  4.18 were not diffed beyond the points above.
- Whether the reset-time Config EC and EP are set by the module's mode stream and what values factory modules carry:
  no software read in 4.8, 4.18 or the 6.5.30 IP32boot objects reads them, so no read of those can settle it. Routes
  tried: every Config read site in 4.8 and 4.18 first stage, `post1` and firmware; the IRIX 6.5.30 kernel objects
  (crime workspace). **Unknown: no
  shipped software depends on it.**
