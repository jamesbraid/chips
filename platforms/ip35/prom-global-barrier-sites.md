# IP35 PROM: the global barrier routine and the places the boot calls it

The master's boot calls one barrier routine, `0x1fc5ea08`, ten times with a source line number as its argument; this page lists the sites, what the routine does on the master, and the order of the master's steps between the NASID walk and the first barrier after it. The barrier's wait loop and delay are on [the L1 link and delay-loop page](prom-l1-link-and-delay-loop.md), the lead test on [the lead-test page](prom-lead-test-and-shared-uart.md), the route and NASID steps on [the MetaRouter page](metarouter-route-and-roles.md) and [the NASID page](nasid-numbering.md).

Labels as in [AGENTS.md](../../AGENTS.md). Addresses are of the unpacked `ip35prom` segment of SGI Version 6.210 (sha256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`, load address `0x1fc00000`). Everything here is read from instructions; nothing was run.

## Call sites (established)

`li a0,N` before each `jal 0x1fc5ea08`:

| Line number N | Call site | Where in the boot |
|---|---|---|
| 4315 | `0x1fc60c04` | first barrier after discovery |
| 4348 | `0x1fc60c70` | second, still before the NASID walk |
| 4823 | `0x1fc611e8` | after node-ID distribution |
| 4928 | `0x1fc6139c` | later in the same master routine, after 4823 |
| 5089 | `0x1fc61550` | later in the same master routine, after 4928 |
| 5300 | `0x1fc61914` | after 5089, the last call site in this routine |
| 7714, 7715 | `0x1fc5bad4`, `0x1fc5bb28` and again `0x1fc5bd7c`, `0x1fc5bd98` | pairs of sites in routines at `0x1fc5babc` and `0x1fc5bd6x`; each pair surrounds a delay (1000 times the value returned by `0x1fc6b5d0`) and a lead-only call to `0x1fc578ec` |

The text of the message the routine prints is `Global barrier (line %d)` (hardware path: `HW Global barrier (line %d)`, `... passed ...`, `... failed ...`; failure: `> Global barrier failed at line %d node %d`). The strings sit around file offset `0x6f46a` to `0x6f4e3`.

## What the routine does (established)

1. It calls the lead test (`0x1fc68f64`) first and returns at once when the CPU is not a lead (`0x1fc5ea14`, branch at `0x1fc5ea30`).
2. If bit 41 of a 64-bit word reached through a global pointer (`gp - 32488`) is set, it prints `HW Global barrier (line N)` and waits on a hardware barrier through `0x1fc5860c` with the argument `0xee6b280` (250,000,000); on success it clears the bits it set and carries on, on failure it jumps to `0x1fc5ed28`. Which register that word is, and whether the hardware path is ever taken on a stock board, were not read.
3. Otherwise it prints `Global barrier (line N)` and goes to the software barrier. The master (the second lead test at `0x1fc5eab8`, plus bit 0 of a second global word) writes its own word with the line number in bits above 19 and bit 13 set (`0x1fc5eaf8`), then walks the discovery table from entry 1 in 1 KiB records. For each record of kind 1 (hub) whose flag word at `+0x24` has neither bit 16 nor bit 28 set, it calls the wait `0x1fc44758` with argument 1 (the **set** pass), and prints a progress line when bit 30 of the same flag word is set. It then clears bit 13 of its own word and makes a second pass over the same records with argument 0 (the **clear** pass, `0x1fc5ec24`). Routers are never waited for.
4. A non-master lead takes the other branch (`0x1fc5ec70`): it writes its own word and calls the wait on its own entry.

So each barrier is a set pass over every non-headless hub followed by a clear pass, in discovery order. The mechanism and the wait's per-poll delay are the ones on the pages linked at the top.

## Order of the master's steps after the walk (established)

From the calls of the master's routine (`0x1fc60df0` to `0x1fc61130`) and the message strings they print:

| Step | Call | Text printed |
|---|---|---|
| NASID calculation | `0x1fc60e48` calls `0x1fc5d63c` | `Calculating NASIDs`; failure `NASID calculation failed` |
| NASID offset and region size | `0x1fc60e58` to `0x1fc60f80` | `NASIDOffset` warning, `Setting region size` when a number is 64 or more |
| Topology printout | `0x1fc60fc0` calls `0x1fc5e160` | `Master System Topology Graph` (that `0x1fc5e160` is the printer rests on the adjacent string; **inferred**) |
| Route calculation | `0x1fc60fc8` calls `0x1fc5d450` | failure `Router table calculation failed` |
| Route table distribution | `0x1fc60fd8` calls `0x1fc5cff0` | `Distributing routing tables`; failure `Router table distribution failed` |
| Two helpers at `0x1fc61060` and `0x1fc61088` | `0x1fc5cf3c`, `0x1fc5ce88` | not read |
| Node-ID distribution | `0x1fc610a8` calls `0x1fc5cc60` | `Distributing NASIDs`; failure `Node ID distribution failed` |
| Barrier 4823, then later 4928, 5089, 5300 | sites above | as above |

The offset add, the 64-or-more branch, the headless-hub marking loop (`0x1fc61000` to `0x1fc610a4`) and the routine `0x1fc578ec` called between 7714 and 7715 (called from `0x1fc5bb0c`, `0x1fc5bc30` and `0x1fc5bd84`; that it is the CPU-less node initialiser rests on the nearby string `Intializing any CPUless nodes`, **inferred**) were read as code only and not exercised.

## Sources

- SGI Version 6.210 IP35 CPU PROM, routines named above.
