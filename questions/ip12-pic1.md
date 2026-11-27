# R3000 Indigo (IP12): what the PIC1 pages still leave open

The register map, the memory-bank encoding and sizing, the error registers, the GIO slot and timing registers and the graphics-DMA descriptor are now on [the PIC1 page](../devices/pic1/README.md) and
[the board page](../platforms/ip12/README.md), from the shipped IRIX 5.3 header for the board, the IRIX 5.3 kernel objects and field diagnostic, the 4.0.1 PROMs and the HP-1 schematic. What remains:

- **Reset values of every register.** No held software reads a PIC1 register before writing it. Route: a physical read-only dump of an R3000 Indigo's PIC1 page at power-on (needs the owner's approval under the
  hardware rules and a plan that avoids `parity_clear`, `gdma_start` and `vme_rmw`), or a PROM revision that reads first.
- **Address registers' unit.** Does `parity_addr_cpu` hold a full address or the 4 MiB unit the IRIX kernel assumes (the PROM prints the raw word)? Route: the 4.0.1 PROM and kernel disagree, so only hardware or a public document settles it.
- **`sysid` bit 0 on hardware.** The IRIX 5.3 kernel and the field diagnostic both treat a set bit as no FPU (against the header's comment); only the pin level on a real board is open. Route: a hardware read of one board with and without the FPU.
- **`gio_burst` and `gio_delay`.** The header's unit is 150 ns; why the kernel swaps `dma_burst` and `dma_delay` into the interrupt-entry values, and what the arbiter does with them, is not shown. Route: the GIO
  specification's arbiter timing section for an Indigo option card (not held beyond chapter 2), or a bus analyser trace.
- **The three-way transfer registers** (`0x1fa70000` to `0x1fa8000c`): named by the header, tested by the diagnostic, used by no held code. Route: a driver for a GIO option card that uses them; none is held.
- **Descriptor control flags and the stride semantics**, and which `gdma_*` registers the chip loads from memory. Route: the GR1 driver objects (held, not read beyond their DMA entry points) and the diagnostic's
  "Pic1 Stride DMA" cases, read in full.
- **The first PROM probe** (`0x1faa0000` word write, byte read) and the extent of the PIC1 register window. Reading as a presence check is inferred ([PIC1 page](../devices/pic1/README.md#open)); the extent of the window above `0x20010` and below `0xa0100` is unknown.
- **Access to an address nothing decodes.** Read of an absent GIO address: INT5 established, a synchronous bus error exception inferred from NetBSD's probe. Write: INT5 established, whether an exception also comes is unknown. Unpopulated memory window: no exception, value inferred. What decides the 1.8 per cent of reads with no exception NetBSD saw is unknown. Route: a hardware read of an empty GIO slot, or a bus analyser. See [the PIC1 page](../devices/pic1/README.md#what-an-access-to-nothing-returns).
- **The PROM's delay constant on a real board** (`0x3809d4`, [IP12 page](../platforms/ip12/README.md#prom-delay-calibration-and-the-divisor-at-0x3809d4)): the 8254 count the calibration sees over its 1026 ROM instructions is unmeasured, what zeroes that RAM on the power-on path was not traced, and the effect of the three lane-0 byte stores to `0x1fb801f0` is unknown. Route: a trace of one real boot's first delay call, or the R3000 manual's `Random` timing and the HPC1 peripheral bus timing for the first two.
- **Cache line size and tag format** of the R3000 Indigo's external caches. The sizing and cleaning code does not depend on them ([board page](../platforms/ip12/README.md#caches-and-statusisc-swc)); the schematic's three 8K x 20 SRAMs are not reconciled with 32 KiB arrays. Route: the R3000 manual (not held) or the PROM's cache diagnostic read for its tag patterns.
- **The watchdog**: the header names `cpuctrl.wdog` and NetBSD clears and re-sets it to restart the timer; what it resets on expiry and the period are unknown.
- **Revision letters.** The header's "pre PIC1.5 (rev <= B)" versus the PROM's treatment of `sysid.rev` 1 and 2.
- **Board differences**: what a Hollywood Light (HPLC) board lacks; the IRIX 5.3 Ethernet, serial, keyboard and audio drivers compared with their R4000 counterparts.
