<!-- generated from devices/router_origin3000/registers-extra.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 91fde3608f06d336d367f06f7e6a49c0e2c4a7fd08e0c16c1f55dac4d02a270b -->

# Network router registers outside the census (Origin 3000 kernel)

Unit `router_origin3000_extra`, macro prefix `ROUTER_ORIGIN3000`.
Default source: shipped Origin 3000 brick-controller UART routines; names from the public Linux router header; access is what rtr_uart_putc, rtr_uart_getc and rtr_uart_init do (0x240 read and written, 0x248 to 0x260 written, 0x268 read).

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `jbus1_0` | 0x240 | rw | 64 |  |  | unknown | established | shipped Origin 3000 brick-controller UART routines; names from the public Linux router header; access is what rtr_uart_putc, rtr_uart_getc and rtr_uart_init do (0x240 read and written, 0x248 to 0x260 written, 0x268 read) |
| `jbus1_1` | 0x248 | w | 64 |  |  | unknown | established | shipped Origin 3000 brick-controller UART routines; names from the public Linux router header; access is what rtr_uart_putc, rtr_uart_getc and rtr_uart_init do (0x240 read and written, 0x248 to 0x260 written, 0x268 read) |
| `jbus1_2` | 0x250 | w | 64 |  |  | unknown | established | shipped Origin 3000 brick-controller UART routines; names from the public Linux router header; access is what rtr_uart_putc, rtr_uart_getc and rtr_uart_init do (0x240 read and written, 0x248 to 0x260 written, 0x268 read) |
| `jbus1_3` | 0x258 | w | 64 |  |  | unknown | established | shipped Origin 3000 brick-controller UART routines; names from the public Linux router header; access is what rtr_uart_putc, rtr_uart_getc and rtr_uart_init do (0x240 read and written, 0x248 to 0x260 written, 0x268 read) |
| `jbus1_4` | 0x260 | w | 64 |  |  | unknown | established | shipped Origin 3000 brick-controller UART routines; names from the public Linux router header; access is what rtr_uart_putc, rtr_uart_getc and rtr_uart_init do (0x240 read and written, 0x248 to 0x260 written, 0x268 read) |
| `jbus1_5` | 0x268 | r | 64 |  |  | unknown | established | shipped Origin 3000 brick-controller UART routines; names from the public Linux router header; access is what rtr_uart_putc, rtr_uart_getc and rtr_uart_init do (0x240 read and written, 0x248 to 0x260 written, 0x268 read) |

### Register `jbus1_0`

### Register `jbus1_1`

### Register `jbus1_2`

### Register `jbus1_3`

### Register `jbus1_4`

### Register `jbus1_5`
