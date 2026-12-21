# Origin 2000 node board: processor, Hub and secondary-cache configuration

Each Origin 2000 node board takes its processor clock, Hub clock, machine type and
secondary-cache size from configuration data stored in the node board's boot flash.
This page covers the published configurations, the rules SGI gives for mixing and
copying node PROMs, and the layout of that configuration data in the shipped PROM
image. It holds no register contract: the Hub registers are in
[devices/hub/registers.md](../../devices/hub/registers.md) and the PROM's own behaviour is in
[ip27-prom-node-numbering.md](../../software/firmware/ip27/prom-node-numbering.md).

Each fact carries its grade. The grades follow the repository's rules: established
means a published SGI manual states it, inferred means a reasoned reading or a
software expectation taken from a shipped binary. **Observed** and **approximation** are as in [AGENTS.md](../../AGENTS.md), and so is **unknown**.

## Published configurations

- **Established** (*Origin2000 and Onyx2 Diagnostic Roadmap*, SGI 108-0164-002,
  printed E-4, PDF page 108): the flash procedure names two configurations. The
  first is a 180 MHz CPU, a 90 MHz Hub and a 1 MB secondary cache per processor. The
  second is a 195 MHz CPU, a 97.5 MHz Hub and a 4 MB secondary cache.
- **Established** (same page): the flash procedure asks for CPU frequency, Hub
  frequency, machine type (0 for SN0, 1 for SN00) and cache size in megabytes. The
  prompts list the two machine types the manual names.

## Mixing node boards

- **Established** (same manual, printed E-2, PDF page 106, the note under the clock
  oscillator text): all node boards in an entire Origin 2000 or Onyx2 system must be
  the same speed, and all midplanes jumpered to identical oscillator frequencies.
  Mixing different-speed node boards within a module risks overclocking some of the
  components, and CrayLink-connected modules jumpered to different speeds show
  communication problems, typically excessive retries.
- **Established** (same manual, printed E-4, PDF page 108): a system functions best when
  all node boards, across every module and not only within one, share a PROM revision
  level. All node boards must run at the same clock speed, and each must be flashed with
  the correct user-entered values.
- **Established** (the same two pages): the rule is about board speed, not about the processor
  part. The manual does not say whether a system may hold two processor types at
  once, so that question is unknown here.

## Reflashing node PROMs

- **Established** (same page): a PROM flash from the monitor or from IRIX updates the
  firmware and reuses the configuration values already stored in the PROM, unless the
  flash is told to change them. The option that changes them is `-f`. Leaving it out
  keeps the stored clock, cache and machine-type values.
- **Established** (*Origin200/2000 IP27 PROM Technical Reference Manual*, SGI
  108-0170-001, printed 4-34, PDF page 88): copying one node's PROM into another
  node by the PROM's flash command does not reconfigure the copy. The manual warns
  against copying a PROM to a node whose secondary-cache size or clock speed differs
  from the source node's.

## Boot-flash configuration block

The PROM image holds the configuration values in plain big-endian fields near the
start of the boot flash. Offsets below are payload offsets: the flash address
minus `0x1fc00000`. These values were read from the PROM 6.156 payload whose
SHA-256 is recorded in [ip27-prom-node-numbering.md](../../software/firmware/ip27/prom-node-numbering.md)
(the "IP27 CPU PROM, PROM 6.156" row). Only this image was read for this page.

| Payload offset | Width | Field | Value in PROM 6.156 | Grade |
|---|---|---|---|---|
| `0x64` | 32 bits | Processor mode word | `0x1211a785` | inferred |
| `0x70` | 64 bits | Processor clock, Hz | 180000000 | inferred |
| `0x78` | 64 bits | Hub clock, Hz | 90000000 | inferred |
| `0x80` | 64 bits | Real-time counter, Hz | 1250000 | inferred |
| `0x8c` | 32 bits | Flash read controller field | 8 | inferred |
| `0x90` | 32 bits | Machine type | 0 | inferred |
| `0x9c` | 32 bits | Flash write controller field | 1 | inferred |
| `0xa0` | 32 bits | Firmware version | 6 | inferred |
| `0xa4` | 32 bits | Firmware revision | 156 | inferred |

The PROM 6.11 payload (892,416 bytes, SHA-256 `14e0d0a77b92154e3b33573f30608f241ded249db6060fba9f97bfd00b2145b2`) gives the same values at the same offsets in direct big-endian reads, with firmware revision 11 at `0xa4`. Software expectation: read from the image, not from a running board. The 4 MiB board's encoded mode word comes from IRIX 6.5.7 configuration data, whose firmware is PROM 6.49, not from the release-identical PROM 6.11 source.

- **Inferred**: the clock, cache and machine-type fields agree with the 180 MHz,
  90 MHz Hub, 1 MB published configuration above. The real-time counter rate of
  1250000 Hz matches the rate the PROM uses for its microsecond timer.
- **Inferred**: the mode word's cache field is `1` for the 1 MB configuration. That
  reading ties the field to the cache size. The R10000 manual gives the encoding
  (see [Processor reset mode](#processor-reset-mode)) and confirms it.
- **Unknown**: the rest of the mode word for the 195 MHz, 4 MB configuration. Its
  cache field is three (see the same section); no other bit of that word is derived here.
- **Unknown**: the node count, processor population, assembly suffix and silicon
  stepping of any board. The configuration block does not carry them.

- **What the image's mode word does not establish** (software expectation; the fields are read from the distribution
  payloads, not from a running board). The mode word's cache field of one, with the clock and machine-type fields, matches
  the published 180 MHz, 90 MHz Hub, 1 MB Origin 2000 configuration, which establishes the image's active configuration.
  It does not establish that the PROM's executable code was built only for a 1 MB cache, it does not identify a
  node-board or processor-module part number, and it does not show that the image was read back from a physical board.
- A distribution payload and a configured, installed node PROM are different evidence objects: the update procedure keeps the
  configuration already stored in the node PROM unless the reconfiguration option is given ("Reflashing node PROMs" above), so the
  values a payload carries say what that image would configure, not what any installed board holds.

The block is the IRIX 6.5.7 `ip27config` structure at flash offset `0x60` (node-local `LBOOT + 0x60`, or
`NODE_RBOOT_BASE(n) + 0x60` for another node); OpenBSD's `struct ip27_config` is field-for-field the same with the
same magic (**established**, both public). Full layout, byte offsets in the flash image (payload offsets above are the
same numbers):

| Offset | Width | IRIX field | Meaning |
|---|---|---|---|
| `0x60` | 32 | `time_const` | time constant, build value `0xb` |
| `0x64` | 32 | `r10k_mode` | processor boot mode word, sent to the R10000 on the system bus at reset |
| `0x68` | 64 | `magic` | `0x6970_3237_636f_6e66`, the ASCII text "ip27conf" |
| `0x70` | 64 | `freq_cpu` | processor clock, Hz |
| `0x78` | 64 | `freq_hub` | Hub clock, Hz |
| `0x80` | 64 | `freq_rtc` | real-time counter, Hz; the source constant is 1250 kHz (800 ns cycle) |
| `0x88` | 32 | `ecc_enable` | ECC enable flag, build value 1 |
| `0x8c` | 32 | `fprom_cyc` | flash cycle-time control |
| `0x90` | 32 | `mach_type` | SN0 (0) or SN00 (1) |
| `0x94` | 32 | `check_sum_adj` | makes the block checksum zero again after the header overlay |
| `0x98` | 32 | `flash_count` | incremented on each PROM flash |
| `0x9c` | 32 | `fprom_wr` | flash write-time control |
| `0xa0` | 32 | `pvers_vers` | PROM version |
| `0xa4` | 32 | `pvers_rev` | PROM revision |
| `0xa8` | 32 | `config_type` | special configurations; bit 0 set means the 12-processor, 4-I/O configuration |

(**established** for the layout: IRIX source and OpenBSD; PROM 6.156 values are as in the table above.) The
rows at `0x60`, `0x68`, `0x88`, `0x94`, `0x98` and `0xa8` are not in the table above. `IP27CONFIG_SN00_ADDR` is
`IP27CONFIG_ADDR + 48`, i.e. the `mach_type` word.

**Build constants** (IRIX 6.5.7 `ip27config.h`, **established**): flash write-time build value 1 for SN0 and 4 for
SN00; flash cycle-time build value 8 for SN0 and 15 for SN00; machine types SN0 0 and SN00 1. The source's table of
build configurations pairs each of these with a processor mode word, a processor clock and a Hub clock. Two entries
have a 180 MHz processor and a 90 MHz Hub with a 1 MB secondary cache and the same mode word `0x1211_a785`: the SN00
entry (machine type 1, cycle 15, write 4, the Origin 200 configuration) and the SN0 entry (machine type 0, cycle 8,
write 1, the Origin 2000 configuration). The mode word is the sum of the IRIX `IP27C_R10000_*` fields: KSEG0CA 5 (bits 2:0), DEVNUM 0, CRPT 0, PER 0, PRM 3
(bits 8:7), SCD 3 (bits 12:9), SCBS 1 (bit 13), SCCE 0, ME 1 (bit 15), SCS 1 (bits 18:16, the 1 MB secondary-cache
size code), SCCD 2 (bits 21:19), SCCT 9 (bits 28:25), ODSC, ODSYS and CTM 0, which adds up to `0x1211_a785`
(**established**: arithmetic on the source's constants; the names are IRIX's, the Config encoding is the R10000
manual's, see the reset-mode section). The source's `SCD` mask macro is mistyped, which does not change the word.

## Processor reset mode

The processor takes its reset mode from the system data bus, not from the boot flash.
The stock PROM compares that mode with the flash mode word at offset `0x64` (see the
cold-start check below), so the two must agree for boot to continue.

- **Established** (*MIPS R10000 Microprocessor User's Manual*, version 2.0, printed
  pp. 160–165 and 256): the processor loads its reset mode from the system data bus
  during power-on or cold reset. The low 25 bits of that mode become CP0 Config bits
  24:0. A soft reset preserves the mode bits.
- **Established** (same pages): the primary-cache size fields of Config are hardwired.
  A mode word cannot change them. Bits 31:25 of the 32-bit word are not loaded into Config.
- **Established** (same manual, printed p. 165): Config bits 18:16 give the secondary-cache size, with value one for 1 MB and value three for 4 MB.
- **Established** (*Hardware Quick-reference Booklet (Origin and Onyx2 Series)*,
  HMQ-380-C, printed p. 93, midplane jumper settings): the node-board assemblies for
  midplane revision AB and earlier are a 1 MB assembly with a 180 MHz processor (HEMM) and a
  4 MB assembly with a 195 MHz processor (HTMM). The same page, and printed p. 94 for the
  Onyx2 deskside, also list 1 MB and 4 MB HIMM assemblies for later midplanes without
  giving a clock. The booklet does not document a 195 MHz board with 1 MB, or a 180 MHz board
  with 4 MB, but its HIMM clocks are not stated either. The scanned text of the page is
  garbled around the 180 MHz figure ("80 Mhz"), so that figure rests on the Diagnostic
  Roadmap above.

## Cold-start mode-word check

The stock PROM checks the flash mode word against the processor's Config register
early in the cold start. This is a software expectation. It was read from the PROM 6.11
image, SHA-256 `14e0d0a77b92154e3b33573f30608f241ded249db6060fba9f97bfd00b2145b2`, and
the verification pass re-decoded the same payload offsets, `0xc00` to `0xe3f`, in the
PROM 6.156 payload, where the code is the same: the mode-word loads at `0x10000064`, the
two Config compares, the `0xb4` stores, the machine-type word at `0x10000090` and the stores
to `0x01220050`, `0x01220080` and `0x01220008` all read as described below. The 6.11 image
was not available to re-check.
The reading comes from static decoding of those payload offsets. It shows
which accesses and comparisons the code makes. It does not show which branch a given
boot took, so the grades below are inferred.

- **Inferred**: on the cold-start path, before I2C initialisation, module discovery
  and console setup, each processor reads the mode word from flash offset `0x64`
  (node-local address `0x10000064`; reset-window alias `0x1fc00064`). It also records
  its progress in the Hub real-time compare register for its slice (`0x01000108 + 8 × slice`).
- **Inferred**: the processor writes the word into CP0 Config, reads Config back, and
  compares bits 15:0 with the word. It then rereads the flash word, reads Config again,
  and compares bits 24:16. Both halves must agree under mask `0x01ffffff`. Bits 31:25
  are not compared. The code writes the whole 32-bit flash word to CP0 Config with `mtc0`
  before reading Config back. Fields that Config hardwires, such as the primary-cache sizes,
  are not changed by the write, and the R10000 manual says bits 24:0 hold the loaded mode
  (printed pp. 164, 256). That is the likely reason only bits 24:0 are compared.
- **Inferred**: a mismatch in either half enters a failure path. That path writes `0xb4`
  to the slice's progress location, reads the machine-type word at `0x10000090`, and
  writes `0xb4` to an LED location chosen by that type: `0x01220050 + 8 × slice` for
  machine type zero, and `0x01220080 + 32 × slice` for any nonzero type in this image.
  It then calls the PROM's processor-stop routine.
- **Inferred**: a match in both halves continues to the first normal I2C access, a
  64-bit write at `0x01220008`. The check therefore gates everything after it. A
  mismatch is reported only through the LED value, because the console is not yet set up.
- **Observed on the emulator** (firmware boots of eight processors, one binary at a time, only the flash mode word differing at offset `0x65`; a model, not hardware): the word that agrees with the board's Config (`0x1211a785` under the 1 MiB selection) reaches the System Maintenance Menu, and the same image carrying `0x1213a785` writes `0xb4` on all eight processors and leaves the console empty. In a second pair, images provisioned for the 4 MiB board write `0xb4` the same way and changing that one word to `0x1211a785` stops it. So the word decides whether `0xb4` is written, in both directions. Agreement does not by itself give a boot: the corrected arm of the second pair stops within about eight seconds after writing `0x9a` (a processor disabled by configuration) without opening a console, for a cause not established, and the arm that reaches the menu reports one processor short. A numeric record taken under a 4 MiB selection read Config `0x6c13a785` on eight processors against flash word `0x1211a785`; the two differ only in the secondary-cache size field (mask `0x00070000`: 3 against 1), which agrees with the check above. Config's primary-cache fields read `0x6c000000` under mask `0xfc000000`.

## Sources

- SGI 108-0164-002, *Origin2000 and Onyx2 Diagnostic Roadmap*, printed E-2 and E-4, PDF pages 106 and 108.
- SGI 108-0170-001, *Origin200/2000 IP27 PROM Technical Reference Manual*, printed 4-34,
  PDF page 88.
- The PROM 6.156 payload, SHA-256 `c2c69bf33c375b43ec7ac511fab41ddf595be1b6838ae717e58a9a1273437fdd`,
  bytes `0x60` to `0xa7` read for the fields above. Only those bytes were read; no
  instruction was decoded.
- MIPS, *R10000 Microprocessor User's Manual*, version 2.0, 10 October 1996, printed
  pp. 160–165 and 256 (reset mode, Config fields), and printed p. 165 (secondary-cache
  size encoding).
- SGI, *Hardware Quick-reference Booklet (Origin and Onyx2 Series)*, HMQ-380-C, printed p. 93.
- The PROM 6.11 payload, SHA-256 `14e0d0a77b92154e3b33573f30608f241ded249db6060fba9f97bfd00b2145b2`,
  payload offsets `0xc00` to `0xe3f`, statically decoded for the cold-start check. No guest was run.
