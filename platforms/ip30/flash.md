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
| Table 43 (widget space address map) runs over two printed pages. Page 55 lists the local registers, the external SSRAM and a reserved range up to `0x1f_ffff`; page 56 continues with the PCI/GIO device spaces and ends with `0xc0_0000` to `0xff_ffff` as "External Flash PROMs 1,0". The flash window is therefore 4 MiB of widget space, two 2 MiB regions. | established | section 4.2.4, Table 43, printed pp. 55 and 56 |
| Table 98 lists "Flash Prom 0" at `0xc0_0000` and "Flash Prom 1" at `0xe0_0000`, each readable at every size and writable as a halfword only. | established | Table 98, printed p. 155 |
| Section 10.2.1 says the Bridge supports two flash devices of 2 MB each on different chip selects and that a pin on the Bridge swaps the two sections (the `FLASH_SELECT` strap above). It states the purpose: to allow a fitted flash device together with a PROM socket, so that a field flash-programming error can be recovered. | established | section 10.2.1, printed p. 115 |
| Twenty-one address lines reach 16-bit words, so a full 2M x 16 array is 2^21 words, or 4 MiB, not 2 MiB. | inferred | arithmetic on `SSRAM_A(20:0)` and the 2M x 16 limit |
| Which array size the board wires, and whether address bits above the fitted part alias back into it, is unknown. | unknown | board wiring |
| OpenBSD's IP30 definitions place the PROM at offset `0xc00000` within the Bridge widget (`IP30_FLASH_BASE`), with a size of `0x200000` (2 MiB, `IP30_FLASH_SIZE`) and an alternate at `0xe00000` (`IP30_FLASH_ALT`). With the widget-15 small window at `0x1f000000`, physical `0x1fc00000` to `0x1fdfffff` is the first aperture and `0x1fe00000` the alternate. | software expectation (`ip30.h`; the processor-physical mapping is derived, not stated) | OpenBSD sgi port |
| A single 16-bit uncached read at physical `0x1fe00000` (the alternate aperture) on the owner's Octane2 (IP30 board revision B, HEART revision F) at the PROM monitor returned `0xffff`. Nothing else in the alternate aperture was read, no flash command state is known, and no Octane (non-"2") board was read. | observed (one read, one board, 2026-09-27) | owner PROM capture |
| The Bridge reaches the flash only through Crosstalk operations, not from the PCI side. Reads may be any valid Crosstalk read request. Writes are 16 bits only. The specification gives the reason as the different programming methods of different flash vendors, so a wider write is not accepted and then split. | established | section 10.2.1, printed p. 115; Table 98, printed p. 155 |
| The Bridge's parity circuits are disabled for flash accesses, because the flash is protected by a checksum instead. | established | section 10.2.1, printed p. 115 |
| The target device is a sector-erasable part, 256K x 16 or 512K x 16 (512 KiB or 1 MiB). Section 1.10 and the Technical Report give the larger limit of 2M x 16 above. The two figures are a target and a ceiling, not a conflict. The only parts the specification names are AMD 29F400 and Intel 28F400 at 120 ns, as requirements. They are interface targets, not an Octane bill of materials. | established (for the specification text); the fitted part stays unknown | section 10.2.1, printed p. 115; section 10.2.4, printed p. 116 |
| Figure 20 draws the flash connection with `FLASH_CS(0)_N` only, as the "ID PROM option" and labels a `BYTE` pin on the part (its strapping is illegible in the scan). It does not draw the second select or the socket. The read and write timing figures on printed p. 116 are unreadable in the held copy, so cycle counts for sub-halfword reads and the processor-byte to chip-address mapping are not established. | established (what the figure shows); unknown (cycle counts) | section 10.2, Figures 20 to 22, printed pp. 115 and 116 |
| The Technical Report repeats the limit from the system side: the SSRAM/FLASH interface is dedicated, is not accessible from the PCI bus, and supports flash configurations up to 2M x 16, used as the boot PROM. It does not say how the two apertures decode onto flash. | established | OCTANE Technical Report, section 2.3.3.7, printed p. 2-21 |
| The public OpenBSD IP30 definitions give no aliasing, population or command-state sharing for the two apertures. | software expectation (an absence of detail in the header) | OpenBSD sgi `ip30.h` |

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
- Whether a 1 MiB part fills a 2 MiB aperture by aliasing, by faulting or by returning an unselected-bus value in the second MiB. The specification's 2 MiB regions
  and its 256K x 16 and 512K x 16 targets do not settle it; a schematic or a read of the second MiB on a board with a 1 MiB part would.
- The CPU load and store widths the board actually allows, the byte order and address-line routing between the processor address and the chip, and the board
  connections to `BYTE`, `WP`, `RP` and `VPP`. A bounded read settles the lanes: with a known image in the flash, load the 32-bit word at flash offset `0x30000` with each of byte, halfword, word and doubleword accesses and compare with `PROM` (`0x50524f4d`); the result gives the byte order the processor sees and the lane each width uses. An x16 chip interface does not by itself say which CPU widths work, and the PROM's low-byte masking of status reads
  does not say what voltage the unused upper data bits show at the CPU.
- Whether the capacity of the fitted flash can be read from the length of a PROM update file. It cannot: a public 2001 owner report (below) gives an image of
  roughly 850 KiB, a `flash -D` dump of almost 1 MiB and a 879,498-byte `IP30prom.bin` observed by an SGI employee, and none of these answers the chip-capacity question.

## Board population evidence (public)

| Fact | Grade | Where |
| --- | --- | --- |
| Older IP30 boards carry part numbers `030-0887-xxx` and newer boards `030-1467-xxx`. Neither numbering identifies a flash part. | observed (a retained hardware web page) | SGIStuff Octane page, retained in the Library |
| A photograph on that page shows a `030-1467-001 REV B` label and one empty socket. No marking in the photograph is readable enough to say the socket is a PROM position, to name a flash part, or to name an alternate-select control. | observed; the socket's function unknown | the same page and its linked photograph (2500 by 1674 pixels) |
| One owner reported in December 2001 that an IP30 board has a place for an "alternative" PROM. The same thread gives a software image of about 850 KiB and a dump made with `flash -D` of almost 1 MiB; an SGI employee replied with an observed `IP30prom.bin` of 879,498 bytes without answering the capacity question. One report, not a specification and not proof of a populated alternate socket. | observed (single report) | public newsgroup thread, December 2001 |
| The `IP30prom.bin` the other sections of this page read is 879,312 bytes (PROM 4.17, firmware 6.5.30). The reply's 879,498 bytes names a different release, so the two sizes are not in conflict. | observed (the file length) | the held 6.5.30 image |
| An Octane MXI with an IP30 `030-0887-003` revision F board and a 195 MHz R10000 printed "Bad PDS env entry at 0x900000001fcf0342" before an address-error exception, and its saved register dump held `0x900000001fcf035a` and `0x1fc00000`. The entry lies `0xf0342` bytes above the primary flash base, inside the final 64 KiB block the PROM uses for the PDS. It agrees with the PDS location below. It does not identify the flash part, the record format, the cause of the exception, or board wiring on other board families. | observed (one machine, 26 August 2001) | public newsgroup thread, 26 August 2001 |

## Not imported

- Board wiring of the alternate flash window at `0xe00000` (the probe is described above; the wiring is not in any source held).
- The Crosstalk completion response for a refused or too-wide flash write. The size rules themselves are in the address-window table (section 10.2.1 and Table 98). Chapter 6 (error cases, printed pages 77 to 84) and section 8.3 (PCI operations, printed pages 98 to 100) are the next place to look.

## What the PROM does to the flash (PROM 4.17, `IP30prom.bin`; program addresses; read in full unless noted)

The PDS layout and append rules are on [the PROM environment page](../../software/firmware/ip30/prom-environment.md#flash-pds-variables). This section is the bus-level sequence under them.
The first-stage copy of the same code sits near `0x9fc0eedc`; the main-stage addresses are given.

- **The part is identified by the Sharp LH28F800SU's identifier pair (established; part inferred).** The probe (`0x9fc61938`) sends `0x9090` (read identifier) through the command routine and
  accepts the part only when halfword 0 is `0x00b0` and halfword 1 is `0x66a8` (`0x9fc61954` to `0x9fc61968`). The Sharp data sheet (SMT96107, printed p. 9) lists those two values for the
  LH28F800SU in x16 mode. It tries the flash base and then base `+ 0x200000` ("flash part not found at 0x%x or 0x%x"), as the Bridge section above says.
- **Probe widths and the fallback (software expectation, read in the 4.17 listing).** The identifier branch of the flash routine (`0x1fc61164`) stores `0x9090` at the base as a halfword,
  reads a full halfword at byte offset 0 and a full halfword at byte offset 2 (no byte mask), then ends with the `0xffff` store that returns the part to array mode. The probe wrapper
  (`0x1fc61934`) compares offset 0 with `0x00b0` and offset 2 with `0x66a8`. The first-stage copy of the base selection (`0x1fc13200`) records physical `0x1fc00000` as the base and
  probes; on failure it records physical `0x1fe00000` and probes again; on a second failure it prints the "flash part not found at 0x%x or 0x%x" message and returns failure with the
  alternate base `0x1fe00000` still recorded. The later PDS work therefore addresses the alternate base after two failed probes. The probe result says what the PROM compares, not
  that a chip is fitted at either address.
- **Command set.** Every command is a 16-bit store with the command byte repeated in both halves, at the block or word address (Sharp data sheet printed p. 10, command table): `0xffff` read array,
  `0x9090` identifier, `0x7070` read status, `0x5050` clear status, `0x2020` then `0xd0d0` block erase and confirm, `0x4040` then the data halfword at the target address word write. (`0x7171` is the extended-status read, `0x71` repeated in both halves; the status branch writes it twice, see below.) The ready test is bit 7 of the low status byte, and the routine accepts only a status byte of exactly `0x80`; anything else clears the
  status register (`0x5050`) and returns an error (`-2` for erase, `-3` for program). The erase and program waits poll a free-running counter against a limit (`0x02faf080` for erase). The routine ends every
  operation with `0xffff`, so the array is readable between operations.
- **Operation shapes (software expectation, read in the 4.17 listing).** A program pass writes `0x4040` at one fixed command address, then stores the next 16-bit data word at
  its destination, which advances by two bytes, then writes `0x7070` at the command address; the status poll reads the command address and keeps the low byte. An erase writes
  `0x2020`, `0xd0d0` and `0x7070` at the block address. After a program or erase the routine writes `0xffff`. Verification, where it runs, compares the array against the source with
  aligned 64-bit reads and 16-bit reads for the tail; the stores into the part are always 16 bits.
  The separate status request (`0x1fc61110`) writes `0x7070` at the base and reads a halfword at byte offset 0; it then writes `0x7171` and reads at byte offset 4, writes `0x7171` again and reads
  at byte offset 2. Each result is masked to its low byte. This is not part of the direct erase or program loops. In x16 word addresses the Sharp part's global status register sits at word 2
  and the block status register at word 1 of each block (`devices/lh28f800su/README.md`, extended status), so the reads at byte offsets 4 and 2 land on those two registers of block 0.
  `0x71` is the Sharp command that selects extended-status reads (Sharp data sheet command table), so the routine reads the global status register and then the block status register of block 0
  (software expectation for the offsets, established for the command's meaning from the data sheet). The only caller found keeps the bytes and tests only the routine's own return code, so what the PROM wants them for is unknown (it does not use them).
- **Deadlines (software expectation; units inferred).** The program loop forms a deadline of `0x30d4` counter ticks per halfword and the erase `0x02faf080`, both added to the free-running
  counter at physical `0x0ff20000` (HEART `COUNT`, read as a doubleword through `0xffffffffaff20000`, see `devices/heart/README.md`), and polls until the counter passes it or the status
  byte is `0x80`. The tick rate is not measured. If the counter runs at the 12.5 MHz the public OpenBSD HEART driver uses, the program deadline is 12,500 ticks, about 1 ms per halfword,
  and the erase deadline 50,000,000 ticks, about 4 s. These are software timeouts, not operation durations. **inferred** (rate) on **software expectation** (constants). The time-out
  values in time units stay unknown without a measured counter rate.
- **The "Write timeout" message and `-3` (not re-derived).** The stock PROM's "Write timeout" message follows a `-3` program result. That result is also returned when
  the ready status is anything other than `0x80`, so the message does not by itself show that the deadline expired; a status read of all ones, as from a bus with no device answering,
  gives it at once.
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
- **Where the PDS lives for each probe outcome (software expectation).** The header writer (`0x1fc622b4`) builds the destination from the recorded flash base plus `0xf0000`, in the
  uncached `0x9000000000000000` window, and passes the 24-byte header as twelve halfwords with program command `0x4040`. After a successful primary probe the destination is physical
  `0x1fcf0000`; after two failed probes the recorded base is `0x1fe00000` and the destination is `0x1fef0000`. The PROM first examines the 64 KiB at that address
  with 64-bit reads, erases block 15 when any word is not all ones, and writes the header only to a blank block. The header write and the base arithmetic were checked in the listing; the blank test and the erase branch were not.
- **Unknown here:** the erase and program time-outs in time units, the meaning of the pins, and what the PROM does on a verify failure beyond printing "verify failure at flash address 0x%x".

### The owner's installed PROM headers

On the owner's Octane2 (2026-09-27), `/usr/sbin/flash -V` printed the loaded primary PROM header as version `4.17`, length `682448` bytes, programmed `2026-08-16 23:59:56 GMT`, with 7 reloads; the recovery PROM header read version `4.9`, length `147198` bytes, the same programmed time and reload count. `flash -d` returned no output. The held `IP30prom.bin` (sha256 `ee4722ca...a49972`) carries primary and recovery headers whose version and length fields match all four values; the primary length reaches the end of the 879,312-byte image. **observed** (read-only commands, bounded to 12 s, no reboot, no HEART access). The installed flash was not dumped or hashed, so byte identity with the held image and the part's command table are **unknown**; the primary and recovery headers match, which is a strong release and layout match.

### The main PROM header and the first stage's check of it

**The 36-byte header at flash offset `0x30000` (6.5.30 `IP30prom.bin`, first stage read at `0x1fc146e0`, `0x1fc1472c` and `0x1fc1581c`; software expectation, no hardware run).** The main PROM starts with a header, then the body at `+0x100`. The words are big-endian: `+0x00` the magic `PROM`, `+0x04` a format word (1), `+0x08` the version (`0x0411` for 4.17), `+0x0c` the body length counted from `+0x100` (`0xa69d0` = 682 448, the same length `flash -V` printed on the owner's Octane2, which ends exactly at the end of the 879,312-byte image), `+0x10` a 16-bit body checksum (`0x6f0b`), then a timestamp. The first stage accepts the header when the magic matches and the 16-bit one's-complement sum of all 36 bytes is all ones (`0x1fc18558`; checked: the held header sums to `0xffff`). When bit 5 of the word at physical `0x1f000104` is set it also requires the checksum word to equal a rotate-right-by-one, add-byte sum of the `+0x0c` bytes of body (`0x1fc0fed4`; checked: the held body gives `0x6f0b`); with the bit clear it checks the header alone. Failure prints "PROM Invalid, Starting Recovery" and takes the recovery path instead of running the main PROM. So the word at `+0x0c` is the body length the PROM sums, not a version or flag. The recovery PROM has its own header at `0x2ff00` of the same form (version `0x0409`). What register the `0x1f000104` bit belongs to is **unknown**: it is read through widget 0's small window and its meaning here is not identified.

## Stores the PROM makes into its own image area

During boot the stock PROM executes 32-bit stores through KSEG0 addresses that fall inside its own image in flash. The one read is at `0x1fc4986c`: it loads the word at KSEG0
`0x9fcc1148` (physical `0x1fcc1148`, flash offset `0xc1148`), adds one and stores the result back, so the word is a counter in the PROM's data area, not a one-way flag. A second
store to physical `0x1fcd5468` has been reported and was not read. **software expectation** (the stores), from the 4.17 listing.

What hardware does with such stores is **unknown**. On the Bridge, a flash write with control bit 31 clear is an error and is not completed (above), so if the store reached the part
with write enable clear it would not change the flash; if KSEG0 is cached at that point, the R10000 write-back data cache could hold the store as a dirty line and the bus would see
it only on writeback. The cacheability the PROM sets for KSEG0 at that instruction has not been established. A listing of the Config register setup at that point, or a capture of
the Bridge flash port during a stock boot, would settle both questions.
