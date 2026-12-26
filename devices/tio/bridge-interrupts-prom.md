# TIO: the address a bridge interrupt writes, and what the SHub 2 firmware programs for it

Question. For a bridge behind a TIO (TIOCP, TIOCA, TIOCE), what does the SHub 2 firmware (`shub2snprom.bin`, snprom 10.54 build 70399, SAL 1.54, sha256 `3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793`) allocate for an interrupt, what address does the bridge store and what does it target? This replaces the open point on [the TIO PROM page](prom-access.md#interrupt-delivery-established-access-inferred-meaning). The SHub 1 counterpart (a bridge on a SHub) is [the SHub interrupt page](../shub/interrupts.md#the-firmwares-interrupt-allocator-sn_sal_ioif_interrupt).

**What was re-read.** The image is held in the reference root as `sn2/snprom-10.54-70399/boot/efi/efi/sgi/snprom/shub2snprom.bin` (sha256 above, SAL 1.54). Re-read flat at `0xff400000` with `ia64-linux-gnu-objdump`: the slot manager's processor id and configuration word (`0xff59a3c0` to `0xff59a900`), its enable write and returned address (`0xff59aa30` to `0xff59abb0`) and the local id install (`0xff500ce0`). Every other address, offset and immediate from the image on this page is carried over from the original reading and not yet re-derived; route: the same listing.

**Method.** Whole image decompiled in Ghidra with the IA-64 module; the routines below were read in full and the constants, widths and branch conditions re-checked in an `ia64-linux-gnu-objdump` listing of the same bytes. Nothing was run and no hardware was read.

**Grades.** *established*: read in the listing, or what the PROM needs. *inferred*: reasoned. *unknown*: not settled.

**Not the allocators.** Slot `+0x28` of the TIOCP, TIOCA and TIOCE bridge-type tables holds `0xff556670`, `0xff59fe30` and `0xff5b0290` (strings `pcibr_piotrans_addr`, `tioca_piotrans_addr` and `tioce_piotrans_addr`). These translate programmed-I/O addresses and are not interrupt code. The interrupt allocators are in the hub provider tables below.

## The call (established)

`SN_SAL_IOIF_INTERRUPT` (`0x0200004a`) is `sal_0200004a` at `0xff544130` (string `salruntime_sn_xtalk`). Arguments: operation (1 allocate, 2 free, 3 redirect), NASID of the bridge's TIO, widget, physical address of the kernel's `sn_irq_info`, then for allocate the requested irq (-1 any), NASID (`0xffff` any) and slice (-1 any). It finds a provider for the (NASID, widget) pair in the node record at `+0x958 + 0x30 * widget` and calls its `+0x28` (allocate), `+0x30` (free) or `+0x38` (redirect); a missing method prints `NULL intr_alloc`, `NULL intr_free` or `NULL intr_redirect` and the call returns -3. On allocate it copies seven fields of the returned `0x50`-byte record into the kernel's: NASID (`+8`), slice (`+0xc`), irq (`+0x14`), the crossbar address (`+0x20`), cookie (`+0x44`), flags (`+0x48`), share count (`+0x4c`). The record carries `0x50` bytes: next, target NASID (halfword, `0xffff` unset), target slice (`-1` unset), irq, the bridge line it serves (`+0x18`), the address, cookie, flags (bit 0 always set), share count.

The hub provider tables (node record `+0x2d8`), established:

| Table | Set at | Late init `+0x20` | Allocate `+0x28` | Free `+0x30` | Redirect `+0x38` |
|---|---|---|---|---|---|
| SHub 2 node, `0xff6508c0` | `0xff569520` | `0xff569be0` | **`0xff569960`: prints `PANIC: %s: Unexpected Shub2 provider call.` with `shub2_intr_alloc` and halts (`0xff42d8e0(0x8e, 2)`)** | `0xff5699e0` | `0xff569a60` |
| TIO node, `0xff651128` | `0xff56cc50` | `0xff593e20` | `0xff59b0d0` (`tio_intr_alloc`) | `0xff59b3a0` | `0xff59b560` (`tio_intr_redirect`) |

So a SHub 2 never serves a bridge interrupt itself, and the three bridge types reach a provider through `bs_provider` (bridge record `+0xe0`, copied in the attach from `+0x18` of the component record). That this is the TIO table `0xff651128` is inferred: the writer of that component field was not traced. That the per-widget slot at node record `+0x958` holds the same TIO table (the writer of that slot was not located) is inferred; the SHub 1 page reached the same conclusion for a SHub.

## `tio_intr_alloc(tio_nasid, irq, target_nasid, target_slice, &record)` (`0xff59b0d0`, established)

1. If `*record` is null, reserve a record for `irq` (`0xff5b1870`): irq `-1` takes the lowest irq from `0x3c` to `0xe6` whose list is empty, else the irq with the lowest share count (the **highest** irq on a tie, the running minimum being stored plus one); an explicit irq above `0xe6` fails. The new record gets flags bit 0 set, a cookie from a global counter (`+0x40`) and share count 1 (the list's count plus 1 when the irq is already used, written into every record of the list); `tio_intr_alloc` then sets its NASID to `0xffff` and slice to -1. Failure prints `tio_intr_alloc(): intr_reserve_level() failed!` and returns -1.
2. Choose the target and build the address (`tio_intr_heuristic`, `0xff59aeb0`). Failure prints `tio_intr_alloc(): tio_intr_heuristic() failed`, frees the record and clears `*record`.
3. When the irq is in `0x3c`..`0xe6`, add 1 to the target node's per-slice counter at node record `+0xc40 + 4 * slice`. Return 0.

**Target choice** (`0xff59aeb0`). "Any" is a requested slice or NASID of -1: pick the node (`0xff5b1140`) and then the slice (`0xff5b1690`).

- *Node:* every node in the node table except the TIO itself with an even NASID (a SHub) and at least one present slice is a candidate; the nearest wins by the distance `0xff4192d0` reads from the routing records (a positive 16-bit value, `0xff` when none is recorded), a tie going to the lower total interrupt count, with a cut-off after seven slices counted among equals (as on SHub 1). With no candidate the choice is -1 and the allocator fails in `tio_intr_heuristic` with `tio_intr_heuristic(): Cannot target interrupt to CPU`; `0xff5b1140` prints nothing itself. The message `intr_cpu_choose_node() couldn't find non-headless node` belongs to the separate selection `0xff5b15d0`, which `tio_intr_init` uses.
- *Slice:* an odd NASID has none; on an even one, slices 3 down to 0, the present slice with the lowest count wins and a tie goes to the higher slice.
- *Present* (`0xff5b14e0`): bit `0x1a + slice` of a node word read through `0xff423610` (inferred to be `SCRATCH6`, whose bits `0x1a` to `0x1d` the shell page ties to the processor table) **and** `0xff4f9300(node, slice)` (not read; likely the "enabled" test).
- *Specific:* the requested node and slice must be present, else `tio_intr_heuristic(): Cannot target interrupt to CPU`.

For one SHub 2 with processors the result is node 0 and the present slice with the lowest count (the highest on a tie).

**Free** (`0xff59b3a0`) releases the TIO interrupt slot below and subtracts 1 from the slice counter. **Redirect** (`0xff59b560`) allocates a slot for the new target first and releases the old one afterwards; if no slot is free it prints `tio_intr_redirect: Unable to redirect to nasid %d, slice %d due to lack of resources` and returns 1.

## The address: one slot of the TIO's own interrupt block (established)

`0xff59a3c0(target_nasid, target_slice, tio_nasid, release)` ("tio_intr_reg_manage") manages **eight interrupt slots in the TIO's local block**, slot n = 0 to 7 (constants in the listing: `movl 0xffffffff90001080`, `0xffffffff90001800`, `0xffffffff90001000`, `0x4000000000`; accesses 8 bytes through the TIO's global window like the other TIO registers):

| Register | Address in the TIO local block | Contents |
|---|---|---|
| slot configuration | `0x9000_1080 + 0x100 n` | bits 63:50 target NASID, bits 19:4 target processor id |
| slot enable | `0x9000_1800 + 0x80 n` | 1 when the slot is in use |
| the slot's address | `0x9000_1000 + 0x100 n` | the register a bridge writes to |

The processor id is `((target >> 8) & 0x3f) << 10 | ((target >> 1) & 0x7f) | slice << 7`: the value the PROM puts in that processor's `cr.lid` bits 31:16 ([SHub 2 processor id](../shub/shub2.md#processor-id-and-the-interrupt-register)).

The configuration word is `target_nasid << 50 | pid << 4`, so base, agent and type are zero (type 0, an external interrupt). SGI's IST 3.24 table for the TIO (`tio_01_mmrs.pm`) names the three registers `TIO_INT0..7`, `TIO_INT0..7_CONFIG` and `TIO_INT0..7_ENABLE`; [registers.md](registers.md) has the fields: trigger `send` 8 and `idx` 7:0; configuration `node_id` 63:50, `base` 49:20, `pid` 19:4, `agt` 3, `type` 2:0; enable bit 0. Both are established.

Allocate (`release` = 0): search n = 7 down to 0 for a slot whose enable is non-zero and whose configuration holds this target NASID and processor id; if found, add 1 to its use count (node record of the TIO, `+0xc50 + 4 n`) and share it. Otherwise take the lowest-numbered slot whose enable word is 0 (the last zero found while scanning down from 7), write its configuration (`target_nasid << 50 | pid << 4`), then W its enable := 1, set the use count to 1. No free slot prints `tio_intr_reg_manage: my_nasid 0x%x: couldn't find TIO_INT# matching nasid 0x%x, slice%d` and the allocate fails.

The value returned is the record's crossbar address, `sn_irq_info.irq_xtalkaddr`:

**`(tio_nasid << 40) | (1 << 38) | (0x9000_1000 + 0x100 * n)`**

with the shift and the chiplet bit written as the constants `40` and `0x40_0000_0000` (not `40 - V` and `1 << (38 - V)`: they equal the PROM's other TIO address form only when the node-number split V is 0, which holds for a small system; unknown for others). The address is 54 bits wide at most, which is why the TIOCP's interrupt address field is 54 bits.

Release (`release` = 1) subtracts 1 from the slot's use count and, at zero, writes enable := 0 and then configuration := 0.

So **the address a TIOCP, TIOCA or TIOCE stores and writes is a register of its own TIO**, not of a SHub; the TIO converts the write into an interrupt for the processor named in the slot. What the write's data must carry is not in the PROM. The trigger register takes the vector in bits 7:0 and the slot configuration has no vector field, so the bridge must send the vector as the data (inferred).

## Delivery to a SHub 2 processor

**What arrives (inferred).** The effect of a store to the target SHub's `SH2_IPI_INT` (local offset `0x1000_0380`, Linux v5.3 `shub_mmr.h`): `send`, `idx` = the trigger write's bits 7:0, and `pid`, `agt`, `type` (and `base`) copied from the slot configuration, on the node `node_id` names. The reasons: the configuration register holds the fields of [`ipi_int`](../shub/registers.shub2.md) other than send and vector, plus the node; SHub 1 builds a PIC interrupt the same way from [`II_INT0` and its configuration](../shub/interrupts.md#where-a-pic-interrupt-lands-on-shub-1). Whether the TIO writes that register or sends an interrupt packet that reaches the processor interface without it is **unknown**; software cannot tell from anything read here. Whether `SH2_IPI_INT_ENABLE` (`0x1000_0400`, which the PROM [writes 1 to on a start-up path](../shub/shub2-to-shell.md)) gates it is unknown. A bus capture or the TIO specification would settle both.

**Trigger bit 8 (unknown).** The kernel's forced write on TIOCE rev A is `0x100 | vector` (see [the TIO interrupts section](README.md#interrupts-established-unless-marked)). What a bridge sends, and whether a write with bit 8 clear triggers, are not shown, so a model should not require the bit.

**Which processor (inferred).** The one whose `cr.lid` bits 31:16 equal `pid`. Nothing shows the chip splitting a slice out of `pid`: the firmware builds the same value for `cr.lid` and for the slot.

**Acknowledgement: none to the TIO (established for Linux, inferred for the chip).** The TIO's trigger register has no pending or in-service field. Linux's `sn_ack_irq` reads the SHub's event register, writes the alias with the UART, IPI and I/O interface bits and writes nothing to the TIO or the bridge (v5.3 `arch/ia64/sn/kernel/irq.c`), and the processor's own end of interrupt follows. The bridge is another matter. Kernels up to 2.6.38 ran `sn_end_irq` after every handler, which writes the bridge's force register (TIOCP `force_pin`, `+0x1c0 + 8n`) so that a pin still asserted sends again. Mainline commit `3d373ce82aaa` (2.6.39) removed that hook, and from then on the kernel forces only when it retargets an interrupt. The PIC-only lost-interrupt check remains in the source, but the same commit removed the only clear of the in-service bit it tests, so it skips a vector a processor has once acknowledged (v5.3 `irq.c`). Whether a TIOCP sends again by itself while its pin stays asserted is **unknown**; for PIC it is [inferred not to](../pic/README.md).

## What a TIOCP stores (established, `pcibr_intr_alloc` `0xff5911d0`)

Per device interrupt pin (bridge line n = 0 to 7), after the hub allocation above (the provider is `*(bridge + 0xe0) + 0x28`):

1. RMW `cp_int_device` (`+0x120`): clear `7 << (3 n)`, then OR `device << (3 n)` (the device number `+0x278` of the slot record).
2. `cp_int_addr[n]` (`+0x130 + 8 n`): vector field (bits 63:56 for a TIOCP, bits 55:48 for a PIC) := the irq, then the address field (bits 53:0 for a TIOCP, 47:0 for a PIC) := the address above (`0xff50f920`, `0xff50fc80`; the helper names carry `get` but they store).
3. RMW `cp_int_enable` (`+0x108`): set bit n.
4. R `+0x50` (flush read, `pcibr_tflush_get`).

A pin that shares an irq first copies the target NASID and slice from another record on the same irq, so all sharers go to one slot. The bridge's own error interrupt is vector `0x33`, allocated the same way at bus late-initialisation (`pcibr_error_intr_init`, [attach page](../tiocp/prom-attach.md#the-error-path-in-1054-established)); it stores the address in `cp_intr_lower` (`+0x38`) and in all eight `cp_int_addr[n]`. The TIOCA and TIOCE sets of stores were not read; the three tables share the hub allocator.

## What the TIO itself is given (established)

At the late I/O set-up the TIO provider's `+0x20` (`0xff593e20`) runs two routines:

- **`tio_intr_init` (`0xff59a030`):** pick a target (`0xff5b15d0`, node then slice as above; none prints `tio_intr_init: unable to target any nasid`); W `0x9000_0300` := target NASID (14 bits); W `0x9000_0980` := `((pid & 0xffff) << 4) | 0x0e90_0000_0000_0000` (vector `0xe9` in bits 59:52, pid in 19:4). The TIO page records the same first register from the early init.
- **`tio_eint_init` (`0xff594480`):** allocate vector `0x36` (the TIO's own error interrupt, `SGI_TIO_ERROR`) through `tio_intr_alloc` (so it also occupies a slot), first with the target `0xff5b1fd0` leaves (see [the attach page](../tiocp/prom-attach.md#the-error-path-in-1054-established)) and, if that fails, with any target; W `0x9001_0008` := `0x0090_0000`; W `0x9000_0480` := `((pid) << 4) | 0x0360_0000_0000_0000` with the pid of the allocated target; W `0x9000_0500` := 1. (The TIO page's early init writes `0x9000_0500` := `0xd` and the same two registers before the allocation; the later value wins.)

## What a model must do

| # | Item | Needed | Grade |
|---|---|---|---|
| 1 | TIO slot registers | `0x9000_1080 + 0x100 n` and `0x9000_1800 + 0x80 n`, n = 0 to 7, read/write 64-bit storage; enable reads back 0 before use (a non-zero enable marks a slot taken) | established |
| 2 | TIO interrupt target registers | `0x9000_0300`, `0x9000_0480`, `0x9000_0500`, `0x9000_0980`, `0x9001_0008`: accept the writes above | established (access) |
| 3 | Bridge write | a store by the bridge to `tio_nasid << 40 \| 1 << 38 \| 0x9000_1000 + 0x100 n` sends vector = data bits 7:0 through slot n, when its enable is 1 | established (address, slot layout); inferred (data, enable gating) |
| 4 | Delivery to a SHub 2 processor | on node `node_id` (configuration bits 63:50), as a store to `SH2_IPI_INT` with that vector and the configuration's `pid` (19:4), `agt` and `type`; the processor is the one whose local id is `pid` | inferred |
| 5 | The kernel's record | after `SN_SAL_IOIF_INTERRUPT` the kernel gets `irq_xtalkaddr` = the address above, a target NASID of an even node and a slice; a SHub 2 provider is never asked | established |

## Open

- **What the bridge puts in the interrupt write's data**, whether bit 8 matters, and how the TIO carries the message to the SHub: none is in the PROM or SGI's register table. Route: the TIO specification, or a capture.
- **Whether a TIOCP re-sends** while its pin stays asserted. Route: the TIOCP specification, or a capture.
- **The writer of the per-widget provider slot** (`+0x958 + 0x30 * widget`).
- **`0xff4f9300`**, the second presence test of the target choice.
- **TIOCA and TIOCE interrupt stores**, and which TIOCE register carries the address.
- **The V dependence** of the address constants (`40` and bit 38 written literally).
