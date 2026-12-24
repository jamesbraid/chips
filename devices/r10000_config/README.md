# R10000 family CP0 Config register and the reset mode bits

This page covers CP0 register 16 (Config) of the R10000 family and the mode bits that a power-on or cold reset loads into it: cache algorithm for kseg0, device number, coherence and request limits, clock dividers, secondary-cache size and block size, correction mode and byte order. The field masks are in [registers.toml](registers.toml), generated to [registers.md](registers.md). The secondary-cache size and block fields are also described on [the identity page](../r10000_identity/README.md#secondary-cache-fields-in-config). What is unknown for the R14000 is on [the R14000 page](../r14000/README.md#config-register).

Also searched as: Config register, CP0 register 16, mode bits, boot mode bits, mode word, SysAD mode bits, Kseg0CA, K0, kseg0 cache algorithm, CCA, DevNum, CohPrcReqTar, PrcElmReq, PrcReqMax, SysClkDiv, SCClkDiv, SCSize, SCBlkSize, SCCorEn, MemEnd, big-endian bit, DSD, delay speculative dirty, ip27config mode word.

## Sources and grades

- MIPS, *R10000 Microprocessor User's Manual*, version 2.0, printed pages 160-166 (reset and mode bits), 256 (Config) and 336 (Cold Reset exception). Established for the R10000.
- NEC, *VR10000 Series 64-/32-bit Microprocessor User's Manual*, fourth edition, U10278EJ4V0UM00, printed pages 180-182 and 230, for the R12000 column. Established for the R12000.
- IRIX 6.5.7 source: the Config field names and masks, the cache-algorithm values the kernel writes. Established about the hardware.
- Shipped IP27 PROM 6.156 and IP35 PROM 6.210: what they compare against Config. Established.

No R14000 or R16000 manual is held, so each item is inferred for those parts.

## Field map

| Field | Bits | Meaning | Reset |
| --- | --- | --- | --- |
| K0 | 2:0 | kseg0 cache algorithm | from SysAD[2:0] |
| DN | 4:3 | device number (0-3) | from SysAD[4:3] |
| CT | 5 | target of coherent requests: 0 external agent only, 1 broadcast | from SysAD[5] |
| PE | 6 | processor eliminate requests: 0 disable, 1 enable | from SysAD[6] |
| PM | 8:7 | outstanding processor requests, 0 to 3 meaning 1 to 4 | from SysAD[8:7] |
| EC | 12:9 | SysClkDiv: PClk to SysClk ratio | from SysAD[12:9] |
| SB | 13 | secondary block size: 0 is 16 words, 1 is 32 words | from SysAD[13] |
| SK | 14 | SCCorEn: 0 retry through the corrector, 1 always through it | from SysAD[14] |
| BE | 15 | MemEnd: 0 little-endian, 1 big-endian | from SysAD[15] |
| SS | 18:16 | secondary-cache size: 0 is 512 KiB, 1 is 1 MiB, 2 is 2 MiB, 3 is 4 MiB, 4 is 8 MiB, 5 is 16 MiB; 6 and 7 reserved | from SysAD[18:16] |
| SC | 21:19 | SCClkDiv: on the R10000, 1 to 5 mean divide by 1, 1.5, 2, 2.5, 3; on the R12000, 2 to 5 mean divide by 1.5, 2, 2.5, 3 and 7 is divide by 4 (testing); 0 and 6 are reserved, and 1 is reserved on the R12000 | from SysAD[21:19] |
| DSD | 24 | R12000 only: delay speculative dirty, read-only, settable only at boot; reserved and zero on the R10000; R14000 and R16000 unknown | from SysAD[24] |
| (reserved) | 25, 23:22 | read zero | 0 |
| DC | 28:26 | primary data cache size, hardwired 011 (32 KiB) | hardwired |
| IC | 31:29 | primary instruction cache size, hardwired 011 (32 KiB) | hardwired |

Established for the R10000 (R10000 manual pp. 164-166 and 256; the VR10000 manual's field table, printed p. 230, gives the same fields for the R10000 and R12000 columns). The DSD row follows NEC UM4 (printed pp. 182 and 230, Table B-3 on p. 347). With DSD set, the R12000 delays setting a secondary-cache block dirty until the store is the oldest in the active list; Status bit 24 turns the same mode on for kernel code (NEC UM4 p. 182, footnote, and Appendix B.2; [CP0 page](../r10000_cp0/README.md)). Mode-bit values the manual defines but Config does not hold (SysAD[28:25] SCClkTap, bit 30 ODrainSys, bit 31 cache test mode) are not visible in Config.

## Clock-divisor codes

Established (R10000 manual Table 8-1, p. 165; NEC UM4 Table 8-1, pp. 181-182, whose footnote makes EC code 12 R12000A only; NEC UM4 Tables B-1, B-2 and C-1, pp. 346 and 357).

| Code | R10000 EC (SysClkDiv) | R12000 EC | R12000A EC | R10000 SC (SCClkDiv) | R12000 SC |
| ---: | --- | --- | --- | --- | --- |
| 1 | 1 | reserved | reserved | 1 | reserved |
| 2 | 1.5 | reserved | reserved | 1.5 | 1.5 |
| 3 | 2 | 2 | 2 | 2 | 2 |
| 4 | 2.5 | 2.5 | 2.5 | 2.5 | 2.5 |
| 5 | 3 | 3 | 3 | 3 | 3 |
| 6 | 3.5 | 3.5 | 3.5 | reserved | reserved |
| 7 | 4 | 4 | 4 | reserved | 4 (testing) |
| 8 to 11 (0x8 to 0xb) | reserved | 4.5, 5, 5.5, 6 | 4.5, 5, 5.5, 6 | n/a | n/a |
| 12 (0xc) | reserved | reserved | 7 | n/a | n/a |

Code 0 is reserved in both fields and codes 13 to 15 in EC. Before the mode load EC defaults to divide by 1 and SC to divide by 3. R14000 and R16000: unknown, no manual held.

## Reset and the mode bits

- **Load.** During a power-on or cold reset the external agent drives the mode word on SysAD[63:0], waits at least two SysClk cycles and asserts SysGnt* for at least one cycle. SysAD[24:0] are written into Config[24:0]. Before the load SysClkDiv defaults to divide-by-1 and SCClkDiv to divide-by-3. The reset sequence then needs three at-least-100 ms clock restabilisation periods (after the mode load, after SysRespVal*, and before SysReset* is negated). Established (R10000 manual pp. 160-164).
- **Reset value.** The Cold Reset exception text says Config is initialised with the boot mode bits. DC and IC read the hardwired 011, and the reserved bits read zero. Established (pp. 256 and 336). So the reset value is whatever the board drives: the page cannot give one number, and no board's strap network is documented (see [Board wiring](#where-the-mode-word-comes-from-by-board)).
- **Soft reset.** The mode bits are not reloaded and Config is kept (CP0 registers are preserved). Established (p. 163). A cold reset is needed to change them.
- **Initial state of other registers.** After a cold reset every register not in the exception's list is undefined and software must write each general register before reading it (pp. 160 and 336).
- **Write rule.** The manual names bit 24 (R12000) as read-only (NEC UM4 p. 182, footnote) and the cache size fields as hardwired (NEC UM4 p. 230, Table 11-15). No full write mask for the other fields is given, so which bits software may change after reset is **unknown** for every family member. The manual's Config section (14.14) was re-read for this and gives only the field table with the two hardwired fields and the statement that bits 24:0 come from the mode bits at reset. The only field any shipped or public software is seen to write is K0: the IRIX source, the O2 PROM and Linux all rewrite it, so K0 is writable in practice (established). A mtc0 write test of each field on a part, reading it back after a cold reset, would settle it.

## Bring-up

- **PROM sequence.** The IP27 and IP35 PROMs read the flash mode word, write it to Config, read Config back and compare bits 15:0 and then 24:16; any difference stores progress code `0xb4` and tries to disable the processor ([reset mode bits](../../platforms/ip35/reset-mode-bits.md)). Established from the shipped PROM code.
- **Kernel.** IRIX 6.5.7 names the same fields (IC, DC, SC, SS, BE, SK, SB, EC, PM, PE, CT, DN, K0) and uses K0 values 3 (cacheable noncoherent), 4 (coherent exclusive) and 5 (coherent exclusive on write), with 2 (uncached) substituted when its kernel is built to run uncached and 7 for uncached accelerated. The numbering matches the manual. Established.

## Cache algorithm values (K0, EntryLo C, xkphys VA[61:59])

| Value | Algorithm |
| ---: | --- |
| 2 | uncached |
| 3 | cacheable noncoherent |
| 4 | cacheable coherent exclusive |
| 5 | cacheable coherent exclusive on write |
| 7 | uncached accelerated |
| 0, 1, 6 | reserved |

Established (R10000 manual pp. 53 and 164). What each algorithm issues on the system interface is on [the cache page](../r10000_cache/README.md#coherent-cache-contract-cca-3-and-cca-5).

## Byte order

MemEnd (bit 15) selects big-endian or little-endian for memory and device byte lanes. Established for the R10000 and R12000 (p. 165, p. 256). All the shipped SGI mode words found set bit 15; what sets it per board is in [reset mode bits](../../platforms/ip35/reset-mode-bits.md) and the byte-order pages for [the O2](../../platforms/ip32/reset-byte-order.md) and [the Octane](../../platforms/ip30/reset-byte-order.md). The narrow-store lanes for the R14000 are on [the R14000 page](../r14000/README.md#uncached-narrow-stores-big-endian).

## Where the mode word comes from by board

| Board | Where | Rating |
| --- | --- | --- |
| Origin 200 and 2000 node (IP27) | the word at offset `0x64` of the node boot flash's configuration block; PROM 6.11 and 6.156 both carry `0x1211a785` (180 MHz processor, 90 MHz Hub, 1 MiB; bits 18:16 are 1) | established for the image contents (shipped firmware); that the hardware replays it onto SysAD is inferred |
| Origin 2000 195 MHz, 4 MiB | `0x1213a785` (bits 18:16 are 3), the encoding from IRIX 6.5.7 configuration data and the SGI service procedure | inferred (decoded from the IRIX data) |
| Origin 300, Onyx 300, Fuel, Tezro (IP35) | the flash word, and the 500 and 600 MHz rows in [the R14000 page](../r14000/README.md#config-words-at-500-and-600-mhz-in-the-ip35-prom) | inferred |
| O2 | board strap or module word | see the byte-order pages above; the O2 secondary block-size strap is unknown |
| Octane, Octane2 | module word, source unknown; the 4.17 PROM writes Config only to change K0 (and once the whole value 3), never to load a mode word | no measured mode word is held. A word an emulator machine description uses for the Octane2 (`0x001aa683`) is a compatibility choice, not a measurement, and is not evidence for the board. Unknown, settled by a raw Config read at reset before the PROM writes it, or a processor-module schematic ([Octane byte order](../../platforms/ip30/reset-byte-order.md)) |

The IP27 flash holds the mode word inside an 80-byte configuration record laid over bytes `0x60` to `0xaf` (clocks, machine type, flash controller fields, firmware version). SGI's update procedure normally preserves the stored configuration and its reconfigure option sets CPU clock, Hub clock, machine type and cache capacity; all node boards in one Origin 2000 must match in speed (SGI diagnostic roadmap 108-0164-002, printed E-2, PDF page 106, and E-4, PDF page 108; E-3 holds only the jumper figures), and a node-to-node PROM copy needs equal clocks and equal secondary-cache capacities (IP27 PROM reference 108-0170-001, p. 4-34).

## Revision differences

- R10000 and R12000: the same fields; bit 24 is reserved on the R10000 and DSD on the R12000. Established.
- R14000: whether bit 24 is DSD, the write mask and the soft-reset behaviour are unknown (no R14000 manual is in the Library, searched by title on 2026-12-17; the nearest source is the R12000 text above, so DSD on the R14000 is inferred at best) ([R14000 unknowns](../r14000/README.md#unknown-and-what-would-settle-it)).
- R16000: no manual held; the layout is assumed unchanged, inferred.

## Unknown, and what would settle it

- Which Config bits software can write after reset (every part): a write-and-readback test on a part after a cold reset.
- Whether the R14000 and R16000 keep the R12000 DSD bit: an R14000 or R16000 manual, or a boot-mode test.
- Whether R12000 or R14000 errata change the Config fields or the SCClkTap text: an R12000 or R14000 errata sheet (none held).
- How the hardware gets the IP27 or IP35 flash word onto SysAD at reset and whether a board strap can override it: a board schematic, or a bus capture at reset.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Field map](#field-map), [registers.md](registers.md) |
| reset values | [Reset and the mode bits](#reset-and-the-mode-bits) |
| bring-up sequence | [Bring-up](#bring-up) |
| interrupts | Not applicable: Config raises no interrupt; its SCCorEn field only selects the error-correction method |
| DMA and descriptor formats | Not applicable: Config is a coprocessor register; the coherence settings it carries (K0, CohPrcReqTar, PrcElmReq, PrcReqMax) are on the cache page |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Reset input SCCorEn](../r10000_secondary_cache_ecc/README.md#reset-input-sccoren) |
| timing and ordering | [Reset and the mode bits](#reset-and-the-mode-bits) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Bring-up](#bring-up) |
| pixel formats and arithmetic | Not applicable: Config holds no pixel or numeric data |
| algorithms | Not applicable: Config computes nothing; it is a field register |
| errata and driver workarounds | Unknown: the manual's only inline erratum near these fields revises the SCClkTap description (SysAD[28:25], not held in Config), and no driver workaround beyond the `0xb4` compare is recorded; would be settled by an R12000 or R14000 errata sheet, which would show whether they change the Config fields or the SCClkTap text (none held: a Library search for both found only the R10000 errata and manual errata) |
| board wiring | [Where the mode word comes from by board](#where-the-mode-word-comes-from-by-board) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 4 gaps fixed, 4 hardware-only, 3 model approximations listed below. Partial: whether PROM 6.11 carries the `0x1211a785` word, only PROM 6.156 was checked.

- Config writes: the model keeps every Config bit above K0 on a write (`target/mips/cpu-defs.c.inc`, preserve mask `0xFFFFFFF8`), where this page calls the writable set unknown. Partial: which bits software can write after reset.
- Reset word: the R10000 model default is K0 3, SC and EC both divide by 2, SS 1 MiB, SB 128-byte, a fallback and no machine's measured word, where this page gives no reset value.
- R16000: the model requires SS 3 to 5, SB 1 and 128-byte lines (`target/mips/r10k_cpu.c`), where this page only infers the R16000 field layout. Partial: the R16000 mode-word encoding, no R16000 manual held.
