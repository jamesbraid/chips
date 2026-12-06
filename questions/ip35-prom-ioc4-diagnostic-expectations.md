# IP35 PROM diagnostics of the IOC4 and the PIC: open points

Open after adding [the configuration-space check](../devices/pic/notes/prom-pci-config-reset-diagnostic.md), [the serial-DMA
diagnostic](../devices/pic/notes/prom-ioc4-serial-dma-diagnostic.md) and the Bedrock-address section of
[the PIC facts page](../devices/pic/facts-outside-census.md). Each entry: question, routes tried, next route.

## IOC4 Command/Status word at reset

[missing source] The PROM's `io_config_space` expects the IOC4's dword at configuration `+4` to read `0x02200000` under
mask `0xfff7ffff` (Status `0x0220`, Command 0) when its mode bit `0x40` is clear. Whether that is the power-on value, and
whether revisions `0x4f` and `0x53` differ, no source says. Routes tried: the public Linux drivers (they only read and
write the word after enable), a 2005 `lspci -v` listing of a revision `0x4f` IOC4 (66 MHz and medium DEVSEL flags, no raw
dword, after driver start), the 2009 OpenBSD Origin 350 report (revision `0x53`, no Status), the PCI Local Bus
Specification (Status bits 5 and 10:9 are read-only capability fields, with no IOC4 value). Next: a trace of the
configuration accesses the PROM makes to the IOC4 before `0x1fc42940`, or a configuration read taken before any firmware
write (needs the owner's approval).

## Receive status bytes a real IOC4 writes for a loopback byte

[missing source] The PROM's `serial_dma` waits for bit 7 in the four status bytes of one entry but then requires bits 7
and 6 (`0xc0`) in all 126 compared entries. The public Linux driver names the two bits data-valid and modem-valid and
accepts either. Which value a real IOC4 writes for loopback data, and whether modem-valid is set on every data byte, is
unknown. Routes tried: Linux `ioc4_serial.c` (names only), the PROM listing. Next: a bus capture of the receive ring
during one run of the diagnostic on hardware.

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
