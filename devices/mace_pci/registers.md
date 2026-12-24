<!-- generated from devices/mace_pci/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 4f8ba0a40dc19c4aaf88ddd34b008b4f6dd8740eb8b097cee74a1ba4b1768a48 -->

# O2 MACE PCI host bridge control registers

MACE PCI control block: error capture, interrupt and error enables, read-buffer revision, and the configuration address and data ports. Offsets are from the block base (constant BASE). Only these six registers exist in the block, and they are not repeated across it (established, printed pages 161 and 181). A read of any other offset in the block returns 0xff in each byte position it covers, and a write to one is discarded (established, printed pages 161 and 162).

Unit `mace_pci`, macro prefix `MACE_PCI`.
Default source: published MACE 2.0 I/O ASIC specification (printed pages 161 to 165), public Linux MACE PCI accessor, and OpenBSD and NetBSD O2 MACE drivers.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `error_addr` | 0x0 | r | 32 |  |  | 0x0 (MACE 2.0 I/O ASIC specification, Table 83) | established | census: 5 sites, 4 routines |
| `error_flags` | 0x4 | rw | 32 |  |  | 0x6 (MACE 2.0 I/O ASIC specification, Table 84; the register summary on printed page 162 gives 0, so the whole-word reset is inferred (see README)) | established | census: 32 sites, 17 routines |
| `control` | 0x8 | rw | 32 |  |  | 0x0 (MACE 2.0 I/O ASIC specification, Table 85) | established | census: 9 sites, 5 routines |
| `rev` | 0xc | rw | 32 |  |  | unknown | established | census: 4 sites, 4 routines |
| `config_addr` | 0xcf8 | w | 32 |  |  | 0x0 (MACE 2.0 I/O ASIC specification, Table 82) | established | census: 15 sites, 6 routines |
| `config_data` | 0xcfc | rw | 32 |  |  | 0x0 (MACE 2.0 I/O ASIC specification, Table 82) | established | census: 25 sites, 6 routines |

### Register `error_addr`

Captured address of a PCI error. Valid only while one of the four Error Address Type flags, bits 16 to 19 of the error flags register, is set (established, printed page 162).

### Register `error_flags`

Error flags. Bits 23 to 31 and bit 4 clear when written as zero; writing one preserves them (established, printed page 162). Each of bits 28 to 31 has an address-valid partner at bits 16 to 19 (bit 28 with 16, through bit 31 with 19). Clearing an error bit also clears its partner. The error address then keeps its value but is invalid until another qualifying error (established, printed pages 162 and 163).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `master_abort` | established |  | census: 32 sites, 17 routines |  |
| 30 | `target_abort` | established |  | census: 32 sites, 17 routines |  |
| 29 | `data_parity` | established |  | census: 32 sites, 17 routines |  |
| 28 | `retry` | established |  | census: 32 sites, 17 routines |  |
| 27 | `illegal_host_transaction` | established |  | census: 32 sites, 17 routines | Read/write, Illegal Host Transaction (printed page 163, table 84). A bad transaction size may set it; the specification calls that result unexpected. |
| 26 | `system_error` | established |  | census: 32 sites, 17 routines |  |
| 25 | `interrupt_test` | established |  | census: 32 sites, 17 routines | Read/write interrupt test flag (printed page 163, table 84). Setting it sends one interrupt packet to CRIME. Revision 0 of the bridge clears it a clock later, so it always reads zero; revision 1, the MACE 2.0 bridge, leaves it set until software writes zero (printed page 162). |
| 24 | `parity` | established |  | census: 32 sites, 17 routines |  |
| 23 | `read_buffer_overrun` | established |  | census: 32 sites, 17 routines |  |
| 22 | `signaled_system_error` | established |  | census: 32 sites, 17 routines | Read-only, resets to 0 (printed page 163, table 84). The public Linux ip32 header calls bit 22 reserved. |
| 21 | `memory_space_addr` | established |  | census: 32 sites, 17 routines | Read-only. The failing access was to memory space (printed page 163, table 84). |
| 20 | `config_space_addr` | established |  | census: 32 sites, 17 routines | Read-only. The failing access was to configuration space (printed page 163, table 84). Stays set when bit 31 is cleared, invalid until the next error condition (printed page 162). |
| 19 | `master_abort_addr` | established |  | census: 32 sites, 17 routines | Error Address for Master Abort, read-only: set together with bit 31 and says the captured address belongs to a master abort (printed page 163). |
| 18 | `error_addr_target_abort` | established |  | census: 32 sites, 17 routines | Read-only. The captured error address belongs to a target abort (printed page 163, table 84). |
| 17 | `error_addr_data_parity` | established |  | census: 32 sites, 17 routines | Read-only. The captured error address belongs to a data parity error (printed page 163, table 84). |
| 16 | `error_addr_retry` | established |  | census: 32 sites, 17 routines | Read-only. The captured error address belongs to a retry error (printed page 163, table 84). |
| 4 | `signaled_target_abort` | established |  | census: 32 sites, 17 routines | Read/write, resets to 0; clears when written as zero (printed page 163, table 84). |
| 3:2 | `devsel_timing` | established |  | census: 32 sites, 17 routines | Read-only, resets to 1. 0 is fast, 1 medium, 2 slow (printed page 163, table 84). The public Linux ip32 header puts its DEVSEL mask at bits 7:6, not 3:2: questions/mace-register-conflicts.md. |
| 1 | `fast_back_to_back` | established |  | census: 32 sites, 17 routines | Read-only, resets to 1 (printed page 163, table 84). |
| 0 | `capable_66mhz` | established |  | census: 32 sites, 17 routines | Read-only, resets to 0 (printed page 163, table 84). |

### Register `control`

Enables for the PCI inputs (bits 0 to 7), SERR_N signalling (bit 8), parity-error response (bit 10) and the error interrupts (bits 24 to 31). Every bit resets to zero (established, printed pages 164 and 165, Table 85). Bit 9 is reserved on revision 0 and an arbiter control on revision 1. Input n of bits 0 to 7 reaches CRIME bit 8 plus n, and PCI error conditions reach CRIME bit 7 (established, printed page 179).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `error_enable` | established |  | census: 9 sites, 5 routines |  |
| 23:16 | `read_buffer_inval` | established |  | census: 9 sites, 5 routines | Bit 16 plus n selects read-buffer invalidation when PCI input n asserts. The bit-16 row names prefetch buffers for input 0, and the rows for bits 17 to 23 name all read buffers. The printed text keeps that split, and it is kept here pending review (printed pages 164 and 165). |
| 15 | `park_last_in_use` | established |  | census: 9 sites, 5 routines | PCI arbiter parking. Zero parks the bus grant on the host; one parks it on the last master in use (printed page 164, the PCI Control table). Reset zero. The published text gives no grant timing for either value. |
| 14 | `arb_n5` | established |  | census: 9 sites, 5 routines | Arbitration level for REQ_N[5], 0 round robin, 1 second priority of the fixed level (printed page 164, table 85). |
| 13 | `arb_n4` | established |  | census: 9 sites, 5 routines | Arbitration level for REQ_N[4], 0 round robin, 1 third priority of the fixed level (printed page 164, table 85). |
| 12 | `arb_n3` | established |  | census: 9 sites, 5 routines | Arbitration level for REQ_N[3], 0 round robin, 1 fourth priority of the fixed level (printed page 164, table 85). |
| 11 | `read_multiple` | established |  | census: 9 sites, 5 routines | Memory Read Multiple read-ahead. Set, a Memory Read Multiple may fetch the next 128-byte region when the master reads across a 128-byte boundary. Clear, Memory Read Multiple behaves like Memory Read and Memory Read Line (printed pages 158 and 164). |
| 10 | `parity_response` | established |  | census: 9 sites, 5 routines | Parity-error response enable (printed page 164). |
| 9 | `arb_n6` | established |  | census: 9 sites, 5 routines | Revision 1 only: arbitration level for REQ_N[6], 0 round robin, 1 first priority of the fixed level. Reserved read-only zero on revision 0 (printed page 164, table 85). |
| 8 | `serr_enable` | established |  | census: 9 sites, 5 routines | SERR_N signalling enable (printed page 164). |
| 7:0 | `irq_enable` | established |  | census: 9 sites, 5 routines |  |

### Register `rev`

Read-buffer flush and revision. Reads return 1 for MACE 2.0 and 0 for the first MACE, revision 1.0 (established, printed page 165). Any write requests buffer invalidation, whatever value it carries (established, printed page 165). Table 82 prints reset 0 for the register and table 86 prints "Rev. Info"; a read returns the revision, so no reset value applies.

### Register `config_addr`

Configuration address port, PCI mechanism 1, bus zero on the directly attached bus. Write-only, word accesses only (established, printed page 162, Table 82).

### Register `config_data`

Configuration data port. Accepts 8-, 16-, 24- or 32-bit data access. A missing device gives a master abort, and the specification gives no value to return for it (established, printed pages 161 to 163).

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `BASE` | 0x1f080000 | established | published MACE 2.0 I/O ASIC specification (printed pages 161 to 165), public Linux MACE PCI accessor, and OpenBSD and NetBSD O2 MACE drivers | physical base of the PCI control block (printed page 161) |
