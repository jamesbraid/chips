# R5000 identity: PRId, FCR0, reset entries and cache geometry

This unit holds the constants for the R5000 processor's identity words, the values a cold reset and a warm entry set, the primary and secondary cache geometry, the joint TLB size and the physical address width, as the NEC VR5000 user's manual gives them. The constants are in [registers.toml](registers.toml), generated to [registers.md](registers.md). The reading, the sources, the grades and the unknowns are on [devices/r5000](../r5000/README.md); this page adds to them only the FCR0 field layout in the register map row below.

Also searched as: R5000 PRId, `0x2321`, `0x2310`, FCR0, implementation byte `0x23`, `COLD_RANDOM`, `COLD_WIRED`, `PHYS_ADDR_BITS`, `PRIMARY_SETS`, VR5000 identity, O2 R5000 `hinv` revision 2.1.

Nothing here was read from silicon. The observed identity words come from one public `hinv` capture of an O2 and are graded inferred in [registers.md](registers.md).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Config](../r5000/README.md#config), [Status](../r5000/README.md#status), [Joint TLB](../r5000/README.md#joint-tlb), [Cause, EPC, Count and Compare layouts](../r5000/README.md#cause-epc-count-and-compare-layouts), [LLAddr](../r5000/README.md#lladdr), [FCR31 and the FPU](../r5000/README.md#fcr31-and-the-fpu) and the constants in [registers.md](registers.md#constants). FCR0 is read-only: implementation `0x23` in bits 15:8, revision in bits 7:0 as major and minor nibbles, bits 31:16 reserved (NEC manual section 8.6.1, printed p. 187, Table 8-2). The part has no Config1 register (inferred from the manual's register figure) |
| reset values | [Reset entries](../r5000/README.md#reset-entries). The Config K0 and SE reset values and unset Status bits are undefined in the manual; any value an emulator loads for them is its own choice, not a reset value |
| bring-up sequence | [Reset signals and sequence](../r5000/README.md#reset-signals-and-sequence) and [Boot-mode stream](../r5000/README.md#boot-mode-stream) |
| interrupts | [Interrupts and the Interrupt register](../r5000/README.md#interrupts-and-the-interrupt-register) |
| DMA and descriptor formats | Not applicable: the processor has no DMA engine and no descriptors. Its only inbound path is the external write to the Interrupt register, under Interrupts |
| byte order | [Byte order](../r5000/README.md#byte-order) |
| error behaviour | [Error behaviour](../r5000/README.md#error-behaviour) |
| timing and ordering | [Timing and ordering](../r5000/README.md#timing-and-ordering) |
| revision differences | [Revision differences and errata](../r5000/README.md#revision-differences-and-errata) |
| software expectations | [Software expectations](../r5000/README.md#software-expectations) |
| pixel formats and arithmetic | [FCR31 and the FPU](../r5000/README.md#fcr31-and-the-fpu): rounding mode, flush-to-zero and which operations raise Unimplemented Operation. There are no pixel formats |
| algorithms | [Joint TLB](../r5000/README.md#joint-tlb) (Random replacement, Wired entries) and [Error behaviour](../r5000/README.md#error-behaviour) (byte parity on the primary caches) |
| errata and driver workarounds | [Revision differences and errata](../r5000/README.md#revision-differences-and-errata) |
| board wiring | Unknown: which O2 module nets feed ModeIn, BigEndian, VccOk and Int*[5:0]; would be settled by an R5000 module schematic or a CRIME 1.1 specification (see [the connector page](../../platforms/ip32/cpu-module-connector.md)) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 1 gaps fixed, 5 hardware-only, 5 model approximations listed below.

- Config1 is readable on the model (FP, WR and MMU 47, so the TLB count of 48 comes from its MMU field); the page says the part has no Config1. Partial: whether a part returns any value for mfc0 register 16 select 1.
- The model's Config K0 resets to 2 (uncached); the page says the reset value is undefined. Partial: the K0 reset value, settled only by a raw read after cold reset on a part.
- The model's Config SE resets to 0; the page says the reset value is undefined. Partial: the SE reset value, settled the same way.
- The model presents a secondary cache with SS 1 (1 MiB) and SC clear, with no boot-mode stream read; this page gives no O2 secondary size, and [the R5000-200 module page](../../platforms/ip32/r5000-module.md) records 1 MiB for that module only. Partial: the secondary size of other O2 R5000 modules, including the 180 MHz one the identity words come from, settled by each module's boot-mode stream.
- The model's cold reset sets only BEV and ERL in Status; the page says Status bits no reset entry sets are undefined. Partial: which Status bits a cold reset leaves unset, settled by a raw read after cold reset on a part.
