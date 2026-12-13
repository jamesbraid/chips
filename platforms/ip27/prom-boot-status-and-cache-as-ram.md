# IP27 PROM boot-status register (FPR0) and the cache-as-RAM phase

Also called: boot status register, BSR, FPR0, floating-point register 0, `$f0`, dirty-exclusive mode, DEX, Dex mode, cache-only phase,
cache-as-RAM, POD stack, PROMDATA window. Applies to the Origin 200, Origin 2000 and Onyx2 node board (Hub, R10000 or R12000).

The PROM has no memory when it starts. It builds a stack out of primary-cache lines that have no memory behind them, and it keeps its
boot state in coprocessor-1 register 0. This page records the bits of that register and the full life of the cache-only phase: when it
starts, whether it can start again, what happens to the cached data when it ends, and what each processor does.

Ratings follow [AGENTS.md](../../AGENTS.md). **established** here means read in the public IRIX 6.5.7 tree (the IP27 CPU PROM) and written in
our own words. The shipped PROM 6.156 binary used by [prom-multiprocessor-start.md](prom-multiprocessor-start.md) and
[prom-node-numbering.md](prom-node-numbering.md) was not re-read for this page. Where those pages record a fact this page repeats
(poll count 200,000 for the pair check, the 32 KiB window at physical `0x100000`), they agree. Everything else here is
**established for 6.5.7 source** and **inferred** for 6.156.

## What the register holds

Each processor keeps its own copy in FP register 0 (`$f0`, source name `BR_BSR`). At every entry the PROM zeroes all FP registers, reads
register 0 back, writes `0xa5a5a5a5a5a5a5a5` as a coprocessor-1 test and reads it back, then leaves register 0 zero. The other registers
the PROM keeps its state in are:

| Register | Held value |
|---|---|
| `$f0` | boot status (this page) |
| `$f1` | no-fault handler address |
| `$f2` | assembly exception handler address |
| `$f3` | console device for the PROM's C library |
| `$f4` | IOC3 UART base address |
| `$f5` | system-controller (ELSC) data-area address |
| `$f14` to `$f22` | stash of error registers saved before the PROM clears them |

A few bits are copied from the node's master processor to its slave through the Hub's performance-counter registers `MD_PERF_CNT2..5`
(20 bits each): the switch bits and bit 17, the memory-test bit, bits 19 to 22, and bit 25. Bit 1 is never copied.

## Bit map

Bit numbers are shifts. Names and comments are the source's. Release: IRIX 6.5.7 source (established).

| Bit | Name | Meaning |
|---|---|---|
| 0 | CPUNUM | CPU number bit |
| 1 | DEX | dirty-exclusive cache mode: stack and PROM data are cache-resident |
| 2 | UNC | uncached memory mode |
| 3 | PODDEX | stop in Dex-mode POD (the PROM's diagnostic monitor) |
| 4 | PODMEM | stop in cached POD |
| 5 | NVRAM | NVRAM contents are legitimate |
| 6 | SYSCTLR | system controller passed arbitration |
| 7 | MANUMODE | running with the manufacturing (CC) UART |
| 8 | NODIAG | no diagnostics |
| 9 | ABDICATE | already been master |
| 10 | MEMTESTS | memory tests requested |
| 11 | INITCONFIG | KLCONFIG initialised |
| 12 | (unused) | |
| 13 | GDASYMS | use the global-data-area symbol table as well |
| 14 | KREGS | display kernel NMI registers |
| 15 | (unused) | |
| 16 | VERBOSE | verbose boot messages |
| 17 | DIPSAVAIL | the system controller's switch settings are available |
| 18 | KDEBUG | kernel debug |
| 19 | POWERON | this reset was a power-on |
| 20 | LOCALPOD | stop in local POD |
| 21 | GLOBALPOD | stop in global POD |
| 22 | ALLPREM | all nodes have premium DIMMs |
| 23 | DBGNOT0 | debug switches are non-zero |
| 24 | COARSEMODE | coarse region size in use |
| 25 | PART | partitioned machine |
| 26 | NETCONFIG | network (SN0net) fully configured |
| 63:48 | DIP switches | the 16-bit switch word, `0xffff << 48` |

Bits 0, 2, 4, 5, 6, 9, 12 and 15 are defined but no place that sets them was found in the CPU PROM source; their use is unknown. Bit 26 is
set at the end of node numbering ([prom-node-numbering.md](prom-node-numbering.md)). The IO6 monitor that the PROM loads reads the same
register with its own meanings for some bits; those are not recorded here.

Release: whether PROM 6.156 uses the same bit positions is **inferred** from the shared header lineage; the binary was not checked.

## The cache-only phase

### Start (every processor, independently)

1. All FP registers are zeroed, which clears the status word. The PI cache-alias size register is set to 1. The real-time counter is started.
   Caches are invalidated.
2. Progress code 0x2a (`PLED_MAKESTACK`). The PROM builds cache tags for the 32 KiB window `PROMDATA`: virtual `0xa800000000100000`,
   physical `0x100000`. Each line is marked valid, dirty and exclusive, with a deliberately "inconsistent" tag, and no memory access
   happens. The routine's own rule is that this data must never be written back to memory and must be cleaned by invalidating the
   data cache.
3. Bit 1 (DEX) of the status word is set and the stack pointer is set to the window base plus `0x4000`. The system-controller
   driver's work area is the second half of the window.
4. Progress 0x2b, then the C `main`.

Each processor of each node does this at the same time. The first point where one processor looks at another is the pair check in
`main`, after the stack exists ([prom-multiprocessor-start.md](prom-multiprocessor-start.md)).

### What runs in it

`main` runs from the node's own flash (`0x1fc00000`, mapped uncached) with the cache-resident stack. In order: pair arbitration and a
node barrier, system-controller and NVRAM reads, switches, console, Hub NI, interrupt test (progress 0x5c, `PLED_TEST_INTS`), memory
sizing and test, then the PROM-text copy. A cache flush is unsafe while the phase is on: the NMI-in-PROM handler tests bit 1 and skips its
own flush when the bit is set.

### Leaving it (normal boot)

1. The node's master copies the PROM text from its own node's flash into node-local RAM; both processors then switch their code mapping to
   the uncached RAM copy (`tlb_ram_ualias`). The system-controller work area and console structures are first moved to uncached memory so
   they stay usable if the PROM goes back to Dex mode.
2. A jump routine then moves each processor to a new, empty RAM stack and invalidates the data and secondary caches as part of the jump.
   The invalidate does not write back: the cache-resident window and the old stack are gone, and nothing carries across except the
   function arguments. The new stack is `IP27PROM_STACK_A` (`0x1be0000`) or `IP27PROM_STACK_B` (`0x1bf0000`) in node-local RAM, 64 KiB apart.
3. Bit 1 is **still set** after this. It is cleared later, in the node-numbering step, after the processor is on the uncached RAM copy
   and has flushed and invalidated the instruction, data and secondary caches, just before the coarse-mode change and the node-ID
   change. Between 2 and 3 the bit is set but the window holds nothing.

So the bit is not a precise "cache-resident data is live" flag. A model that wants to know when the cached stack stops being used must
look at the jump to the RAM stack, not at the clear of bit 1.

### Can it start again?

Yes. The phase is not one-shot. The Dex set-up rebuilds the cache lines, sets bit 1 and clears bit 18 (KDEBUG). It runs from:

- the reset vector itself;
- the restart-master vector (`0x1fc00008`, used by the OS or monitor to reboot or to return from the monitor), after it re-initialises
  the processor (which zeroes the FP registers), the TLB and the Hub;
- every entry into POD mode in Dex form, including the restart-to-POD and flash-LED vectors, a panic taken while in the PROM, and an NMI
  whose exception address is in the PROM (that handler skips its cache flush when bit 1 is already set).

Cached POD and uncached POD (`run_cached`, `run_uncached`) clear bits 1 and 18 instead.

The bit persists in `$f0` until one of these routines changes it; nothing else clears it at the hand-off. A detector that only samples
the bit as a level cannot tell "still running the original phase" from "re-armed". It needs the edge: a store of zero to the register
(the re-initialisation) followed by a set of bit 1 with the window being rebuilt. Release: 6.5.7 source (established).

### Slaves and parked processors

- A slave (the processor that lost the pair arbitration) runs the same `main` path with the same cache stack and the same barriers.
- After node numbering it parks in the launch loop, run from flash with no stack. The loop polls its launch block, found through the
  node's directory entry, and the Hub interrupt `IP27PROM_INT_LAUNCH` (10 for slice A, 11 for B), and blinks progress 0x45
  (`PLED_LAUNCHLOOP`). By then bit 1 is already clear and the window is not used.

### Per node

Each node's processor pair runs the phase on its own over the same node-local physical window. Nothing in the PROM addresses another
node's window. After the phase, node barriers are `hub_barrier()` (the pair) and `global_barrier()` (all nodes).

## Progress codes around the phase

`0x5e` reset ok, `0x5f`/`0x60` I2C reset, `0x2a` make stack, `0x2b` main, `0x0d` in main, `0x24` pair arbitration, `0x28` barrier,
`0x38` barrier done, `0x59` error-checking enable, `0x5c` Hub interrupt test, then the memory tests, `0x3c`/`0x3d` jump to uncached RAM,
`0x40`/`0x41` stack in RAM, `0x3e`/`0x3f` jump to cached RAM, `0x45` launch loop. Code 0x5c is posted regardless of the diagnostic level;
the interrupt diagnostic after it runs only when diagnostics are on (local master first, then the slave, with a barrier after each).

## Unknown

- Whether PROM 6.156 clears bit 1 at the same point as the 6.5.7 source. Settled by reading the 6.156 node-numbering step for the
  clear of `$f0` bit 1.
- What the hardware does for another processor's access to the window's physical addresses while the lines exist. Settled by the Hub and
  R10000 coherence specifications or a read on hardware.
- The use of bits 0, 2, 4, 5, 6, 9, 12 and 15.
