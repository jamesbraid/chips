# PIC1: does software read a register before writing it, and what the first writes imply

The PIC1 register table gives every register a reset value of unknown. This page records what the held software could say about reset values: the first access to each register on the power-on path,
and whether any value is read before it was written. Short answer: none is, so no reset value can be rated inferred from the code.

Labels are **established**, **inferred** and **unknown** per [AGENTS.md](../../AGENTS.md). Tag **[binary]**: the three R3000-board PROMs (4.0.1 Rev C 070-8088-xxx, Rev D 070-8088-002, 070-8086-002; addresses are
Rev C's unless named), the IRIX 5.3 IP12 `kernel.o` and the Indigo field diagnostic `hw_field.ide` ([sources](../../references/ip12-binaries.md)). Nothing was measured on a board. No IRIX source was read.

**Method.** A linear scan of each disassembly followed constants built with `lui`, `ori` and `addiu` and listed every load and store whose address falls in `0x1fa00000` to `0x1faaffff`, in address order; the first
accesses of the power-on path were then read by hand. The scan misses an access through a base held in memory or built across a call, so a negative result below is "none found", not "none exists".

## The PROM's power-on path

The reset vector jumps to `0xbfc00200`. The accesses to PIC1 before the first call out of the start-up code, in execution order (Rev C, 070-8088-xxx. Rev D repeats them at other addresses. 070-8086-002 does not make the same accesses: it starts with a `parity_clear` store and the `0xc00` store, with no `dabr` probe):

| Address | Access | Value used? |
|---|---|---|
| `0xbfc00214`, `0xbfc00218` | word store `0x0f`, then byte load, at physical `0x1faa0000` (`dabr`, offset `0xa0000`) | the byte must read 0 to continue; otherwise the code stores `0x200` to `cpuctrl` in a loop (a reset request) |
| `0xbfc00234`, `0xbfc0023c` (error path only) | `cpuctrl` load, then store `0x200`, looping at `0xbfc00244` | taken only when the byte at `0x1faa0000` reads non-zero |
| `0xbfc00250` | `parity_clear` store of 0: the first `parity_clear` store, and the second PIC1 register store (after the `dabr` probe at `0xbfc00214`) | no |
| `0xbfc00258` | `cpuctrl` load | **no**: the loaded register is never used; the load flushes the `parity_clear` write. It is the first `cpuctrl` access on the zero path only; on the nonzero path it is the load at `0xbfc00234` |
| `0xbfc00264` | `cpuctrl` store `0x0c00` (the whole word: `slave` and `mpr` set, everything else clear) | |
| `0xbfc0026c`, `0xbfc0027c` | `cpuctrl` loads | no, flushes |
| `0xbfc00274` | `parity_clear` store of 0 | |
| `0xbfc00284` | `cpuctrl` load, ORed with a mode value and stored at `0xbfc002cc` | yes, but after the `0x0c00` store |
| `0xbfc002a4` | `sysid` load | yes: bits 8:6 are the revision (the PROM sets `refresh` when it is nonzero) |
| `0xbfc00730` to `0xbfc00778` (called from `0xbfc00310`) | `memcfg0` store `0x0f000f10`, `memcfg1` store `0x0f200f30`, then a read-modify-write of `cpuctrl` that clears `mpr` | the read follows the `0x0c00` and `0xbfc002cc` stores |
| `0xbfc00bd8` (the one-halfword memory-bank setter) | `memcfg` read-modify-write | after the stores above |
| `0xbfc00f1c`, `0xbfc00f2c` | `gio_burst` store 1, `gio_delay` store 242 | |

070-8086-002 starts with a `parity_clear` store and a flush read and has no `0x1faa0000` probe. **Software expectation [binary]** for the sequence.

So, on the continuing path, the first PIC1 register store is the `dabr` probe at `0xbfc00214` and the first `parity_clear` store is at `0xbfc00250`, and the only reads that precede the first store to the same register are value-discarded loads of `cpuctrl` (and `sysid`, which is read-only). No path reads a writable PIC1 register and uses what it got before writing it.

## Everything else

- **Kernel.** `kernel.o` loads `cpuctrl` 26 times, `sysid` twice (`0x39cc`, `0x4568`), `memcfg0` and `memcfg1` once each (`0x241c`, `0x242c`) and the three parity registers; the scan found constant-address stores only to
  `parity_clear`, `gio_burst` and `gio_delay` (its `cpuctrl` stores use a base the scan did not follow). It runs after the PROM has written all of these, so its reads show the PROM's values, not reset values.
- **Diagnostic.** `hw_field.ide` reads `mode` once (`0x800a5278`, the save before its test), reads `cpuctrl` 49 times, and reads `memcfg0` and `memcfg1` (`0x800b38f0`, `0x800c4c1c`).
  Every one of these follows PROM initialisation. A read after firmware initialisation is not a reset value; it can only rule values out.
- **Registers never written by held software.** `refresh_timer` (`0x1fa10100`), `gio_slot0` and `gio_slot1` (`0x1fa20000`, `0x1fa20004`) are written by no PROM or kernel path found; only the diagnostic touches `gio_slot1` (`0x800ad8e8`). `mode` is never written (the header marks it read-only and calls it the reset configuration). **Inferred**: refresh works from `cpuctrl.refresh` and the register's reset
  state, since no software programs the timer; the GIO option slots work for the PROM's probes in their reset state. The reset values themselves stay unknown; the constraint is only that they permit that.

## What the first writes imply

- **`cpuctrl`.** The first full-word store sets `slave` and `mpr` and clears the other 14 bits, among them `gfx_reset_n` (bit 15, active low), so the first store asserts the graphics reset. The PROM's start-up
  code never sets bit 15; the graphics scans do. The PROM therefore makes no assumption about the previous state of any `cpuctrl` bit. **Software expectation [binary]**; it gives no reset value.
- **The flush read.** The PROM follows its PIC1 stores with a `cpuctrl` load, and on the zero path the first such load (`0xbfc00258`) comes before any store to `cpuctrl`. It must complete without a bus error from reset. **Inferred**: no document
  states it; a read that raised a bus error would enter the exception vector at that instruction.
- **`sysid` and `mode`.** Read-only registers that report the board's straps. Their values are board constants, not reset defaults. The schematic's sheet 8 is not held in the Library (searched by number and title),
  so which pins feed them is **unknown**. (Sheet 8, the PIC1 sheet, is now readable in the Library's scan of the schematic: it shows `CPU.FPPRES-` entering PIC1 but no pin I could identify as a `mode` or revision strap.)

## Register by register (2026-12-09)

Re-scanned on 2026-12-09 for the whole `0x1fa00000` window in the three PROM images, the 5.3 `kernel.o` and the graphics drivers, following `lui` bases ten instructions ahead and keeping
the enclosing function name. The first accesses agree with the table above, and no PROM image reads a writable register and uses the value before the PROM has written it. A "flush" is a load whose result is thrown
away. Rev C addresses unless named; Rev D repeats the order at shifted addresses; 070-8086-002 does not (see the notes in the table). [binary, established for the access order; nothing was measured on a board]

| Register | First access in the PROM | Value read before first write? | Reset value |
|---|---|---|---|
| `cpuctrl` | flush load `0xbfc00258` (070-8086-002: `0xbfc00218`), then the whole-word store `0x0c00` at `0xbfc00264` | read first, value discarded; every value-using read follows the store | unknown |
| `mode` | one read, `0xbfc15a20`, for the start-up banner | read-only strap, no write exists | unknown (a board constant, not a reset default) |
| `sysid` | read `0xbfc002a4` (070-8086-002: `0xbfc00250`) | read-only, no write exists | unknown (board constant; the PROM branches on `rev` being nonzero, 1 or 2) |
| `memcfg0`, `memcfg1` | stores `0x0f000f10` and `0x0f200f30` (`0xbfc00740`, `0xbfc0075c`) | **written first**; every read is later | unknown, never seen |
| `parity_clear` | store of 0 at `0xbfc00250`, the first `parity_clear` store (the `dabr` probe at `0xbfc00214` precedes it) | write-only | not applicable |
| `parity_error`, `parity_addr_cpu`, `parity_addr_dma` | first read at `0xbfc02654`, `0xbfc026b4`, `0xbfc026d4` | **cleared first** by the `parity_clear` stores above; the kernel reads them only after an error | unknown, never seen |
| `dabr` | word store `0xf` at `0xbfc00214`, then byte load at `0xbfc00218` (absent from 070-8086-002: its first access is the store at `0xbfc06ea4`) | **written first**; the byte read returns what was stored | unknown, never seen |
| `gdma_start` | store of 0 at `0xbfc06e90` | write-only | not applicable |
| `gio_burst`, `gio_delay` | stores 1 and `0xf2` (`0xbfc00f1c`, `0xbfc00f2c`) | **written first**; no PROM or kernel path reads them (the kernel stores them in `intrnorm` and `elocore_exl_1`) | unknown, never seen |
| `gio_slot0`, `gio_slot1` | none in any PROM; the kernel's `setgioconfig` stores them (`kernel.o 0x2c08`, `0x2c0c`) | never read by the PROM or kernel; only the diagnostic reads `gio_slot1` | unknown; the PROM's probes work in the reset state |
| `refresh_timer` | none anywhere | never accessed | unknown |
| `tw_trig`, `tw_status`, `tw_start`, `tw_mask`, `tw_subs` | none in the PROM or kernel | never accessed (diagnostic only) | unknown |
| `vme_rmw` | none in the PROM; the kernel's byte read-modify-write helpers read it | a read with a side effect, after the PROM | not applicable |
| `gdma_bufadr` to `gdma_nextdesc` | none anywhere | never accessed | unknown |

**Result.** No register has a reset value that software shows, and none has an inferred one: the PROM never depends on a value before its first write. The registers the PROM writes (or clears) before any
value-using read are `cpuctrl`, `memcfg0`, `memcfg1`, `parity_error` and the two address registers, `dabr`, `gio_burst` and `gio_delay`: a guest running the PROM never sees their reset values. The ones it can see are the
read-only `mode` and `sysid` (board constants) and the group never written by held PROM or kernel code (`gio_slot0`, `gio_slot1`, `refresh_timer`, `tw_*`), which the PROM and kernel never read either. A model may start every
register at zero; that is an **approximation**, and no held software distinguishes it from any other start value except in three places, each a **software expectation**:

- the flush load of `cpuctrl` before its first store must complete without a bus error;
- byte 0 of `dabr` after a word store of `0xf` must read 0 (a plain big-endian register does; otherwise the PROM loops storing `0x200` to `cpuctrl`);
- `sysid.rev` must be nonzero for the PROM to set `cpuctrl.refresh`, and 1 or 2 selects the refresh-speed bit.

**The `dabr` byte probe.** The probe runs before the PROM's first `cpuctrl` store, so before the `bigendian` bit is set (the PROM ORs `0x0e` in and stores it at `0xbfc002cc`). The test passes on a plain big-endian register, which fits a check that the
CPU and PIC1 agree on byte lanes before anything else is done. That reading is **inferred**: no document says why the PROM does it. It would make the byte-lane behaviour at reset, rather than any register value, the only reset
state the first instructions depend on.

**Smallest hardware test, if one is ever approved.** Reset values are only observable for registers firmware never writes. From the PROM monitor after a power-on, with no boot, read (word loads, no stores)
`0xbfa20000`, `0xbfa20004` (`gio_slot0`, `gio_slot1`), `0xbfa80008`, `0xbfa8000c` (`tw_mask`, `tw_subs`), `0xbfa00004` and `0xbfa00008` (`mode`, `sysid`). Do not touch `0xbfa90000` (`vme_rmw`, read-triggered),
`0xbfa80000` and `0xbfa80004` (`tw_status`, `tw_start`, side effects unknown), `parity_clear` or `gdma_start`. The first four would be reset values by the repository's rule; the last two are board constants. No Indigo is owned, so the route is unavailable.

## Still unknown, and what would settle it

- Every writable register's value at reset. Route: the `hinv`-style "reset configuration" text of a hardware manual for PIC1 (none held), or a physical read-only dump at power-on of a register the PROM provably writes
  late (needs the owner's approval and a plan that avoids `parity_clear`, `gdma_start` and `vme_rmw`).
- Why the PROM reads byte 0 of `dabr` back before it has written `cpuctrl` (see the table below). Route: none in held software.
- Whether `refresh_timer` and the GIO slot registers need any programming on hardware. Route: the GIO specification's arbiter section for an Indigo option card, not held beyond chapter 2.
