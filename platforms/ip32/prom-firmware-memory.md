# O2 PROM `firmware` segment: memory size, ARCS memory descriptors, the memory clear, the parameter block and vectors, panic and shared helpers

What the 4.18 `firmware` segment does to size memory from the CRIME bank registers, build and edit the ARCS memory descriptor list,
clear memory with the CRIME transfer engine, set up the system parameter block and the two vector tables, and report an assertion
or panic. The first stage's own sizing and bank programming are on [prom-memory.md](prom-memory.md) and
[prom-post1.md](prom-post1.md); the vector table's target list and the parameter-block summary are on
[prom-software.md](prom-software.md) ("ARCS vectors and the system parameter block"); the start-up order that calls these routines is
on [prom-firmware-start.md](prom-firmware-start.md).

Sources and grades: as on [prom-firmware-env.md](prom-firmware-env.md). **PROM 4.18** `firmware` segment (sha256 `11230c35...`),
run-time addresses. **Established** means read in the instructions and re-read in review; **inferred** means read but not re-read in
review, or a reading of what a value means; **model behaviour** is what a run on a QEMU model showed. The 4.8 segment was spot-checked
where stated.

Ranges, for orientation: memory sizing `0x81003ce4` to `0x81003f04`; descriptors `0x81016410` to `0x81016950`; memory clear
`0x81007010` to `0x810074e8`; parameter block and vectors `0x810174d0` to `0x810175b8`; assert and panic `0x81003f04` to `0x81003fa4`,
`0x8104101c`, `0x8103a678` to `0x8103a7f0`, `0x8103aa38` to `0x8103aa78`; crash hooks `0x81002a60` to `0x81002b30` and `0x8103a628`
to `0x8103a678`.

## Memory size (`0x81003cec`; established)

Reads the eight CRIME bank-control doublewords at `0x14000208`, `0x14000210`, ... `0x14000240` (through `0xb4000208`, one 64-bit
load each, bank 0 first, always all eight). The total starts at 128 MB when bit 8 of bank 0 is set, else 32 MB. Each later bank
whose whole 64-bit value differs from bank 0's adds 128 MB if its own bit 8 is set, else 32 MB; a bank that reads exactly like bank 0
adds nothing (**inferred**: an absent bank reads back as bank 0). The result is a 32-bit byte count, at most 1 GB. Model behaviour: the
model's registers read `0x100`, `0x104`, ... `0x11c`, so the total is `0x40000000`. The callers are the main chain (`0x810004cc`), the
first-free descriptor builder and the configuration tree's memory component. In 4.8 the routine is at `0x81003b4c` with the same first
load (spot check).

`0x81003ce4` returns 0, the byte address of the first FreeMemory range's base before the 8 KB offset below.

## Initial and firmware descriptors (established)

**Initial FreeMemory** (`0x81003e4c`, called once from `init_memory_descriptors`). `size` is the memory size; `limited` is the
signed minimum of `size` and `0x10000000` (the helper `0x81045484`); `pages = ((limited + 0xfff) >> 12) - 2`. Then
`add_free_descriptor(first_free_base + 0x2000, pages, FreeMemory)` and `add_free_descriptor(0, 2, FreeMemory)`. Pages 0 and 1, and
pages 2 up to the first 256 MB, are FreeMemory; memory above 256 MB is not listed. For a 1 GB machine the list afterwards is
`{FreeMemory, 0, 2}` then `{FreeMemory, 2, 0xfffe}`.

**Firmware descriptors** (`0x81003ebc`, called once from the main chain after the memory clear): `split_descriptor_type(0x1000000,
0x100, FirmwarePermanent)`, then `(0x1100000, 0x300, FirmwareTemporary)`, then `(0xd50000, 0x2b0, FirmwareTemporary)`. With 1 GB
the list becomes (type, base page, pages): ExceptionBlock 0/1; SystemParameterBlock 1/1; FreeMemory 2/`0xd4e`; FirmwareTemporary
`0xd50`/`0x2b0`; FirmwarePermanent `0x1000`/`0x100`; FirmwareTemporary `0x1100`/`0x300`; FreeMemory `0x1400`/`0xec00` (model behaviour:
the author's run of the stock routines under an instruction-level emulator; the page bases follow from the arguments above).

## Descriptor list

**Node** (established): 20 bytes from the firmware heap: `+0` type, `+4` base page, `+8` page count, `+12` magic `0x4b45565e`, `+16`
next node address (0 ends the list). The first three words are the ARCS `MEMORYDESCRIPTOR` a loaded program sees; the magic and next are
private. Types: 0 ExceptionBlock, 1 SystemParameterBlock, 2 FreeContiguous, 3 FreeMemory, 4 BadMemory, 5 LoadedProgram, 6
FirmwareTemporary, 7 FirmwarePermanent. A descriptor-dump format (`Descriptor %2d: base = 0x%08lx, pages = %04ld, type = `,
`0x81052da4`) is followed by the type names from `0x81052ddc`, with `Unknown` for any other value. The list head is the word at `0x81061770`; the
list is sorted by base page; arguments are bytes and the node holds pages.

**GetMemoryDescriptor** (`0x81016410`, vector entry 18; established; not run on a model). With argument 0 it returns the head. Otherwise
it reads the word at argument + 12; when that is the magic it returns the word at argument + 16, else 0.

**`init_memory_descriptors`** (`0x81016448`; the first-start word test established). Reads the first-start word `0x81054260`. Non-zero (the
stock boot): clear the head, call the initial FreeMemory builder, then `split_descriptor_type(0x1000, 1, SystemParameterBlock)` and
`split_descriptor_type(0, 1, ExceptionBlock)`. Zero (a restart that kept RAM): rebuild the list from the one the ARCS vector already
holds (inferred: not re-read).

The editing routines were read but not re-read in review (inferred):

- **`add_free_descriptor(addr, pages, type)`** (`0x810167a8`; every insertion goes through it): returns 0 and does nothing for 0 pages;
  `page = (addr + 4095) >> 12`; an empty list or a base below the head's makes a new head; otherwise it walks and stops at the end or
  where `cur.base < page < next.base`, so a node with a base equal to an existing one goes after it. It links the new node before
  checking the allocation, so a failed allocation past the head leaves the rest of the list unreachable.
- **`split_descriptor_type(addr, pages, type)`** (`0x81016568`): finds the node with `base*4096 <= addr < (base+count)*4096`; none prints
  `0x%x does not fall within a valid memory descriptor` and returns 0. At the node's base it adds the tail as a node of the old type and
  retypes the node; elsewhere it adds the tail, adds the new range and shortens the original. It does not check that the range fits in the
  node.
- **`free_descriptor_range(page, pages)`** (`0x81016684`; callers in the loader are not run): retypes the node holding the page to
  FreeMemory (the second argument is never read) and merges every run of adjacent FreeMemory nodes without checking contiguity.

## Memory clear with the transfer engine (`0x81007010`; established for the register sequence)

`clear_memory_mte(start, length)` has one caller, the main chain, with `start = 0x41400000` and `length = memory size - 0x1400000`
(`0x3ec00000` for 1 GB on the model). It does nothing when `crime_revision` (`0x81004d9c`) is 0 (the CRIME ID read is the only request) or
when `length` is 0. Otherwise it loops over windows: `want = length` when `length < 0x20001`, else `0x20000`; the window mapping
routine (`0x810072b0`) returns the bytes mapped; `chunk = min(want, mapped)`; wait for room for 5 slots (`0x81007418`); then 32-bit stores to
the engine (base word at `0x810551d0`, value `0xb5000000`): `+0x3030` the start, `+0x3038` start + chunk - 1, `+0x3018` 0, `+0x3008`
`0xffffffff`, `+0x3800` `0x11` (the command); then the empty-wait stub (`0x81007220`: one read of `+0x4000`, then it returns because
its wait condition cannot be false); `length -= chunk`, `start += chunk`. The engine register meanings are on the CRIME page
([devices/crime/README.md](../../devices/crime/README.md)); the request order in a window is: window mapping, the page-table writes, the
five-slot status read, the five register writes, the stub's status read. Model behaviour: 8032 windows on the model, the last ending at
`0x7fffffff`.

- **Window mapping** (`0x810072b0`, `(addr, len, 0x700, out)`; inferred: not re-read). `end = addr + len - 1`; `first = addr >> 12`, `last = end >>
  12`; `*out = 0`; an odd `first` is rounded down and `*out = 0xfffff000`; when `end - (first << 12) >= 0x20000`, `last` is clamped to the
  `0x1ffff` boundary; wait for `(last - first) >> 1` slots; then for `first` stepping by 2 while `first <= last`, a 64-bit store at the
  engine's page table (`+0x1000 + 0x700 + slot*8`, slot `(first & 0x1f) >> 1`) of `0xffffffff` in the upper word and `0x80000000 |
  (first + 1)` in the lower, adding `0x2000` to `*out` each time.
- **Wait for room** (`0x81007418`; established for the register and the shift): reads the 32-bit status at `+0x4000`; free slots are
  `64 - ((status >> 18) & 0x7f)`; while free is below the wanted count it delays 1 us and reads again.
- **`mte_pending_bytes`** (`0x810071b0`; established for the bit tests; no caller found) and a not-busy stub (`0x810074e0`, returns 0): the
  routine returns `0xffffff` if the stub is non-zero (never); otherwise it reads the status: bit 25 set gives 0, else `((status >> 18) &
  0x7f) * 256 + 768`.

## Parameter block and vector tables (established)

**Where.** The system parameter block is at `0xa0001000` (physical `0x1000`, written uncached), the firmware vector at `0xa0001800`
(35 words) and the private vector at `0xa0001c00` (13 words).

**`copy_arcs_vector_tables`** (`0x81017514`). Only when the first-start word `0x81054260` is non-zero. In order: copy 140 bytes (35
words) from the firmware vector source table (`0x81058840`) to `0xa0001800`; copy 52 bytes (13 words) from the private source
(`0x810588cc`) to `0xa0001c00`; call `build_spb`; then store `+0x14` the general-exception handler `0x810175c0`, `+0x18` the TLB-miss
handler `0x810176b8`, `+0x1c` the firmware vector length `0x8c`, `+0x20` the vector `0xa0001800`, `+0x24` the private vector length
`0x34` and `+0x28` the private vector `0xa0001c00`.

**`build_spb`** (`0x810174d8`), stores in this order, uncached:

| Offset | Width | Value | Meaning |
|---|---|---|---|
| `+0x00` | 32 | `0x53435241` (`SCRA`) | signature |
| `+0x04` | 32 | `0x48` | length |
| `+0x08` | 16 | 1 | version |
| `+0x0a` | 16 | 10 | revision |
| `+0x0c` | 32 | 0 | restart block |
| `+0x10` | 32 | 0 | debug block |
| `+0x2c` | 32 | 0 | adapter count |

Bytes `+0x30` to `+0x47` (the length says `0x48`) are not written here. The handler words at `+0x14` and `+0x18` were already
written by the exception-stub copy ([prom-firmware-start.md](prom-firmware-start.md)); this routine writes the same values again, and a
loaded program may overwrite them to take exceptions. The SPB's adapter count is 0 while the private vector's adapter query (entry 9,
`0x810174d0`) returns 3.

**Vector targets.** The firmware vector's 35 targets in the 4.18 source table, and the private vector's 13, are the lists on
[prom-software.md](prom-software.md); both were re-read against the table bytes in this review and agree (entry 7 `0x81000578`,
34 `0x81004d18`; private entry 12 `0x81017e1c`). The role of private entries 1, 2 to 4, 8 and 11, and the meaning of the length `0x48`,
need a program that reads them (a loader or kernel image run on a model): unknown from the firmware alone. In 4.8 the vector copy
uses the same lengths (spot check of the `0x8c` constant).

## Assertion and panic (established for the strings and the flow read)

- **`assert_fail(expr, file, line)`** (`0x81003f5c`): `sprintf` into a 128-byte stack buffer with `assertion failure (%s) in file %s at
  line %d\n` (`0x810499a8`), then `panic` with that buffer as the format. Not run on a model.
- `0x81003f04`: formats four words with `%08x %08x %08x %08x\n` (`0x81049990`) and writes them raw; no caller.
- **`abort_trap`** (`0x8104101c`): a `break` with code 1 and a return; called by the console receive handler and the panic notice.
- **`panic(fmt, a1, a2, a3)`** (`0x8103a76c`): reads the count word `0x81072114` and stores count + 1. Count 0 (first panic): write
  `\r\nPANIC: ` raw, print the message through the buffered console writer, write a newline, run the panic notice, return. Count 1 (a
  panic during the notice): write `\r\nDOUBLE PANIC\n` and spin. Count 2 or more: spin without printing.
- **`panic_notice`** (`0x8103a6e0`): when the parameter block's debug-block word (`0xa0001010`) is non-zero it calls `abort_trap`. It prints
  `\n[Press reset or ENTER to restart.]`, reads characters until one is line feed or carriage return, stores 0 in the panic count, calls
  the EnterInteractiveMode stub (`0x81000578`) and returns. The string `quiet` (`0x81052ac0`) is passed to `abort_trap` and never used.
- **Small ones** (inferred): `current_cpu_number` (`0x8103a678`, private vector entry 10) returns 0, and `0x8103a680` to `0x8103a6a0` are
  unreferenced return stubs; `0x8103a6a0` closes descriptors 0 to 19 and has no caller; `0x8103aa38` seeks and prints `offset=0x%x
  0x%x\n`.
- **Crash hooks** (inferred): `0x81002a60`, `0x81002ab0`, `0x81002af0`, `0x81002b00` and `0x81002b18` return at once (the last two run once each
  around the main chain); `0x81002a68` and `0x8103a628` print `CRASH calling cpu_savecfg\n` and spin; `0x81002ab8` prints `CRASH calling
  ecc_error_decode\n` and spins.

## Shared hardware helpers (established unless noted)

- `read64_split(addr)` (`0x81004d70`): one 64-bit load, returned high word first. `write64_join(hi, lo, addr)` (`0x81004d84`): one 64-bit
  store of `hi << 32 | lo`. A second copy of this pair and of `crime_revision` at `0x81006280` has no caller (inferred).
- `crime_revision()` (`0x81004d9c`): one 64-bit load of the CRIME ID register (`0xb4000000`), low nibble.
- `io_sync_stub` (`0x81004dac`): three 64-bit loads into register zero, in order: CRIME control (`0xb4000008`), the memory-control register
  (`0xb4000200`), the MACE ISA control word (`0xbf310008`); called after RTC and ISA accesses.
- `set_leds(clear)` (`0x81004e98`): 64-bit read of `0xbf310008`, OR `0x30`, AND NOT `clear & 0x30`, 64-bit store. It returns without undoing its
  `0x40`-byte frame (the stack restore follows the `jr`), so each call leaves the stack `0x40` bytes lower.
- `toggle_leds_delay` (`0x81004e6c`) and the two blink-forever routines (`0x81004e34`, `0x81004e50`, which store `0x400` or `0x800` to the
  CRIME control register first) (inferred: not re-read); the delay count starts at `0x0008000000000000`, so a call does not return in
  practice.
- `delay_us(n)` (`0x81006240`; established): store 0 to the CRIME timer (`0xb4000038`, 64-bit); target `n * 66` (`0x42`) as a signed
  32-bit product; load the timer until `target - low word (signed) <= 0`. A copy at `0x81006fd0` is the same code, used by the one-wire and
  Ethernet code. `delay_ms(ms)` (`0x81017de0`): `delay_us(ms * 10000)` (shifts and adds), i.e. ten milliseconds per millisecond as the code
  stands. In 4.8 the multiply by `0x42` is at `0x81006030` (spot check).

## Unknown

- The roles of private vector entries 1, 2 to 4, 8 and 11, and of the parameter block's length `0x48`.
- Whether a real transfer engine finishes each window before the next stage runs; the code waits only for the five-slot status.

## Review (2026-11-23)

The text came from a differential rebuild study (request traces of a QEMU model run and comparisons of stock routines run under an
instruction-level emulator on recorded inputs) and was reviewed independently of its author. The reviewer re-read from the 4.18
instructions: the memory-size routine (the load order, the 32 and 128 MB rule, the equality skip), the initial FreeMemory builder and
the three firmware range calls with their arguments, GetMemoryDescriptor and the magic, the first-start test in
`init_memory_descriptors`, the memory clear (the start and length arguments, the `0x20000` chunking, the five stores and their
offsets, the engine base word, the wait routine's shift, the stub's unreachable branch and the pending-bytes bit tests), the vector
copy (both sizes, the six stores after `build_spb`), `build_spb` (every store and width), all 35 firmware-vector and 13
private-vector words against the table, the assertion, panic and notice flows and their strings, `set_leds` and its stack leak,
the four hardware helpers, `delay_us` and `delay_ms`, and the 4.8 sites named above. About thirty claims were checked: none was
wrong.

Corrections and regrades: the descriptor type names start at `0x81052ddc`, after a dump format at `0x81052da4` (the proposal said the
strings at `0x81052da4` name the types); everything shown only by a model trace or an emulator replay is now graded from the code or marked
model behaviour; the author's fixture counts, module-map names and the verification section were dropped. Not re-read, so graded
inferred: the three descriptor editing routines, the window mapping routine, the crash hooks, the small routines and the blink loops. Open
items are in [questions/ip32-prom-firmware.md](../../questions/ip32-prom-firmware.md).
