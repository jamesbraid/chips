<!-- generated from devices/uv_gru/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 70fa64b4a99a55e0d004c55f633bc2ffcff253222d4477a1871e341c026ed0c2 -->

# UV global reference unit (GRU): chiplet memory map, handles and instruction word

The GRU is reached through memory-mapped handles, not a flat register file. Constants are the driver's layout numbers. Words are the handle and control-block dwords; positions come from the driver's bitfield structs read least-significant first within each 64-bit dword, which the driver's own comments and shift macros confirm for the control-block word and are otherwise inferred from the declared field order and widths under the x86-64 and ia64 ABIs. Role text paraphrases the driver and is inferred.

Unit `uv_gru`, macro prefix `UV_GRU`.
Default source: Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `CBE_DW7` | 64 | inferred | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers |
| `CB_DW0` | 64 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers |
| `CCH_DW0` | 64 | inferred | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers |
| `TFH_DW0` | 64 | inferred | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers |
| `TFH_DW2` | 64 | inferred | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers |
| `TFH_DW3` | 64 | inferred | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers |
| `TGH_DW0` | 64 | inferred | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers |
| `TGH_DW2` | 64 | inferred | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers |
| `TGH_DW3` | 64 | inferred | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers |

### Word `CBE_DW7`

Control block extended handle, dword 7: the hardware's view of the active control block.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `cbrexecstatus` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Bits: 0 abort occurred, 1 interrupt occurred, 2 pending, 3 queued, 4 TLB invalidate, 5 exception, 6 CB interrupt pending. |
| 55:52 | `cbrstate` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | 0 inactive, 1 idle, 2 PE check, 3 queued, 4 wait response, 5 interrupted, 6 to 9 interrupted or busy on a TLB miss, 10 request issue, 11 busy interrupt. |
| 51:32 | `ecause` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Bit mask of exception causes: bit 0 named RI in the driver (meaning not stated), 1 invalid instruction, 2 unmapped mode forbidden, 3 PE check data error, 4 IAA/GAA mismatch, 5 data segment limit, 6 OS-fatal TLB fault, 7 execution hardware error, 8 TLB hardware error, 9 and 10 request timeouts, 11 to 14 response errors, 15 address decode error, 16 to 18 data errors, 19 forced error. |
| 21:0 | `idef2upd` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Updated copy of the instruction's TRi0 data segment offset. |

### Word `CB_DW0`

First dword of a control block (the instruction word). Software fills dwords 1 to 7 first, then stores this one with the start bit set and flushes the line; the hardware overwrites status and substatus on completion. Positions agree with the driver's own shift macros for the low fields; the high fields follow the bitfield order.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `tlb_fault_color` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Toggles to distinguish successive TLB faults of one control block. |
| 61:58 | `isubstatus` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Substatus: low 3 bits are the message queue result (0 none, 1 overflow, 2 queue limit, 3 page overflow, 4 AMO nacked, 5 put nacked), bit 3 implicit abort active. |
| 57:56 | `istatus` | established |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Status written by the hardware, see CBS constants. |
| 53:32 | `tri0` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Data segment byte offset operand (idef2). The instruction struct and the hardware's copy in the control block extended handle declare 22 bits; the driver also defines an 18-bit mask, which no file of the v5.3 driver uses. The data segment is 32 KiB, so valid offsets fit 15 bits; what the unit does with higher bits set is unknown, a hub reference would settle it. |
| 31:24 | `exopc` | established |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Extended opcode: the atomic operation for the GAM opcodes. |
| 23:16 | `opc` | established |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Opcode, see the OP constants. |
| 14:13 | `iaa1` | established |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Access attribute of the second address. |
| 12:11 | `iaa0` | established |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Access attribute of the first address. |
| 10:8 | `xtype` | established |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Element type, see the XTYPE constants. |
| 3:1 | `ima` | established |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Instruction mode, a 3-bit field at word bits 3:1 (the driver's mask for it is 2 bits): field bit 0 delay read responses until status changes, bit 1 unmapped (bypass TLB, OS only), bit 2 interrupt on completion. |
| 0 | `icmd` | established |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Start: set when the instruction is issued. |

### Word `CCH_DW0`

Context configuration handle, dword 0: allocates control blocks and data segment to a context and routes its interrupts. Dword 1 is the control block allocation map (one bit per two blocks), dwords 2 to 5 eight 32-bit address space ids, dwords 6 and 7 eight 16-bit page size availability masks (bit n stands for page size code n of the TFH).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `dsr_allocation_map` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | One bit per 1 KiB data segment allocation unit. |
| 28 | `tfm_done_bit_enable` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Set TLB fault map done bits; the driver sets it only for the kernel context. |
| 27:24 | `cause` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | 1 to 12: region register write error, illegal opcode, invalid start, invalid allocation, invalid deallocation, invalid interrupt, handle busy, no CBRs to allocate, bad TFM config, CBR oversubscribed, DSR oversubscribed, CBR deallocation error. |
| 19:18 | `state` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | 0 inactive, 1 mapped, 2 active, 3 interrupted. |
| 17:16 | `status` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | 0 idle, 1 exception, 2 active. Software writes active to start; it polls until the value is no longer active. |
| 15:12 | `tlb_int_select` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Which of the 16 TLB interrupt configuration registers the context's faults use. |
| 11 | `tfm_fault_bit_enable` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Set TLB fault map fault bits: on for both the poll and the interrupt fault modes. |
| 10 | `tlb_int_enable` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Set when the user asks for TLB faults by interrupt. |
| 9 | `cb_int_enable` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Set only for the kernel context; taken to enable the completion interrupt of its control blocks. |
| 8:7 | `req_slice` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | The chosen request slice, 0 to 3. What a slice is in the hardware is unknown; a hub reference would settle it. |
| 6 | `req_slice_set_enable` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Set when a user has chosen a request slice for the context. |
| 5 | `unmap_enable` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Set by the driver only for the kernel context, whose instructions use unmapped mode; taken to permit that mode. |
| 4:2 | `opc` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | CCHOP opcode. |
| 1 | `delresp` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Named delayed response. The driver uses the bit as its lock on the handle (atomic test-and-set and clear), so it is set while the driver issues every CCH opcode and must hold what software writes. Its hardware effect is unknown; a hub reference would settle it. |
| 0 | `cmd` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Set together with status = active (the driver ORs 0x20001 into dword 0) to start the opcode. |

### Word `TFH_DW0`

TLB fault handle, dword 0. The OS reads the cause here after a TLB miss and issues an opcode to fill the TLB.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 51:48 | `ctxnum` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers |  |
| 43:32 | `indexway` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | TLB index and way to replace. |
| 30 | `cb_int` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers |  |
| 29:24 | `cause` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | 0 none, 1 TLB miss, 2 TLB modify, 3 to 6 hardware errors, 7 instruction exception, 8 uncorrectable error. |
| 22:20 | `state` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | 0 inactive, 1 idle, 2 miss user polling, 3 miss FMM, 4 hardware error, 5 write TLB, 6 restart CBR. |
| 17:16 | `status` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | 0 idle, 1 exception, 2 active. |
| 6:4 | `opc` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | TFHOP opcode. |
| 1 | `delresp` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Named delayed response; the driver does not set it. |
| 0 | `cmd` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Set together with status = active to start the opcode. |

### Word `TFH_DW2`

TLB fault handle, dword 2: the missing address space id on read, the fill address space id and attributes on write.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 58:57 | `gaa` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | See the GAA constants. |
| 56 | `dirty` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers |  |
| 55:32 | `fillasid` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers |  |
| 23:0 | `missasid` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers |  |

### Word `TFH_DW3`

TLB fault handle, dword 3: page frame and page size of the entry to write. Dword 1 holds the missing virtual address, dword 4 the virtual address to fill.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 52:48 | `pagesize` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Encoded size: 4k=0, 16k=1, 64k=2, 256k=3, 1m=4, 2m=5, 4m=6, 16m=7, 64m=8 (the driver's conversion macro). |
| 40:0 | `pfn` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Physical address shifted right by 12, whatever the page size. |

### Word `TGH_DW0`

TLB global handle, dword 0: used to flush GRU TLB entries after the kernel changes a mapping. Dword 1 is the virtual address, dword 4 the context bitmap.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 26:24 | `cause` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | 0 RR ECC, 1 TLB ECC, 2 LRU ECC, 3 PS ECC, 4 multiple error, 5 data error, 6 software force. |
| 22:20 | `state` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | 0 idle, 1 PE invalidate, 2 interrupt invalidate, 3 wait done, 4 restart context. |
| 17:16 | `status` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | 0 idle, 1 exception, 2 active. |
| 2 | `opc` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | 0 no-op, 1 invalidate. |
| 1 | `delresp` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Named delayed response; the driver's lock bit on the handle, set while it issues the invalidate, as in the CCH. |
| 0 | `cmd` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Set together with status = active to start the opcode. |

### Word `TGH_DW2`

TLB global handle, dword 2.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 48 | `global` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers |  |
| 36:32 | `pagesize` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Page size code, as in the TFH. |
| 23:0 | `asid` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers |  |

### Word `TGH_DW3`

TLB global handle, dword 3: address mask and the count of pages to purge.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 57:48 | `n` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Number of pages to purge minus one; the driver caps the number at 1024. |
| 38:0 | `vaddrmask` | inferred |  | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers |  |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `CACHE_LINE` | 0x40 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GRU cache line, and the unit of data segment indexing. |
| `CBE_BASE` | 0x4010000 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Offset of the control block extended handles. |
| `CBR_AU_SIZE` | 0x2 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Control blocks per allocation unit. |
| `CBS_ACTIVE` | 0x2 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Control block status: executing. |
| `CBS_CALL_OS` | 0x3 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Control block status: needs operating system help (a TLB miss). |
| `CBS_EXCEPTION` | 0x1 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Control block status: terminated with an exception. |
| `CBS_IDLE` | 0x0 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Control block status: idle. |
| `CB_BASE` | 0x0 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Control blocks start at the segment base, one per handle stride. |
| `CCHOP_ALLOCATE` | 0x2 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | CCH opcode: allocate control blocks and data segment. |
| `CCHOP_DEALLOCATE` | 0x4 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | CCH opcode: release the resources. |
| `CCHOP_INTERRUPT` | 0x3 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | CCH opcode: interrupt the context. |
| `CCHOP_INTERRUPT_SYNC` | 0x5 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | CCH opcode: interrupt and wait. |
| `CCHOP_START` | 0x1 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | CCH opcode: start the context. |
| `CCH_BASE` | 0x4020000 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Offset of the context configuration handles. |
| `CHIPLETS_PER_HUB` | 0x2 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Chiplets per hub; chiplet address is base plus chiplet size times (2 times pnode plus chiplet). |
| `CHIPLET_SIZE` | 0x8000000 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Bytes of address space per GRU chiplet (128 MiB). |
| `DSR_AU_BYTES` | 0x400 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Allocation unit of data segment space. |
| `DS_BASE` | 0x20000 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Data segment offset within a user segment. |
| `EOP_ERR_ADD` | 0x4 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMERR extended opcode: add the value to memory. |
| `EOP_ERR_AND` | 0x2 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMERR extended opcode: logical AND with memory. |
| `EOP_ERR_CSWAP` | 0x8 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMERR extended opcode: compare with operand 2, write operand 1 on a match. |
| `EOP_ERR_EPOLL` | 0x9 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMERR extended opcode: poll for equality. |
| `EOP_ERR_NPOLL` | 0xa | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMERR extended opcode: poll for inequality. |
| `EOP_ERR_OR` | 0x1 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMERR extended opcode: logical OR with memory. |
| `EOP_ERR_SWAP` | 0x0 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMERR extended opcode: exchange the argument and memory. |
| `EOP_ERR_XOR` | 0x3 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMERR extended opcode: logical XOR with memory. |
| `EOP_ER_ADD` | 0x4 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMER extended opcode: add the value to memory. |
| `EOP_ER_AND` | 0x2 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMER extended opcode: logical AND with memory. |
| `EOP_ER_CADD` | 0xc | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMER extended opcode: the name reads compare-add but the driver comment says queue check of operand 1 times 64 bytes; the two disagree and no driver file read issues it; unknown, a hub reference would settle it. |
| `EOP_ER_CSWAP` | 0x8 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMER extended opcode: compare with operand 2, write operand 1 on a match. |
| `EOP_ER_OR` | 0x1 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMER extended opcode: logical OR with memory. |
| `EOP_ER_SWAP` | 0x0 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMER extended opcode: exchange the argument and memory. |
| `EOP_ER_XOR` | 0x3 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMER extended opcode: logical XOR with memory. |
| `EOP_IRR_CLR` | 0x2 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMIRR extended opcode: registered fetch and clear. |
| `EOP_IRR_DEC` | 0x7 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMIRR extended opcode: registered fetch and decrement. |
| `EOP_IRR_DECZ` | 0xf | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMIRR extended opcode: registered fetch and decrement, update on zero. |
| `EOP_IRR_FETCH` | 0x1 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMIRR extended opcode: registered fetch of memory. |
| `EOP_IRR_INC` | 0x5 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMIRR extended opcode: registered fetch and increment. |
| `EOP_IR_CLR` | 0x2 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMIR extended opcode: fetch and clear. |
| `EOP_IR_DEC` | 0x7 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMIR extended opcode: fetch and decrement. |
| `EOP_IR_FETCH` | 0x1 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMIR extended opcode: plain fetch of memory. |
| `EOP_IR_INC` | 0x5 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMIR extended opcode: fetch and increment. |
| `EOP_IR_QCHK1` | 0xd | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMIR extended opcode: queue check, 64-byte message. |
| `EOP_IR_QCHK2` | 0xe | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMIR extended opcode: queue check, 128-byte message. |
| `EOP_XR_CSWAP` | 0xb | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | GAMXR extended opcode: masked compare exchange. |
| `GAA_MMIO` | 0x1 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | TLB entry global address attribute: MMIO. |
| `GAA_NCRAM` | 0x2 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | TLB entry global address attribute: noncoherent RAM. |
| `GAA_RAM` | 0x0 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | TLB entry global address attribute: RAM. |
| `GAA_REGISTER` | 0x3 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | TLB entry global address attribute: registers. |
| `GRU_PADDR_SHIFT` | 0xc | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Shift for the page frame field of a TLB dropin; not the actual page size. |
| `GSEG_PAGESIZE` | 0x40000 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Size of the user mapping of one segment: control blocks then data segment. |
| `GSEG_STRIDE` | 0x400000 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Distance between the user segments (one per context) from the chiplet base. |
| `HANDLE_BYTES` | 0x40 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Meaningful bytes per handle. |
| `HANDLE_STRIDE` | 0x100 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Distance between consecutive handles of one kind; each handle uses the first 64 bytes. |
| `IAA_MMIO` | 0x1 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Access attribute: noncoherent memory-mapped I/O. |
| `IAA_NCRAM` | 0x2 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Access attribute: noncoherent RAM. |
| `IAA_RAM` | 0x0 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Access attribute: coherent RAM. |
| `IAA_REGISTER` | 0x3 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Access attribute: memory-mapped registers. |
| `MCS_BASE` | 0x4000000 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Offset of the handle area (the memory control section) inside a chiplet. |
| `NUM_CB` | 0x80 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Control blocks per chiplet (and CBE and TFH handles). |
| `NUM_CCH` | 0x10 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Contexts per chiplet (one context configuration handle each). |
| `NUM_DSR_BYTES` | 0x8000 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Data segment bytes per chiplet. |
| `NUM_TFM` | 0x10 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | TLB fault maps per chiplet, one per cpu core of the blade. |
| `NUM_TGH` | 0x18 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | TLB global handles per chiplet. |
| `OP_BCOPY` | 0x1 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Block copy. |
| `OP_BSTORE` | 0xe | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Block store. |
| `OP_GAMER` | 0xc | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Atomic operation with explicit operands. |
| `OP_GAMERR` | 0xd | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Registered atomic operation with explicit operands. |
| `OP_GAMIR` | 0xa | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Atomic operation with implicit operands. |
| `OP_GAMIRR` | 0xb | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Registered atomic operation with implicit operands. |
| `OP_GAMXR` | 0x9 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Masked compare exchange (arithmetic unit). |
| `OP_IVLOAD` | 0x3 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Indirect vector load. |
| `OP_IVSET` | 0x7 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Indirect vector set. |
| `OP_IVSTORE` | 0x5 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Indirect vector store. |
| `OP_MESQ` | 0x8 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Message queue operation. |
| `OP_NOP` | 0x0 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Instruction opcode. |
| `OP_VFLUSH` | 0xf | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Vector flush. |
| `OP_VLOAD` | 0x2 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Vector load. |
| `OP_VSET` | 0x6 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Vector set. |
| `OP_VSTORE` | 0x4 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Vector store. |
| `SUPPORTED_BELOW_HUB_REVISION` | 0x5 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | The Linux driver runs the GRU only on hubs with software revision below 5 (UV1 and UV2); UV3 and later never use this driver. |
| `TFHOP_EXCEPTION` | 0x4 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | TFH opcode: fail the control block with an exception. |
| `TFHOP_NOOP` | 0x0 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | TFH opcode. |
| `TFHOP_RESTART` | 0x1 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | TFH opcode: restart the control block. |
| `TFHOP_USER_POLLING_MODE` | 0x7 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | TFH opcode: user polling mode. |
| `TFHOP_WRITE_ONLY` | 0x2 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | TFH opcode: write the TLB entry, do not restart. |
| `TFHOP_WRITE_RESTART` | 0x3 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | TFH opcode: write the TLB entry and restart. |
| `TFH_BASE` | 0x4018000 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Offset of the TLB fault handles. |
| `TFM_BASE` | 0x4000000 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Offset of the TLB fault maps, one per cpu core. |
| `TGHOP_TLBINV` | 0x1 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | TGH opcode: invalidate TLB entries. |
| `TGH_BASE` | 0x4008000 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Offset of the TLB global handles. |
| `XTYPE_B` | 0x0 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Transfer element: byte. |
| `XTYPE_CL` | 0x6 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Transfer element: one 64-byte cache line. |
| `XTYPE_DW` | 0x3 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Transfer element: 8 bytes. |
| `XTYPE_S` | 0x1 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Transfer element: 2 bytes. |
| `XTYPE_W` | 0x2 | established | Linux v5.3 SGI GRU driver (GPL): handle, instruction and architecture headers | Transfer element: 4 bytes. |
