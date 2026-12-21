# PROM pages: Origin 300, Origin 3000, Onyx 300, Onyx 3000, Fuel and Tezro (IP34, IP35)

The PROM pages for this family. Which held PROM images have IRIX source, and how they match it, is in [source-coverage.md](../source-coverage.md). Every family: [software/firmware](../README.md).

Decoded output for every published IP35 image (segment table, decoded tables, strings, routine names): [generated/](generated/); how it is regenerated is in [the firmware README](../README.md#generated-output).

## Pages

- [boot-flash.md](boot-flash.md): IP35 boot flash: the address windows and the two PROM positions
- [ip34-prom-node-identity-and-module-number.md](ip34-prom-node-identity-and-module-number.md): IP35 PROM 6.210: the node identity fallback, the LastModule lookup and the CPU count (read for the Fuel)
- [ip35-board-word-and-config-block.md](ip35-board-word-and-config-block.md): IP35 PROM: the board-identification word, the processor configuration table and the flash configuration block
- [ip35-boot-probe-registers.md](ip35-boot-probe-registers.md): IP35 boot: four register accesses that read like noise
- [ip35-prom-cpu-config-table.md](ip35-prom-cpu-config-table.md): IP35 PROM: the processor speed table, what feeds it, and what it cannot describe
- [ip35-prom-l1-brick-class.md](ip35-prom-l1-brick-class.md): IP35 PROM: what it does with the system controller's brick type, and which board names it knows
- [ip35-prom-memory-bank-config.md](ip35-prom-memory-bank-config.md): IP35 PROM: how the memory-controller bank configuration word is read, written and sized
- [ip35-prom-mp-presence-poll.md](ip35-prom-mp-presence-poll.md): IP35 PROM: how the processors publish presence and what ends their waits
- [ip35-prom-pod-mode-and-live-config.md](ip35-prom-pod-mode-and-live-config.md): IP35 PROM: entering POD mode, and what its configuration report shows for the processor
- [ip35-prom-poll-timing.md](ip35-prom-poll-timing.md): IP35 PROM: how long the start-up polls and waits really take, how the real-time counter is set, and what the barrier's skew margin is
- [ip35-prom-reset-barrier.md](ip35-prom-reset-barrier.md): IP35 PROM: the reset barrier, boot-master election, progress registers and interrupt-line self test
- [prom-assets.md](prom-assets.md): IP35 PROM visual assets: logos, dispatch logic, fonts and 6.131 easter egg
- [prom-baseio-io9-init.md](prom-baseio-io9-init.md): IP35 PROM and the base I/O: how the board record is built, how the BaseIO monitor finds its devices, and its Ethernet and SCSI start-up checks
- [prom-boot-waits-and-reply-parser.md](prom-boot-waits-and-reply-parser.md): IP35 PROM 6.210: the waits behind the stall, the L1 reply parser and the UART inputs
- [prom-bridge-interrupt-stores.md](prom-bridge-interrupt-stores.md): IP35 PROM 6.210: every store to a bridge's interrupt registers, its Device registers and PCI configuration offset 0x3c
- [prom-console-and-progress-codes.md](prom-console-and-progress-codes.md): IP35 PROM 6.210: progress codes, the console selection routine and the node-to-node console words
- [prom-console-input.md](prom-console-input.md): IP35 PROM 6.210: what the boot PROM does when no PS/2 keyboard or mouse answers
- [prom-cpu-config-validator.md](prom-cpu-config-validator.md): IP35 BaseIO monitor: how it validates each node's CPU configuration record
- [prom-environment.md](prom-environment.md): IP35 PROM environment: the base I/O NVRAM and the CPU PROM log in node flash
- [prom-fuel-class-paths.md](prom-fuel-class-paths.md): Fuel (IP34) in the IP35 PROM 6.210: which image, the PS/2 diagnostic and the base I/O type letter
- [prom-global-barrier-sites.md](prom-global-barrier-sites.md): IP35 PROM: the global barrier routine and the places the boot calls it
- [prom-host-xio-port.md](prom-host-xio-port.md): IP35 PROM 6.210: how the node's own crossbar (XIO) port is chosen
- [prom-io-link-rate-check.md](prom-io-link-rate-check.md): IP35 PROM: the I/O link rate check ("Found link to I/O module ... set to 400Mhz. Expected 600Mhz")
- [prom-kona-widget-discovery.md](prom-kona-widget-discovery.md): IP35 PROM 6.210: how a graphics widget on a node's crossbar becomes a KLCONFIG graphics board
- [prom-l1-link-and-delay-loop.md](prom-l1-link-and-delay-loop.md): IP35 PROM 6.210: the delay loop at 0x1fc6b834 and the node side of the L1 link
- [prom-l1-request-timeouts.md](prom-l1-request-timeouts.md): IP35 PROM 6.210: what the boot PROM does when the system controller does not answer
- [prom-lead-test-and-shared-uart.md](prom-lead-test-and-shared-uart.md): IP35 PROM 6.210: the lead-processor test and the node's shared L1 UART
- [prom-md-config.md](prom-md-config.md): IP35 PROM: every write to the memory controller's bank configuration during boot
- [prom-memory-bringup.md](prom-memory-bringup.md): IP35 PROM 6.210: the order of everything written to the memory controller before bank 0 is used, with the waits
- [prom-module-ids.md](prom-module-ids.md): IP35 PROM: how module ids are formed, and what the duplicate rack/bay check compares
- [prom-multiprocessor-start.md](prom-multiprocessor-start.md): IP35 multiprocessor start: who starts the other processors, the per-processor registers, the waits and the Tezro topology
- [prom-partition-fences-and-reset.md](prom-partition-fences-and-reset.md): IP35 PROM 6.210: the router flag word, the partition fence step, and what a reset leaves behind
- [prom-rack-bay-consistency.md](prom-rack-bay-consistency.md): IP35 PROM: what "L1 provides an inconsistent rack and bay location" compares, and when it runs
- [prom-restart-blocks.md](prom-restart-blocks.md): IP35 PROM 6.210: the per-processor launch blocks the PROM leaves for the OS
- [prom-router-role-flags.md](prom-router-role-flags.md): IP35 PROM: how the router role bits are stored, read back and printed, and what the L1 `router` command reports
- [prom-tod-clock.md](prom-tod-clock.md): IP35 PROM 6.210: reading the time-of-day clock
- [readings/IP35-eeprom.o.md](readings/IP35-eeprom.o.md): Readings: `IP35/usr/cpu/sysgen/IP35boot/eeprom.o`

## Open questions

- [fuel-prom-log-and-hub-nic.md](../../../questions/fuel-prom-log-and-hub-nic.md): Fuel: the factory contents of the PROM log, and where the base I/O's node identity value comes from
- [ip35-board-class-and-flash-record.md](../../../questions/ip35-board-class-and-flash-record.md): IP35 PROM: the board class of IP53 and IP59 node boards, the machine-type word, and the early flash check
- [ip35-prom-cache-staging.md](../../../questions/ip35-prom-cache-staging.md): IP35 PROM cache staging: do the later cached fetches hit the lines the routine staged?
- [ip35-prom-ioc4-diagnostic-expectations.md](../../../questions/ip35-prom-ioc4-diagnostic-expectations.md): IP35 PROM diagnostics of the IOC4 and the PIC: open points
