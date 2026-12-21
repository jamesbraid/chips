# O2 (IP32): how IRIX restarts, halts and powers off

Questions answered: what IRIX's `mdboot`, `prom_reboot` and `prom_reinit` do on the O2 for restart, halt and power-off, whether each calls a PROM entry point or writes registers, and, since a census of the kernel found no store of a reset bit to CRIME, how a restart happens at all.

Sources: the IRIX 6.5.7 source (shutdown and board code), read and described in our own words; the 6.5.22 miniroot `unix.IP32` kernel (addresses below); PROM 4.18 (`ip32prom.image`, sha256 `11230c35…`; the firmware segment loads at `0x81000000`, file offset `0x9300`). Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown. Nothing was run on hardware. The power-off clock sequence is on [power-off-and-wake](power-off-and-wake.md); the re-entry point is on [prom-sloader](../../software/firmware/ip32/prom-sloader.md).

## Short answers

| Operation | What IRIX does | Grade |
|---|---|---|
| Restart (function 1) | Saves the PROM environment to flash, turns off CRIME memory error checking, stops the graphics DMA, then jumps into the PROM's re-entry point with reason 6 (Reboot). Not an ARCS vector call and not a hardware reset. | established |
| Halt (functions 0, 2 and 3) | The same steps with reason 5 (Restart); the PROM shows "Okay to power off the system now. Press any key to restart." and carries on from there. | established |
| Power off (function 9, power switch) | `cpu_powerdown` writes the clock chip directly. No PROM call. | established |
| How the restart happens without a reset store | The PROM's restart and reboot routines re-run the PROM's own boot flow in software. No reset register is written on the way in. | established for the kernel side; inferred for the rest (see below) |

## The path

`mdboot` (6.5.22 `0x8017d9d4`) dispatches as on the other platforms: function 0 ends at `prom_reboot` (`0x8017e008`); function 1 at `prom_autoboot` (`0x80004934`); functions 2 and 3 print "Sorry, no interactive reboot." and "Sorry, no standalone exec." and end at `prom_reboot`; function 9 sets the power-off flag first. `prom_reboot` calls `prom_reinit` unless the machine has panicked. **established**.

**`prom_reinit` (`0x800049c0`).** In order:

1. `flash_write_env` (`0x800073dc`): writes the kernel's copy of the PROM environment back to flash.
2. `set_autopoweron` (`0x800175a0`): programs the wake-up alarm if one was requested.
3. With the power-off flag set: `cpu_powerdown` (`0x8001579c`), which does not return.
4. `ecc_disable` (`0x8000d8d0`): stores 0 to CRIME offset `0x200` (`0xb4000200`), MC Status/Control (see [CRIME](../../devices/crime/README.md)), which turns off memory error checking.
5. `early_gbe_stop` (`0x8000cb74`): stops the graphics back end's DMA.
6. `update_flash_version` (`0x80006b64`), then `flash_version(0)`: if the major flash version is 2 or more, the target is `0xbfc00100`; otherwise `0xbfc00000`.
7. An indirect jump (`jalr` through `a2`) to the target with `a0` = 5 (Restart).

**`prom_autoboot` (`0x80004934`)** is the same without `set_autopoweron`, with `a0` = 6 (Reboot), and with the power-off flag set it takes the `prom_reinit` path instead. After a panic, `rebound` or the reboot-on-panic setting picks `prom_autoboot` or a spin. **established** (source and disassembly agree).

So IRIX enters the PROM by a direct jump to the re-entry point, not through the ARCS vector table that the PROM installs (which wraps the same re-entry routine: [prom-sloader](../../software/firmware/ip32/prom-sloader.md), "Re-entry"). The target is in `a2` and the reason is in `a0`; the existing page says the PROM expects the target in `t9`, which this kernel does not set. Whether the PROM reads `t9` on these reasons was not checked (**unknown**; would be settled by reading the reason-5 and reason-6 path from `0xbfc00100`). The one store to a CRIME register on the whole path is the `0x200` store in step 4; there is no store of the soft-reset (`0x400`) or cold-reset (`0x800`) bit to CRIME's CPU interface control register (`0xb4000008`) in `prom_reinit` or `prom_autoboot`. **established**.

## What the PROM does with reason 5 and 6

| Reason | Routine (4.18) | Behaviour | Grade |
|---|---|---|---|
| 5, Restart | `0x810006f4` | Shows "Okay to power off the system now. Press any key to restart.", checks for autoboot (`0x81039ac0`), then runs the menu loop (`0x810000e0`) | established |
| 6, Reboot | `0x81000768` | Autoboots (`0x81045a20`); if that fails prints "Unable to boot; press any key to continue" and enters the interactive monitor (`0x81000578`) | established |

Neither routine calls the hard reset directly (their callees were not read, so a reset deeper down is **unknown**). The PROM's own halt routine (reason 3) is the one that ends in `cpu_hardreset`, which sets the cold-reset bit (`0x800`) in that register; IRIX never calls reason 3. So on the O2 a restart or halt requested by IRIX is a software re-run of the PROM's start flow with the memory controller and graphics quiet, not a CRIME reset. The answer to the census puzzle is therefore that the kernel needs no reset store: it never resets the hardware. **established** for the kernel and PROM entry; **inferred** that nothing below the two routines resets, since their callees are unread.

## Not settled

| Unknown | What would settle it |
|---|---|
| Whether any callee of the reason-5 or reason-6 routine sets a CRIME reset bit | Listing `0x81039ac0`, `0x81045a20` and `0x810000e0` and their callees |
| Whether the re-entry code reads `t9` for reasons 5 and 6 | Reading the reason dispatch at `0xbfc00100` |
