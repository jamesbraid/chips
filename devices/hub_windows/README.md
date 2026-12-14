# Hub register arrays (window views)

Not a chip: this unit lists runs of consecutive Hub registers as one array each, so that the end of a run is data. It holds
the graphics window (`pi_gfx_window`), the memory performance counters (`md_perf_cnt`), the two microcontroller and UART
register blocks (`md_ureg0`, `md_ureg1`), the I/O partial-request buffers (`iio_ioprb`) and PIO read address table
(`iio_prte`), the network age registers (`ni_age`) and the meta and local routing tables (`ni_meta_table`,
`ni_local_table`). Each entry overlaps registers that the Hub's own units list one by one, so every behaviour belongs to the
unit named below. The generated reference is [registers.md](registers.md).

Also called: Hub register windows, PRB and PRTE arrays, routing-table arrays, `MD_UREG`.

| Array | Behaviour lives in |
|---|---|
| `pi_gfx_window` | [Hub processor interface](../hub_pi/README.md) (graphics credit block) |
| `md_perf_cnt`, `md_ureg0`, `md_ureg1` | [Hub memory and directory](../hub_md/README.md) |
| `iio_ioprb`, `iio_prte` | [Hub I/O interface](../hub/io-interface.md) |
| `ni_age`, `ni_meta_table`, `ni_local_table` | [Hub network interface](../hub_ni/README.md) |

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers) |
| reset values | [registers.md](registers.md#registers): `pi_gfx_window` is 0x0, the other arrays are unknown; the Hub's [reset expectations](../hub/README.md#reset-expectations) say where the rest come from |
| bring-up sequence | [Hub bring-up](../hub/README.md#bring-up-and-software-expectations) |
| interrupts | [Hub interrupts](../hub/README.md#interrupts-to-the-processor) |
| DMA and descriptor formats | Not applicable: these are views of registers; the engines are in [bte.md](../hub/bte.md#dma-interrupts-and-byte-order) |
| byte order | [Hub DMA and byte order](../hub/README.md#dma-and-byte-order) |
| error behaviour | [Hub error handling](../hub/README.md#error-and-interrupt-handling-established-unless-marked) |
| timing and ordering | [Hub timing and ordering](../hub/README.md#timing-and-ordering) |
| revision differences | [Hub revision differences](../hub/README.md#revision-differences) |
| software expectations | [Hub software expectations](../hub/README.md#routines-of-the-ip27-kernel-that-touch-the-node-controller) |
| pixel formats and arithmetic | Not applicable: the registers are counters, buffers and routing tables, not pixel data |
| algorithms | Not applicable: views of registers, no computation of their own |
| errata and driver workarounds | [Hub errata](../hub/README.md#errata-and-driver-workarounds) |
| board wiring | [Hub board wiring](../hub/README.md#board-wiring) |

Checklist: complete
