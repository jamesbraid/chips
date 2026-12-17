# R5000 CP0: Config, Status, PageMask, LLAddr and FCR31 fields

This unit holds the field positions and masks for the R5000 processor's Config, Status, PageMask, LLAddr and FCR31 registers, as the NEC VR5000 user's manual lays them out. The constants are in [registers.toml](registers.toml), generated to [registers.md](registers.md). The reading, the sources, the grades and the unknowns are on [devices/r5000](../r5000/README.md); this page adds nothing to them. Only those five registers have constants here. The layouts of Index, Random, EntryLo0 and EntryLo1, Context, XContext, BadVAddr and EntryHi are tabled on the R5000 page under [Joint TLB](../r5000/README.md#joint-tlb), those of Cause, EPC, Count and Compare under [Cause, EPC, Count and Compare layouts](../r5000/README.md#cause-epc-count-and-compare-layouts), and CacheErr and ECC under [Error behaviour](../r5000/README.md#error-behaviour).

Also searched as: R5000 Config register, Config EC EP SB SS EW SC BE EM EB SE IC DC IB DB K0, Status XX CU FR RE BEV SR CE DE IM KX SX UX KSU ERL EXL IE, PageMask `0x01ffe000`, LLAddr, FCR31, `R5KCFG`, `R5KCP0`, VR5000 CP0.

Nothing here was read from silicon.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Config](../r5000/README.md#config), [Status](../r5000/README.md#status), [Joint TLB](../r5000/README.md#joint-tlb), [Cause, EPC, Count and Compare layouts](../r5000/README.md#cause-epc-count-and-compare-layouts), [LLAddr](../r5000/README.md#lladdr), [FCR31 and the FPU](../r5000/README.md#fcr31-and-the-fpu) and the constants in [registers.md](registers.md#constants). The part has no Config1 register (inferred from the manual's register figure) |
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
