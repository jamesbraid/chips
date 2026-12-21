# PROM pages: O2 (IP32)

The PROM pages for this family. Which held PROM images have IRIX source, and how they match it, is in [source-coverage.md](../source-coverage.md). Every family: [software/firmware](../README.md).

Decoded output for every published IP32 image (segment table, decoded tables, strings, routine names): [generated/](generated/); how it is regenerated is in [the firmware README](../README.md#generated-output).

## Pages

- [prom-assets.md](prom-assets.md): O2 PROM visual and audio assets: palette, gradient, fonts, icons, logo, tunes and menu layout
- [prom-console-input.md](prom-console-input.md): O2 PROM 6.5.30: what it does when no PS/2 keyboard or mouse answers
- [prom-environment.md](prom-environment.md): O2 PROM environment: the flash "env" segment, its checksums and how setenv writes it
- [prom-firmware-arcs.md](prom-firmware-arcs.md): O2 PROM `firmware` segment: ARCS entry points, path names, device names, the component tree and the restart block
- [prom-firmware-console.md](prom-firmware-console.md): O2 PROM `firmware` segment: the MACE 16550 console driver, console open, power-on message, autoboot check and menu output
- [prom-firmware-env.md](prom-firmware-env.md): O2 PROM `firmware` segment: environment store code, flash segment finder, ID chip, CPU clock and power-request poll
- [prom-firmware-gbe.md](prom-firmware-gbe.md): O2 PROM `firmware` segment: GBE display bring-up, the display operations table and the uncached tile pool
- [prom-firmware-keyboard.md](prom-firmware-keyboard.md): O2 PROM `firmware` segment: the PS/2 keyboard and mouse driver, probes, tree nodes and layout table
- [prom-firmware-memory.md](prom-firmware-memory.md): O2 PROM `firmware` segment: memory size, ARCS memory descriptors, the memory clear, the parameter block and vectors, panic and shared helpers
- [prom-firmware-start.md](prom-firmware-start.md): O2 PROM `firmware` segment: entry, main sequence, CPU and cache set-up, exception stubs
- [prom-firmware-video-i2c.md](prom-firmware-video-i2c.md): O2 PROM `firmware` segment: the monitor and flat-panel i2c buses on GBE, and the A/V timing set-up on the MACE i2c controller
- [prom-memory.md](prom-memory.md): O2 PROM memory sizing: how the first stage probes, orders and programs the CRIME banks
- [prom-post1.md](prom-post1.md): O2 PROM `post1` segment: what it does, in order
- [prom-r5000.md](prom-r5000.md): O2 PROM and the R5000: which Config bits the firmware reads, writes and assumes
- [prom-rom.md](prom-rom.md): O2 system ROM: decode, flash aliasing and reset fetch
- [prom-sloader.md](prom-sloader.md): O2 PROM first-stage loader (`sloader`): reset sequence, re-entry, segment finder and serial recovery loader
- [prom-software.md](prom-software.md): O2 PROM software: layout, environment, console, ARCS tables, configuration tree, boot menu
- [readings/sbin-stand-symmon.IP32.md](readings/sbin-stand-symmon.IP32.md): Readings: `sbin/stand/symmon.IP32`

## Open questions

- [ip32-prom-firmware.md](../../../questions/ip32-prom-firmware.md): O2 PROM `firmware` segment: what the code pages leave open
- [ip32-prom-sloader-post1.md](../../../questions/ip32-prom-sloader-post1.md): O2 PROM first stage and `post1`: what the two pages leave open
- [ip32-prom-software.md](../../../questions/ip32-prom-software.md): O2 PROM software: what the first reading left open
