# mace_isa_ext

The external ISA space of MACE: the Centronics/EPP parallel port at block offset 0x0, the ECP1284 registers at 0x8000, the two 16550-compatible serial ports at 0x10000 and 0x18000 (mace_uart) and the Dallas calendar clock at 0x20000 (specification table 68, printed page 133). Offsets are from the block base (constant BASE). Each 8-bit register occupies a 256-byte slice, one register per slice, in byte lane 7 of its 64-bit slot. This unit lists the registers the shipped code reaches by constant address, with the access direction the code uses: the specification calls each range read/write and prints no per-register table. The calendar clock register names are the register numbers of the DS1685 header that Linux uses for the same device, inferred from the shipped routines calling the part a Dallas clock; the register number is the offset divided by 0x100.

Source: census: loads and stores in the shipped binaries (devices/mace/census/); MACE I/O ASIC Specification, chip revision 2.0, table 68.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).
