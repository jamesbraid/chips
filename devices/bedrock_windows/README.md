# Bedrock register arrays (window views)

Not a chip: this unit lists runs of consecutive Bedrock registers as one array each, so that the end of a run is data. Today it
holds one array, the graphics window (`gfx_window`, offset `0x300`, ten 64-bit registers: page, credit counter, bias,
interrupt counter and interrupt comparator for slot A, then the same five for slot B). The entries overlap registers that
the [processor interface](../bedrock_pi/README.md) lists one by one under their own names; both views describe the same
storage, so every behaviour is the processor interface's. The generated reference is [registers.md](registers.md).

Also called: the Bedrock graphics window, `gfx_window`, PI graphics registers as an array.

The graphics registers are flow-control credits and counters for the graphics pipe that a processor drives; reset values,
write behaviour and the interrupt are in [Bedrock PI, graphics credits](../bedrock_pi/README.md#graphics-credits). The window
itself carries no per-entry reset (its reset column is unknown); the entries' values are in [Bedrock PI](../bedrock_pi/registers.md#registers),
which takes them from the IP35 PROM 6.210 register table, whose entries give system-reset initial values (software expectation as a prose rating; `registers.toml` of the processor interface grades them established in the retools sense, because the table states them; never measured on a chip):

| Entry (slot A at `0x300`, slot B at `0x328`) | Reset |
|---|---|
| page (`+0x0`) | 0 |
| credit counter (`+0x8`) | `0x40` |
| bias (`+0x10`) | `0x24` |
| interrupt counter (`+0x18`) | 0 |
| interrupt comparator (`+0x20`) | `0x10000` |

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers) |
| reset values | The entries have different reset values, so the window has none; they are listed above and in [Bedrock PI](../bedrock_pi/registers.md#registers) |
| bring-up sequence | [Bedrock PI bring-up](../bedrock_pi/README.md#bring-up-and-software-expectations) |
| interrupts | [Bedrock PI graphics credits](../bedrock_pi/README.md#graphics-credits) |
| DMA and descriptor formats | Not applicable: a view of PI registers, which hold no descriptors ([Bedrock PI](../bedrock_pi/README.md#behaviour-checklist)) |
| byte order | [Bedrock PI](../bedrock_pi/README.md#byte-order-revisions-and-wiring) |
| error behaviour | [Bedrock PI error capture](../bedrock_pi/README.md#error-capture) |
| timing and ordering | [Bedrock PI ordering](../bedrock_pi/README.md#ordering-and-interrupt-line-behaviour) |
| revision differences | [Bedrock PI](../bedrock_pi/README.md#byte-order-revisions-and-wiring) |
| software expectations | [Bedrock PI](../bedrock_pi/README.md#bring-up-and-software-expectations) |
| pixel formats and arithmetic | Not applicable: the registers are credit counters, not pixel data |
| algorithms | Not applicable: a view of PI registers, no computation of its own |
| errata and driver workarounds | [Bedrock PI](../bedrock_pi/README.md#errata-and-driver-workarounds) |
| board wiring | [Bedrock PI](../bedrock_pi/README.md#byte-order-revisions-and-wiring) |

Checklist: complete
