# IP30 boot flash

The IP30 boot PROM sits in flash that the Bridge chip drives. This page records what the published
Bridge specification settles about that interface, what the PROM's own flash code does (last section), and what is left open.
The register bits are in `devices/bridge/registers-extra.toml`.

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

- The fitted flash part's marking and size. The PROM accepts only one identifier pair (next section), which is the LH28F800SU's; that the fitted chip is one is inferred.
- The board wiring of `FLASH_SELECT`, the upper address lines and the chip-select routing.
- The Crosstalk response to a refused flash write.

## Not imported

- Board wiring of the alternate flash window at `0xe00000` (the probe is described above; the wiring is not in any source held).
- Crosstalk read and write size rules for the flash window. The passages read (printed pages 6, 12,
  13, 20, 21, 55, 88) do not state them. Chapter 6 (error cases, printed pages 77 to 84) and section
  8.3 (PCI operations, printed pages 98 to 100) are the next place to look.

## What the PROM does to the flash (PROM 4.17, `IP30prom.bin`; program addresses; read in full unless noted)

The PDS layout and append rules are on [the PROM environment page](prom-environment.md#flash-pds-variables). This section is the bus-level sequence under them.
The first-stage copy of the same code sits near `0x9fc0eedc`; the main-stage addresses are given.

- **The part is identified by the Sharp LH28F800SU's identifier pair (established; part inferred).** The probe (`0x9fc61938`) sends `0x9090` (read identifier) through the command routine and
  accepts the part only when halfword 0 is `0x00b0` and halfword 1 is `0x66a8` (`0x9fc61954` to `0x9fc61968`). The Sharp data sheet (SMT96107, printed p. 9) lists those two values for the
  LH28F800SU in x16 mode. It tries the flash base and then base `+ 0x200000` ("flash part not found at 0x%x or 0x%x"), as the Bridge section above says.
- **Command set.** Every command is a 16-bit store with the command byte repeated in both halves, at the block or word address (Sharp data sheet printed p. 10, command table): `0xffff` read array,
  `0x9090` identifier, `0x7070` read status, `0x5050` clear status, `0x2020` then `0xd0d0` block erase and confirm, `0x4040` then the data halfword at the target address word write. (`0x7171` is also
  written once in the status branch, purpose not decoded.) The ready test is bit 7 of the low status byte, and the routine accepts only a status byte of exactly `0x80`; anything else clears the
  status register (`0x5050`) and returns an error (`-2` for erase, `-3` for program). The erase and program waits poll a free-running counter against a limit (`0x02faf080` for erase). The routine ends every
  operation with `0xffff`, so the array is readable between operations.
- **Write enable and side bits (established; meaning inferred).** The routine at `0x9fc60e14` first reads the Bridge control word at physical `0x1f000024` (widget 15) and ORs in bit 31, `FLASH_WR_EN`,
  with a read back, and stores the saved copy back on exit (`0x9fc60ea8`). It also drives IOC3 general-purpose pins 0 and 1 (IOC3 base `0x1f600000`, registers `+0x40` and `+0x44`): erase entry writes 0 to pin 0 and 1 to
  pin 1, program entry writes 0 to both, and exit leaves pin 0 = 1 and pin 1 = 0 on success or pin 0 = 0 and pin 1 = 1 on failure. What the pins gate (a program-voltage or write-protect control) is **unknown**.
- **The routine runs from RAM.** Its code, `0x9fc60e14` to `0x9fc6137c`, is described by a relocation record at `0x9fc9bae4` and copied to a RAM area on first use (`0x9fc616f4`, body not read; the PROM prints
  "flash_io is too big for bss_flash_io, reloc_size" if it does not fit). The wrapper at `0x9fc6137c` calls it through a pointer and brackets the call with a flag word at `+0x85c` in the same state block
  (set by `0x9fc50dfc`, cleared by `0x9fc50d48`; what they do is not decoded, so that they mask interrupts is inferred). The flash base comes from `+0x848` of the block, which also supplies `0xf0000` below.
- **A fresh PDS header (`0x9fc622b4`, first-stage copy `0x9fc0eedc`).** The PDS block is the 64 KiB block at flash base `+ 0xf0000`. To start a fresh PDS the PROM builds the 24-byte header in RAM: magic
  `0x46504453` at `+0`; the erase count plus one at `+4` (the count is read and written back through the NVRAM counter routines `0x9fc61ed8` and `0x9fc61f84`); 14 timestamp bytes at `+8`; and at `+22` the
  complement of a 16-bit sum over the 24 bytes taken with that field zero (`0x9fc88100`). It then programs the 24 bytes with one `0x4040` pass at `+0xf0000` (the halfword count is inferred from the 24-byte length). This matches the layout on the environment page.
  The append of an entry (word 0, then the data) and the compress pass were not re-read in the binary; the environment page's description rests on source.
- **Unknown here:** the erase and program time-outs in time units, the meaning of the pins, and what the PROM does on a verify failure beyond printing "verify failure at flash address 0x%x".
