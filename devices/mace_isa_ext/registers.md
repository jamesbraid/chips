<!-- generated from devices/mace_isa_ext/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 3d5f89dc9f783d6852fffd792affe9fe758e430acb5cf33abc37bb99948e2c25 -->

# O2 MACE external ISA space: parallel port, ECP registers and calendar clock

The external ISA space of MACE: the Centronics/EPP parallel port first, the ECP1284 registers 32 KiB above it, the two 16550-compatible serial ports 64 KiB and 96 KiB above it (mace_uart) and the Dallas calendar clock 128 KiB above it (specification table 68, printed page 133). Offsets are from the block base (constant BASE). Each 8-bit register occupies a 256-byte slice, one register per slice. The clock code and Linux address it at byte lane 7 of the slice, the IRIX parallel-port driver at lane 0 (devices/mace/README.md, Byte order). This unit lists the registers the shipped code reaches by constant address, with the access direction the code uses: the specification calls each range read/write and prints no per-register table. The calendar clock register names are the register numbers of the DS1685 header that Linux uses for the same device, inferred from the shipped routines calling the part a Dallas clock; the register number is the offset divided by 0x100.

Unit `mace_isa_ext`, macro prefix `MACE_ISA_EXT`.
Default source: census: loads and stores in the shipped binaries (devices/mace/census/); MACE I/O ASIC Specification, chip revision 2.0, table 68.

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `parallel` | 0x0 | w | 8 |  |  | unknown | established | census: 18 sites, 6 routines |
| `parallel_100` | 0x100 | r | 8 |  |  | unknown | established | census: 27 sites, 9 routines |
| `parallel_200` | 0x200 | rw | 8 |  |  | unknown | established | census: 59 sites, 10 routines |
| `parallel_300` | 0x300 | rw | 8 |  |  | unknown | established | census: 46 sites, 7 routines |
| `parallel_400` | 0x400 | rw | 8 |  |  | unknown | established | census: 41 sites, 6 routines |
| `ecp1284_8200` | 0x8200 | rw | 8 |  |  | unknown | established | census: 46 sites, 10 routines |
| `rtc_secs` | 0x20000 | rw | 8 |  |  | unknown | established | census: 6 sites, 3 routines |
| `rtc_secs_alarm` | 0x20100 | w | 8 |  |  | unknown | established | census: 1 sites, 1 routines |
| `rtc_mins` | 0x20200 | rw | 8 |  |  | unknown | established | census: 7 sites, 4 routines |
| `rtc_mins_alarm` | 0x20300 | w | 8 |  |  | unknown | established | census: 1 sites, 1 routines |
| `rtc_hrs` | 0x20400 | rw | 8 |  |  | unknown | established | census: 7 sites, 4 routines |
| `rtc_hrs_alarm` | 0x20500 | w | 8 |  |  | unknown | established | census: 1 sites, 1 routines |
| `rtc_wday` | 0x20600 | rw | 8 |  |  | unknown | established | census: 6 sites, 3 routines |
| `rtc_mday` | 0x20700 | rw | 8 |  |  | unknown | established | census: 7 sites, 4 routines |
| `rtc_month` | 0x20800 | rw | 8 |  |  | unknown | established | census: 7 sites, 4 routines |
| `rtc_year` | 0x20900 | rw | 8 |  |  | unknown | established | census: 6 sites, 3 routines |
| `rtc_ctrl_a` | 0x20a00 | rw | 8 |  |  | unknown | established | census: 86 sites, 24 routines |
| `rtc_ctrl_b` | 0x20b00 | rw | 8 |  |  | unknown | established | census: 22 sites, 5 routines |
| `rtc_ctrl_c` | 0x20c00 | r | 8 |  |  | unknown | established | census: 4 sites, 4 routines |
| `rtc` | 0x20e00 | rw | 8 |  |  | unknown | established | census: 5 sites, 3 routines |
| `rtc_century` | 0x24800 | rw | 8 |  |  | unknown | established | census: 6 sites, 3 routines |
| `rtc_mday_alarm` | 0x24900 | w | 8 |  |  | unknown | established | census: 1 sites, 1 routines |
| `rtc_ext_ctrl_4a` | 0x24a00 | rw | 8 |  |  | unknown | established | census: 34 sites, 10 routines |
| `rtc_ext_ctrl_4b` | 0x24b00 | rw | 8 |  |  | unknown | established | census: 28 sites, 6 routines |

### Register `parallel`

### Register `parallel_100`

### Register `parallel_200`

### Register `parallel_300`

### Register `parallel_400`

### Register `ecp1284_8200`

### Register `rtc_secs`

### Register `rtc_secs_alarm`

### Register `rtc_mins`

### Register `rtc_mins_alarm`

### Register `rtc_hrs`

### Register `rtc_hrs_alarm`

### Register `rtc_wday`

### Register `rtc_mday`

### Register `rtc_month`

### Register `rtc_year`

### Register `rtc_ctrl_a`

### Register `rtc_ctrl_b`

### Register `rtc_ctrl_c`

### Register `rtc`

### Register `rtc_century`

### Register `rtc_mday_alarm`

### Register `rtc_ext_ctrl_4a`

### Register `rtc_ext_ctrl_4b`

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `BASE` | 0x1f380000 | established | census: loads and stores in the shipped binaries (devices/mace/census/); MACE I/O ASIC Specification, chip revision 2.0, table 68 | physical base of the external ISA I/O space (specification address map, printed page 181) |
| `ECP_BASE` | 0x1f388000 | established | census: loads and stores in the shipped binaries (devices/mace/census/); MACE I/O ASIC Specification, chip revision 2.0, table 68 | ECP1284 parallel port registers, at the ISA base plus 0x8000 (printed page 133) |
| `REG_STRIDE` | 0x100 | established | census: loads and stores in the shipped binaries (devices/mace/census/); MACE I/O ASIC Specification, chip revision 2.0, table 68 | each external 8-bit register occupies a 256-byte slice (printed page 133) |
| `RTC_BASE` | 0x1f3a0000 | established | census: loads and stores in the shipped binaries (devices/mace/census/); MACE I/O ASIC Specification, chip revision 2.0, table 68 | external Dallas calendar clock, at the ISA base plus 0x20000 (printed page 133); its register contents are in the clock's own contract |
