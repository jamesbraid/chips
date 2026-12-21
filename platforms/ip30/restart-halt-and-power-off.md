# Octane and Octane2 (IP30): how IRIX restarts, halts and powers off

Questions answered: what IRIX's `mdboot`, `prom_reboot` and `prom_reinit` do on the Octane family for restart, halt and power-off, whether each calls a PROM entry point or writes registers, and what the PROM entries do.

Sources: the IRIX 6.5.7 source (shutdown and board code), read and described in our own words; the 6.5.22 `unix.IP30` kernel (addresses below); PROM 4.17 (`IP30prom.bin`, sha256 `ee4722ca…`, base `0xbfc00000`), listed with a MIPS disassembler. Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown. Nothing was run on hardware.

## Short answers

| Operation | What IRIX does | Grade |
|---|---|---|
| Restart (function 1) | Silences the audio, then calls the ARCS Reboot vector. No register write for the reset itself. | established |
| Halt (functions 0, 2 and 3) | The same steps with the ARCS **Restart** vector on every processor, which shows "Okay to power off the system now. Press any key to restart." and restarts. The Halt vector is never called. | established |
| Power off (function 9, power switch) | `cpu_soft_powerdown`: the kernel drives the clock chip's power-active bit itself. No PROM call. | established |

## The path

`mdboot` (6.5.22 `0xa8000000201a859c`) dispatches as on the other platforms: function 0 ends at `prom_reboot` (`0xa8000000201a8be0`); function 1 at `prom_autoboot` (`0xa800000020004464`); functions 2 and 3 print "Sorry, no interactive reboot." and "Sorry, no standalone exec." and end at `prom_reboot`; function 9 sets the power-off flag first. `prom_reboot` calls `prom_reinit` unless the machine has panicked; after a panic the PROM variable `rebound` or the reboot-on-panic setting chooses `prom_autoboot` or a spin in `cpu_waitforreset` (`0xa80000002000c470`). **established**.

- `prom_autoboot` silences the audio. With the flag set it takes the `prom_reinit` path; otherwise it calls the ARCS vector at offset `0x30` (slot 6, Reboot).
- `prom_reinit` (`0xa8000000200044a8`): on the master processor only, it silences the audio, programs the wake-up alarm if one was requested (`set_autopoweron`, `0xa80000002000c8e0`) and, with the flag set, calls `cpu_soft_powerdown` (`0xa80000002000ccd0`), which does not return. Every processor that gets past that calls the ARCS vector at offset `0x28` (slot 5, Restart).

The vector slots are 8 bytes wide on this 64-bit firmware, so slot 5 is offset `0x28` and slot 6 is `0x30`. **established** (kernel code and PROM stubs agree, below). The kernel stores to no reset register on these paths; the only reset store in the Octane's PROM is in the secondary-processor wait described below.

## `cpu_soft_powerdown`

It calls the flat-panel power-off hook if one is registered, drains the console, masks the HEART AC-fail interrupt, and talks to the DS1687 clock chip through the IOC3 serial-bus window. The steps, in order: write `0x30` to register `0x0A` (select bank 1, oscillator on); write `((old & 0x2a) | 0x81)` to register `0x4B` (enable kick-start and the auxiliary battery); then loop: write `0x08` to register `0x4A` (set the PAB bit, which switches the power supply off), read register `0x0E`, wait 10 seconds (10,000,000 microseconds in the binary), repeat. **established** (source and disassembly). Register meanings are on [DS1685](../../devices/ds1685/README.md); the same sequence on the O2 is on [power-off-and-wake](../ip32/power-off-and-wake.md).

## PROM entries (PROM 4.17)

| Address | What it is | Grade |
|---|---|---|
| `0xbfc304c0` | Halt stub: jumps to `0xbfc30990`, which loads `s0` = 1 and jumps to the common routine `0xbfc30aa8` | established |
| `0xbfc304c8` | PowerDown stub: jumps to `0xbfc582f4`, the same DS1687 sequence as `cpu_soft_powerdown` (it also clears register `0x4A` first) with a 10 second wait of 125,000,000 counts at 12.5 MHz | established |
| `0xbfc304d0` | Restart stub: `0xbfc309a0`, `s0` = 3 | established |
| `0xbfc304d8` | Reboot stub: `0xbfc309a8`, `s0` = 4 | established |
| `0xbfc304e0` | EnterInteractiveMode stub: `0xbfc309b0`, `s0` = 5 | established |

The common routine `0xbfc30aa8` compares the HEART processor ID (`0xaff50000`) with the boot processor's number held at `0xa800000000000410`.

- **Secondary processor:** waits up to 75,000,000 HEART counts (about 6 seconds) for an interprocessor interrupt from the master, then loops setting HEART MODE bit 22 (store at `0xbfc30b7c`), the soft reset described on [HEART](../../devices/heart/README.md). So a secondary processor that is not woken resets itself. **established** (listing); the hardware effect of bit 22 is inferred there.
- **Master processor:** wakes the others, waits 50 ms, runs a warm reset of the I/O side (`0xbfc58440`; the name and role are inferred from its callers), the I/O initialisation (`0xbfc35f80`), de-asserts the IOC3 data-queue-manager and calls `0xbfc30e30`, then PROM state initialisation (`0xbfc333f0` with `s0`). Then it dispatches: 3 runs restart (`0xbfc335e4`, dialog "Okay to power off the system now. Press any key to restart." at file offset `0x923e5`), 1 runs halt (`0xbfc33584`), 4 runs reboot (`0xbfc3668c`), 5 runs the monitor (`0xbfc3498c`). **established** for the addresses; what each end routine does after its dialog was not read.

IRIX never calls the Halt or PowerDown vectors, so on a shutdown driven by the kernel the halt routine and the PROM's own DS1687 sequence at `0xbfc582f4` are not reached. Who else calls them was not traced (**unknown**).

## Not settled

| Unknown | What would settle it |
|---|---|
| Whether the restart or reboot routine, or a callee, ends in a HEART or Crosstalk reset | Listing `0xbfc335e4`, `0xbfc3668c` and their callees |
| Whether other PROM builds differ at these stubs and the common routine | The same listing on each held image |
