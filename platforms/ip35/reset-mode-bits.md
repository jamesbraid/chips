# Reset mode bits on IP27 and IP35: what sets the processor's byte order, and whether firmware can change it

This page answers four questions about the Origin 200/2000 node board (IP27, Hub) and the Origin 300/3000, Onyx 300, Fuel and
Tezro node boards (IP35, Bedrock). What sets the R10000-family processor's byte order and other mode bits at reset? What do the
stock PROMs and IRIX write, and where? Can shipped firmware make the next reset come up little-endian without a hardware change?
Is there any host byte-order control in the node controller or its crossbar?

**In one paragraph.** The R10000, R12000 and R14000 latch their mode bits (byte order, clock divisors, secondary-cache size) from the system interface at the reset edge. Neither the L1 controller nor any software register supplies them: the L1 firmware strings hold no mode-bit command, and no Hub or Bedrock register names one. The only source found is the node's boot flash, which carries the word at offset `0x64`, and that the Hub (IP27) or Bedrock (IP35) replays it onto SysAD at cold reset is **inferred**; a board strap that overrides it cannot be excluded (**unknown**). The PROM reads the same flash word again in its first instructions, writes it to Config, reads Config back and compares bits 15:0 and then 24:16; any difference stores progress code `0xb4` and tries to disable the processor.

Grades follow [AGENTS.md](../../AGENTS.md): **established** is read in full from the public IRIX source, a shipped binary or a
published manual; **inferred** is a reasoned reading; **unknown** is not settled, with the route that would settle it.

## Sources

- MIPS R10000 Microprocessor User's Manual, version 2.0, 007-2490-001, printed pages 104, 160 to 166, 256 and 336 (cited as
  R10000 manual). The R12000 column is in the NEC VR10000 series manual, as recorded in
  [r10000_config](../../devices/r10000_config/registers.md) and [R14000](../../devices/r14000/README.md). No R14000 or R16000
  manual is held, so those parts are inferred from the family.
- The public IRIX 6.5.7 source tree (the `irix-657m-src` pin; read from a local copy of the 6.5.7 tree, not compared byte for
  byte with that pin). Paths below are inside it.
- IP27 CPU PROM 6.156, registry name `prom/ip27prom-6.156.img` (image sha256 `0dbd5d5f7027e380383ce81523e1f614d58343ca82e07ec48bb4740b287eba0e`,
  payload `c2c69bf33c375b43ec7ac511fab41ddf595be1b6838ae717e58a9a1273437fdd`).
- IP35 CPU PROM 6.210, `prom/ip35prom-6.210.img` (image `d74b4b7ef9c11c66692019db9af698104595be7a0573a86feae8a83441921318`,
  payload `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`), and 6.211, `prom/ip35prom-6.211.img` (image
  `daed215f0e3b4ccd1a654e16a1e810fdf608a13509f51e3706906272ee4e727a`, payload
  `25f60c7f0bae9cf32611e04205b7d0c8cf08adfddbfc1bfe433facd95b5ce271`). PROM addresses are `0x1fc00000` plus the payload offset.
  Both images pass the container byte sum; the payload byte sum is zero modulo 256 in all three.
- The IRIX 6.5.30 shipped headers for the Bedrock (`sys/SN/SN1/`), and the L1 1.44.0 firmware strings (IRIX 6.5.30 media).

Nothing was run and no hardware was read.

## Answer

1. **What latches the bits.** The processor does, from the system interface. At a power-on or cold reset the external agent
   drives the mode word on SysAD while it asserts SysGnt*, and the processor copies SysAD[24:0] into CP0 Config[24:0]. Config bit
   15 is `MemEnd`: 0 little-endian, 1 big-endian. A soft reset keeps the bits. **Established** (R10000 manual). On both
   boards the shipped software only compares: it never drives the bits. The processor reads them at the reset edge, in hardware;
   the PROM reads the same flash word again in its first instructions, and the IP35 PROM reads the EEPROM copy later, after
   diagnostics. Where the word comes from is the flash image: the IP27
   source says the IP27 has no EAROM for the mode bits and keeps the word in the flash image instead, at offset
   `0x64`. **Established** for that placement. That the Hub (IP27) or Bedrock (IP35) reads the flash word at each cold reset and drives it
   onto SysAD is **inferred**; the mechanism, and whether any board strap can override it, is **unknown**. For IP27 the later
reading in [Who loads the mode word at reset](#who-loads-the-mode-word-at-reset) strengthens the replay reading without naming the chip that does it.
2. **What the PROM and IRIX write.** The only writers found are the flash programmers: `setmodebits` in the IP35 PROM (read in
   full), `flash`, `fflash` and `powerflash` in the IP27 PROM (the first two read in the source; all three are in the 6.156
   image, and `powerflash` is not in the 6.5.7 source), the IO6 PROM `flash` command and IRIX `flash` (source). Each reprograms the node's whole boot flash
   with an 80-byte configuration record laid over bytes `0x60` to `0xaf`, so the mode word lands at `0x64`. Nothing writes a Hub
   or Bedrock register to apply it. It takes effect only at the next cold reset. **Established** (code read), except that
   the effect on the next reset rests on answer 1.
3. **The `0xb4` check.** Both stock PROMs read the flash word, write it to CP0 Config, read Config back, and compare bits 15:0,
   then bits 24:16 (so bits 24:0, mask `0x01ffffff`). Any difference stores `0xb4` as that processor's progress code and
   calls a routine that disables the processor (whether the disable works on silicon is unknown, below). **Established**,
   addresses in the tables below.
4. **Can firmware alone select little-endian?** The write sequence exists: the stock PROMs can store a word with bit 15
   clear through their raw-entry prompts (below). Whether the next cold reset then comes up little-endian is conditional on the
   replay in answer 1, which is only **inferred**. If the hardware replays the flash word, yes; if the bits are strapped, the
   stock PROM reports `0xb4` and starts to disable the processor. No source, binary or manual held excludes the strap, so
   the outcome is **inferred** under the replay and **unknown** otherwise.
5. **Evidence that SGI ran these machines little-endian.** None. **Established** as an absence in what is held: every mode-word
   table row and default has bit 15 set, the one fixed-field prompt for it is commented out in the IRIX source, and no byte-order
   test exists in either PROM. The raw-entry prompts accept any word, so the tooling does not forbid it.

## What the processor does at reset

- **Established** (R10000 manual, printed pp. 160 to 163): power-on and cold reset load the mode bits; soft reset does not. The
  loading sequence is a parallel drive of SysAD[63:0] with SysGnt*, not a serial stream. The manual's exception chapter (printed
  p. 336) says Config is initialised "from the serial input"; that wording is the R4000 heritage and disagrees with Chapter 8,
  and the Chapter 8 path is the one used here. The text has no mode-input pin (a search for ModeIn and ModeClock finds nothing).
- **Established** (printed pp. 164 to 166, Table 8-1): the 25 loaded bits are Kseg0CA 2:0, DevNum 4:3, CohPrcReqTar 5, PrcElmReq
  6, PrcReqMax 8:7, SysClkDiv 12:9, SCBlkSize 13, SCCorEn 14, **MemEnd 15**, SCSize 18:16, SCClkDiv 21:19, then reserved 24:22
  (the R12000 uses bit 24 as DSD). Bits 28:25 (SCClkTap), 30 (ODrainSys) and 31 (CTM) are on SysAD but do not reach Config, so no
  software read-back can see them. Config bits 31:26 are hardwired cache sizes.
- **Established** (p. 104): MemEnd also selects which SysAD byte lane carries a sub-doubleword transfer (byte at address
  modulo 8 equal to 1: lane 15:8 little-endian, 55:48 big-endian). So a little-endian processor changes how the node controller
  must read narrow stores; see [the Bedrock section](#host-byte-order-in-the-node-controller-and-crossbar).
- **Unknown:** whether software can write Config bit 15. The manuals give no full write mask; the IP27 PROM source comment
  (below) says its Config write is there for the K0 bits. A write would not be a reset, and no shipped code tries it.

## IP27 (Origin 200/2000, Hub)

| Fact | Grade | Source |
|---|---|---|
| The flash image carries the mode word at offset `0x64`: the first word at `0x60` is a time constant, the second is `r10k_mode` ("R10k boot mode bits"), then the magic `ip27conf`, CPU, Hub and real-time clocks, ECC flag, flash timing, machine type, a checksum-adjust word at `0x94`, a flash counter, the PROM version and revision. | established | the IP27 PROM configuration header (`ip27config_t`, `CONFIG_INFO_OFFSET` `0x60`); the IP27 PROM source (start-up code) (the block is assembled at offset `0x60`) |
| The source gives the reason for the placement: the board has no EAROM for the processor's mode bits, so a per-configuration object holding them is linked into the PROM at offset `0x60`, in the exception-vector area. | established (design statement, in a comment) | the IP27 PROM source (build rules), above the configuration list |
| The word's layout is the Config layout, with the field starts at bits 0 (K0), 3, 5, 6, 7, 9, 13, 14, **15 (memory endianness, `MemEnd`)**, 16, 19, 23, 25, 29, 30 and 31, as in R10000 manual Table 8-1. | established | the IP27 PROM configuration header field definitions; R10000 manual Table 8-1 |
| All 22 mode-word definitions in the source set the endianness field to 1 (big-endian): the 17 rows of the table of known clock and cache configurations, and 5 per-configuration words in the assembler block; none sets it to 0. The PROM 6.156 payload's own table (`0x1fcd1fb8`, stride 16) has 8 populated rows, all with bit 15 set, and the image's default word `0x1211a785` has it set. | established | `ip27config.h` (22 rows, 22 uses of the set form, none of the clear form); PROM 6.156 payload, read |
| The processor module identifies itself through a 4-bit code that software reads, not through the mode word: on the later R12000 node boards (IP31) the Hub's slot-ID and status register at local offset `0x220048` carries it in bits 7:4, and the PROM maps it through a table to a full configuration row, mode word included. A 4-bit code cannot be the whole 25-bit word, so the word is either supplied from a software-held row (the flash record) or from straps not seen in software. The IP35 board word's low nibble does the same job (see below). | established for the register, the field and the table; the reading about the source of the word is **inferred** | the IP31 board header, the SN0 Hub memory and directory header (register `0x220048`, field at bit 4), the IP27 PROM configuration header (the code-to-row table), the PROM's configuration-library source (IP31 board code) (the row is copied into the record) |
| The hardware drives the flash word onto SysAD at cold reset. | **inferred** from the Makefile statement and from the fact that no software can supply the bits before the first instruction fetch; the Hub is the only agent on the processor's system interface | no register in the Hub headers (`hubpi.h`, `hubmd.h`) names a mode word |
| The Hub's own reset reaches the processor as a cold reset, so a Hub reset reloads the bits. | **inferred** | the IP27 PROM source (reset entry): the cold path (Status `SR` clear) does a first pass that records a marker in a processor-interface register and writes the network-interface port reset (the port-reset and local-reset bits together), then relies on the second pass reaching the same cold path |

### The `0xb4` check, IP27

The source and PROM 6.156 do the same thing. In the IP27 PROM source (reset entry), on the cold path (after the soft-reset test and
before the first I2C reset), the code writes the flash word to Config, compares the low 16 bits, re-reads the flash word, and
compares bits 24:16 (shift 16, mask `0x1ff`); on a difference it records the progress code for "error copying modebits" and
halts the processor. **Established.** The source comment says the write is there to set the K0 bits and avoid a Config
mismatch. The progress code is `0xb4` (the IP27 PROM source (progress codes)); the table in the PROM's HTML documentation
(the IP27 PROM source (HTML documentation)) prints `0xb3` for it, which collides with the partition-error code and disagrees with
the header and with the shipped images. The diagnostic text for it is "CPU and PROM modebits mismatch" (diagnostic value 36 in
the SN diagnostic-code header).

| Step | PROM 6.156 address | Read |
|---|---|---|
| Load flash word `0x...10000064` (local boot window) | `0x1fc00c80` | `lw` |
| Write it to Config | `0x1fc00c84` | `mtc0` Config |
| Read Config back, compare bits 15:0 | `0x1fc00c8c` to `0x1fc00c94` | `bne` to the failure arm |
| Re-load flash word, shift 16, mask `0x1ff`; compare with Config shifted likewise | `0x1fc00cb4` to `0x1fc00ccc` | `beq` skips the failure arm when equal |
| Failure arm: `0xb4` to the slice's progress register `0x9200000001000108 + 8 * slice`, then to an LED location chosen by the machine type word at `0x10000090` | `0x1fc00d04`, `0x1fc00d80` | `sd` |
| Failure arm: call that disables this processor | `0x1fc00d88` calls `0x1fc38fe0` | see below |

- **Established:** the callee `0x1fc38fe0` prints a notice, clears one bit of a global processor mask, and calls `0x1fc38ee8`, which
  writes zero to the slice's processor-interface CPU-enable doubleword (offsets `0x50` and `0x58` in the interface block, `PI_CPU_ENABLE_A`
  and `_B` in `hubpi.h`) and passes progress code `0x86` ("CPU disabled by another node" in the source's table) to a helper not read further. The source's
  halt routine (the PROM's configuration-library source (Hub code)) does the same job: it marks the processor not alive, zeroes the same enable
  doubleword, and notes that control does not return.
- **Unknown:** whether the shipped arm halts the processor on silicon. The callee starts with global-pointer loads, and the global
  pointer is first set at `0x1fc02154`, after this call; no instruction on the straight path from the reset vector to the check
  writes it. The same ordering holds in IP35 6.210 and 6.211 (global pointer at `0x1fc01920`). The R10000 manual (printed p. 336)
  says every register is undefined at a cold reset except the fields it lists, and the global pointer is not among them, so the
  callee's first loads use an undefined base. If the callee returns, both PROMs fall through into the normal start-up code (IP27
  `0x1fc00d90`, IP35 `0x1fc00780`). Route: a cold start with a deliberately wrong flash word, which is a physical test and is not
  proposed here.
- **Established:** the `0xb4` store happens before that call, so a mismatch is always visible as `0xb4` in the progress
  register and on the LEDs. Later, the PROM's configuration-library source (configuration-data code) turns a slice whose progress code is `0xb4` into a
  `DisableA` or `DisableB` environment record carrying the diagnostic text.

## IP35 (Origin 300/3000, Onyx 300, Fuel, Tezro; Bedrock)

No IP35 PROM source is held. Everything here is read from the 6.210 and 6.211 images. Addresses are 6.210's; 6.211 has the same
instructions at the same addresses in the early check, and a second address is given where they differ.

| Fact | Grade | Source |
|---|---|---|
| The 80-byte configuration record sits at flash `0x60`; its mode word is at `0x64` and its layout matches the public SN1 `ip27config_t`. | established | [../../software/firmware/ip35/boot-flash.md](../../software/firmware/ip35/boot-flash.md#cpu-configuration-block-at-0x60); Linux v2.5.40 `include/asm-ia64/sn/sn1/ip27config.h` (`r10k_mode` after `time_const`) |
| The early check is the IP27 check again, with the word at `0x9000000018000064`: load `0x1fc006a8`, `mtc0` Config `0x1fc006ac`, `mfc0` `0x1fc006b4`, compare bits 15:0 `0x1fc006bc`, reload and compare bits 24:16 `0x1fc006dc` to `0x1fc006f4`, equal goes on at `0x1fc00780`. | established | PROM 6.210 and 6.211 |
| The failure arm (`0x1fc006fc`) stores `0xb4` at `0x1fc00730` and `0x1fc00770` (progress register and a per-slice copy at `0x9000000010000000 + 0xc0 + 8 * slice`) and calls `0x1fc50c34` (6.211: `0x1fc50c2c`). The callee prints a notice, clears the slice's bit in the present-processors mask, zeroes the slice's one CPU-enable doubleword (`+0x50` plus 8 times the slice's low bit, on the interface its second bit selects), stores `0x86`, and returns into the normal path. | established | [ip35-board-class-and-flash-record.md](../../questions/ip35-board-class-and-flash-record.md#5-the-early-flash-check-and-the-0x1fc006fc-arm), re-read here |
| The board word (the register at `0x9000000014000000`) carries a class in bits 15:12 and a processor-module code in the low nibble; the PROM maps them through a 29-row table to a full configuration row, mode word included. | established | [../../software/firmware/ip35/ip35-board-word-and-config-block.md](../../software/firmware/ip35/ip35-board-word-and-config-block.md) |
| The processor board's node EEPROM text record carries `HubModeBits`, `CpuCfg0Reg` to `CpuCfg3Reg`, `HubSpeed` and `CpuSpeed`. The PROM has three sources for a node's configuration word: the flash record (used at early start), the EEPROM record, and the board-code table as the last resort. After diagnostics it compares the flash record with that reference field by field (offsets `0x00`, `0x04`, `0x08`, `0x10`, `0x18`, `0x28`, `0x2c`, `0x30`, `0x3c`) and prints "CPU configuration values from board EEPROM/PSC did not match", asking for a reflash. | established | [../../software/firmware/ip35/ip35-prom-cpu-config-table.md](../../software/firmware/ip35/ip35-prom-cpu-config-table.md), [../../software/firmware/ip35/ip35-board-word-and-config-block.md](../../software/firmware/ip35/ip35-board-word-and-config-block.md) |
| Every row of the 29-row board table (word at `0x1fd52020`, stride 16) has bit 15 set, as does the PROM's own default word `0x5219a785`. | established | PROM 6.210, re-read here; [../../software/firmware/ip35/ip35-prom-cpu-config-table.md](../../software/firmware/ip35/ip35-prom-cpu-config-table.md) |
| The Bedrock drives the flash word onto SysAD at cold reset. | **inferred**, with the same reasoning as IP27: the Bedrock's processor interface is the only agent on the system interface, `setmodebits` ends with "reset required", and a flash word that a strap could contradict would let the stock flash tools make a node report `0xb4` | no register in the Bedrock headers names a mode word |
| What `HubModeBits` configures, and who consumes it. | **unknown** | the field name and its text-record key are read; no code that uses the parsed value was found (no pool-relative reference reaches the key strings at `0x1fc843c0` or `0x1fc89450`) |
| The L1 controller does not set the bits. | established, bounded: the 1.44.0 firmware has console commands for `reset`, `softreset`, `nmi`, `enable cpu`, `disable cpu`, `power up, hold reset` and `clkmode`, and its strings hold no mode-bit, endian or CPU-configuration command (it does carry the progress-code name for `0xb4`, "Error copying modebits.", and an `endian` field in its scan-command dump, which is a JTAG scan field); the controller code was not read in full | L1 1.44.0 strings; [../../software/firmware/ip35/ip35-prom-cpu-config-table.md](../../software/firmware/ip35/ip35-prom-cpu-config-table.md) |

## Who loads the mode word at reset

Added to answer which agent puts the mode word on the processor at a cold reset: a strap on the node board, a chip that replays
the flash word (the Hub on IP27, the Bedrock on IP35), or software writing Config. Each fact carries the grade used in this
repository and the rating the QEMU manual pages use (*established*, *software expectation*, *inferred*, *unknown*): a statement in a
published manual is *established*; what the stock PROM, IRIX or its source does or relies on is a *software expectation*. Nothing was run
and no hardware was read.

**Short answer.** On IP27 the source puts the mode word in the flash image at offset `0x60` instead of an EAROM and says the record is
used by hardware as well as software. That the word is replayed from flash, not strapped, is **inferred** from this (the source
states the placement and the hardware use of the record, not the replay), a *software expectation* for the statements. Which chip performs the replay is
not stated anywhere held and stays **inferred** (the Hub, because it owns the flash interface and is the only agent on the
processor's system interface). A node-board strap as the only source is disfavoured by rows 1, 3 and 10 below (a design statement
and a word no software reads, not a measurement), so it is **inferred** against, not excluded, and a strap as a supplement stays
**unknown**. IP35 uses the same record layout, so replay there is **inferred** from IP27.

| # | Fact | Grade | QEMU rating | Source |
|---|---|---|---|---|
| 1 | The configuration structure at flash offset `0x60` is described as used by hardware and software; the README says this of the whole record, not of the mode word alone. Its first two words are a time constant, which the source says must sit at `0x60`, and the mode word, labelled as the R10000 mode bits. | established | *software expectation* | the IP27 PROM source (README) (entry for the configuration header), the IP27 PROM source (start-up code), the IP27 PROM configuration header |
| 2 | Two minimal sources in the tree, an LED flasher (the LED test program) and a sample start-up file (the PROM start-up code, marked unused by real PROMs), carry those two words at `0x60` and nothing else of the block. The LED flasher never reads or writes Config, so a word its code never uses is still placed in the image: something other than PROM code consumes it. | established for the content and for the flasher not touching Config; **inferred** for the conclusion | *software expectation* for the content, *inferred* for the conclusion | the IP27 PROM source (LED test program), the PROM start-up code (read; the CP0 accesses in the LED test program are Cause, Cache Error, Status and BrDiag only) |
| 3 | The Makefile says the IP27 has no EAROM for the R10000 mode bits and that, instead, a per-configuration object holding them is linked in at `0x60`. The flash is non-volatile, so the statement is about where the bits live, not about volatility. | established | *software expectation* | the IP27 PROM source (build rules) |
| 4 | The manual's remote-flash procedure says a PROM must not be copied to a node with a different secondary-cache size or clock speed, and that the IO6 and IRIX flash commands reconfigure the image themselves. Cache size and clock divisors are mode-word fields, but the record also holds the CPU and Hub frequencies and the flash timing, so the text does not single out the mode word. | established for the text; the link to the mode word is **inferred** | *established*, *inferred* | Origin200/2000 IP27 PROM Technical Reference Manual, 108-0170-001, section 4.5.4, printed p. 4-34 |
| 5 | The source's flash command warns and asks before overwriting when the time constant or mode word of the target differs from the running PROM's. It treats the pair as configuration that has to match the node. | established | *software expectation* | the IP27 PROM source (flash and execute commands) (flash command, field comparison) |
| 6 | The Hub has a flash-PROM interface with its own cycle and write-timing fields, set to reset defaults before any software runs, and the flash record carries matching cycle fields. The Hub can therefore read the flash with no software help. | established for the fields and defaults | *software expectation* | the SN0 Hub memory and directory header (`MMC_FPROM_*`, reset defaults), the IP27 PROM configuration header (`fprom_cyc`, `fprom_wr`) |
| 7 | No Hub register, header, source file or manual page held names a strap, a switch or a software-writable mode-word register. | established as a named absence | *unknown* for the strap | name search of `hubpi.h`, `hubmd.h`, `hubio.h`, `hubni.h`, `ip27config.h` and the PROM source |
| 8 | The Origin2000 and Onyx2 power-on diagnostics manual lists `0xb4` (an error copying the mode bits) and diagnostic value 36 (the CPU and PROM mode bits do not match), both with the node board as the failing part. That fits replay (the word failed to arrive) and a strap (the PROM does not match the board) equally, so it does not discriminate. | established for the text | *established* | Origin2000 and Onyx2 Power-On Diagnostics, 108-0161-002, Appendix A table, printed p. A-30, and Table B-1, printed p. B-2 |
| 9 | The Everest R10000 board's PROM source also builds the mode word for its processor into the image (the IP25 PROM source's processor mode-word data), and Everest R4400 boards kept their byte-order bit in an EAROM. SGI therefore already read mode words out of PROM images on a sibling machine. | established for the content; sibling context only | *software expectation* | the IP25 PROM source (processor mode-word data), the IP19 board header |
| 10 | `time_const` (value `0xb`, which the source says must sit at `0x60`) has no software reader in the tree: the flash tools and the PROM's flash command only write it or compare it between PROM images, and no code uses the parsed value. A field that must sit at a fixed flash offset and that no code consumes points to a hardware reader of the record. | established for the absence of a reader (name search of the kernel source, the standalone firmware source, the flash-update command source); **inferred** for the conclusion | *software expectation* for the absence, *inferred* for the conclusion | the IP27 PROM configuration header (`CONFIG_TIME_CONST`), the IP27 PROM source (flash and execute commands), the IO6 PROM source (flash command), the flash-update command source for SN0, the PROM's configuration-library source (IP31 board code) |

What the rows leave open: the time-constant word's meaning (a count of unknown unit, the same in every configuration the source
builds; row 10 suggests hardware reads it), which chip drives SysAD, how the read is timed against the processor's reset release, and whether a mode word with bit 15
clear is accepted, since no little-endian word was ever built. All **unknown**. Routes: a Hub specification (not held), a node-board
schematic, or a cold start with a changed word (a physical test, not proposed here).

**IP35.** The 6.210 and 6.211 PROMs read the same record at flash `0x60` (node-local `0x18000064`), and `setmodebits` rebuilds it and ends
with "reset required" (above). The L1 firmware strings name no mode-bit command. The Bedrock replaying the word is **inferred**
(*inferred*) from the IP27 rows; no IP35 source is held, so rows 1 to 3 have no IP35 counterpart. The EEPROM copy
(`CpuCfg0Reg`) is a second record the PROM compares after diagnostics; it is not on the path that sets the processor's bits.

**What QEMU should model.** This is the discriminating contract, stated as the model's choice:

- A cold reset latches the processor's mode word from the node's boot flash at `0x64`, and a soft reset or NMI keeps what was
  latched. The cold side is *inferred* (replay) and the soft side is *established* (R10000 manual p. 163). The model should
  state in its page that the reader of the flash is not identified, as an *approximation*, and not name the Hub as the agent.
- Which events are cold is in the table in [power-and-reset-domains.md](../ip27/power-and-reset-domains.md#reset-kinds-per-source-and-whether-the-mode-word-reloads).
- Observable difference: a flash word with bit 15 clear. Under replay the next cold start comes up little-endian and the stock
  early check passes. Under a strap it stops at `0xb4`. No run exists for either, so the model must not present the replay outcome
  as observed.
- No Hub or Bedrock register carries the mode word (row 7). The model should not add one.

## What writes the word

### IP35 `setmodebits` (6.210 handler `0x1fc202a8`, 6.211 handler `0x1fc202ac`)

Command number `0x177`, table entry at payload offset `0x13f9c0` (6.211: `0x13f960`); handler pointer array at `0x167bc0`
(6.211: `0x167b60`), entry `0x177 - 0x80`. All **established** from the 6.210 listing unless marked.

1. Refuses on board class `0x4000` (bits 15:12 of the board word at `0x9000000014000000`) with "Not implemented on IP34
   platform" (gate `0x1fc2032c`, message `0x1fc2071c`). The message names `IP34` for class `0x4000`, `IP45` for `0x8000` and `IP35`
   otherwise; only `0x4000` is refused by this gate.
2. Collects target nodes; for each builds an 80-byte record with `0x1fc1f528`. Defaults come from the node's own flash record, the
   node EEPROM record (`0x1fc1f4dc`) or the board-code table (`0x1fc1f3a0`). With the values flag it prompts for each field.
   The CPU-type prompt, answered `MAGIC` (the compare is the one cited next), takes a raw hexadecimal word (prompt "Enter raw mode bits") and stores it
   **unmasked** at record offset 4 (`0x1fc20198` to `0x1fc201bc`: a base-16 string conversion, then `sw` to record `+4`). The branch to
   that prompt is the string compare at `0x1fc1f710` to `0x1fc1f718` against the text `MAGIC`. The field prompts clear or set
   bits 30 to 29, 28 to 25, 23 to 19, 14 and 12 to 7 only, never bit 15.
3. Warns if the new record differs from the running PROM's and asks "Do you wish to proceed ?".
4. Refuses the local node: "Can't flash local node" (`0x1fc20760`). For a remote node it prints "Quiescing CPU(s)" and zeroes the
   target's CPU-enable doublewords (interface offsets `0x50` and `0x58`, both interfaces).
5. Runs the flasher (`0x1fc1ef10`): probes the flash part, erases the code sectors, programs the running PROM's image 256 bytes
   at a time, and in the first chunk replaces bytes `0x60` to `0xaf` with the record (`0x1fc1f270` to `0x1fc1f27c`: a 0x50-byte copy
   to buffer offset `0x60`), then verifies. Images above 2 MB are refused. Messages match the IP27 source flasher below.
6. Prints "Restarting CPU(s); reset required." (`0x1fc20690`), then per target stores 1 to the CPU-enable doublewords (`+0x50`,
   `+0x58`) and the NMI doublewords (`+0x70`, `+0x78`, `PI_NMI_A` and `_B`) of both interfaces, and 1 to `+0x1e04018` of the node
   (`0x1fc206d4`), the store the PROM's `softreset` command makes. A soft reset does not reload the mode bits (R10000 manual p. 163), so
   the message's "reset required" still means a cold reset.
7. It writes no Hub or Bedrock register to apply the word. The registers it does write are the CPU enables, the NMI and
   soft-reset stores above, and the flash timing from the record words at `+0x2c` and `+0x3c`.

### IP27 PROM flash commands

- **Established** (source, the flash command handler in the IP27 PROM source (flash and execute commands)): the POD `flash` and `fflash` commands reprogram a remote
  node's flash from the running PROM's text, overlaying `ip27config_t` at offset `0x60` of the first block, after zeroing the
  target's CPU enables; the local node is refused ("Can't flash local node"). `flash` copies the running PROM's own record
  (re-adjusting the checksum word); `fflash` prompts. The editor edits fields by mask and never touches `ME`. After the flash it sets both CPU enables to 1 and sends each CPU an NMI;
  its soft-reset store is compiled out, with a comment that a soft reset made memory unreliable. The same messages
  ("Erasing code sectors", "Can't flash local node", "Quiescing CPU", "reset required", "Do you wish to proceed") are in the 6.156
  payload at `0x1fc69836`, `0x1fc69a76`, `0x1fc69a96`, `0x1fc69af1` and `0x1fc69a50`.
- **Established** (PROM 6.156 listing): a raw-entry prompt, "Enter raw MIPS mode bits" (`0x1fc69538`, referenced at `0x1fc1c9f8`
  and `0x1fc1ca04`), reads a line, converts it as base-16 text, and stores the 32-bit value unmasked at record `+4`
  (`0x1fc1cc5c` to `0x1fc1cc80`). It also sets the checksum word to zero and increments the flash counter (`0x1fc1ca40` to `0x1fc1ca50`),
  and the editor's tail recomputes the checksum word (call at `0x1fc1cd40`). This is the first writer found that can put bit 15
  clear into the record. The source of 6.5.7 has no such prompt.
- **Inferred** (PROM 6.156 listing, command table): the raw prompt is reached by a third flash command, `powerflash` ("Power
  flash [engineering only]", string `0x1fc66e08`, table entry `0x1fcd1490`) that the 6.5.7 source lacks. The flash command handler
  (`0x1fc1d368`) calls the record editor (`0x1fc1c8d0`) with its raw argument set when its operation code is 2 (`0x1fc1d790`) and
  with it clear when the code is 1 (`0x1fc1d4e8`); the source passes 0 for `flash` and 1 for `fflash`. Three grammar actions pass
  the codes 2, 1 and 0 (`0x1fc35b60`, `0x1fc35b90`, `0x1fc35bc0`). Which action belongs to which command was not decoded from the
  grammar tables; code 2 for `powerflash` is the reading that fits.
- **Established** (the IO6 PROM source (flash command), the full-configuration entry of the `flash` command, `-F`): the word starts from fixed
  defaults, K0 algorithm 5, secondary-cache block size 1 and memory endianness 1 (big-endian), which a comment calls
  unnecessary to change, and the prompts cover only cache size, the tandem bit, the two clock divisors, the cache tap and
  outstanding requests.
- **Established** (the flash-update command source for SN0, lines 1940 to 1990): IRIX `flash` with its configuration options (`-f`,
  `-F`) fixes the memory-endianness field to 1. The prompt for it is present only inside a block comment that disables a group of
  prompts as fixed settings. Without those options (lines 1185 to 1250) it copies the node's existing flash record into the new
  image, so a mode word with bit 15 clear survives an ordinary IRIX flash; only the R12000 module table (`ip31_get_config`, every
  row big-endian) and a forced outstanding-request field (bits 8:7 set to 3) overwrite mode bits there. The local
  node can be flashed from IRIX. The tool ignores an interrupt while flashing because a flash killed midway leaves the node
  unable to boot after reset.
- **Inferred:** the shipped IRIX 6.5.30 `flash` (`flashio_sn1`) behaves the same for IP35. The strings name `HubModeBits`,
  `CpuCfg0Reg` to `CpuCfg3Reg` and say "Mode bit setting definitions may be found in the MIPS R10000 manual" (see
  [byte-order.md](../../software/firmware/byte-order.md)); the routine that composes `HubModeBits` was not read.

## Can firmware alone make the next reset little-endian?

The sequence the stock code supports, in order:

1. Build a record whose mode word has bit 15 clear: the stock PROM's own default word becomes `0x52192785` on IP35 and
   `0x12112785` on IP27 (the shipped default `0x5219a785` and `0x1211a785` with `0x8000` cleared; derived arithmetic). Only the
   raw-entry prompts (IP35 `setmodebits`, IP27 6.156 `powerflash`) can produce it; the menus and IRIX `flash -f` or `-F` force `ME` to 1.
2. Keep the image sum right. The PROM text must add to zero modulo 256: the PROM's copy-to-RAM step (the IP27 PROM source (memory sizing)) sums
   the copy in RAM and, when diagnostics are on, reports "PROM checksum is incorrect" otherwise, and both PROMs carry the same
   strings. The record's own checksum word (`+0x34`) exists to keep the sum unchanged after an edit: each writer sets it to the running
   PROM record's byte sum minus the new record's byte sum, modulo 256 (IP27 source `copy_buffer_adj_sum` and IRIX `flash`; IP35 6.210
   routine `0x1fc1f32c`, called at `0x1fc1fd2c` and `0x1fc20404`). The stock payloads sum to zero.
   **Established** for the check and for the image sums; the record sums to non-zero alone, so no check of the record by itself exists.
3. Reprogram the node's boot flash, from another node (`setmodebits`, and the IP27 source's flash command, refuse the local
   node), or from IRIX, which can flash the local node. An interrupted flash leaves the node unable to boot.
4. Cold-reset the node. A soft reset or NMI does not reload the mode bits (R10000 manual p. 163).

What decides the outcome, and what each case looks like:

| If the hardware replays the flash word | The processor comes up with `MemEnd` 0. The stock early check passes, because Config bit 15 reads 0 and the flash word says 0. **Inferred.** |
|---|---|
| If the mode bits are strapped on the board or processor module | The bits come up as before; the stock early check reports `0xb4` on every processor and disables it. Nothing in firmware can then change them. **Unknown which.** |

Things that would block the route, none found:

- **A checksum:** only the image byte sum (step 2); recompute it for a rebuilt image.
- **The L1 overriding:** none found in the L1 strings; its commands reset, power and disable, and do not carry bits.
- **A strap:** no source or binary mentions one. The Origin 200/2000 source says outright that the mode bits live in the flash
  image, which is the only direct statement and points at replay.
- **The node EEPROM record (IP35):** it holds an expected `CpuCfg0Reg`; a big-endian EEPROM word against a little-endian flash
  word produces the "did not match" notice after diagnostics. Whether that is fatal for boot is **unknown**; the early check
  does not read the EEPROM.
- **Byte lanes into the node controller:** nothing held says how the Hub or Bedrock reads flash, and handles register and
  narrow accesses, for a processor with `MemEnd` 0 (next section). A processor that latches little-endian may still read the
  flash bytes the wrong way round. **Unknown.**

## Host byte order in the node controller and crossbar

- **No control found in the Bedrock registers.** A name search of the shipped IRIX 6.5.30 Bedrock headers (`hubpi.h`, `hubio.h`,
  `hubmd.h`, `hubni.h`, `hublb.h`, `hubxb.h`, `bdrkhspecregs.h`, `addrs.h`) for endian, swap, swizzle, byte order and lane finds
  no register or field. The nearby hits are a "Synergy mode" bit (source processor number carried in SysAD bit 52), "big and
  little windows" in `addrs.h` (address windows), a comment that the backdoor ECC bytes are packed little-endian and "require a
  swizzle", and, in `xtalkaddrs.h` and `nvram.h` (outside the register headers), a comment on which half of a widget ID doubleword
  is the low 32 bits "in big endian mode" and the unused PROM-endianness byte of the NVRAM layout. None is a host byte-order control. **Established** for the names in those headers; an unnamed control is **unknown**.
- **No write found.** The IP35 early reset path (`0x1fc00680` to `0x1fc00780`) writes only progress codes (and Config), and `setmodebits` writes
  only CPU enables, the NMI and soft-reset stores and the flash timing. The Hub headers for IP27 name no mode, endian or boot-configuration register either.
- **The crossbar names bytes by data section, not by host order.** The Bridge specification, as quoted in
  [packets.md](../../devices/crosstalk/packets.md), numbers a doubleword's bytes from the most significant end whatever the
  processor's endianness, and a little-endian system renumbers them in the bridge. **Established** for that statement. The
  crossbar register units ([xbow](../../devices/xbow/README.md), [bedrock_xb](../../devices/bedrock_xb/registers.md)) hold no
  order control, but their names are inferred from accessor names.
- **Where byte-order controls do exist: the I/O bridge.** The Bridge family has per-window and per-device swap bits and a
  system-endianness bit in its Control register; see [family.md](../../devices/bridge/family.md) and the PIC fields in
  [registers-extra.md](../../devices/pic/registers-extra.md) (`sys_end`, bit 9; its sense is inferred from the sibling Bridge and XBridge specifications, see [the sys_end section](../../devices/pic/facts-outside-census.md#system-endianness-sys_end-and-the-swap-controls-on-a-little-endian-host)). They
  convert between a PCI device and the Crosstalk packet; they do not change the processor's view of the node controller.
- **A sibling system that pairs a Bedrock with little-endian processors:** SN1 on IA-64 (see [synergy.md](../sn1-ia64/synergy.md)).
  Its kernel reaches registers and I/O through paired address views that differ in physical address bit 43, and XORs
  32-bit register offsets with 4. That the data-lane swap is done by the Synergy part and not by the Bedrock is **inferred**; it
  would mean the Bedrock itself treats data as a plain doubleword. This is context, not evidence about a MIPS node.

## Evidence that SGI ran these machines little-endian

None for IP27 or IP35. **Established as absences in the held material:**

- None of the 36 IP27 and 31 IP35 PROM images is built little-endian, no PROM tests Config bit 15 on these boards, and no
  prompt, command or table names byte order ([byte-order.md](../../software/firmware/byte-order.md)); the raw-entry prompts
  accept any word.
- The only fixed-field prompt for the endianness field is commented out in IRIX `flash`, with the field fixed at 1 (above).
  Every mode-word table row sets it.
- The PROM sources carry a build-time byte-order switch inherited from the R4000 products (the IO6 monitor's banner prints BE or
  LE from the compiler's byte-order macro), but every IP27, IO6 and IP35 image held is big-endian, and neither CPU PROM tests the
  processor's byte order at start-up. The IP27 PROM source has a small helper that reads Config bit 15, with no caller. No IP35
  PROM source directory exists in the tree.
- The shipped NVRAM layout for the Origin 200/2000 (the SN NVRAM header) still lists a byte that says whether to run the
  PROM big- or little-endian, copied from the Everest layout. No code in the tree reads it for these boards; the one reader is in the
  Everest PROM source (the IP19 PROM source (configuration code)), where it sits in a block that is compiled out.
- Linux: `SGI_IP27` selects `SYS_SUPPORTS_BIG_ENDIAN` and not `SYS_SUPPORTS_LITTLE_ENDIAN` (Linux `arch/mips/Kconfig`, Linux 7.2
  release candidate as held).
- **Sibling context, not graded for IP27 or IP35:** the Everest R4400 CPU PROM has code to choose its byte order from a
  non-volatile byte and reset the machine when a processor disagrees (the IP19 PROM source (configuration code), `set_endianess`;
  the IP19 board header, `EV_BE_LOC` and `EAROM_BE_MASK`). The Everest R10000 board's PROM source also holds
  per-configuration mode-word data, with the endianness field 1, in the PROM image (the IP25 PROM source (processor mode-word data)). So SGI
  had a firmware route to a byte-order choice on the earlier R4400 servers, which it did not carry to these boards (inferred
  from the absence above).

## Unknown, and what would settle it

| Unknown | Route |
|---|---|
| Which chip replays the flash word onto SysAD at cold reset (the flash is the source on IP27: see [Who loads the mode word at reset](#who-loads-the-mode-word-at-reset)), and whether a board strap also exists | A Hub or Bedrock specification or node-board schematic, or a physical test of one cold reset with a changed flash word (needs the owner's agreement as a proposal; not made here) |
| How the Hub and Bedrock read flash and handle narrow or register accesses when `MemEnd` is 0 | The same documents, or a bus capture of an uncached narrow store from a little-endian processor |
| Whether the mismatch arm halts or returns on silicon, given that the global pointer is unset at the call | A cold start with a wrong flash word (physical). The R10000 manual says only that general registers are undefined at a cold reset |
| What `HubModeBits` configures and what reads it | Read the code that parses the EEPROM text record's later keys, or the IRIX `flashio_sn1` routine that composes the value |
| Whether Config bit 15 is software-writable on the R12000, R14000 and R16000 | The R14000 and R16000 manuals, or a write-and-read test (the PROM's write-and-compare cannot tell, because it compares against the same word) |
| Whether a Hub local reset (IP27) and an L1 `reset` (IP35) give the processor a cold entry | A trace of Status at the reset vector after each; the IP27 two-pass reset in `entry.s` implies cold, which is inferred |
| Whether a node EEPROM word that disagrees with the flash word is fatal for boot | Read the code after the "did not match" notice, in the BaseIO image nested in the IP35 payload |
