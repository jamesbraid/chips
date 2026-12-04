# PIC1: does software read a register before writing it, and what the first writes imply

The PIC1 register table gives every register a reset value of unknown. This page records what the held software could say about reset values: the first access to each register on the power-on path,
and whether any value is read before it was written. Short answer: none is, so no reset value can be rated inferred from the code.

Labels are **established**, **inferred** and **unknown** per [AGENTS.md](../../AGENTS.md). Tag **[binary]**: the three R3000-board PROMs (4.0.1 Rev C 070-8088-003, Rev D 070-8088-002, 070-8086-002; addresses are
Rev C's unless named), the IRIX 5.3 IP12 `kernel.o` and the Indigo field diagnostic `hw_field.ide` ([sources](../../references/ip12-binaries.md)). Nothing was measured on a board. No IRIX source was read.

**Method.** A linear scan of each disassembly followed constants built with `lui`, `ori` and `addiu` and listed every load and store whose address falls in `0x1fa00000` to `0x1faaffff`, in address order; the first
accesses of the power-on path were then read by hand. The scan misses an access through a base held in memory or built across a call, so a negative result below is "none found", not "none exists".

## The PROM's power-on path

The reset vector jumps to `0xbfc00200`. The accesses to PIC1 before the first call out of the start-up code, in execution order (Rev D and 070-8086-002 repeat them at other addresses, 070-8086-002 without the first two):

| Address | Access | Value used? |
|---|---|---|
| `0xbfc00214`, `0xbfc00218` | word store `0x0f`, then byte load, at physical `0x1faa0000` (outside the register file) | the byte must read 0 to continue; otherwise the code stores `0x200` to `cpuctrl` in a loop (a reset request) |
| `0xbfc00234`, `0xbfc00240` (error path only) | `cpuctrl` load, then store `0x200`, looping at `0xbfc00244` | taken only when the byte at `0x1faa0000` reads non-zero |
| `0xbfc00250` | `parity_clear` store of 0: the first PIC1 register store on the continuing path | no |
| `0xbfc00258` | `cpuctrl` load | **no**: the loaded register is never used; the load flushes the `parity_clear` write |
| `0xbfc00264` | `cpuctrl` store `0x0c00` (the whole word: `slave` and `mpr` set, everything else clear) | |
| `0xbfc0026c`, `0xbfc0027c` | `cpuctrl` loads | no, flushes |
| `0xbfc00274` | `parity_clear` store of 0 | |
| `0xbfc00284` | `cpuctrl` load, ORed with a mode value and stored at `0xbfc002cc` | yes, but after the `0x0c00` store |
| `0xbfc002a4` | `sysid` load | yes: bits 8:6 are the revision (the PROM sets `refresh` when it is nonzero) |
| `0xbfc00730` to `0xbfc00778` (called from `0xbfc00310`) | `memcfg0` store `0x0f000f10`, `memcfg1` store `0x0f200f30`, then a read-modify-write of `cpuctrl` that clears `mpr` | the read follows the `0x0c00` and `0xbfc002cc` stores |
| `0xbfc00bd8` (the one-halfword memory-bank setter) | `memcfg` read-modify-write | after the stores above |
| `0xbfc00f1c`, `0xbfc00f2c` | `gio_burst` store 1, `gio_delay` store 242 | |

070-8086-002 starts with a `parity_clear` store and a flush read and has no `0x1faa0000` probe. **Established [binary]** for the sequence.

So, on the continuing path, the first PIC1 register store is `parity_clear` at `0xbfc00250`, and the only reads that precede the first store to the same register are value-discarded loads of `cpuctrl` (and `sysid`, which is read-only). No path reads a writable PIC1 register and uses what it got before writing it.

## Everything else

- **Kernel.** `kernel.o` loads `cpuctrl` 26 times, `sysid` twice (`0x39cc`, `0x4568`), `memcfg0` and `memcfg1` once each (`0x241c`, `0x242c`) and the three parity registers; the scan found constant-address stores only to
  `parity_clear`, `gio_burst` and `gio_delay` (its `cpuctrl` stores use a base the scan did not follow). It runs after the PROM has written all of these, so its reads show the PROM's values, not reset values.
- **Diagnostic.** `hw_field.ide` reads `mode` once (`0x800a5278`, the save before its test), reads `cpuctrl` 49 times, and reads `memcfg0` and `memcfg1` (`0x800b38f0`, `0x800c4c1c`).
  Every one of these follows PROM initialisation. A read after firmware initialisation is not a reset value; it can only rule values out.
- **Registers never written by held software.** `refresh_timer` (`0x1fa10100`), `gio_slot0` and `gio_slot1` (`0x1fa20000`, `0x1fa20004`) are written by no PROM or kernel path found; only the diagnostic touches `gio_slot1` (`0x800ad8e8`). `mode` is never written (the header marks it read-only and calls it the reset configuration). **Inferred**: refresh works from `cpuctrl.refresh` and the register's reset
  state, since no software programs the timer; the GIO option slots work for the PROM's probes in their reset state. The reset values themselves stay unknown; the constraint is only that they permit that.

## What the first writes imply

- **`cpuctrl`.** The first full-word store sets `slave` and `mpr` and clears the other 14 bits, among them `gfx_reset_n` (bit 15, active low), so the first store asserts the graphics reset. The PROM's start-up
  code never sets bit 15; the graphics scans do. The PROM therefore makes no assumption about the previous state of any `cpuctrl` bit. **Established [binary]**; it gives no reset value.
- **The flush read.** The PROM follows its PIC1 stores with a `cpuctrl` load, and the first such load (`0xbfc00258`) comes before any store to `cpuctrl`. It must complete without a bus error from reset. **Inferred**: no document
  states it; a read that raised a bus error would enter the exception vector at that instruction.
- **`sysid` and `mode`.** Read-only registers that report the board's straps. Their values are board constants, not reset defaults. The schematic's sheet 8 is not held in the Library (searched by number and title),
  so which pins feed them is **unknown**.

## Still unknown, and what would settle it

- Every writable register's value at reset. Route: the `hinv`-style "reset configuration" text of a hardware manual for PIC1 (none held), or a physical read-only dump at power-on of a register the PROM provably writes
  late (needs the owner's approval and a plan that avoids `parity_clear`, `gdma_start` and `vme_rmw`).
- What the byte at `0x1faa0000` is. Route: schematic sheet 8 pin reading, not available here.
- Whether `refresh_timer` and the GIO slot registers need any programming on hardware. Route: the GIO specification's arbiter section for an Indigo option card, not held beyond chapter 2.
