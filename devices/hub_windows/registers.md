<!-- generated from devices/hub_windows/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 bcc5d659a29662ec7e5730f2148de6abc55f3d4ff1a00b3e8cd68e2703cba80d -->

# Hub register arrays for the runs without a name per entry

Runs of consecutive Hub registers seen as one array each, so that the end of the run is data. Each array starts where the entries listed one by one in the other Hub units stop, so every offset has one name: those units name the first entries, an array here covers the rest and carries the layout all entries share. The offsets, names and counts come from the IRIX register headers and register table named in each entry.

Unit `hub_windows`, macro prefix `HUB_WIN`.
Default source: IRIX software (source not cited) register headers.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `md_perf_cnt1` | 0x210018 | rw | 64 | 5 |  | unknown | inferred | Linux SN0 Hub memory/directory header: MD_PERF_CNT0 to MD_PERF_CNT5 |
| `md_ureg0_2` | 0x220010 | rw | 64 | 6 |  | 0x0 (established; IRIX 6.5.7 source, the Hub hardware-register description table, registers MD_UREG0_0 to MD_UREG0_7 (field reset values are the system reset initial values; entries that see another register share its fields)) | inferred | Linux SN0 Hub memory/directory header: MD_UREG0_0 to MD_UREG0_7 |
| `iio_ioprb_8` | 0x4001a0 | rw | 64 | 8 |  | 0x1 (established; IRIX 6.5.7 source, the Hub hardware-register description table, registers II_IPRB0 and II_IPRB8 to II_IPRBF (field reset values are the system reset initial values; entries that see another register share its fields)) | inferred | Linux SN0 Hub I/O header: IIO_IOPRB_0 to IIO_IOPRB_F, IIO_NUM_IPRBS; the iprb_t structure |
| `iio_prte_1` | 0x400310 | rw | 64 | 7 |  | 0x0 (established; IRIX 6.5.7 source, the Hub hardware-register description table, registers II_IPRTE0 to II_IPRTE7 (field reset values are the system reset initial values; entries that see another register share its fields)) | inferred | Linux SN0 Hub I/O header: IIO_PRTE_0, IIO_PRTE(x), IIO_NUM_PRTES; the iprte_a structure |

### Register `md_perf_cnt1`

Memory/directory performance counters 1 to 5 as one array, with the layout of counter 0 (md_perf_cnt0 in the hub memory unit). The header gives no access type, so rw is an assumption.

Array of 5 registers, stride 8.

### Register `md_ureg0_2`

Microcontroller and UART 0 registers 2 to 7 as one array; registers 0 and 1 are listed under their own names in the hub unit. The header gives no access type, so rw is an assumption.

Array of 6 registers, stride 8.

### Register `iio_ioprb_8`

The I/O partial-request buffer entries 8 to f as one array, eight bytes apart. Entry 0 is iio_ioprb_0 in the hub unit and has the same layout. The header gives no access type, so rw is an assumption. The header says the nak and overflow counters are status fields to be used only when cleaning up after errors.

Array of 8 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 48 | `error` | established |  | Linux SN0 Hub I/O header: IIO_IOPRB_0 to IIO_IOPRB_F, IIO_NUM_IPRBS; the iprb_t structure | Widget received a write response packet with an error. |
| 47:43 | `ovflow` | established |  | Linux SN0 Hub I/O header: IIO_IOPRB_0 to IIO_IOPRB_F, IIO_NUM_IPRBS; the iprb_t structure | Overflow count, five bits (performance measurement). |
| 42 | `fire_and_forget` | established |  | Linux SN0 Hub I/O header: IIO_IOPRB_0 to IIO_IOPRB_F, IIO_NUM_IPRBS; the iprb_t structure | Launch the write without a response. |
| 41:40 | `mode` | established | iio_prb_mode (normal=0, collect_a=1, service_a=2, service_b=3) | Linux SN0 Hub I/O header: IIO_IOPRB_0 to IIO_IOPRB_F, IIO_NUM_IPRBS; the iprb_t structure | Widget operation mode. |
| 37:24 | `bnakctr` | established |  | Linux SN0 Hub I/O header: IIO_IOPRB_0 to IIO_IOPRB_F, IIO_NUM_IPRBS; the iprb_t structure | B-side nak counter, fourteen bits. |
| 21:8 | `anakctr` | established |  | Linux SN0 Hub I/O header: IIO_IOPRB_0 to IIO_IOPRB_F, IIO_NUM_IPRBS; the iprb_t structure | A-side nak counter, fourteen bits. |
| 7:0 | `xtalkctr` | established |  | Linux SN0 Hub I/O header: IIO_IOPRB_0 to IIO_IOPRB_F, IIO_NUM_IPRBS; the iprb_t structure | Crosstalk counter, eight bits. |

### Register `iio_prte_1`

PIO read address table entries 1 to 7 as one array. Entry 0 is iio_prte_0 in the hub unit and has the same layout. The header gives no access type, so rw is an assumption.

Array of 7 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 56 | `valid` | established |  | Linux SN0 Hub I/O header: IIO_PRTE_0, IIO_PRTE(x), IIO_NUM_PRTES; the iprte_a structure | Maps to a timeout entry. |
| 54:46 | `srcnode` | established |  | Linux SN0 Hub I/O header: IIO_PRTE_0, IIO_PRTE(x), IIO_NUM_PRTES; the iprte_a structure | Node that issued the PIO, nine bits. |
| 45:44 | `initiator` | established |  | Linux SN0 Hub I/O header: IIO_PRTE_0, IIO_PRTE(x), IIO_NUM_PRTES; the iprte_a structure | Initiator, two bits (T5A, T5B or I/O). |
| 40:3 | `addr` | established |  | Linux SN0 Hub I/O header: IIO_PRTE_0, IIO_PRTE(x), IIO_NUM_PRTES; the iprte_a structure | Physical address of the PIO, 38 bits (the header's address shift is 3). |

## Enums

### Enum `iio_prb_mode`

| Label | Value | Grade | Source |
|---|---|---|---|
| `normal` | 0 | established | IRIX software (source not cited) register headers |
| `collect_a` | 1 | established | IRIX software (source not cited) register headers |
| `service_a` | 2 | established | IRIX software (source not cited) register headers |
| `service_b` | 3 | established | IRIX software (source not cited) register headers |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `BWIN_INDEX_BITS` | 0x3 | established | IRIX software (source not cited) register headers | Bits that index a big window. |
| `BWIN_SIZE_BITS_M_MODE` | 0x1d | established | IRIX software (source not cited) register headers | Size of a big I/O window in address bits, M mode (512 MiB). |
| `BWIN_SIZE_BITS_N_MODE` | 0x1c | established | IRIX software (source not cited) register headers | Size of a big I/O window in address bits, N mode (256 MiB). |
| `HUB_REGISTER_WIDGET` | 0x1 | established | IRIX software (source not cited) register headers | Small window the Hub's own registers sit in. |
| `HUB_REGISTER_WINDOW_SIZE` | 0x800000 | established | IRIX software (source not cited) register headers | Size of the Hub register window, 8 MiB, from the header's IALIAS_SIZE. |
| `NASID_BITS_M_MODE` | 0x8 | established | IRIX software (source not cited) register headers | Node number width, M mode (mask 0xff). |
| `NASID_BITS_N_MODE` | 0x9 | established | IRIX software (source not cited) register headers | Node number width, N mode (mask 0x1ff). |
| `NASID_LOCAL_BITS` | 0x4 | established | IRIX software (source not cited) register headers | Low bits of a node number that name a node within its meta region. |
| `NASID_SHIFT_M_MODE` | 0x20 | established | IRIX software (source not cited) register headers | Shift of the node number in a physical address, M mode. |
| `NASID_SHIFT_N_MODE` | 0x1f | established | IRIX software (source not cited) register headers | Shift of the node number in a physical address, N mode. |
| `NODE_SIZE_BITS_M_MODE` | 0x20 | established | IRIX software (source not cited) register headers | Address bits per node in M mode, from the header; a node's address space is 4 GiB. |
| `NODE_SIZE_BITS_N_MODE` | 0x1f | established | IRIX software (source not cited) register headers | Address bits per node in N mode. |
| `SWIN_SIZE_BITS` | 0x18 | established | IRIX software (source not cited) register headers | Size of a small I/O window in address bits (16 MiB). |
