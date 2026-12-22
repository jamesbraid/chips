<!-- generated from devices/bedrock/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 42fffc78d6b2a47998b14d024a01558a6ec4737cb10155f5b1418b07a3d764d9 -->

# Bedrock (node controller), Origin 3000 family

Offsets and widths are established: a load or store in the cited routine reaches that offset with that width. Names are inferred, from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named. Constants are masks and values the code applies; their meaning is not read. Reset values are unknown throughout. Bedrock offsets: bits 23:0 of the window address the code forms; the window literals sit 0x1000000 above them, so add 0x1000000 for the offset the kernel uses. The code reaches some registers through the node-indexed alias (node number << 33, bit 23 set); those census offsets are folded onto the local alias, offset - 0x800000, where the same register is [I]. Example: the network-interface error word the code forms as 0xe80100 is 0x680100, where it reads its neighbours (0x680108 to 0x680120) directly. This unit lists only the census rows no sibling Bedrock unit models: the second processor interface, three registers only the boot code reaches, and the boot-space rows. A census row at an offset a sibling unit names is left out and its evidence stays in the census tables, so each offset has one name.

Unit `bedrock`, macro prefix `BEDROCK`.
Default source: census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| bedrock_boot_space | byte | Registers reached through the boot-space window. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `pi1_cpu_protect` | 0x200000 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_io_protect` | 0x200010 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_region_present` | 0x200018 | w | 64 |  |  | unknown | established | census: 5 sites, 5 routines |
| `pi1_calias_size` | 0x200028 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_crb_scale_factor` | 0x200038 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_cpu_present_a` | 0x200040 | r | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `pi1_cpu_present_b` | 0x200048 | r | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `pi1_cpu_enable_a` | 0x200050 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_cpu_enable_b` | 0x200058 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_int_pend_mod` | 0x200090 | w | 64 |  |  | unknown | established | census: 7 sites, 6 routines |
| `pi1_int_pend0` | 0x200098 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_int_mask0_a` | 0x2000a8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_int_mask1_a` | 0x2000b0 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_int_mask0_b` | 0x2000b8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_int_mask1_b` | 0x2000c0 | rw | 64 |  |  | unknown | established | census: 5 sites, 2 routines |
| `pi1_cc_mask` | 0x2000e8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_int_pend1_remap` | 0x2000f0 | rw | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `pi1_rt_compare_a` | 0x200108 | w | 64 |  |  | unknown | established | census: 3 sites, 3 routines |
| `pi1_rt_compare_b` | 0x200110 | w | 64 |  |  | unknown | established | census: 3 sites, 3 routines |
| `pi1_rt_int_en_a` | 0x200140 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_rt_int_en_b` | 0x200148 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_prof_int_en_a` | 0x200150 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_prof_int_en_b` | 0x200158 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_err_int_pend` | 0x200400 | rw | 64 |  |  | unknown | established | census: 3 sites, 2 routines |
| `pi1_err_int_mask_a` | 0x200408 | rw | 64 |  |  | unknown | established | census: 5 sites, 1 routines |
| `pi1_err_int_mask_b` | 0x200410 | rw | 64 |  |  | unknown | established | census: 5 sites, 1 routines |
| `pi1_err_stack_addr_a` | 0x200418 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_err_stack_addr_b` | 0x200420 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_err_stack_size` | 0x200428 | r | 64 |  |  | unknown | established | census: 4 sites, 2 routines |
| `pi1_err_status0_a_clr` | 0x200438 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_err_status1_a_clr` | 0x200448 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_err_status0_b_clr` | 0x200458 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_err_status1_b_clr` | 0x200468 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_spurious_hdr_0` | 0x2004c8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_spurious_hdr_1` | 0x2004d0 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `reg_210000` | 0x210000 | w | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `reg_4002c8` | 0x4002c8 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `reg_682008` | 0x682008 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `boot_space_off_000064` | 0x64 | r | 32 |  | bedrock_boot_space | unknown | established | census: 2 sites, 1 routines |
| `boot_space_off_000078` | 0x78 | r | 64 |  | bedrock_boot_space | unknown | established | census: 2 sites, 2 routines |
| `boot_space_off_000080` | 0x80 | r | 64 |  | bedrock_boot_space | unknown | established | census: 1 sites, 1 routines |
| `boot_space_off_00008c` | 0x8c | r | 32 |  | bedrock_boot_space | unknown | established | census: 1 sites, 1 routines |
| `boot_space_off_00009c` | 0x9c | r | 32 |  | bedrock_boot_space | unknown | established | census: 1 sites, 1 routines |
| `boot_space_off_0000a0` | 0xa0 | r | 32 |  | bedrock_boot_space | unknown | established | census: 2 sites, 2 routines |
| `boot_space_off_0000a4` | 0xa4 | r | 32 |  | bedrock_boot_space | unknown | established | census: 2 sites, 2 routines |

### Register `pi1_cpu_protect`

### Register `pi1_io_protect`

### Register `pi1_region_present`

### Register `pi1_calias_size`

### Register `pi1_crb_scale_factor`

### Register `pi1_cpu_present_a`

### Register `pi1_cpu_present_b`

### Register `pi1_cpu_enable_a`

### Register `pi1_cpu_enable_b`

### Register `pi1_int_pend_mod`

### Register `pi1_int_pend0`

### Register `pi1_int_mask0_a`

### Register `pi1_int_mask1_a`

### Register `pi1_int_mask0_b`

### Register `pi1_int_mask1_b`

### Register `pi1_cc_mask`

### Register `pi1_int_pend1_remap`

### Register `pi1_rt_compare_a`

### Register `pi1_rt_compare_b`

### Register `pi1_rt_int_en_a`

### Register `pi1_rt_int_en_b`

### Register `pi1_prof_int_en_a`

### Register `pi1_prof_int_en_b`

### Register `pi1_err_int_pend`

### Register `pi1_err_int_mask_a`

### Register `pi1_err_int_mask_b`

### Register `pi1_err_stack_addr_a`

### Register `pi1_err_stack_addr_b`

### Register `pi1_err_stack_size`

### Register `pi1_err_status0_a_clr`

### Register `pi1_err_status1_a_clr`

### Register `pi1_err_status0_b_clr`

### Register `pi1_err_status1_b_clr`

### Register `pi1_spurious_hdr_0`

### Register `pi1_spurious_hdr_1`

### Register `reg_210000`

### Register `reg_4002c8`

### Register `reg_682008`

### Register `boot_space_off_000064`

### Register `boot_space_off_000078`

### Register `boot_space_off_000080`

### Register `boot_space_off_00008c`

### Register `boot_space_off_00009c`

### Register `boot_space_off_0000a0`

### Register `boot_space_off_0000a4`

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `BOOT_SPACE_OFF_000064_B_15_0` | 0xffff | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `BOOT_SPACE_OFF_000064_B_8_0` | 0x1ff | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI1_INT_PEND_MOD_V_100` | 0x100 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI1_INT_PEND_MOD_V_64` | 0x64 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
