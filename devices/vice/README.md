# VICE

Mode: **spec-backed** (see [references/documents/specs.md](../../references/documents/specs.md)).

O2 video and image compression engine; presence only. Spec: VICE Design Specification, 099-0123-003. Builds: IP32.

Status: coverage notes, not register entries: the kernel's presence probe, the identification values, the error path and the user library are graded in [devices/vice/coverage.md](coverage.md). Census config: [`tools/configs/vice.json`](../../tools/configs/vice.json); results land in `census/`.

Also known as: the O2 imaging and compression engine (ICE in the product literature), the MVP unit (`hinv` prints `Video: MVP unit`), and `Vice: DX` or `Vice: TRE` by revision (revision 2 and 3). The full register map, the DMA and translation rules and the design specification's readings are in the crime repository's [VICE pages](https://github.com/jamesbraid/crime/tree/main/devices/vice), which own the deep behaviour; this repository holds the IRIX probe and user-library readings.

Entries below carry a label (established, inferred, unknown) and a derivation, per AGENTS.md.

## Behaviour summary

Short answers; the long account with page citations is the crime repository's [VICE page](https://github.com/jamesbraid/crime/blob/main/devices/vice/vice.md) and its [reset, errors, ordering and wiring section](https://github.com/jamesbraid/crime/blob/main/devices/vice/README.md#reset-errors-ordering-and-wiring). Source key: [vice] is the VICE Design Specification 099-0123-003, 17 April 1997 (PDF page numbers).

- **Register map.** The chip window is `0x17000000` to `0x1700ffff`: ordinary registers in the low page, MSP and BSP instruction RAM at `+0x2000` and `+0x4000`, BSP table memory at `+0x5000`, BSP buffers at `+0x7000`, data RAM banks at `+0x8000`, DMA descriptor sets from `+0x1000`, kernel registers at `+0xe000` and the 64-entry translation buffer at `+0xf000` (established, [vice] PDF 22 to 25, table 2). The register list is the crime repository's [registers.md](https://github.com/jamesbraid/crime/blob/main/devices/vice/registers.md). The generated [registers.md](registers.md) here is a stub from the shipped-code census, with no rows and no reset values; it does not contradict the crime page, it just predates it.
- **Reset values.** `VICE_ID` resets to `0xe1`; most control, cause, mask and mailbox registers reset to 0; both DMA channels' control and status reset to `0x10` (established, [vice] PDF 40 and 41, table 6, a design table for revision C). The descriptor registers have no listed reset: unknown; would be settled by a register dump of a freshly reset chip on hardware.
- **Bring-up.** The kernel probe stores 4 to the interrupt enable at `+0xe010` (low word at `+0xe014`), writes the software interrupt register at `+0x1b8`, checks CRIME interrupt status bit 31, then acknowledges `+0x160` into the reset register at `+0xe008` and records an inventory entry (software expectation; the offsets and bit positions agree with [vice] Table 12, so they are established as register facts). The probe is covered in [the kernel's presence probe](coverage.md#the-kernels-presence-probe-software-expectation). Microcode loading and processor start order are unknown here; would be settled by reading the converter plugins' load routines (see [still open](coverage.md#still-open)). The specification's restart order for the BSP is in the crime page.
- **Interrupts.** One active-low pin, `ViceInt_n`, into CRIME interrupt status bit 31. Causes latch regardless of the mask; the mask gates the pin only (established, [vice] PDF 22 to 25, 45 and the CRIME 1.5 specification). The probe leaves cause 2 (MSP software interrupt) enabled after boot, and which later software changes it is unknown ([still open](coverage.md#still-open)).
- **DMA and descriptors.** Two DMA channels, each with four descriptor sets of eight 16-bit registers at a `0x40` stride from `+0x1000` and `+0x1100`; a 64-entry buffer maps a 4 MB virtual space onto 64 KB pages, 32-bit entries with valid, writable and a 16-bit page number; a linear and a tile address space (established, [vice] PDF 33 to 43 and 64 to 72). Layouts are in the crime page's address map and DMA channel sections.
- **Byte order.** Big-endian only (established, [vice] PDF 133); IRIX reaches the 64-bit slots as 32-bit words at slot `+4` ([the window and access convention](coverage.md#where-it-sits-the-specification-agreeing-with-the-kernel)).
- **Error behaviour.** An MSP exception halts the MSP, is imprecise, and posts one of seven causes; a DMA translation miss, a write to a read-only page or an address beyond 4 MB halts the DMA engine and sets the channel's error cause; CRIME's CPU error status carries a VICE group, and the 6.5.30 IP32 `vice_err` routine only returns 0 ([error reporting](coverage.md#error-reporting-software-expectation); specification parts established, [vice] PDF 27 to 30 and 45).
- **Timing and ordering.** One 66 MHz clock (the AC table gives 60 MHz as the characterised maximum, an open conflict in the crime page); block resets need 16 clocks held; the PLL takes 100 ms to settle after the reset pin (established, [vice] sections 2.3.1 to 2.3.3).
- **Revisions.** Identification register bits 3:0: 1 is revision A, 2 is B ("DX"), 3 is C ("TRE"); the specification describes C; the shipped microcode differs between DX and TRE for JPEG, MPEG and resize. In published `hinv` dumps TRE and DX both occur (established, [vice] PDF 44, 133; [identification](coverage.md#identification-specification-with-software-expectation-for-the-library)). Which revision fixed the odd-line 4:2:0 split restriction is unknown; would be settled by the specification's revision history (PDF 245), absent from the copy held.
- **Software expectations.** IRIX kernel probe, `libvice.so` open, version check (upper half of the driver version must be `0x6b7a`), a `0x14000`-byte mapping, translation buffer and microcode loading by name only: [what the user library tells us](coverage.md#what-the-user-library-tells-us-software-expectation-unless-marked) (read from disassembly, so software expectation for what the driver does and established only as to the code read).
- **Pixel formats and arithmetic.** The DMA engine splits 4:2:2 YCrCb into luma and chroma blocks with optional 4:2:0 decimation; a half-pixel mode is marked not implemented (established, [vice] PDF 19, 20, 33 and 69). The vector unit computes on binary fixed-point 16-bit elements with the instruction set of [vice] section 4.6 (PDF 143 to 171); rounding and saturation details of each instruction are in that section and not summarised here.
- **Algorithms.** The specification holds the instruction sets: the scalar unit is a subset of the MIPS 1 integer instructions with the supported and unsupported lists in section 4.5.2 and 4.5.3 (PDF 122 to 124), the vector unit's instruction set is section 4.6.5 (PDF 144 to 165), the bitstream processor's programming model, VLC decode and encode table structures are section 4.7 (PDF 172 to 196), and the baseline JPEG decode and encode, MPEG-2 decode and H.261 data flows are chapter 6 (PDF 199 to 205), all read from the contents list and sampled pages (established as what the specification says exists). The instruction encodings the specification defers to its appendix (printed pages 250 to 391) are not in the held copy, which jumps from page 249 to printed page 392. Unknown: what the shipped microcode computes beyond those data flows, and the encodings; settled by disassembling the shipped microcode or by a copy of the specification with the missing appendix.
- **Errata.** None held. Unknown: whether IRIX works around a silicon bug in revision B or C; would be settled by reading the VICE driver in the IRIX kernel against the unit's revision (the driver object is not in the held set).
- **Board wiring.** The chip sits on the CPU bus beside CRIME; CRIME decodes the `0x17000000` window and takes the interrupt on input 31; two address pins pick one of four 1 MB blocks, the O2 uses the first (established, [vice] PDF 22 to 25; the O2 choice is inferred from the CRIME decode).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Behaviour summary](#behaviour-summary) |
| reset values | [Behaviour summary](#behaviour-summary) |
| bring-up sequence | [Kernel presence probe](coverage.md#the-kernels-presence-probe-software-expectation) and [behaviour summary](#behaviour-summary) |
| interrupts | [Behaviour summary](#behaviour-summary) |
| DMA and descriptor formats | [Behaviour summary](#behaviour-summary) |
| byte order | [Behaviour summary](#behaviour-summary) |
| error behaviour | [Error reporting](coverage.md#error-reporting-software-expectation) |
| timing and ordering | [Behaviour summary](#behaviour-summary) |
| revision differences | [Identification](coverage.md#identification-specification-with-software-expectation-for-the-library) |
| software expectations | [What the user library tells us](coverage.md#what-the-user-library-tells-us-software-expectation-unless-marked) |
| pixel formats and arithmetic | [Behaviour summary](#behaviour-summary): DMA formats and the vector unit's fixed-point arithmetic (specification section 4.6) |
| algorithms | Unknown: the instruction encodings and the shipped microcode's algorithms (the specification's instruction sets and codec data flows are listed in the [behaviour summary](#behaviour-summary)); settled by the specification's appendix (printed pages 250 to 391, absent from the held copy) or by disassembling the shipped microcode |
| errata and driver workarounds | Unknown: whether IRIX works around a silicon bug in revision B or C; would be settled by reading the VICE driver in the IRIX kernel against the unit's revision |
| board wiring | [Behaviour summary](#behaviour-summary) |

Checklist: complete
