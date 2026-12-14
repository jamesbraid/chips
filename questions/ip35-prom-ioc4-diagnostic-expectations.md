# IP35 PROM diagnostics of the IOC4 and the PIC: open points

Open after adding [the configuration-space check](../devices/pic/notes/prom-pci-config-reset-diagnostic.md), [the serial-DMA
diagnostic](../devices/pic/notes/prom-ioc4-serial-dma-diagnostic.md) and the Bedrock-address section of
[the PIC facts page](../devices/pic/facts-outside-census.md). Each entry: question, routes tried, next route.

## What the second path of the serial-DMA diagnostic programs

[software now] The mode-dependent path at `0x1fc4716c` to `0x1fc4732c` programs a second set of IOC4 registers through a
second pointer and polls a second buffer at `+0x7e8` (`0x1fc47390`). Routes tried: the entry and first path, read in full.
Next: read `0x1fc47190` to `0x1fc47800` and the helpers `0x1fc45ae0`, `0x1fc45a2c` and `0x1fc45990`.

## How a PIC delivers the bridge diagnostic's interrupt from two 32-bit stores

[missing source] `bridge_sanity` programs the widget interrupt destination with 32-bit stores of the low word of each of the
upper and lower registers (`+0x34`, `+0x3c`), in Bridge format. The public OpenBSD driver says the PIC lower register is
64 bits and needs the whole address, and that the upper register is hardwired to zero. A real Tezro prints no failure for
this diagnostic, so the PIC does deliver it. Routes tried: both drivers, the PROM listing. Next: a bus capture of the XIO
write the PIC emits for the first test, or the PIC programmer's reference (*PCI Interface Chip (PIC) Volume II
Programmer's Reference*, revision 0.8, the title the 2.4 Linux header cites; no copy found).
