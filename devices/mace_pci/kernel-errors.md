# MACE PCI error causes: what shipped O2 software does

What IRIX 6.5.30, PROM 4.18 and the standalone diagnostics expect of the MACE PCI error address, error flags and control registers. The layouts are in [registers.toml](registers.toml). The handler's full decode, the kernel's start-up writes and the absent-hardware probes are on [the MACE page](../mace/README.md#pci-error-path-established-mace_pci_error-pci_error_intr-badaddr-vec_dbe-mlreset); CRIME's side is in the crime repository, `devices/crime/errors.md`.

## Sources

Binaries, sha256: `pcimh.o` `c092a7a45a20151f82e90c524d77fac698efd1d93483fcd0ef04164544cb0cb0`; `ide.IP32` `9c2ded7e65b68405131606bc34389872c89307c8089fe2f7df5b01454aafea13`; `symmon.IP32` `12d8ecedae658546c92999b23e3a6526e166d7af8d14ff8cc91fc1a67a69d2d7`; PROM 4.18 `ip32prom.image` `11230c353cb14fcc50ede286df228e169e32fc9e5a2206276ae29c259fafb23c`. Everything below is established from those addresses. These are software expectations, not measurements of a part.

## Flag names the kernel prints

The table `pcimh.o` passes to its error message (`.data` 0x70 to 0x140) names the flag bits, the same meanings as the specification's:

| Bit | Kernel's name |
|---|---|
| 31 | master abort |
| 30 | target abort |
| 29 | data parity error |
| 28 | retry error |
| 27 | illegal command |
| 26 | system error |
| 25 | interrupt test |
| 24 | parity error |
| 23 | overrun |

## A configuration read of an absent device

Software finds an absent device from the flags, not only from the data. The PROM (image 0x1af90 to 0x1afc8) and `ide.IP32` (0xa00ee4a8 to 0xa00ee4d8) read CONFIG_DATA, then at once read the error flags. With bit 31 set they return all ones and write the flags back with only bit 31 cleared (`& 0x7fffffff`); the ones written to the other bits preserve them. So bit 31 must be set by the time the data read returns, and writing 0 to it alone must clear it.

## Error checks after SCSI commands

PROM 4.18 (image 0x2300c to 0x23050) and `ide.IP32` (0xa00f4e94 to 0xa00f4ed8) test the flags against `0xfd000000` (bits 31 to 26 and 24). Non-zero: they read the error address, print both, and store 0 to the flags.

## Start-up

- PROM 4.18 stores 0 to the flags, then `0xff000500` to control (image 0x2d13c to 0x2d154). `symmon.IP32` `init_pci` does the same (0xa0028184 to 0xa00281a4).
- The kernel's error handler reads the flags, then the address, then stores 0 to the flags (`mace_pci_error`, `pcimh.o` 0x21f4 to 0x221c). No kernel path stores anything but 0 there.

## The diagnostic's PCI test

`ide.IP32`'s "PCI config space addr data test" (0xa00bc360 to 0xa00bc8f8):

1. Reads the revision register (`+0xc`), writes `0xff000503` to control and requires the same value back.
2. Reads configuration register 0 of devices 1 to 3 on bus 0. Device 1 reading all ones fails the test.
3. On device 1, walks a one through bits 8 to 31 of the first base address register (`+0x10`), then writes four patterns (multiples of `0x55555555`), comparing bits 31 to 8; and writes byte values to the interrupt line register (`+0x3c`), comparing bits 7 to 0. It restores both.
4. Writes `0xff000500` to control and 0 to the flags.

So the test needs a device in slot 1 whose base address register holds every bit from 8 up.

## Unknown

- Whether a master abort also raises CRIME input 7 while its enable bit is set, and whether software relies on it. The kernel's handler expects it (it silences exactly that case), and no held software measures the timing. A MACE document giving the order of flag, data and interrupt would settle it.
