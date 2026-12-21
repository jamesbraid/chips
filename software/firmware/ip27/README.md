# PROM pages: Origin 2000 and Onyx2 (IP27)

The PROM pages for this family. Which held PROM images have IRIX source, and how they match it, is in [source-coverage.md](../source-coverage.md). Every family: [software/firmware](../README.md).

Decoded output for every published IP27 and IO6 image (segment table, decoded tables, strings, routine names): [generated/](generated/); how it is regenerated is in [the firmware README](../README.md#generated-output).

## Pages

- [boot-flash.md](boot-flash.md): IP27 boot flash: how the Hub presents the flash, command addresses, and whether anyone runs from the remote window
- [cross-node-boot-checks.md](cross-node-boot-checks.md): IP27 PROM across nodes: advertisement word, discovery, barrier, number distribution and launch
- [firmware-handoff-structures.md](firmware-handoff-structures.md): IP27 firmware hand-off structures: low-memory map, parameter block, call vectors, hardware directory, global data area, launch blocks and memory descriptors
- [prom-assets.md](prom-assets.md): IP27 and IO6 PROM visual assets: logo, tagline, fonts, cursors and border frames
- [prom-boot-loader.md](prom-boot-loader.md): IP27 base I/O PROM: how it picks, loads and refuses a program, and why it has no os_type
- [prom-boot-status-and-cache-as-ram.md](prom-boot-status-and-cache-as-ram.md): IP27 PROM boot-status register (FPR0) and the cache-as-RAM phase
- [prom-change-node-id.md](prom-change-node-id.md): IP27 PROM Change-Node-ID: what is re-based, what protects the window, and what still uses low addresses
- [prom-console-input.md](prom-console-input.md): IP27 PROMs: keyboard detection and the console choice with no keyboard
- [prom-console-selection.md](prom-console-selection.md): IP27 CPU PROM: which serial console it picks, and what the node LEDs show while it waits for a key
- [prom-environment.md](prom-environment.md): IP27 PROM environment: the base I/O Timekeeper NVRAM and the node flash log
- [prom-memory-sizing.md](prom-memory-sizing.md): IP27 PROM: how it sizes memory through the Hub back door (progress code 0x4b)
- [prom-module-controller-and-stored-state.md](prom-module-controller-and-stored-state.md): IP27 PROM 6.156 on a one-processor Origin 200: what it asks the module controller, and what stored state it needs
- [prom-multiprocessor-start.md](prom-multiprocessor-start.md): IP27 PROM multiprocessor start-up: the pair liveness check, the early stack and the peer wait
- [prom-node-numbering.md](prom-node-numbering.md): IP27 PROM node numbering: the order of the Hub writes, and what the other processors do meanwhile
- [prom-pod-monitor.md](prom-pod-monitor.md): IP27 CPU PROM: the POD monitor prompt, its commands and how to switch its console
- [prom-routing-tables.md](prom-routing-tables.md): IP27 PROM 6.156: node numbers, routing tables and reaching nodes beyond the partner
- [prom-soft-reset-and-node-number.md](prom-soft-reset-and-node-number.md): IP27 PROM: soft reset, kernel restart options, port reset scope and node-number survival

## Open questions

- [ip27-prom-pair-timing-and-peer-flags.md](../../../questions/ip27-prom-pair-timing-and-peer-flags.md): IP27 PROM: pair timing, the port-reset restart and the peer exception flag
