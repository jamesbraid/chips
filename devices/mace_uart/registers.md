<!-- generated from devices/mace_uart/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 5fe541118615730ea41637c493d88e08372d6e00e9a878093e57ffc3b5480033 -->

# O2 MACE external 16550-compatible serial port: modem control and scratch registers

One external serial port of the MACE chip, a 16550-compatible UART. Offsets are from each port's base (the SERIAL_A_BASE and SERIAL_B_BASE constants here). Only the modem control and scratch registers are defined here; the rest of the register set is on the TL16PIR552 page, devices/tl16pir552/README.md.

Unit `mace_uart`, macro prefix `MACE_UART`.
Default source: TI TL16PIR552PH data sheet, SLLS222A (December 1995, revised August 1996).

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `mcr` | 0x400 | rw | 8 |  |  | 0x0 | inferred | TI TL16PIR552PH data sheet, SLLS222A (December 1995, revised August 1996) |
| `scratch` | 0x700 | rw | 8 |  |  | unknown | inferred | TI TL16PIR552PH data sheet, SLLS222A (December 1995, revised August 1996) |

### Register `mcr`

Modem control register of one port. Master reset clears every bit, and bits 6 and 7 are permanently zero (inferred, printed page 25). Bit 3 enables the port's external serial interrupt output (inferred, printed page 30).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `ext_int_enable` | inferred |  | TI TL16PIR552PH data sheet, SLLS222A (December 1995, revised August 1996) | 1 enables the external serial interrupt output. 0 disables it (printed page 30). |

### Register `scratch`

Scratch byte for programmer use, with DLAB clear. Master reset has no effect on it (inferred, printed page 25). With DLAB set, the same position holds the clock prescaler and the infrared select. That use has no field here: the MACE specification gives the infrared select as bit 7 and the TI data sheet only calls it the seventh bit, which platforms/ip32/mace-base.md records.

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `REG_STRIDE` | 0x100 | established | TI TL16PIR552PH data sheet, SLLS222A (December 1995, revised August 1996) | each external 8-bit register occupies a 256-byte slice (printed page 133) |
| `SERIAL_A_BASE` | 0x1f390000 | established | TI TL16PIR552PH data sheet, SLLS222A (December 1995, revised August 1996) | external 16550-compatible serial port COM 1, at the ISA base plus 0x10000 (printed page 133) |
| `SERIAL_B_BASE` | 0x1f398000 | established | TI TL16PIR552PH data sheet, SLLS222A (December 1995, revised August 1996) | external 16550-compatible serial port COM 2, at the ISA base plus 0x18000 (printed page 133) |
