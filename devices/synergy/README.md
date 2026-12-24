# Synergy (Itanium processor-bus ASIC, SN1 IA-64 node)

Also called: the processor bridge logic or bridge ASIC (SGI's patents), the "synergy bridge chip" (Bedrock patent), the
Itanium bus bridge; the SN1 IA-64 node's front-side-bus controller with a 64 MB L4 (bridge cache). Its Linux register prefix is `SYN`.

The L4 size is established with two sources from the same vendor tree: the kernel's cache flush routine models
64 MB in 8 ways of 512-byte blocks, and the simulator launch script in the fake PROM directory (`runsim`) sets the Synergy
cache type to `syn_cac_64m_8w` (64 MB, 8 ways; the script has no block size) and turns the L4 uncached-snoop option off.
Whether silicon matched is unknown; a Synergy
specification would settle it.

Mode: **no-spec**. No Synergy specification is held. Register facts are from SGI's own Linux platform code for the SN1 IA-64
node; the chip's structure comes from SGI patents that describe the bridge logic (cited where used). Offsets and access sequences are `established` as software expectations and meanings are graded where each is
stated. The chip's role, placement and the platform around it are in
[platforms/sn1-ia64/synergy.md](../../platforms/sn1-ia64/synergy.md); the register table is
[registers.md](registers.md), generated from `registers.toml`.

## What is known in one place

- One Synergy per Itanium front-side bus, two per node, each between one Bedrock processor interface and two Itanium slots.
- Reached at physical `0xe0000000000` plus the offset by a processor on its bus (one 64-bit store), and from any node through
  the Bedrock's hub special space at the remote register window plus `0x04000000` or `0x05000000` (a write is four 64-bit
  stores at offset times four, the value shifted right by 48, 32, 16 and 0; the chip is inferred to take the low 16 bits of each, see
  [Timing and ordering](#timing-and-ordering); a read is one load at the plain offset).
- Registers the software touches: eight interrupt vector masks (A and B per 64 vectors), `FSB_CONFIG` (`0x450`), a cache-way
  disable mask for its L4 (`0xae0`), two registers polled as a PIO write barrier (`0x330`, `0x338`), and four performance
  registers (the FSB 0 control and counter pairs; the FSB 1 set is defined but the kernel does not use it).
- Nothing is known of resets or of any register outside those 20 offsets. The questions page lists the routes tried.

## Bring-up

The only bring-up code held is SGI's simulator fake PROM. Per Synergy it writes all ones to the eight vector-mask
registers, then `FSB_CONFIG` with `(nasid << 16) | (synergy << 9)`; the order and where this sits among the other node
setup is in [fake-prom.md](../../software/firmware/sn1-ia64/fake-prom.md#what-it-initialises-in-order) (established; the fake PROM is not silicon firmware). The kernel then enables a vector for a processor by setting its bit in
the A (slot 0) or B (slot 1) mask register and clearing it in the other, as
[synergy.md](../../platforms/sn1-ia64/synergy.md#register-offsets-the-kernel-and-the-fake-prom-use) describes. What a real
PROM did, and whether the L4 needed initialising first, is unknown.

## Interrupts

Synergy delivers Bedrock interrupts to the Itanium slots. Software enables vector `v` for slot 0 or slot 1 through the
vector-mask pairs, with vector `irq = Bedrock pending bit + 64`; the clamped top vector is 182. Vectors 65 and 182 stand
for groups of pending bits. The grades, the two kernel numbering disagreements and the handlers are in
[synergy.md](../../platforms/sn1-ia64/synergy.md#register-offsets-the-kernel-and-the-fake-prom-use) and its 2.4-series
table. The patent describing the bridge logic says the Bedrock local block keeps 128 single-bit interrupt-pending flops,
encodes the highest priority level, and the bridge's processor interface issues one interrupt transaction on the bus at
that level, with a per-processor ID register; it signals completion before the next. The patent calls the part bridge logic
and names Synergy only in passing, so this is inferred for Synergy
(US 6,751,705 B1, "Cache line converter", Solomon et al., filed 2000-08-25, description of the local block and interrupt
requests). Priority and slot selection when both slots are enabled for one vector are unknown; a Synergy specification
would settle them.

## Byte order

The same patent says the bridge logic can swap all bytes of cached transfers by a mode bit chosen at reset, and for uncached
accesses chooses byte order per request from physical address bit 43. That matches the platform page's two views of
uncached space (swizzled and unswizzled, differing in bit 43) and the `r ^ 4` register layout the kernel uses in the
unswizzled view
([synergy.md](../../platforms/sn1-ia64/synergy.md), 2.4-series table, "Uncached space has two views"). Rating: inferred
that Synergy rather than the Bedrock performs the swap; the patent names the bridge logic, and its text names Synergy only
in passing. Synergy's registers are 64-bit words: a local write is one 64-bit store and a remote write is four (see [Timing and ordering](#timing-and-ordering)).

## Error behaviour

The patent says errors the bridge logic detects on its Bedrock-side bus each lead to an error interrupt (its table of such
errors is a figure whose entries the held text does not reproduce legibly), and that a deferred request that later needs an
error is answered with a hard-error or retry response. On the Bedrock side, the Bedrock raises its own pending bits for
crossbar, local-block, NACK, clock, correctable and system-controller errors, which the Linux handler for vector 182 reads
and panics on ([synergy.md](../../platforms/sn1-ia64/synergy.md), table row "Interrupt vectors 65 and 182"). No Synergy
error or status register is known beyond the two polled write-status offsets. Unknown: the Synergy error and ECC registers
and their bits; would be settled by a Synergy specification or an SN1 IA-64 PROM image.

## Timing and ordering

- A remote read is one 64-bit load at the offset; a remote write is four 64-bit stores at the offset times four, then a
  memory fence (`mf.a`); a local write is one 64-bit store then `mf.a`. Established (Linux
  2.4.18 and v2.5.0 `synergy.h`), described at
  [synergy.md](../../platforms/sn1-ia64/synergy.md#register-offsets-the-kernel-and-the-fake-prom-use).
- How the four remote stores combine: they go to consecutive 8-byte addresses from offset times four, in the order value shifted
  right by 48, 32, 16 and 0, each passed unmasked (established, same source). The shifts put each 16-bit slice of the
  value, bits 63:48 first and bits 15:0 last, in the low 16 bits of its store, so the chip is inferred to latch the low 16 bits
  of each store as one quarter of the register. The reasoning: the Bedrock junk bus takes 16-bit writes, and the stock
  Origin 3000 PROM's flash command writer appears to send one 16-bit word per 64-bit store at an 8-byte stride (inferred,
  [boot-flash](../../software/firmware/ip35/boot-flash.md)). That Synergy decodes its window the same way, and does not merge or
  ignore a store, is unknown; a Synergy specification, an SN1 IA-64 PROM image, or a read-back after a remote write on
  hardware would settle it.
- PIO write barrier: after a read of the Bedrock revision register, the kernel polls `0x330` (Synergy 0) or `0x338`
  (Synergy 1) until it is nonzero, sleeping 5 microseconds per pass. Which register serves which Synergy is stated in the
  kernel code. The loop exits on nonzero (established). The comment's "clear" most likely means the pending-write
  state has cleared, which makes nonzero the done state: the SN2 kernel's identical loop polls a SHub write-status register
  whose top bit is "no pending writes or errors" (inferred, by analogy; SHub is a different chip). The bit layout of
  `0x330` and `0x338` is unknown; a Synergy specification, or a hardware read of the two registers around a write known to
  be outstanding, would settle it.
- The patent says uncached writes to the system are acknowledged on completion, accelerated (write-combining) uncached
  writes at once, and all uncached operations to the network leave in FIFO order; invalidates and interventions arrive in
  FIFO order. Rating: inferred for Synergy (as above).
- Synergy's bus interface runs at 200 MHz and its processor-side logic and the L4 at 133 MHz in the patent's embodiment;
  inferred, and not a shipped-clock claim.

## Reset values

Unknown: no reset value of any Synergy register is stated anywhere held; the fake PROM that writes the only known
power-on state is simulator-only. A Library search for Synergy and for SN1 IA-64 firmware finds only the Linux sources and the patents, which
give no reset values, so no SN1 IA-64 PROM image is held; would be settled by a Synergy specification, such an image, or a read of an
unconfigured Synergy.

## Revision differences

Unknown: no Synergy revision, part number or ID register is known; the Linux code for v2.5.0 through v2.5.72 uses one
register set, which lacks `0xae0`, `0x330` and `0x338` (the 2.4.16 and 2.4.18 patch series add them); would be settled by a Synergy
specification or a PROM image that reads an ID.

The name also appears on MIPS IP35 nodes: OpenBSD calls local register-space offset `0x04000000` Synergy 0 and reads
register 0 there as a 16-bit identification register, with the board family in bits 15:12 (4 is Fuel). This is the
[board-identification word](../../software/firmware/ip35/ip35-board-word-and-config-block.md#1-the-board-identification-word);
it is inferred not to be a register of this chip, which exists only on the IA-64 node. Unknown: what hardware on a MIPS node
decodes it; would be settled by a node board schematic or service manual.

## Errata and driver workarounds

- The kernel's cache flush routine exists because the Synergy's `fc` implementation purges all other caches but not its
  own L4; software walks all eight L4 ways through `0xae0`. Established as the code's behaviour, inferred as the reason;
  see [synergy.md](../../platforms/sn1-ia64/synergy.md#further-facts-from-the-24-series-patches-and-unread-v250-headers).
- The v2.5.0 and 2.4.18 kernels disagree on how a vector above 127 maps back to a pending bit; the v2.5.0 form clears a
  different bit than raised the interrupt (a kernel defect, not a hardware erratum; see [the platform page](../../platforms/sn1-ia64/synergy.md#checked-against-the-linux-25-synergy-code)).
- The Linux header itself says vectors 65 and 182 are "not strictly accurate".

## Not applicable rows

- DMA and descriptor formats: Synergy has no descriptors. Memory and I/O traffic is cache-line transactions between the
  processor bus and the Bedrock; I/O coherence is kept in the Bedrock according to the patent (inferred as above).
- Pixel formats and arithmetic: nothing in Synergy handles pixels.
- Algorithms: the only computation is the L4 way and tag handling, whose software side is in the errata section.

## Unknowns and why

See [questions/sn1-ia64-synergy-registers.md](../../questions/sn1-ia64-synergy-registers.md).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](registers.md#registers): every offset is established from the Linux SN1 IA-64 code; the table's "established" column is the repository's three-value grade, not a hardware measurement |
| reset values | Unknown: no source states a reset value; would be settled by a Synergy specification, an SN1 IA-64 PROM image (none is held; Library search finds only Linux sources and patents) or a read of an unconfigured Synergy |
| bring-up sequence | [Bring-up](#bring-up) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | Not applicable: Synergy has no descriptors or DMA engine, it passes cache-line bus transactions between the Itanium bus and the Bedrock (see [Not applicable rows](#not-applicable-rows)) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | Unknown: no revision or ID register is known; would be settled by a Synergy specification or a PROM image that reads one |
| software expectations | [Platform page](../../platforms/sn1-ia64/synergy.md#register-offsets-the-kernel-and-the-fake-prom-use) |
| pixel formats and arithmetic | Not applicable: Synergy handles no pixel data |
| algorithms | Not applicable: no hash, CRC or filter; the L4 way walk is software and is in [Errata and driver workarounds](#errata-and-driver-workarounds) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Where it sits](../../platforms/sn1-ia64/synergy.md#where-it-sits) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 4 gaps fixed, 2 hardware-only, 0 model approximations listed below.

No QEMU model of Synergy exists at sgi-origami d21ddde88792, so there are no model approximations to list.
