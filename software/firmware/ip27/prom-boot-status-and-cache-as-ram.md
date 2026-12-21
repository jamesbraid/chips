# IP27 PROM boot-status register (FPR0) and the cache-as-RAM phase

Also called: boot status register, BSR, FPR0, floating-point register 0, `$f0`, dirty-exclusive mode, DEX, Dex mode, cache-only phase,
cache-as-RAM, POD stack, PROMDATA window. Applies to the Origin 200, Origin 2000 and Onyx2 node board (Hub, R10000 or R12000).

The PROM has no memory when it starts. It builds a stack out of primary-cache lines that have no memory behind them, and it keeps its
boot state in coprocessor-1 register 0. This page records the bits of that register and the full life of the cache-only phase: when it
starts, whether it can start again, what happens to the cached data when it ends, and what each processor does.

Ratings follow [AGENTS.md](../../../AGENTS.md). **established** here means read in the public IRIX 6.5.7 tree (the IP27 CPU PROM) and written in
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
| 7 | MANUMODE | running with the manufacturing (CC) UART: the system-controller console UART, the manufacturing / console-controller path |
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
| 47:27 | undefined | not defined in the PROM header (IRIX 6.5.7 PROM header) |
| 63:48 | DIP switches | the 16-bit switch word, `0xffff << 48`: the sixteen virtual-and-physical DIP-switch settings |

Bit 0 selects which processor of the node's pair this is, and bit 6 ("system controller passed arbitration") is neither set nor read by the firmware: the election is recorded as the master index in the PROM configuration, not in this bit (a reading of the 6.5.7 source). Bits 0, 2, 4, 5, 6, 9, 12 and 15 are defined but no place that sets them was found in the CPU PROM source; their use is unknown. Bit 26 is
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
3. Bit 1 (DEX) of the status word is set and the stack pointer is set to the window base plus `0x4000` (the 6.156 listing has no slice term here, so both slices of a node get the same stack-pointer value, each in its own cache; the 6.5.7 source reading in the measurements section says slice 1 starts half a stack lower. Unknown: which holds for the 6.5.7 binary; reading its early Dex stack set-up would settle it). The system-controller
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

Cached POD and uncached POD (`run_cached`, `run_uncached`) clear bits 1 and 18 instead. A kernel-context exception drops to an uncached POD mode and does not set bit 1; a normal firmware call made by the running OS does not run the entry sequence, so it does not set the bit again either. The restart-master vector's register initialisation zeroes the status word before bit 1 is set, so a reboot or return to the monitor always shows a clear-to-set transition. The panic-to-POD path (the exception taken while the faulting instruction is inside the PROM) enters the cache-as-RAM POD mode without that zeroing step, so it sets bit 1 onto whatever was there and shows no edge if the bit was already set; it is a halting debugger state the OS does not return from (software expectation: IRIX 6.5.7 IP27 PROM sources, boot entry, exception vectors and the POD re-entry routine).

The bit persists in `$f0` until one of these routines changes it, or until the PROM clears it itself before hand-off (next paragraph). A detector that only samples
the bit as a level cannot tell "still running the original phase" from "re-armed". It needs the edge: a store of zero to the register
(the re-initialisation) followed by a set of bit 1 with the window being rebuilt. Release: 6.5.7 source (established).

The PROM clears bit 1 itself before handing off, at the later of the boot's two switches to uncached execution, so the bit is clear while the loaded kernel runs and a level test is sound on that path. It stays set past the point where the window stops being the live stack, so the bit gives no tight bound on residency (software expectation: reading of the PROM's exit operands in the IRIX 6.5.7 source; no image address recorded). This supersedes the reading that the bit persists set across the kernel hand-off.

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

## Why PROM 6.156 loads from `0xffffffffffff8740` where 6.11 does not

Also searched as: TLB load fault at `0xffffffffbfc38fe0`, bad address `0xffffffffffff8740`, progress `0xa6`, "waiting for a reset to complete", POD mode `0x23`, IRIX 6.5.30 versus 6.5-base firmware.

Read from the shipped IP27 PROM payloads of IRIX 6.5.30 (version 6.156, built 18 November 2003) and IRIX 6.5-base (version 6.11, built 29 April 1998), disassembled at base `0xffffffffbfc00000`.

- **The load.** The faulting instruction is the first one of a small routine at payload offset `0x38fe0` in 6.156: `ld a1,-30912(gp)`. The address is `gp - 0x78c0`, so `0xffffffffffff8740` means `gp` held zero. It is not a computed pointer; it is a `gp`-relative load of a pointer-table slot. Established.
- **What the routine does.** It reads two pointer-table words (`-30912(gp)` and `-30920(gp)`), reads the doubleword at the first pointer, picks the mask `0x800000` if that value is zero and `0x400000` otherwise, and clears that bit in the register the second pointer names. With `gp = 0xc00000001fce5028` (the value the PROM sets later) the slots hold `0x9200000001000020` and `0x9200000001400150`, so the routine tests a word at local register `0x1000020` and clears a bit of the local register `0x1400150`. Established (the table slots read from the flash image).
- **The 6.11 routine.** The 6.11 payload has the same routine at `0x37644` but with those two addresses built inline (`lui` and `dsll32` of `0x9200`, `0x0100`, `0x0140`), so it does not use `gp` at all. Established.
- **Where it is called.** The reset-path code at `0xbfc00800` writes the progress value `0xa6` ("waiting for a reset to complete") to the per-slice progress register and then calls this routine (`0xbfc00f98` in 6.156, `0xbfc00fbc` in 6.11); the progress value `0xb4` failure arm calls it too (`0xbfc00d88`). No instruction on the reset path from `0xbfc00800` to that call writes `gp`: the only writes are at `0xbfc02154` (a helper that loads `0xc00000001fce5028`, entered later) and at `0xbfc05340`. So the 6.156 reset path uses whatever `gp` holds when the processor leaves reset, and the 6.11 path does not depend on it. Established for the code.
- **What a TLB miss does there.** The refill vectors at `0xbfc00200` and `0xbfc00280` jump to handlers that record Cause, EPC and BadVAddr and then call a fatal-error routine with the code `0xf4` (`0xbfc02c3c` to `0xbfc02c40`). Where that routine leads (the POD mode of progress `0x23` is written at `0xbfc053ec`) was not traced. Established for the handler, unknown for the rest.
- **Unknown, and what would settle it.** What `gp` holds on a real processor when it leaves reset, since the 6.156 reset path would fault the same way if it were zero and the PROM runs on silicon. It is not settled by any source held; a model that leaves `gp` at zero reaches the fault, and one that matches the silicon reset state of the general registers would not. A register dump at the first instruction after a real cold reset, or the R10000 manual's statement of GPR reset contents (the manual lists none), would settle it.

## Measurements on PROM 6.156 and the Origin 300 (IP35) window

These are readings of shipped PROM images and runs of them under emulation. None is a read on hardware.

- **One window, split by processor, on the Origin 200 and Origin 2000.** Both processors of a node use the same 32 KiB window at physical `0x10_0000`: processor 0 (slice 0) takes the upper half and processor 1 the lower half, so its stack pointer starts half a stack lower. Boot-status bit 0 selects which. Each processor holds its half in its own primary data cache, so the adjacent halves do not alias (established for the 6.5.7 source; the 6.156 listing's early stack has no slice term, see the Dex set-up above, so the split is a source-versus-image difference).
- **The status register is an FPU register.** Bit 1 is bit 1 of floating-point register 0, written and read with doubleword moves to and from coprocessor 1. It is not a CP0 register.
- **Exit stack, measured on 6.156.** On four boots covering all eight processors of an eight-processor Origin 2000 run under emulation, the stack pointer left the window for the real per-processor stack at node-local `0x1be_0000` and the 64 KiB slots above it, which confirms the 6.5.7 reading down to the slot. At the stack switch the stack pointers `0xc00000001fdefe80` and `0xc00000001fdffe80` translate through wired TLB index 61 (`lo0 0x68016`, `lo1 0x6c016`, page mask `0x1fe000`, so 1 MiB pages to `0x1a00000` and `0x1b00000`) to physical `0x1befe80` and `0x1bffe80`: slot 0 for slice 0 and slot 1 for slice 1 (observed on the emulated run).
- **The window is read after the exit.** On PROM 6.156 the first processor of a node makes 28,673 doubleword accesses to the window after its stack switch, during a memory-test pass (measured under emulation, 2026-09-14). The lines the exit invalidated are what those accesses address. Whether anything the PROM does later depends on what that pass wrote is inferred as no, from IRIX booting on every measured boot; nothing traces what the memory test's result feeds.
- **Fetches from the window.** The PROM never fetches instructions from the window. On IRIX 6.5.30 the OS does, on the second processor at hand-off, well after the PROM's stack switch (observed on the emulated run, not on hardware). On PROM 6.156 the stack leaves the window about 40 s before hand-off in the emulated runs, measured at host load 65 to 122, so the figure is weak.
- **No access reaches memory behind the window on 6.156.** None before the phase latches, none uncached, none after the exit, in the emulated run.
- **Origin 300 (IP35), PROM 6.210.** A bounded reading of the stock IP35 PROM 6.210 listing shows the same boot-status word in FPR 0 and the same bit 1 for the cache-as-RAM phase, set during client-init (at PROM offset `0x1144` from the reset entry) and cleared at the phase's exit points (offsets `0x523c` and `0x5360`, which sit in two routines that both return into PROM code and are reached only from the PROM's execution-mode switch, so once the bit is clear the program counter stays in the flash or the RAM copy until the PROM leaves its own code; reported by one disassembly review and not re-read here: inferred). Both Origin 300 processors run their cold-boot client-init stack and per-processor client-state block at the same physical address as the IP27 window, `0x10_0000`, 32 KiB, and unlike IP27 the window is not split by processor: both processors' state is at the identical address. The listing also uses a fixed stack address inside that window.
- **Origin 300 execution home.** The same listing rewrites the wired TLB pair of the fixed mapped firmware virtual address to physical `0x01a0_0000` and `0x01b0_0000`, spanning 2 MiB. On its first exit path that rewrite precedes both the virtual stack move and the later FPR 0 bit clear. The flash-backed mapping of that virtual address spans `0x1fc0_0000` to `0x1fdf_ffff`, and [the Origin 300 address map](../../../platforms/ip35/address-map.md) also records a PROM copy starting at `0x01a0_0000`. The bit stays set after the two observed virtual stack moves, so the bit alone can outlive the early stack on IP35 as it does on IP27 (inferred for IP35 from the listing). Unknown: every reachable bit transition, the moved stack's physical backing, every access to the early window after the move, and a safe physical release event. A two-processor stock-PROM trace recording each processor's bit, stack pointer, virtual PC, translated fetch address and accesses to `0x0010_0000` to `0x0010_7fff` after the move would settle them. The listing does not prove every boot takes that path, or that all 2 MiB hold a complete copy of the firmware image.
- **Why the RAM copy is reached by a low address.** The PROM runs from its own copy in RAM, which on the Origin 300 its wired mapping places at `0x01a0_0000` and `0x01b0_0000`. Each node's PROM reaches that copy as a low address with node field zero, which means the reader's own memory only until the node takes a node number other than 0. No capture shows the PROM touching the range through a bare address after renumbering, so whether the PROM needs a low address to keep reaching its copy then is unknown. The same low-address range also took 90 memory miscompares on an emulated two-chassis Origin 300 run of IRIX 6.5.30 online diagnostics (`pandora`, CPUs 4 to 7, every address at offset `0x1a0_0000` to `0x1bf_ffff` of its node: 20 on node 0, 70 on node 1), which fits node-1 processors whose node-field-zero accesses to that range reached their own node's memory (inferred; the console does not name each CPU's node). This is a model observation, not a hardware fact.
- **Not yet resolved on the Origin 300.** A two-processor boot on the emulator reports `peer_pled failed: Other CPU on this node died.` early, because the secondary spins in a mutual-exclusion wait on a Bedrock I/O-interface scratch register at `0x40_0150` where each processor sets a per-processor busy bit and a firmware helper clears it. The register is unknown on hardware; whether real Bedrock gives it more semantics (per-processor banking or a doorbell) is unknown and would be settled by a read on hardware or a public driver.
- **Stores to the PROM image in flash on the Octane.** The stock IP30 PROM stores words through KSEG0 to addresses inside its own image in the boot flash, such as physical `0x1fcc1148`. Whether KSEG0 is cacheable at that point, and so whether a write-back cache would absorb the store on real hardware, is unknown. See [the IP30 flash page](../../../platforms/ip30/flash.md).

## Unknown

- Whether PROM 6.156 clears bit 1 at the same point as the 6.5.7 source. Settled by reading the 6.156 node-numbering step for the
  clear of `$f0` bit 1.
- What the hardware does for another processor's access to the window's physical addresses while the lines exist. Settled by the Hub and
  R10000 coherence specifications or a read on hardware.
- The use of bits 0, 2, 4, 5, 6, 9, 12 and 15.
