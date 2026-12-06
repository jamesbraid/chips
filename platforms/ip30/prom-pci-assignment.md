# IP30 PROM: how it assigns PCI addresses to a card behind a Bridge or XBridge

Question answered: when the Octane (IP30) PROM finds a PCI card on a Bridge or XBridge widget, which of the card's base address registers does it place, where, and what does it write to the Bridge's Device register and the card's command word? Ratings follow [AGENTS.md](../../AGENTS.md): **established**, **inferred**, **unknown**. Every address is a PROM execution address in `IP30prom.bin` from the IRIX 6.5.30 media (879,312 bytes, sha256 `ee4722ca…`, banner Rev 4.17), loaded flat at `0x1fc00000`. Everything here was read in the disassembly; no other PROM image was compared and nothing was read from hardware.

## Short answers

1. The pass runs for every XBridge (part `0xd002`) and for a Bridge whose Status bit 5 (`0x20`, PCI mode) is set. It is not tied to the boot or console path: **established** for `bridge_init`; the callers of `bridge_init` were not read.
2. It places a card's BARs in order, from config offset `0x10` up to (not including) `0x28`, and **stops at the first BAR that reads back size zero**. BARs after an absent one stay unassigned. **Established.**
3. It places only what it can size: I/O and memory BARs, 64-bit memory BARs (low dword only, upper dword written 0, next BAR skipped), and the expansion ROM. A BAR is placed at the running cursor rounded up to `max(size, 0x4000)`. **Established.**
4. Slots 0 and 1 get 2 MB granules, slots 2 to 7 get 1 MB, so a 256-byte I/O BAR 0 in slot 0 lands at `0x200000` and in slot 1 at `0x400000`. **Established.**
5. The pass never reads the class code and special-cases only the IOC3 (vendor `0x10a9`, device `0x0003`), for which it places BAR 0 and skips the expansion ROM. **Established.**

## The routine

`bridge_init` (`0x1fc52a38`) reads the widget identification word at widget offset 4 (`0x1fc52a90` to `0x1fc52a98`) and compares bits 27:12 with `0xd002` (`0x1fc52aa0`). On a match it calls the assignment routine (`0x1fc53218`) at `0x1fc52b2c`; otherwise it calls it at `0x1fc52ab8` only if the Status register word at widget offset `0xc` has bit `0x20` set (`0x1fc52aa8` to `0x1fc52ab0`). **Established.**

The assignment routine keeps two I/O cursor pairs and two memory cursor pairs in its stack frame, set up at `0x1fc5324c` to `0x1fc53290`:

| Frame offset | Initial value | Role |
|---|---|---|
| +0x10 / +0x14 | `0x10` / `-1` | I/O cursor and limit |
| +0x00 / +0x04 | `0x10` / `0xfffff` | low memory pool (below 1 MB) cursor and limit |
| +0x08 / +0x0c | `0x100000` / `0x3fffffff` | 32-bit memory pool cursor and limit |

It walks eight slots (`0x1fc53370` ends the loop at 8). Slot *n*'s configuration space is at widget offset `0x20000 + 0x1000 * n` (`0x1fc53284` and `0x1fc53364`). The three helpers it calls are, by how they are used, a config-space write (`0x1fc52e8c`: slot base, register offset, value), a config-space read (`0x1fc52e70`) and an ID-word read (`0x1fc52ea8`); that reading of the helpers is **inferred**, their bodies were not read.

## Per slot

| Step | Where | What it does | Rating |
|---|---|---|---|
| Present? | `0x1fc53378` to `0x1fc53384` | reads config word 0; zero skips the slot | established |
| Clear the command word | `0x1fc5338c` to `0x1fc53394` | writes 0 to register `0x04` before any BAR is touched | established |
| Round the cursors | `0x1fc533a4` to `0x1fc533e4` | rounds the I/O cursor and the 32-bit memory cursor up to the slot's granule: `0x200000` for slots 0 and 1, `0x100000` for the others | established |
| Walk the BARs | `0x1fc533ec` onward; `0x1fc534c8` to `0x1fc534d4` | start at offset `0x10`, step by 4, stop at `0x28` | established |
| Read the type | `0x1fc534d8` to `0x1fc534fc` | writes 0 to the BAR and reads it back; bit 0 selects the I/O pool and mask `-4`, otherwise the readback type bits (`andi 7` at `0x1fc53500`) select the low memory pool if the type is 2 and the 32-bit memory pool otherwise (64-bit memory, type 4, included), with mask `-0x10` | established |
| Size it | `0x1fc53400` to `0x1fc5342c` | writes all ones, reads back, restores the cleared value, masks, and takes the lowest set bit as the size. A zero result jumps to the ROM step (`0x1fc53434` to `0x1fc53298`): the walk for this slot ends | established |
| Place it | `0x1fc53430` to `0x1fc53494` | alignment is the size, raised to `0x4000` if smaller; the placement is the pool cursor rounded up to that alignment. If the placement is zero, past the limit, or the size does not fit below the limit, the walk for the slot ends. Otherwise the BAR is written with the placement and the cursor becomes placement plus size (the cursor store is at `0x1fc5348c`) | established |
| Device register | `0x1fc53528` to `0x1fc53550`, after BAR 0 only | stores `0x10010000 \| (BAR 0 address & granule mask) >> 20`, with bit `0x1000` set when BAR 0 is a memory BAR, at widget offset `0x204 + 8 * slot` | established for the store; the field meanings were not decoded here |
| IOC3 test | `0x1fc534b4` and `0x1fc5329c` | when config word 0 equals `0x000310a9`, jumps past the rest of the slot's BARs and past the ROM, to the command-word write | established |
| 64-bit memory BAR | `0x1fc534b8` to `0x1fc534c0`, `0x1fc53554` to `0x1fc53568` | when the type read after clearing is 4, writes 0 to the next BAR (the upper dword) and moves the walk two registers on, so the next BAR is never sized | established |
| Expansion ROM | `0x1fc5329c` to `0x1fc535ac` | writes `0xfffff000` to register `0x30` and reads it back. Zero leaves the register alone. Otherwise the size is the lowest set bit, aligned to at least `0x4000`, placed at the 32-bit memory cursor rounded up to it; the address is written with the enable bit clear and the cursor advances | established |
| Command word | `0x1fc53338` to `0x1fc5334c` | reads register `0x04` and writes it back with `7` ORed in (I/O decode, memory decode, bus master) | established |

## What a card with the AIC-1160's measured layout gets

For a card with I/O BAR 0 of 256 bytes, a 64-bit 4 KiB memory BAR 1, an I/O BAR 3 of 256 bytes and a 64 KiB ROM (the layout the Adaptec AIC-1160 presents in a public `lspci` posting, see [devices/xio_fc](../../devices/xio_fc/README.md)), the arithmetic above gives, in slot 0: BAR 0 I/O `0x200000`, I/O cursor `0x200100`; BAR 1 memory `0x200000` (memory space is separate from I/O space), memory cursor `0x201000`; BAR 2 skipped; BAR 3 I/O `0x204000`; ROM `0x210000`. Slot 1 adds `0x200000` to each I/O and memory address. **Established** for the routine's arithmetic; **inferred** for the card, since the layout is that of a PCI card with the same chip and revision, not a read of an XIO board.

A card whose BAR 1 reads back zero ends the walk at BAR 1, so its BAR 3 stays unassigned. Whether the kernel then places it safely is a kernel-side question, not answered here.

## Not read

- Other PROM images. The 6.5 base media PROM was not available for this read; any claim that it has the same pass is unchecked.
- The bodies of the three config helpers and what the Device register's other fields mean.
- Whether anything other than `bridge_init` calls the assignment routine.
- The call at `0x1fc53330` (bridge base, slot index, 0, 1) that runs just before the command-word read; its callee (`0x1fc52b48`) was not read.
