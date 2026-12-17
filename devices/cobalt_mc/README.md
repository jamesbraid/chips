# Cobalt memory controller

Also known as: the Visual Workstation 320 and 540 memory controller, the Cobalt memory block (physical `0xc6000000`), ECC and bank registers of the Cobalt system ASIC.

Mode: **no-spec**. The memory controller of the Visual Workstation 320 and 540 system ASIC ([cobalt](../cobalt/README.md)).
No Linux code touches it; the shipped NT HAL touches the ECC control and the error registers, and the PROM self-test and
main module touch the rest. Registers: [registers.md](registers.md). Everything here is read from those binaries, so
meanings are **inferred** from use unless a register is only a value the code compares; no specification is held. A fact read only from the shipped binaries is a **software expectation**, not a measurement of the chip. Bank offsets and codes are what the binaries use (software expectation); in [registers.md](registers.md) they are graded *inferred* because the register's meaning, not the offset, is taken from use.

What the shipped code does, and where the full readings live:

- ECC control, error status, error address and syndrome: [nt-hal.md](../../software/visws/nt-hal.md#cobalt-registers-the-hal-programs).
- Bank registers, the delay counter pair, the "DIMM Speed Check" read at `+0x48` and the bank probe:
  [boot-path.md](../../software/visws/boot-path.md#memory-controller-and-graphics-memory),
  [prom-console-path.md](../../software/visws/prom-console-path.md#ram-probe).
- The bank registers start at `+0x48` on Cobalt revisions `0xa0` and `0xa8` and at `+0x50` on every other; the `+0x48` word
  on the other revisions is a separate register whose bit 16 must read 1.

Unknown: every reset value (the PROM writes before it reads), the meaning of the bank register bits beyond the stored codes
3, 2 and 0, what the error status source names AS, LI and RE stand for, the delay period and counter rates, and the block's extent past
one page. Routes: the Cobalt specification, or a read of a real machine's registers before any software has written them.

Addresses: the highest register used is bank 15 at `+0xc8` (`+0xc0` on the Cobalt Lite revisions, codes `0xa0` and `0xa8`). On revisions `0xa0` and `0xa8` the
PROM self-test writes bank register 0 at `+0x48` (self-test offsets `0x4256` and `0x4298`), the address that is the speed-check
register on every other revision.

## Reset values

Unknown: every reset value. The PROM and the HAL write each register before reading it; neither relies on a value read before its first write. Would be settled by the Cobalt specification (not held) or a read of a real machine's registers before any software has written them. A read of `+0x48` or `+0x50` after firmware start-up is not a reset value.

## Bring-up sequence

Software expectation (PROM 1.0002 to 1.1005 and `halborg.dll` 1.3): the main module clears ECC enable by read-modify-write before it sizes memory; the self-test probes each 128 MiB bank slot with write and read-back patterns, polling the delay counter between probe writes, and stores a code in the slot's bank register (3 a full module, 2 aliasing or partial, 0 empty); the HAL later clears the ECC control and sets bit 0 together with bit 0 of the CPU block's control register. Readings: [boot-path.md](../../software/visws/boot-path.md#memory-controller-and-graphics-memory), [prom-console-path.md](../../software/visws/prom-console-path.md#ram-probe).

## Interrupts

Software expectation (`halborg.dll` 1.3): memory errors interrupt through Cobalt interrupt controller entries `0x1a` and `0x1b` (vectors `0xf1` and `0xf2`), enabled only on boards that are not Cobalt Lite (revisions `0xa0` and `0xa8`). The Lite boards use entry `0x1b` for the clock instead, which cannot clash because the memory-error entries are never enabled there; non-Lite boards use `0x1c` for the clock and `0x1d` for the NMI. The block has no interrupt output of its own beyond those lines, which the [Cobalt interrupt controller](../cobalt/README.md#interrupt-controller-the-cobalt-apic) delivers; which condition raises which of the two is unknown, would be settled by the Cobalt specification.

## DMA and descriptor formats

Not applicable: the block is a register page of the memory controller; it has no descriptors or bus-master programming. The rendering engine's command and video DMA that use this memory are described with [the graphics engine](../cobalt-graphics/graphics-engine.md) (moved to the cobalt repository).

## Byte order

Software expectation: every access seen is a 32-bit load or store, in the little-endian x86 order; no narrower access to this block is seen. The bank registers' 8-byte stride leaves the upper word of each unused.

## Error behaviour

Software expectation (`halborg.dll` 1.3, `HalpMemErrorHandler`, read from a listing of the shipped image): the handler reads error status `+0x18`, error address `+0x28` and syndrome `+0x30`. The error is non-fatal when status bit 16 is set, or when bit 16 or 17 is set and the syndrome is zero. A non-fatal error with a nonzero syndrome goes to `HalpCorrectSoftEccError`, which logs and does not rewrite memory (it forms a quadword offset 0, 8, `0x10` or `0x18` from which syndrome byte is nonzero); the status is cleared by writing zero. Any other error is fatal: the handler builds a message, turns ECC off and bug-checks. The message is chosen from the status bits (inferred meanings from the text; the positions are exact):

| status bits | message |
|---|---|
| bit 18 | prefix "MULTIPLE MEMORY ERRORS: " in place of "MEMORY ERROR: " |
| any of bits 23:21 | "Invalid Address" with the access named by the bit: 21 read, 22 write, 23 read-modify-write |
| else bit 17 | "Hard ECC error", with the access named by bit 19 (read) or bit 20 (read-modify-write) |
| else bit 16 | "Soft ECC error" with the syndrome; never reached on the fatal path, because bit 16 set is non-fatal |
| none of these | a line printing the raw status, address and syndrome |

The message also names a source from bits 14, 13, 11 and 10: "CPU", "AS", "LI" and, with the low 10 bits, "RE(n)". What AS, LI and RE stand for is unknown; the Cobalt specification would settle it. The address printed is the error address. Cobalt Lite revisions (`0xa0`, `0xa8`) have no ECC and no error reporting. Detail: [nt-hal.md](../../software/visws/nt-hal.md#cobalt-registers-the-hal-programs).

## Timing and ordering

Software expectation: ECC is disabled while memory is sized and enabled after; the PROM polls the delay counter (`+0x10`) until it is at or below half the delay period (`+0x08`), then at or above it, between probe writes (signed compares). The counter's direction and rate are unknown; would be settled by two reads of `+0x10` a known time apart on a real machine.

## Revision differences

Software expectation (PROM self-test, `halborg.dll`): on Cobalt revisions `0xa0` and `0xa8` the bank registers start at `+0x48`, and on every other revision at `+0x50`, with `+0x48` a separate register whose bit 16 must read 1 (the DIMM speed check); the Lite revisions have no ECC or error reporting. Revision register values are in [the Cobalt page](../cobalt/README.md#reset-values-extents-and-widths-what-the-shipped-code-settles).

## Software expectations

IRIX does not run on this machine, and no Linux code touches the block. The shipped NT HAL touches the ECC control and the three error registers; the PROM self-test and main module touch the rest. See the readings listed above and [registers.md](registers.md).

## Algorithms

Unknown: the ECC code itself, how the check bits are generated and how a syndrome maps to a bit or symbol. Software only computes a quadword offset from the nonzero syndrome byte, in code that performs no write-back. Would be settled by the Cobalt specification, or by writing known single-bit patterns to memory with ECC on and reading the syndrome.

## Errata and driver workarounds

No erratum is published. Software workarounds: the HAL skips the cache-operation registers (request `+0x40`, start address `+0x48`, busy `+0x50`, in the [CPU block](../cobalt/README.md#reset-values-extents-and-widths-what-the-shipped-code-settles), not this one) on revisions `0xa0` and `0xa8`; the self-test's DIMM speed check always fails on those revisions because `+0x48` is bank register 0 there; the HAL's NMI handler always reads entry `0x1d` even where the Lite NMI uses entry `0x1c` (see [nt-hal.md](../../software/visws/nt-hal.md#cobalt-registers-the-hal-programs)).

## Board wiring

Banks of six DIMMs, two on the 320 and four on the 540: published (Owner's Guides 007-3701-001 p. 24 and 007-3882-001 p. 28; [boards](../../platforms/visws/boards-320-540.md)). 100 MHz non-interleaved SDRAM, 256 bits wide (the ECC bits are extra: the HAL's ECC control is established, the width of the check field is not): a trade article of 15 February 1999 ([documents](../../platforms/visws/documents.md)). The 1 GB and 2 GB maxima and the first bank always populated: inferred from Usenet posts of 1999 ([sources](../../references/visws-sources.md#posts-and-documents); [Cobalt page](../cobalt/README.md#memory-controller-unit-cobalt_mc)). Unknown: bank decode and interleave beyond the bank registers' codes; would be settled by the Cobalt specification.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | Not applicable: a register page of a memory controller with no descriptors; the rendering engine's DMA is on [the graphics engine page](../cobalt-graphics/graphics-engine.md) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: the memory controller does not interpret pixels; the frame buffer is plain memory (top 8 MB) described on [the platform page](../../platforms/visws/README.md) |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete
