# O2 PROM `firmware` segment: what the code pages leave open

Question. What do the parts of the 4.18 `firmware` segment that the code reading did not settle do? The settled parts are on
[the start page](../software/firmware/ip32/prom-firmware-start.md), [the environment page](../software/firmware/ip32/prom-firmware-env.md),
[the console page](../software/firmware/ip32/prom-firmware-console.md), [the ARCS page](../software/firmware/ip32/prom-firmware-arcs.md) and
[the memory page](../software/firmware/ip32/prom-firmware-memory.md).

Status: **unknown** for everything below. Route for each: read the named routine in the held 4.18 image; hardware reads need the
repository owner's agreement and a plan that names each register's side effects.

- **Defaults path on the factory segment.** Whether the environment creation call (`0x810394d0`) behaves as read when it overwrites
  the factory image's empty `env` segment. The defaults path has not been run on a QEMU model or hardware. Route: a run that starts
  from the factory flash image, with the flash write enable modelled.
- **Routines not yet re-read.** The descriptor editing routines (`0x810167a8`, `0x81016568`, `0x81016684`), the transfer-engine
  window mapping (`0x810072b0`), the console ring and receive handler (`0x81017ea0` to `0x810181d8`), the serial open, ioctl, read,
  status and init routines, the timeout (`0x81023e90`), the path resolver and component search (`0x8100f640` to `0x810101e0`), Read,
  Write, Close, Seek and the other I/O entries, the menu runner and the graphical drawing, and the number parser behind `DEBUG`,
  `VERBOSE` and `_udpcksum`. Route: read each in full and grade it.
- **Other CPU families' cache set-up.** The R4000 (`0x81005cc0`), R46xx (`0x81006170`), R5000 and RM7000 initialisers, and the
  hit, fill and tag routines they install. The R5000 route is partly on [prom-r5000.md](../software/firmware/ip32/prom-r5000.md). Route: read
  them in the held image; none has run on hardware.
- **The exception handlers.** The general-exception (`0x810175c0`) and TLB-miss (`0x810176b8`) handlers' register save, cause decode
  and frame restore, and the per-CPU exception record's frame and stack fields. Route: read the handlers.
- **Private vector entries 1, 2 to 4, 8 and 11, and the parameter block's length `0x48`.** Their roles need a program that calls them.
  Route: a loader or kernel image run on a model with the vector watched, then the kernel's use of the block.
- **Tag-0 install records and the second tree builder.** Same as the driver-table and unused-copy entries in
  [ip32-prom-software.md](ip32-prom-software.md).
- **The two control-request variables** at `0x81061788` and `0x81061824`: what reads them. Route: search the image for loads of those
  words.
- **Whether the transfer engine finishes each clear window** before the next stage runs. The code waits only for five free slots.
  Route: the CRIME specification's status text, then a model that delays completion.
- **Graphical menu and `ESC[35h`.** What the console-mode escape selects on a display and how the graphical menu behaves; no model
  has run it. Route: a display-console model run with the menu on screen.

## GBE, video i2c and keyboard

Status: **unknown**. Routes: read the named routine in the held image, or a model run that exercises it.

- **Quiesce polls for 1, the kernel's stop routine for 0.** [The GBE firmware page](../software/firmware/ip32/prom-firmware-gbe.md) records the PROM quiesce (`0x8100db6c`) waiting for the three DMA enables to read 1; the kernel routine on [the GBE page](../devices/gbe/README.md) waits for them to read clear. Route: read both loops again for polarity, then the specification's status text.
- **GBE i2c register polarity.** The PROM treats a written 1 as pulling a line low; the specification gives reset state 1. See [the video i2c page](../software/firmware/ip32/prom-firmware-video-i2c.md). Route: the specification section 2.11 text.
- **Colour-map FIFO wait.** The PROM waits for the field to read 0 on revision 1 and 0x3f otherwise, though the specification calls it free entries. Route: the specification's FIFO text.
- **Meaning of CRIME rendering-engine `0x400` bit 0.** The PROM takes it as the CRM revision. Route: the CRIME specification and the driver-side use.
- **Fill, pixel, glyph and copy display operations, the EDID timing path, brightness-down, byte-read routines, MACE video block loader and chip register routines, keyboard decoder string selection and `poll_input`.** Read once only. Route: read each in full.
- **fr_CH layout write past the map.** What the word at `0x81062310` is used for beyond the two loads at `0x810201b4` and `0x810201f8`, and whether choosing `fr_CH` damages it. Route: read those two routines in full.
