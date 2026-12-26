# Resetting an SHub 2 node: the POD `reset` command and `SN_SAL_SYSTEM_RESET`

What the SHub 2 PROM does to reset, and what a model has to do with the store it makes. Image: `shub2snprom.bin`, snprom 10.54
build 70399, SAL 1.54, sha256 `3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793`. Addresses are machine
addresses in that image, read in an `ia64-linux-gnu-objdump` listing. Nothing was run here and no Altix reset capture is held.
Grades as in [AGENTS.md](../../../AGENTS.md).

## The register

`SH2_HARD_RESET`, offset `0x1006_0780`, one field, bit 0 `HARD_RESET`; bits 63:1 reserved, table reset value 0
([registers.shub2.md](../../../devices/shub/registers.shub2.md#register-hard_reset); SGI's IST 3.24 register table and the
PROM's own register-name table give the name). The Linux v5.3 SN2 MMR header does not define it. (established)

It is not `SH2_SOFT_RESET` (`0x1006_1100`) or `SH2_FSB_RESET_CONTROL` (`0x2001_0010`); neither is used on the paths below.

## POD `reset`

- The command table row at `0xff64ac60` holds `reset`, token `0x122`, help `reset [all]`. (established)
- The command parser is table-driven. Run over its tables, `reset` and `reset <word>` (the `all` form) each queue the same
  routine, `0xff529c40` (queued at `0xff4e9aa6` and `0xff4e9a96`, with argument 0 and 1). (established; the parser tables
  were evaluated offline, not executed by the PROM)
- `0xff529c40` ignores its argument and makes one 8-byte store of `1` to `0x8000_0002_1006_0780` (uncached, local window,
  `psr.dt` off; the same register appears at the node's global address, `0x3_1006_0780` for NASID 0). It then returns. No
  spin, wait, poll, read-back, L1 request or flash access. So `reset all` is the same as `reset`: the local node's register
  only. (established)
- If the store has no effect the command list finishes and POD prompts again. (established from the control flow)

## `SN_SAL_SYSTEM_RESET` (`0x02000002`)

SAL_B's physical table pairs the id with the handler at `0xff53fc70` (entry at `0xff64b8a8`). The handler walks the node
table and writes other nodes' registers first (not decoded), then calls `0xff41f970`, which asks the system controller to
reset and uses the chip only as a fallback. (established for the calls and branches in `0xff41f970`)

1. It reads the partition number (`0xff48f9c0`) and probes for an L2 (`0xff4a0820`).
2. With an L2, it sends `p <partition> rst`. Without one, on partition 0 it sends `* rst`. It then spins.
3. Without an L2 on a non-zero partition it prints a warning that the reset may not fully reset the partition and a manual
   reset may be needed, stores 1 to `SH2_HARD_RESET` (`0xff41fa46`) and spins.
4. If the L1 channel does not open (subchannel 18) or a send or receive fails, it stores the same and spins.

The spin after the store (`0xff41fa60`) means this path expects the processor never to get further. (established)

The EFI `ResetSystem` service reaching this id is read for SHub 1 only
([os-handoff-tables.md](os-handoff-tables.md)); the same on SHub 2 is **inferred**.

## What the store does on hardware

- It resets the SHub, and the node's processors restart through the PROM reset entry. **inferred**: the name, the POD help
  ("reset the system") and the spin after it. No held source describes the effect.
- It is not a guaranteed whole-system or whole-partition reset. **inferred**: the PROM prefers the system controller and
  warns about incomplete reset just before falling back to the register. Whether it spreads over NUMAlink (the
  `SH2_NIx_LLP_RESET_EN` bits), what it does to memory and which chip registers return to reset values are **unknown**; a
  SHub 2 specification would settle them.
- The flash, including the [PROM variable log](prom-log-shub2.md), keeps its contents. **inferred**: it is non-volatile
  and neither path writes it.

For a one-node model: take the 8-byte store of a value with bit 0 set as a machine reset, keep the flash.
