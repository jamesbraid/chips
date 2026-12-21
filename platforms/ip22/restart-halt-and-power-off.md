# Indy and Indigo2 (IP22, IP24): how IRIX restarts, halts and powers off

Questions answered: what IRIX's `mdboot`, `prom_reboot` and `prom_reinit` do on the Indigo2 and Indy for restart, halt and power-off, and whether each step calls a PROM entry point or writes registers. What the PROM entries then do is on [prom-software](../../software/firmware/ip22/prom-software.md) ("Halt, power-down, restart and reboot entries").

Sources: the IRIX 6.5.7 source (shutdown code, the board code for both machines and the PROM start-up code), read and described in our own words; the 6.5.22 `unix.IP22` kernel (one kernel for both machines; addresses below); the Indigo2 PROM 5.3 Rev E (part 070-1367-012, sha256 `7b3eb338…`). The Indy-generation PROM (IP24 5.3 Rev B10) is described only for its reset path, on [prom-software](../../software/firmware/ip22/prom-software.md); its shutdown entries were not read. Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown. Nothing was run on hardware.

## Short answers

| Operation | What IRIX does | Grade |
|---|---|---|
| Restart (`init 6`, function 1) | Silences the bell, resets the GIO option cards, then calls the ARCS Reboot vector. No reset-register write. | established |
| Halt (`init 0`, function 0, 2 and 3) | The same steps with the ARCS **Restart** vector, which shows "Okay to power off the system now. Press any key to restart." and then restarts (that it waits for a key is inferred, see the PROM page). The Halt vector is never called. | established |
| Power off (`shutdown -p`, function 9, power switch) | `cpu_powerdown`: the kernel writes the front-panel word and the clock registers itself. No PROM call (on the Indy a PROM variable can route it through the ARCS PowerDown vector). | established |

## The path

`mdboot` (6.5.22 `0x8816e5d8`) dispatches on the function: function 0 ends at `prom_reboot` (`0x8816ec0c`); function 1 at `prom_autoboot` (`0x880044a4`); functions 2 and 3 print "Sorry, no interactive reboot." and "Sorry, no standalone exec." and also end at `prom_reboot`; function 9 sets the power-off flag first and ends at `prom_reboot`. **established** (source and kernel match).

`prom_reboot` is `prom_reinit` unless the machine has panicked. After a panic the PROM variable `rebound`, or else the reboot-on-panic setting, picks `prom_autoboot` or a spin in `cpu_waitforreset` (`0x8800975c`) that watches the power switch and powers off when it is pressed. **established**.

**`prom_reinit` (`0x88004518`).** On the Indigo2 it turns off the EISA refresh; on both it silences the bell, programs the clock's wake-up alarm if one was requested with `syssgi` (`set_autopoweron`, `0x8800c414`; skipped when no alarm was requested or its time has passed) and resets the GIO option cards (`gioreset`). Then:

- power-off flag clear: call the ARCS Restart vector.
- flag set on an Indigo2: `cpu_powerdown`.
- flag set on an Indy: `cpu_powerdown`, unless the kernel option `prompoweroff` is `y` or `Y`, in which case it calls the ARCS PowerDown vector and, if that returns, the Restart vector.

**`prom_autoboot` (`0x880044a4`).** Silences the bell, resets the GIO cards, and with the flag set takes the `prom_reinit` path; otherwise it calls the ARCS Reboot vector.

The kernel finds the vectors through the system parameter block: it loads the word at `0xa0001020` (block offset `0x20`, the firmware vector) and calls slot `+0x10` (PowerDown), `+0x14` (Restart) or `+0x18` (Reboot). In the Indigo2 PROM those slots hold `0xbfc00620`, `0xbfc00628` and `0xbfc00630`. **established** for the kernel code; the slot contents are in [prom-software](../../software/firmware/ip22/prom-software.md#arcs-system-parameter-block-and-call-table-established). No store to the memory controller's CPU control word is in the source of these paths. **established** (source; the kernel binary was not scanned for that store).

## `cpu_powerdown`

`cpu_powerdown` (`0x88009678`; the 6.5.7 source has the same steps) does, in order:

1. Calls the flat-panel power-off hook if one is registered.
2. Clears the handler of local interrupt vector 13 (some supplies raise an AC-fail interrupt when soft-powered down).
3. In the clock chip (the DS1286 on the peripheral bus at `0x1fbe0000`): sets bit 3 of the command register (`+0x2c`, mask the watchdog alarm) and zeroes the watchdog hundredths and seconds registers (`+0x30`, `+0x34`) so the machine knows the stop was deliberate.
4. Raises the interrupt level to the highest and loops forever: store `0xfffffffe` to the front-panel word at `0x1fbd9850` (bit 0 low turns the supply off, bit 1 is the power-switch interrupt); wait 10 microseconds; if the clock's alarm flag (command register bit 0) is set, set command bit 2 (mask the time-of-day alarm) and read the hour-alarm register (`+0x14`) to clear it.

**established** (source and disassembly). Clock registers are on [DS1286](../../devices/ds1286/README.md), the panel word on [HPC3](../../devices/hpc3/README.md). The loop covers a wake-up alarm that fires while power is going out. The power switch reaches the same routine. The first press sets the power-off flag, programs the wake-up alarm and signals `init` to shut down, with a timeout that ends in `cpu_powerdown` if `init` does not finish; a second press more than a second after the first powers off at once; if `init` cannot be signalled the kernel powers off after a 10 ms debounce. **established** (source).

## Not settled

| Unknown | What would settle it |
|---|---|
| What the IP24 5.3 Rev B10 PROM does at its PowerDown, Restart and Reboot entries | The same listing read as for the Indigo2 image. The source plays a shutdown tune first on the Indy; the image is held but those entries were not read |
| Whether the kernel binary stores to the memory controller's CPU control word anywhere on these paths | A scan of `unix.IP22` for stores to `0xbfa00000` |
