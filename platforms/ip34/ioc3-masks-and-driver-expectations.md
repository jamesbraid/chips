# Fuel (IP34): which IOC3 functions IRIX enables for class 0x4000, and what OpenBSD assumes about the same board

The IRIX 6.5.30 IP35 IOC3 driver picks the enabled-function mask from the node's board class, and class `0x4000` (the Fuel)
is the only one that gets the PS/2 and parallel-port functions; OpenBSD and the Fuel guide agree on the function set but not
on the Origin 300.

Method: objdump (with relocations) of the shipped IRIX 6.5.30 IP35 boot objects `ioc3.o` (sha256
`5e69438504a0ae29b9076f965733428688412611a0ec55cfc086d4036d689035`), `ioc3_pckm.o` (sha256
`307a39f751ae13a4f145174af74695223c142587eb13625b3d79443222bb3f00`) and `ecpplp.o`; offsets are into each object's `.text`.
Public sources were fetched and read: OpenBSD `sys/arch/sgi/pci/ioc.c` and `iocreg.h`, `sys/arch/sgi/sgi/l1.c` and `l1.h` at
`7011342f6a72` (the pin of [the IOC4 OpenBSD page](../../devices/ioc4/openbsd.md)). Nothing was run. The register side of the
IOC3 is on [the chip page](../../devices/ioc3/README.md).

## 1. The IRIX mask by board class (established)

- **The class source.** `ioc3_attach` (`ioc3.o` `0x38c`) loads the 64-bit board word through the first doubleword of its literal
  pool, `0x9000000034000000`, plus the node number shifted left 33 (the node is bits 39:33 of a saved address, **inferred** to be the chip's window address,
  `0x588` to `0x59c`), and masks bits 15:12 (`0x5a4` to `0x5a8`). The pool's second doubleword is `0x9000000014000000`, used
  for the local-node tests below. Both are the words of [the board-word page](../../software/firmware/ip35/ip35-board-word-and-config-block.md).
- **The three masks** (each stored with `ioc3_subdev_enables`):

  | Class (bits 15:12 of the word) | Mask | Bits set | Read at |
  |---|---|---|---|
  | `0x4000` (Fuel) | `0x79` | 0, 3, 4, 5, 6 | `0x5c0` to `0x5c4`, `0x7fc` to `0x804` |
  | `0x8000` (Origin 300) | `0xb1` | 0, 4, 5, 7 | `0x5ac` to `0x5b0`, `0x820` to `0x824` |
  | any other | `0x91` | 0, 4, 7 | `0x5d0` |

  All three paths rejoin at `0x5d4`. The meanings of the bits are from [the IOC3 page](../../devices/ioc3/README.md): bit 3 is
  tested by `pckm_attach`, bits 4 and 5 by `ioc3_serial_attach` (ports A and B), bit 6 by `plpattach`; bit 0 is inferred to be the
  Ethernet function. Re-read here: `pckm_attach` (`ioc3_pckm.o` `0x5c`) begins with `ioc3_subdev_enabled(vertex, 3)` (`0x64` to
  `0x74`) and `plpattach` (`ecpplp.o` `0x354`) with `ioc3_subdev_enabled(vertex, 6)` (`0x39c`). No routine read tests bit 7;
  its role is **unknown**. So a Fuel's IOC3 has the keyboard and parallel functions enabled, the Origin 300's and the others'
  have neither, and the Fuel has ports A and B like the Origin 300.
- **Established: the PS/2 attach is class `0x4000` only.** After `ioc3_serial_attach` (`0x6e0`) the attach compares the local
  board word (`0x6e8` to `0x6f8`) with `0x4000` and calls `pckm_attach` (`0x810`) only on a match; other classes return (`0x70c`)
  without it.
- **Established: the default mask.** `ioc3_subdev_enabled` (`0x13bc`), when it has no stored mask for the slot, uses `0xdf`
  (bit 5 clear) unless the local class is `0x4000`, in which case it uses `0xff` (`0x13f0` to `0x1408`). The chip page's
  "default `0xff`" holds for the Fuel only; it was read in the IP27 object, which has no class test.
- **The second interrupt.** `ioc3_intb_needed` (`0x14d4`) tests `mask & 0xfa` (`0x14f0`), so a mask with only bits 0 and 2 would
  not need it ([IOC3 page](../../devices/ioc3/README.md)); the Fuel mask `0x79 & 0xfa` is nonzero. When it is needed and
  function bit 0 is enabled, `ioc3_attach` allocates one PCI interrupt with line argument 2 (`pciio_intr_alloc`, `0x658` to
  `0x664`), connects it and records the interrupt's CPU (`0x674` to `0x6a8`). **Inferred:** line argument 2 is the second PCI
  interrupt pin, from the routine name. Which board trace carries it is **unknown** (see below).

## 2. What OpenBSD assumes (software expectation, not a measurement)

- **Function sets by IP35 subtype** (`ioc.c`, the IP35 case): Origin 300 gets serial A and B, parallel, RTC and Ethernet and no
  keyboard ("Origin 300 onboard IOC3 do not have PS/2 ports", its own comment); the C-brick subtype (its comment: the Origin 3000
  I-bricks have one serial port and no keyboard or parallel port) gets serial A, RTC and Ethernet; every other subtype, including the Fuel, gets serial A and B, parallel, keyboard, RTC and Ethernet. The IRIX mask
  agrees for the Fuel (keyboard, both serial ports, parallel, Ethernet) and for the C-brick subtype's one serial function with no keyboard or parallel
  (IRIX `0x91`). It **differs for the Origin 300**: OpenBSD attaches a parallel child that IRIX's `0xb1`
  does not enable. Which is right for the hardware is **unknown**. OpenBSD's header calls the parallel interrupt a
  "passthrough" (`IOC3_IRQ_LPT`), the same word the Linux header uses for the serial ports.
- **DIMM records.** `l1_get_brick_spd_record` (`l1.c`) reads a DIMM's SPD with the controller request `L1_REQ_EEPROM` (code 6),
  arguments: component address, `L1_EEP_SPD` (4), offset, size. The component address for a Fuel is `4 + dimm`; for a
  C-brick it is `3 + dimm/2 + (4 if dimm is odd)`; for the other IP35 bricks `5 + dimm/2 + (4 if odd)`. OpenBSD's comment
  attributes the difference to the Fuel having one processor module while the others have two. That reasoning is not
  evidence. A Fuel guide page pairs sockets 0 and 2 and requires the first pair (printed pages 31 and 60; not re-read here). So the OpenBSD address maps the Fuel's DIMM indices 0 and 2 to components 4 and 6.
  Whether the shipped PROM asks for the same components was not traced: the record fetch is described on
  [the memory bring-up page](../../software/firmware/ip35/prom-memory-bringup.md) without the component numbers.
- OpenBSD's L1 display routine returns "not supported" for the Fuel (`l1.c`, `l1_display`); the controller side of the display
  request is in [the L1 page](../../devices/l1/fuel-l1-brick-type.md) only for the type letter.

## Not settled

- Which PCI interrupt pin the Fuel's IOC3 uses for each function and how it reaches the Hub: the IRIX request (line argument 2)
  and OpenBSD's pin choice for the SuperIO function must not be merged into one physical pin without a trace or schematic.
- The role of mask bit 7, and whether the Origin 300's IOC3 has a usable parallel function.
- The Fuel's DIMM component numbers in the PROM.

## Sources

- IRIX 6.5.30 IP35 boot objects `ioc3.o`, `ioc3_pckm.o`, `ecpplp.o` (checksums above).
- OpenBSD `sys/arch/sgi/pci/ioc.c` (IP35 case, `ioc_attach`), `sys/arch/sgi/pci/iocreg.h`, `sys/arch/sgi/sgi/l1.c`
  (`l1_get_brick_spd_record`, `l1_display`), `sys/arch/sgi/sgi/l1.h` at `7011342f6a72`.
- SGI, *Fuel Visual Workstation Hardware User's Guide*, 007-4480-001, printed pages 31 and 60 (carried).
