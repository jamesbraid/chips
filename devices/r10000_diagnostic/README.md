# R10000 family Diagnostic register (CP0 register 22)

This page covers the CP0 register 22 of the MIPS R10000 family, the branch diagnostic register: its field positions as the R10000 and R12000 manuals give them, the R12000 changes, what the Linux driver does with it, and what is unknown for the R14000 and R16000. The constants are in [devices/r10000_diagnostic/registers.toml](registers.toml), generated to [devices/r10000_diagnostic/registers.md](registers.md). Nothing here was read from silicon or from a running machine.

Also searched as: CP0 register 22, branch diagnostic register, branch prediction table, BPT, branch return cache, BRC, BTAC, branch target address cache, global history, ghistory, R12K branch diagnostic, `r12k_bdiag`, ITLB miss counter, branch prediction mode.

The family covers the R10000, R12000, R14000 and R16000. The identity word that tells the R14000 from the R16000 is in [devices/r10000_identity/README.md](../r10000_identity/README.md).

## Sources and grades

- NEC, *VR10000 Series 64-/32-bit Microprocessor User's Manual*, fourth edition, March 2001, U10278EJ4V0UM00. The register is described on printed pages 235 to 237. Cited below as "the NEC manual". Established means that manual states the fact for the part it names.
- MIPS, *R10000 Microprocessor User's Manual*, Version 2.0 of October 10, 1996, Library key `r10000-users-manual-2.0`. Cited below as "the R10000 manual". Its errata paragraph and cold-reset list were checked against printed pp. 261-262 and p. 336.
- Linux `arch/mips/include/asm/mipsregs.h` and `arch/mips/kernel/cpu-probe.c` at commit `db2ddb87143519e20a95aa36c60b36107b736a58`, read in full for the register names and the init code. Inferred means a driver's use of a bit is established, not a statement of what the part does.

The NEC page numbers and field positions were re-read against the manual: Figure 11-21 is on printed p. 235, Table 11-18 on p. 236 and the R12000 additions on p. 237 (printed and PDF page numbers agree).

## Fields on the R10000

- **BPOp, bits 1:0.** The branch-table operation. Established as a field (NEC manual, pp. 235-236); whether it is writable is in [Access conflict](#access-conflict-in-the-manual).
- **BPIdx, bits 11:3.** The branch-table index, given as virtual address bits 11:3. Established (NEC manual, pp. 235-236).
- **BPState, bits 15:14.** The branch state, read and written through the table operation. Established as a field (NEC manual, pp. 235-236); see [Access conflict](#access-conflict-in-the-manual).
- **BPMode, bits 17:16.** The branch mode. Read-write, reset to 00. Established (NEC manual, pp. 235-236).
- **DBRC, bit 22.** Set disables the branch return cache. Established as a field (NEC manual, pp. 235-236); whether software can set it is unknown (see [Access conflict](#access-conflict-in-the-manual)). The Linux header names it `R10K_DIAG_D_BRC`.
- **Other fields.** The manual describes further fields that report branch-stack, branch-return-cache and ITLB-miss state. Reserved bits read zero and must be written as zero. Established (NEC manual, pp. 235-236).
- **Scope.** The manual calls the register local and says it is subject to change without notice. Established (NEC manual, p. 235).

## Changes on the R12000

- **BPIdx widens to bits 13:3.** Established (NEC manual, pp. 235-237).
- **Global history, bits 26:23.** Bit 26 selects all eight history bits. When bit 26 is clear, bits 25:23 give the count. Established (NEC manual, pp. 235-237). The Linux header names bit 26 `R10K_DIAG_E_GHIST`.
- **Branch target address cache, bit 27.** Set disables it. Established (NEC manual, pp. 235-237). The Linux header names it `R10K_DIAG_D_BTAC`.

## Access conflict in the manual

The R10000 manual's errata paragraph for the register says all fields are read-only and every write is ignored, then calls BPMode read-write (printed pp. 261-262). The same section's read sequence writes the index and operation with `mtc0` and says BPState holds the state for a table write, and NEC Table 11-18 marks only BPMode read-write. NEC's third edition of May 1998 (U10278EJ3V0UM00) prints the errata sentence on printed p. 267; the later fourth edition, cited here, has no such sentence in its register section (printed pp. 235-237) and calls only ITLBM read-only. Established. Dropping the sentence does not say which fields a write changes. SGI's own register-field description for the IP27 PROM marks every field of the register read-write, including the ITLB-miss counter that the manual calls read-only, so it does not separate the fields either (inferred from software, IRIX 6.5.7 source). Reading these together:

- **BPMode** read-write. Established (both manuals).
- **BPOp, BPIdx, BPState** writable, because the manual's own access sequence needs it. Inferred; the errata sentence contradicts it. Unknown on silicon. A write-and-readback test on a part would settle it.
- **DBRC** and, on the R12000, **bits 27:23**: the errata sentence would make DBRC read-only. IRIX writes bits 27:23 (established; see [R14000 and R16000](#r14000-and-r16000)), which suggests they are writable. Linux writes only bit 26. A write-and-readback test settles all of these.
- **Status fields** (ITLBM, BSIdx, BRCV, BRCW, BRCH, MP): read-only. Established by the R10000 errata sentence; NEC Table 11-18 says so explicitly only for ITLBM.

## R14000 and R16000

No cited manual describes the Diagnostic register on the R14000 or R16000. What is known comes from the Linux driver and from an assumption.

- **Driver use (inferred).** Linux ORs bit 26 (`R10K_DIAG_E_GHIST`) into the register at init on the R12000 and, in the shared branch for implementation `0x0f`, on the R14000 and R16000 alike (cpu-probe.c, lines 1225 to 1251). Implementation `0x0f` with a revision major above 2 is the R16000 (see [devices/r10000_identity/README.md](../r10000_identity/README.md)). This is established. It shows the driver's intent, not that the part honours the bit.
- **IRIX 6.5.30 writes the R12000 control bits on implementation `0x0f` too (established for the code, from disassembly; inferred for the part).** In the IP35 kernel's `os.a` member `subr.o`, the handler `_debug_sanity` runs when the branch-diagnostic tunable (`r12k_bdiag`) changes. It masks the new value to `0x0f830000` (bits 27:23 and 17:16; `lui 0xf83` at `0xc54`), then for every enabled processor whose PRId implementation is `0x0e` or `0x0f` (`beq` at `0xca4` and `bne` at `0xd0c`, after the `li` at `0xca0` and `0xd08`) it reads Diagnostic (`read_branch_diag`, call at `0xd14`), keeps the bits outside the mask (`0xf07cffff`, `0xd1c` to `0xd28`), ORs in the new value and writes the result back (`write_branch_diag`, call at `0xd30`). The accessors are one `mfc0` and one `mtc0` of CP0 register 22 (`kernel.o` `0x23270` and `0x2327c`). So IRIX treats an R14000 and an R16000 as having the R12000's bits 27:23 (BTAC disable and history control) and BPMode 17:16. That is established, not proof the part keeps them. Four more `kernel.o` routines (`branch_prediction_off`, `_on`, `_taken`, `_fwd_not_taken`, `0x23288` to `0x232ec`) set only BPMode (values 1, 0, 2, 3 in bits 17:16) and leave the other bits alone; nothing in the object calls them. The tunable's shipped value is 0 in the IP27 and IP30 linked kernels (`r12k_bdiag` at `0xc0000000014cadf8` and `0xa8000000204a7460`, read from the data section); the IP35 default is not in the held objects. The IRIX 6.5.7 source defines the tunable once, for every platform, with default 0 and an upper bound of `0x0f800000` (bits 27:23), so the shipped IP35 value is zero unless a system file overrides it (established, source; the IP35 data section was not read). No path in the held IP35 objects reads back a written value and compares it.
- **Layout assumption (inferred).** Assuming the R16000 keeps the R12000 layout, its writable control fields would be BPOp 1:0, BPIdx 13:3, BPState 15:14, BPMode 17:16, DBRC 22, global history 26:23 and branch target address cache disable 27. The only support is that Linux sets bit 26 with the R12000 name on implementation `0x0e` and `0x0f`. Linux defines bit 27 (`R10K_DIAG_D_BTAC`) but never writes it, so the driver says nothing about bit 27 or the other fields on the later parts. No software seen writes DBRC (IRIX masks bit 22 out), so its writability under that layout is unknown, not inferred.
- **Not established.** Whether the R14000 keeps the R12000 layout is not settled by any cited source either.

## Unknown, and what would settle it

- **Writable bits on every part.** Which of BPOp, BPIdx, BPState, DBRC and the R12000 bits 27:23 a write changes, given the manual's contradictory text ([Access conflict](#access-conflict-in-the-manual)). Settled by a write-and-readback test on an R10000 and an R12000 part.
- **R16000 writable bits.** Which bits software can change, and which read back as stored. Settled by the R16000 processor manual, or by a write-and-readback test on an R16000 part that compares only the bits the R12000 layout names.
- **R16000 branch-table index width.** Whether the index is 11 bits (13:3, as on the R12000) or narrower. Settled by the R16000 manual, or by the same readback test, which exposes the index width.
- **R16000 reset value.** A read taken after firmware has written the register is not a reset value. Settled only by a read taken at reset, before any firmware write, on an R16000 part. Public sources give no reset value for this register on the R14000 or R16000.
- **R14000 layout.** Whether the R14000 keeps the R12000 layout. No R14000 manual is in the Library (searched by title on 2026-12-17). Settled by an R14000 processor manual.

## What shipped code writes

Every access to CP0 register 22 in the held images was found by scanning all executable sections for `mfc0`, `mtc0`, `dmfc0` and `dmtc0` of register 22. The scan included the compressed segments of the IP27 6.156, IP35 6.210 and IO6 6.156 PROMs and the three CPU PROM payloads (IP19, IP21, IP25) of the 1996 IO4 PROM 4.21. Established for all of it (disassembly, not a hardware measurement).

- **IRIX 6.5.30 IP27 and IP30 kernels.** One read routine, one write routine and four setters that change BPMode only (bits 17:16 read, cleared and set to 1, 0, 2 or 3 for `branch_prediction_off`, `_on`, `_taken` and `_fwd_not_taken`). The only writer of other bits is the `r12k_bdiag` handler described above, which touches the bits in `0x0f830000` and keeps the rest. In the IP27 kernel the machine-level reset routine (`mlreset`) calls one of the four setters according to a kernel variable (`r10k_bpmode`, zero in the shipped image, which selects `_on`, BPMode 0; values 1, 2 and 3 select `_fwd_not_taken`, `_off` and `_taken`) at its end, for the first processor (argument zero, after the master set-up) and for every later one (nonzero argument, which skips the set-up and goes straight to the dispatch). The dispatch has no other guard (established, disassembly of the IP27 kernel `mlreset` at `0xc0000000000260e0`, the dispatch at `0x26158` and `0x26184`; the argument's meaning matches the public IRIX 6.5.7 source). Earlier in the same routine it clears performance counters 2 and 3 when the processor implementation is `0x0e` or `0x0f`. Nothing in the IP30 kernel calls the four setters. No path writes BPOp, BPIdx, BPState or DBRC, and no other bit of the register is written.
- **IRIX 6.5.30 IP35 kernel.** In the `IP35boot` objects and archives the only writes of register 22 are in `kernel.o`: `write_branch_diag` and the four BPMode setters described under [R14000 and R16000](#r14000-and-r16000). The `r12k_bdiag` handler's call in `os.a` member `subr.o` (`0xd30`) is the only relocation against `write_branch_diag`, and no relocation names a setter, so unlike the IP27 kernel nothing here calls them (established, instruction scan and relocation tables).
- **PROMs.** The IP27 and IP35 PROMs each hold one 64-bit move to and from register 22 as an entry in a table of per-register accessors (one entry for every CP0 register number), not a use specific to this register. In the IP35 PROM (build 6.210) all twelve calls to the read accessor pass a constant, 9, 12, 13, 15, 16 or 30, and both calls to the write accessor pass 9 and 12; no call passes 22. In the IP27 PROM (build 6.156) the read accessor has fourteen direct calls, all constants 9, 12, 13, 15, 16 or 30 except two that pass a register number received as an argument, and the write accessor has two, register 12 and one passing a received number. Those two wrappers are reached only through a function pointer (no direct call to them exists), so the numbers they receive were not traced further, and whether the IP27 PROM can ever pass 22 is unknown; a trace of that pointer's callers, or a PROM console session that reads register 22 by number, would settle it (established for the constants, disassembly). The IP30 and IP32 PROMs, the IO6 PROM and the IO4 PROM's three CPU payloads contain no access to register 22.
- **IO7 PROM.** The IO7 PROM, which the IP35 PROM 6.210 carries as a gzip segment (image offset `0x8cbb0`, load address `0xc000000013000000`), has one write: the routine at `0xc0000000130008f8` loads `0x10000` and moves it to register 22 with `mtc0` (at `0xc0000000130008fc`), which is BPMode 01, all branches not taken, with every other written bit zero. Established (disassembly). No jump, branch or stored pointer to that routine was found in the segment, so whether it ever runs is unknown; a trace of the IO7 PROM's execution would settle it. The IRIX 6.5.7 PROM source has the same write in two places that are not in the held shipping images: a separate LED flasher PROM for the IP27 CPU board, and IO6 PROM start-up code compiled only for SGI's simulator (inferred from software, IRIX 6.5.7 source). The held IP27 6.156 and IO6 6.156 images have no such write (established, instruction scan).

## Field map

The register is 64 bits wide (bits 63:52 and 47:32 reserved zero) and is read and written with the 64-bit coprocessor moves. Fields from the NEC manual's Figure 11-21 and Table 11-18 (printed pp. 235-236), established for the R10000 and R12000 unless marked:

| Bits | Field | Meaning |
| --- | --- | --- |
| 51:48 | ITLBM | 4-bit read-only counter of instruction-TLB misses; overflow ignored; undefined during reset; meaningless in unmapped space |
| 31:28 | BSIdx | branch-stack entry used for the latest conditional branch; meaningless after an unconditional branch |
| 27 | reserved on the R10000 | R12000: BTAC disable |
| 26:23 | reserved on the R10000 | R12000: global-history control |
| 22 | DBRC | set disables the branch return cache |
| 21 | BRCV | branch return cache valid (the cache has one entry of four instructions) |
| 20 | BRCW | the latest JAL, JALR, BGEZAL, BGEZALL, BLTZAL or BLTZALL wrote the cache |
| 19 | BRCH | the latest JR r31 or JALR rx,r31 hit the cache |
| 18 | MP | the latest verified conditional branch was mispredicted |
| 17:16 | BPMode | read-write prediction scheme |
| 15:14 | BPState | new 2-bit state after a branch is verified, and the state moved by a table read or write |
| 13:12 | reserved | R12000: the top two bits of BPIdx |
| 11:3 | BPIdx | table index, VA[11:3] of the branch (R12000: VA[13:3] in 13:3) |
| 2 | reserved | zero |
| 1:0 | BPOp | table operation |

Reserved bits read zero and must be written zero.

## Branch prediction behaviour

- **BPMode.** 00 is a 2-bit counter scheme, 01 predicts every conditional branch not taken, 10 predicts every one taken, 11 predicts forward branches not taken and backward branches taken. The default is 00 at reset. Established (NEC manual p. 236).
- **BPOp.** 00 reads the table into BPState, 01 writes BPState to the entry, 10 initialises the BPT line to all zeroes (strongly not taken) and 11 to all ones (strongly taken). For the line operations the top six bits of the nine-bit BPIdx give the line on the R10000 and the top eight bits of the eleven-bit field on the R12000; the low three bits are ignored. Established (p. 236); that a line is therefore eight entries is derived from the field widths.
- **Table size.** The branch prediction table has 512 two-bit entries on the R10000 (NEC manual, Appendix A.12, p. 342) and 2,048 on the R12000 (Appendix B.9, p. 351). Established; the nine- and eleven-bit index fields match these sizes.
- **R12000 global history.** Bit 26 set uses all eight bits of the global-history register; clear, bits 25:23 give how many bits are used, and all four bits zero disables it. The history records taken or not taken for recent branches and is XOR-ed with the branch PC to index the table. Bit 27 set disables the BTAC, which supplies the target of fixed-address branches and jumps to cut the fetch penalty. Established (p. 237).

## Reset, access order and the table-read delay

- **Reset.** A cold reset sets the branch prediction bits to 0 (R10000 manual p. 336, the Cold Reset exception's list of defined registers). BPMode is 00 at reset (NEC p. 236); ITLBM is undefined during reset. Established for the R10000 and R12000; the R14000 and R16000 are unknown, as below. The same list leaves every other register field undefined at cold reset, so the reset state of DBRC, BSIdx, BRCV, BRCW, BRCH and MP is unknown, and so is that of BPOp, BPIdx and BPState unless the list's "branch prediction bits" covers them, which it does not say; a read at cold reset, before any firmware write, on an R10000 or R12000 part would settle it.
- **Two ways to read the table.** (1) Put `mfc0` of the register in the delay slot of the conditional branch: it returns the predicted next state from the branch stacks before the table updates. (2) Write the index and the read operation with `mtc0`; the write graduates once complete, but the data can arrive late because the register has lower priority for the table than instruction fetch, so the value read may not match the table. To read the real table state, follow the write with a register jump (to a register other than r31) to a following label, then `mfc0`; the jump gives the register priority. Established (NEC manual p. 237).
- **Errors.** The manual names no exception for this register. Reserved bits must be written as zero and return zero when read (NEC p. 236, Table 11-18, established), so a one written to a reserved bit does not read back; the manual names no other effect of such a write. It also says the functions are local and subject to change without notice.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Field map](#field-map), [registers.md](registers.md) |
| reset values | [Reset, access order and the table-read delay](#reset-access-order-and-the-table-read-delay), [R14000 and R16000](#r14000-and-r16000) |
| bring-up sequence | The manual gives no start-up sequence; its only sequence is the table access in [Reset, access order and the table-read delay](#reset-access-order-and-the-table-read-delay). What software writes at start-up is in [What shipped code writes](#what-shipped-code-writes) (IRIX `mlreset`) and [R14000 and R16000](#r14000-and-r16000) (Linux and IRIX control-bit writes) |
| interrupts | Not applicable: the register raises no interrupt and has no interrupt bit |
| DMA and descriptor formats | Not applicable: a processor register, not a bus master |
| byte order | Not applicable: a 64-bit coprocessor register moved with mfc0 and mtc0, with no memory byte order |
| error behaviour | [Reset, access order and the table-read delay](#reset-access-order-and-the-table-read-delay) (the Errors item) |
| timing and ordering | [Reset, access order and the table-read delay](#reset-access-order-and-the-table-read-delay) |
| revision differences | [Changes on the R12000](#changes-on-the-r12000), [R14000 and R16000](#r14000-and-r16000) |
| software expectations | [R14000 and R16000](#r14000-and-r16000) |
| pixel formats and arithmetic | Not applicable: the register holds branch-predictor control and state, not pixels or numbers |
| algorithms | [Branch prediction behaviour](#branch-prediction-behaviour) |
| errata and driver workarounds | [R14000 and R16000](#r14000-and-r16000) |
| board wiring | Not applicable: a register inside the processor, with no pin or board connection |

Checklist: complete

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 4 gaps fixed, 3 hardware-only, 7 model approximations listed below. Partial: whether DBRC is writable on an R10000 or R12000; whether R12000 bits 27:23 read back as written; the R14000 branch-table index width and whether it keeps bit 27; the R16000 branch-table index width; the R16000 reset value.

- R10000 and R14000 DBRC (bit 22) is read-only in the QEMU model; the page leaves its writability unknown.
- R12000 bits 27, 25:23 and 22 are read-only in the QEMU model, though the manual defines 27:23 as controls and IRIX writes them.
- R14000 has a 512-entry table and writable bit 26 in the QEMU model; its layout is unknown.
- R16000 has a 512-entry table and write mask 0x0403CFFB in the QEMU model; its index width is unknown.
- R16000 resets to zero in the QEMU model; no source gives its reset value.
- The QEMU model returns a table read at once; the manual says the data can arrive late (printed p. 237).
- The QEMU model never updates ITLBM, BSIdx, BRCV, BRCW, BRCH or MP, which the manual says the processor updates.
