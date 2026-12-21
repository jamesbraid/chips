# Indigo2 (IP22, IP28) GIO graphics slots: address window, interrupts, arbitration

What the host side of the Indigo2 does differently for a graphics board in the second GIO slot than for one in the first, taken from the one board family that has been fitted to both: the Solid IMPACT dual-head system. The board side (probe, board table, reset sequence) is in the gr4 repository, `devices/mgras/indigo2-second-board.md`. This page covers the memory controller, the interrupt controller and the HPC3 miscellaneous block, so an emulator can put a second graphics board in without reading the board's driver.

Labels follow [AGENTS.md](../../AGENTS.md). Nothing here was measured on hardware.

## Sources

- Public IRIX 6.5.7 source, by path, in my own words: the IP22 board header, the HPC3 header, `sys/mc.h`, the GIO I/O header; the IP22 and IP28 kernel board code (`setgiovector`, `setgioconfig`, the three GIO fan-out handlers, `lcl0_intr`); the PROM's standalone library source (IP22 and IP28 board code: `ip22_setup_gio64_arb` and the default arbitration words; IMPACT graphics initialisation: the board table and probe).
- Shipped objects: the IRIX 6.5 base-media `IP22boot/mgras.a` and `IP28boot/mgras.a` (`mgras_init.o` and `mgras_retrace.o`), disassembled; shas are on the gr4 page.
- Shipped PROMs: IP22 5.3 Rev E (sha256 `7b3eb338...`) and IP28 6.2 Rev A, part 070-1477-002 (sha256 `a2c1cf6a...`), both listed in [prom-images.md](../../software/firmware/prom-images.md). Addresses are in the `0xbfc00000` window.
- Published: MC chip specification revision 1.15, printed p. 22 (CPU memory map), pp. 6 to 7 (arbiter), pp. 28 to 31 (`CPUCTRL1` and `GIO64_ARB`); GIO bus specification v1.1 draft, printed pp. 2-12, 2-13 (product identification word and option-slot address ranges) and 4-23 (GIO64 interrupts).

## The slot map (established)

| Memory-controller name | IRIX `IP22.h` name | Window | Size | Source |
|---|---|---|---|---|
| Graphics system (GRX) | `GIO_SLOT_GFX` (2) | `0x1f000000` to `0x1f3fffff` | 4 MB | MC spec p. 22; `gioio.h` slot comment |
| GIO64 expansion slot 0 (EXP0) | `GIO_SLOT_0` (0) | `0x1f400000` to `0x1f5fffff` | 2 MB | MC spec p. 22; GIO spec p. 2-13; `gioio.h` |
| GIO64 expansion slot 1 (EXP1) | `GIO_SLOT_1` (1) | `0x1f600000` to `0x1f9fffff` per the MC spec map (4 MB) | 4 MB | MC spec p. 22. The GIO spec p. 2-13 gives the slot a 2 MB range to `0x1f7fffff` and reserves `0x1f800000` to `0x1f9fffff` |

The GIO I/O header names the same three slots 0 (graphics), 1 (EXP0) and 2 (EXP1) and warns about the clash with the IP22 board header, where `GIO_SLOT_0` is EXP0. The kernel comment on the IP22 interrupt code says EXP1 exists only on the later Indigo2 base board (the `IP22-006` revision of the extended-I/O register); the IP28 fan-out handlers consult only the graphics slot and slot 0 (established, the IP28 board code).

The Indigo2 IMPACT backplane exposes two logical slots, 0 (connectors A and B) and 1 (C and D), one of each pair usable (Indigo2 IMPACT Dual Head Installation Guide `007-3301-001`, printed p. 8). Which memory-controller slot a logical slot is wired to is **inferred**: logical slot 0 is the graphics slot and logical slot 1 is EXP0, because the IMPACT driver's second board is the one at `0x1f400000` and the guide calls it board 1.

## Interrupts (established)

Each slot has three interrupt lines and one status pin (GIO spec p. 4-23). The Indigo2 board shares each of the three lines across the slots into one interrupt-controller bit, and a separate register shows which slot is asserting.

| GIO line | IRIX name | Controller bit (INT2 at `0x1fbd9000`; byte registers at `+3` of each word) | Vector | CPU interrupt |
|---|---|---|---|---|
| 0 | `GIO_INTERRUPT_0`, "FIFO" | local 0 status/mask bit 0 (`LIO_FIFO`) | `VECTOR_GIO0` = 0 | hardint 3 (`SR_IBIT3`) |
| 1 | `GIO_INTERRUPT_1`, "graphics" | local 0 bit 6 (`LIO_GIO_1`) | `VECTOR_GIO1` = 6 | hardint 3 |
| 2 | `GIO_INTERRUPT_2`, vertical retrace | local 1 bit 7 (`LIO_GIO_2`) | `VECTOR_GIO2` = 15 | hardint 4 (`SR_IBIT4`) |

(Local 0 is `lcl0_intr` on hardint 3 and local 1 is `lcl1_intr` on hardint 4, `c0vec_tbl` in the IP22 board code.) The three lines are shared by every slot: `setgiovector(line, slot, fn, arg)` stores the handler in a table indexed by slot and line and registers one fan-out handler per line (`ip22_gio0_intr`, `ip22_gio1_intr`, `ip22_gio2_intr`; `ip28_*` on IP28) the first time any slot uses the line. The fan-out handler reads one 32-bit register, the extended-I/O register at `0x1fbd9900` (`HPC3_EXT_IO_ADDR`), and calls the handler of each slot whose pending bit **reads 0** (the code tests `(extio & BIT) == 0`, so the bits are active low; established as software behaviour).

| Extended-I/O bit | Mask | Meaning |
|---|---|---|
| `EXTIO_S0_IRQ_3` | `0x8000` | slot 0 (EXP0) video vertical sync |
| `EXTIO_S0_IRQ_2` | `0x4000` | slot 0 FIFO full (GIO line 0) |
| `EXTIO_S0_IRQ_1` | `0x2000` | slot 0 graphics interrupt (GIO line 1) |
| `EXTIO_S0_RETRACE` | `0x1000` | slot 0 vertical retrace (GIO line 2) |
| `EXTIO_SG_IRQ_3` / `_2` / `_1` / `RETRACE` | `0x0800`, `0x0400`, `0x0200`, `0x0100` | the same four for the graphics slot |
| `EXTIO_GIO_33MHZ` | `0x0080` | GIO clock is 33 MHz |
| `EXTIO_EISA_BUSERR`, `_MC_BUSERR`, `_HPC3_BUSERR` | `0x40`, `0x20`, `0x10` | bus-error status. On Indy the MC bus-error flag is not read from this register: Linux reads the interrupt controller's error status and shifts it left by 4 to reach the same bit (software expectation). See [how shipped drivers use the error registers](../../devices/mc/README.md#how-shipped-drivers-use-the-error-registers). |
| `EXTIO_S0_STAT_1`, `_S0_STAT_0` | `0x08`, `0x04` | slot 0 status pins |
| `EXTIO_SG_STAT_1`, `_SG_STAT_0` | `0x02`, `0x01` | graphics slot status pins |

The header also defines slot-1 bits (`EXTIO_S1_*`, low bits that overlap the layout above) and says the `IP22-006` board revision splits the register in two to support a third slot. The IP22 fan-out handlers test those bits against the same word they read from `0x1fbd9900`, after checking that a handler is registered for slot 1 because the original board does not set them; where the second register lives is unknown, and IMPACT never uses that slot.

The status pins (`*_STAT_*`) are read by nothing in the IMPACT objects or in the Indigo2 kernel source. The only reader found in the source tree is the Express (GR2) power-on test, which uses the graphics slot's `STAT_0` and slot 0's `STAT_0` as the retrace input (the standalone diagnostic source (GR2 power-on test), `VRSTAT_MASK`). What the IMPACT board drives on them is unknown.

**Sharing.** The primary and second IMPACT board raise the same three controller bits. The only things that differ are which extended-I/O pending bit goes low and which `PORT_CONFIG` bit the retrace handler pulses to acknowledge (below). Because the kernel passes the board number as the handler argument, a handler sees only its own board. A model must therefore latch the three lines per slot, drive local 0 bits 0 and 6 and local 1 bit 7 from the OR of the slots, and drive the active-low extended-I/O bits per slot.

Fan-out handler `ip22_gio0_intr` also masks local 0 bit 0 for the duration of the handlers and re-enables it afterwards (established, the IP22 board code). `lcl0_intr` treats a local 0 interrupt with no status bit set as "FIFO full" because the controller latches that line internally but does not show it in status (established, the IP22 board code).

### `PORT_CONFIG` for the graphics slots (established)

The byte at `0x1fbd901f` (`PORT_CONFIG`, `INT2 + 0x1c` with the byte-lane offset 3) on the Indigo2 (fullhouse) board has, besides the serial-port bits the Indigo uses:

| Bit | Mask | Name | Use |
|---|---|---|---|
| 0 | `0x01` | `PCON_DMA_SYNC_SEL` | which slot's DMA sync reaches the MC's graphics DMA engine; the header comment says 1 = slot 1, 0 = slot 0; unused by IMPACT |
| 1 | `0x02` | `PCON_SG_RESET_N` | reset of the graphics slot, active low |
| 2 | `0x04` | `PCON_S0_RESET_N` | reset of EXP0, active low |
| 3 | `0x08` | `PCON_CLR_SG_RETRACE_N` | clear the graphics slot's retrace latch (clear then set) |
| 4 | `0x10` | `PCON_CLR_S0_RETRACE_N` | clear EXP0's retrace latch (clear then set) |

The header comments call the `SG` bits "slot 0" and the `S0` bits "slot 1", the logical numbering of the Indigo2 guides; the prefixes are used here. Read that way, `PCON_DMA_SYNC_SEL` selects between the graphics slot and EXP0 (inferred). IMPACT's reset routine clears bit 1 or 2 for 10 microseconds and sets it again, and its retrace handler clears and re-sets bit 3 or 4 (established, IP22 `mgras_init.o` `MgrasReset`, `mgras_retrace.o` `MgrasRetraceInterrupt`; IP22 PROM `0xbfc16c70`). The polarity of the retrace latch bits is inferred from the clear-then-set pattern.

## GIO64 arbitration word (established)

`GIO64_ARB` (`0x1fa00084`, [memory controller page](../../devices/mc/README.md)) carries per-slot size, real-time and master bits (MC spec pp. 30 to 31). The relevant bits:

| Bit | Mask | Name |
|---|---|---|
| 1 | `0x0002` | `GRX_SIZE_64` (graphics slot is 64-bit) |
| 2 | `0x0004` | `EXP0_SIZE_64` |
| 6 | `0x0040` | `GRX_RT` (real-time device) |
| 7 | `0x0080` | `EXP0_RT` |
| 11 | `0x0800` | `GRX_MST` (slot can be bus master) |
| 12 | `0x1000` | `EXP0_MST` |
| 14 | `0x4000` | `EXP0_PIPED` (slot 0 is a pipelined device) |

The defaults are the per-board-revision words in the PROM and kernel (`_gio64_arb_003` and `_gio64_arb_004` in the IP22 board code, with `_gio64_arb_004` the only one in IP28), and the IP22 PROM 5.3 Rev E carries the same constants (ROM image offsets `0x69780` to `0x69788`):

| Word | Value | Bits |
|---|---|---|
| Board revision below 2 | `0x6521` | `HPC_SIZE_64`, `HPC_EXP_SIZE_64`, `1_GIO`, `EXP0_PIPED`, `EXP1_MST`, `EXP1_RT` |
| Board revision 2 and above, and IP28 | `0xc621` | `HPC_SIZE_64`, `HPC_EXP_SIZE_64`, `1_GIO`, `EXP0_PIPED`, `EXP1_PIPED`, `EISA_MST` |
| Indy | `0x0401` | `HPC_SIZE_64`, `1_GIO` |

Slot 0 is already marked pipelined in both Indigo2 defaults, so no IMPACT in EXP0 changes that bit. The IMPACT probe adds `0x802 << board`: `0x802` for the graphics slot and `0x1004` for EXP0 (size and master for each). A two-IMPACT Indigo2 with a revision 2 board therefore holds `0xc621 | 0x0802 | 0x1004` = `0xde27` once both boards are probed (arithmetic from the values above; the stored value is never read back because reads of this register can return garbage on the silicon, see the MC page). The IP22 PROM 5.3 Rev E sets only the size bit (`2 << board`) for the board it finds, so under that PROM the master bit appears only when the kernel probes. Neither IMPACT object calls `setgioconfig`, so the real-time bits (`GRX_RT`, `EXP0_RT`) stay clear for IMPACT: both boards are long-burst devices (established: no MGRAS object imports `setgioconfig` and no write to the real-time bits appears in either `mgras_init.o`). The MC spec says `GRX_MST` "should be zero for all devices that exist" (p. 31), which was true of the spec's date, not of IMPACT.

`setgioconfig(slot, flags)` (the IP22 board code, the IP28 board code) shifts the EXP0 mask left one place for `GIO_SLOT_1` and right one place for the graphics slot, which is the same one-bit-per-slot layout the IMPACT probe's `<< board` uses.

The arbiter serves a real-time device in the fixed order EISA, HPC, refresh, graphics, EXP0, EXP1; long-burst devices share round-robin, with the CPU between each (MC spec pp. 6 to 7). With both IMPACT boards long-burst, they differ only in their place in the long-burst round robin. The spec's one worked example of that order writes "Graphics" where its own sentence says expansion slot 0, so the relative position of the graphics slot and EXP0 in the ring is not reliably stated: unknown.

## Byte order and DMA (unknown)

`CPUCTRL1` has fixed-endian and little-endian bits for HPC, EXP0 and EXP1 DMA and none for the graphics slot (MC spec p. 28). No Indigo2 PROM or kernel source or object read writes the EXP0 pair (`CPUCTRL1_EXP0_FX`, `_LITTLE`), so an IMPACT in EXP0 runs with those bits at their reset value, 0. What that value does to the byte order of the board's bus-master DMA is unknown. What would settle it: the MC specification's description of the endian bits against a capture of the second board's DMA on a little-endian CPU, or the board's own byte-order bits (`gio_config` bits 1:0, set in every shipped write). The IMPACT driver's DMA module takes no slot or board-number input.

## Open items

- Which memory-controller slot the dual-head guide's logical slot 1 is wired to (inferred EXP0, above).
- What the `*_STAT_*` pins carry from an IMPACT board.
- The grant position of EXP0 against the graphics slot in the long-burst ring (the spec's example is inconsistent).
- The EXP0 endian bits' effect on IMPACT DMA.
- Whether the MC decodes anything between the 2 MB EXP0 window and the next slot that the board could see (the MC spec's map shows none).
