<!-- generated from devices/mace_i2c/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 a073898659f89ab816f5dbdab5d4d67313821235b728ae06bb045b533c6ef944 -->

# O2 MACE two-wire (I2C) bus interface

MACE two-wire bus interface: the configuration and reset register, its alias, the control and status register and the data register. Offsets are from the block base (constant BASE).

Unit `mace_i2c`, macro prefix `MACE_I2C`.
Default source: published MACE 2.0 I/O ASIC specification (printed pages 149 to 156 and 181; pages 151 to 156 are the example source of the bus engine).

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `config` | 0x0 | rw | 64 |  |  | unknown | established | published MACE 2.0 I/O ASIC specification (printed pages 149 to 156 and 181; pages 151 to 156 are the example source of the bus engine) |
| `config_alias` | 0x8 | rw | 64 |  |  | unknown | established | published MACE 2.0 I/O ASIC specification (printed pages 149 to 156 and 181; pages 151 to 156 are the example source of the bus engine) |
| `control` | 0x10 | rw | 64 |  |  | 0x0 (MACE 2.0 I/O ASIC specification, Table 77) | established | census: 13 sites, 4 routines |
| `data` | 0x18 | rw | 64 |  |  | 0x0 (MACE 2.0 I/O ASIC specification, Table 78) | established | census: 5 sites, 1 routines |

### Register `config`

Bus configuration and reset, bits 5:0 (established, printed pages 150 and 151, tables 76 and 79). Bits 0 to 3 are read/write and reset to zero. Bits 4 and 5 are read-only input levels with no fixed reset value, so the register has no single reset value and the generated reset column reads unknown (table 79 marks bits 4 and 5 X; bits 3:0 are zero after reset). The shipped IRIX video driver's configuration helper reads it and writes it back with the bits selected by its mask replaced, only the low four bits; it writes 1 to request a bus reset.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5 | `clock_in` | established |  | published MACE 2.0 I/O ASIC specification (printed pages 149 to 156 and 181; pages 151 to 156 are the example source of the bus engine) | Read-only. The current level of the clock line. Reset not fixed (printed page 151). |
| 4 | `data_in` | established |  | published MACE 2.0 I/O ASIC specification (printed pages 149 to 156 and 181; pages 151 to 156 are the example source of the bus engine) | Read-only. The current level of the data line. Reset not fixed (printed page 151). |
| 3 | `clock_pin_override` | established |  | published MACE 2.0 I/O ASIC specification (printed pages 149 to 156 and 181; pages 151 to 156 are the example source of the bus engine) | One pulls the external clock line low; zero has no effect (printed page 151); resets to zero, table 79). |
| 2 | `data_pin_override` | established |  | published MACE 2.0 I/O ASIC specification (printed pages 149 to 156 and 181; pages 151 to 156 are the example source of the bus engine) | One pulls the external data line low; zero has no effect (printed page 151); resets to zero, table 79). |
| 1 | `fast_mode` | established |  | published MACE 2.0 I/O ASIC specification (printed pages 149 to 156 and 181; pages 151 to 156 are the example source of the bus engine) | One selects the 400 kHz data rate; zero selects the default 100 kHz (printed page 151); resets to zero, table 79). |
| 0 | `reset` | established |  | published MACE 2.0 I/O ASIC specification (printed pages 149 to 156 and 181; pages 151 to 156 are the example source of the bus engine) | One resets the interface's internal state machines; zero releases the reset (printed page 151); resets to zero, table 79). |

### Register `config_alias`

Labelled reserved in the register table, with the note that it aliases the configuration register above. Bits 5:0 only (established, printed page 150, table 76). The table gives no access type; rw here follows the alias note (inferred), and no write behaviour is specified (unknown; settled on a part by writing the alias and reading it and the configuration register back). This section records no access to it. Reset is the configuration register's, not given separately.

### Register `control`

Control and status, bits 7:0. Bits 0, 1 and 2 are read/write; bits 4, 5 and 7 are read-only status; bits 3 and 6 are reserved read-only, kept for compatibility with the VINO interface (established, printed page 150, table 77). Every bit resets to zero. The shipped IRIX video driver's transfer routines poll the status bits; it writes 1, 3 and 5 as commands, whose meanings the reading of the IRIX kernel's video driver infers.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `bus_error` | established |  | census: 13 sites, 4 routines | Read-only. One means a bus error (printed page 150). |
| 5 | `ack_missing` | established |  | census: 13 sites, 4 routines | Read-only. One means no acknowledgment was received; zero means one was (printed page 150). |
| 4 | `transfer_busy` | established |  | census: 13 sites, 4 routines | Read-only. One means a transfer is in progress; zero means done (printed page 150). |
| 2 | `hold` | established |  | census: 13 sites, 4 routines | One keeps the bus for more bytes. Zero is the last byte and releases the bus (printed page 150). |
| 1 | `direction` | established |  | census: 13 sites, 4 routines | One means read data; zero means write data (printed page 150). |
| 0 | `force_idle` | established |  | census: 13 sites, 4 routines | Written zero, forces the bus idle. Written one, has no effect. Read one means not idle, read zero means idle (printed page 150). |

### Register `data`

Bus data, bits 7:0, reset to zero (established, printed page 150, table 78). The register text says a write starts a write cycle when control bit 1 is one, and a read starts a new read cycle. Control bit 1 is one for read in table 77 (printed page 150), so the two tables disagree about the write case. The disagreement is not resolved here (see devices/mace_video_out/mace-video.md). The shipped IRIX video driver's read and write routines store the chip address byte and the register number byte through it and read it back after the transfer.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `byte` | established |  | census: 5 sites, 1 routines |  |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `BASE` | 0x1f330000 | established | published MACE 2.0 I/O ASIC specification (printed pages 149 to 156 and 181; pages 151 to 156 are the example source of the bus engine) | physical base of the two-wire interface block, sub-block 011 of the peripheral controller (printed page 181, table 92) |
