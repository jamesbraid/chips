# TPU: what the page leaves open

Question. What does the SGI Tensor Processing Unit board compute, and what loads and drives it, where the held sources stop? The settled parts
(widget identity, register map, host driver, the boot and completion path, simulator, dates) are on [the TPU page](../devices/tpu/README.md).

Status: **unknown** for everything below. Every route here ends in a document or binary that is not held; none needs hardware.

- **Sequencer instruction semantics.** Fourteen of the sixteen instruction classes and all twelve opcode names are named in the shipped register
  header and never issued by the driver. Route: a chain image or the user library; the ASIC specification.
- **The datapath microcode.** The 2008 deck says the sequence controller has a microcode memory loaded by DMA; the driver loads only the 64-entry
  sequencer memory. Route: as above.
- **The user library.** The shared header implies one; its name, entry points and chain generator are not held. Route: the library on a TPU software
  CD, a man page, a programming guide.
- **Arithmetic.** Number formats, precision, rounding, buffer memory organisation (eight memories A to H, 8 MB of SRAM) and why the sequencer
  address fields are 29 bits. Route: ASIC specification or library source.
- **Interrupt routing of conditions.** Which sequencer and DMA conditions raise the sequencer error and the DMA channel error interrupt (the
  assignment on the page is inferred from what the handlers read), and the interrupt enable register's reset value (the driver never writes it).
  Route: the ASIC specification.
- **Register reset values and unexercised bits.** The driver reads nothing before writing; many status and configuration bits are never tested.
- **The board type code history.** The shipped 6.5.30 header and the IP35 PROM use `KLCLASS_IO2 | 0x2`; the 1999 source and public trees use
  `KLCLASS_IO | 0xB`. Route: a 1999 to 2002 IP27 PROM image, to see which value it stores.
- **The IP35 hardware-graph name format** for a TPU in an X-brick. Route: decode the name builder in the IP35 driver object.
- **The Plus revision.** What changed in the second ASIC revision. Route: release notes or hardware documents for it; none held.
- **Shipments, customers and withdrawal.** Route: SGI order catalogues and price lists of 1999 to 2002, SGI developer newsletter of Q4 1999 (not retrievable).
