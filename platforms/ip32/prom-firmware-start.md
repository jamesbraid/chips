# O2 PROM `firmware` segment: entry, main sequence, CPU and cache set-up, exception stubs

What the 4.18 `firmware` segment does from its first instruction until it reaches the start-reason dispatch: the entry stub, the
main sequence, the CPU-family choice and the R10000 cache set-up, FlushAllCaches, the cache write-back helper, the four exception
stubs and the dispatch on the start reason. The segment's load map and the firmware-wide overview are in
[prom-software.md](prom-software.md) ("Memory and cache initialisation" and "Boot menu and monitor commands"); the first stage
that reaches this entry is in [prom-sloader.md](prom-sloader.md) and [prom-post1.md](prom-post1.md); the R5000 route is in
[prom-r5000.md](prom-r5000.md). This page adds the details those pages leave out and corrects one grouping (see Review).

Sources and grades: as on [prom-firmware-env.md](prom-firmware-env.md). **PROM 4.18** `firmware` segment (sha256 `11230c35...`),
flat code at `0x81000000`, run-time addresses. **Established** means read in the instructions and re-read in review; **inferred**
means read but not re-read or a reading of what a value means; **model behaviour** is what a run on a QEMU model showed.

## Entry (established, `0x81000000` to `0x810000b8`)

The first word is a branch over the segment header to `0x81000048`. The stub keeps both arguments (`a0` the start reason,
`a1` the battery counter byte that the first stage passes), zeroes `0x8105ffe0` to `0x813fffc0` through the uncached alias
(`0xa105ffe0`), stores 1 at the first-start word (`0x81054260`), `0xa1400000` at the pool-top word (`0x81061830`) and 0 at the
ISA-ready flag (`0x81054264`), sets `sp = 0xa13fc000`, and calls the main sequence with the saved arguments in a loop that never
exits. The zeroing loop calls a library clear routine (`0x81040d28`); its 32-byte stride was not re-read.

## Main sequence (established, `0x81000370`)

1. **Lamps** (`0x81004e98`, argument `0x30`): read the 64-bit MACE ISA control word `0xbf310008`, OR in bits 5:4, clear the bits
   named in the argument, write it back. `0x30` clears both.
2. **CPU and cache set-up** (`0x810040c0`, below).
3. **FlushAllCaches** (`0x81004d18`, below).
4. **Exception stubs** (`0x810242b8`, below).
5. **Status** with bit 22 (BEV) cleared (`0x81022b80` reads, `0x81022b90` writes the value ANDed with `0xffbfffff`).
6. **ISA chips** (`0x81002e84`): the register sequence on [prom-firmware-env.md](prom-firmware-env.md), then the ISA-ready flag set.
7. **Environment** (`0x8100a710`, [prom-firmware-env.md](prom-firmware-env.md)), an empty hook (`0x81000488`), then, when the start
   reason is 0, or is 1 with a second argument other than 1, a hook (`0x81002b00`) and the lamps call again (`0x30`).
8. **The chain** (`0x81000498`): an empty hook (`0x81000490`); `0x81002b30` (the pool of linked tiles in uncached memory from
   `0xa1100000`, inferred to be DMA buffers); `0x8100dde4` (display and console set-up, reads `console`); `0x81016950` (the
   services below); `0x81002708` (video timing); the memory size (`0x81003cec`); the memory clear `0x81007010(0x41400000, size -
   0x1400000)`; the firmware descriptors (`0x81003ebc`); the power-on message (`0x8100df48`). See
   [prom-firmware-memory.md](prom-firmware-memory.md) and [prom-firmware-console.md](prom-firmware-console.md). After the chain a hook
   (`0x81002b18`) and the lamps call run again on the same condition as in step 7.
9. **Halt vectors** (`0x81000530`): read the firmware-vector pointer from the parameter block (`0xa0001020`) and store the first
   stage's flash routines at the vector's `+0x1c` (`0xbfc015f0`), `+0x0c` (`0xbfc0161c`), `+0x10` (`0xbfc01648`), `+0x14`
   (`0xbfc01674`) and `+0x18` (`0xbfc016a0`): EnterInteractiveMode, Halt, PowerDown, Restart and Reboot. The vector stubs themselves
   are in [prom-firmware-arcs.md](prom-firmware-arcs.md).
10. **Start-reason dispatch** (`0x81000848`): a table of eight at `0x8104938c`.

| Start reason | Entry | What runs |
|---|---|---|
| 0 and 1 | `0x81000870` | audio and volume set-up (`0x81000994(0)`), the autoboot check (`0x81039ac0`), the maintenance menu loop (`0x810000e0`, never returns) |
| 7 | `0x81000878` | the autoboot check and the menu loop |
| 2 | `0x81000880` | the menu loop only |
| 3 | `0x81000890` | `0x81000994(1)`, then `0x81000654` |
| 4 | `0x810008a8` | `0x81000994(1)`, then `0x810006d4` |
| 5 | `0x810008c0` | `0x81000994(1)`, then `0x810006f4` |
| 6 | `0x810008d8` | `0x81000768` |

A value of 8 or more returns. None of the routines returns normally (a code path that falls through reaches an assertion at line
`0x251` of the file). The audio step reads the MACE audio doubleword at `0x1f300000` and tests bit 1 (`0x81000910`).

**Services order** (`0x81016950`, inferred: the author's reading of the call sequence, not re-read): exception-record
initialisation, heap, console ring, vector-table copy, an empty hook, the print-lock stub, the configuration tree (root, CPU with
its caches and FPU, the memory node, the serial ports; the display, Ethernet, audio, keyboard, SCSI and PCI installers are in
[prom-firmware-arcs.md](prom-firmware-arcs.md)), the per-CPU stdio state, the three variables `DEBUG`, `VERBOSE` and `_udpcksum`
read as numbers, the memory descriptors, the timeout clear, the restart block, the file table, every node's driver started, the
system id, the console opened, the signals.

## CPU family and caches (established; R10000 read in full)

The family is PRId bits 15:8 (`0x81004e04` reads PRId; an implementation of `0x28` is reported as `0x23`, which folds the
RM52xx onto the R5000). The choice in `0x810040c0` is a table of `0x24` entries starting at family 4:

| Family | Initialiser |
|---|---|
| `0x04` (R4000 and R4400) | `0x81005cc0` |
| `0x09` and `0x0e` (R10000 and R12000) | `0x810062b0` |
| `0x20` to `0x22` (R4600, R4700) | `0x81006170` |
| `0x23` (R5000, RM52xx) | `0x81005770` |
| `0x27` (RM7000) | `0x81006b0c` |
| any other | prints `Not supported CPU type. PRid<impl>=0x%x` and asserts (line `0xe9`) |

Only the R10000 initialiser was read in full here; the others are on [prom-r5000.md](prom-r5000.md) or unread.

**R10000 initialiser** (`0x810062b0`). Reads Config only; it makes no device request.

- Primary instruction cache size `0x1000 << Config[31:29]`, data cache size `0x1000 << Config[28:26]`, secondary size
  `0x80000 << Config[18:16]` (an index of 6 or 7 spins in place). Line sizes: instruction `0x40`, data `0x20`, secondary `0x40`,
  except that with Config bit 13 set the secondary line-size word receives the secondary cache's *size* (the code loads 128 on the
  other path and overwrites it before use). The line masks are the line sizes less one.
- The flush ranges: the instruction-cache loop runs from half of the **data** cache size, the data-cache loop from half of the
  data size, and the secondary loop from half of the secondary size (the words at `0x81060060`, `0x81060064` and `0x81060068`).
  The instruction loop therefore uses the data cache's size, as read.
- The routine table at `0x81060078` is filled with pointers to the R10000's single-operation routines (for example `0x81006628` is
  `cache 0` index invalidate on both ways of the primary instruction cache, `0x810066f0` a hit operation) and, when a secondary
  cache exists, its operations; the pointers for FlushAllCaches (`0x81006518`) and the write-back helper (`0x810068e4`) are stored at
  `0x810600f0` and `0x810600f4`. Which slot holds which operation was not tabulated.

**FlushAllCaches** (`0x81004d18`, ARCS vector entry 34) calls through `0x810600f0`, here `0x81006518`. That routine runs a `cache
0x14` on its own uncached alias (`0xa1006554`, from `0x81006554 | 0xa0000000`) and jumps there, then walks each cache from the top
index down: instruction `cache 0,0(x)`, `cache 0,1(x)`, `cache 0x14,0(x)`; data `cache 1,0(x)`, `cache 1,1(x)`, `cache 0x14,0(x)`; and,
when a secondary cache exists, `cache 3,0(x)`, `cache 3,1(x)`, `cache 0x14,0(x)`. Model behaviour: a run on a model issued 537,642 cache
operations for it, the loop count following from the sizes read above.

**Cache write-back and invalidate** (`0x81004b2c`, address and length). It takes `(address >> 29) & 3`, which can only be 0 to 3, and
tests it against 5 to print a complaint (`0x81049e20`), so the complaint never fires. The start is `(address & 0x5fffffff) |
0x80000000`. It then makes one call per instruction-cache line, per data-cache line and, when a secondary cache
exists, per secondary-cache line, through the table's routines (a routine at `0x81006a40` between the phases was not decoded).

Other CPUs' initialisers (`0x81005cc0`, `0x81005770`, `0x81006170`, `0x81006b0c`), the range write-back variants used by DMA code
and the `not run` cache stubs are not covered here.

## Exception stubs (established, `0x810242b8`)

Four stubs are copied to `0x80000000`, `0x80000080`, `0x80000100` and `0x80000180`, `0x3c` bytes each. Each saves `$1` in a
save word, loads a handler address and calls it with `jalr $27,$26`, then returns with `eret` (stub bytes read as words; not
decoded instruction by instruction). The general-exception stub reads its handler from the parameter-block word at
`0x80001014` and the TLB-miss stub from `0x80001018`; the other two jump to the firmware's own routines. The handler addresses
written there are `0x810175c0` and `0x810176b8` (the values the parameter block also holds, see [prom-firmware-arcs.md](prom-firmware-arcs.md)).
The code flushes the copy with the write-back routine over `0x1c0` bytes from `0x80000000` and the two handler words over `0x80`
bytes at `0x80001014`. The per-CPU exception record (`0x81061838`, `0x200` bytes cleared by a word loop) holds the CPU number and
slot ids; its magic word `0xadacab` is set by `0x810181e0`. The record's frame and stack pointers and the handlers' register
save and cause decode are inferred and not covered here.

## 4.8

The firmware entry and its branch over the header are the same words in 4.8. The memory-size and parameter-block routines
sit at the addresses on [prom-firmware-memory.md](prom-firmware-memory.md). The CPU-family tables were not compared.

## Review (2026-11-23)

The text came from a differential rebuild study (a request trace of a model run and comparisons of stock routines run under an
instruction-level emulator) and was reviewed independently of its author. The reviewer re-read from the 4.18 instructions: the entry
stub's stores and the stack, every call of the main sequence in order (including the lamps argument, the BEV mask, the ISA-chip
call, the reason-dependent hooks, the chain's call order and the memory-clear arguments), the halt-vector patcher and its five
offsets and values, the dispatch table and its targets, the PRId fold and the family table, the R10000 initialiser (all size and
line fields, the bit-13 path, the spin for a large index, the flush-range words and the routine table), the FlushAllCaches routine
and its alias, the write-back routine (the mask that can never equal 5, the address mask, the three loops), the four stub copies, the
two handler words and the flush sizes. About twenty claims were checked.

Corrections made to the proposed text: the proposal listed family `0x04` with the R10000 family; the code sends `0x04` to its own
initialiser (`0x81005cc0`) and only `0x09` and `0x0e` to the R10000 one. The proposal said that only start reason 0 runs the audio
set-up, the autoboot check and the menu; reasons 0 and 1 do, reason 7 skips the audio step, reason 2 runs the menu only and reasons
3 to 6 take the other routines. The grades were changed from the proposal's "seen in the trace" to the code reading, with the cache
operation count marked model behaviour. Not re-read and so graded inferred: the zeroing loop's stride, the services order, the
exception record's contents beyond the clear and the magic word, the stub bodies instruction by instruction, and every initialiser
other than the R10000's. Open items are in [questions/ip32-prom-firmware.md](../../questions/ip32-prom-firmware.md).
