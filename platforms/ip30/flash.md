# IP30 boot flash

The IP30 boot PROM sits in flash that the Bridge chip drives. This page records what the published
Bridge specification settles about that interface and what it leaves open. The register bits are in
`devices/bridge/registers-extra.toml`. The fitted flash part is not identified in this repository, and the PROM's
own flash code has not been read here, so nothing below says how software uses the flash.

Sources: Bridge ASIC specification rev 4.0 (3/27/97), `references/documents/specs/bridge-asic-specification-rev4.0.pdf`.
The file is a scan with no text layer; the pages cited were read as images.

## Pins and configuration

| Fact | Grade | Where |
| --- | --- | --- |
| The flash and the local SSRAM share the address pins `SSRAM_A(20:0)`, the data pins `SSRAM_D(15:0)` and the write enable `SSRAM_WE_N`. | established | section 2.1.3, table 3, printed page 12 |
| The flash has its own output enable, `FLASH_OE_N`, and two chip selects, `FLASH_CS(1:0)_N`. | established | section 2.1.3, table 3, printed page 12 |
| The flash data path is 16 bits wide. | established | section 2.1.3, table 3, printed page 12 |
| The controller supports flash configurations up to 2M x 16. | established | section 1.10, printed page 6 |
| The hard-wired strap `FLASH_SELECT` chooses which chip select serves the flash at address `0xc00000`: 0 for CS0, 1 for CS1. | established | section 2.1.4, table 4, printed page 13 |
| Status register bit 6 reports the strap. The register is read only and its reset value is undefined. | established | section 3.2.2, table 8, printed page 20 |

## Writes

| Fact | Grade | Where |
| --- | --- | --- |
| Control register bit 31, `FLASH_WR_EN`, resets to 0. Set, it allows writes to the flash. Clear, a flash write is an error and is not completed. | established | section 3.2.5, table 11, printed page 21 |
| The specification does not say what Crosstalk response a refused flash write produces. | unknown | section 3.2.5, table 11 |

## Address window and size

| Fact | Grade | Where |
| --- | --- | --- |
| The widget-space address map ends at `0x1f_ffff` and lists no flash range. The only flash address the specification names is `0xc00000`, in the strap and status text. | established | section 4.2.4, table 43, printed page 55; pin and status text above |
| The flash window's extent in widget space is not given. | unknown | as above |
| Twenty-one address lines reach 16-bit words, so a full 2M x 16 array is 2^21 words, or 4 MiB, not 2 MiB. | inferred | arithmetic on `SSRAM_A(20:0)` and the 2M x 16 limit |
| Which array size the board wires, and whether address bits above the fitted part alias back into it, is unknown. | unknown | board wiring |

## Bit 31 on the IP30 Bridge: settled

The IRIX kernel's `pcibr_map` sets control bit 31 and `pcibr_unmap` clears it (the widget control row in
`devices/bridge/README.md`). That is not a conflict with the specification's `FLASH_WR_EN`. In the IRIX 6.5.7m
public source (the kernel PCI Bridge driver, `pcibr_map` and `pcibr_unmap`) the set is guarded: `pcibr_map` sets the bit
only after a successful mapping whose offset is the flash base (`0xc00000`) or whose length reaches past it, and
reads the register back at once. `pcibr_unmap` clears the bit if it is set. The source comment calls this a
stopgap in favour of a real flash driver. That driver exists in the same tree (the kernel flash driver,
the kernel flash driver's second copy): it sets the bit with a read-back before probing or programming, and clears it
afterwards. So control bit 31 is the flash write enable on every path the source shows, and no path
uses it for anything else. Established for the 6.5.7m source; the 6.5.22 and 6.5.30 kernel objects were not
re-read, so that they match is inferred.

The same probe also settles an alternate flash position: the flash driver looks for the flash identification at
`0xc00000`, and if the manufacturer and device codes do not match, tries `0xc00000 + 0x200000` (`0xe00000`), the
comment saying a damaged flash may have to be recovered from the second address. That is the second window the
"Not imported" list below names; its use is established, the board wiring that makes a part answer there is not.

## Unknown

- The fitted flash part and its size.
- The board wiring of `FLASH_SELECT`, the upper address lines and the chip-select routing.
- The Crosstalk response to a refused flash write.

## Not imported

- The Sharp LH28F800SU command interface. The part is not identified on any SGI board here, and a
  manufacturer's command table would describe the wrong chip if the board carries another.
- The flash identification and programming sequences the IP30 PROM issues. The IP30 PROM image is not
  held in this clone, and repository facts come from the binaries and published sources.
- Board wiring of the alternate flash window at `0xe00000` (the probe is described above; the wiring is not in any source held).
- Crosstalk read and write size rules for the flash window. The passages read (printed pages 6, 12,
  13, 20, 21, 55, 88) do not state them. Chapter 6 (error cases, printed pages 77 to 84) and section
  8.3 (PCI operations, printed pages 98 to 100) are the next place to look.
