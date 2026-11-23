# Indigo Ethernet and netboot: what the pages leave open

Question. Where do the held sources stop for the Indigo's Seeq Ethernet path and the PROM's network boot? The settled parts are on
[the Ethernet page](../platforms/ip20/ethernet.md) and [the netboot page](../platforms/ip20/netboot.md).

Status: **unknown** for everything below.

- **Whether the Indigo carries an 8003 or an 80C03.** Both PROMs and IRIX read register 0 after reset and branch on zero. The firmware's
  ARC identifier `SEEQ NQ8003` is a fixed string (an Indy prints it too). Route: a board photograph of the part marking, or the Indigo
  schematic's part list.
- **The two bytes the HPC1 receive DMA writes before each frame.** IRIX, the PROM and NetBSD all skip them. Route: the HPC1 specification
  (not held), or a read of a receive buffer on hardware.
- **What the PROM does with INT2 local 0 bit 3.** Its Ethernet code polls descriptors; no enable or handler was traced. Route: trace the
  PROM's INT2 mask writes during a network boot.
- **Which Z85C30 channel's modem input carries the Ethernet carrier or fault signal 4.0.5G samples before each transmit.** The code
  is read (`0xbfc1b4fc`); the pointer is a serial-controller register in the HPC1 `+0xd00` block. Route: the Indigo schematic.
- **The default of the IRIX tunable `ec_ipg_delay` and where the kernel's `eaddr` variable is set.** Route: the IP20 `master.d`
  entry and a read of the kernel's start-up code.
- **How the System Maintenance Menu's Install and Recover entries and autoboot with a network `OSLoadPartition` form their file names.**
  Route: read the menu code behind `0xbfc0cfb8` and the autoboot path through `0xbfc09960`.
- **Whether the PROM answers ARP requests for its own address, and how the IP broadcast destination becomes the broadcast MAC.** Route: read
  the ARP input routine reached from `0xbfc11ec4` and the output address-resolution slot at `0xbfc540f4`.
- **Whether `setenv("netaddr")` after a BOOTP reply reaches NVRAM.** The call chain reaches the NVRAM routine range (`0xbfc2b00c`); the
  store was not read. Route: read `0xbfc2b00c` and `0xbfc2c8e0` in full.
- **The layout of the tape-directory (`tpd`) block** read for `bootp()host:file(member)`. Route: read the directory routines near `0xbfc2ecc8`
  and the tape-format notes of the IRIX tools.
- **Which control byte 4.0.5G's chip actually runs with.** The PROM writes `0x37` once at attach but resets the chip again when it starts
  receiving; whether a reset clears bank-2 register 3 is not settled. Route: the 80C03 data sheet (not held), or a register read on
  a board after a reset.
