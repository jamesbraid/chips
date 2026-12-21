# PROM pages: Octane and Octane2 (IP30)

The PROM pages for this family. Which held PROM images have IRIX source, and how they match it, is in [source-coverage.md](../source-coverage.md). Every family: [software/firmware](../README.md).

Decoded output for every published IP30 image (segment table, decoded tables, strings, routine names): [generated/](generated/); how it is regenerated is in [the firmware README](../README.md#generated-output).

## Pages

- [prom-arcs-tree.md](prom-arcs-tree.md): IP30 PROM: the ARCS component tree and its identifier strings
- [prom-assets.md](prom-assets.md): Octane (IP30) PROM visual assets: palette, gradient, fonts, icons and wordmark
- [prom-boot-tune.md](prom-boot-tune.md): IP30 PROM 6.5 Rev 4.17: the boot tune and the one read that checks it
- [prom-console-input.md](prom-console-input.md): IP30 PROM: keyboard detection and the console choice with no keyboard
- [prom-environment.md](prom-environment.md): IP30 PROM environment: the DS1687 NVRAM and the flash PDS
- [prom-keyboard-diagnostic.md](prom-keyboard-diagnostic.md): IP30 PROM: the "IOC3 keyboard/mouse" power-on test and the "Diagnostics failed" stop
- [prom-pci-assignment.md](prom-pci-assignment.md): IP30 PROM: how it assigns PCI addresses to a card behind a Bridge or XBridge
- [prom-scsi-scan.md](prom-scsi-scan.md): IP30 PROM and IRIX kernel: which SCSI target IDs are probed at boot, and the empty-bus diagnostic
