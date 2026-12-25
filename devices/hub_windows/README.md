# Hub register arrays (window views)

Not a chip: this unit lists runs of consecutive Hub registers as one array each, so that the end of a run is data. The Hub's own
units name the first entries of each run one by one, and an array here starts at the first entry they leave out, so every offset has
one name. It holds the memory performance counters 1 to 5 (`md_perf_cnt1`), microcontroller and UART 0 registers 2 to 7
(`md_ureg0_2`), I/O partial-request buffer entries 8 to f (`iio_ioprb_8`) and PIO read address table entries 1 to 7
(`iio_prte_1`). The graphics window, the microcontroller and UART 1 block and the network age registers are named entry by entry in
the Hub's own units, and so are the meta and local routing tables (entry 0 from the census, the rest as arrays there), so none of
them is an array here. Every behaviour belongs to the unit named below. The generated reference is [registers.md](registers.md).
The names "microcontroller" and "UART" come from the IRIX table and the public header. The Hub memory page reports that the UART
header calls this block a simulator debugging port ([Hub memory and directory](../hub_md/README.md)), so they are names, not findings.

Also called: Hub register windows, PRB and PRTE arrays, `MD_UREG`.

| Array | Behaviour lives in |
|---|---|
| `md_perf_cnt1`, `md_ureg0_2` | [Hub memory and directory](../hub_md/README.md) |
| `iio_ioprb_8`, `iio_prte_1` | [Hub I/O interface registers](../hub/README.md#ii-io-interface) |

## Reset by array

Established: the IRIX 6.5.7 Hub register description table, whose compiled copy is in the IP27 PROM 6.156 image (rules and caveats:
[Hub reset expectations](../hub/README.md#reset-expectations)). Each array takes the value of the registers the table lists at its offsets; the
table marks a register as "see" another register, that register takes the other's fields and therefore its reset values. No value below is a read from a Hub. `registers.toml` grades these resets established in the retools sense (the table states them); as a prose rating they are established, as the linked section explains.

| Array | Table value per entry | Basis in the table |
|---|---|---|
| `md_perf_cnt1` | unknown | the table gives no reset for the 20-bit count (bits 19:0, inferred; see [hub_md](../hub_md/registers-extra.md)) |
| `md_ureg0_2` | 0 for register 7; unknown for 2 to 6 | of these six the table lists only `MD_UREG0_7`, whose 8-bit data field (7:0) is flagged 0 |
| `iio_ioprb_8` | 1 | credits (7:0; `xtalkctr` in the public header's field list) reset 1, every other field 0, for each of the nine entries (entry 0 and entries 8 to 15; the array has no entries 1 to 7, and the table lists only these nine) |
| `iio_prte_1` | 0 | all eight table entries (0 to 7), every field 0 |

Unknown on hardware, for every row: the table is a vendor software description, not a measurement. A Hub specification would settle it. Until one is held, the model's values stay approximations (listed at the end of this page).

## Notes the register files do not carry

- The counters take counter 0's layout: bits 19:0 are the count (inferred from the Linux header; [hub_md](../hub_md/registers-extra.md)).
  The enable and the event select are in `md_perf_sel` at `0x210000` (enable bit 3, select 2:0, inferred there).
- The stock IP27 PROM keeps boot status in counters 2 to 5 and needs them to hold what it writes, inferred from software
  (QEMU Hub manual page, `MD_PERF_CNT0` to `MD_PERF_CNT5`, sgi-origami `d21ddde88792`).
- In `iio_prte_1`, register bits 31:24 (inside `addr`) are the widget number that the routine freeing a widget's read entries compares
  (established; [Hub unit, further routines](../hub/README.md#further-routines-of-the-ip27-kernel-ip27unix)).

## Unknown fields and access

- Unknown: what the reserved bits do. The IRIX 6.5.7 register table marks `iio_ioprb_8` bits 63:49, 39:38 and 23:22 reserved,
  reset 0. For `iio_prte_1` the public header reserves bits 63:57, 55, 43:41 and 2:0, but that table differs: it names bit 60
  `VALID` and bit 56 `TO`, and runs the address down to bit 0. The kernel tests bit 56 as the in-use bit. A Hub specification
  would settle it.
- Unknown: the effect of the 8-bit data field (bits 7:0) of `md_ureg0_2` to `md_ureg0_7`, and whether registers 2 to 6 have it:
  of these six the vendor table lists only register 7. A Hub specification would settle it.
- Unknown: which initiator code is which in `iio_prte_1` bits 45:44 (T5A, T5B or I/O). No held source gives the code values;
  a Hub specification would settle it.
- Unknown: whether `md_perf_cnt1` to `md_perf_cnt5` count events, and their reset (see the reset table). No held source settles
  this, so the model's approximation stands until a Hub specification or measurement does.
- Unknown: whether the hardware accepts writes to `iio_ioprb_8` to `_f`, `iio_prte_1` to `_7` and `md_ureg0_2` to `_7`. The
  vendor table marks the two I/O arrays and `md_ureg0_7` read-write. The shipped kernel writes the I/O arrays (`hub_setup_prb`,
  `hub_widget_reset`; [Hub unit, further routines](../hub/README.md#further-routines-of-the-ip27-kernel-ip27unix)), inferred from
  software that they accept writes.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers) |
| reset values | [Reset by array](#reset-by-array): the vendor register table states a value for three of the four arrays (for `md_ureg0_2`, register 7 only) and none for `md_perf_cnt1`; no value is a hardware read |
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

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 8 gaps fixed, 2 hardware-only, 4 model approximations listed below.

- md_ureg0_2 to _7: no model row; reads 0, writes dropped with a log message. The page says rw. Partial: whether they accept writes.
- iio_ioprb_8 to _f: no model row; reads 0 where the table gives reset 0x1, and writes are dropped. Partial: whether entries 8 to f accept writes.
- iio_prte_1 to _7: no model row; reads 0, which matches the reset, and writes are dropped. Partial: whether entries 1 to 7 accept writes.
- md_perf_cnt1 to _5: stored as 20-bit values and never count; reset 0 where the page says unknown. Partial: whether they count on hardware, and what md_perf_sel selects.
