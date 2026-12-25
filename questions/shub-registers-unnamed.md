# SHub: what the public header leaves out

Question. SGI's SN2 MMR header names about two dozen SHub registers. Which other SHub registers does a kernel or firmware touch, what are their offsets, fields and reset values, and what do the ones named only by title (PI CAM control, the memory/directory privilege vectors, IPI access, the purge-translation-cache registers) do in hardware?

Status: **partly answered**; the rest is **unknown**. The SHub 2 PROM (snprom 10.54) carries a register-name table of 1274 records with field bit ranges, decoded in [software/firmware/snprom/prom-scratch.md](../software/firmware/snprom/prom-scratch.md) and held in [devices/shub/registers.shub2.toml](../devices/shub/registers.shub2.toml) under the PROM's names (established for names and offsets). That answers "which other registers have names and offsets" for SHub 2; the bullets below on reset values, roles and the SHub 1 block still stand, and the sentence "we hold no PROM" in the routes paragraph is out of date.

- The network interface, the memory controller and directory, and most of the processor interface and local block have no register in the sources read.
- No SHub 2 identification register is named; the SHub 1 one is read only on SHub 1.
- Reset values: none stated. Two registers have an INIT macro of zero (RTC interrupt configuration/enable and the three comparators), graded inferred.
- `ipi_access`: layout and write behaviour unknown; it is read harmlessly by the cross-partition driver.
- `pi_cam_control`: the value 0x8000000000000010 the kernel writes on a revision 2 or lower SHub 1 is unexplained.
- `ptc`: whether the purge reaches the sender's own processors, what the acknowledge is, whether SHub 2 also decodes the purge at `0x101a_0000`, where the PROM's name table lists it ([TLB purge](../devices/shub/shub2.md#tlb-purge-ptc)).
- How a PIC bridge interrupt reaches a processor: settled for SHub 1. The PIC writes to `SH_II_INT0` or `SH_II_INT1` of the target node (address built by the firmware allocator, [interrupts](../devices/shub/interrupts.md#the-firmwares-interrupt-allocator-sn_sal_ioif_interrupt)). Open: whether a write with the send bit clear does anything, the packet layout (still inferred) and the path behind a TIO.
- The mapping from unit to register address block (bits 31:28) is inferred from names.

Routes tried: the Linux v5.3 SN2 platform headers and kernel files read for the register contract (listed in [devices/shub/README.md](../devices/shub/README.md)); we hold no SHub specification, PROM or SAL image (inventory in the program notes, 2026-11-14).

Next routes: (1) SGI ProPack ia64 kernels and modules, if held, carry DWARF for the same headers only, which adds nothing beyond the header; they could confirm shipped structure layouts. (2) A programmer's reference or the Altix hardware diagnostic tools, if they ever surface. (3) The SGI SN2 PROM source or image, which would show every register firmware programs. (4) Hardware reads need the owner's approval and a plan of read-safe registers (AGENTS.md).
