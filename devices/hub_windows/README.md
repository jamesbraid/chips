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

## Reset by array

Software expectation: the IRIX 6.5.7 Hub register description table, whose compiled copy is in the IP27 PROM 6.156 image (rules and caveats:
[Hub reset expectations](../hub/README.md#reset-expectations)). Each array takes the value of the registers the table lists at its offsets; the
table marks a register as "see" another register, that register takes the other's fields and therefore its reset values. No value below is a read from a Hub. `registers.toml` grades these resets established in the retools sense (the table states them); as a prose rating they are software expectation, as the linked section explains.

| Array | Table value per entry | Basis in the table |
|---|---|---|
| `pi_gfx_window` | 0 | every field of the five graphics registers reads 0 |
| `md_perf_cnt` | unknown | the 20-bit count field has no reset value |
| `md_ureg0`, `md_ureg1` | 0 | the 8-bit data field is flagged 0 in all 8 and 16 entries |
| `iio_ioprb` | 1 | credits (7:0; `xtalkctr` in the public header's field list) reset 1, every other field 0, for each of the nine entries (entry 0 and entries 8 to 15; the array has no entries 1 to 7, and the table lists only these nine) |
| `iio_prte` | 0 | all eight entries, every field 0 |
| `ni_age` | 0 | all eight registers, every field 0 |
| `ni_meta_table`, `ni_local_table` | unknown | the exit-port field has no reset value |

Unknown on hardware, for every row: the table is a vendor software description, not a measurement. A Hub specification, or a read of the
unwritten registers on a node before the PROM runs, would settle it.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers) |
| reset values | [Reset by array](#reset-by-array): the vendor register table states a value for six of the nine arrays and none for three; no value is a hardware read |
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
