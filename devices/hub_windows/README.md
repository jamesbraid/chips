# Hub register arrays (window views)

Not a chip: this unit lists runs of consecutive Hub registers as one array each, so that the end of a run is data. The Hub's own
units name the first entries of each run one by one, and an array here starts at the first entry they leave out, so every offset has
one name. It holds the memory performance counters 1 to 5 (`md_perf_cnt1`), microcontroller and UART 0 registers 2 to 7
(`md_ureg0_2`), I/O partial-request buffer entries 8 to f (`iio_ioprb_8`) and PIO read address table entries 1 to 7
(`iio_prte_1`). The graphics window, the microcontroller and UART 1 block and the network age registers are named entry by entry in
the Hub's own units, and so are the meta and local routing tables (entry 0 from the census, the rest as arrays there), so none of
them is an array here. Every behaviour belongs to the unit named below. The generated reference is [registers.md](registers.md).

Also called: Hub register windows, PRB and PRTE arrays, `MD_UREG`.

| Array | Behaviour lives in |
|---|---|
| `md_perf_cnt1`, `md_ureg0_2` | [Hub memory and directory](../hub_md/README.md) |
| `iio_ioprb_8`, `iio_prte_1` | [Hub I/O interface](../hub/io-interface.md) |

## Reset by array

Established: the IRIX 6.5.7 Hub register description table, whose compiled copy is in the IP27 PROM 6.156 image (rules and caveats:
[Hub reset expectations](../hub/README.md#reset-expectations)). Each array takes the value of the registers the table lists at its offsets; the
table marks a register as "see" another register, that register takes the other's fields and therefore its reset values. No value below is a read from a Hub. `registers.toml` grades these resets established in the retools sense (the table states them); as a prose rating they are established, as the linked section explains.

| Array | Table value per entry | Basis in the table |
|---|---|---|
| `md_perf_cnt1` | unknown | the 20-bit count field has no reset value |
| `md_ureg0_2` | 0 | the 8-bit data field is flagged 0 in all 8 entries |
| `iio_ioprb_8` | 1 | credits (7:0; `xtalkctr` in the public header's field list) reset 1, every other field 0, for each of the nine entries (entry 0 and entries 8 to 15; the array has no entries 1 to 7, and the table lists only these nine) |
| `iio_prte_1` | 0 | all eight entries, every field 0 |

Unknown on hardware, for every row: the table is a vendor software description, not a measurement. A Hub specification, or a read of the
unwritten registers on a node before the PROM runs, would settle it.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers) |
| reset values | [Reset by array](#reset-by-array): the vendor register table states a value for three of the four arrays and none for `md_perf_cnt1`; no value is a hardware read |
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
