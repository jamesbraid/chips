# IP35 boot flash: the address windows and the two PROM positions

The IP35 node controller (Bedrock) drives a boot flash that holds the CPU PROM code and the
system configuration and error records. This page records what the published sources settle
about the flash's size, its two selections and the windows that reach it, and what they leave
open. Except for the environment records, which match a captured Origin 300 boot, nothing here was read from a fitted flash part or a board.

Grades: **established** (a published patent or a public header, quoted or cited below),
**inferred** (a reasoned reading), **unknown** (not settled, with the route that would settle it).

## Address windows

Both windows come from the public Linux SN1 header
`include/asm-ia64/sn/addrs.h` (Linux ia64 tree, commit `7570df54ef8c`, under
`CONFIG_IA64_SGI_SN1`). The macros are positions in the hub's address space, relative to
`HSPEC_BASE` and to each node's HSPEC base.

| Fact | Grade | Source |
| --- | --- | --- |
| The local boot space (LBOOT) is 128 MB and starts where the local register space ends: `LBOOT_BASE` is `LREG_LIMIT`, which is `HSPEC_BASE + 0x10000000 + 0x8000000`, so `HSPEC_BASE + 0x18000000`. | established | `addrs.h`, `LREG_*` and `LBOOT_*` macros |
| The header's comment on LBOOT says 256 MB, but `LBOOT_SIZE` is 0x8000000 (128 MB). The macro is taken as the size. | established (header); the comment is the conflict | `addrs.h`, LBOOT comment and `LBOOT_SIZE` |
| LBOOT has a stride of 0x2000000 (32 MB), with the comment "two PROMs, on 32M boundaries". The header defines no PROM count macro. | established (stride); two selections is the header comment's wording | `addrs.h`, `LBOOT_STRIDE` |
| The remote boot space (RBOOT) is 128 MB for each node, at `NODE_HSPEC_BASE(n) + 0x38000000`. | established | `addrs.h`, `RBOOT_SIZE` and `NODE_RBOOT_BASE` |
| Uncached reads in LBOOT reach the local hub's boot PROM and other devices on the directory bus. | established | `addrs.h`, LBOOT comment |

The same header's comparison platform defines the boot stride as zero and says it has only one CPU PROM (established, same header); the document that names which platform that is was not re-read here. Two PROM selections for the target are therefore established; the fitted parts, package wiring and chip-select equations are not.

The header comment describes the SN1 platform. The Linux tree has no SN2 equivalent of these
macros, so the header does not show that the same layout applies to other nodes.

## Size and layout of the flash

| Fact | Grade | Source |
| --- | --- | --- |
| The memory directory unit supports a 16 MB flash PROM for boot code and for system configuration and error information. The text says "two 8 MB parts". | established | US 6,751,698 B1 (Bedrock), the memory-system description |
| The flash is reached through the LBOOT and RBOOT spaces of the HSPEC space. | established | US 6,751,698 B1, the boot-prom access passage |
| Before chip IDs are set up, the processor interface sends LBOOT accesses on node 0 to the local memory directory unit. After chip IDs exist, RBOOT can reach any node's PROM. | established | US 6,751,698 B1, the same passage |
| Reads: HSPEC address maps one to one to PROM address within the given space, and every read size (doubleword, word, half-word, byte) is supported. Writes: HSPEC address maps eight to one to PROM address, so HSPEC address 0 is PROM address 0 and HSPEC address 8 is PROM address 1, an 8-byte stride in HSPEC. The patent does not explain the write mapping. An earlier version of this row applied the 8-byte stride to all accesses; the patent gives it for writes only. | established (patent text); the mechanism is unknown | US 6,751,698 B1, the flash PROM passage under Memory System |
| Whether ordinary reads keep their address inside the selected window (wrapping, masking, or bounds checks) is not described. | unknown | the patent gives no statement |

The two 8 MB parts are the patent's own words. The public header's two PROM positions on 32 MB
boundaries agree with two selections; the patent does not say which part sits at which position.

## Writes

| Fact | Grade | Source |
| --- | --- | --- |
| The memory directory unit supports byte writes to the flash PROM only. | established | US 6,751,698 B1, the write-width passage |
| The junk-bus passage lists the flash PROM among devices that take 64-bit reads and 16-bit writes. This conflicts with the byte-write statement. The two are not reconciled in the patent. | unknown (the conflict) | US 6,751,698 B1, the junk-bus passage |
| The flash and the junk bus cannot be reached during the memory directory unit's built-in self test. | established | US 6,751,698 B1, the self-test passage |
| The patent's write passage does not call the eight-to-one write mapping a compression, and gives no mechanism for it; whether the stride is a compression of the write address space in hardware is not stated. | established (absence in the patent text, read in the retained OCR); the mechanism is unknown | US 6,751,698 B1, the flash PROM passage under Memory System |

## What the stock PROM's use of the two selections shows

Software expectation, from the stock 6.210 PROM and its trace on the model (2026-09-09); no fitted part was read.

- The 16 MiB logical total, two selections and the write stride close on two 8 MiB parts if one array byte costs four HSPEC bytes of write address: a store at the second selection's 32 MiB base then reaches flash byte 8 MiB. The stock PROM's command writer stores a doubleword at `base + (word address << 3)` with word addresses counting 16-bit words, which is eight HSPEC bytes per word and so four per array byte (inferred arithmetic). The patent says eight HSPEC addresses per flash "byte" without saying whether its flash address counts bytes or words, so the two statements differ by a factor of two in unit (unknown which the patent means; the equal two-part split and the 16 MiB total are the only split this arithmetic supports, and no source states either part's capacity).
- The firmware issues the CFI reset and query commands at the second selection while it is still executing code from the first. A flash whose two selections shared one CFI state would turn the executing selection's bytes into query data and trap before the PROM could return it to array mode. Leaving the second selection unmapped fails much earlier, because the PROM also reads that selection. With independent command state per selection (or with the second selection's commands refused), the PROM reached `Starting PROM Boot process`. So the two selections hold independent command state (software expectation, observed on the model).
- Whether the eight-to-one write stride is a compression of the write address space (four to one per array byte, as above) is **inferred**: it is consistent with the PROM's code, and the patent does not state it (the patent's write passage names only the stride and byte writes). The factor of four is therefore not established; the SN1 programming manual the patent cites for address mappings would settle it.

## Unknown

- How the 16 MB splits between the two PROM positions, and each part's capacity and part number.
  The patent gives "two 8 MB parts" but no mapping of parts to positions. The PROM's flasher probes only the part
  at the start of the remote boot window and reads no manufacturer or device id.
- Whether ordinary reads wrap or mask an address that runs past the selected window.
- The write width the flash accepts: byte writes (memory directory unit text) or 16-bit writes
  (junk-bus text).
- What the 8-byte HSPEC stride for writes means in hardware, beyond the patent's description.
- The board's wiring from the flash to the memory directory unit. (The command set is no longer
  unknown: the PROM's flasher uses the AMD/Fujitsu command set and a CFI query, see above.)

Routes that would settle these: a published Bedrock or memory directory unit specification with
the boot-flash pages, or a read of the flash's own identification data from a board. Neither is
in this repository.

## What the PROM's flasher says about the fitted part

The `flash` routine of IP35 PROM 6.210 (0x1fc1ef10; payload `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`,
address = 0x1fc00000 + offset) identifies the part by its Common Flash Interface query, not by a manufacturer and device id table.
Read in full: the probe 0x1fc1edec, the query worker 0x1fc132f0, the command writer 0x1fc132b8, the erase routines 0x1fc12fc8
and 0x1fc13034. Method: `objdump` of the payload, nothing run.

| Fact | Grade | Where |
| --- | --- | --- |
| The target is the node's flash through the remote boot window, `0x9000000038000000 + (nasid << 33)`. | established | 0x1fc1ef20 to 0x1fc1ef84 |
| Writes go to window base + 8 x (word address): the flash command writer stores a doubleword at `base + (a1 << 3)`. This is the patent's eight-to-one write mapping, seen from software. | established | 0x1fc132b8 |
| Query entry is the write of `0x98` to word address `0x55`; return to array mode is `0xf0` to word address 0. Both are AMD-style commands. | established | 0x1fc132d0, 0x1fc134c8 |
| The query data is read as halfwords at window offset 2 x index: indexes 0x10 to 0x12 must read 'Q', 'R', 'Y'; indexes 0x13 and 0x14 (primary command set) must read 2 and 0, which is the AMD/Fujitsu standard command set; index 0x28 (interface code) plus one must have bit 1 set (x16, or x8/x16); index 0x27 gives the device size as `1 << n`; index 0x2c gives the erase-region count (at most 4) and indexes 0x2d on give four words per region (block count - 1, block size / 256). Any other answer returns -6, the "Unknown manufacture/device code" warning. A size below 2 MiB (0x200000) also returns -6. | established | 0x1fc13310 to 0x1fc13490, 0x1fc1ee1c |
| The erase sequence is the AMD unlock sequence: `0xaa` to word 0x555, `0x55` to word 0x2aa, `0x80` to 0x555, `0xaa` to 0x555, `0x55` to 0x2aa, then `0x30` to the sector's word address. The 0x555/0x2aa pair is the word-mode (x16) unlock address pair. Programming a word is the same two unlock writes, then `0xa0` to word 0x555, then the data word at the target; the routine then polls the word's low byte until it equals the written byte, re-reads once when bit `0x20` is set, and fails with -2 if it still differs. A buffered write form (`0x25`, the count, the words, `0x29`) also exists and which one runs was not traced. | software expectation (erase and program, PROM code) | erase 0x1fc12fc8 to 0x1fc130c8; program 0x1fc128a8 to 0x1fc128f4; poll 0x1fc12f1c; buffered 0x1fc12c00 to 0x1fc12ca4 ([Bedrock page](../../devices/bedrock/README.md)) |
| The flasher never writes the autoselect command (`0x90`), so it never reads a manufacturer or device id. The message "Manufacturer: 0x%02x, Device: 0x%02x" prints the two words the probe cleared to zero at entry; nothing stores into them, so it prints 0x00 and 0x00 on every machine. | established | 0x1fc1edec to 0x1fc1edf0, 0x1fc1eff4 |
| The probe routines read have no board-class branch, so the same probe runs on Fuel, Origin 350, Tezro and Onyx 350. A machine whose part answers the query as above is accepted; that the part on each of the four is a CFI part is therefore **inferred** for any machine whose `flash` run has printed no "Unknown manufacture/device code" warning. | inferred | no capture of that run is held |
| Before the query the flasher merges the flash configuration block's two timing words (offsets 0x2c and 0x3c, read from `0x900000001800008c` and `0x900000001800009c`) into the node register at `0x9200000001fa0008 + (nasid << 33)`: low 48 bits become `timing_2c | timing_3c << 8 | 0xffff0c020000`. That the register is the flash timing register is inferred from the two sources. | established (stores); inferred (role) | 0x1fc1ef20 to 0x1fc1ef70 |

The IRIX 6.5.30 IP35 kernel has the same probe and does not read an id either: `cfi_probe` (`kernel.o` `0xa0b8`, 448 bytes, read in full) resets the part (write `0xf0`,
`cfi_reset` `0xa098`), then requires the query bytes at halfword indexes `0x10` to `0x12` to be `Q`, `R`, `Y`, the primary command set (indexes `0x13`/`0x14`) to be 2 and 0, interface code
(index `0x28`) bit 1, takes the device size from index `0x27` (`1 << n`, stored at record +8) and up to four erase regions from indexes `0x2c` on, and returns -6 for any other answer.
The same object's other routines (`cfi_erase_sector` `0xa278`, `cfi_write` `0xa3b8`, `cfi_read`, `cfi_validate`, and the static helpers named by strings `cfi_x16.c`, `cfi_enter_cfiquery`, `cfi_enter_program`,
`cfi_perform_op`) were located but not read; no id string or autoselect use was seen in the probe, which is the only routine that identifies the part. So no shipped binary (PROM 6.210 flasher, IRIX kernel probe) reads a manufacturer or device id, and no string in either
names a flash part (searched: `Am29`, `29LV`, `28F`, `M29`, `AT49`, `SST` as part names, none).

What this leaves unknown: the part number, the manufacturer and the capacity split between the two 8 MB positions, **on the Fuel, Origin 350, Tezro and Onyx 350 alike**. The answer
for each of the four is: unknown, no shipped binary or published specification decides it. What the binaries do fix is the common contract: a CFI-query AMD-command-set part, 16-bit
capable, at least 2 MiB, at most four erase regions. The raw mode word at flash `+0x64` of an Onyx 350 (and of a Tezro) is likewise unknown
([the board-class page](../../questions/ip35-board-class-and-flash-record.md), section 7); the table in the PROM gives no row for an IP53 board. The query
answers "AMD command set, x16, at least 2 MiB per device"; it does not name the part, and the PROM reads no id.

Smallest test to settle the part: a photograph of the flash markings (read-only, no software). Software alternative: perform the
query the PROM itself performs (write `0x98` to word 0x55, read halfwords 0x10 to 0x30, write `0xf0` to word 0). That is a
command write, so it is not a read-only test and needs explicit approval; it does not change the array. The id (autoselect,
`0x90`) is a second command write of the same kind.

## The second PROM position: probe, outer label and first-time creation

Software expectation, from the IRIX 6.5.30 IP35 PROM disassembly (PROM 6.210); these describe what this firmware accepts, not a fitted part.

- **Probe.** The position-one probe accepts a CFI response with the `QRY` signature, primary command set 2, no alternate command set, an interface that allows 16-bit accesses, and zero to four erase-region descriptions. A maximum buffered-write exponent of zero is accepted; it is not the reason the firmware declines to write (a zero field leads the PROM to record no buffered-write capacity, consistent with scalar programming: inferred).
- **Outer label.** After the probe the PROM reads two 28-byte label candidates at position-relative offsets `0x1e0000` and `0x1f0000` (flash offsets `0x9e0000` and `0x9f0000` of the 16 MiB logical flash). At least one must hold the identifier `PLOI` (bytes `50 4c 4f 49`) at record offset `0x10`; when both are valid, the 32-bit generation at offset `0x18` picks the newer. An erased position one fails here, before the environment setter reaches any program or erase command, because the ordinary environment-set path opens position one without the create flag. The environment area inside the label may be absent: the setter detects that and calls the PROM's own initialiser before adding the record.
- **First-time creation.** The PROM has a confirmed direct creation path: it selects the local or a named node's second PROM, asks the operator to confirm, and calls the mapper with the create and diagnostic flags. The formatter erases position-one blocks 30 and 31 (64 KiB each in the observed geometry) and writes only the first label, at `0x1e0000`; the second candidate stays erased. For a blank position the 28 bytes are: `0x00` to `0x0f` all `0xff`; `0x10` to `0x13` `50 4c 4f 49`; `0x14` to `0x17` `00 00 00 01` (a fixed format value); `0x18` to `0x1b` `00 00 00 01` (the generation: blank media starts at one, a reformat takes the highest generation found in either valid copy plus one). No checksum is computed and no board, serial, clock, cache or configuration value goes in. Layout matches [the flash log](prom-environment.md#flash-log-the-cpu-proms-variables).
- **The update image does not carry the label.** The 6.5.30 PROM update container (`ip35prom.img`) is `0x1696a8` bytes including a 4 KiB wrapper, so it holds no bytes at either label offset. The installed update utility (`/usr/sbin/flash`, which reads `/usr/cpu/firmware/ip35prom.img`) is shown in a public transcript erasing code sectors and programming only the image payload; the transcript does not show it creating the label. A separate PROM-side updater worker creates the same label after its first open reports it absent. Unknown: the user-to-PROM call interface that connects the utility to that worker, and whether the worker's target is position one.
- **Fuel machine type.** The configuration block's machine type 2 for Fuel is inferred: the PROM's Fuel rows carry 2 in every `0x4000`-class row, a real Fuel's `flash -f` enters (2)SN11 and two real Fuels' IRIX boots print `Selecting SN11` (public transcripts: a third-party Origin 350 notes page, raw lines 721 to 731, 744 to 751 and 774 to 780, and a Fuel IRIX console log, line 439). No raw Fuel flash block was read. Origin 300 rows carry 1.
- **Checksum adjustment word.** The adjustment rule (the word at `+0x34` makes the block's byte sum equal the running PROM's) is inferred, not traced in the disassembly. It gives exactly the `0x9c` every Origin 300 run has flashed over the payload's 0, and in model runs a Fuel block with machine type 2 failed the PROM's check with `0x9c` and passed with `0x9b`, one lower, as a byte sum requires (observed on the model). A trace of the PROM's checksum routine would settle it.

## Empty processor positions and the environment records

Software expectation, PROM 6.210 disassembly, with model observations marked.

- The PROM checks the startup scratch word for all four processor positions. Its product-specific bypass covers another board family, not IP45, so on IP45 it applies failed-start recovery to empty B and D positions. The first three failed-start attempts per position append a retry counter and request a module power cycle; the fourth appends the `DisableB` or `DisableD` record and continues; later boots skip recovery for that position. This is persistent state in the CPU PROM log: the recovery path does not take it from the node-board EEPROM, the compatibility word, L1 inventory or a CPU-present register.
- Record shape: byte 0 is `0x10` (type 1, writer nibble 0), then a NUL-terminated name in bytes 1 to 15 and a NUL-terminated value in bytes 16 to 63; the value is `32: CPU failed early init.`. The unused bytes a captured writer left hold earlier buffer contents, not zeros.
- Observed on the model (PROM 6.210, 2026-09 and 2026-11): a boot from a copy of the PROM-produced post-recovery flash reached the maintenance menu on its first power-up, reported two enabled CPUs and none disabled, printed no CPU PLL retry suffix and `ALL DIAGS PASSED`. The same flash with the two 64-byte records erased printed the banner seven times with six `CPU-B`/`CPU-D` retry lines. A four-CPU Origin 300 fits slices B and D, so no slot is empty and no record is written or needed; a two-chassis four-and-two CPU run printed `6 CPUs on 2 nodes found` with no retry on either node. The physical inventory of the two-CPU product has CPUs A and C installed (public inventory). No factory flash dump or cold-boot environment listing is held, so whether a factory unit carries these two records is unknown.

## The reset range on the Origin 350 and Onyx 350 (IP53)

IP53 uses the shared IP35 processor, Bedrock memory and PROM machinery. Facts below come from an emulator trace of the stock PROM and a guest copy run on the model, so they are software expectations about what the firmware and guest do, not hardware measurements (observed on the model, 2026-10-04).

- The stock PROM image is `0x1686a8` (1,476,264) bytes, so its reset-time range is physical `0x1fc00000` to `0x1fd686a7` inclusive; `0x1fd686a8` is outside it.
- The PROM's early code is fetched through the cached XKPHYS attribute (cache algorithm 3), not only through KSEG1: the first such fetch is at physical `0x1fc027f4`. A model that backs the flash view for uncached accesses alone fails before the PROM banner at that fetch.
- A guest block-transfer-engine copy started with a 128-byte line from `0x1eca8000` to `0x1fd10000`, a destination inside that PROM range. So software can direct DMA at physical addresses the CPU sees as PROM at reset.
- Unknown: the physical reset decoder of the IP53 node board, the fitted flash part and capacity, the reset-time chip select, and what ordinary CPU reads and DMA writes do in the range where RAM and flash decodes overlap. A Bedrock or node-board specification, or a revision-matched hardware measurement, would settle them; emulator behaviour does not.

## CPU configuration block at 0x60

The block is 80 bytes at flash offset 0x60. The PROM reads it through the boot-space window.
The layout is graded observed because the iris emulator maintainer reported the PROM's
behaviour; the disassembly of the shipped 6.210 PROM, in
[ip35-board-word-and-config-block.md](ip35-board-word-and-config-block.md#2-the-80-byte-configuration-block-and-its-machine-type-field),
grades the same offsets established.

| Offset | Content | Grade |
| --- | --- | --- |
| +0x00 | 0x15 | observed |
| +0x04 | CPU mode word, from the speed row | observed |
| +0x08 | `ip27conf` (0x69703237636f6e66) | observed |
| +0x10 | CPU clock, Hz | observed |
| +0x18 | bus clock, Hz | observed |
| +0x20 | 0x1312d0 (1,250,000) | observed |
| +0x28 | 1 (ECC enable) | observed |
| +0x2c | 0x10 (flash timing) | observed |
| +0x30 | machine type: 0, 1 or 2 | observed |
| +0x34 | 0 (checksum adjustment; the flashers set it so the record's byte sum equals the running PROM's, see [reset-mode-bits.md](reset-mode-bits.md)) | observed |
| +0x3c | 0x10 (flash write timing) | observed |

The comparison, graded observed as reported: the PROM checks +0x00, 0x04, 0x08, 0x10, 0x18,
0x28, 0x2c, 0x30 and 0x3c. The reference comes from the board's EEPROM text record, or from
the speed row when that record is missing. A difference prints "CPU configuration values
from board EEPROM/PSC did not match" and asks for a reflash. The disassembly's message text
is the same.

Row selection, established from the 6.210 disassembly: class 0x4000 (Fuel) uses row index
0x20 plus the low nibble of the board word; class 0x2000 uses 0x30 plus the low nibble.
A Tezro board word is outside class 0x4000 (the class page infers IP53 is class 0x2000), so
the Fuel rows do not apply to it.

Early mode-word check, established from the 6.210 disassembly: the reset path writes flash
+0x04 to CP0 Config and compares the readback. A mismatch disables that processor slice,
prints a permanent-disable notice and returns to normal start-up.

Reference mode words, one row each:

- 800 MHz, 200 MHz bus, 4 MB cache, tap 0xa, machine type 2: 0x549baf85. Observed on a real
  Fuel, from a public transcript of a `flash -f` run on a public firmware-update page. The
  transcript is not a capture held in these repositories.
- 500 MHz: the value the iris emulator uses is a chosen emulator value, not read from
  hardware or the PROM. The PROM's own 500 MHz rows are 0x549aa985 (2 MB) and 0x549ca985
  (8 MB).

## Environment records that disable absent CPUs

When a processor position is empty, the PROM writes a record that marks it disabled into the
environment store. The store starts at flash offset 0x9e0100 (8 MiB + 0x1e0100). Each absent
position takes the next 64-byte slot.

One record:

| Offset in record | Content | Bytes |
| --- | --- | --- |
| 0x00 | 0x10 | 1 |
| 0x01 | ASCII `Disable` | 7 |
| 0x08 | ASCII position letter, A to D | 1 |
| 0x09 | zero | 7 |
| 0x10 | ASCII `32: CPU failed early init.` | 26 |
| 0x2a | zero | 22 |

The lengths total 64 (1 + 7 + 1 + 7 + 26 + 22).

| Slot | Flash offset | Position | Grade |
| --- | --- | --- | --- |
| 0 | 0x9e0100 | B | observed |
| 1 | 0x9e0140 | D | observed |
| 2 | 0x9e0180 | the third absent position | inferred (offset extrapolated from the stride) |

Slots 0 and 1 are observed from a captured Origin 300 boot's environment store, including the
byte layout. The PROM writes these records after its failed-start recovery has given up on an
empty position; that is observed PROM behaviour. Pre-seeding a fresh store with them is emulator
policy, not hardware.

## Not imported

- Which routine runs the buffered write form, and for which CFI answer (the single-word programming sequence is in the table above). The configuration block and the environment records are covered above.
- The per-position command state. It does not appear in the patent text. The write stride is
  eight HSPEC bytes per PROM byte (see the table above).
