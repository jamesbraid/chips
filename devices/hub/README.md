# Hub

Mode: **no-spec** (see [references/documents/specs.md](../../references/documents/specs.md): no Hub specification is held). The IP27 node controller: the
processor interface (PI), the memory and directory controller (MD), the I/O interface (II, "IO" elsewhere) and the network
interface (NI), plus the registers of the local block (LB) that sit in PI space outside the contiguous map. Every fact below
comes from two shipped files: the IRIX 6.5.30 IP27 kernel (`unix`, linked, with symbols) and the IP27 CPU PROM
(`ip27prom.img`, a promgen64 container, no symbols). The public Linux SN0 headers (`arch/mips/include/asm/sn/sn0/hubpi.h`,
`hubmd.h`, `hubio.h`, `hubni.h`, `addrs.h`) supply the register names, matched by offset after the census, and were
compared afterwards (see the last section). Census: [census/](census/census.md) (`census.tsv`, `fields.tsv`, `context.tsv`,
`census-sites.tsv`), config [`tools/configs/hub.json`](../../tools/configs/hub.json), header [`generated/c/hub.h`](../../generated/c/hub.h).

Also searched for as: SN0 node controller, Origin 200/2000/Onyx2 Hub, IP27 Hub, NASID and node field, Calias/Ualias/LBoot/IAlias, widget 1, PRB base (`IIO_IOPRB_0`, `II_IPRB0`, PIO read buffer).

Reset fetch, the compatibility segment (ckseg1) and the Bedrock node number, as the PROMs and IRIX use them: [platforms/decode-reset-and-kseg1.md](../../platforms/decode-reset-and-kseg1.md).

Mapped uncached accesses, the region-present register and the Hub memory configuration word, as the PROMs and IRIX use them: [platforms/decode-mapped-uncached-and-region.md](../../platforms/decode-mapped-uncached-and-region.md).

Interrupt pending, mask and modify registers, what the dispatcher writes on a take, Bridge pin behaviour and carrier levels: [interrupt-delivery.md](interrupt-delivery.md). Real-time counter, rate, compare, pending, global clock and cross-node synchronisation: [real-time-counter.md](real-time-counter.md).

Which addresses mean "my own node" (node field zero, Calias, Ualias, LBoot, IAlias), nonexistent nodes, and the reset fetch rule: [platforms/ip27/address-decode-nodeless-and-aliases.md](../../platforms/ip27/address-decode-nodeless-and-aliases.md). The PROM's node-number change and what protects it: [software/firmware/ip27/prom-change-node-id.md](../../software/firmware/ip27/prom-change-node-id.md). How guests turn the KLCONFIG bank sizes into memory ranges: [platforms/ip27/klconfig-memory-banks.md](../../platforms/ip27/klconfig-memory-banks.md). Widget numbers on a direct Hub-to-Bridge link, the IAlias widget, absent-widget loads and incoming DMA addresses: [io-interface.md](io-interface.md).

## Addresses (established)

- The kernel and the PROM reach the Hub's own register file through two aliases of the same offsets:
  - the **local alias**, uncached I/O-space address `0x9200000001000000 + offset` (physical `0x01000000 + offset`): dozens of
    literal addresses in the kernel's small-data pool, for example `0x9200000001000400`, and the PROM, which builds the base
    with a `lui 0x9200`, shift, `ori 0x100`, shift chain (`0x1fc0081c`);
  - the **node-addressed alias**, `0x9200000001800000 + (node << 32) + offset`: the kernel adds the node number shifted left by
    32 (the node number comes from `get_nasid`, bits 16:8 of the network status register) to the literal `0x9200000001800000`.
    This is how code reaches another node's Hub and also how it reaches its own (`hub_error_clear`, `set_timer_intr`).
  Both forms use the same offsets; a pair of routines that read the same register through different aliases is in the census
  as `idx` 0 (local) and `idx` 1 (node-addressed or indexed). The census reports offsets relative to the alias base.
- Blocks, by address: PI `0x000000` to `0x1fffff`, MD `0x200000` to `0x3fffff`, II `0x400000` to `0x5fffff`, NI `0x600000`
  to `0x7fffff`. Sub-blocks the code reaches: MD performance counters `0x210000`, MD junk bus `0x220000`, II block transfer
  engines `0x410000` and `0x420000`, II performance counters `0x430000`, NI routing tables `0x638000`.
- The **local block** group is the two PI-space registers outside the contiguous map, the hard-reset bit `0x20068` and the
  real-time counter `0x30100`. That grouping is by address only (inferred): no shipped string calls them a block.
- One more address: reading physical `0x02400208` (`0x9200000002400208`) is a deliberate bus-error generator. `handle_uncac_buserr`
  treats a bus error whose address equals `0x2400208` as expected and returns. The public headers call it the I/O bus error
  register (`IIBUSERR`, shown as `0x1400208`, offset `0x400208` in the I/O block). The physical address used here is that offset in widget 2's window ([a load to an absent widget](io-interface.md#a-load-to-an-absent-widget)).
- All accesses in the census are doublewords (`ld`, `sd`): 1,022 sites, no word or byte access reaches the register file.
  Registers are eight-byte slots.
- Row `0x0` with the index flag (27 sites in 13 routines, for example `timeout_poll`, `err_int_block_mask`, `gfx_flow_attach_me`)
  is **not** PI_CPU_PROTECT: the routine adds a register offset its caller supplies (`timeout_poll(node, offset, mask, count,
  delay)` reads the register `offset` of the node's Hub until `value & mask`), so the scan records the base. It is left
  unnamed and out of the header; the routines that pass the offset are in `context.tsv`.

## Register inventory

Census result over two images (kernel 730 sites, PROM 292 sites; 1,022 site records, the kernel count including the five
`save_hub_*` accessors seeded with the Hub base): 166 census rows, 132 distinct offsets once the two aliases are folded, of
which the base-plus-index row `0x0` is not a register: **131 registers**. Grades: **51 established, 74 inferred, 6 unknown** (unknown here means touched by code whose role is not read). By block:
PI 28 established, 15 inferred, 0 unknown; LB 1 established, 1 inferred, 0 unknown; MD 8 established, 15 inferred, 4 unknown; II 10 established, 28 inferred, 2 unknown; NI 4 established, 15 inferred, 0 unknown.

Grades follow AGENTS.md. A row is **established** when a routine that uses it was read in full and its offset, width and a role or
field use are in the code, or when the shipped decode text states the field; **inferred** when the role rests on the routine names,
the offset match to a public header or a partial reading; **unknown** when touched but not read. No census row has a name in the
binaries: every name is the public Linux header name at that offset (inferred) except the CRB entry words, named by the shipped
decode text ("ICRB%x_A entry"). No routine reads a register to compare it with a reset value, so a reset value comes only from the
vendor register table described under [Reset expectations](#reset-expectations); a register that table gives no value for is unknown.

**Two kinds of source fact.** What the IRIX source defines, such as a register's layout, a name or a constant, is **established**. What a routine of a shipped binary does is **established**, even where the source agrees, because it is a reading of one build; the routine sections mark a routine read in full "Established" for the reading itself, not as a hardware fact.

### PI: processor interface

| Offset | Name | Width | Access | Alias | Grade | What the held code shows |
|---|---|---|---|---|---|---|
| `0x18` | `PI_REGION_PRESENT` | 8 | rw | local/node | inferred | One bit per region (a node, or eight nodes in coarse mode). `mlreset` stores the mask of regions holding a probed node ORed with 1 through the node alias on every node (6.5.22 `0x26138`, 6.5.30 `0x2638c`); `handle_cac_buserr` is the only reader and uses it to report a cached bus error in an absent region. Access is rw: the census shows it read-only only because it lists the node-alias store as a separate indexed row. A clear bit turns a cached access to that region into an error reply (inferred); see [decode-mapped-uncached-and-region.md](../../platforms/decode-mapped-uncached-and-region.md). |
| `0x20` | `PI_CPU_NUM` | 8 | rw | local | established | Processor number within the node. `get_slice` (at 0xc00000000001d680) returns the low word of this register; the kernel tests `slice == 0` to pick the A-side registers below. The PROM reads it on every boot path. The PROM also stores three values (the cause, the exception PC and the bad address) to this address in its exception path (`0x1fc02998`); software also stores debug markers there (settled in [the processor interface page](../hub_pi/README.md#firmware-and-driver-evidence-for-the-processor-interface-established)); whether such a store changes what a read returns is unknown. |
| `0x28` | `PI_CALIAS_SIZE` | 8 | rw | local/node | established (access), inferred (role) | Size code of the cached alias of local memory. `memory_iscalias` (load at 0xc00000000002b0b0, read in full) takes a physical address and answers no when the register is zero; otherwise it answers yes when the address's low 32 bits are below `4096 << (value - 1)`. `page_local_calias` (load at 0xc00000000002b10c) makes the same test on a page number shifted left 14. `mlreset` stores 2 to every node on its list through the node alias (store at 0xc000000000026394) and the IP27 PROM stores 1 through the local alias (store at 0xc00000001fc01140). The IRIX header names the codes (established): 0 is off and codes 1 to 15 are 4 KiB doubling to 64 MiB, which is what the readers' formula computes. Inferred: the span is the bottom of node memory that is also reachable through the cached alias, from how the two readers use it. Reset `0xf` (vendor table, established; [Reset expectations](#reset-expectations)); both stores above overwrite it. |
| `0x30` | `PI_MAX_CRB_TIMEOUT` | 8 | w | node | inferred | CRB timeout limit. `per_hub_init` stores `0xd0` here when the kernel word at gp+0x914 is nonzero and `0xfe` when the word at physical `0x10000090` is nonzero (later store wins); the IRIX register table resets it to `0x80`. The unit is not read. |
| `0x38` | `PI_CRB_SFACTOR` | 8 | w | node | inferred | CRB timeout scale factor, stored by `per_hub_init` next to the previous register under the same two conditions (`0xd400`, `0xc000`); table reset 0. Unit not read. |
| `0x40` | `PI_CPU_PRESENT_A` | 8 | r | local | established | CPU A present. `hub_error_init` (at 0xc0000000000324f4) reads it and, when nonzero, copies the CPU A error-stack address (0x418) into the node record. |
| `0x48` | `PI_CPU_PRESENT_B` | 8 | r | local | established | CPU B present. `hub_error_init` (at 0xc0000000000324f4) reads it and, when nonzero, copies the CPU B error-stack address (0x420) into the node record. |
| `0x50` | `PI_CPU_ENABLE_A` | 8 | r | local | established | CPU A enabled. `hub_error_init` (at 0xc0000000000324f4) tests it to choose the error interrupt masks; `save_hub_pi_error` (at 0xc00000000002fa8c) tests it before saving the A error latches. |
| `0x58` | `PI_CPU_ENABLE_B` | 8 | r | local | established | CPU B enabled. `hub_error_init` (at 0xc0000000000324f4) tests it to choose the error interrupt masks for the B side. |
| `0x70` | `PI_NMI_A` | 8 | w | node | inferred | Non-maskable interrupt to CPU A (node alias). Written by the NMI dump and tick paths with a constant; the CPU B register is the next slot, 0x78, which `cont_nmi_dump` reaches only by computing `0x70 + 8 * slice`. |
| `0x90` | `PI_INT_PEND_MOD` | 8 | w | local/node | established | Interrupt pending modify. `intr_connect_level` (at 0xc0000000000383ec) stores `level + (group << 6)` here through the node alias; the PROM stores through the local alias at four places. Level numbers run 0 to 127: bits 5:0 the bit, bit 6 the pending register, **bit 8 set (1) or clear (0)**: IRIX sends `0x100 | level` and clears with the bare level, and its dispatcher clears each level before calling its handler ([interrupt-delivery.md](interrupt-delivery.md); IRIX source, macros and `intpend0`/`intpend1`). |
| `0x98` | `PI_INT_PEND0` | 8 | r | local/node | inferred | Interrupt pending, levels 0 to 63. Read by the interrupt dispatch and by `intr_connect_level` (at 0xc0000000000383ec) after the modify store; also by `gfx_flow_detach_me` (at 0xc0000000003966c8) and the PROM. |
| `0xa0` | `PI_INT_PEND1` | 8 | r | local/node | inferred | Interrupt pending, levels 64 to 127. Read by `check_ni_errors` (at 0xc000000000032f40) and the PROM. The NI error interrupt (level 126) lives here. |
| `0xa8` | `PI_INT_MASK0_A` | 8 | rw | node | inferred | Interrupt mask, group 0, CPU A. Set at connect and left set during a handler; the dispatcher never writes it ([interrupt-delivery.md](interrupt-delivery.md)). `intr_connect_level` and `intr_disconnect_level` read-modify-write it with `1 << level`; `intr_clear_all` clears it. |
| `0xb0` | `PI_INT_MASK1_A` | 8 | rw | node | inferred | Interrupt mask, group 1, CPU A. As 0xa8 for levels 64 to 127. |
| `0xb8` | `PI_INT_MASK0_B` | 8 | rw | node | inferred | Interrupt mask, group 0, CPU B. Reached by `intr_clear_all` and `intr_dumpvec` only (the A and B registers are 0x10 apart, which the connect routine uses). |
| `0xc0` | `PI_INT_MASK1_B` | 8 | rw | node | inferred | Interrupt mask, group 1, CPU B. `do_intr_block_bit` stores an in-memory copy of the mask here after changing one bit, and when blocking reads it back until it matches the copy. |
| `0x108` | `PI_RT_COMPARE_A` | 8 | w | node | established | Real-time compare, CPU A. `set_timer_intr` (read in full, `IP27/unix` at 0xc000000000046648) stores the absolute counter value at which the timer interrupt is wanted, through the node alias, then reads the counter back to see whether the time has already passed; slice 0 writes this register, slice 1 writes 0x110. Software writes zero to disarm the timer; software handles a value at or behind the counter itself, a value behind it is not expected to fire (inferred), and what an equal value does is unknown; see [real-time-counter.md](real-time-counter.md). |
| `0x110` | `PI_RT_COMPARE_B` | 8 | w | node | established | Real-time compare, CPU B. As 0x108, selected when the slice is nonzero. |
| `0x118` | `PI_PROFILE_COMPARE` | 8 | w | local | established | Profile compare. `startkgclock` (at 0xc0000000000485c0) stores the counter plus `1250` here, after setting the per-slice profile enable; `prof_intr` rewrites it. The profiling clock period is 1250 counter ticks. |
| `0x120` | `PI_RT_PEND_A` | 8 | w | local | established | Real-time interrupt pending, CPU A. `acktmoclock` (at 0xc000000000048550) stores zero to acknowledge the timer interrupt. |
| `0x128` | `PI_RT_PEND_B` | 8 | w | local | established | Real-time interrupt pending, CPU B. `acktmoclock` (at 0xc000000000048550) stores zero here when the byte at +1312 of the processor record is nonzero. |
| `0x130` | `PI_PROF_PEND_A` | 8 | w | local | established | Profile interrupt pending, CPU A. `ackkgclock` (at 0xc000000000048588) stores zero to acknowledge. |
| `0x138` | `PI_PROF_PEND_B` | 8 | w | local | established | Profile interrupt pending, CPU B. `ackkgclock` (at 0xc000000000048588) stores zero here when the byte at +1312 of the processor record is nonzero. |
| `0x140` | `PI_RT_EN_A` | 8 | w | node | established | Real-time interrupt enable, CPU A. `hub_rtc_init` (read in full) stores 1 through the node alias. |
| `0x148` | `PI_RT_EN_B` | 8 | w | node | established | Real-time interrupt enable, CPU B. `hub_rtc_init` stores 1. |
| `0x150` | `PI_PROF_EN_A` | 8 | w | local/node | established | Profile interrupt enable, CPU A. `startkgclock` (at 0xc0000000000485c0) stores 1 for slice 0; `hub_rtc_init` (at 0xc0000000000484f8) stores 0 at init. |
| `0x158` | `PI_PROF_EN_B` | 8 | w | local/node | established | Profile interrupt enable, CPU B. `startkgclock` (at 0xc0000000000485c0) stores 1 here for slice 1. |
| `0x160` | `PI_RT_LOCAL_CTRL` | 8 | rw | local | established | Real-time local control: bit 16 use the internal clock, bits 7:1 divisor (Hub clock over counter rate, halved, minus one), bit 0 clock enable and, on the master, drive the global clock. The PROM routine `0x1fc5ac50` (six sites) also writes the counter at 0x30100. Fields, rate and global-clock distribution: [real-time-counter.md](real-time-counter.md). Bits 15 and 14:8 are named only. Reset: bit 16 set, bits 15:8 and 0 clear, bits 7:1 unknown (vendor table, established; [Reset expectations](#reset-expectations)). |
| `0x320` | `PI_GFX_INT_CMP_A` | 8 | w | node | inferred | Graphics interrupt compare, CPU A. Written by the graphics flow-control routine at 0x395efc (no symbol), together with 0x348, 0x20068 and register 0x400140 in the I/O interface. |
| `0x348` | `PI_GFX_INT_CMP_B` | 8 | w | node | inferred | Graphics interrupt compare, CPU B. See 0x320. |
| `0x400` | `PI_ERR_INT_PEND` | 8 | rw | local/node | established | Error interrupt pending. Read in full in `hubpi_eint_handler`, `hub_error_init`, `save_hub_pi_error`; see the error section for every bit. Each serviced bit is cleared by storing that bit mask back (write-one-to-clear is inferred from the stores, `hubpi_eint_handler` stores the bit it just handled). `handle_uncac_buserr` clears the uncached-load bits the same way. |
| `0x408` | `PI_ERR_INT_MASK_A` | 8 | rw | local/node | established | Error interrupt mask for CPU A. `hub_error_init` (at 0xc0000000000324f4) writes `0x016555aa` (both CPUs enabled), `0x01aaaaaa` (only A) and removes bit 21 afterwards; `hubpi_eint_handler` (at 0xc000000000032b28) reads the mask of the processor it runs on. |
| `0x410` | `PI_ERR_INT_MASK_B` | 8 | rw | local/node | established | Error interrupt mask for CPU B. `hub_error_init` (at 0xc0000000000324f4) writes `0x009aaa55` (both CPUs enabled) or `0x01555555` (only B) and removes bit 20. |
| `0x418` | `PI_ERR_STACK_ADDR_A` | 8 | rw | local/node | established | Error stack address, CPU A: the memory address of the error stack. `hub_error_init` (at 0xc0000000000324f4) reads it when CPU A is present and keeps a software copy as the read pointer; `hubpi_spool_get_next` (at 0xc000000000033dac) advances that copy and compares it with this register to see whether hardware has written new entries. |
| `0x420` | `PI_ERR_STACK_ADDR_B` | 8 | rw | local | established | Error stack address, CPU B. `hub_error_init` (at 0xc0000000000324f4) reads it when CPU B is present, as it does the CPU A register. |
| `0x428` | `PI_ERR_STACK_SIZE` | 8 | r | local/node | established | Error stack size code. `hub_error_init` (at 0xc0000000000324f4) computes the stack size as 4096 shifted left by (code - 1) bytes (code 0: no stack); `dump_error_spool` (at 0xc0000000000354e0) reads it. |
| `0x430` | `PI_ERR_STATUS0_A` | 8 | r | local | established | Error status 0, CPU A. First-error latch: valid bit 63, overrun 62, address, command, type. Fields in the error section; read by `save_hub_pi_error` (at 0xc00000000002fa8c) and `hubpi_spool_get_next` (at 0xc000000000033dac). |
| `0x440` | `PI_ERR_STATUS1_A` | 8 | r | local | established | Error status 1, CPU A. Spool count, CRB timeout counter, invalidate counter, WRB or RRB number, CRB status, message source. Fields below. |
| `0x448` | `PI_ERR_STATUS1_A_RCLR` | 8 | r, clear on read (held code only stores) | local | established | Clear alias for error status 1, CPU A. `hubpi_spool_get_next` (at 0xc000000000033dac) and `hub_error_init` (at 0xc0000000000324f4) store zero here to release the status registers after a read; the register is not read by any held code. |
| `0x450` | `PI_ERR_STATUS0_B` | 8 | r | local | established | Error status 0, CPU B. The same fields as the CPU A status at 0x430, which `save_hub_pi_error` (at 0xc00000000002fa8c) reads. |
| `0x460` | `PI_ERR_STATUS1_B` | 8 | r | local | established | Error status 1, CPU B. As 0x440. |
| `0x468` | `PI_ERR_STATUS1_B_RCLR` | 8 | r, clear on read (held code only stores) | local | established | Clear alias for error status 1, CPU B. `hubpi_spool_get_next` (at 0xc000000000033dac) and `hub_error_init` (at 0xc0000000000324f4) store zero here as well. |

### LB: PI-space registers outside the contiguous map

| Offset | Name | Width | Access | Alias | Grade | What the held code shows |
|---|---|---|---|---|---|---|
| `0x20068` | `PI_HARDRESET_BIT` | 8 | w | node | inferred | Written once by the graphics flow-control routine at 0x395efc (no symbol). Name from the offset match only; role not read. |
| `0x30100` | `PI_RT_COUNT` | 8 | rw | local | established | Real-time counter. Read as a doubleword by `set_timer_intr` (at 0xc000000000046648) and `startkgclock` (at 0xc0000000000485c0), and by the time-of-day code (161 sites): a free-running count used as the time base, compared as an unsigned difference. The PROM routine at 0x1fc5ac50 stores to it twice (initialisation, not read in full). Rate 1.25 MHz (800 ns per count), established from the PROM and the kernel's clock constants: [real-time-counter.md](real-time-counter.md). |

### MD: memory and directory

| Offset | Name | Width | Access | Alias | Grade | What the held code shows |
|---|---|---|---|---|---|---|
| `0x200018` | `MD_MEMORY_CONFIG` | 8 | rw | local/node | established (access), inferred (role) | Memory configuration word, read and written through the node alias. `check_dir_access` (read in full, load at 0xc00000000002a1c0) shifts it left 35 and tests the sign, so bit 28 selects the directory-entry layout: with the bit set it returns bit 7 of the 64-bit entry, with it clear bit 5 of the entry's low 16 bits. `mdir_xlate_addr_mem` (load at 0xc000000000049990) XORs bits 33:32 with address bits 31:29 to form the DIMM number it prints in a memory-error message. `cpuprom_map` (load at 0xc00000000006bb28, store at 0xc00000000006bb3c) clears bits 53:44 with the mask `0xffc00fffffffffff` and sets that field to 0x1e4, or to 0x101 when the byte at 0xffffffffffffc523 that the `sn00_*` routines test is zero. Twelve more routines load it, among them `get_dir_ent`, `handle_cac_buserr`, `kf_memory_bank_disable` and `write_hub_dir_mem`. Inferred: bits 33:32 are a DIMM select that the PROM sets to 2 while it exchanges bank-pair size codes; the layout is in [hub_md](../hub_md/README.md) and the decode effects in [decode-mapped-uncached-and-region.md](../../platforms/decode-mapped-uncached-and-region.md). |
| `0x200020` | `MD_REFRESH_CONTROL` | 8 | r | local | inferred | Refresh control. Read once by a PROM routine (0x1fc04700); no kernel access. The census finds no store, but the IRIX source of the PROM's memory code writes the enable and threshold ([memory-sizing-and-init.md](../hub_md/memory-sizing-and-init.md)), and the table says read-write. |
| `0x200028` | `MD_FANDOP_CAC_STAT` | 8 | r | node | inferred | Fetch-and-op cache status, read by `fetchop_flush`. |
| `0x200030` | `MD_MIG_DIFF_THRESH` | 8 | rw | node | inferred | Page migration difference threshold: `migr_effthreshold_diff_set`, the migration interrupt handler and its prologue read and write it. |
| `0x200038` | `MD_MIG_VALUE_THRESH` | 8 | rw | node | inferred | Page migration value threshold: `migr_refcnt_init`, `numa_tune`, `mem_refcnt_ioctl` and the migration handlers read and write it. |
| `0x200048` | `MD_MIG_CANDIDATE_CLR` | 8 | r | node | inferred | Migration candidate, read-to-clear alias: the migration interrupt handler reads it to fetch the latest candidate. |
| `0x200050` | `MD_DIR_ERROR` | 8 | r | local/node | established | Directory error latch: `save_hub_md_error` (read in full) copies it when bit 63 is set; also read by `memerror_sbe_intr`. Fields below. |
| `0x200058` | `MD_DIR_ERROR_CLR` | 8 | r | local/node | established | Directory error, read-and-clear alias: `hub_error_clear`, `log_md_errors` and `memerror_sbe_intr` read it to clear the latch (the read value is discarded or logged). |
| `0x200060` | `MD_PROTOCOL_ERROR` | 8 | r | local | established | Protocol error latch: `save_hub_md_error` copies it when bit 63 is set. Fields below. |
| `0x200068` | `MD_PROTOCOL_ERROR_CLR` | 8 | r | node | established | Protocol error, read-and-clear alias, read by `hub_error_clear` and `log_md_errors`. |
| `0x200070` | `MD_MEM_ERROR` | 8 | r | local/node | established | Memory error latch: `save_hub_md_error` copies it when bit 63 is set; read by `memerror_sbe_intr`. Fields below. |
| `0x200078` | `MD_MEM_ERROR_CLR` | 8 | r | local/node | established | Memory error, read-and-clear alias, read by `hub_error_clear`, `log_md_errors`, `memerror_sbe_intr` and a PROM routine. |
| `0x200080` | `MD_MISC_ERROR` | 8 | r | local | established | Miscellaneous error latch: `save_hub_md_error` copies it when nonzero. The shipped decode prints it as "MD Misc Error" with no field breakdown. |
| `0x200088` | `MD_MISC_ERROR_CLR` | 8 | r | node | established | Miscellaneous error, read-and-clear alias, read by `hub_error_clear` and `log_md_errors`. |
| `0x2000a0` | `MD_MOQ_SIZE` | 8 | w | node | inferred | Outgoing queue size, written once by `per_hub_init`. |
| `0x2000a8` | `MD_MLAN_CTL` | 8 | rw | node | established | Microlan (NIC, one-wire) control, used to read the board identification chip. Bit 0 read data, bit 1 done; fields in [Reading the node's one-wire identity](#reading-the-nodes-one-wire-identity). |
| `0x2000c8` | `CORE_CACR` | 8 | w | node | inferred | Written once by `per_hub_init` (0xc000000000026ca8, unconditionally) with the 32-bit kernel variable `hub_core_arb_ctrl` (0xc0000000014cabc0, sign-extended; `0xfe` in the shipped image). The role, a core arbitration control, is the variable's name only; no field is read. The IRIX register table names it `CORE_CACR`; the public header has no name. |
| `0x2000d0` | `CORE_CRQQD` | 8 | r | node | inferred | Polled by `hub_ifdr_fix_value` until bits 23:17 (a seven-bit count) are zero; on a time-out its value is saved in the kernel variable `last_reqqd_val`. The name suggests a request-queue depth (inferred from the variable name alone). The IRIX register table names it `CORE_CRQQD`; the public header has no name. |
| `0x2000d8` | `HUB_REPLY_QUEUE_DEPTH` | 8 | r | node | inferred | Polled with `0x2000d0` in the same loop on the same bits 23:17; on a time-out its value is saved in `last_repqd_val` (a reply-queue depth by the same reading). The poll waits for both counts to drain before the I/O FIFO depth field is rewritten. No name in the public Linux or OpenBSD headers: the name is ours, from that use. |
| `0x2000e0` | `HUB_REV_WAR_CTRL` | 8 | rw | node | inferred | `per_hub_init` replaces bits 12:8 with 1 and reads the register back, only when the Hub revision (`get_hub_chiprev`, stored at +0x49b8 of the node record) is below 5, or is 5 and the kernel tunable `enable_poq_war` is nonzero. It is therefore a revision-gated workaround; the field's meaning is not read (the tunable's name suggests an outgoing-queue workaround). No name in the public Linux or OpenBSD headers: the name is ours, from that use. |
| `0x210000` | `MD_PERF_SEL` | 8 | w | node | established (layout and use), unknown (what each set counts on silicon) | Memory performance counter select. IRIX 6.5.7 source declares it as bit 3 enable and bits 2:0 a set number, the rest reserved (a big-endian bit-field union; read in full with the start and stop routines). `md_perf_start_count` first writes 0 to each of the six counters, then stores enable plus the set number; `md_perf_stop_count` stores 0. The monitoring code defines six sets, 0 to 5: memory activity breakdown, outgoing message classes, outgoing intervention and invalidate classes, incoming message classes, directory state of reads, and requests by local processors; each set gives the six counters (CNT0 to CNT5) their own meaning (for set 0 idle, blocked, refresh, directory-only busy, memory-and-directory busy and miscellaneous busy cycles). Established as the names the source gives; no held source or binary shows a count, so the hardware's counting is unknown. |
| `0x210010` | `MD_PERF_CNT0` | 8 | w | local | inferred | Memory performance counter 0; one PROM store (0x1fc0087c), probably a clear. The six counters sit at `0x210010` to `0x210038` in steps of 8 and each is 20 bits wide (established, IRIX 6.5.7 source `md_perf_cnt_t`: 44 reserved bits above a 20-bit count); the kernel clears all six before it starts a set and treats a read of `0xfffff` as a pegged counter, so the counter saturates (inferred from that test). The PROM also reads it as lock storage (0x1fc54710 to 0x1fc54730; [Hub memory and directory](../hub_md/README.md)). |
| `0x220000` | `MD_UREG0_0` | 8 | rw | local/node | inferred | Junk-bus register 0 ("UART 0 data/command" in the public header). The I2C master routines (`i2c_init`, `i2c_arb`, `i2c_master_xmit`, `i2c_master_recv`; the kernel prints "Hub I2C") use it as the data register of a PCF8584-style I2C controller (see Access sequences, junk bus), timed with the real-time counter; the PROM stores to it early in boot. |
| `0x220008` | `MD_UREG0_1` | 8 | rw | local/node | inferred | Junk-bus register 1: the control and status register of the I2C controller, used with 0x220000 by the same routines (36 sites), and by the PROM. |
| `0x220048` | `MD_SLOTID_USTAT` | 8 | r | local/node | established (slot mapping), inferred (field names) | Slot identification. `get_my_slotid` (local alias, load at 0xc00000000003cd68) and `get_node_slotid` (node alias, load at 0xc00000000003cd44) pass its low byte to `hub_slotbits_to_slot` (at 0xc00000000003caec, read in full), and `sn0drv_ioctl` reads it too (load at 0xc00000000006b070). That routine returns `2 - bit 7` when the byte at 0xffffffffffffc523 is nonzero (the one-node `SN00` case). Otherwise it indexes a table of eight words by bits 2:0 and returns each word's low byte: when bit 0 of the word at physical 0x100000a8 is clear the table at 0xc0000000014168a0 gives 0xf0, 0xf0, 0x52, 0x51, 4, 3, 2, 1 for values 0 to 7, and when it is set the table at 0xc0000000014168c0 gives 0xf0, 0xf0, 6, 5, 4, 3, 2, 1; 0xf0 is also the routine's default for an out-of-range value. For slots 1 to 4 the field therefore reads `8 - slot`, and in the first table values 2 and 3 name positions 0x52 and 0x51. The IP27 PROM 6.156 only reads it: the local alias at 0x1fc5aaf0 (an uncalled helper that returns whether the low byte is below 3; 0x1fc5aa80 is the `PI_CPU_NUM` read, not this one), and the node alias (`+0x1a20048` from the node's address) at 0x1fc3a1d4 and 0x1fc511c0, once per discovered node, the low byte going to the node record. No store to it turned up in the address-constant searches. The public Linux header `hubmd.h` (v2.6.18, GPL) gives the layout: bits 2:0 slot id, bit 3 I2C interrupt, bit 4 flash PROM ready, bits 7:5 clock and network-sync test inputs. The IRIX source (established) also defines bits 7:4 as one four-bit field, `PIMM_PSC`, for the IP31 (Origin 3000-class processor-module) boards: value `0xf` means "no processor module present", any other value is a processor-module code used to pick the flash configuration; the one-node (SN00) case instead takes the slot from bit 7 as `2 - bit 7`. In the table decode, values 0 and 1 of the slot field map to the invalid slot class (`0xf0`) in every table, so a model that answers 0 or 1 gets "invalid slot" from both the kernel and the PROM; the table values for 2 to 7 are above. Whether the shipped 6.156 PROM was written knowing a particular model's answer is a question about a model, not this chip. The IRIX source also names the bits of the SN00 (Origin 200) layout: bit 7 `SC_MSTSLV` (the one-node slot decode above), bit 5 `PCIBAD3`, bit 2 `XJMP_ID`, bit 1 `P_HIGH`, and `FPROM_RDY` at bits 4 and 0 (established; [hub_md](../hub_md/README.md#behaviour-notes)). On SN00 bits 2 to 0 are those signals, not the SN0 slot field; no shipped code reads them as anything but the slot decode. |
| `0x220050` | `MD_LED0` | 8 | w | local/node | established (access), inferred (role) | LED register of processor slice 0; the register of slice 1 is `0x220058`, and the kernel picks between them with the slice byte at +1312 of the processor record. Kernel stores, each a doubleword: `per_hub_init` writes 15 for every slice with no enabled processor (store at 0xc000000000026bf0); `hubni_error_handler` writes 158 (0x9e) just before it prints the network state and panics, only when the byte at 0xffffffffffffc523 is zero (store at 0xc0000000000332f0); the tail of `sn00_rrb_alloc` (routine at 0xc000000000025998) writes 9, or 1 when the slot id's low nibble is 1, twice in a row (stores at 0xc000000000025a34 and 0xc000000000025a38, or at 0xc000000000025a54 and 0xc000000000025a5c); the routine at 0xc00000000003eb4c, entered once, writes 0 on every node after its optional call to `llp_pfail_switch` (store at 0xc00000000003ebcc). The PROM stores a progress code at 37 sites (the first at 0xc00000001fc009ac), each to this register plus 8 per slice when the flash word at physical 0x10000090 is zero and to `0x220080` plus 32 per slice when it is not (branch at 0xc00000001fc00960; the same test precedes the four other sites checked). Inferred: a front-panel LED latch, because the codes are progress values and the error handler writes a fixed fault code. |
| `0x220080` | `MD_UREG1_0` | 8 | w | node | inferred | Junk-bus register written instead of 0x220050 (plus 32 per slice, not 8) at each of the 37 PROM progress-code sites when the flash word at physical 0x10000090 is nonzero, and by `per_hub_init` when the byte at 0xffffffffffffc523 is set; named UART 1 in the public header. What the PROM sends through it is not read. Slice 0 is `0x220080` itself and slice 1 is `0x2200a0` (`MD_UREG1_4` in the public header; no census row, the address is computed per slice); the role as a per-slice indicator is inferred from the same two code paths that write `0x220050`. `0x2200c0` to `0x2200f8` is an NS16550-compatible UART, eight bytes per register, 12 MHz reference clock and divisor 78 for 9600 baud, polled, from the IRIX source (established; layout and presence test in [hub_md](../hub_md/README.md#firmware-evidence-for-the-memory-and-directory-unit-established-unless-stated)). No shipped binary site reaches it (the census and a search of both images), so the part and the byte lane are not confirmed by code the machines ran: a Hub specification or a junk-bus board schematic would settle them. |

### II: I/O interface

| Offset | Name | Width | Access | Alias | Grade | What the held code shows |
|---|---|---|---|---|---|---|
| `0x400008` | `IIO_WSTAT` | 8 | r | local/node | established | Widget status. `hubii_eint_handler` tests bit 32 (the "crazy" error bit, a link failure) and bits 9, 6 and 5 for the reason (micro-packet retry, crosstalk tail and credit timeout); `save_hub_io_error` copies it. Decode string: "32: Error (crazy) bit set". |
| `0x400020` | `IIO_WCR` | 8 | r | node | established | Widget control. `hub_widget_id` returns its low four bits as the node controller's own widget number. |
| `0x400110` | `IIO_IOWA` | 8 | rw | node | inferred | Outbound widget access mask: `hub_set_piomode`, `is_widget_pio_enabled` read it; `hub_widgetdev_shutdown` clears bits; one bit per widget (inferred from the widget-number shifts). |
| `0x400118` | `IIO_IIWA` | 8 | r | node | inferred | Inbound widget access: `hub_dma_enabled` and `hub_device_inquiry` read it. |
| `0x400120` | `IIO_IIDEM` | 8 | rw | node | inferred | Inbound device error mask: `hub_widgetdev_enable` and `hub_widgetdev_shutdown` read-modify-write it with a bit per device. |
| `0x400128` | `IIO_ILCSR` | 8 | rw | local/node | established | LLP control and status. `hubii_eint_init` reads it and tests bit 13 (link up): with the bit clear it clears bit 10 and returns without arming the I/O error interrupt; with it set it connects the interrupt. `hub_xtalk_link_up` reads it for link state; the PROM uses it in 0x1fc0230c. |
| `0x400130` | `IIO_ILLR` | 8 | rw | local/node | established | Link-level log of the I/O link (IRIX source): two saturating 16-bit counters, bits 31:16 check-bit errors and bits 15:0 sequence-number errors, read and reset by a kernel monitor (see [what IRIX expects](../../software/kernel/ip27/hub-register-expectations.md#the-link-error-counter-iio_illr)). `ii_llp_error_monitor` (read in full) loads it (at 0xc000000000035098) and clears it in the next instructions (store at 0xc0000000000350a8): bits 31:16 are added to one 64-bit total in the caller's record and bits 15:0 to a second at +8, and a field that reads 0xffff bumps a one-byte overflow counter (at +16 or +17) instead of being added. `capture_hub_stats` does the same through the node alias (load at 0xc000000000043278, clear at 0xc00000000004327c) and `init_hub_stats` clears it at start-up (store at 0xc0000000000433bc). The IRIX source's field names (check-bit count and sequence-number count) settle the role that the binary reading could only infer. |
| `0x400138` | `IIO_IIDSR` | 8 | rw | node | established | Interrupt destination (the I/O error interrupt). `hubii_eint_init` (read in full) composes the word: bits 6:0 the level that `intr_heuristic` allocated, bits 16:8 the node number, bit 24 the enable, and stores that word alone (it does not read +0x138 first, so every other bit is written as zero). Bit 28 is the sent flag (the public header and the IRIX 6.5.7 header name both: `IIO_IIDSR_SENT`, `IIO_IIDSR_ENB`): `hubii_eint_handler` clears it (mask `0x10000000`) after servicing and `hub_error_clear` clears it at error clear, and `bte_error_handler` clears it while setting bit 24 (all read in the disassembly, established). That hardware sets bit 28 when it sends the interrupt and that software clears it to allow the next one is inferred from the name and from those clears. `bte_stall_node` clears bit 24 for the length of its work and restores the old word. |
| `0x400140` | `IIO_IGFX_0` | 8 | rw | node | inferred | Graphics node and widget register 0, written by the graphics flow-control routine at 0x39ba34. |
| `0x400160` | `II_ITTE1` | 8 | rw | node | established | Big-window translation table, entry 0 of seven (`0x400160` to `0x400190`, one per window 1 to 7 of the Hub address space at `0x20000000` steps of 512 MiB; the window number is bits 31:29 of the physical address). Entry layout: bits 11:8 the widget number, bits 4:0 the Crosstalk address bits 33:29. `hub_piomap_alloc` writes `((widget & 0xf) << 8) \| (address >> 29 & 0x1f)` into entry `slot` (slots 0 to 5 are windows 1 to 6); `hub_piomap_free` stores 0x300 into the entry (bits 9:8 set, address bits zero); `hub_ioerror_handler` takes the window number from bits 31:29 of the faulting address, reads entry `window - 1` and rebuilds the widget and the full address from it. The Linux header names the array by base and index (`IIO_ITTE_BASE` `0x400160`, `IIO_ITTE`). |
| `0x400190` | `II_ITTE7` | 8 | w | node | inferred | Entry 6 of the big-window table above (`0x160 + 8 * 6`; window 7, which `hub_ioerror_handler` indexes the same way). `mlreset` stores zero to it for every node when the current node id equals the halfword at gp-32620 (0xc000000000026398). No other code touches it, so only the zeroing is established. |
| `0x400198` | `IIO_IOPRB_0` | 8 | rw | node | established | PIO read buffer entry 0 (`PRB[%d]` in the shipped decode). `hubiio_prb_error_handler` (read in full) tests bit 48, "Write Resp Pkt Error", on entry 0 and then on entries 8 to 15 (0x1a0 to 0x1d8, indexed by eight); a set bit sends the entry to the CRB error path. `hub_setup_prb` programs the entries. **Full addresses (IRIX source, `IIO_IOPRB` macro and `hub_setup_prb`; established):** the entry for widget `w` (only 0 and 8 to 15 have one) is at offset `0x400198 + 8 * (w < 8 ? w : w - 7)`, so widget 0 is `0x400198` and widgets 8 to 15 are `0x4001a0` to `0x4001d8`. Entry 0 through the **local alias** is `0x9200000001400198` (`0x9200000001000000 + 0x400198`). Through the **node-addressed alias** it is `0x9200000001c00198 + (node << 32)` (`0x9200000001800000 + 0x400198`; the shift is 31 in the N-mode build, 32 in M mode, the shift the 6.5.30 kernel and the PROM use here). The Bedrock keeps the same offset and the same alias bases, with the node shifted left 33 ([Bedrock I/O interface](../bedrock_ii/README.md); [graphics widget attach](../../platforms/ip35/graphics-widget-attach.md)). |
| `0x4001e8` | `IIO_IMEM` | 8 | rw | node | established | Miscellaneous enable mask. `hubii_eint_handler` tests bits 0, 4 and 8 to name a shutdown ("Hub Widget 0 has been Shutdown", "BTE 0 ...", "BTE 1 ...") when no timeout bit in 0x400008 explains the error; `hub_xp_error_handler` and `bte_error_handler` write it. The IRIX header (established) names the three bits `IIO_IMEM_W0ESD` (0), `IIO_IMEM_B0ESD` (4) and `IIO_IMEM_B1ESD` (8), commented as widget 0, BTE 0 and BTE 1 "shut down due to error". The 6.5.7 source uses them in opposite senses: the error interrupt reporter above reads a set bit as "has been shut down", while the widget error-routing code treats the link as unusable when neither the widget 0 nor the BTE 0 bit is set, and the BTE error clean-up ORs the widget 0 bit and the failed engine's bit in. So whether a set bit means running or shut down is unknown, and the comment's "enable mask" name does not settle it; a Hub read after a forced BTE error would. |
| `0x4001f8` | `IIO_IECLR` | 8 | rw | local/node | established (access), inferred (effect and engine mapping) | I/O error clear: each store clears the error bits it carries. `hubii_eint_handler` (store at 0xc000000000034f78), after it has called `hubiio_crb_error_handler` and `hubiio_prb_error_handler`, and `hub_error_clear` (store at 0xc0000000000324d8) write `0xffffff`, every error bit. The routine at 0xc000000000034db0 logs an error and then clears one bit, `1 << n` for its third argument (store at 0xc000000000034e04). The block-transfer code uses one bit per engine: the routine at 0xc00000000002bf5c stores 0x20000 for engine 0 and 0x40000 for engine 1 (stores at 0xc00000000002c038 and 0xc00000000002c014), and `bte_error_handler` loads the register (at 0xc00000000003abc0), ORs in the failing engine's bit and stores it back (at 0xc00000000003abe0). |
| `0x400200` | `IIO_IBCN` | 8 | w | node | inferred | CRB count (BTE), written once by `per_hub_init`. |
| `0x4002c8` | - | 8 | r | node | inferred | First of a family of eight-byte registers indexed by the widget number (`0x4002c8 + 8 * widget`; the index is the low byte of the widget id, so the extent is the widget count, not read). `hub_error_devenable` (error code 5 only) reads the register of the widget and, when bit 56 is set, stores the widget number ORed with 0x10 into `IIO_IPDR` (`0x400388`). What bit 56 means is not read. No name in the public header. |
| `0x400308` | `IIO_PRTE_0` | 8 | rw | node | inferred | PIO read address table entry 0 (base of a family): `hub_widget_reset` read-modify-writes entries. |
| `0x400388` | `IIO_IPDR` | 8 | rw | node | inferred | PIO table entry deallocation: `hub_widget_reset` and `hub_error_devenable`. |
| `0x400390` | `IIO_ICDR` | 8 | rw | node | inferred | CRB entry deallocation: `hubiio_crb_free` writes the entry number to release it ("Releasing %s CRB"). |
| `0x400398` | `IIO_IFDR` | 8 | rw | node | inferred | I/O FIFO depth: `hub_init_ifdr_war`, `hub_ifdr_fix_value` and `hub_dmatimeout_kick` read it and rewrite it ("HUB II_IFDR fixed"); the kernel panics if it overflows. |
| `0x4003a8` | `IIO_ICMR` | 8 | rw | node | inferred | CRB management: `per_hub_init`, `hub_merge_clean`, `hub_dmatimeout_kick`. |
| `0x4003b0` | `IIO_ICCR` | 8 | rw | node | inferred | CRB control: read and written seven times by `bte_crb_error_handler`. |
| `0x4003b8` | `IIO_ICTO` | 8 | w | node | inferred | CRB timeout, written once by `per_hub_init`. |
| `0x4003c0` | `IIO_ICTP` | 8 | w | node | inferred | CRB timeout prescaler, written once by `per_hub_init`. |
| `0x400400` | `IIO_ICRB_A` | 8 | rw | node | established | CRB entry 0, word A (first of a family: 15 entries of four words A to D, 0x20 apart; the loop in `save_hub_io_error` runs 15 times). The shipped decode of word A: bit 0 write, bit 1 valid, bits 39:2 network address, bits 44:40 crosstalk transaction number, bits 48:45 source, bit 49 crosstalk error, bit 50 marked, bit 51 uncorrectable data error, bits 55:52 error code, bit 56 error present. Unknown: the scale of the address field. The public Linux `hubio.h` shifts it left 2 (`IIO_ICRB_ADDR_SHFT`), as `hubiio_crb_error_handler` does, while `crbx` and `bte_stall_node` shift it left 3; a CRB captured for a known address would settle it. |
| `0x400408` | `IIO_ICRB_B` | 8 | rw | node | established | CRB entry 0, word B (also entry 1, word B, at 0x400428). Read by `save_hub_err_ext` for all 15 entries, `crbx`, `dump_crb`, `kf_hub_analyze`. |
| `0x400410` | `IIO_ICRB_C` | 8 | r | node | inferred | CRB entry 0, word C. Read by `crbx`, `dump_crb`, `bte_stall_node`. |
| `0x400418` | `IIO_ICRB_D` | 8 | r | node | inferred | CRB entry 0, word D. Read by `crbx` and `dump_crb`. |
| `0x400428` | `IIO_ICRB_B` | 8 | r | local | established | CRB entry 1, word B, read by `save_hub_err_ext` in the loop over entries. |
| `0x410000` | `IIO_IBLS_0` | 8 | rw | local/node | inferred | Block transfer engine 0 length and status. `save_hub_io_error` reads it; `bte_stall_node` writes it to stop the engine. The shipped decode: bits 15:0 length in cache lines, bit 16 error. |
| `0x410008` | `IIO_IBSA_0` | 8 | r | local | inferred | Block transfer engine 0 source address, read by `save_hub_io_error`. |
| `0x410010` | `IIO_IBDA_0` | 8 | r | local | inferred | Block transfer engine 0 destination address, read by `save_hub_io_error`. |
| `0x410018` | `IIO_IBCT_0` | 8 | r | node | inferred | Block transfer engine 0 control, read by `bte_stall_node`. |
| `0x420000` | `IIO_IBLS_1` | 8 | rw | local/node | inferred | Block transfer engine 1 length and status, as 0x410000. |
| `0x420008` | `IIO_IBSA_1` | 8 | rw | local/node | inferred | Block transfer engine 1 source address; `bte_stall_node` writes it, `save_hub_io_error` reads it. |
| `0x420010` | `IIO_IBDA_1` | 8 | rw | local/node | inferred | Block transfer engine 1 destination address; written by `bte_stall_node`. |
| `0x420018` | `IIO_IBCT_1` | 8 | rw | node | inferred | Block transfer engine 1 control; read and written by `bte_stall_node`. |
| `0x420020` | `IIO_IBNA_1` | 8 | w | node | inferred | Block transfer engine 1 notification, written by `bte_stall_node`. |
| `0x430000` | `IIO_IPCR` | 8 | rw | node | inferred | I/O performance counter control: `io_perf_start_count` and `io_perf_stop_count`. |
| `0x430008` | `IIO_IPPR` | 8 | r | node | inferred | I/O performance counter value: `io_perf_start_count` and `io_perf_update_count`. |

### NI: network interface

| Offset | Name | Width | Access | Alias | Grade | What the held code shows |
|---|---|---|---|---|---|---|
| `0x600000` | `NI_STATUS_REV_ID` | 8 | r (PROM also writes bits 17 and 16:8) | local/node | established | Network status, revision and identity. `get_nasid` (read in full) returns bits 16:8 as the node number; `get_hub_chiprev` returns bits 7:4 as the chip revision (the kernel compares it with 5 and 6 in `per_hub_init`). The PROM reads it very early (`start`). The PROM writes the node field and region-size bit 17 (`net_node_set`, `set_coarse_mode`, vector writes for headless hubs); the kernel only reads. The PROM zeroes the node field early in every pass; the vendor table's reset is in [Reset expectations](#reset-expectations). See [node-ids-and-assignment.md](../../platforms/ip27/node-ids-and-assignment.md). **Local NUMAlink peer (established, IRIX 6.5.7m public source, PROM network code):** bit 29 is the link-up flag and bit 28 the reason it is down (0 failed after reset, 1 never came out of reset). The PROM's discovery tests bit 29 of the local copy; clear means no peer, it prints that the local network link is down and leaves only the local Hub in the node list. **Peerless Hub (inferred):** bit 29 reads clear and bit 28 reads one. `check_ni_errors` (6.5.30 `IP27/unix` at 0xc000000000032f40, read in full) tests bits 29 and 28 together when the port error latch is clean: both clear with `NI_PROTECTION` nonzero (its reset) returns "fatal" and so panics on the first bus error (IRIX 6.5.7 source returns fatal without the protection test), and a Hub that never had a peer cannot have "failed after being up". No capture of the register on an Origin 200 or a one-node Origin 2000 is held; reading `0x600000` on one would settle it (see [hub_ni](../hub_ni/README.md#behaviour-notes)). Crossbow arbitration sets its "network OK" flag for the Hub's link from the same bit. Other fields: bit 30 8-bit mode, bit 18 more nodes (1) or more memory (0), bit 17 region size (1 fine, 0 coarse), bits 16:8 node, 7:4 revision, 3:0 chip type. |
| `0x600008` | `NI_PORT_RESET` | 8 | w | local | established (access), inferred (action) | Port reset; the stored value picks the action. `ni_reset_port` (read in full, store at 0xc00000000001d76c), `force_system_shutdown` (store at 0xc00000000003fcb4, after a failed `elsc_system_reset`), the restart routine at 0xc000000000029814 (store at 0xc000000000029968, same shape) and the PROM (store at 0xc00000001fc00ee0) write 129 (0x81). `hubni_error_handler` (store at 0xc000000000033240, taken only on the local network error interrupt) and `llp_pfail_intr` (store at 0xc00000000003e618, on its one-node path, after it edits NI_DIAG_PARMS bit 12) write 2. **Bits (IRIX source, established):** bit 7 sends a warm reset, bit 1 a link reset, bit 0 resets the entire Hub, so 129 is warm reset plus Hub reset and 2 is a link reset alone. Whether bit 0 reaches beyond this Hub's node is unknown. OpenBSD writes bits 1 and 0, never 7, to every other node and last to its own, which reads as bit 0 resetting only the Hub written (inferred, established); IRIX writes bits 7 and 0 together, to each node in turn when it tears partitions down, so bit 7 is what carries the reset onward (inferred). A Hub specification or a two-node capture would settle it ([hub_ni](../hub_ni/README.md#firmware-and-driver-evidence-for-the-network-interface-established-unless-stated), port reset writes). |
| `0x600010` | `NI_PROTECTION` | 8 | r (census; the table says read-write and the PROM stores to it) | local | established (access), inferred (role) | Read only to test for zero when a network port error needs deciding. `hubni_error_handler` (read in full) loads it (at 0xc0000000000331cc) when NI_PORT_ERROR bit 37 is set: zero is the benign case, which calls `cmn_err` with level 21, reads NI_PORT_ERROR_CLEAR (at 0xc000000000033318) and returns, and any other value goes on to the panic path. `check_ni_errors` (loads at 0xc000000000032fe0 and 0xc0000000000330c8) makes the same test on two paths: zero calls `cmn_err` with level 21, reads the clear alias and returns 0, and non-zero calls it with level 20 and returns 1. Inferred: it records a protection fault on the port, and a clear register means the error did not come from one. **Writers (none in the kernel binary, which only reads it):** the PROM stores 1 (bit 0, reset permitted) at network initialisation and brackets its system-controller NVRAM initialisation with a store of the complement and then 1 (IRIX source, established); the PROM's partition code stores 0 to a remote Hub to fence it against an incoming reset and 1 to lift the fence (IRIX source); OpenBSD stores 1 before it resets each node. Stock PROM 6.156 leaves it at 1. |
| `0x600018` | `NI_GLOBAL_PARMS` | 8 | rw | node | inferred | Global parameters, read-modify-written by `per_hub_init`. |
| `0x600100` | `NI_SCRATCH_REG0` | 8 | w (census; peers read it by vector) | local/node | established (layout from PROM source), inferred (register behaviour) | PROM scratch: bits 47:0 hub NIC, 55:48 partition id (all ones until set), the whole word all ones while a peer is not running; peers read it by vector during discovery. One PROM store at 0x1fc00e94. See [cross-node-boot-checks.md](../../software/firmware/ip27/cross-node-boot-checks.md). |
| `0x600108` | `NI_SCRATCH_REG1` | 8 | rw | local/node | established (layout from PROM source, bit tests in the 6.156 code), inferred (register behaviour) | The PROM's advertisement word: 15:0 object count, then node number (`0xffff` none); 17 barrier; 22 discovery done; 39:24 barrier call-site line number after the election; 51 booted; 53 exception; and more. Bit table: [cross-node-boot-checks.md](../../software/firmware/ip27/cross-node-boot-checks.md). The PROM uses it as a state word across 0x1fc0230c and 0x1fc02d3c (14 sites). |
| `0x600110` | `NI_DIAG_PARMS` | 8 | rw | local/node | established (access), inferred (role) | Read-modify-written in two kernel routines. `per_hub_init` (load at 0xc000000000026c88, store at 0xc000000000026c90) clears bit 18 of the node's copy, only when the word at gp+2324 is nonzero, in the same step that it ORs `0xffff << 32` into NI_GLOBAL_PARMS. `llp_pfail_intr`, the network-link power-fail interrupt, does so on the path where the `vector_read` at 0xc00000000003e4ac returns a zero low nibble and the byte at 0xffffffffffffc523 is set: it makes the same edit through `vector_read` and `vector_write` (calls at 0xc00000000003e5b4 and 0xc00000000003e5dc), then loads the register (at 0xc00000000003e5e8), sets bit 12 when the word at gp+2480 equals 8 and clears it otherwise, stores it (at 0xc00000000003e608) and, after a 100 microsecond wait, writes NI_PORT_RESET with 2 (store at 0xc00000000003e618). Inferred: diagnostic and link-recovery control bits. |
| `0x600200` | `NI_VECTOR_PARMS` | 8 | w (census; the table says read-write) | node | established (name and fields, IRIX 6.5.7 header), inferred (effect) | Vector parameters. The vector routines (`vector_write_node`, `vector_read_node`, `vector_exch_node`) store it to start a router access; the order is data (0x210), vector (0x208), the age register, then parameters. Fields: bits 49:40 PIO id, 39:32 write id, 19:3 the router register address, 1:0 the type (0 read, 1 write, 3 exchange; 2 undefined). The kernel sends PIO ids 123 for a write, 456 for a read and 789 for an exchange. |
| `0x600208` | `NI_VECTOR` | 8 | w | node | established (name, IRIX 6.5.7 header: "Vector PIO route"), inferred (encoding) | Vector (router path) for a vector access; first of the stores before the parameter store. |
| `0x600210` | `NI_VECTOR_DATA` | 8 | w | node | established (name, IRIX 6.5.7 header) | Vector data for a write; the exchange routine also writes the value to send here. |
| `0x600300` | `NI_VECTOR_STATUS` | 8 | r | local/node | established (name and fields, IRIX 6.5.7 header) | Vector status. Fields: bit 63 valid, 62 overrun (an extra response; the routines retry), 60:51 target, 49:40 PIO id, 39:32 write id, 31:3 address, 2:0 type (the request type echoed, or 4 address error, 5 command error, 6 protection error, 7 unknown; bit 2 marks an error). The vector routines poll bit 63 with a 10 microsecond delay in the shipped kernel (the 6.5.7 source delays 1 microsecond, writes only) and test bit 62; a timeout is only the poll count running out, then a retry (sequence and counts in [hub_ni](../hub_ni/README.md#how-software-launches-a-vector-operation)); the router strings ("Vector response timeout", "Invalid vector") name the failures. |
| `0x600310` | `NI_VECTOR_READ_DATA` | 8 | rw | node | established (name, IRIX 6.5.7 header) | Vector read data, read by `vector_read_node` and `vector_exch_node`; the kernel first stores `0xdeadbeefdeadbeef` here (inferred: a marker for data not yet returned). |
| `0x600380` | `NI_VECTOR_CLEAR` | 8 | r | node | established (name, IRIX 6.5.7 header: "Vector PIO read & clear status") | Vector clear (read to clear): read by all three vector routines before a new access. |
| `0x600500` | `NI_AGE_CPU0_MEMORY` | 8 | rw | node | established (name and field, IRIX 6.5.7 header), inferred (effect) | Age register for CPU 0 memory (public header name), read and rewritten by the vector routines (bits 11:10 replaced by 1, the virtual channel field `NAGE_VCH`, channel B) around each access. The 6.5.7 source comment says ordinary Craylink traffic stays on channel A and only vector operations use B, as a router workaround. |
| `0x600510` | `NI_AGE_CPU1_MEMORY` | 8 | rw | node | inferred | As 0x600500 for CPU 1; selected by the processor slice. |
| `0x608008` | `NI_PORT_ERROR` | 8 | r (census; the table says read-write) | local/node | established | Port error latch, read without clearing it. The mask `0x3eff000000` (bits 31:24 and 37:33) marks a fault: `check_ni_errors` (load at 0xc000000000032f50) tests it and branches to its report path, `hubni_error_handler` (load at 0xc0000000000331a4) tests bit 37 alone, and `ni_llp_error_monitor` (load at 0xc000000000035104) logs a message and skips its counting when any of bits 37:33 is set. `hubni_print_state` (load at 0xc000000000032f14) passes the value to `show_ni_port_error`, whose decode is in the error section, and `save_hub_ni_error` (load at 0xc00000000002fdd0) stores it at +16 of the 32-byte record it fills. |
| `0x608088` | `NI_PORT_ERROR_CLEAR` | 8 | r | local/node | established (access), inferred (effect) | Read-and-clear alias of NI_PORT_ERROR: the value has the same layout and the read resets the latch. `ni_llp_error_monitor` (load at 0xc000000000035120) adds bits 23:16, 15:8 and 7:0 to 64-bit totals at +0, +8 and +16 of the caller's record, and a field that reads 0xff bumps a one-byte overflow counter (+24, +25, +26) instead. `capture_hub_stats` (load at 0xc0000000000431ec) splits it the same way and calls `hubni_error_handler` when the fault mask is set; `init_hub_stats` reads it once to drop stale counts (load at 0xc0000000000433c8). `hub_error_clear` (load at 0xc0000000000324b0) and `check_ni_errors` (loads at 0xc000000000033008 and 0xc0000000000330f0) read it and ignore the value, and `llp_pfail_intr` polls it (loads at 0xc00000000003e510 to 0xc00000000003e570) until bit 37 reads clear. |
| `0x638000` | `NI_META_TABLE0` | 8 | w | node | inferred | First meta-router table entry, written by an unnamed kernel routine (0x3ebf0). |
| `0x638100` | `NI_LOCAL_TABLE0` | 8 | w | node | inferred | First local routing table entry, written by the same routine. |

### Registers the source names that the census does not reach as rows

| Offset | Name | Access | Grade | What is known |
|---|---|---|---|---|
| `0x0` | `PI_CPU_PROTECT` | rw | established (layout and reset), inferred (effect of a clear bit) | One bit per source node: a set bit lets that node reach this Hub's registers. Reset all ones (vendor table); partition setup stores the partition's region mask on every node and the PROM library's register-reset helper stores all ones; the refused-access reporter tests the source node's bit ([error section](#error-reporting-for-a-refused-or-timed-out-uncached-write-and-read), item 4). The census row `0x0` with the index flag is a different thing (see Addresses). |
| `0x8` | `PI_PROT_OVERRD` | w | established (offset, name, pass-phrase), inferred (role) | Write-special. The IRIX header spells it `PI_PROT_OVERRD` and the register table `PI_PROT_OVRRD`; both mean this register. The table's value is the eight ASCII characters `SGIrules` (`0x5347_4972_756c_6573`), the same constant the kernel header names as the password that releases protection; the header says the register clears a CPU protection bit. No shipped code writes it: the effect of the write is unknown. |
| `0x10` | `PI_IO_PROTECT` | rw | established (layout, reset), inferred (effect) | Interrupt-pending protection, a permission mask whose bit layout is not stated (inferred from the partition setup, which stores the region mask here); reset 0 (vendor table). The PROM library's register-reset helper has its store of 0 here switched off with a note that zero stops widgets interrupting the processor. |
| `0x318`, `0x340` | `PI_GFX_INT_CNTR_A`, `PI_GFX_INT_CNTR_B` | rw | established | Graphics interrupt counter, 26 bits, one per processor slot. `gfx_flow_delayed_hiwater_intr_prehandler` stores 0 to the one of the processor's slice (`0x300 + 40 * slice + 0x18`, see the routine entry below); the census records the computed address only as an index. Reset 0 (vendor table). |
| `0x400000` | `IIO_WID` | r | established (layout), inferred (reset) | Widget identification of the Hub's I/O interface, read-only: revision 31:28, part number 27:12 (`0xc101`), manufacturer 11:1, bit 0 is outside the table's fields (reset bit 0 clear), while the Crosstalk convention says it reads one (inferred). Reset `0x1c101048` from the vendor table: revision 1, part `0xc101`, manufacturer `0x24`; OpenBSD's Crosstalk table lists the Hub under `0x36`, so the manufacturer stays unsettled and the reset is graded inferred, as in `registers-extra.toml`. This page holds the table's `0x1c101048` as the vendor value; bit 0 (table: clear, Crosstalk convention: set) is not settled. No kernel or PROM 6.156 site reads it (no census row), so there is no read sequence to record; whether a widget-ID read of the Hub's own widget slot returns this register is unknown ([io-interface.md](io-interface.md)). |
| `0x60` | `PI_REPLY_LEVEL` | rw | established (offset, access, reset), unknown (role) | Reply level. The offset is `0x60` in both the IRIX and the public Linux headers; the vendor table's `0x10060` is a transcription slip ([Errata and driver workarounds](#errata-and-driver-workarounds)). Reset 0 (vendor table, established). No shipped code touches it, so what it does is unknown. |
| `0x80` | `PI_SOFTRESET` | w | established (offset, name, access), unknown (effect) | The header's comment says it soft-resets both processors; the header gives no value or fields, and no shipped code writes it. The only soft-reset-like store the code makes is the graphics flow-control routine's store to `0x20068` (`PI_HARDRESET_BIT`), whose role is not read. |
| `0x200090`, `0x200098` | `MD_MEM_DIMM_INIT`, `MD_DIR_DIMM_INIT` | w | established (offset, access, layout), unknown (effect) | DIMM mode initialisation for memory and directory: select in bits 35:32, mode in bits 11:0 (header). Write-only in the IRIX register table. No shipped site writes them (the PROM probes banks through `MD_MEMORY_CONFIG`), so what the mode bits program is unknown. |
| `0x600400`, `0x600408` | `NI_IO_PROTECT`, `NI_IO_PROT_OVRRD` | rw, w | established (offset, access, reset), unknown (effect) | Per-region PIO protection mask and its override. Reset of the mask is all ones, which permits every region (vendor table, established); the header gives no layout, unlock value or refusal behaviour, and no shipped code touches either. |
| `0x608000` | `NI_PORT_PARMS` | rw | established (offset, access), established (reset) | Port parameters. Reset `0x1bf0` (vendor table); the fields are in [hub_ni](../hub_ni/README.md). No shipped binary routine writes it; the IRIX source has software write a revision-dependent default (`0x1bf0` or `0x7f0`). |

Registers the public headers define that no census row reaches: PI 39, MD 33, II 21, NI 12 (listed in the last section; the rows above are among them, because the counts are of census rows). They are
unknown, not absent: the kernel's computed-index loops (the CRB and PRB entry tables, the vector routines) reach more slots than
the scan records.


## Error and interrupt handling (established unless marked)

Functions read in full: `hub_error_init`, `hubpi_eint_handler`, `hubpi_spool_get_next`, `process_error_spool`,
`huberror_process_wrb_error`, `huberror_process_stack_entry`, `hubii_eint_init`, `hubni_eint_init`, `hubiio_prb_error_handler`,
`hub_ioerror_local`, `save_hub_pi_error`, `save_hub_md_error`, `save_hub_io_error`, `save_hub_ni_error`, `save_hub_err_ext`,
`hub_error_clear`, `hubii_eint_handler`, `handle_uncac_buserr`, `hub_ioerror_handler`, `hubni_error_handler`, `log_md_errors`
(the last five under the routine readings below).

### PI error interrupt pending (`0x400`), mask (`0x408`, `0x410`)

The decode text the kernel prints for this register (the "HUB error interrupt register" listing) names 25 bits. Odd bit numbers
are CPU A, even are CPU B (every pair is B at the even bit); the order agrees with `hub_error_init` and the handler, which pick
the A bit when the processor's slice is 0.

**Grade of the table.** Established: the bit-to-text mapping (the 25 strings the kernel prints, in bit order) and the pairing of odd bits with CPU A and even with CPU B (the routines named above, read in full). The handler-class column is established for the routines read in full and inferred for `hubii_eint_handler`, `handle_uncac_buserr` and the other routines listed above as not read in full. Inferred: that each text names the condition that sets its bit.

| Bit | Mask | Shipped text | Handler class | Grade |
|---|---|---|---|---|
| 0, 1 | `0x1`, `0x2` | B, A spool count compare | misc: `process_error_spool`, then clear | established (text); established (class: the handler tests this A/B pair of pending bits and takes the misc path); inferred (condition) |
| 2, 3 | `0x4`, `0x8` | B, A spurious message | misc: message printed, clear | established (text); established (class: the handler tests this A/B pair of pending bits and takes the misc path); inferred (condition) |
| 4, 5 | `0x10`, `0x20` | B, A write response block, **timeout** error | misc: `process_error_spool`, then clear | established (text); established (class: the handler tests this A/B pair of pending bits and takes the misc path); inferred (condition) |
| 6, 7 | `0x40`, `0x80` | B, A write response block, **write** error | misc: `process_error_spool`, then clear | established (text); established (class: the handler tests this A/B pair of pending bits and takes the misc path); inferred (condition) |
| 8, 9 | `0x100`, `0x200` | B, A SysState parity error | fatal | established (text); established (class: inside the `0xcfff00` test that sends `hubpi_eint_handler` to its fatal path); inferred (condition) |
| 10, 11 | `0x400`, `0x800` | B, A SysAd error during data cycle | fatal | established (text); established (class: inside the `0xcfff00` test that sends `hubpi_eint_handler` to its fatal path); inferred (condition) |
| 12, 13 | `0x1000`, `0x2000` | B, A SysAd error during address cycle | fatal | established (text); established (class: inside the `0xcfff00` test that sends `hubpi_eint_handler` to its fatal path); inferred (condition) |
| 14, 15 | `0x4000`, `0x8000` | B, A SysCmd parity error (the text says "address cycle") | fatal | established (text); established (class: inside the `0xcfff00` test that sends `hubpi_eint_handler` to its fatal path); inferred (condition) |
| 16, 17 | `0x10000`, `0x20000` | B, A SysCmd parity error (the text says "data cycle") | fatal | established (text); established (class: inside the `0xcfff00` test that sends `hubpi_eint_handler` to its fatal path); inferred (condition) |
| 18, 19 | `0x40000`, `0x80000` | B, A write or timeout error during spool | fatal | established (text); established (class: inside the `0xcfff00` test that sends `hubpi_eint_handler` to its fatal path); inferred (condition) |
| 20, 21 | `0x100000`, `0x200000` | B, A received uncorrectable error during an uncached load | the handler has a print-and-clear branch, but `hub_error_init` masks both bits out, so it never runs; the bits are read through the bus-error path | established (bits and text); established (the `0x100000`/`0x200000` test in `hubpi_eint_handler`, and that `hub_error_init` masks both out, as above) |
| 22, 23 | `0x400000`, `0x800000` | SysState tag error (the text says B for both) | fatal | established (text); established (class: inside the `0xcfff00` test that sends `hubpi_eint_handler` to its fatal path); inferred (condition) |
| 24 | `0x1000000` | memory/directory uncorrectable error | `log_md_errors` | established (bit and text, read from the kernel string table); established (class: `hubpi_eint_handler` calls `log_md_errors`, read in full) |

**Grade of the table.** Established: the bit numbers and the shipped text of all 25 entries (the kernel's decode strings, one per bit from 0 to 24, in order, read from the `IP27/unix` string table; for example "0: CPU B spool count compare", "24: Memory/Directory uncorrectable error") and the handler class of bits 0 to 23 (`hubpi_eint_handler`, read in full). Inferred: what hardware condition raises each bit, since the text is all the kernel says (the spool count compare, the spurious message and the two write-response-block errors are named, not described). Bit 24 goes to `log_md_errors` (read in full below: it reads and clears the four memory-controller latches, saves them and panics when a latch is fatal), and the handler stores nothing to `0x400` for it: the memory controller's own latch clear drops the bit (the 6.5.7 source comment says so, and Error clear above has bit 24 cleared in MD). `hub.h`, generated from the census, carries no names for these bits.

"Fatal" is established from `hubpi_eint_handler`: when `pending & mask & 0xcfff00` is nonzero (bits 8 to 19 and 22 to 23)
it calls `enter_panic_mode`, prints "Fatal PI error interrupt received" and `kl_panic`. The misc bits (0 to 7, 20, 21) are
handled and cleared by storing the bit mask back to `0x400`.

**Masks (read in full in `hub_error_init`).** With both processors enabled (`0x50`, `0x58` nonzero) the CPU A mask is
`0x016555aa` and the CPU B mask `0x009aaa55`, then bit 21 is removed from A and bit 20 from B. With only A enabled the A mask is
`0x01aaaaaa`; with only B, the B mask is `0x01555555`. So each processor's error line carries its **own** misc errors (A: bits
1, 3, 5, 7), the **other** processor's fatal errors (A mask: bits 8, 10, 12, 14, 16, 18, 22), and bit 24; the uncached-load
bits 20 and 21 are always masked off. Slice 0 reads `0x408` in the handler, slice 1 reads `0x410`.

**Delivery.** `hub_error_init` calls `cause_intr_connect(6, hubpi_eint_handler)`: the PI error interrupt is level 6 of that
routine's eight-entry table (levels 2 and 3 are refused, 0 to 7 otherwise). That the level is a processor Cause interrupt-pending
bit number is **inferred** (the table is indexed by it; the dispatcher was not read).

### PI error status, error stack

- **Status 0** (`0x430` A, `0x450` B), fields from the shipped "HUB error status 0" text: bits 2:0 error type (the text splits
  it into read-buffer and write-buffer tables), 5:3 request (T5 RRB) number, 16:6 message supplemental, 24:17 message command,
  61:25 error address (a physical address shifted right by 3: the text prints `field << 3`), bit 62 overrun, bit 63 valid.
- **Status 1** (`0x440` A, `0x460` B), from the "HUB error status 1" text: bits 20:0 spool count, 28:21 CRB timeout counter,
  38:29 invalidate counter, 41:39 write- or read-buffer number, 52:43 CRB status, 63:53 message source. Bit 42 selects write
  buffer (1) or read buffer (0): `huberror_process_stack_entry` tests it as bit 42 of the second status word.
- **Error type tables** (shipped text). Read buffer: 0 read access error, 1 uncached partial read error, 2 directory error, 3
  timeout error. Write buffer: 0 write access error, 1 uncached partial write error, (2 printed as UNKNOWN); the code also
  treats **type 3 as a write timeout** (`huberror_process_wrb_error` branches on 3 with the same partition and page checks as
  type 0). Type 1 on a write buffer goes to `kl_ioerror_handler` (the PIO write error path), types 0 and 3 to the partition and
  page checks (`error_check_part_page`, `partition_handle_error`), anything else prints "Invalid WRB error type".
- **Release.** When the status registers hold a valid first error and the error stack has no entry, `hubpi_spool_get_next`
  reads status 0 and 1 and then **stores zero to `0x448` (A) or `0x468` (B)**, the register the public header calls the clear
  alias of status 1; PROM 6.156 stores a 64-bit zero to the status 0 clear alias `0x438` at `0x1fc56548` to `0x1fc5660c` (see
  [the processor interface page](../hub_pi/README.md#firmware-and-driver-evidence-for-the-processor-interface-established)); no held code touches `0x458`. Whether reading either alias clears
  status 0 is unknown.
- **Error stack.** The hardware appends entries to a memory ring whose end it exposes in `0x418` (A) / `0x420` (B); the size code
  is `0x428`. `hubpi_spool_get_next` keeps two software pointers per processor, advances the read pointer by 8 and compares it
  with the hardware pointer; entries are read from memory, not through registers. The ring is naturally aligned to its size: after
  the advance the pointer wraps (the size is subtracted) when its low bits below the size are all zero, and the size is `4096 << (code - 1)`
  bytes, so the size register counts in bytes of ring, not entries (established: `hubpi_spool_get_next`, `hub_error_init`, `dump_error_spool`).
- **Error stack entry layout** (established, from the kernel's printer `print_spool_entry` in `IP27/unix` at 0xc000000000035428, read in full,
  with `decode_xrb_err` at 0xc000000000035390 and `decode_crb_stat` at 0xc0000000000353c4). An entry is one doubleword, and a spool read fills only the first output
  word of `hubpi_spool_get_next`. It is packed differently from the two status registers:

  | Bits | Field (printed as) |
  |---|---|
  | 2:0 | error type, named from a read table or a write table by bit 12 |
  | 5:3 | the "supp" number |
  | 8:6 | the "T5 req #" number |
  | 11:9 | the "CRB #" number |
  | 12 | set: "WRB"; clear: "RRB" (the shipped printer does not expand either; "write response block" for WRB is inferred from the pending-bit names, and no read expansion is in the binary) |
  | 22:13 | CRB status: bits 14:13 as a decimal digit after an "E", bits 22:15 as eight flag positions, lowest bit first, bit 15 to bit 22 each the letter P, V, R, A, W, H, I, T (the byte string at 0xc0000000014164a8) when set and a dash when clear; the string has a ninth position before the "E" that is always a dash, because the printer passes 10 bits and the ninth flag would be bit 23 |
  | 30:23 | command ("Cmd %02x") |
  | 63:31 | cache line address, printed as the field shifted left 7 |

  (The public header gives the type two bits; the printer masks three, and all valid types fit two.)
  **Grade and the status 0 address.** The field positions in this table are established by `print_spool_entry`: its shift and mask immediates are 7 (the type, "supp", "T5 req #" and "CRB #" masks, plus the left shift of the address), 3, 6, 9 and 13 (right shifts), `0x3ff` (the ten-bit CRB status passed to `decode_crb_stat`), 23, `0xff` (the command), 31 (the address shift) and a shift by 51 that moves bit 12 to the sign for the write-or-read test (re-read with `retools/tools/hostfacts.py`; the pairing of each immediate with its field was checked against the printed labels, not traced instruction by instruction). The meaning of "supp" and "T5 req #" is unknown beyond the printed label. The address line is not in conflict with the status 0 bullet above: the stack entry and status 0 are different registers with different packing. Both reach a 40-bit physical address, 33 bits shifted left 7 here (a 128-byte line address) against 37 bits shifted left 3 there (a doubleword address).
  `get_matching_spool_addr` uses the same positions (address from 63:31, buffer kind from bit 12). Inferred: that the hardware writes the entries
  (no kernel routine read stores into the ring; the kernel only reads it through the `0x9600000000000000` window) and that `0x418` and `0x420` are
  the hardware's write pointers (the software read pointer is compared with them and refreshed from them when the ring looks empty).

### Interrupts to the processor

How a take works (pending cleared by the dispatcher before the handler, mask untouched, Bridge pin sends one set per assertion) and which levels PCI pins get: [interrupt-delivery.md](interrupt-delivery.md).

| Source | Level | Programmed by |
|---|---|---|
| PI errors | cause level 6 | `cause_intr_connect(6, hubpi_eint_handler)` (`hub_error_init`) |
| NI errors, local | 126 | `intr_connect_level(cpu, 126, ...)` in `hubni_eint_init`, one connect for the node |
| NI errors, remote | 103 + slice | `hubni_eint_init` loop over the two slices |
| II errors | allocated at run time (64, inferred) | `intr_heuristic` returns the level; `hubii_eint_init` writes it, the node number and the enable into `0x400138` |
| Memory/directory single-bit errors | 125 (established) | `install_eccintr` (`IP27/unix` at 0xc00000000004a898, read in full) connects level 125 on the node's first processor, the "MD Correct. Error" entry of the hardwired table below; called from `per_hub_init` |

Levels 0 to 63 are in pending register `0x98` and mask `0xa8`, levels 64 to 127 in `0xa0` and `0xb0` (CPU A; CPU B's masks are
0x10 above): `intr_connect_level` writes `level + 64 * group` to `0x90` and sets bit `level` in a software mask. The II error
level number is not a constant in the binary, but the allocator is read in full:

- **The II error level** (inferred). `hubii_eint_init` calls `intr_heuristic` with no wanted level (-1) and flag word 4. The shared helper
  (the code at 0xc00000000003810c that `intr_reserve_level` at 0xc000000000038340 also enters) treats flag bit 2 with a negative wanted level as
  "use the second block of levels (64 to 127)": it scans the target processor's 64 level records of that block, in index order, for the first
  whose in-use bit (bit 0 of the word at +4652 of a 48-byte record) is clear, sets the bit and returns the index plus 64. The levels already used
  when `hub_error_init` runs are the hardwired ones that `intr_reserve_hardwired` (called just before it in `per_hub_init`) reserves, none of which
  is 64 (list below). So the II error interrupt is level 64 unless another caller took it first on that processor. In the 6.5.7 source a level of this block is taken only by a caller that passes the error-interrupt flag: the hardwired list, `hubii_eint_init` itself, and the widget interrupt allocator for a device whose descriptor marks its interrupt as an error (a Bridge error interrupt), which runs when that device attaches, after `per_hub_init`. `per_hub_init` runs `intr_reserve_hardwired`, then `hub_error_init` (which calls `hubii_eint_init`), then `install_eccintr`. So level 64 on the target processor is the expectation (established for the 6.5.7 source; inferred for 6.5.30, whose widget-attach callers were not read). A node with no processor of its own takes the nearest node's processor, where level 64 may already be in use.
- **Hardwired levels** (established from the table `intr_reserve_hardwired` walks, 16-byte records of level (first byte), flags (word at +4) and
  a name pointer (doubleword at +8), starting at 0xc0000000014165f8 and ending at a record whose level byte is 0xff): level 0 "Reserved",
  1 "Gfx A", 2 "Gfx B", 3 "Migration" (flags 8), 4 "Hub I2C", 5 "Crosscall A", 6 "Crosscall B", 7 "CPU Action A", 8 "CPU Action B",
  9 "MSC Message" (flags 8); then, all with flags 4: 121 "IO Error", 122 "Clock Error", 123 "Correctable Error A", 124 "Correctable Error B",
  125 "MD Correct. Error", 126 "NI Error", 103 and 104 "Remote NI Error", 127 "MSC Panic", 105 and 106 "LLP Pfail WAR" (one shared name string). The reserved levels 126 and 103/104
  match the network-interface levels `hubni_eint_init` connects. A level named "IO Error" at 121 is therefore reserved but is not the one the
  II error interrupt receives: `hubii_eint_init` allocates its own.
  The public IRIX 6.5.7m interrupt header (the SN interrupt header) states the same assignments by bit of each pending
  register (established, and it agrees with the table above): pending register 0 bits 0 reserved, 1 and 2 graphics A and B, 3 page migration, 4 UART (the 6.5.30 table above calls level 4 "Hub I2C"),
  5 and 6 `CC_PEND` A and B (the table above calls them crosscall), 7 and 8 CPU action A and B, 9 system-controller message; pending register 1 bits 39 and 40 network broadcast error B and A
  (levels 103 and 104), 41 and 42 link power-fail B and A (105, 106), 57 I/O error ("set up by prom"), 58 clock error, 59 and 60 correctable error A and B, 61 memory/directory
  correctable error, 62 network error, 63 system-controller panic. The same header comments the processor lines: L0 and L1 software interrupts, L2 pending
  register 0, L3 pending register 1, L4 real-time clock, L5 profiling timer, L6 hub errors, L7 count/compare. It also marks bit 53 "set up by PROM to catch Bridge errors" and bits 45 to 52 as reserved for the PROM.
- **Cause level 6 as a processor line.** `cause_intr_connect` (0xc000000000038ff4) accepts levels 0, 1 and 4 to 7 (it fails for a negative level,
  for 2 and 3, and for 8 and above) and stores the handler (doubleword) and its argument (word) in the 16-byte record at `16 * level` of a table.
  The interrupt dispatcher `intr` (0xc0000000000392d8) tests bits `0x100 << n` of its fourth argument and, for the first set bit in the order
  n = 6, 3, 5, 7, 4, 0, 2, 1, calls the handler of record n. **The fourth argument is the processor's raw Cause register
  (established, `IP27boot/kernel.o` and `IP35boot/kernel.o`, same code in both).** The exception entry `ecommon` (`kernel.o` 0x2d770 in the IP35 object)
  executes `mfc0 a3, Cause`, saves Status in `s0`, takes `(Cause & 0x7c)` as the exception code and jumps through a table indexed by it; the
  table entry for code 0 is `VEC_int`, which passes Status as the third argument (`move a2, s0`) and calls `intr` with the
  frame, the exception code, Status and Cause. `intr` first requires `Status & Cause & 0xff00` to be nonzero (otherwise it takes
  a no-pending-interrupt path), then picks the handler from the raw Cause bits, not from the masked set: a pending line that Status has
  masked off still outranks a lower-priority enabled one if its bit comes earlier in the order above (it tests `0x4000`, `0x800`,
  `0x2000`, `0x8000`, `0x1000`, `0x100`, ... in turn). Bits 15:8 of Cause are the interrupt-pending field, so cause level 6 is the Cause IP6 bit
  (`0x4000`): **established** for the dispatcher side. Before calling the handler it runs `splx` with the word at `+8` of the record
  (`cause_intr_connect`'s third argument, which `hub_error_init` passes as 1) and `intr` returns in `v0` the word it reloads from `+0xc` of the record after the handler runs (`cause_intr_connect` stores only the handler at `+0` and its third argument at `+8`; who writes `+0xc` was not read). The handler is
  called with the exception frame as its only argument. What still rests on inference is that the PI error pending
  bits are wired to that line by the hardware: no software writes the wiring. The IRIX interrupt header names the processor lines and gives line 6 as the Hub error line (established); a Hub specification, or a Cause read with a PI error pending on a Hub with the mask enabled, would settle the wiring.

### MD error latches

The shipped decode text, with field positions:

- **Directory error** (`0x50`, clear alias `0x58`): bit 0 multiple correctable directory ECC, 1 multiple protection-rights error,
  2 multiple uncorrectable directory ECC, 28:3 bad directory space address, 38:32 bad directory syndrome, 41:39 bad access
  encoding, and the text table holds three valid-bit strings whose leading numbers read "61: uncorrectable", "62: protection rights ecc error" and "63: correctable".
  **The leading numbers are mis-typed, not the meaning** (established, `show_hub_md_err` in `IP27/unix` at 0xc000000000030cc0, 1160 bytes, read in full).
  The routine tests bit 63 and prints the string numbered 61 ("uncorrectable directory ecc"), tests bit 62 and prints the string numbered 62, and tests
  bit 61 and prints the string numbered 63 ("correctable directory ecc"). It also prints the three "multiple" strings only beside their partner:
  bit 0 ("multiple correctable") only when bit 61 is set, bit 1 ("multiple protection rights") only when bit 62 is set, and bit 2
  ("multiple uncorrectable") only when bit 63 is set. So the decoder itself treats bit 63 as the uncorrectable flag and bit 61 as the correctable flag,
  which matches the public header (63 uncorrectable, 62 access error, 61 correctable), `log_md_errors` (bit 63 or 62 is fatal) and `memerror_sbe_intr`.
  Treat the numbers in the shipped text as a typo; the register meaning is the header's. The whole directory block is printed only when at least one of bits 63, 62 and 61 is set.
- **Memory error** (`0x70`, clear `0x78`): bit 0 multiple correctable, 1 multiple uncorrectable, 31:3 bad address pointer
  (shifted left by 3), 39:32 bad memory syndrome, 62 correctable, 63 uncorrectable. Agrees with the code (`memerror_sbe_intr`
  treats bit 63 as the hard error) and the public header.
- **Protocol error** (`0x60`, clear `0x68`): bit 0 multiple protocol errors, 31:3 request address (<< 3), 32 initiator same or not
  same as the directory pointer, 36:33 directory state (shared, poisoned, exclusive, busy shared, busy exclusive, wait,
  reserved, unowned), 37 requester priority, 39:38 initiator access, 47:40 request type, 49:48 backoff control, 60:50 request
  initiator (node and processor), bit 63 valid.
- **Misc error** (`0x80`, clear `0x88`): no field text.
- `save_hub_md_error` saves a latch only when its valid bit (63; for misc, any bit) is set. The clear aliases are **read** to
  clear (`hub_error_clear`).

### II and NI error latches

- **Widget status** (`0x400008`): bit 32 "Error (crazy) bit set"; when it is set `hubii_eint_handler` (read in full) names the reason from
  bits 9 (micro-packet retry timeout), 6 (crosstalk tail timeout), 5 (crosstalk credit timeout), else from the enable-mask bits 0
  (widget 0 shutdown), 4 (block transfer engine 0), 8 (engine 1) or "Unknown", and then panics with that reason (`cmn_err` at level 0, the panic level).
- **PIO read buffer entries** (`0x400198`, `0x4001a0` to `0x4001d8`): bit 48 "Write Resp Pkt Error". `hubiio_prb_error_handler`
  tests that bit on entry 0 and entries 8 to 15 and sends a set entry to the CRB error path.
- **CRB entries**: word A fields in the table above; the error code field (bits 55:52) selects a printed "(%s Error)" name.
- **I/O error clear** `0x4001f8`: `hubii_eint_handler` stores `0xffffff`, after the CRB and PRB handlers have run. It also clears bit 28 (the sent flag) of `0x400138`.
- **NI port error** (`0x608008`, clear alias `0x608088`): bits 7:0 count of link sequence-number errors, 15:8 check-bit errors,
  23:16 retries, then flags 24 to 27 virtual channel 0 to 3 receiver tail timeout, 28 to 31 virtual channel 0 to 3 credit
  timeout, 32 reserved, 33 receiver FIFO overflow, 34 message with the wrong destination, 35 bad network message, 36 bad internal
  message, 37 link reset detected (shipped text). `hubni_error_handler` resets the port by storing to `0x600008`.

## Access sequences (established unless marked)

- **Node number and identity.** `get_nasid`: read `0x600000`, shift right 8, mask `0x1ff`. `get_hub_chiprev`: read `0x600000`
  through the node alias, shift right 4, mask 15. `get_slice`: read `0x20`. `getcpuid` reads the node number and the slice
  with interrupts off and looks the pair up. The kernel compares the chip revision with 5 and 6 in `per_hub_init` (the string
  "hub chip of version 2.3 or better" is nearby; the revision-to-version mapping is the public header's, inferred).
- **Timer.** `hub_rtc_init`: store 1 to the real-time enables (`0x140`, `0x148`) and 0 to the profile enables (`0x150`, `0x158`).
  `set_timer_intr(cpu, when)`: if `when` is later than `0x30100`, store it to the compare register of the target slice
  (`0x108` or `0x110`) through the node alias, `sync`, read the counter again, and poke the processor if the time has passed.
  `acktmoclock` stores 0 to `0x120` or `0x128`. Profiling: `startkgclock` stores 1 to `0x150` or `0x158` and `counter + 1250` to
  `0x118`; `ackkgclock` stores 0 to `0x130` or `0x138`.
- **Error initialisation.** `hub_error_init`: clear (`hub_error_clear`), write the masks, read the error stack addresses
  (`0x418`, `0x420`) and size (`0x428`), connect the PI error interrupt (cause level 6), then `hubii_eint_init` and
  `hubni_eint_init`; if the cause connect fails it prints "cause_intr_connect failed" and still continues.
- **Error clear** (`hub_error_clear`, read in full): store `0xffffff` to PI pending `0x400` (bits 23:0; bit 24 is cleared in MD)
  and to II error clear `0x4001f8`, read the MD clear aliases `0x58`, `0x68`, `0x78`, `0x88` and the NI clear alias `0x608088`,
  and clear bit 28 (the sent flag, mask `0x10000000`) of `0x400138`.
- **Router access.** `vector_write_node` stores the vector data (`0x600210`), the vector (`0x600208`), writes the age
  register, stores the parameters (`0x600200`), then polls status `0x600300` bit 63 with 10 microsecond delays up to a count and
  tests bit 62. It repeats up to eight times.
- **Junk bus.** The PROM stores each progress code to `0x220050` or, when the flash word at physical `0x10000090` is nonzero, to `0x220080` (register table above). The I2C master is a PCF8584-style
  bus controller, not a bit-banged pair: `0x220000` is its data register (S0) and `0x220008` its control and status register (S1)
  (`i2c_init` at 0xc00000000009ab1c and `i2c_master_xmit` at 0xc00000000009ae74, read in full; established, and the IRIX 6.5.7 driver header names the PCF8584 attached to the Hub). Init writes 0x80 to S1, 0x7f to the own-address register, 0xa0 to S1 and 0x1c to the clock
  register, then 0x80 to S1, reads the own address back and requires 0x7f, and finally writes the slot number plus 8 to S0 and 0xc0 to S1. A transfer
  writes 0xc5 (start) and 0xc2 (stop) to S1 and tests S1 bit 7 (pending), bit 3 (last received bit) and mask 0x16 (bus error, arbitration lost, addressed as slave);
  `i2c_arb` waits for S1 bit 0 (bus not busy).

## When a configuration write takes effect, and what changes an address after boot

Asked as: do node-number, cached-alias size (`PI_CALIAS_SIZE`), region-present (`PI_REGION_PRESENT`) and memory-configuration
(`MD_MEMORY_CONFIG`) writes apply to accesses already in flight, and does the chip or the PROM serialise the change?

- **The chip is silent (unknown).** No Hub document held gives a latency, ordering or in-flight rule for these registers; the
  only chip statements are the public header's one-line register comments, none about timing. A Hub specification, or a
  read-after-write test on a physical node, would settle it.
- **The PROM serialises a node-number change (established for the sequence).** Every processor of the node rendezvouses, switches to
  an uncached mapping of node-number-zero RAM and flushes and invalidates its caches; one processor then writes
  `NI_STATUS_REV_ID` three times (old value, old value, new value), each store between `sync` instructions and followed by a
  20-count delay, with a 4240-count delay either side and a barrier after, before pointers that embed the number are rebuilt and
  the directory is reinitialised. Why each step is needed is inferred.
- **IRIX never changes a node number (established).** It reads it and checks the PROM-assigned number against its own table. It
  writes `PI_REGION_PRESENT` (bit 0 forced on) and `PI_CALIAS_SIZE` (code 2) once per node from `mlreset` on the boot
  processor with plain doubleword stores, no `sync`, no read-back and no polling. That nothing is in flight to the affected
  windows then is inferred from the routine's position in boot.
- **After `mlreset` nothing stores to the node number, region-present, cached-alias size, or the memory configuration's bank sizes and directory format (established for every store site the census resolves).** Two routines rewrite the memory controller's timing fields at run time, only when a program maps the PROM space ([runtime-address-decode-changes.md](runtime-address-decode-changes.md)). IRIX changes otherwise only
  the I/O block's big-window entries and widget masks (each PIO map), per-page directory state, and the protection of the first two
  pages of each node. Partitioning calls are stubs, there is no memory hot-plug, and the one bank-disable routine records a PROM
  environment variable for the next boot, so nothing changes an address's meaning at run time.

Evidence, store sites in the 6.5.22 and 6.5.30 kernels, and the register-by-register tables:
[config-write-timing.md](config-write-timing.md) and [runtime-address-decode-changes.md](runtime-address-decode-changes.md).

## Reset expectations

Established: `hub_error_init` and `hubii_eint_init` re-arm the error system from scratch (they do not read a register to compare
it with a reset value). No held code reads a register before writing it except to read-modify-write, so no firmware read exposes a reset value.

**What the vendor table states.** IRIX 6.5.7 carries a machine-readable description of the Hub registers
(the PROM library's Hub register table). Each field line has an access letter and a value column. The compiler
(the table compiler, in the PROM library) sets the field's "set upon reset" flag unless the value is `-`, and stores the value as the field's
"system reset initial value" (`hwreg_field_s` in the register-table library's header). A register's reset is the OR of its flagged fields, each
shifted to its low bit (`hwreg_reset_default`). The compiled form is in the crash-analysis tool's register library (497 field records: 379 flagged,
118 not), and the same table is in the IP27 PROM 6.156 image at the offsets `registers.toml` names. So the table states reset values, not
values some code writes. For example `II_IOWA`, `II_IIWA`, `II_ILLR`, `II_IIDSR` and `II_WSTAT` flag every field with 0, `II_WCR` gives `0x4001`,
`II_ILCSR` `0x3fc03ff000a`, `II_ILAPR` all ones and `PI_REGION_PRESENT` all ones.

**Ratings.** In the `registers.toml` and `registers-extra.toml` files of this unit and of [hub_pi](../hub_pi/README.md) and [hub_ni](../hub_ni/README.md) (`PI_CALIAS_SIZE`, `PI_RT_LOCAL_CTRL` and `NI_STATUS_REV_ID` live there) those resets are graded established in the retools sense: the source states the
value. As a prose rating they are **established**: a vendor software table (and a firmware copy of it), never a hardware read. The table
has transcription slips (see the reply-level register offset conflict under Revision differences), so each value wants a second source before a model
treats it as a measurement. Decoding the compiled table reproduces every reset recorded in the two files (checked against the 6.5.7 table, no
mismatch). A register with no flagged field, or a field the table marks `-`, states no reset and stays unknown: the NI vector and table
registers, the I2C and MD error-clear registers and other reserved or self-test fields. Five registers whose table value is a flagged 0, or for `IIO_ILAPO` the pass-phrase constant that `PI_PROT_OVERRD` (the IRIX register table spells it `PI_PROT_OVRRD`) also carries, are
recorded in the toml files: `IIO_IBDA_1`, `MD_UREG0_0`, `MD_UREG0_1`, `PI_NMI_A` and `IIO_ILAPO`. `PI_NMI_A` is write-only with its value ignored and `IIO_ILAPO` is
write-special, so neither value is something a read returns. Six more (`IIO_IECLR`, `IIO_IGFX_0`, `IIO_IGFX_1`, `IIO_IMEM`, `IIO_IPCR`,
`IIO_IPPR`) show a flagged 0 only because their table entries point at a placeholder record whose own note says the definition is not
available (a 64-bit hardwired-zero field named as not done yet). In the compiled table `IIO_IMEM` points at the same placeholder, and the
field list written under it in the source is dropped. That 0 is not a stated reset, so these six stay unknown.

**Registers whose reset is not obvious (vendor table, established).**

| Register | Table reset | Note |
|---|---|---|
| `PI_CALIAS_SIZE` | `0xf` | the largest cached alias (64 MiB). The PROM and then `mlreset` overwrite it early, so IRIX only ever reads a value software wrote |
| `PI_RT_LOCAL_CTRL` | bit 16 = 1, bits 15:8 and 0 = 0 | the table's value for the divisor field (7:1) is `0x100`, which does not fit seven bits, so bits 7:1 are unknown; the PROM's first store sets bit 16 alone |
| `NI_STATUS_REV_ID` | `0x20020` | fine region size (bit 17), chip revision code 2, node 0, more-memory mode, bits 30:28 clear. Bits 30:28 are read-only link state the hardware reports, so a reset of 0 there is not a held state; the revision code is the part's own (see [Revision differences](#revision-differences)). The table's value is what the vendor table states; a Hub with no peer is inferred to read bit 28 set after reset (`0x10020020`, see the `NI_STATUS_REV_ID` row above), because hardware reports link state there |

Unknown: what any register reads after a hardware reset; settled by a Hub specification, or a read of the unwritten registers on a node
controller before the PROM runs.

## Error reporting for a refused or timed-out uncached write (and read)

Graded answers to the write-error questions, from the shipped kernel and PROM only. The sections above hold the evidence.

1. **What sets each error bit.** *Established as text, not as stimulus.* The shipped decode names the conditions. A write that
   the interconnect answers with an error sets the write-buffer bit "write response block, write error" (`0x40` B / `0x80` A);
   a write that gets no answer within the CRB time-out sets "write response block, timeout error" (`0x10` B / `0x20` A);
   a failure to write the error record to memory sets "write or timeout error during spool" (`0x40000` B / `0x80000` A, fatal in
   the kernel). A failed uncached **load** sets "received uncorrectable error during an uncached load" (`0x100000` B /
   `0x200000` A). Which transaction raises which response (a partial store, a store to a protected region, a store to a
   non-existent node, a router drop) is **unknown**: the decode says what the bit is called, no held code causes one. A Hub specification, or a capture of each fault on hardware, would settle it.
2. **What is latched on a failed or timed-out write.** *Established.* The first error is held in status 0 and status 1 for the
   processor that issued it: valid (bit 63) and overrun (bit 62) flags, the target physical address (bits 61:25, shifted right by 3),
   the message command, supplemental and request number, the error type (write buffer: 0 write error, 1 uncached partial write
   error, 3 timeout), the CRB timeout counter, the write buffer number, the CRB status and the message source; the hardware also
   appends the error to the memory error stack. A second error while the first is held sets overrun (inferred from the name; the
   keep-first rule is inferred from the clear sequence: status is released by a store to `0x448`/`0x468`). For a failed **read** the
   same registers hold a read-buffer type (read access error, uncached partial read error, directory error, timeout error), and the
   CPU additionally takes a bus-error exception: `handle_uncac_buserr` first looks the faulting address up in the spool
   (`get_matching_spool_addr`), and only when none matches tests and clears the uncached-load pending bit.
3. **Which interrupt vectors fire.** *Established for the processor side.* PI errors: the processor-level-6 error interrupt, gated by
   `0x408` (CPU A) and `0x410` (CPU B); misc bits clear after service, fatal bits panic; the uncached-load bits are masked
   out, so a failed read arrives only as the bus error. NI errors: levels 126 (local) and 103 and 104 (per slice remote). II errors:
   a run-time level programmed into `0x400138`. *Inferred*: that a failed write to a **widget** raises the II error rather
   than the PI one (the "Hub nasid %d got a PIO Write error from widget %d" message is in the II path; the PI write-buffer bits are for
   writes the PI itself sees fail). *Established for the dispatcher* (see "Interrupts to the processor"): cause level 6 is the Cause IP6 bit; the II error level is 64 (inferred).
4. **A refused write to a Hub register itself.** *Established for the reporting, unknown for the trigger.* `hub_ioerror_local`
   (read in full) tests one bit of PI register `0` of the target node, selected by the accessor's node number, through the node
   alias and, whichever way that goes, calls `kl_panic` with "Hub Register Access Permission error" or "Hub Register Access
   error", naming the register address, node and processor. What the bit means (IRIX source, established; the shipped build is established): `PI_CPU_PROTECT` has one bit per source node, a set bit lets that node's processors and I/O reach this Hub's registers, and the reporter calls only a clear bit a refusal. Partition setup stores the partition's region mask there on every node, so a refused register store is one from a node outside the partition. Which MD and II protection registers refuse what, and what a refused store latches, is unknown.
5. **What a failed write does to the CPU.** *Unknown from these files.* Whether the kernel's write-timeout case raises a bus-error
   exception or only the error interrupt (an R10000-family CPU posts the store) is not shown by the Hub code.

## Routines of the IP27 kernel that touch the node controller

Each entry below is one routine of `IP27/unix` (the linked IRIX 6.5.30 IP27 kernel), read in full from its disassembly. Addresses are
the symbol values; `local alias` and `node alias` are the two address forms defined under Addresses. Register names are the public
header names used in the tables above.

### Clock, timer and processor identity

- `ackkgclock` (`IP27/unix` `0xc000000000048588`, 56 bytes) acknowledges the profiling interrupt of the processor it
  runs on. It reads the halfword at absolute address `0xffffffffffffc420` (the processor number), indexes a table of
  16-byte entries with it, follows the pointer at entry +8 and tests the byte at +1312 of that record. A zero byte
  makes it store a zero doubleword to address 0x9200000001000130 (`PI_PROF_PEND_A`, local alias); any other value
  makes it store the zero to address 0x9200000001000138 (`PI_PROF_PEND_B`). Established for the stores; inferred that
  the byte is the processor's slice number.
- `acktmoclock` (`IP27/unix` `0xc000000000048550`, 56 bytes) is the same code path for the real-time (timeout)
  interrupt: the byte at +1312 of the processor record chooses between storing zero to address 0x9200000001000120
  (`PI_RT_PEND_A`, byte zero) and address 0x9200000001000128 (`PI_RT_PEND_B`). Established for the stores; inferred
  that the byte is the slice number.
- `startkgclock` (`IP27/unix` `0xc0000000000485c0`, 280 bytes, 32-byte frame) turns on the profiling clock for the
  calling processor under the lock at gp+2608. It takes that lock with `mutex_spinlock_spl` (second argument
  `splprof`), and on its first use calls `setkgvector` with the address of `prof_intr` and sets the word at gp-32360.
  If the word at address 0xffffffffffffc534 already holds 1250 it releases the lock with `mutex_spinunlock` and
  returns; otherwise it stores 1250 there, adds 1 to the word at +18736 of the record pointed to by the doubleword at
  address 0xffffffffffffc400, and stores 1 to address 0x9200000001000150 (`PI_PROF_EN_A`) when the byte at +1312 of
  the processor record is zero or to address 0x9200000001000158 (`PI_PROF_EN_B`) otherwise. When the word at +18736
  became 1, or when `cnodetocpu` of the halfword at address 0xffffffffffffc422 equals the processor number, it stores
  `PI_RT_COUNT + 1250` at +18728 of that record and again to address 0x9200000001000118 (`PI_PROFILE_COMPARE`). It
  ends by incrementing the word at gp-32356 and unlocking. Established.
- `slowkgclock` (`IP27/unix` `0xc0000000000486d8`, 216 bytes, 16-byte frame) is the opposite of
  `startkgclock`. The first call runs `spinlock_init` on the lock at gp+2608 with the name string "kgclock" and sets
  the word at gp-32352. It then takes the lock with `mutex_spinlock_spl`; when the halfword at gp-26608 equals the
  processor number and the word at gp-32416 is nonzero it unlocks and returns without touching the hardware. Otherwise
  it stores zero to `PI_PROF_EN_A` (address 0x9200000001000150, slice byte zero) or `PI_PROF_EN_B` (address
  0x9200000001000158), decrements the counters at gp-32356 and at +18736 of the current record when the word at
  gp-32360 is set, clears the word at address 0xffffffffffffc534, unlocks with `mutex_spinunlock` and calls
  `ackkgclock`. Established.
- `set_timer_intr` (`IP27/unix` `0xc000000000046648`, 248 bytes) arms the real-time compare of the processor numbered
  in its first argument for the absolute counter value in its second. When that value is zero or not later than
  `PI_RT_COUNT` (address 0x9200000001030100) it stores nothing, calls `timepoke` directly if the target is the calling
  processor and otherwise `cpuaction(cpu, timepoke, 1)`, and returns 0. Otherwise it adds the target's node number
  (the halfword at +1060 of its processor record) shifted left 32 to address 0x9200000001800000 and stores the value
  at +264 (`PI_RT_COMPARE_A`, slice byte zero) or +272 (`PI_RT_COMPARE_B`), runs `sync`, and reads the counter again.
  Calling itself, it runs `timepoke` and returns 0 when the counter has reached the value; for another processor it
  does so when the value is within 2 ticks of the counter. In every other case it returns 1. Established.
- `hub_rtc_init` (`IP27/unix` `0xc0000000000484f8`, 88 bytes) initialises the real-time and profile interrupt enables
  of one node, and only when its argument equals the result of `get_compact_nodeid`. It looks the node number up in
  the halfword table at `0xc0000000014d4e80`, adds it shifted left 32 to address 0x9200000001800000 and stores 1 at
  +320 (`PI_RT_EN_A`) and +328 (`PI_RT_EN_B`) and 0 at +336 (`PI_PROF_EN_A`) and +344
  (`PI_PROF_EN_B`). Established.
- `us_delay` (`IP27/unix` `0xc000000000047c0c`, 164 bytes) busy-waits for the number of microseconds in its first
  argument (taken as an unsigned 32-bit value). It multiplies by 1,250,000 (`0x1312d0`), divides by
  1,000,000 (`0xf4240`) and spins reading
  `PI_RT_COUNT` (address 0x9200000001030100) until the count is no longer below the start value plus that quotient.
  The constants give 1.25 counter ticks per microsecond, which matches the 1250-tick profile period of `startkgclock`
  being one millisecond (the rate is established, see [real-time-counter.md](real-time-counter.md#counter-and-rate)). Established for the loop, which reads the counter five times per pass of its
  unrolled body.
- `get_realtime_ticks` (`IP27/unix` `0xc0000000000479a8`, 40 bytes) returns the signed quotient of
  `PI_RT_COUNT` minus the doubleword at address 0xc0000000014d2b40 (gp+2512) divided by the doubleword at address
  0xc0000000014d2b90 (gp+2592), truncated to its low 32 bits. The divisor is checked with a trap on zero. Established;
  inferred that gp+2512 is the count at boot and gp+2592 the ticks per output unit, because `init_timebase` writes the
  neighbouring words.
- `rtc_read` (`IP27/unix` `0xc0000000000465dc`, 12 bytes) returns the doubleword at address 0x9200000001030100
  (`PI_RT_COUNT`, local alias) and nothing else. Established.
- `init_timebase` (`IP27/unix` `0xc000000000045c68`, 216 bytes) starts the kernel's time base. It calls `rtodc` to
  read the time-of-day chip and stores the value at gp+6264 and through the pointer at gp-19488, stores `PI_RT_COUNT`
  at gp+2528, clears the words at gp+2524 and gp+2520 and the doublewords at gp+2552, gp+2544 and +8 of that pointer,
  then spins until the counter has advanced by 2,500,000 (`0x2625a0`, two seconds at the tick rate derived under
  `us_delay`). It calls `rtodc` again and, if the value is unchanged, calls `cmn_err` with level 4 and the message
  "System time-of-day chip is not advancing." followed by "CHECK AND RESET THE DATE!". Established; the two-second
  figure follows from the established tick rate.
- `get_nasid` (`IP27/unix` `0xc00000000001d664`, 28 bytes) returns bits 16:8 of the doubleword at address
  0x9200000001600000 (`NI_STATUS_REV_ID`, local alias): shift right 8, mask `0x1ff`, then sign-extend the low
  halfword. Established; the field is the node number because `getcpuid` and `get_hub_chiprev`'s callers use it as
  one.
- `get_slice` (`IP27/unix` `0xc00000000001d680`, 16 bytes) returns the low 32 bits of the doubleword at address
  0x9200000001000020 (`PI_CPU_NUM`, local alias). Established.
- `getcpuid` (`IP27/unix` `0xc000000000027178`, 116 bytes, 32-byte frame) raises the interrupt level with the routine
  at `0xc00000000003b30c` (the entry shared by `splhi` and the other `spl` names), calls `get_nasid`, reads
  `PI_CPU_NUM`, passes both to `nasid_slice_to_cpuinfo`, restores the level with `splx` and returns the halfword at
  +30 of the record found. When no record is found it calls `assfail` with the text "klcpu" and line number 1333.
  Established.
- `get_hub_chiprev` (`IP27/unix` `0xc00000000001d6a4`, 28 bytes) returns bits 7:4 of
  `NI_STATUS_REV_ID` read through the node alias: it adds its first argument (a node number) shifted left 32 to
  address 0x9200000001e00000, loads the doubleword there, shifts right 4 and masks 15. Established.
### Widget, slot and device lookups

- `hub_widget_id` (`IP27/unix` `0xc00000000001d64c`, 24 bytes) returns the low four bits of the doubleword at offset
  32 from address 0x9200000001c00000 plus its first argument (a node number) shifted left 32, which is `IIO_WCR`
  (`0x400020`) through the node alias. Established.
- `hub_check_is_widget0` (`IP27/unix` `0xc00000000003c1cc`, 124 bytes) tells whether an uncached address belongs to
  the node controller's own widget. It takes bits 39:32 of its first argument as the node number, forms
  `N = node << 32`, and returns 1 when the address lies in `[N + 0x9200000000000000, N + 0x9200000001000000)` or in
  `[N + 0x92000000e0000000, N + 0x9200000100000000)` and 0 otherwise. Established for the two ranges; inferred that
  they are widget 0's I/O windows, because the first ends where the register file at address 0x9200000001000000
  begins.
- `is_widget_pio_enabled` (`IP27/unix` `0xc000000000027be8`, 104 bytes) tells whether programmed I/O to a widget is
  allowed. Its argument is a device record: the halfword at +12 is a compact node number (-1 returns 0), looked up in
  the halfword table at `0xc0000000014d4e80` (-1 returns 0); the byte at +7 is the widget number. It reads the
  doubleword at offset 272 from address 0x9200000001c00000 plus the node number shifted left 32 (`IIO_IOWA`,
  `0x400110`, node alias) and returns 1 when the bit with the widget's number is set. Established.
- `hubdev_cnodeid_get` (`IP27/unix` `0xc00000000004c20c`, 48 bytes) calls `hwgraph_info_get_LBL` with its argument and
  the label string at `0xc00000000140fa18`, then returns the halfword at +8 of the record the call stored.
  Established.
- `hubdev_prombase_get` (`IP27/unix` `0xc00000000004c1d0`, 60 bytes) makes the same
  `hwgraph_info_get_LBL` call as `hubdev_cnodeid_get` and returns the halfword at +10 of the record shifted left 32
  and added to address 0x9000000030000000. Established; inferred that the halfword is the node number and the sum the
  node's PROM window.
- `hub_slot_to_crossbow` (`IP27/unix` `0xc00000000003cbc0`, 36 bytes) maps a slot byte to a crossbow number: the
  branch at address 0xc00000000003cbd0 returns 0 when the high nibble (mask `0xf0`) equals 80 (`0x50`), otherwise it
  returns `(slot - 1) & 1`. Established.
- `hub_slot_get` (`IP27/unix` `0xc00000000003cee0`, 36 bytes) calls `get_my_slotid` and returns the low four bits of
  the result. Established.
- `hub_xtalk_link_up` (`IP27/unix` `0xc000000000042fa0`, 40 bytes) returns 1 when bit 13 (`0x2000`) of the doubleword
  at offset 296 from address 0x9200000001c00000 plus its first argument (a node number) shifted left 32 is set, which
  is `IIO_ILCSR` (`0x400128`) through the node alias, and 0 otherwise. Established.
### Small wrappers and one-register routines

- `ni_reset_port` (`IP27/unix` `0xc00000000001d760`, 16 bytes) stores 129 (`0x81`) as a doubleword to address
  0x9200000001600008 (`NI_PORT_RESET`, local alias). Established.
- `md_perf_stop_count` (`IP27/unix` `0xc00000000005b9d8`, 24 bytes) stores a zero doubleword to address
  0x9200000001a10000 plus the node number shifted left 32, which is `MD_PERF_SEL` (`0x210000`) through the node alias;
  the node number is the halfword at +26 of its argument. Established.
- `sn0_skip_dump` (`IP27/unix` `0xc00000000003590c`, 24 bytes) calls `dumptlb` with the processor number from address
  0xffffffffffffc420 and then branches to itself, so it never returns. Established.
- `intr_block_bit` (`IP27/unix` `0xc0000000000389a0`, 28 bytes) calls `do_intr_block_bit` with its two arguments and a
  third argument of 1, which selects blocking, and returns. Established; inferred that 1 means block, from the partner
  routine passing 0.
- `intr_unblock_bit` (`IP27/unix` `0xc0000000000389bc`, 28 bytes) calls `do_intr_block_bit` with its two arguments and
  a third argument of 0 and returns, the unblocking counterpart of `intr_block_bit`. Established.
- `hub_intr_alloc` (`IP27/unix` `0xc00000000003bfbc`, 28 bytes) calls the symbol-less routine at `0xc00000000003bd0c`
  with a fourth argument of 0 and returns its result. The listing labels that address `hub_dmalist_drain`+0x64, which
  is a neighbouring symbol with no claim to it. Established.
- `hub_intr_alloc_nothd` (`IP27/unix` `0xc00000000003bfd8`, 28 bytes) calls the symbol-less routine at address
  0xc00000000003bd0c, as `hub_intr_alloc` does, with the fourth argument 1 instead of 0, and returns its result.
  Established.
- `hub_intr_cpu_get` (`IP27/unix` `0xc00000000003c158`, 28 bytes) takes the halfword at +36 of its argument as a
  processor number, finds that processor's record through the 16-byte table at `0xc0000000014d5020` (pointer at entry
  +8) and returns the word at +0x734 (1844) of it. Established.
- `hub_provider_shutdown` (`IP27/unix` `0xc00000000003c1b0`, 28 bytes) calls `xtalk_provider_unregister` and returns
  its result. Established.
- `early_counter_intr` (`IP27/unix` `0xc000000000047bb4`, 28 bytes) calls `resetcounter` with the argument formed by
  `lui 0xf000` and returns its result. Established.
- `router_reg_read` (`IP27/unix` `0xc00000000001b344`, 48 bytes) calls `hub_vector_read` with the halfword at +2, the
  doubleword at +24 and the word at +32 of its first argument (a router record) followed by its own second and third
  arguments. Established.
- `router_reg_write` (`IP27/unix` `0xc00000000001b374`, 48 bytes) makes the same call as `router_reg_read` but to
  `hub_vector_write`, with the halfword at +2, the doubleword at +24 and the word at +32 of the router record and its
  own second and third arguments. Established.
- `hubni_eint_handler` (`IP27/unix` `0xc000000000033324`, 36 bytes) calls `hubni_error_handler` with the string "NI
  interrupt" and 1. Established.
- `hubni_rmteint_handler` (`IP27/unix` `0xc000000000033348`, 36 bytes) calls `hubni_error_handler` with the string
  "Remote NI interrupt" and 0 where `hubni_eint_handler` passes 1. Established.
- `bte_avail` (`IP27/unix` `0xc00000000002c11c`, 12 bytes) returns 1 when the word at address 0xc0000000014cae78
  (gp-29432) is zero and 0 otherwise. Established; inferred that the word is a software flag, since no register is
  touched.
- `bte_disable` (`IP27/unix` `0xc00000000002d9d8`, 12 bytes) stores 1 to the word at address 0xc0000000014cae78
  (gp-29432) that `bte_avail` tests, which makes `bte_avail` return 0 from then on. Established.
- `callout_time_to_hz` (`IP27/unix` `0xc000000000046bf0`, 48 bytes) converts an absolute counter value to a tick
  count: the unsigned quotient of (argument minus `PI_RT_COUNT`) and the doubleword at address 0xc0000000014d2b90
  (gp+2592), truncated to 32 bits and raised to 1 when it is below 1. Established.
- `clear_hub_pi_error` (`IP27/unix` `0xc00000000002f634`, 88 bytes) walks two 8-byte slots of the error record in its
  argument. For each slot whose doubleword at +0x28 is nonzero it subtracts the doubleword at +0x18 from
  `PI_RT_COUNT`; when the difference exceeds
  90,000,000 (`0x55d4a80`) it stores zero doublewords at +0x38 and +0x28. Established; inferred that +0x18 holds the
  time of the last error and the threshold is 72 seconds at the tick rate under `us_delay`.

## Against the public headers (reported after the reading above)

No Hub specification is held, so there is no specification comparison. The Linux SN0 headers (`hubpi.h`, `hubmd.h`, `hubio.h`,
`hubni.h`, `addrs.h`) were compared with every row.

Agreements:
- 121 of the 132 census offsets equal an offset the headers define outright (the other 11: five with no header name (`0x2000c8`,
  `0x2000d0`, `0x2000d8`, `0x2000e0`, `0x4002c8`; the register table above records what the code does with each), and six that the headers reach through an index macro, the two translation entries `0x400160` and `0x400190` (`IIO_ITTE` in Linux `asm/sn/io.h`) and the four CRB words `0x400408`, `0x400410`, `0x400418`,
  `0x400428`). The census found them from code, not from the headers.
- Every PI error-interrupt bit position the shipped text prints, except the two noted below, equals the Linux `PI_ERR_*` mask; the
  status 0 field layout (type 2:0, request 5:3, supplemental 16:6, command 24:17, address 61:25, overrun 62, valid 63) and the status
  1 layout (spool 20:0, timeout 28:21, invalidate 38:29, number 41:39, flag 42, CRB status 52:43, source 63:53) equal Linux
  `PI_ERR_ST0_*` and `PI_ERR_ST1_*` exactly. The write error types (0 write error, 1 partial write error, 3 timeout) equal Linux
  `PI_ERR_WR_*`; the read types equal `PI_ERR_RD_*` plus the shipped "0 read access error".
- The memory error valid bits (62 correctable, 63 uncorrectable), the stack-entry write-buffer flag (bit 12) and address (63:31,
  shift 7), the I/O widget status error bit 32 (`IIO_WSTAT_ECRAZY`), the interrupt-destination enable bit 24 and node field starting
  at bit 8 (`IIO_IIDSR_ENB`, `_NODE`), and the whole network port error layout (`NPE_*`: counts in 7:0, 15:8, 23:16, tail timeouts
  27:24, credit timeouts 31:28, FIFO overflow 33, wrong destination 34, bad message 35, internal error 36, link reset 37) agree.
- Every Linux citation on the Hub pages is to tag v7.2-rc7, whose SN0 headers are identical to the pinned `references/code/linux` tree.
  The register content of the five headers is the same at v4.0, v6.12 and v7.2-rc7 (diffed). The only differences are `__ASSEMBLY__`
  against `__ASSEMBLER__`, a corrected comment spelling, `get_nasid` and its assembler macro added to `hub.h`, `get_region_shift` added
  to `hubni.h` and `BRIDGE_REG_PTR` dropped from `addrs.h`. The headers also carry `IIO_LLP_CSR_*` and `IIO_PROTECT_OVRRD_KEY` in `hubio.h`.
- About 200 fields of the register maps (`devices/hub`, `hub_pi`, `hub_md`, `hub_ni`, `hub_windows`) agree with the headers' structures,
  masks and shifts: I/O (widget status and control, access words, link control and
  log, interrupt destination, graphics node, IMEM, error clear, BTE status, control and interrupt, CRB management and control, FIFO
  depth, PRB and PIO read table arrays), processor (all 25 error-pending bits, status 0 and 1, real-time control, SysAD check enables,
  cache alias), memory (configuration banks and timing, refresh, queue size, one-wire control, slot status, DIMM init, directory, memory
  and protocol error latches) and network (status, port and vector parameters and status, port error, age).
- The 16 `rsvd` and `cor` masks are recomputed from the structure members: `rsvd` on `iio_scratch_reg0/1`, `iio_wstat`, `iio_wcr`,
  `iio_iowa`, `iio_iiwa`, `iio_ilcsr`, `iio_illr`, `iio_ifdr`, `ni_port_error`, `ni_port_error_clear`; `cor` on the four
  `pi_err_status*_rclr` registers and `ni_vector_clear`. Each `cor` mask rests on a header comment, so all five are established.
  `iio_ilcsr` keeps bits 7:6 as a field, and `iio_wstat` leaves bit 0 out because its structure sums to 63 bits.
- The enums `iio_lnk_stat`, `iio_prb_mode`, `md_bank_size`, `pi_calias_size` and the five network enums equal the header values.
  The composite defaults (`0x1e7fbc3fffffff`, `0x18b100000`, `0x3212`, `0x1bf0`, `0x7f0`) recompute from the header's shifts.
- The headers state no access types or reset values; those come from the PROM table or are inferred.

Conflicts and gaps:
- **SysCmd parity pair.** The shipped text labels bits 14 and 15 "SysCmd parity error during address cycle" and 16 and 17 "during data
  cycle"; Linux names `0x4000`, `0x8000` `SYSCMD_DATA` and `0x10000`, `0x20000` `SYSCMD_ADDR`. Same bit positions, opposite
  address and data labels. Both classify as fatal in the kernel, so no code depends on it.
- **Bit 23.** The shipped text says "CPU B SysState tag error" for both 22 and 23; Linux and the pair structure make bit 23 CPU A.
- **Interrupt destination fields.** `hubii_eint_init` keeps seven bits of level (`& 0x7f`) and nine of node number (`& 0x1ff`, shifted
  by 8); `IIO_IIDSR_LVL_MASK` is six bits and `IIO_IIDSR_NODE_MASK` eight (`0xff00`). `get_nasid` also masks nine bits. The header's
  widths fit its M-mode node numbering; the IRIX code is written for the wider field. No conflict for values below 64 and 256.
- **Write error type 2 and the stack record's type width.** Linux's bus-error handler (`arch/mips/sgi-ip27/ip27-berr.c`,
  tag v7.2-rc7) labels write types 0 "WERR", 1 "Uncached Partial Write", 2 "PWERR" and 3 "Write
  Timeout". The header's `PI_ERR_WR_*` define 0, 1 and 3 only, with `PWERR` as 1, and the shipped table prints 2 as UNKNOWN,
  so the index-2 label is probably a slip in Linux's table, but no source says so (established that the table says it; type 2 on
  a write stays unknown). Linux's `PI_ERR_STK_TYPE_MASK` is `0x3` (bits 1:0) where the shipped printer reads the stack entry's
  type as bits 2:0; every other stack field position agrees. All Hub types defined in the header fit two bits, so no code
  depends on the difference. See [questions/hub-write-error-type-2.md](../../questions/hub-write-error-type-2.md).
- **Directory error bits 61 and 63.** See the MD section: the shipped labels disagree with the single-bit-error handler and with
  Linux.
- **Registers recorded as read, clear on read.** `pi_err_status1_a_rclr` and `_b_rclr` carry `cor`. The held code only stores zero to
  `0x448` and `0x468`, so whether a store clears them is not shown (unknown).
- **`iio_wstat.pending` position.** The field is bits 4:1 and the structure's 63 bits put it by counting down from the top (inferred). The
  Bedrock II layout starts at bit 0 and is a different register shape, so the two do not share a layout.
- **`IIO_IIDSR` and retry-counter widths.** The node and level widths and the transmit-retry counter width are disputed inside the header
  (structure against macro). `registers.toml` records both and grades the structure reading inferred. A Hub specification or a read of the
  field on hardware would settle them.
- Linux defines 105 registers the census does not reach. By block: PI 39, MD 33, II 21, NI 12. The
  ones the code surely reaches by computed index and the scan records only at their base: the `IIO_IOPRB_8` to `_F` entries and
  the CRB entries.


Public-header names with no census row, by block (not graded here, except `PI_PROT_OVERRD`, `PI_IO_PROTECT`, `PI_GFX_INT_CNTR_A`, `PI_GFX_INT_CNTR_B` and `IIO_WID`, which have rows in the subsection above: untouched or reached by a computed index): PI: PI_PROT_OVERRD 0x8, PI_IO_PROTECT 0x10, PI_REPLY_LEVEL 0x60, PI_NMI_B 0x78, PI_SOFTRESET 0x80, PI_CC_PEND_SET_A 0xc8, PI_CC_PEND_SET_B 0xd0, PI_CC_PEND_CLR_A 0xd8, PI_CC_PEND_CLR_B 0xe0, PI_CC_MASK 0xe8, PI_RT_FILTER_CTRL 0x168, PI_BIST_WRITE_DATA 0x200, PI_BIST_READ_DATA 0x208, PI_BIST_COUNT_TARG 0x210, PI_BIST_READY 0x218, PI_BIST_SHIFT_LOAD 0x220, PI_BIST_SHIFT_UNLOAD 0x228, PI_BIST_ENTER_RUN 0x230, PI_GFX_PAGE_A 0x300, PI_GFX_CREDIT_CNTR_A 0x308, PI_GFX_BIAS_A 0x310, PI_GFX_INT_CNTR_A 0x318, PI_GFX_PAGE_B 0x328, PI_GFX_CREDIT_CNTR_B 0x330, PI_GFX_BIAS_B 0x338, PI_GFX_INT_CNTR_B 0x340, PI_ERR_STATUS0_A_RCLR 0x438, PI_ERR_STATUS0_B_RCLR 0x458, PI_SPOOL_CMP_A 0x470, PI_SPOOL_CMP_B 0x478, PI_CRB_TIMEOUT_A 0x480, PI_CRB_TIMEOUT_B 0x488, PI_SYSAD_ERRCHK_EN 0x490, PI_BAD_CHECK_BIT_A 0x498, PI_BAD_CHECK_BIT_B 0x4a0, PI_NACK_CNT_A 0x4a8, PI_NACK_CNT_B 0x4b0, PI_NACK_CMP 0x4b8, PI_NACK_CNT_EN_MASK 0x100000; MD: MD_IO_PROTECT 0x200000, MD_IO_PROT_OVRRD 0x200008, MD_HSPEC_PROTECT 0x200010, MD_MIG_CANDIDATE 0x200040, MD_MEM_DIMM_INIT 0x200090, MD_DIR_DIMM_INIT 0x200098, MD_PERF_CNT1 0x210018, MD_PERF_CNT2 0x210020, MD_PERF_CNT3 0x210028, MD_PERF_CNT4 0x210030, MD_PERF_CNT5 0x210038, MD_UREG0_2 0x220010, MD_UREG0_3 0x220018, MD_UREG0_4 0x220020, MD_UREG0_5 0x220028, MD_UREG0_6 0x220030, MD_UREG0_7 0x220038, MD_LED1 0x220058, MD_UREG1_1 0x220088, MD_UREG1_2 0x220090, MD_UREG1_3 0x220098, MD_UREG1_4 0x2200a0, MD_UREG1_5 0x2200a8, MD_UREG1_6 0x2200b0, MD_UREG1_7 0x2200b8, MD_UREG1_8 0x2200c0, MD_UREG1_9 0x2200c8, MD_UREG1_10 0x2200d0, MD_UREG1_11 0x2200d8, MD_UREG1_12 0x2200e0, MD_UREG1_13 0x2200e8, MD_UREG1_14 0x2200f0, MD_UREG1_15 0x2200f8; II: IIO_WID 0x400000, IIO_ILAPR 0x400100, IIO_ILAPO 0x400108, IIO_IGFX_1 0x400148, IIO_SCRATCH_REG0 0x400150, IIO_SCRATCH_REG1 0x400158, IIO_IOPRB_8 0x4001a0, IIO_IOPRB_9 0x4001a8, IIO_IOPRB_A 0x4001b0, IIO_IOPRB_B 0x4001b8, IIO_IOPRB_C 0x4001c0, IIO_IOPRB_D 0x4001c8, IIO_IOPRB_E 0x4001d0, IIO_IOPRB_F 0x4001d8, IIO_IXCC 0x4001e0, IIO_IXTT 0x4001f0, IIO_IPCA 0x400300, IIO_IIAP 0x4003a0, IIO_IBNA_0 0x410020, IIO_IBIA_0 0x410028, IIO_IBIA_1 0x420028; NI: NI_RETURN_VECTOR 0x600308, NI_IO_PROTECT 0x600400, NI_IO_PROT_OVRRD 0x600408, NI_AGE_CPU0_PIO 0x600508, NI_AGE_CPU1_PIO 0x600518, NI_AGE_GBR_MEMORY 0x600520, NI_AGE_GBR_PIO 0x600528, NI_AGE_IO_MEMORY 0x600530, NI_AGE_IO_PIO 0x600538, NI_PORT_PARMS 0x608000, NI_BASE_TABLES 0x630000, IIO_IIBUSERR 0x1400208.


## Routines of the IP27 kernel (`IP27/unix`)

One entry per routine, read in full from the linked IRIX 6.5.30 IP27 kernel. Addresses are the kernel's own. Register offsets
use the local alias of the table above (`0x9200000001000000 + offset`).

- `ackkgclock` (`IP27/unix` at 0xc000000000048588,
  56 bytes) acknowledges the profiling-clock interrupt of the calling processor. It indexes the table at
  0xc0000000014d5020 (`pdaindr`) with the halfword at 0xffffffffffffc420 times 16, loads the doubleword at +0x8 of
  that entry and tests the byte at +0x520 of the record it points to. A zero byte stores 0 to `0x9200000001000130`
  (`PI_PROF_PEND_A`); a nonzero byte stores 0 to `0x9200000001000138` (`PI_PROF_PEND_B`). No other register is
  touched. Inferred: the byte at +0x520 is the slice number, because it alone chooses between the two registers.
- `acktmoclock` (`IP27/unix` at 0xc000000000048550,
  56 bytes) is the same body for the real-time interrupt: the same table walk (halfword `0xffffffffffffc420`,
  `pdaindr`, +0x8, byte +0x520), then a store of 0 to `0x9200000001000120` (`PI_RT_PEND_A`) when the byte is zero and
  to `0x9200000001000128` (`PI_RT_PEND_B`) when it is not. The delay slot of the final return holds the store for the
  zero case. Inferred: slice 0 and slice 1, as for the profiling-clock routine.
- `bootstrap` (`IP27/unix` at 0xc000000000043738,
  208 bytes) is the first code the kernel runs. It writes `0x400080` to coprocessor-0 register 12, builds
  `0xa8000000000021d0` and ORs in the node number, which it reads from the doubleword at 0x9200000001600000 (bits
  16:8, the same network-status field that `get_nasid` decodes), and loads a pointer from that address. Two halfwords
  at +0x4 and +0x6 of the record it points to are the arguments of its call to `mapped_kernel_setup_tlb`. It then
  jumps to bootstrap+124 through its linked address `0xc0000000000437b4`, so the rest runs at the mapped kernel
  address. There it sets `gp` to `0xc0000000014d2170`, writes 0 to registers 18 and 19, `0x6000` to 5,
  7 to 6, `63 << 40` to 20, `0xc000` to 21 and 0 to 10, and jumps to
  `cboot` at 0xc000000000044860. Established: the sequence and constants. Inferred: the register meanings (page mask
  16 KiB, wired count 7) from the architecture's register numbers.
- `bte_avail` (`IP27/unix` at 0xc00000000002c11c,
  12 bytes) loads the word `disable_bte` at 0xc0000000014cae78 and returns 1 when it is zero, 0 otherwise
  (`sltiu v0,v0,1` in the delay slot of the return). It touches no register. Established.
- `bte_disable` (`IP27/unix` at 0xc00000000002d9d8,
  12 bytes) stores 1 to the word `disable_bte` at 0xc0000000014cae78 and returns; the store sits in the return's delay
  slot. Established. The copy routines compare this word with `maxcpus`, so the stored value acts as a processor-count
  threshold, and 1 is below every real count.
- `bte_free_interfaces` (`IP27/unix` at 0xc00000000002c68c,
  120 bytes) takes a node record in a0 and an interface number in a1. For interface 0 and then interface 1 it skips
  the one equal to a1; for the other it loads the interface record at `*(a0 + 104) + 21448 + 8 * i` and calls
  `nested_spinunlock` on the lock at +68 of that record. It returns no value. Inferred: it releases what
  `bte_get_all_interfaces` took, because the same table, offset +68 and lock call pair appear there.
- `bte_get_all_interfaces` (`IP27/unix` at 0xc00000000002c704,
  464 bytes) takes an interface record in a0 and the address of a saved interrupt-level word in a1. It takes the lock
  at +0x44 of both interface records (the records at `*(a0 + 104) + 21448 + 8 * i`, i = 0 then 1) with a call to
  `nested_spintrylock`; when a try fails it runs `splx` on the saved level, `us_delay(1)` and
  `splhi`, stores the new level and tries the same lock again. It then walks both interfaces and skips an interface
  that is missing, is the caller's own (the word at +0x54 equals i) or has its bit clear in the byte at a0 + 66. For
  any other it reads the doubleword that `*(*record)` addresses and, while bit 20 (`0x100000`) is set and bit 12
  (`0x1000`) is clear and the doubleword that the pointer at +40 addresses is not `0x1000`, drops to the saved level,
  delays 1 and retakes it, until the counter at 0x9200000001030100 passes the word at +0x70 plus the counter value
  read on entry to that step. It returns 0 with both locks held. Inferred: bits 20 and 12 describe a busy engine,
  because the loop waits on them; their definition is not read here.
- `bte_init_buffers` (`IP27/unix` at 0xc00000000002c044,
  216 bytes) runs for each node below the word `maxnodes` (`0xc0000000014d3e24`) and, for each of two buffers per
  node, calls `kmem_zalloc_node(16384, 2305, node)` and stores the pointer in the table whose base is the pool
  doubleword at 0xc0000000014cd1f0 (slot `2 * node + k`, 8 bytes each). A failed allocation calls `cmn_err` with level
  4 and the text "bte_init_buffers:buffer %d on node %d not allocated". Every slot, failed or not, also gets a zero
  byte at table + 1024 + slot, and each node ends with `spinlock_init` on the word at table + 1152 + 4 * node. After
  the last node it stores a zero byte at 0xc0000000014ca244. Established.
- `bte_lateinit` (`IP27/unix` at 0xc00000000002c128,
  716 bytes) builds the two block-transfer interface records of the calling node, i = 0 and 1, under the node record
  at the doubleword `0xffffffffffffc400`. An existing record at `+21448 + 8 * i` is kept and, when the doubleword at
  0xffffffffffffc718 is empty and i equals the low bit of the halfword at 0xffffffffffffc420, copied there. A missing
  one starts as `kmem_zalloc_node(120, 1, node)` (its pointer also goes to that doubleword under the same parity
  test), then a 1024-byte buffer from `kmem_zalloc_node(1024, 2305, node)`, and the routine at 0xc00000000002bf5c (no
  symbol) is called with the block, the buffer and i. What it returns becomes the record stored at `+21448 + 8 * i`
  and gets the node record at +104; interface 0 gets a 4-byte lock initialised as "bte_recover" at +96 and interface 1
  copies that pointer. Each record then gets a zeroed 16384-byte page and an unzeroed one; both must lie in
  `0xa800000000000000` to `0xa800010000000000` (an `IS_KSEG0(zpage)` assertion in the binary), and their low 40 bits are stored at +8 and +16. A second loop ORs bits 0 and 1 into the
  byte at +66 of both records. Established: the sequence. Inferred: +8 holds the zero page and +16 the poison page,
  from the allocation failure texts ("BTE zero page", "BTE poison transfers").
- `bte_pbcopy` (`IP27/unix` at 0xc00000000002c3f4,
  192 bytes) copies a0 to a1 for a2 bytes. When the word
  `disable_bte_pbcopy` (`0xc0000000014cae74`) is nonzero and `maxcpus` is not below it, or the same holds for
  `disable_bte`, it calls `bcopy` with both addresses ORed with `0xa800000000000000`. Otherwise it calls
  `bte_copy(a0, a1, a2, 16)` and falls back to the same `bcopy` only when that returns nonzero. It returns 0 on every
  path. Established.
- `bte_pbzero` (`IP27/unix` at 0xc00000000002c4b4,
  472 bytes) zeroes a1 bytes at a0. If a1 is 0 it returns 0. A nonzero `disable_bte_pbzero` (`0xc0000000014cae70`) or
  `disable_bte` that `maxcpus` has reached sends it to `bzero` (destination ORed with `0xa800000000000000`); if
  a2 is set it first saves the halfword at +0xf6 of the record at 0xffffffffffffc020, stores 5 there, and puts the
  saved value back after `bzero`. Otherwise it calls `get_hub_chiprev` for the node's Hub revision, picks mode 16
  below revision 5 and 17 from revision 5 up, and issues `bte_copy(0, dest, n, mode)` in pieces of at most 16384
  bytes. A status of 0 from the last piece returns 0, a status other than 1 is returned as it is, and a status of 1
  falls back to the `bzero` path for the whole range. Established.
- `bte_poison_copy` (`IP27/unix` at 0xc00000000002d874,
  84 bytes) calls `bte_copy(a0, a1, a2, 272)` unless a2 is 0, in which case it returns 0. A nonzero status is logged
  through `cmn_err` at level 12 with the text "bte_poison_copy: Returning error status %d" and returned; a zero status
  returns 0. Established: mode 272 is `0x110`, which sets bit 8, the bit `bte_copy` tests at 0x2cdc8 before calling
  `poison_state_clear`.
- `bte_poison_range` (`IP27/unix` at 0xc00000000002d8c8,
  272 bytes) works on the range a0 for a1 bytes and returns 0 when a1 is 0. It compares `maxcpus` with
  `disable_bte_poison_range` (`0xc0000000014cae6c`) and `disable_bte` the way `bte_pbcopy` does. When block transfer
  is disabled it calls `poison_state_alter_range(a0 | 0xa800000000000000, a1, 1)` and returns 0. Otherwise it calls
  `bte_copy(addr, 0, n, 272)` in pieces of at most 16384 bytes and returns 0 after the last. A status of 1 makes it
  call `poison_state_alter_range` on the remaining range with the same third argument and return 0; any other nonzero
  status is returned. Established.
- `bte_wait_for_xfer_completion` (`IP27/unix` at 0xc00000000002d9e4,
  116 bytes) takes an interface record in a0, reads the doubleword at 0x9200000001030100 and the status doubleword
  that `*a0` addresses, and returns at once when its low 16 bits are 0. Otherwise it polls both until the low 16 bits
  clear or the counter passes the first reading plus 500. On timeout with bits left it calls `cmn_err` at level 20
  with "II_IFDR_WAR: BTE running after %d usecs wait. Remaining Length 0x%x", 500 and the remaining count times 128.
  It returns no value. Established; it matches the Hub status layout (bits 15:0 length in cache lines) already
  recorded for the block transfer engines.
- `bte_bpush_war` (`IP27/unix` at 0xc00000000003b1cc,
  292 bytes) takes a node number in a0 and a record pointer in a1 and always returns 0. It does nothing unless the
  word `bpush_war_enable` (`0xc0000000014caf48`) is nonzero and a1 is not null, and nothing when `get_hub_chiprev` of
  that node's number (a halfword table at 0xc0000000014d4e80, 2 bytes a node) is 5 or more or when the node's bit is
  already set in the doubleword `bte_stall_node_mask` (`0xc0000000014d2b10`). Otherwise it pins the thread with
  `rt_pin_thread` and compares the byte at a1 + 5 with the low byte of `bpush_source1` (`0xc0000000014caf44`),
  `bpush_source2` (`0xc0000000014caf40`), `bpush_source3` (`0xc0000000014caf3c`) and `bpush_source4`
  (`0xc0000000014caf38`) in that order. A match calls `bte_stall_node` on the node; the routine ends with
  `rt_unpin_thread`. Inferred: it stops the block-transfer engines of a Hub older than revision 5 when a push from a
  listed source is seen, from the callee and the variable `bpush_war_enable`.
- `callout_time_to_hz` (`IP27/unix` at 0xc000000000046bf0,
  48 bytes) subtracts the real-time counter at 0x9200000001030100 from a0, divides the difference by the doubleword at
  0xc0000000014d2b90 with `ddivu` (a zero divisor traps with code 7) and returns the low 32 bits of the quotient, or 1
  when that is below 1. Inferred: it converts a counter deadline to a tick count, because the quotient is a counter
  span divided by a period.
- `chkdebug` (`IP27/unix` at 0xc000000000039af4,
  80 bytes) walks `pdaindr` with the halfword at 0xffffffffffffc420 times 16, loads the byte at +1312 behind the
  entry's +8 pointer, reads the doubleword at 0x92000000010000a0 (`PI_INT_PEND1`) and, when bit `54 + byte` of it is
  set, calls the routine at 0xc0000000000397fc (no symbol) with 0. It returns no value. Inferred: the byte is the
  slice number, so the bit is level 118 for slice 0 or 119 for slice 1, since the register holds levels 64 to 127.
- `clear_hub_md_error` (`IP27/unix` at 0xc00000000002f68c,
  200 bytes) takes a pointer to a record in a0 holding four pairs of a timestamp and a saved error word, at +16 and
  +24, +0 and +8, +32 and +40, +48 and +56. For each, in that order, a nonzero word is cleared to 0 when the counter
  at 0x9200000001030100 has advanced more than `0x55d4a80` (90,000,000 ticks) beyond its timestamp. It writes no
  register. Inferred: it ages out four saved memory-error records, because it applies the same age test as
  `clear_hub_pi_error` to words that `check_md_errors` (the memory-error checker) sits beside.
- `clear_hub_pi_error` (`IP27/unix` at 0xc00000000002f634,
  88 bytes) takes a record in a0 and, for slice 0 and then slice 1, tests the doubleword at +40 + 8 * slice. When it is
  nonzero and the counter at 0x9200000001030100 is more than `0x55d4a80` (90,000,000 ticks) past the doubleword timestamp at
  +24 + 8 * slice, it stores a zero doubleword to +56 + 8 * slice and then to +40 + 8 * slice. No register is written.
  Inferred: the two doublewords are a processor-interface error summary and detail saved earlier.
- `check_dir_access` (`IP27/unix` at 0xc00000000002a184,
  128 bytes) takes a physical address in a0. It reads `MD_MEMORY_CONFIG` (offset `0x200018`) through the node alias
  `0x9200000001a00000 + (bits 39:32 of a0 << 32)`, forms a directory address from `(a0 >> 3) & 0x1f0`,
  `a0 & 0xff00000000` and `(a0 >> 2) & 0x3ffffc00`, ORs in `0x90000000c0000200` and reads the doubleword there. If bit
  28 of the configuration is set it returns bit 7 of that word; otherwise bit 5 of its low 16 bits. Established: the
  decode. Inferred: the bit is the access-permission flag of the entry, from the routine's name and the two entry
  layouts it selects between.
- `cpuprom_map` (`IP27/unix` at 0xc00000000006ba98,
  204 bytes) calls `prominfo_nodeget` with a0 and returns 5 when that gives 0. Otherwise it calls
  `hubdev_prombase_get` and `hubdev_cnodeid_get` on the result, then `v_mapphys(a1, prombase, min(a3, 0x10000000))`,
  and returns that status when it is nonzero. On success it takes the node's number from the halfword table at
  0xc0000000014d4e80 (2 bytes a node), reads `MD_MEMORY_CONFIG` (offset 0x200018) through the node alias
  `0x9200000001a00000 + (node << 32)`, clears bits 53:44 with the mask `0xffc00fffffffffff` and ORs in `257 << 44`
  when the byte at `0xffffffffffffc523` is zero, or `121 << 46` when it is not. It writes the result back and returns 0.
  Established: the sequence and constants. Inferred: it maps the node's PROM window and then sets a 10-bit field of
  the memory configuration register, because the field and both values come straight from the constants and nothing
  else reads that field here.
- `bte_unaligned_copy` (`IP27/unix` at 0xc00000000002d620,
  596 bytes) takes source a0, destination a1, length a2 and flags
  a3. It returns 1 without copying when the word `disable_bte` is nonzero and `maxcpus` has reached it, and 0 for a
  zero length. If the low seven bits of a0 and a1 differ it copies the whole range in one step and returns that step's
  status: `bcopy` when a3 bit 13 (`0x2000`) is clear, otherwise the routine at 0xc00000000002d398 (no symbol) with bit
  12 (`0x1000`) of a3 cleared. If they are equal it copies in this order: the head, of length
  `min(a2, 128 - (a0 & 0x7f))` and absent when a0 is aligned and a2 is 128 or more, then the tail, the last
  `(a2 - head) & 0x7f` bytes, each by the same `bcopy` or 0xc00000000002d398 choice, and last the 128-byte multiple in
  the middle by `bte_copy` with a3 & ~0x1000, in pieces of at most 0x7fff80 bytes. A nonzero status ends the routine
  with that status; the normal result is 0. Established: the paths and constants. Inferred: bit 13 requests the engine
  and bit 12 is private to the helper, from which of them each call clears or tests.
- `check_md_errors` (`IP27/unix` at 0xc000000000033798,
  588 bytes) takes a physical address in a0, an output pointer in a1, an age limit in a2 and a pointer to a record
  pointer in a3. It takes the node number from bits 39:32 of a0, maps it with `nasid_to_compact_node` and indexes the
  pointer table `kl_error_log` at 0xc0000000014dd768 with it, returning 0 when there is none. It starts at
  `md_err_log_last` of that log, or at `md_err_log_prev` of the record already at a3, and walks back through
  `md_err_log_prev`. A record older than the limit (the counter at `0x9200000001030100` minus the stamp at +0x8 is not
  below a2, which is skipped when a2 is -1) stores 0 at a3 and returns 0; any other record is stored at a3 first. For
  a record whose kind word at +0x10 is 1, 2 or 3 it compares the saved address at +0x0 with
  a0, shifted and masked as `check_dir_access` forms a directory address (kind 1) or against `scache_linemask` (kinds
  2 and 3); a match stores the saved address through a1 and returns the kind. Kind 4 is skipped and any other kind
  calls `kl_panic`. Established: the walk and the compares. Inferred: the walk finds the saved memory error that
  covers a0, because it returns the kind and the saved address only on a match.
- `bte_stall_node` (`IP27/unix` at 0xc00000000003ae1c,
  944 bytes) takes a node number in a0. It returns at once when `verify_snchip_rev` gives 5 or more or when the word
  at +0x5138 of the node record is 0. It sets the node's bit in `bte_stall_node_mask` with a `lld`/`scd` retry loop
  (`beqzl` at 0xc00000000003ae60) and returns if the bit was already set. It then calls
  `kmem_alloc_node(512, 2305, node)` and clears bit 24 (the interrupt enable) of the doubleword at +0x138 of the
  node's II block, reached through `0x9200000001c00000`, keeping the old value. It then drives the two block-transfer
  engines at `0x9200000001c10000` and `0x9200000001c20000`, the one at `0x9200000001c20000` first when the byte at
  +0x520 of the processor record is 0. The first engine gets source 0xff00000000 at +0x8, the buffer's low 40 bits at
  +0x10, `0x10001` at +0x0, the buffer plus 256 at +0x20 and 16 at +0x18, and is polled with `us_delay(1)` until the
  low 16 bits of +0x0 are 0. After `us_delay(10)` the other engine gets the same words with source and destination
  swapped and is polled up to 100000 times for bit 16 of +0x0. It then walks 15 CRB entries of 32 bytes at +0x400 of
  the II block and, for each whose word A has bit 50 set and bits 39:2 shifted left 3 equal to 0xff00000000 and whose
  word C has bit 48 set, stores word A with bit 1 set under the mask `0xff0bffffffffffff` and word B ANDed with
  `0xfffffe01ffffffff`. It writes 0 to both +0x0 words, restores +0x138, calls `bte_error_handler` for each `pdaindr`
  entry in the node's processor range (first index the halfword at +0x4956 of the node record, count the halfword at
  +0x4958) whose first word is not -1, with the record at +0x718 behind its +0x8 pointer plus 0x28, after clearing the
  byte at +0x42 of that record, and ends with `kmem_free(buffer, 512)`. Established: the register sequence and
  constants. Inferred: a recovery step for a stuck engine, because it quiesces the error interrupt, drives both
  engines with one-line transfers, edits the matching CRB entries and then runs the engine error handler.
- `err_int_block_mask` (`IP27/unix` `0xc000000000035604`, 68 bytes) takes a bit mask as its first argument.
  It reads the halfword at address `0xffffffffffffc420` (the processor number), indexes the 16-byte table at
  0xc0000000014d5020 with it, follows the pointer at +0x8 of the entry and loads the byte at +0x520 (1312) of that
  record (the slice, 0 or 1; inferred, as in `ackkgclock`). It then clears in the
  doubleword at `0x9200000001000408 + 8 * slice` (`PI_ERR_INT_MASK_A` for slice 0, `PI_ERR_INT_MASK_B` for slice 1,
  local alias) the bits of `a0 >> slice`, a read-modify-write that ANDs the register with the complement. The store sits
  in the delay slot of the return. It returns no value and touches no other register. Established.
- `err_int_unblock_mask` (`IP27/unix` `0xc000000000035648`, 76 bytes) takes a bit mask and a flag.
  It finds the processor's slice as `err_int_block_mask` does (halfword at address 0xffffffffffffc420, the table at
  0xc0000000014d5020, +0x8, byte +0x520).
  It computes `a0 >> slice`; the shift is in the delay slot of the flag test, so it runs whether or not the flag is set.
  When a1 is nonzero it first stores that shifted mask to `0x9200000001000400` (`PI_ERR_INT_PEND`, local alias), which
  clears the pending bits it names, per the write-back rule in the error section. It then sets those bits in the
  doubleword at `0x9200000001000408 + 8 * slice` (the A or B interrupt mask) with an OR and stores it in the delay slot
  of the return. Established; the pending-clear meaning of the store is inferred from the stores in `hubpi_eint_handler`.
- `force_system_shutdown` (`IP27/unix` `0xc00000000003fc54`, 100 bytes) logs "Powering off the system." with
  `cmn_err(4, ...)` (the string at `0xc00000000140d2f0`), waits `us_delay(500000)` (0x7a120) and calls
  `elsc_system_reset` with the global at `0xc0000000014ddd78`. A result of zero or more returns. A negative result prints
  "MSC Reset command failed.Doing warm reset" with `printf`, waits `us_delay(1000000)` (0xf4240) and stores 129 (0x81)
  as a doubleword to `0x9200000001600008` (`NI_PORT_RESET`, local alias; the store is in a delay slot) before it
  returns. Established. Inferred: the system-controller reset is the first choice and the port reset the fallback,
  because the port reset runs only after the controller's call fails.
- `get_my_slotid` (`IP27/unix` `0xc00000000003cd64`, 36 bytes) loads the doubleword at `0x9200000001220048`
  (`MD_SLOTID_USTAT`, local alias), masks its low byte with `andi 0xff` in the delay slot of the call, and returns
  what `hub_slotbits_to_slot` makes of it. Established.
- `get_node_slotid` (`IP27/unix` `0xc00000000003cd38`, 44 bytes) is the same read for another node: it adds the node
  number in a0, shifted left 32, to `0x9200000001a20000` and loads the doubleword at +0x48 of the sum, which is
  `MD_SLOTID_USTAT` through the node alias. It passes the low byte of that to `hub_slotbits_to_slot` and returns the
  result. Established.
- `early_pckminit` (`IP27/unix` `0xc0000000000a1f44`, 40 bytes) loads the pointer at the literal-pool slot gp-16864
  (`0xc0000000014cdf90`, which holds `0xc0000000014f70c8`) and from it the doubleword at +1112, which is the global
  `pckm_cons_funcs` at `0xc0000000014f7520`. A zero value returns at once; otherwise it calls through it with
  `jalr` and returns the callee's value. Established. The routine touches no register. Inferred: the function
  pointer is the keyboard driver's early-initialisation entry, because the global holds the keyboard console table.
- `gfx_flow_flush_my_wg` (`IP27/unix` `0xc000000000396840`, 24 bytes) loads the doubleword at address
  0x9200000001030100 (`PI_RT_COUNT`, local alias) and stores it to its own stack slot, discarding it, then returns. Established for the
  read and the discard. Inferred: the load exists to make earlier posted writes complete, because its value is not
  used and nothing else in the routine has an effect.
- `hub_check_window_equiv` (`IP27/unix` `0xc00000000003c248`, 104 bytes) takes two addresses.
  It calls `hub_check_is_widget0` on each; when both answers are nonzero it returns 1 (the `li` is in the delay slot of the
  branch to the return). When either is zero it compares bits 31:24 of the two addresses (`dsrl 0x18`, `andi 0xff`) and
  returns 1 when they are equal and 0 otherwise. The instruction at 0xc00000000003c280 is not reached. Established.
- `hub_check_pci_equiv` (`IP27/unix` `0xc00000000003c2b0`, 136 bytes) takes two addresses and returns 0 when
  `hub_check_window_equiv` says they differ. Otherwise it compares their low 24 bits (mask 0xffffff from `lui 0xff` and
  `ori 0xffff`; the compare is at address 0xc00000000003c2e4) and returns 0 on a mismatch. When those match it extracts bits 39:32 of each address, sign-extended
  from 16 bits, and returns `check_nasid_equiv` of the two with a third argument of 0. Established. Inferred: the
  bits 39:32 are the node number, because they are the argument of a routine whose callee takes node numbers.
- `hub_dmamap_alloc` (`IP27/unix` `0xc00000000003bad8`, 128 bytes) builds a 16-byte map record for a device.
  It calls `xwidget_info_get` with its first argument, then `xwidget_info_id_get` and `xwidget_info_master_get` on
  the result, and `kern_malloc(16)`. The new record gets the first argument as a word at +0x0, the widget id as a
  byte at +0x4, the master as a word at +0x8 and a flag word of 1 at +0xc. When bit 0 of the fourth argument is set
  the flag word is 5 instead. It returns the record without testing the allocation. Established; inferred: flag bit 2
  marks a map that may be used again, because the routines that take a map complain only when it is clear.
- `hub_dmamap_free` (`IP27/unix` `0xc00000000003bb58`, 40 bytes) clears bit 0 of the flag word at +0xc of the map
  record (mask -2, stored in the delay slot of the call) and calls `kern_free` on the record. It returns what
  `kern_free` returns. Established.
- `hub_dmamap_addr` (`IP27/unix` `0xc00000000003bb80`, 92 bytes) returns its second argument unchanged, the
  physical address it was given. It first reads the flag word at +0xc of the map record: with bit 1 clear it sets that
  bit and stores the word back (the store is in the delay slot of the return); with bits 1 and 2 both set it stores
  nothing; with bit 1 set and bit 2 clear it first calls `cmn_err(4, ...)` with the text "%v: hub_dmamap_addr re-uses
  dmamap." and the word at +0x0 of the record. Established; inferred: bit 1 means in use.
- `hub_dmamap_list` (`IP27/unix` `0xc00000000003bbdc`, 92 bytes) has the same shape as the routine at 0xc00000000003bb80
  with its own message: it returns its second argument unchanged and sets bit 1 of the flag word at +0xc when that bit
  was clear.
  When bit 1 was set and bit 2 clear it calls `cmn_err(4, ...)` with "%v: hub_dmamap_list re-uses dmamap" and the
  word at +0x0 first. With bit 2 set it skips the message. Established.
- `hub_dmamap_done` (`IP27/unix` `0xc00000000003bc38`, 80 bytes) reads the flag word at +0xc of the map record. When
  bit 1 is set it clears that bit (mask -3) and returns. When bit 1 is clear and bit 2 is set it returns with no
  store. When both are clear it calls `cmn_err(4, ...)` with "%v: hub_dmamap_done already done with dmamap" and the
  word at +0x0 of the record. It returns no value. Established; inferred: it ends the use that `hub_dmamap_addr` or
  `hub_dmamap_list` began.
- `hub_dmatrans_addr` (`IP27/unix` `0xc00000000003bc88`, 8 bytes) returns its third argument unchanged: the only
  instruction besides the return, `or v0,a2,zero`, is in its delay slot. It touches no memory, and the next routine at
  0xc00000000003bc90 has the same two instructions. Established.
- `hub_dmatrans_list` (`IP27/unix` `0xc00000000003bc90`, 8 bytes) is the same two instructions as the routine at
  0xc00000000003bc88: it returns its third argument and nothing else, so a translated address passes through
  unchanged. Established.
- `hub_dmamap_drain` (`IP27/unix` `0xc00000000003bc98`, 8 bytes) is a return with a no-op in its delay slot: it reads
  no argument and writes nothing, so draining a map does nothing in this kernel. Established for the body; the
  routine at 0xc00000000003bca0 has the same two instructions.
- `hub_dmaaddr_drain` (`IP27/unix` `0xc00000000003bca0`, 8 bytes) is also a return and a no-op, the second of three
  such back-to-back routines (the others are at 0xc00000000003bc98 and 0xc00000000003bca8). It reads no argument
  and has no effect. Established.
- `hub_dmalist_drain` (`IP27/unix` `0xc00000000003bca8`, 8 bytes) is the third of those routines: a return with a
  no-op in the delay slot and no effect. The symbol-less routine at 0xc00000000003bcb0 follows it. Established.
- `hub_piomap_done` (`IP27/unix` `0xc00000000003ba04`, 8 bytes) is a return with a no-op in the delay slot. It touches
  no argument and no memory, so finishing a programmed-I/O mapping has no work to do here; the routine at
  0xc00000000003ba0c follows it. Established for the body.
- `hub_piomap_addr` (`IP27/unix` `0xc00000000003b9a4`, 96 bytes) takes a map record, an address and a length. It
  returns 0 when the address is below the doubleword at +0x8 of the record, or when the end of the range (address plus
  length) is past +0x8 plus the doubleword at +0x10. Otherwise, when bit 0 of the word at +0x28 is set, it returns the
  doubleword at +0x18 plus the address modulo the one at +0x10 (`ddivu`, `mfhi`; the `teq` at 0xc00000000003b9e4 traps
  on a zero divisor); with bit 0 clear it returns 0. Established; inferred: +0x8 is the mapped base, +0x10 its size and
  +0x18 the window address, because the checks and the sum use them so.
- `hub_intr_cpuid_get` (`IP27/unix` `0xc00000000003c174`, 8 bytes) returns the halfword at +0x24 (36) of its
  argument, sign-extended (`lh` in the delay slot of the return). Established; inferred: the record is an interrupt
  handle and the halfword the target processor number, as the routines that connect and free it pass it to
  `intr_connect_level` and `intr_unreserve_level` first.
- `hub_intr_connect` (`IP27/unix` `0xc00000000003c06c`, 136 bytes) takes an interrupt handle and four more
  arguments. It calls `intr_connect_level` with the halfword at +0x24, the words at +0x28 and +0x20 of the handle,
  the second and third arguments and 0. A negative result is returned as it is. Otherwise it stores the fourth
  argument at +0x18 and the fifth at +0x10, calls the fourth with the handle when it is nonzero, sets bit 2 of the
  word at +0x2c and returns 0. Established.
- `hub_intr_disconnect` (`IP27/unix` `0xc00000000003c0f4`, 100 bytes) calls the function at +0x18 of the handle
  first when that doubleword is nonzero (the handle and the word at +0x28 are its arguments), then
  `intr_disconnect_level` with the halfword at +0x24, and clears bit 2 of the word at +0x2c (mask -5). The value left
  in v0 is that mask, not a result. Established.
- `hub_intr_free` (`IP27/unix` `0xc00000000003bff4`, 120 bytes) saves the halfword at +0x24 and the word at +0x28
  of the handle. When bit 2 of the word at +0x2c is set it zeroes the byte at +0x5 and the doubleword at +0x8,
  stores -1 to the word at +0x0 and calls `hub_intr_disconnect`. When bit 0 of that word is set it calls `kmem_free`
  with a size of 48 (0x30). It ends with `intr_unreserve_level` on the saved processor and level and returns
  its result. Established.
- `hub_error_status_war` (`IP27/unix` `0xc000000000035034`, 96 bytes) reads
  `PI_CPU_NUM` (`0x9200000001000020`) and, for a nonzero value, `PI_ERR_STATUS0_B` (`0x9200000001000450`),
  otherwise `PI_ERR_STATUS0_A` (`0x9200000001000430`).
  If bit 63 of the status read is set it returns at once. If clear, it calls `_badaddr_val` with address
  0x9200000002400208, size 8 and a stack buffer, the deliberate bus-error read described under Addresses, and returns
  its result; the early return leaves v0 unset. Established for the sequence; inferred: a workaround that forces an error cycle when the
  first-error latch is empty.
- `hub_error_count_enable` (`IP27/unix` `0xc000000000035238`, 172 bytes) takes an index below 256. It maps the index
  through the halfword table at 0xc0000000014d4c80 to a slot of the pointer table at 0xc0000000014dd768 plus 0x200.
  A negative or too large index, an index whose halfword is -1, or a record whose first word is already nonzero returns
  -1. Otherwise it zeroes the record (`blkclr`, 64 bytes), stores 1 to its first word and calls
  `timeout` for `hub_error_count_update` with the index and 100 ticks, returning 0. Established.
- `hub_error_count_disable` (`IP27/unix` `0xc0000000000352e4`, 84 bytes) checks the index as
  `hub_error_count_enable` does and stores 0 to the first word of the record that index selects. It returns 0, or -1
  for a bad index or a -1 halfword in the table at 0xc0000000014d4c80. It cancels nothing. Established.
- `hub_error_count_get` (`IP27/unix` `0xc000000000035338`, 88 bytes) takes an index and a pointer. Using the table at
  0xc0000000014d4c80, for a valid index
  it stores 64 (the record size) as a word through the pointer and returns the record's address; for a bad index or a
  -1 halfword it returns 0 and stores nothing. Established.
- `hub_error_count_update` (`IP27/unix` `0xc0000000000351c0`, 120 bytes) is the periodic job that
  `hub_error_count_enable` starts. It finds the record for its index and calls `ii_llp_error_monitor` on record +8
  and `ni_llp_error_monitor` on record +32. While the first word of the record is nonzero it calls `timeout`
  for itself again with the index and 100 ticks. Established.
- `hub_ifdr_check_value` (`IP27/unix` `0xc000000000028ecc`, 112 bytes) reports whether the I/O FIFO depth field
  needs lowering on a node. It returns 0 at once when the word `hubio_ifdr_skip` (0xc0000000014ca210) is nonzero.
  Otherwise it takes bits 14:8 (`dsrl 8`, mask 0x7f) of the doubleword at +0x398 (`IIO_IFDR`) of the node's II
  window and returns 1 when the halfword at +0x4c84 of the node's record is below it, and 0 otherwise. The window
  is `0x9200000001c00000` plus the halfword that the table at 0xc0000000014d4e80 holds for the node, shifted left 32;
  `hub_ifdr_fix_value` and `hub_init_ifdr_war` reach it the same way. Established.
- `hub_ifdr_fix_value` (`IP27/unix` `0xc000000000028f3c`, 236 bytes) rewrites the I/O FIFO depth field of one node.
  It returns -1 when bits 14:8 of the doubleword at +0x398 of the node's II window (`IIO_IFDR`; the
  window is found as in `hub_ifdr_check_value`) are above 64. Otherwise it adds 1 to the halfword at +0x4c82 of the
  node's record and polls the doublewords at +0xd0 and +0xd8 of the window at `0x9200000001a00000`
  up to 99 times, waiting until bits 23:17 of both are zero (the second test is a branch-likely, so the count
  drops in its delay slot only when it is taken). If the poll runs out it stores the +0xd0 value to
  `last_reqqd_val` and the +0xd8 value to `last_repqd_val` and adds 1 to `wait_exceeded`. In either case it ends by
  replacing bits 14:8 of `IIO_IFDR` with the low seven bits of the halfword at +0x4c84 of the record and returns 1.
  Established; the two polled registers (0x2000d0 and 0x2000d8) have no public name.
- `hub_init_ifdr_war` (`IP27/unix` `0xc000000000028dd0`, 252 bytes) takes a node number. It sets the halfword at
  +0x4c82 of the node's record to 0, the halfword at +0x4c84 to 40 (0x28) and the word at +0x4c7c to the word
  `hub_ifdr_war_freq` (0xc0000000014ca214). It then reads `IIO_IFDR` at +0x398 of the node's II window, and when 40
  is below its bits 14:8 it replaces those bits with 40 (the same mask as `hub_ifdr_fix_value`); for node 0 only it
  first prints "HUB IFDR value not correctly set. Please upgrade your prom" with `cmn_err(5, ...)`. It returns
  no value. Established.
- `hub_migrintr_init` (`IP27/unix` `0xc000000000039bac`, 108 bytes) calls `cnodetocpu` with its own argument and,
  unless the word `numnodes` (0xc0000000014d3e1c) is 1 or the processor number is -1, calls `intr_connect_level`.
  The arguments are that processor, level 3, 0, `migr_intr_handler`, 0 and `migr_intr_prologue_handler`.
  A nonzero result prints "hub_migrintr_init: Can't connect interrupt." with `cmn_err(0, ...)`. It returns
  no value. Established.
- `hub_dma_enabled` (`IP27/unix` `0xc0000000000277e8`, 196 bytes) takes a device vertex. It gets the widget id and
  master vertex with `xwidget_info_id_get` and `xwidget_info_master_get`, then looks up the label `_node` on the
  master with `hwgraph_info_get_LBL`. It returns 0 for a missing label or a node number of -1 (the halfword at +0xa
  of the label's record). Otherwise it reads the doubleword at +0x118 (`IIO_IIWA`) of that node's II window and
  tests the bit numbered by the widget id (low byte): set returns 1; clear prints "No Inbound access" with the
  widget and node numbers through `cmn_err(6, ...)` and returns 0. Established.
- `hub_error_devenable` (`IP27/unix` `0xc000000000027b24`, 196 bytes) takes a device vertex and a code in its third
  argument. It finds the node as `hub_dma_enabled` does. For code 5 it reads the doubleword at +0x2c8 plus 8 times the
  widget id (low byte) of the node's II window; when bit 56 of it is set it stores the widget id ORed with
  0x10 to +0x388 (`IIO_IPDR`). Code 6 and every other code do nothing. It returns 0 on every path and does not
  test for a missing label. Established.
- `hub_device_flags_set` (`IP27/unix` `0xc00000000003c508`, 148 bytes) takes a device vertex and a flag word. It
  gets the widget id and master vertex, looks up the `_node` label for the node record, takes the lock at +0x318 of
  that record with `mutex_spinlock`, calls `hub_widget_flags_set` with the halfword at +0xa of the record, the widget
  id (low byte) and the flags, releases the lock with `mutex_spinunlock` and returns the result of
  `hub_widget_flags_set`. Established.
- `hub_piotrans_addr` (`IP27/unix` `0xc00000000003ba0c`, 196 bytes) takes a device vertex in its first argument, the
  address and length in its third and fourth and flags in its fifth. It finds the node record as
  `hub_device_flags_set` does and returns 0 when address plus length is above 0x1000000 (`lui 0x100`). Otherwise it
  calls `hub_piomap_addr` on the 48-byte widget record at +0x10 plus 48 times the widget id, with the address and
  length, and returns its result; when bit 3 (0x8) of the flags is set it ORs in `7 << 59` first. Established.
- `hub_provider_startup` (`IP27/unix` `0xc00000000003c17c`, 52 bytes) takes one argument and passes it to three
  routines in turn, the ones at 0xc00000000003b440, 0xc00000000003bad0 and 0xc00000000003bcb0, none of which has a
  symbol of its own. It returns the last one's result. Established.
- `gfx_flow_delayed_hiwater_intr_prehandler` (`IP27/unix` `0xc000000000395e6c`, 144 bytes) indexes
  `gfx_flow_cpu_attachments` with the processor number (halfword at address 0xffffffffffffc420). When the entry is
  not zero it calls the function at +0x20 of the entry with the argument at +0x28, and a flag that is 1 when bits 4:3
  of the doubleword at +0xf8 of its second argument equal 2. It then finds the processor's slice (+8 of the 16-byte
  entry of `pdaindr`, byte +0x520) and stores 0 to `0x9200000001000000` plus 40 times the slice plus 792, that is
  0x318 (`PI_GFX_INT_CNTR_A`) or 0x340 (`PI_GFX_INT_CNTR_B`), followed by `sync`. Established.

### Further routines of the IP27 kernel (`IP27/unix`)

Read in full from the linked IRIX 6.5.30 IP27 kernel, one entry per routine, after the entries above; addresses are the kernel's own. These routines reach the
Hub's registers, or the Hub's real-time counter, through the aliases described at the top of this page.

- `crbx` (`IP27/unix` at 0xc000000000028054,
  3312 bytes) dumps the fifteen I/O-interface CRB entries of one node as text. It takes the node number in `a0` and a
  printf-style output routine in `a1`, kept in `s1`; every line goes out through `jalr s1`. It prints "NASID %d", then seven
  fixed heading lines naming the columns of the four entry words. It builds the node alias from the literal-pool word
  `0x9200000001c00000` (the Hub node alias plus the I/O block offset 0x400000) and, for entry `i` = 0 to 14 (stride 0x20,
  the loop ends when `slti i,15` fails), loads four doublewords at +0x400, +0x408, +0x410 and +0x418 of
  `base + (node << 32) + 0x20 * i`: words A, B, C and D. From A it prints bits 57, 56, 55, 54:52, 51, 50, 49, 48:45,
  44:40, bits 39:2 shifted left 3 (a byte address) and bits 1 and 0, with the entry number first. From B it takes the
  two-bit kind in bits 42:41 and builds an eight-byte mnemonic from the command number in bits 40:33: kind 0 prefixes "XT" and
  compares `(B >> 33) & 0xaf` against seven values, kind 1 prefixes "BT" and uses a 65-entry table, kind 2 prefixes "LN" and uses a
  256-entry table, kind 3 prefixes "CR" and knows five values (0, 1, 2, 4, 8). The two tables are `jr` tables whose targets each
  copy a fixed name (for example "VRD", "VERRPCA", "RDSH", "PRDH", "GFXWS", "UPACK") into a stack buffer; an unlisted value
  calls `sprintf` with "??0x%02x?". Bits 29:25 of B index an 18-entry `jr` table of operation names ("PRDC", "DEX", "WB",
  "BLKR", "WRIO", "BSHU", "BEXU", "RDEX", "WINV", "PIOR", "PIOW" among them; values 10 to 15 and 18 or more take the default
  `sprintf` of "??%d??"). Bits 32:30 of B pick one of five short strings (values 0, 1, 2, 3 and 5; any other takes the "??" text).
  The rest of B, all of C and the bits of D are printed through the callback with four more formats. Besides the callback the only call
  is `sprintf` (0xc0000000001fd9d0). It writes no register and returns nothing. Established: the access addresses, loop,
  table indices and print order. Inferred: that A, B, C and D are the CRB entry words, from the `IIO_ICRB_A` to `IIO_ICRB_D` rows of the register table above, which the PROM's `dump_crb` reads at the same offsets.
- `memerror_sbe_intr` (`IP27/unix` at 0xc000000000049e74,
  2596 bytes) handles a correctable (single-bit) ECC error report for one node. `a0` is 0 when called from the interrupt (the
  messages then carry the tag "intr", otherwise "polled") and `a1` is the node number, which `get_nasid` replaces when `a0` is 0.
  It maps the node with `nasid_to_compact_node`, loads that node's record pointer at +0x4d20 and returns at once when the
  first word it points to is nonzero. It reads `MD_DIR_ERROR` (+0x50) and `MD_MEM_ERROR` (+0x70) from the alias
  `0x9200000001a00000 + (node << 32)`; if bit 63 of either is set the error is uncorrectable, so it calls `log_md_errors`
  and returns. Otherwise it reads the clearing aliases `MD_DIR_ERROR_CLR` (+0x58) and `MD_MEM_ERROR_CLR` (+0x78) and tests
  the correctable flag in each: bit 61 of the directory word and bit 62 of the memory word (the valid bits in the MD error latch list above). With neither it prints "Unexpected uncorrectable directory/memory ECC error", "Unexpected protection
  rights ECC error" or "Spurious correctable ECC error interrupt" (only when `a0` is 0) and returns. A directory error prints
  the tag, directory word, memory address and decoded syndrome (`mdir_xlate_syndrome`; the width argument is 2 when bit 28 of
  the doubleword at +0x18 is set, else 1) and the address translation `mdir_xlate_addr_pdir` (bit set) or
  `mdir_xlate_addr_sdir`, prints the DIMM bank (`get_slotname`), then calls `memory_present` and `page_ispoison`. A present,
  unpoisoned page is repaired by reading the word at its uncached address (`0xa800...`) and writing it back once (eight times at
  stride 0x80 when the address is in the 0x30000000 window), each followed by `__cache_wb_inval` (length 8), and "Single-bit error
  has been repaired." is printed. A memory error uses `mdir_xlate_addr_mem` and one write-back, and when bit 62 of `MD_MEM_ERROR`
  is 1 it reads a byte through a `0x9000000080000000`-based address and re-reads +0x78: bit 62 still 1 prints "Hard Single-bit
  error.", else "Single-bit error has been repaired."; bit 62 not 1 prints "Transient read error ignored". A missing page prints
  "Memory address not present!" and a poisoned one "Ignoring correctable error in poisoned page". `panic_on_sbe` nonzero calls
  `cmn_err` (level 0). A count at +0x128 of the record (window ending at the `time` held at +0x12c, reset to `time + 60`)
  reaching 600 calls the static routine at 0xc000000000049d48. Up to 16 records of four words from +0x8 remember page numbers
  (`addr >> 14`) with a type bit, a count and an expiry; expired ones are compacted out. A repeat count equal to
  `sbe_max_per_page` prints "Excessive single-bit ECC corrections in pfn %d", the bank line, calls `page_discard` (1, 0) and
  sets the expiry to `time + 600`; equal to `sbe_maxout` calls 0xc000000000049d48; a full table of 16 does too. It returns nothing.
  Established from the disassembly: the flag bits above and the two uncorrectable bits tested before the clearing aliases are read. The
  static at 0xc000000000049d48 (no symbol) is the give-up step: unless a global flag is set it logs two messages with the bank name, then, when
  the node is the local one, disconnects interrupt level 125 on the node's first processor, and in every case sets the first word of
  the record at +0x4d20 of the node record to 1, which stops later calls at the entry test above. Inferred: that level 125 is the single-bit
  error interrupt, from its being the level the give-up step disconnects.
- `sn0drv_ioctl` (`IP27/unix` at 0xc00000000006aa10,
  2252 bytes) is the ioctl entry point of the node-controller character driver. It takes the device vertex in `a0`, the command in
  `a1`, the user argument in `a2` and a pointer for the call's return value in `a5`, and keeps its error number in the
  stack word at 0(sp), which it returns. A command from 8 to 22 goes through a 15-entry `jr` table at 0xc0000000003c52e0
  (command 14, 20 and 21 and every command outside the range take the default arm and return what `sndrv_ioctl_common` returns).
  The arms that reach the driver's own code check what kind of node the vertex is with `device_info_get` (kind 1, 2, 3 or 4 by
  command; a mismatch returns 22) and, for the ones that change state, call `cap_able` with `1 << 37` (a refusal returns 1);
  a failed `copyin` or `copyout` returns 14. The commands: 8 and 9 enable and disable the memory-directory performance counters
  (label `_mdperf`, then `md_perf_node_enable` or `md_perf_node_disable`, kind 2, privileged); 10 and 11 copy out the counter values
  (288 bytes, `md_perf_get_node_count`) and the control word (4 bytes, `md_perf_get_node_ctrl`) of that label; 12 resolves the
  vertex's node with `nodevertex_to_cnodeid` (22 when it is -1), reads eight words with `memerror_get_stats`, fills the unused
  ones with -1 and copies out 32 bytes (kind 2, privileged); 13 reads or writes the system controller's NVRAM
  (`elsc_nvram_read` for flag bit 0, `elsc_nvram_write` for bit 1, otherwise error 5), copying in 12 bytes and out 12 bytes, under
  the controller's spinlock and `setmustrun` on a processor of that node (kind 3, privileged); 15 copies in 112 bytes, calls
  `rou_fence_op` on a processor of the node and copies 112 bytes back (label `_rou_fence`, kind 1, privileged);
  16 copies out the 6-byte port map from `router_port_map_get`, 17 copies in 8 bytes and copies out 8 bytes of
  `router_port_mfg_info_get` (both after `check_router`); 18 searches the label `_nic` string for "Laser:" and
  copies out the hexadecimal number after it (`strtoull`, base 16) as 8 bytes; 19 copies in 96 bytes and runs `elsc_command`
  (kind 4, privileged); 22 writes to the return-value pointer bits 7:4 of the doubleword at +0x48 of
  `0x9200000001a20000 + (node << 32)` when the string of label `_mon`, taken through `nic_hub_vertex_info`, contains "IP31", else the
  value 15. Inferred: the command meanings, which come from the callees and label names (`_mdperf`, `_rou_fence`, `_nic`, `_mon`).
- `handle_cac_buserr` (`IP27/unix` at 0xc000000000036e50,
  1644 bytes) classifies a bus error taken by a cached access. It takes the exception frame in `a0`, the faulting physical
  address in `a1` (node number in bits 47:32) and a flag in `a2` (the value 1 suppresses the not-populated message). It first calls
  `get_matching_spool_addr` for the cache-line-aligned address (mask from the word at `gp + 0x1eec`), and a result of -1 prints "Lost
  spool info on cached buserr". For results 1 and 2 it takes the saved Hub error word of the PI spool entry: a 3-bit type from bits
  2:0 and a flag (bit 12 of the first word for result 1, bit 42 of the second for result 2); a set flag calls `kl_panic` and returns 3, a
  type other than 2 or 3 prints "Cached read access: bad error type" and returns 3. Type 2 (directory error) calls
  `log_md_errors`, prints "directory error" unless `a2` is 1, and then: a node in another partition (`nasid_to_partid` against
  `part_id`) returns what `partition_handle_error` gives for kind 4; otherwise `error_page_discard` (1, 1) failing with any result
  except 0 or 1 prints "Page with memory/directory error could not be discarded" and returns 2, `error_check_part_page` nonzero
  returns `partition_handle_error` (kind 4), and the normal result is 2. Type 3 (time-out) from another partition returns
  `partition_handle_error` (kind 1), a partition page returns it too, and a local one prints "time out error" and returns 3.
  With no spool match it checks that the node's region is populated (`nasid_to_region` against a bitmask at the pool pointer,
  printing "region not populated" and returning 3), then for a node in this partition looks up the faulting instruction type
  (`error_lookup_inst_type`; a result of -1 is treated as a store) and asks `error_check_memory_access`,
  `error_check_poisoned_state`, `memory_iscalias` and `klerror_check_recoverable` (type 3); a recoverable error returns 0 (or 2 when the
  memory-access check says so); when `verify_snchip_rev` is below 5 and bits 6:2 of the frame's word at +0x118 equal 0x18 it prints
  "trying to recover from ibus error" and returns 0; an unrecoverable one prints the "Unrecoverable bus error exception" block, reads
  the directory entry words through `0x90000000c0000200`/`0x90000000c0000208` (the pool words), calls `get_dir_ent` and, for a
  directory state of 3 or 4 with an I/O-owned bit set, `dump_crb`, and returns 3. A node in another partition returns
  `partition_handle_error` with kind 5 or 6 when the page check fails. Inferred: the meanings of the type values and return
  codes, which come from the message text and the partition-handler name.
- `bte_copy` (`IP27/unix` at 0xc00000000002cbdc,
  1532 bytes) runs one block transfer on the node's block-transfer engine and waits for it. It takes the source address in `a0`, the
  destination in `a1` (either 0 means "use the interface record's default", words +0x8 and +0x10 of the record), the byte
  length in `a2` and the mode flags in `a3`. It returns 1 when `disable_bte` is nonzero and `maxcpus` is not below it, 6 when the
  length is 0x7fff81 or more, and 0 at once for a zero length. Otherwise it raises the level with `spl1`, picks the interface
  record of the engine whose number is the processor number's low bit (table at +0x53c8 of the node record), returns 1 when that
  record's byte at +0x42 (the engine-present mask) is zero, and tries the interface's spinlock (word at +0x44) with
  `nested_spintrylock` while `bitlock_islocked` says the engine's bit lock is free; it tries the other engine when this one is busy
  or its lock is taken, and returns 1 when neither is free. With the lock held it loads the register block pointer from the
  first doubleword of the record, clears the engine's error count (word +0x58) and, after a `__dcache_wb_inval` of a
  128-byte stack area it uses as the completion word (initialised to -1, then `__prefetch_load`), stores in this order:
  the notification address into the record's word at +0x28, the source to register +0x8, the destination to +0x10, the length
  `(len >> 7) | 0x100000` (128-byte units, bit 20 set) to +0x0, then the completion address to +0x20 and the mode `flags & 0x1ff` to
  +0x18 (that last store sits in the delay slot of `nested_spinunlock`; the lock is released and the level restored with
  `splx` right after). It then polls the completion word, flushing it with `__dcache_wb_inval` and `__prefetch_load`, until it changes
  or the real-time counter at `0x9200000001030100` passes a deadline of the record's timeout word (+0x70) beyond its start. A
  completion word of 0 returns 0; any other word without bit 16 retries (the record's retry word +0x58 counts up and a count
  above 15 calls `cmn_err` with "BTE(%x): bte_copy failed with bte_status = 0x%x"); a word with bit 16 (0x10000) calls
  `bte_error_handler` and returns its result (or retries when the retry word is zero). When `a3` has bit 0x100 set it calls
  `poison_state_clear` after an error. Inferred: that the +0x18 store starts the engine, from its position as the last register write.
- `hub_dmatimeout_kick` (`IP27/unix` at 0xc000000000029144,
  1308 bytes) stops every other processor, then repairs the I/O interface's FIFO-depth register for one node. `a0` is the
  node number and `a1` chooses whether to wait for `global_kick_lock` (`mutex_spinlock`) or only try it (`mutex_spintrylock`, returning 1
  when it is held). On the first node, while the table word at 0xc0000000014ca218 is nonzero and `graph_done` is clear, it
  rebuilds the master node's pointer from the CRB of the node's widget 0 (the halfword node ids from `compact_to_nasid_node`).
  It then sets `kicker` to the calling processor, clears the two doublewords of `entermask`, and for each processor number
  below `maxcpus` that is not the caller and whose table word is not -1 sets its bit in `entermask`; for each set bit it
  stores the number in `kicking` and runs `cpuaction` with `kick_action`, flag 1. After `bte_wait_for_xfer_completion` it polls
  `entermask` (reading the real-time counter at `0x9200000001030100` against a deadline) until the other processors have cleared their
  bits. When the deadline has not passed it raises the level with `splerr`, for sixteen device entries of the node's list saves two
  words (+0x10c and +0xa4), zeroes the first and sets bit 6 (0x40) of the second, waits `us_delay(5)`, calls
  `hub_merge_clean` with the node, waits `us_delay(2)`, reads the doubleword at +0x398 of `0x9200000001c00000 + (node << 32)`
  (`IIO_IFDR`), calls `hub_ifdr_fix_value`, restores the saved words, sets `release`, stores 0xffff into `kicker`, waits
  `us_delay(2)`, restores the level and `mutex_spinunlock`. A fix result of 0 returns 0; a positive result calls `cmn_err` (level
  0x15) with "HUB II_IFDR (0x%x) fixed. Value was 0x%x", a negative one calls `cmn_err` (level 0x10) with "HUB II_IFDR (0x%x)
  overflowed. Fatal". When the processors did not all arrive it calls `cmn_err` (level 5) naming the first missing one
  ("CPU %d didn't arrive in kick_action.") and then `cmn_err` (level 0) with "Timeout/IFDR kick failed.  CPUs didn't all arrive."
  Inferred: the register is the I/O FIFO depth register, from the string and `hub_ifdr_fix_value`; the return convention of the
  `cmn_err` calls, which the decompiler marked as not returning.
- `numa_tune` (`IP27/unix` at 0xc0000000002852b0,
  1216 bytes) reads or sets the page-migration parameters of one node or of all nodes. It takes the command in `a0` (100 reads,
  101 sets), a path name in `a1` and a user buffer in `a2` of 0x83c bytes. A nonzero `a1` goes through `lookupname`
  (error 2 when the name is not found), `master_node_get` on the vnode's device and `vn_rele`; a zero `a1` means the calling
  node's number (the halfword at -0x3bde of the process page) for a read and "all nodes" (-1) for a set. Any other command returns 22.
  Read (100): a zero buffer returns 14; it copies the node's parameter block (pointer at +0x8 of the node record: two words and twelve
  more pairs of words) into a stack buffer and calls `copyout` of 0x83c bytes, returning 14 when that fails. Set (101):
  `cap_able(0x2000000)` refusing returns 1, a zero buffer or a failed `copyin` returns 14; it checks the new values with
  `migr_parms_check` for each node (an error is returned unchanged), stops each node's counting with `mem_tick_quiesce_node` (on a
  failure it re-enables the nodes already stopped with `mem_tick_reactivate_node` and returns 16), copies the parameter block
  into every selected node's record, stores `word_at_+0x10 | 0x8000000000000000` into the doubleword at +0x38 of
  `0x9200000001a00000 + (node << 32)` (`MD_MIG_VALUE_THRESH`), and restarts with `mem_tick_init_node` and
  `mem_tick_reactivate_node`. It returns 0 on success. Bit 63 is the threshold's valid bit (the public header's `MD_MIG_VALUE_THRES_VALID`, established as a name; `migr_refcnt_init` sets it
  the same way, with the value).
- `handle_uncac_buserr` (`IP27/unix` at 0xc000000000036998,
  1208 bytes) classifies a bus error taken by an uncached access. It takes the exception frame in `a0`, the faulting physical address
  in `a1` (node in bits 47:32) and a flag in `a2` (1 suppresses the messages). It calls `get_matching_spool_addr` for the
  doubleword-aligned address and branches on the result. 0 (no spool entry): it builds a mask, 0x200000 for processor slice
  A (the byte at +0x520 of the processor record is zero) or 0x100000 for slice B, and tests it against `PI_ERR_INT_PEND`
  (the doubleword at `0x9200000001000400`); with the bit clear and an address that is neither physical 0x2400208 (the
  deliberate bus-error read) nor the node's own expected address, and a node in another partition (`nasid_to_partid` against
  `part_id`) it prints "Uncached memory access error ... cause unknown" unless `a2` is 1 and returns 2; with the bit set it prints
  "Uncached remote partition Partial Read Error" (other partition) or the local text, stores the mask back to `PI_ERR_INT_PEND`
  to clear it, calls `error_page_discard` (1, 1) (0 or 1 returns 0; 2 stays quiet; other values print "Page with memory/directory error
  could not be discarded") and `error_check_part_page` (nonzero prints the page message and returns what `partition_handle_error` gives
  for kind 9), or for another partition returns `partition_handle_error` (kind 9). A result of -1 prints "Lost spool info on
  uncached buserr" and returns 3. Results 1 and 2 take the 3-bit type from the spool word (bits 2:0), the other the stored
  field; type 3 (time-out) prints "Uncached read access timed out" and returns 2 for a local page that passes
  `error_check_part_page`, else `partition_handle_error` (kind 1); type 1 (memory error) in this partition runs
  `error_check_memory_access` and `error_check_poisoned_state` (nonzero results go through `partition_handle_error`, kinds 5 and 6 when
  the page check fails) and prints "Uncorrectable error on uncached memory access" and returns 3 when nothing explains it, while
  a remote one returns `partition_handle_error` (kind 10); any other type prints "bad error type" and returns 3. Inferred: the
  meaning of the return values 0, 2 and 3 (handled, retry, fatal), from the messages and the partition handler name.
- `router_init` (`IP27/unix` at 0xc00000000001c084,
  1196 bytes) sets up the per-router software record and the router's global register when a router vertex is attached. It takes the
  compact node number in `a0`, a value it stores at +0x20 of the record in `a1` and a three-field attach record in `a2`
  (vertex at +0x20 of it, a halfword result at +0x8, two bytes and a word it copies). It allocates a zeroed 0x1b8-byte record
  with `kmem_zalloc_node`, attaches it to the vertex under the label `_router` with `hwgraph_info_add_LBL`, initialises the lock at
  +0x650 (`spinlock_init`, name "routerinfolock"), stores the node number (+0x8), the node's NASID from `compact_to_nasid_node`
  (+0x10), a timeout constant 75000000 (+0x178) and the node's board pointer (+0x184), then reads router register 0 into
  +0x40 and register 0x18 into +0x580 with `router_reg_read` (a nonzero error calls `cmn_err` level 1 with "Router init read failed"
  and `net_errmsg`). It rewrites register 0x18's image: if bits 35:28 are not 0x20 they become 0x20 (mask `0xfffffff00fffffff`
  and `0x200000000`); bit 0 is set when `craylnk_bypass_disable` and `hasmetarouter` are both zero, else cleared; the result
  is masked with `0xffff000fffffffff` and ORed with `0xafe000000000`, then written back with `router_reg_write`. Bits 48:46 of register 0
  go to the halfword in the attach record, and a register-0 low nibble other than 1 calls `cmn_err` level 4 "Not a router". It
  allocates a pointer array of `numnodes` entries and a 0x50-byte name buffer (`kern_malloc_node`; an allocation failure calls
  `assfail` with the source line 0x46b or 0x470), fills the name with the stored prefix and `board_to_path`, and uses
  `vertex_to_router_board`; no board prints "Couldn't locate board structure" through `cmn_err`. For a board whose type nibble
  (byte +0x56a, mask 0xf0) is 0x10 it zeroes the six words in the board's node page, then for ports 1 to 6 records in the port-mask
  byte (+0x20) a bit for each port whose bit in register 0 (starting at bit 29, then every third bit) is set, and calls
  `router_port_init` (an error calls `cmn_err` level 4 "Router port init failed"). Afterwards it calls `router_set_fences`,
  `nic_vertex_info_set`, `router_acquire_info`, stores 6 at +0 of the record, calls `build_router_invent_info` and `sndrv_attach`,
  sets `p_routertick` from `router_poll_ticks` and returns the write's result. Other board types call `cmn_err` level 4
  "Incorrectly jumpered router board". Inferred: register 0 and 0x18 meanings, from the masks and the check on register 0's low nibble.
- `log_tstamp_vevent` (`IP27/unix` at 0xc000000000238df0,
  1168 bytes) appends a time-stamped trace record to the calling processor's event buffer. It takes the event code in `a0`, the
  data pointer in `a1` and the data length in `a2`. It finds the processor's record through `pdaindr` and the halfword at
  0xffffffffffffc420, and branches on the word at +0x310 of that record: zero selects the shared-buffer path (which does nothing when the pointer at +0x288 is
  null), nonzero the plain ring described last. The shared-buffer path reserves ceil((len + 15) / 48) + 1 48-byte slots with `atomicAddWithWrap` on the shared
  index, and gives up (counting a lost event) when the slots exceed the buffer's size at +0x14 or when a slot in the way is still in use
  (first word nonzero). It copies the data into the slots with `ovbcopy` (splitting at the buffer end), and sets the record's
  timestamp at +8 to the doubleword at `0x9200000001030100` (the Hub real-time counter): when the slot after the new run is
  occupied and has an earlier stamp than the counter it uses that stamp minus one so records stay in order. It stores the
  slot count minus one in the halfword at +6 and the code in word 0, adds the slot count to the buffer's fill counter at +4 and, when
  the fill reaches the threshold at +0x18, an enabler at +0x28 is nonzero, the code is not 0xea62, the processor is not in an
  interrupt (byte at -0x3fae of the process page) and the level is not profiling (`getsr`, `issplprof`), it raises the level with
  `spl1`, decrements the counter with `compare_and_dec_int_gt` and wakes a reader with `sv_signal`. The plain path stores 40-byte
  records: the first holds code, stamp and the first 32 data bytes, each continuation holds code 0xf619 and 20 bytes. It returns nothing.
  Inferred: the buffer field names and what the +0x310 mode word stands for, from the two paths' structure.
- `mlreset` (`IP27/unix` at 0xc0000000000260e0,
  1056 bytes) is the machine-level start-up routine each processor runs before the rest of the kernel; `a0` is nonzero on a
  processor other than the boot one, which skips the node and memory set-up. Every processor first clears the four
  performance-counter pairs of its core with `r1nkperf_control_register_set` and `r1nkperf_data_register_set` (counters 0 and
  1; counters 2 and 3 as well when the processor revision register read by `get_cpu_irr` shows a part whose bits 15:8 are 0xe
  or 0xf), and at the end sets the branch-prediction mode from the tunable at `gp - 0x7714` (0 `branch_prediction_on`,
  1 `branch_prediction_fwd_not_taken`, 2 `branch_prediction_off`, 3 `branch_prediction_taken`; any other value on the boot processor
  prints "WARNING: Illegal value for r10k_bpmode"), bumps a counter when the revision's bits 15:8 equal 9, and calls `flush_tlb`
  (2) and `flush_cache`. On the boot processor it records the node number from `get_nasid`, calls `set_master_bridge_base`,
  reads the first widget's identification through the `0x9600000000000000` window to find the console I/O chip and calls
  `ioc3_mlreset`, then `nvram_baseinit`, `is_fine_dirmode`, `cpu_node_probe` (asserting a positive node count, source line 0x119, and a
  positive count again at 0x11c; it stores them with a processor mask built as `0xffffffffffffffff >> (64 - count)`),
  `getcpuid`, `get_cpu_cnode`, `setup_replication_mask` and checks that the master node equals `get_nasid` (assertion, line
  0x12e). For each node it stores into the node alias `0x9200000001800000 + (nasid << 32)` the doubleword `PI_REGION_PRESENT` (+0x18)
  = the region mask word ORed with 1 and `PI_CALIAS_SIZE` (+0x28) = 2, and zeroes the doubleword at +0x190 of the I/O block alias
  `0x9200000001c00000`. It then initialises `hub_mask_lock`, moves the boot processor's mask when it is not processor 0,
  and calls `iograph_early_init`, `mem_init`, `hubdev_init`, two static routines (0xc000000000027510 and 0xc00000000002741c), clears two
  flag bits (0x5000) in two kernel flag words, `verify_snchip_rev`, `he_arcs_set_vectors` and `intrgroup_init`. It returns nothing.
  Inferred: the names of the registers at +0x18, +0x28 and +0x190, which `hub_dmatimeout_kick` and `memory_iscalias` use under those names.
- `mgras_attach` (`IP27/unix` at 0xc000000000376fdc,
  1048 bytes) attaches one MGRAS graphics board found on a Crosstalk widget. It takes the widget's vertex in `a0` and returns
  nothing. It reads the widget identification (`xwidget_info_get`, `xwidget_info_id_get`, `xwidget_info_master_get`) and the
  master node (`master_node_get`, then the NASID from `compact_to_nasid_node`), reads the doubleword at offset 0 of
  `0x9200000001e00000 + (node << 32)` (`NI_STATUS_REV_ID`) and calls `cmn_err` (level 4) with the string "INCOMPATIBLE HARDWARE"
  if its bits 7:4, the chip revision, are below 4. It takes `GfxBoardInitSema` (`psema`, 0x19), makes the character device `mgras`
  (`hwgraph_char_device_add`) and maps the board's first 0xc00000 bytes with `xtalk_piotrans_addr` (offsets 0 and 0, length
  0xc00000). It searches the three 0x58-byte slots of `MgrasBoards` for one with that mapping, else for a slot whose widget number
  (word +0x24) matches and whose node is in the same module and on the same crossbow (`get_module_id`, `get_node_crossbow`);
  without a match `cmn_err` is called, and with one it stores the node (+0x50) and mapping (+0x0) in the slot. It records the master
  id in the byte at +0x7d4 and the vertex in +0x7d0 of the board record, calls `nic_hq4_vertex_info` and a static lookup, and releases the
  semaphore (`vsema`). It then allocates four interrupts on the widget with `xtalk_intr_alloc`, using a duplicated device
  descriptor: the first one in its default form (record +0x7e0), the second with the target CPU copied from the first (+0x7e8), the
  third with flag bit 0 set (+0x7f8) and the fourth with the descriptor's software level set (+0x7f0), saves their vectors as
  halfwords at +0x800, +0x802, +0x804 and +0x806 (`xtalk_intr_vector_get`) and connects them with `xtalk_intr_connect` to
  `MgrasGeneralInterrupt` (+0x7e0), `mgras_hq4_lowater_intr` (+0x7e8), `MgrasRetraceHandler` (+0x7f0) and `MgrasHQ4ErrInterrupt`
  (+0x7f8). A last static routine finishes the board record. Inferred: the slot-matching rule's purpose, since the
  `get_module_id` and `get_node_crossbow` comparison was read in the decompiled form only.
- `hub_ioerror_handler` (`IP27/unix` at 0xc000000000027c50,
  1028 bytes) is the Hub's entry point for a PIO error reported against a widget. It takes the node vertex in `a0`, the error kind in `a1`,
  a caller-supplied word in `a2` and the error record in `a3`. It fetches the node record from the vertex label `_node`
  (`hwgraph_info_get_LBL`) and its NASID from the halfword at +0xa. Kind 9 returns 9, kind 10 goes to `hub_xp_error_handler` with kind 10,
  and any other kind but 5 and 6 returns 4. Kind 6 takes the widget number from the halfword at +0x6 of the record: widget 1 (the Hub's own
  port) goes to `hub_ioerror_local`; another widget goes to `hub_xp_error_handler` when `is_widget_pio_enabled` is true, otherwise
  it prints the "No outbound widget access - " dump with `ioerror_dump` when `error_state_get` is 3 and returns 0. Kind 5 first works
  out which widget the failed address belongs to: an address (the doubleword at +0x30 of the record, masked with
  `0xf9ffffffffffffff`) outside the `0x9000000000000000` to `0x9000010000000000` range uses the address in +0x10, where bits 31:29 select a
  small window; window 0 gives the widget from bits 27:24 and an offset of the low 24 bits, and window 1 to 7 reads the doubleword at
  `0x160 + 8 * (window - 1)` of the I/O block alias `0x9200000001c00000 + (node << 32)` and takes the widget from its bits 11:8 and the base
  from its low five bits times 0x20000000; a physical address in the Hub node-alias ranges (`0x92000000e0000000`,
  `0x920000000a000000`, `0x9200000020000000`, `0x9200000100000000`, each plus the node shifted by 32) is mapped to a widget through the
  six-entry table of the node record (`xtalk_pio_target_get`, `xtalk_pio_xtalk_addr_get`), and the flags are set to
  0x41000000. A kind-5 record whose flag bit 25 is clear returns 5. Then widget 1 goes to `hub_ioerror_local` and others as for kind 6. A
  result of 8 from any handler prints "Unable to handle IO error: hardware graph not setup" with `printf`. Inferred: the kind numbers
  5, 6, 9 and 10 as read and write errors, from the shared dump text, and the decoded windows from the register layout the code assumes.
- `per_hub_init` (`IP27/unix` at 0xc000000000026acc,
  1000 bytes) initialises one node's Hub once, when the first processor of the node starts; `a0` is the compact node number. It sets the
  node's bit in a started mask (word at `gp + 0x938`, under `hub_mask_lock` at `gp + 0x948`); a later processor of the same
  node waits until the node's bit in the done mask (`gp + 0x940`) is set and returns. The first one stores the chip revision from
  `get_hub_chiprev` into +0x49b8 of the node record and, for each of the two slices whose processor `cpu_enabled` reports as absent,
  stores 0xf into the LED register of that slice (`MD_LED0` or `MD_LED1`, `0x9200000001a20050 + 8 * slice`) or, when the byte at -0x3add of the process page is nonzero,
  `0x9200000001a20080 + 32 * slice`. When the word at `gp + 0x914` is nonzero it sets 0xffff00000000 in the NI alias doubleword at +0x18 and
  clears bit 18 of +0x110 (`0x9200000001e00000` alias), and writes `0x900` (after clearing bits 11:8) into the NI age registers at
  offsets 0x600500 through 0x600538 of the node alias `0x9200000001800000`; with the word zero it clears bits 11:8 of each. It writes the
  32-bit kernel variable at `gp - 0x75b0` (`0xfe` in the image, sign-extended to a doubleword) to offset +0xc8 of the memory block alias `0x9200000001a00000`, and for revision
  below 5 (or 5 with the tunable at `gp - 0x7718`) sets bits 12:8 of +0xe0 to 1. For revision below 6 it stores 2 to I/O block offset
  +0x200 and ORs 0x40 into +0x3a8 under the mask `0xffefffffffffff00`; for revision 6 it stores the variable at `gp - 0x75bc` to +0x200 and
  the variable at `gp - 0x75b8` ORed with the one at `gp - 0x75b4` shifted left 4 into +0x3a8. It then stores 0x1000 to +0x3c0 and
  0xff to +0x3b8, and calls `intr_reserve_hardwired`, `hub_error_init`, `install_eccintr`, `protect_hub_calias`, `hub_rtc_init`,
  `hub_migrintr_init`, `hub_setup_kick` and `hub_init_ifdr_war`. It stores 0xd0 to node-alias +0x30 and 0xd400 to +0x38 when the word at
  `gp + 0x914` is nonzero, 0xfe and 0xc000 when the word read through `0x9000000010000090` is nonzero, and 0x3012 to memory-block +0xa0. The
  last step sets the node's bit in the done mask under the lock. It returns nothing. Inferred: the register meanings
  (CRB timeout, scale factor, queue size, FIFO counts), which come from the hub table and the variable names; the unnamed +0xc8 and +0xe0.
- `tick_actions` (`IP27/unix` at 0xc0000000000461e0,
  976 bytes) is the per-tick housekeeping each processor runs from the clock interrupt; it takes no arguments and returns nothing. In
  order: it calls `ecc_log` when the byte at -0x38d0 of the process page is nonzero, always `tlb_tick_actions`, then tests the
  halfword at -0x3adc: bit 0 calls `kick_the_hub` and bit 4 (0x10) calls `hub_error_status_war`. When the processor number equals the one
  `cnodetocpu` gives for the node (one processor a node), it decrements the counter at +0x4d18 of the node record and calls
  `capture_hub_stats` when it reaches 0; unless the tunable at `gp - 0x727c` is set it also decrements the counter at +0x4d1c and calls
  `probe_md_errors` with the NASID from `get_nasid` when that reaches 0, then calls `memerror_sbe_intr` (1, NASID), and finally
  `sysctlr_check_reenable`. Separately, when the progress check is enabled (word at `gp - 0x7288`) and the countdown at -0x3850 reaches
  0 it reloads it from `gp - 0x7290` and scans the other processors (table entries of 16 bytes, skipping the caller and entries
  of -1): a processor whose timestamp at +0x5b8 of its record is nonzero and not later than the Hub real-time counter at
  `0x9200000001030100`, whose gap is not below the limit at `gp - 0x7298`, that is not flagged (byte +0x4f zero in the mode 1 case, and
  flag bits 0x50 of +0x48 clear), has its stall count at +0x7c8 incremented. On the first stall it looks for another processor whose
  byte +0x429 is set; if none does, it compares the gap with the limit at `gp - 0x7e70` and calls `cmn_err` (level 0xc) with
  "Process on cpu %d not making progress" and the processor number. When the progress word at -0x3848 of the caller's own page is set
  and the other check is off it calls `cmn_err` (level 0xd) with "!cpu now making progress". The strings and the counter at
  `gp - 0x7288` are read; nothing is written to a device register. Inferred: the role of each counter, from the called routines and
  the two messages; the exact stall conditions, which were read through the decompiler.
- `i2c_master_xmit_recv` (`IP27/unix` at 0xc00000000009b374,
  964 bytes) performs one combined write-then-read transaction on a node's I2C master. It takes the node number in `a0`, the 7-bit slave
  address in `a1`, the bytes to send in `a2` with their count in `a3`, a pointer for the sent count in `a4`, the receive buffer in `a5` with
  its length in `a6`, a pointer for the received count in `a7`, and on the stack a length-prefix adjustment (the word at 164(sp)), the
  argument handed on to `i2c_arb` (168(sp)) and a flag (the word after it). Both counts start at 0. It calls `i2c_arb`
  (node, that argument, 0); a negative result is returned unchanged and a result of 0 with the flag nonzero returns -10. It then works
  on two doublewords of `0x9200000001a20000 + (node << 32)`: the data register at +0x0 and the status register at +0x8. If any of status
  bits 1, 2 and 4 (mask 0x16) is set before it starts it returns -2 without writing. Every wait polls until status bit 7 (0x80) is clear
  and ends with -2 when a bit of 0x16 is set; the deadline is the stack argument plus 800/1000 of the Hub real-time counter read
  at entry (`0x9200000001030100`), compared with the same scaled counter on each pass. Once the address byte is written, every error
  return (-2, -3, -6, -7, -9) first stores 0xc2 to the status register. Order of writes: data `address << 1`, status 0xc5, wait (timeout
  -6; bit 3 of the status afterwards returns -3); for each byte to send, data = byte, wait (timeout -7), sent count + 1, stop sending
  early when status bit 3 is set; status 0x45, data `(address << 1) | 1`, wait (timeout -6; bit 3 set returns -3). Receive: status 0x40
  first when exactly one byte is wanted; for each byte, wait (timeout -9), status 0x40 when the index is the length minus 2, read the data
  register into the buffer, count it, and when the adjustment is not negative the first byte received plus it becomes the new length. Finally
  status 0x45, data 0xfe, wait (timeout -6) and return 0. The IRIX 6.5.7 I2C driver source names the part, a PCF8584 attached to the Hub, and its status bits: 7 pending-interrupt-not (clear when a byte has gone), 3 last received bit (set means no acknowledge), 4 bus error, 2 addressed as slave, 1 lost arbitration, 0 bus not busy; the stores 0xc5, 0x45, 0x40 and 0xc2 are start, repeated start, clear-ACK and stop control words (established; see Junk bus under Access sequences). Data 0xfe is the invalid address 0x7f shifted left, sent as a repeated start to leave the bus clear (source comment). The scaled deadline is in microseconds (800 ns tick, established; the source compares the same clock with a 250 microsecond constant).
- `hub_error_init` (`IP27/unix` at 0xc0000000000324f4,
  928 bytes) sets up the Hub's error reporting for one node; `a0` is the compact node number. It first calls `hub_error_clear`.
  On node 0 it allocates, for every node, a 0x1938-byte error log record (`kmem_zalloc_node`, flags 1) and a 0x40-byte count record
  (flags 0x101), with `assfail` on a failure (source line 0x9b). On the node that matches `get_compact_nodeid` it checks both
  records (lines 0xa4 and 0xa5), zeroes the log's first word, runs `recover_error_init` on the log's +0x1810 and +0x1890, and writes the
  PI error interrupt masks at `0x9200000001000408` (`PI_ERR_INT_MASK_A`) and `0x9200000001000410` (`PI_ERR_INT_MASK_B`): reading
  `PI_CPU_ENABLE_B` (+0x58) zero stores 0x1aaaaaa to A, else reading `PI_CPU_ENABLE_A` (+0x50) zero stores 0x1555555 to B, else it
  stores 0x16555aa to A and 0x9aaa55 to B. It then clears bit 21 of A and bit 20 of B by read-modify-write. When bit 1 of the
  halfword at -0x3adc of the process page is clear it zeroes the two status clear aliases at +0x448 and +0x468; for each present processor (`PI_CPU_PRESENT_A`
  at +0x40, `PI_CPU_PRESENT_B` at +0x48) it copies the error stack address from +0x418 or +0x420 into the log record (+0x1920 and +0x1910 for A,
  +0x1928 and +0x1918 for B), derives the stack size from +0x428 as `0x1000 << (code - 1)` (0 for code 0) into +0x1930, and when the
  two addresses agree above bit 7 adds that size to the B address and the stored copies. It connects the cause interrupt 6 to
  `hubpi_eint_handler` with `cause_intr_connect` (a failure calls `cmn_err` level 0x14 "hub_error_init: cause_intr_connect failed on %d").
  Processors on other nodes only write 0 to the node-alias doublewords at +0x408 and +0x410. For every node it calls
  `hubii_eint_init` and `hubni_eint_init`; node 0 also initialises the global lock `error_dump_lock` and sets two words. Last it
  stores 12000 (0x2ee0) at +0x4d1c of the node record. It returns nothing. Inferred: the log field names, from the later users.
- `hubiio_crb_error_handler` (`IP27/unix` at 0xc000000000034a30,
  896 bytes) walks a node's fifteen I/O-interface CRB entries after an error interrupt and disposes of the ones that failed. It takes an
  error-context argument in `a0` and the node record in `a1` (NASID as the halfword at +0xa, entry lock at +0x31c) and returns the number of
  entries it handled. It takes the lock with `mutex_spinlock_spl` at level `spl7`. For each entry `i` = 0 to 14 it loads word A at
  `0x9200000001c00000 + (nasid << 32) + 0x20 * i + 0x400` and skips the entry unless bit 50 of A is set. Then it loads B (+0x408) and
  C (+0x410). When bit 48 of C is set, or when the command in bits 32:30 of B is not 1 or 5, or the type in bits 42:41 is not 1 or
  2, the entry is a processor-side error: it builds a record (flags 0xc1000000, the address from A bits 39:2 shifted left 2, the number
  from A bits 48:45, the access class from bits 54:52), requires A bits 44:40 to be in 0x10..0x17 when A bit 0 is set (`assfail`, source
  line 0x70c) and then, depending on A bit 55 and on the class in bits 54:52 (an 8-entry table at 0xc00000000140aff0 sends classes 0 and 5
  to 7 to the "Fatal %s on hub : %d" path and 1 to 4 to the "%s on hub cnodeid: %d" path), calls `cmn_err` and `sn0_error_dump`; a class of
  8 or more dumps and calls `cmn_err` level 0. Bits 49 and 51 of A call `cmn_err` level 0 with "Xtalk Packet with error bit set to hub %d" and
  "Uncorrectable data error detected on data from Craylink to node %d". Otherwise (a BTE entry) it passes the
  BTE flag from B or C to `bte_crb_error_handler`, frees the entry with `hubiio_crb_free`, and counts it. After the last entry
  it releases the lock with `mutex_spinunlock` and returns the count. Inferred: the field names, from the matching `dump_crb`
  decode, and which message belongs to which class; the table was read as addresses only.
- `kf_hub_analyze` (`IP27/unix` at 0xc0000000001540cc,
  876 bytes) is the Hub step of the post-crash fault analysis. It takes an optional pointer to a 21-word fault record in `a0`. With a
  null pointer it counts the CRB entries of the current node (word B at `0x9200000001c00000 + (current_nasid << 32) + 0x20 * i + 0x408`
  for i = 0 to 14, twice) whose command field (bits 29:25) is 0xb or 6, and when all 30 reads qualify and the pointer at +0x48 of
  `kf_conf_tab` is nonzero it stores the larger of 0x55 and the byte it points to (twice, to the same byte). With a record it saves a
  copy on the stack, clears its word +0x14, sets word +0x8 to 0x109, and when the byte at `kf_conf_tab` +0x48 is 'U' it also
  logs a second record (0x126, with that byte) with `kf_guess_put` and prints the slot name through `get_slotname` and `ip27log_printf` (level 2); a
  byte that is not 'U' is stored into the record (byte +0x30) and put; a nonzero pointer at +0x128 puts another record (0x125, the
  word it points to) and restores the first copy. It then runs `kf_pi_analyze`, `kf_md_analyze`, `kf_ii_analyze` and `kf_ni_analyze` in
  that order, each only when the previous returned 1, and finally restores the caller's record. It returns nothing. Inferred: the
  purpose of the byte 'U', since only its comparison and the log text were read.
- `dump_hub_registers` (`IP27/unix` at 0xc00000000021a300,
  828 bytes) walks a built-in table of Hub register ranges for every node and hands each 16 KiB page of the node alias to an output
  routine; it takes no arguments and returns 0, or the nonzero result of that routine. The table (0xc00000000146cc98) holds 27 pairs
  of first and last offsets ending at -1: `0x0-0x430`, `0x440`, `0x450`, `0x460`, `0x470-0x4b8` (processor interface), `0x200000-0x200040`,
  single registers at `0x200050`, `0x200060`, `0x200070`, `0x200080`, `0x200090-0x2000a8`, `0x2000b0-0x2000e0`, `0x210000-0x210038`,
  `0x220000-0x2200f8` (memory), `0x400000-0x400008`, `0x400020`, `0x400100-0x400200`, `0x400300-0x400340`, `0x400388-0x4003c0`,
  `0x400400-0x4005d8`, `0x410000-0x410028`, `0x420000-0x420028`, `0x430000-0x430008` (I/O), `0x600000-0x600310`, `0x600400-0x600538`,
  `0x608000-0x608008` and `0x638000-0x638178` (network). It first fills a 16 KiB stack buffer with the pattern
  `0x5555555555555555` (that fill is repeated whenever the buffer is flushed), calls `get_nasid`, and for each of the `numnodes` nodes
  loads each doubleword from `0x9200000001800000 + (nasid << 32) + offset` (read through the `compact_to_nasid_node` table) and stores
  it into the buffer at `offset & 0x3ff8`, so the buffer mirrors one 16 KiB page. When the next offset leaves the current page or
  block (bits 23:20 or 19:14 change) or the table ends, it calls the static routine at 0xc000000000219c48 with the
  page's address, the buffer, length 0x4000 and a flag of 0x200, and refills the buffer. A nonzero result is returned at once. Every
  read is a doubleword load from the node alias; none is written. Inferred: the output routine's purpose (writing a dump) and that the pattern marks registers that were not read; the static routine at 0xc000000000219c48 would settle both when read.
- `get_matching_spool_addr` (`IP27/unix` at 0xc000000000034668,
  808 bytes) searches the Hub's error spool for an entry that matches a faulting address. It takes two output pointers in `a0` and `a1` (the
  entry's two words), the address in `a2`, the byte length in `a3` and a type filter in `a4` (2 means any). It returns 0 for no match, -1
  for a spool-read error, 1 for a match on a processor-interface cache error and 2 for a match on a processor error word. It loops on
  `hubpi_spool_get_next`: result -1 returns -1; 1 matches when the address `(word0 >> 31) * 128` plus either `a3` (a single line when
  `a3` is 0x80 or more) covers `a2`, and `a4` is 2 or equals bit 12 of word 0; 2 matches when `(word0 >> 25 & 0x1fffffffff) * 8`
  plus `a3` (or 8 when `a3` is below 8) covers `a2` and `a4` is 2 or equals bit 42 of word 1; any other result calls `cmn_err` level 0x14 with
  "Unknown spool type %x". A non-match goes through `huberror_process_stack_entry` (a nonzero result outside a dump panics: `in_dump_mode`, `kl_panic_setup`,
  then `cmn_err` level 0x12 with "%s. PhysAddr 0x%x", the string from `hub_rw_err_info`) and the loop continues. When the spool is empty
  (`hubpi_spool_get_next` returns 0) and bit 1 of the halfword at -0x3adc of the process page is set it also checks the processor's two live
  registers, selected by the byte at +0x520 of its record (0 uses `0x9200000001000430` and `0x9200000001000440`, else
  `0x9200000001000450` and `0x9200000001000460`): when the first has bit 63 set and its field `(w >> 25 & 0x1fffffffff) * 8` covers the
  address it returns 2 with both words stored through the output pointers. Inferred: the register names at those four offsets, since only
  the select byte and their use as address and status words were read.
- `hub_piomap_alloc` (`IP27/unix` at 0xc00000000003b5a0,
  792 bytes) reserves a window through which a processor can reach a range of a Crosstalk widget's address space. It takes the widget vertex in
  `a0`, the device number in `a1`, the Crosstalk address in `a2`, the byte count in `a3`, the smallest acceptable count in `a4` and flags in `a5`
  (bit 0 reserved window, bit 1 may wait together with bit 0, bit 3 changes the access attribute). It reads the widget number
  (`xwidget_info_id_get`) and master (`xwidget_info_master_get`) of the vertex, finds the master's record from its `_node` label
  (`hwgraph_info_get_LBL`), and returns 0 when `a3` is below `a4`. A request whose address plus count fits below 0x1000001 (16 MiB)
  needs no register: it returns the small-window record at +0x10 of the 0x30-byte entry for the widget (index `widget & 0xff`) and, when
  flag bit 3 is set, ORs 0x3800000000000000 into the entry's word at +0x28. Larger requests must fit within one 512 MiB window
  (`(a2 & 0x1fffffff) + a3` below 0x20000001) or return 0. Under the node lock at +0x318 (`mutex_spinlock`) it scans the six large-window
  records (0x30 bytes each from +0x328): a valid one (flag bit 0 of word +0x350) that is reserved (bit 2), has the same upper
  address bits (`a2 & 0xffffffffe0000000`) and widget is reused; a free one is taken, and with flag bit 0 the reserved-window count at
  +0x320 may not exceed 5 (else the call fails). To take a free slot it writes `((widget & 0xf) << 8) | (a2 >> 29 & 0x1f)` to the
  doubleword at `0x160 + 8 * slot` of the I/O block alias `0x9200000001c00000 + (nasid << 32)`, stores the address, widget, the window's
  Hub address `0x9200000020000000 + slot * 0x20000000 + (nasid << 32)` (ORed with 0x3800000000000000 when flag 3 is set), the
  slot number (byte +0x34e), bumps the use count (halfword +0x34c) and marks the record valid (and reserved when flag 0 is set).
  When every slot is in use it fails if flags 1 and 0 are both clear, else waits on the semaphore at +0x310 (`sv_wait`) and rescans. The
  lock is released on every path (`mutex_spinunlock`). It returns the record's address, or 0. Inferred: the field names; the
  `0x3800...` bits' role as an access attribute, from their being set only for flag bit 3.
- `llp_pfail_intr` (`IP27/unix` at 0xc00000000003e424,
  792 bytes) handles the network-link power-fail interrupt on the processor that owns the node's router link; it takes no arguments and
  returns nothing. It scans the module table (`modules`) with a static lookup for the entry whose processor equals the calling one (one
  entry only when the byte at -0x3add of the process page is set); without a match it takes the delay-only path. It reads router
  vector 0, offset 0 (`vector_read`) and calls `llp_pfail_barrier`. When it found its entry it waits 100 microseconds and then: if the
  low nibble of the vector word is 0 and the byte at -0x3add is set, it reads `NI_DIAG_PARMS` (+0x600110) by `vector_read`, sets bit 12 (when the
  kernel's link-speed variable at `gp + 0x9b0` is 8) or clears it, writes it back with `vector_write`, does the same to the local
  alias doubleword at `0x9200000001600110`, waits 100 microseconds and stores 2 into `NI_PORT_RESET`
  (`0x9200000001600008`); if the nibble is 1 it also reads the neighbouring router's vector 6 (`vector_read` with port 6), and when that nibble is 1
  too it sets bits 14:12 (speed 8) or clears them in offset 0x30 of each of the two vectors with `vector_write`, waits, then writes 0xe to offset 8 of
  both vectors; any other nibble only waits 100 microseconds. Without an entry it waits 300 microseconds. Finally it busy-waits while bit 37
  (`0x2000000000`) of the doubleword at `0x9200000001608088` (`NI_PORT_ERROR_CLEAR`) stays set, reading it repeatedly. Inferred: the offsets 0x30 and 8 of
  the router vectors, which are named in the router entries elsewhere, and the meaning of nibble 0 and 1, from the comparisons.
- `counter_intr` (`IP27/unix` at 0xc0000000000457a0,
  728 bytes) is the handler for the processor's compare-counter (clock) interrupt; `a0` is the saved exception frame. When bit 5 (0x20) of
  the trace-flag doubleword at -0x3d80 of the process page is set it logs trace events 0x6c at entry and 0x65 (with 0x6c) at exit through
  `log_tstamp_event`. If the word at -0x3960 is nonzero it calls `frs_handle_counter_intr` and leaves. Otherwise it asks
  `hwperf_overflowed_intr` whether a hardware performance counter overflowed; if so it runs `l2_sbe_intr` when `l2_sbe_check` has a
  nonzero low byte (returning without more work when bit 0 of `l2_sbe_check` is then set) and `hwperf_intr` with the frame, and returns. A
  clock tick (flag bit 6 of the word at -0x3fb8 clear) measures the interval since the previous one, from the Hub real-time counter at
  `0x9200000001030100` against the stored stamp at -0x3a48, and once `lbolt` exceeds 1000 it records the counter minus compare lag
  (`get_r4k_counter` minus `_get_compare`) as a maximum at -0x3a34, a count at -0x3a38 and a sum at -0x3a40. When the interval is at
  least the warning limit (`counter_intr_warn_cycles`, or `counter_intr_warn_period * 0x1312d0 / 2` when the period is 1 to 255), the
  interval is a lost-interrupt candidate: unless the compare value at -0x3a9c is `-0x10000000` or the per-processor flag in the table at
  `0xc0000000014de510` + 0x10 + 4 * processor is already set, it calls `cmn_err` (level 4, or 0 when `counter_intr_panic` is set) with
  "Probable lost interrupt!" and the interval in 0x1312d0-cycle units, the frame's words at +0x120 and +0xf0 and a
  string that adds "Probably caused by splhi or spl7 delaying the interrupt" unless the interval is within two units of
  `0x10c6 / (word at -0x38c0)`. It then stores the new stamp, clears the processor's flag, calls `resetcounter` with the compare value
  at -0x3a9c and `clock`. A tick with flag bit 6 set only calls `resetcounter`. The constant 0x1312d0 is 1,250,000 counts, one second at the established 1.25 MHz Hub counter, so the interval is in
  seconds and the warning limit is half a second per unit of `counter_intr_warn_period` ([real-time-counter.md](real-time-counter.md#counter-and-rate)).
- `hubpi_eint_handler` (`IP27/unix` at 0xc000000000032b28,
  728 bytes) services the Hub's processor-interface error interrupt on the processor that took it; it takes no arguments and returns nothing.
  It first calls `check_ni_errors` and, when that finds a network error, `hubni_error_handler` with the label "PI interrupt" and 1. It reads
  `PI_ERR_INT_PEND` (`0x9200000001000400`) and the mask of the processor's slice (the byte at +0x520 of its record: 0 reads
  `PI_ERR_INT_MASK_A` at `0x9200000001000408`, else `PI_ERR_INT_MASK_B` at `0x9200000001000410`) and ANDs them. If any of the bits 0xcfff00
  (8 to 19 and 22 to 23) is set it calls `enter_panic_mode`, `cmn_err` at level 0x14 (the warning level with the processor location added) with "Fatal PI error interrupt received" and then `kl_panic` with the same text. Bit 24
  calls `log_md_errors` with the NASID from `get_nasid`. Then for each of three pairs of spool bits it tests the processor's own bit (A with slice 0, B
  with slice 1): bits 1 or 0 (spool count), 7 or 6 (write-response write error) and 5 or 4 (write-response timeout): a hit calls
  `process_error_spool` and stores the bit's mask back to `PI_ERR_INT_PEND` to clear it (2 or 1, 0x80 or 0x40, 0x20 or 0x10). Bit 21 or 20
  (0x200000, 0x100000) set calls `cmn_err` level 0x14 with "Unexpected UCE error interrupt. int pend 0x%x" and then stores the bit to `PI_ERR_INT_PEND` to clear it; bit 3 or 2 (8, 4) calls
  `cmn_err` level 0x14 with "Spurious message intr, likely partition reboot" and clears the bit the same way. The 6.5.7 source panics on the spurious-message bit unless a write-buffer workaround is built in; the shipped 6.5.30 kernel warns and clears. With nothing pending it returns. Established: the order of
  the checks and each constant. Inferred: that the stores are write-one-to-clear, from their using the handled bit as the value.
- `migr_refcnt_init` (`IP27/unix` at 0xc00000000026c940,
  724 bytes) allocates the page-migration reference-count storage of one node; `a0` is the compact node number and the result is 0, or 1
  when an allocation fails. It runs only when the node's record (+0x4958) shows it has memory and, when it names a master processor
  (halfword +0x4956, not -1), that processor's record flag 4 of the halfword at +0x524 is clear; otherwise it falls through to
  return. It sums `slot_getsize` over the 32 memory slots of the node, gets `numnodes * sum * 32` bytes with `kmem_contig_alloc_node`
  (alignment 0x10000, flag 1), zeroes them with `blkclr` and allocates a 0x100-byte table of 32 pointers with `kmem_alloc_node`
  (flag 1). Each pointer is zero for an empty slot, else the next piece of the block, advanced by `numnodes * slot_size * 32`
  bytes, with an `assfail` (source line 0xe5) when the cursor ran past the block's end. It stores the pointer table, the block, the block size
  and `sum * 4` at +0x28, +0x30, +0x38 and +0x40 of the migration record that the node record's first word points to. It then sets bit 63 of
  `MD_MIG_VALUE_THRESH` (offset +0x38 of `0x9200000001a00000 + (nasid << 32)`), first writing the word at +0x10 of that same record ORed with bit 63
  and then ORing bit 63 in again. If a block or table allocation fails it frees the block with `kmem_contig_free` and zeroes the four fields,
  returning 1. Inferred: the field names, from the layout, and that +0x10 is the threshold value the routine writes.
- `log_tstamp_event` (`IP27/unix` at 0xc000000000238b24,
  716 bytes) appends one fixed-size time-stamped trace record to the calling processor's event buffer. It takes the event code in `a0` and
  four data words in `a1` to `a4`. It finds the processor's trace record through `pdaindr` and the halfword at 0xffffffffffffc420 and
  branches on the word at +0x310: nonzero writes into a plain ring (position at +0x300, ring from +0x2f8 to +0x308, 48-byte slots): the
  next slot is the current one plus 0x30, or the ring start when the current one is at or beyond the end, and the old position's slot
  gets the Hub real-time counter (`0x9200000001030100`) at +8, the four words at +0x10, +0x18, +0x20 and +0x28 and the code at +0 (stored last); it
  returns. Zero uses the shared buffer whose pointer is at +0x288 (nothing happens when it is null; a nonzero first word of that
  buffer's header is incremented as a lost-event count). It takes a slot with `atomicIncWithWrap` on the header's index (+0x8) and the
  size at +0x14, loses the event (increments the header's first word) when the slot's first word is already nonzero, and otherwise
  stores the four words at +0x10 to +0x28 and a timestamp at +0x8: the current counter, or, when the next slot is occupied and
  carries an earlier stamp, that stamp minus one. It zeroes the halfword at +6, writes the code, adds 1 to the header's fill word
  (+0x4) and, when the fill is at or above the threshold at +0x18, the enabler at +0x28 is nonzero, the code is not 0xea62 and the byte at
  -0x3fae of the process page is 0, raises the level (`getsr`, `issplprof`, `spl1`) and, if the counter at +0x28 decrements through
  `compare_and_dec_int_gt`, wakes the reader with `sv_signal`; it restores the level with `splx`. It returns nothing.
  Inferred: the buffer's field names and that +0x310 selects between two buffer kinds, from the two code paths.
- `cont_nmi_dump` (`IP27/unix` at 0xc000000000044d8c,
  712 bytes) is the continuation of the non-maskable interrupt handler that produces a crash dump; it takes no arguments and does not
  return. It gets the processor number (`getcpuid`) and pins that processor's per-processor area with `wirepda`. When the tunables
  `r10k_intervene` and `r10k_progress_nmi` are both nonzero and the flag halfword at -0x3832 is set, it saves the processor's
  frame with `nmi_cpu_eframe_save` and reports a "Progress intervention" through `cmn_err`: level 6 with the process name, pid, EPC and
  status when bits 4:3 of the saved status word (+0xf8) equal 2 (user mode), else level 8 with "Progress intervention in kernel mode EPC
  0x%x (sr 0x%x)" and the EPC at +0x158. Otherwise it calls `enter_panic_mode`, clears the byte at -0x3fad, sets the byte at -0x3fb1
  to 1 and enters a wait loop of up to 1500 passes (0x5dc) of `us_delay(10000)`, ending as soon as every node's word at +0x5168 is nonzero. On
  pass 1000 it forces the processors that have not reported: for each node whose word is still zero it sets the bit of each of that node's
  processors in the mask at 0xc0000000014de4f0 + 0x10 and stores 1 into the node-alias doubleword
  `0x9200000001800000 + (nasid << 32) + 0x70 + 8 * slice` (the PI NMI register of that slice), starting at the node's first processor and
  covering its processor count. After the loop it runs `nmi_eframes_save`, `sn0_error_dump` and `cmn_err` level 0 with "User requested
  vmcore dump (NMI), cpu %d handling" and the processor number, which does not return. Inferred: that offsets 0x70 and 0x78 are the PI
  non-maskable-interrupt registers, from the public header names and the way the loop uses the slice number as the index.
- `hubpi_spool_get_next` (`IP27/unix` at 0xc000000000033dac,
  680 bytes) takes the next entry from the Hub processor interface's error spool (the memory stack the Hub fills with error words), or,
  when the spool is empty, reads the live error registers. It takes two output pointers in `a0` and `a1`; it returns 0 for nothing, 1 for a
  spool entry and 2 for registers read directly. It raises the level with `spl7`, finds the node's error log record (`kl_error_log` indexed
  by the node halfword at -0x3be2 of the process page) and the processor's slice (byte +0x520 of its record); a missing record
  or a zero read pointer at record +0x1910 + 8 * slice returns 0 after `splx`. With the read pointer (+0x1910 + 8 * slice) equal to the write
  pointer (+0x1920 + 8 * slice) the spool is empty, so it reads `PI_ERR_STATUS0` (offset 0x430 for slice 0, 0x450 for slice 1) into `*a0`
  and the second status register (0x440 or 0x460) into `*a1` from `0x9200000001000000`; if bit 1 of the halfword at -0x3adc is clear and
  bit 63 of `*a0` is clear it returns 0, and if bit 63 is set it stores 0 to the status clear alias (0x448 or 0x468). It then stores the
  value of the stack address register (offset 0x418 for slice 0, 0x420 for slice 1) into the write pointer; with bit 1 of the halfword clear it
  calls `klsave_spool_registers` (the two words, 2) and returns 2, and with it set it re-compares the pointers and returns 0 if they are
  equal. A nonempty spool reads one doubleword from `0x9600000000000000 | (nasid << 32) | read pointer` into `*a0`, advances the read pointer by
  8, wraps it by subtracting the stack size at record +0x1930 when the new pointer is aligned to it, and returns 1. The level is restored
  with `splx` on every path. Inferred: the register names at offsets 0x430 to 0x468, which the register table above gives under those names for this
  routine's uses; the meaning of bit 1 of the halfword at -0x3adc, which is only tested.
- `i2c_master_recv` (`IP27/unix` at 0xc00000000009b0cc,
  680 bytes) reads bytes from an I2C slave through a node's I2C master. It takes the node number in `a0`, the slave address in `a1`, the buffer in
  `a2` and its length in `a3`, a pointer for the received count in `a4`, a length-prefix adjustment in `a5`, the argument for
  `i2c_arb` in `a6` and a flag in `a7`. The count starts at 0; `i2c_arb` (node, `a6`, 0) returning negative is passed on, and 0 with the flag nonzero
  returns -10. The registers are the data register at +0x0 and the status register at +0x8 of `0x9200000001a20000 + (node << 32)`; a status
  with bit 1, 2 or 4 (mask 0x16) set before the start returns -2 with no write. It writes `(address << 1) | 1` to the data register and 0xc5 to
  the status register, then waits for status bit 7 (0x80) to clear (timeout -6, error bits -2, bit 3 set afterwards -3), the deadline being the
  `a6` value plus 800/1000 of the Hub real-time counter (`0x9200000001030100`) read at entry. When exactly one byte is wanted it writes
  0x40 to the status register first; for each byte (none when the length is zero or less) it waits (timeout -9), writes 0x40 to the status register
  when the index is the length minus 2, reads the data register into the buffer, counts it, and when `a5` is not negative makes the first byte
  received plus `a5` the new length. It ends with status 0x45, data 0xfe and a final wait (timeout -6), returning 0. Every error return after
  the data write first stores 0xc2 to the status register. Established; the bit meanings are those of the write-then-read routine above (PCF8584 status and control words).
- `intr_connect_level` (`IP27/unix` at 0xc0000000000383ec,
  668 bytes) connects a handler to one Hub interrupt level of a processor and unmasks it. It takes the processor number in `a0`, the
  level in `a1` (it is passed by address to a static routine, which may change it), and four handler words in `a2` to `a5`. A static
  routine at 0xc000000000038390 resolves the processor and level to the node's interrupt-table record, the pointer to the processor's
  mask word and the group (0 for levels below 64, else 1). Under the record's lock at +0x1e00 (`mutex_spinlock_spl`, level word at
  +0x1e08) it looks at the flags word of the level's 0x30-byte entry (+0x122c): it proceeds only when bit 0 (reserved) is set and bit 1
  (connected) is clear. Then it stores into the level's 0x48-byte entry (record + level * 0x48): the words from `a4` at +0x0, `a5` at +0x8
  and `a3` at +0x10 and the halfword from `a2` at +0x38; sets flag bit 1; writes `level + group * 0x40` to
  `PI_INT_PEND_MOD` (+0x90 of the node alias `0x9200000001800000`, node taken from the processor's record halfword at +0x422); ORs
  `1 << level` into the processor's mask word; bumps the per-slice count at `record + 0x1e18 + 4 * slice`; when entry flag bit 8 (0x100) is
  set it sets bit 9, stores the processor number at +0x40 of the entry and, if the word at +0x1e20 is nonzero, calls a static routine at
  0xc00000000003a4e8 with the entry, the node, the level and the `a2` value; and finally writes the mask word to the node alias
  doubleword `PI_INT_MASK0_A` (+0xa8) or, for group 1, `PI_INT_MASK1_A` (+0xb0), plus 16 bytes per slice. It releases the lock
  with `mutex_spinunlock` and returns 0 after a connection; the value it returns when the level is not reserved or already connected was not
  read. Inferred: the handler field assignment, since the stored words are only consumed by the dispatcher; the group rule, from the
  literal 64 and the two mask registers.
- `kf_memory_bank_disable` (`IP27/unix` at 0xc00000000015361c,
  660 bytes) records in the boot-environment variables that one memory bank of a node is to be disabled at the next start. It takes the
  bank number in `a0` and the node number in `a1`, and returns 1 when it set the variables and 0 otherwise. It reads the doubleword at +0x18 of
  `0x9200000001a00000 + (node << 32)` (`MD_MEMORY_CONFIG`) and, when `get_nvreg` (0x3884) returns the character 'y', converts it with
  `translate_hub_mcreg`. It reads six variables with `ip27log_getenv`: the disabled-size string, the disable-reason string, the disabled
  bank mask, the memory size, the memory mask and the swap-bank flag; any read that fails (negative or, for the later ones, nonzero)
  returns 0. For bank 0 it first compares the swap-bank value with the empty string: a difference returns 1 unchanged, and the
  memory-size string's third character not '2' (or its first character '0') returns 0. It formats the bank number with "%d" and
  appends it to the disable-mask string when `strstr` does not find it; turns a reason character '0' of that bank into '3'; stores
  `'0' + ((config >> (3 * bank)) & 7)` into that bank's character of the size string; writes the size, reason and mask variables back with
  `ip27log_setenv`; and for bank 0 also sets the swap-bank variable to "2". Inferred: the variable meanings, from the variable strings ("DisableMemSz",
  "MemDisReason", "DisableMemMask", "MemorySize", "SwapBank", "MemMask") and the three-bit size field, which comes from the shift of 3.
- `sysctlr_keepalive` (`IP27/unix` at 0xc00000000003f9ec,
  616 bytes) keeps the module system controller's heartbeat alive; it takes no arguments, works on the first module in `modules`
  and returns nothing. It computes the time in seconds as `real-time counter * 800 / 1000000000` (the doubleword at
  `0x9200000001030100`; the counter ticks every 800 ns). The module's heartbeat state is the word at +0x2f0 and the time of the
  last heartbeat is the doubleword at +0x2f8; a global word (`gp - 0x7274`) says whether heartbeats are wanted. State and want
  decide the action. Not wanted and state 0: return. Not wanted and state nonzero: `cmn_err` level 5 "Disabling heartbeats", then a
  disable. Wanted and state 0: if the halfword at `gp - 0x6796` is nonzero (a debugger is installed) it prints "Heartbeats not enabled
  (debugger installed)", clears the want word and returns; otherwise it prints "Enabling heartbeats" and enables. Wanted and state nonzero:
  it returns when fewer than 10 seconds have passed since the stored time, else sends a keepalive. Each action takes the module's
  lock at +0x2a8 (`mutex_spinlock_spl` at level `spl7`) and calls `_elsc_hbt` with the controller at +0x30 and the arguments (30, 20)
  to enable (success stores 1 into the state word), (0, 0) to disable (success stores 0), or (0, 1) to send a keepalive (success stores
  the current seconds at +0x2f8); it releases the lock with `mutex_spinunlock`. A negative result calls `cmn_err` level 4
  "module %M MSC: Error %s heartbeat: %s" with the word "enabling", "disabling" or "sending" and `elsc_errmsg`; the result -112 (-0x70)
  also calls `cmn_err` (level 0x804) "Keyswitch must be in diagnostic position for heartbeats". After a failed enable the want word is
  cleared. Established: the state machine and arguments. Inferred: the role of `_elsc_hbt`'s arguments, which are named nowhere in the routine.
- `intr_dumpvec` (`IP27/unix` at 0xc00000000003a0d8,
  608 bytes) prints the interrupt state of one node: the two interrupt-pending words of the node's Hub, the interrupt-table record behind each,
  and every level that is reserved or pending. It takes the node number in `a0` and a print function in `a1`, called through `jalr` for
  every line, and returns nothing. A node number below zero, or not below the word at `gp` + 7340 (the node count), prints
  "intr_dumpvec: cnodeid out of range: %d"; a node whose entry in the halfword table at 0xc0000000014d4e80 (indexed by twice the node
  number) is -1 prints "intr_dumpvec: Bad cnodeid: %d". Both return after the message. Otherwise that halfword shifted left 32 is the node's
  alias offset, and the node's record pointer is the doubleword at `[[0xffffffffffffc400] + 8 * node]`. Two passes follow, numbered 0 and 1.
  Pass 0 uses the interrupt-table record at +0xcd8 of the node record and pass 1 the one at +0x2b00. Each pass forms three addresses
  on `0x9200000001800000` plus the alias offset: the pending doubleword at +0x98 (pass 0) or +0xa0 (pass 1), the first processor's mask
  at +0xa8 or +0xb0 and the second processor's at +0xb8 or +0xc0, and loads the doubleword at each. It then prints "Node %d PI %d INT_PEND%d (0x%x):"
  with the node, 0, the pass number and, as the fifth argument, the address of the pending register (a4 is not changed between its
  formation and the call). The word at +0x1e20 of the record chooses " Ithreads enabled" (nonzero) or " Ithreads disabled", and the lines
  " vector_count = %d, vector_state = %d" (words +0x1e14 and +0x1e10), " CPU A count %d, CPU B count %d" (words +0x1e18 and +0x1e1c)
  and " &vector_lock = 0x%x" (the address record + 0x1e00) follow. It then walks levels 0 to 63: when bit 0 of the word at +0x122c + 0x30 * level
  is set, or the level's bit is set in the pending value, it calls the static routine at 0xc000000000039f18 (reached by the `jal` at 0xc00000000003a250,
  which the listing labels as part of `intr_clear_all`) with the 0x30-byte entry at +0x1200 + 0x30 * level in `a0`, the 0x48-byte handler entry at
  0x48 * level in `a1`, the level in `a2`, the pending value in `a3`, the two mask values in `a4` and `a5` and the print function in `a6`. Each pass ends
  with a bare newline. Established: the control flow, the offsets and the address arithmetic. Inferred: that the 0x30-byte and 0x48-byte
  entries are the level's flag and handler records, from `intr_connect_level` storing handler words at 0x48 * level and the flag word at +0x122c;
  what the static routine prints beyond its "  Bit %02d: %s: func 0x%x arg 0x%x prefunc 0x%x" line was read only in outline.
- `check_ni_errors` (`IP27/unix` at 0xc000000000032f40,
  604 bytes) looks for a network (NI) error that needs the system to act and returns 1 when it found and reported one, 0 otherwise; it takes no
  arguments. It reads `NI_PORT_ERROR` (`0x9200000001608008`) and keeps the value, and reads the network status word (`0x9200000001600000`). With
  none of the flag bits 24 to 31 and 33 to 37 of the port error set (mask 0x3eff000000), it tests the status word against 0x30000000; when that
  is clear it reads `NI_PROTECTION` (`0x9200000001600010`) and returns 1 after `cmn_err` level 20 "NI Link went down (0x%x)" (the value
  printed is the zero left in `a2`) when the register is nonzero, or, when it is zero, calls `cmn_err` level 21 "Detected a link reset due to other
  partition reset", reads the clear alias at `0x9200000001608088` and returns 0. When the status word has bits set, it reads `PI_INT_PEND1`
  (`0x92000000010000a0`) and, when bit 39 or bit 40 of it is set (levels 103 and 104), calls `cmn_err` level 20 "Hub Widget 0 has been Shutdown"
  and returns 1; with neither set it returns 0. With any of the listed port-error flags set it first looks at bit 37 (link reset): when that bit
  is set and `NI_PROTECTION` is zero it takes the same "other partition reset" path (message, clear alias read, return 0); in every other case
  it calls `cmn_err` level 20 "Fatal NI error interrupt" and "    NI PORT_ERROR 0x%x" with the port error, then one more `cmn_err` per set flag in this order: bit 36
  "Internal NI error", bit 35 "Bad message", bit 34 "Bad destination", bit 33 "Receiver had a FIFO overflow" (each printing the bit mask), bits
  31:28 "Credit timeout (0x%x)" with the four-bit field (`(value >> 28) & 0xf`) and bits 27:24 "Tail timeout (0x%x)" with `(value >> 24) & 0xf`. It ends with two
  calls to `protected_broadcast` (arguments 103, then 104) and returns 1. Established. Inferred: that bits 29:28 of the status word are a link
  state, and that protected-broadcast levels 103 and 104 are the NI-error and widget-shutdown signals, from the messages and the matching pending bits.
- `i2c_master_xmit` (`IP27/unix` at 0xc00000000009ae74,
  600 bytes) writes bytes to an I2C slave through a node's I2C master and is the write twin of `i2c_master_recv`. It takes the node number in `a0`, the slave address
  in `a1`, the buffer in `a2` and the length in `a3`, a pointer to the sent count in `a4`, a time allowance in `a5` and a flag in `a6`. It zeroes the count, calls
  `i2c_arb` (node, `a5`, 0) and returns a negative result unchanged; when `a6` is nonzero and the result is 0 it returns -10. The registers are the
  data register at +0x0 and the status register at +0x8 of `0x9200000001a20000 + (node << 32)`. A status with any of bits 1, 2 or 4 (mask 0x16) set before the
  start returns -2 with no store. The routine stores `address << 1` to the data register (bit 0 clear, write), then 0xc5 to the status register and
  waits for status bit 7 (0x80) to clear, the deadline being `a5` plus the Hub real-time counter (`0x9200000001030100`) times 800 divided by 1000
  read at entry; an error bit during any wait, a timeout (-6 after the address, -7 after a data byte) and bit 3 set after the address (-3) all end
  the call. Each data byte is stored to the data register, awaited the same way and counted in `*a4` before bit 3 of the status is tested; bit 3 set
  stops the loop without an error. The end is status 0x45, data 0xfe and a last wait (timeout -6), returning 0. Every return after the address
  store, including the success one, first stores 0xc2 to the status register. Established. The bit meanings are the PCF8584's, as under the write-then-read routine above.
- `check_dir_state` (`IP27/unix` at 0xc00000000002ab2c,
  600 bytes) prints the memory directory state of every populated bank of one node. It takes the node number in `a0` and a print function in `a2`, and returns the
  first nonzero result of the per-bank walkers, else 0. It reads the doubleword at +0x18 of `0x9200000001a00000 + (node << 32)` (`MD_MEMORY_CONFIG`), prints the header
  "Node   ___Off___    __Owner__      __State__   (DirLo)" and loops over eight banks with three bits each: the field `(config >> (3 * bank)) & 7` gives a size of
  `4 << field` units of 1 MiB (zero field: size 0). Bit 28 of the configuration (0x10000000) chooses the walker for all banks: with it set the routine calls the
  static routine at 0xc00000000002a8b4 (`mdir_pstate`), with it clear the one at 0xc00000000002a9ec (`mdir_sstate`); each is called with -1, the bank's base
  (`(node << 32) | (bank << 29)`), the size in bytes (`size << 20`) and the print function. A size of 256 units is split into four calls of a quarter of the size
  (signed divide by four) at the base and at base + 0x8000000, + 0x10000000 and + 0x18000000, each call stopping the whole routine on a nonzero result. The
  walker `mdir_pstate` loops over 4096-byte pages and, within a page, over 128-byte steps, calling a static routine at 0xc00000000002afa0 for each entry. Established
  for the routine's own body; the walkers' work was read only as far as their loop structure. Inferred: that bit 28 of the configuration selects the
  premium directory format, from the walker names.
- `vector_write_node` (`IP27/unix` at 0xc00000000001cbd0,
  568 bytes) writes one router register through the node controller's vector interface and returns 0 or a negative code. It takes the router path (vector) in `a0`, the node number in `a1`, a value
  placed in bits 63:32 of the parameter word in `a2`, the router register address in `a3` (masked with 0xffff8) and the data in `a4`. The registers are on the network window
  `0x9200000001e00000 + (node << 32)`: data at +0x210, vector at +0x208, parameters at +0x200, status at +0x300 and the clear register at +0x380; the age register is the word at
  `0x9200000001800000 + (node << 32) + 0x600500` when the byte at -15072 of the process page (slice) is zero and `+ 0x600510` otherwise. The parameter word is `(a3 & 0xffff8) | (a2 << 32) | 0x00007b0000000001`. Up to eight attempts are made. Each
  attempt reads the clear register and returns -1 if bit 63 of the status is still set, then stores in this order: data, vector, the age register with bits 11:10 replaced by 01, the parameters, and the age register's original value. It then polls the status with `us_delay` (10) between reads, up to the count in the word at `gp - 32708`, until bit 63 is set. A poll that runs out counts as an
  attempt; bit 62 set stores -2 into the result slot and counts as an attempt too. Otherwise the low three bits of the status select the outcome: 4, 5 and 6 return -4, -5 and -6 at once, 1 requires the reply tag `(status >> 40) & 0x3ff` to be 123, bits 39:32 to equal `a2` itself (an `a2` above 255 never matches) and the low bits of the status (mask 0xfffffff8) to
  equal the masked address, and any mismatch (or any other value of the low bits except 1) returns -3. The value returned after a matching reply is the result slot at sp+88: 0, or -2 when an earlier attempt saw bit 62. When all eight attempts are used the result is replaced by -7, so -2 is never returned after eight failures. Established. The register roles and status fields are the IRIX 6.5.7 header's (see the `NI_VECTOR_*` rows above): bit 63 valid, bit 62 overrun, type 4 to 6 the error replies. The source gives the retry and poll counts as 8 attempts and 128 polls for a write and a read, 4 attempts for an exchange.
- `vector_read_node` (`IP27/unix` at 0xc00000000001ce08,
  548 bytes) reads one router register through the same interface and returns 0 or a negative code. The arguments are as in `vector_write_node` (vector in `a0`, node in `a1`, the field of bits 63:32 in `a2`, the register address in `a3`) except
  that `a4` is a pointer that receives the value. The parameter word is `(a3 & 0xffff8) | (a2 << 32) | (57 << 43)`, so the command field at bit 40 is 456 and bit 0 is clear. Each of up to eight attempts reads the clear register, returns -1 when status bit 63 is already set, and stores in this order: 0xdeadbeefdeadbeef to the read-data
  register at +0x310, the vector at +0x208, the age register (bits 11:10 replaced by 01), the parameters at +0x200 and the age register's original value; then it polls (`us_delay` 10, count from the word at `gp - 32712`). Bit 62 set returns -2 at once; low status bits 4, 5 and 6 return -4, -5, -6 and any other
  nonzero value returns -3. With low bits 0 it requires the tag 456 and the same address and field checks, stores the read-data register (+0x310) through `a4` and returns 0; a mismatch returns -3, and eight failed polls return -7. Established. Inferred: that the preset marks the data as not yet read, from its pattern.
- `vector_exch_node` (`IP27/unix` at 0xc00000000001d02c,
  488 bytes) writes a router register and reads back the value in one vector transaction, an exchange, and returns 0 or a negative code. It takes the vector in `a0`, the node in `a1`, the bits 63:32 field in `a2`, the register address in `a3` and a pointer in `a4` to the data (read from it to send, overwritten
  with the reply). It makes no call, so it polls without a delay: two reads of the status per pass, up to the count in the word at `gp - 32704`, and up to four attempts (−7 when all are used). The parameter word is `(a3 & 0xffff8) | (a2 << 32) | 0x0003150000000003`, tag 789. Each attempt reads the clear register, returns -1 when status bit 63 is already set, and stores 0xdeadbeefdeadbeef to +0x310, the data from `*a4` to +0x210, the vector to +0x208, the age register with bits 11:10 replaced by 01,
  the parameters to +0x200 and the age register's original value. Status bit 62 returns -2 at once, low bits 4, 5 and 6 return -4, -5 and -6 and low bits 3 require tag 789 and the address and field checks (a mismatch is -3), then store the +0x310 value through `a4` and return 0. Any other low bits return -3. Established. The register roles are those of the write routine above (established from the IRIX 6.5.7 header).
- **The texts for the vector routines' return codes** (`kernel.o` of the IP35 boot set at 0x71bc, no symbol, 132 bytes; the IP27 `kernel.o` carries the same twelve strings and the same routine at 0x4288). One routine takes a return code from -10 to 0 and returns a pointer to its text through an 11-entry jump table; any other value gets "Undefined error code". The mapping is: 0 "No error", -1 "Hardware error", -2 "Extra response(s)", -3 "Reply parameters mismatch", -4 "Address error response", -5 "Command error response", -6 "Protection error response", -7 "Vector response timeout", -8 "Invalid vector", -9 "Timed out locking router", -10 "Invalid vector request". Read in full; the table entries were dumped and matched against the code. Compared with the three routines above (the IP35 `kernel.o` has `vector_read_node` at 0x6db4 and returns the same codes): the codes -1 to -7 are the ones those routines produce, so "Protection error response" is the router's reply status 6 and "Vector response timeout" is eight attempts without a matching reply. Codes -8 to -10 are not returned by those three routines. In the 6.5.30 IP27 kernel the only callers of the three node routines are `vector_read`, `vector_write` and `vector_exch` (they pass the node's own number and the result straight through) and `hub_vector_read` and `hub_vector_write`, which return -10 when the node asked for is not the calling processor's node. A scan of every function that calls any of those five, or `router_reg_read` or `router_reg_write`, found no literal -8, -9 or -10 beyond the two -10 loads in `hub_vector_read` and `hub_vector_write` (the same scan reports those two, so it can see one). The IRIX 6.5.7 header names the three codes (`NET_ERROR_VECTOR` "Invalid vector/path", `NET_ERROR_ROUTERLOCK` "Timeout locking rtr", `NET_ERROR_INVAL` "Invalid vector request") and its sources return only the last, from the same two wrappers. So -8 and -9 are defined and printed but not produced (established for loaded literals; a value built by arithmetic would escape the scan). Established. Status values 4, 5 and 6 are the header's `PIOTYPE_ADDR_ERR`, `PIOTYPE_CMD_ERR` and `PIOTYPE_PROT_ERR`, marked "VECTOR_STATUS only" (reply types a request cannot carry); that they come from the router rather than the Hub is inferred from the message "Hub got protection err from rtr.", which the kernel carries.
- `i2c_arb` (`IP27/unix` at 0xc00000000009ac64,
  528 bytes) waits until the I2C master of a node may be used and tells which idle pattern it saw. It takes the node in `a0`, a time allowance in `a1` and an optional pointer in `a2` for the time at which the wait ended its first phase, and returns -11 when `node_can_talk_to_elsc` says no, -4 when the
  allowance runs out, otherwise 0 when the data register's low byte is 0xe0 and 1 when it is 0xe8. Time is the Hub real-time counter (`0x9200000001030100`) times 800 divided by 1000, plus the allowance for the deadline. On the window `0x9200000001a20000 + (node << 32)` it loops until status bit 0 of the word at +0x8
  is set and the low byte of the word at +0x0 is neither 0xe0 nor 0xe8, stores the current time through `a2` when it is not null, then loops until bit 0 is set and the byte is 0xe0 or 0xe8, and finally requires that byte to persist (bit 0 set, same byte) for 250 time units, going back to the store through `a2` and the second loop if it changes. It stores nothing to the device. Established. The value the loop waits for is the system controller's arbitration signal, not a bus-free code (IRIX 6.5.7 `i2c_arb`, established): the controller drives the address `0x70 << 1`, which reads back from the data register as 0xe0 when it has nothing queued and 0xe8 (bit 3 added) when a message waits, while status bit 0 (bus not busy) is set, and the caller may then start a transfer. The kernel adds no processor code; the boot-PROM build adds `slot * 2 + processor number` to the signal. The result 1 means a message is waiting, 0 none, and the 250-unit persistence is 250 microseconds. -11 is `node_can_talk_to_elsc` refusing; -4 is the timeout.
- `hub_widgetdev_shutdown` (`IP27/unix` at 0xc0000000000278ac,
  472 bytes) shuts down one device of a Crosstalk widget on a node: it masks the device's bit in the inbound device error mask and releases the Hub's CRB entries that belong to the device. It takes the widget vertex in `a0` and the device number in `a1` and returns nothing. It reads the widget info (`xwidget_info_get`), its
  id (`xwidget_info_id_get`, low byte as the widget number) and master vertex (`xwidget_info_master_get`) and then the label "_node" of the master (`hwgraph_info_get_LBL`); a missing label, or a node halfword (+10 of the record) of -1, returns at once. It clears bit `8 * widget + device - 64` of the doubleword at +0x120 of `0x9200000001c00000 + (nasid << 32)`
  with one load and one store, then examines 15 CRB word-A doublewords at +0x400 + 0x20 * i of the same alias. An entry counts when bit 50 is set, or, when the word at `gp - 32616` is nonzero, also when bit 55 is set. Its field `(word >> 40) & 0x1f` minus 16 or minus 24 is compared with the device; on a match `hubiio_crb_free` (record, index i) is called and
  the count of freed entries rises. When the word at `gp - 32612` is nonzero it prints with `cmn_err` level 6 "Releasing %s CRB 0x%x[Freed so far %d]" ("Data" for the minus-16 match, "Interrupt" for minus 24) for each, and "Freed %d CRBS on nasid %d" at the end. Established. Inferred: the field names, from the printed words and the IIDEM position in the Hub's II block.
- `handle_io_buserr` (`IP27/unix` at 0xc00000000003674c,
  588 bytes) handles a bus error taken on an I/O space access and returns 1 or 2. It takes the exception frame in `a0`, the faulting address in `a1` and a flag in `a2`. A flag of 1 selects the log format "!%s" and mode 0, a flag of 0 the format "%s" and mode 1, anything else "%s" and mode 2. It calls `get_matching_spool_addr` (spool entries for the address rounded down to 8, length 8,
  any type) and branches on the result. 0 and 1 call `kl_ioerror_handler` with the node taken from the address bits 39:32 mapped through the halfword table at 0xc0000000014d4c80, the two halfwords at -15328 and -15326 of the process page, 5, the address, the word at frame +272, the mode and the frame. Result 2 does the same after choosing the node:
  from the address when it is at or above the node-addressed alias (`0x9200000001800000`), from `get_nasid` when it is in the alias range below that, and from the address bits when it is below the local alias (`0x9200000001000000`). -1 prints "Lost spool info on IO buserr" (`cmn_err_tag` 2925, level 20) and uses the word at sp+16, which this routine never stores. After `kl_ioerror_handler` in the result 0 case
  it reads `PI_ERR_INT_PEND` (`0x9200000001000400`), tests bit 21 or 20 (bit 21 when the processor's slice byte is zero) and, when set, prints "UCE interrupt on PIO access" (`cmn_err_tag` 2924, level 20, only in a nonzero mode) and clears the bit by storing the mask. A nonzero handler result returns 2; a zero one returns 1 for flag 0 and 2 otherwise. Established. Inferred: the meaning of 1 and 2 (handled, not handled), from the callers' use in the bus-error path.
- `write_hub_dir_mem` (`IP27/unix` at 0xc00000000021a028,
  592 bytes) copies the directory entries of one 16 KiB page into a table and records which page it holds; it takes a page frame number in `a0` and returns 0, or the result of `flush_hub_dir_mem` when that is nonzero. The page's address is `(a0 & 0xffffffff) << 14`. It returns 0 at once for a page that `page_isdiscarded`, `page_ispoison`, not `page_read_accessible` or `page_iscalias` reports. It forms
  `0x90000000c0000000 | ((address >> 2) & 0x3fffc00) | (address & 0xff00000000)` rounded down to 16 KiB and, when it differs from the address kept in the doubleword at `gp + 8200`, calls `flush_hub_dir_mem`. It reads `MD_MEMORY_CONFIG` of the page's node (`0x9200000001a00000` plus node, +0x18) and `is_fine_dirmode`, then for each of four 4 KiB pieces
  makes two passes: one loads a doubleword through the `0x90000000c0000000` window for each node of the halfword table at 0xc0000000014d4e80 (every node in fine mode, every eighth otherwise, up to the count at `gp + 7340`) and stores it at 8 * node of a piece buffer at 0xc000000001540768; the other loads the two doublewords at `0x90000000c0000200` and `0x90000000c0000208` plus the entry
  offset for each of 32 128-byte lines and stores them at +512 and +520 of 16-byte slots. It finishes by storing 1 into the doubleword at `gp + 8192`, the window address it computed into the doubleword at `gp + 8200` and the word 256 (config bit 28 clear) or 4352 (set) into the word at `gp + 8208`. Established for the control flow and addresses. Inferred: that the window is the directory read window, from the 32 lines of 128 bytes and the table of one doubleword per node.
- `show_dir_state` (`IP27/unix` at 0xc00000000002a698,
  540 bytes) prints the directory state of one memory address and the access rights of the nodes. It takes the physical address in `a0` and a print function in `a1`, and returns nothing. `get_dir_ent` fills a state word, a doubleword and a third value; the routine prints "addr 0x%x %s " with the state name from the table at 0xc000000001415fb0 (eight names from "Directory shared" to "Directory unowned"). States 2, 3, 4 and 5
  print "Owner nasid 0x%x/%s" with the doubleword shifted right 2 and the type name from the table at 0xc000000001415ff0 (CPU A, CPU B, IO) indexed by its low two bits; state 0 prints "vec<0x%x>" with the doubleword; the others print a newline. It then reads `MD_MEMORY_CONFIG` of the node in address bits 39:32: bit 28 set gives 64 protection entries, clear 16. Each entry is the doubleword at
  `0x90000000c0000000 | (index * 8) | ((address >> 2) & 0x3fffc00) | node bits`; entries with low three bits zero are skipped, the rest print through `decode_prot` as "NASID %d: (0x%x) Access: %s" (when `is_fine_dirmode` says fine) or "NASID %d-%d: (0x%x) Access: %s". Established. Inferred: that the window read gives protection words, from the `decode_prot` call.
- `log_md_errors` (`IP27/unix` at 0xc000000000033570,
  552 bytes) reads and clears the four memory-controller error latches of one node and records them. It takes the node number in `a0` and returns nothing. It raises the level with `spl7`, then reads the read-and-clear aliases on `0x9200000001a00000 + (node << 32)`: +0x78 (memory error), +0x58 (directory error), +0x68 (protocol error) and +0x88 (miscellaneous error). It calls `save_md_error` (node, value, kind) in this order. Memory (kind 2) when its bit 63 is set: a nonzero result goes straight to the logging step with no message. Otherwise directory
  (kind 1) when bit 63 or bit 62 is set: a nonzero result selects the text "log_md_errors: fatal, too many MD errors" and goes to the logging step. Otherwise protocol (kind 3) when bit 63 is set: nonzero selects the fatal text, zero with bit 0 of the value set selects "Multiple protocol errors reported" and ends the scan. Otherwise miscellaneous (kind 4) when bits 9:0 are nonzero: nonzero selects the fatal text, zero selects "MD misc error" when any of bits 63:2 is set. The logging step restores the level (`splx`) and
  calls `klsave_md_registers` (value, kind, node) for the directory value (bit 63 or 62 set), the protocol value (bit 63 set), the miscellaneous value (bits 9:0 nonzero) and, only when the register that holds the text pointer is nonzero, the memory value, and last calls `kl_panic` with the selected text when there is one. Established. Inferred: that the memory value is saved only on the paths that load a text pointer (or set the register to 1 after a directory failure), which follows from sharing one register.
- `migr_intr_handler` (`IP27/unix` at 0xc00000000026c6c0,
  564 bytes) services the memory-migration interrupt of the current node: it drains the Hub's migration candidate register and hands each candidate to the migration manager or the reference-counter code. It takes no arguments and returns nothing. The node is the halfword at -15326 of the process page and the registers are on `0x9200000001a00000 + (node << 32)`. The first candidate is the doubleword at +72 of the record whose pointer sits at -15360 of the process page (the node's private data; the IRIX 6.5.7 source shows the interrupt prologue handler saving the candidate it read from `MD_MIG_CANDIDATE_CLR` there and masking both thresholds, so the handler's own reads continue from that); each
  later one is the doubleword at +0x48 of the alias (`MD_MIG_CANDIDATE_CLR`, a read-and-clear alias). A candidate with bit 63 clear ends the loop, and so does one whose low 18 bits equal those of the previous candidate. For each candidate the page address is `(nasid << 18) | (candidate & 0x3ffff)`, where nasid is the home node's entry in the compact-to-NASID halfword table (`0xc0000000014d4e80`, indexed by the node number); the NASID in the page address's top bits is turned back into a node number through the NASID-to-node table at `0xc0000000014d4c80` to find that node's counter arrays, and the routine loads a 32-bit counter word from them, the array chosen by bits 17:13 of the page number and the element by bits 12:0 (times 4).
  When candidate bit 30 is set the counter's bit 17 (0x20000) decides: clear does nothing, set calls `migr_manager` (node, the halfword at table 0xc0000000014d4c80 indexed by candidate bits 28:20, the page address). When bit 30 is clear: counter bit 4 clear calls `migr_refcnt_restart` (page address, counter, 0); otherwise it calls `migr_refcnt_update_counters` (node, page address, counter, 16), with 24 as the last argument only when counter bit 17 is set and bit 14 is clear. The `cmn_err` level 0 text
  "migr_intr_handler: Invalid intr type" follows a second test of bit 30 inside the branch that was entered because that bit is set, so the text is not reachable by that test. After the loop it sets bit 63 of the doublewords at +0x38 and +0x30 of the alias, which re-arms the candidate queue. Established for the control flow and constants. Inferred: the field names (type, owner), from the indexing.
- `start` (`IP27/unix` at 0xc00000000001a750,
  544 bytes) is the kernel's entry point, entered unmapped from the boot firmware with its first three arguments in `a0` to `a2`. It builds the global pointer 0xc0000000014d2170, reads the network status word at `0x9200000001600000`, masks bits 16:8 (the node number) and calls `mapped_kernel_setup_tlb` with the node number twice. It then jumps through `t0` to the mapped address 0xc00000000001a7c0, moves `a0` and `a1` back from `s0` and `s1`, ORs 0xa0 into the status register (CP0 register 12) and jumps through `k1` to 0xc00000000001a7fc. It loads the stack pointer from the doubleword at 0xc0000000014cb978, saves `a0`, `a1`, `a2` into three globals at gp + 10384, + 10416 and + 10400, calls `_check_dbg` with them and, when the word at gp - 32744 is nonzero, calls `debug` with the string "quiet". It then zeroes two doublewords at the new stack, clears Cause (CP0 13) and EntryHi (10), writes 0xa0 to Status and sets bit 22, clears
  CP0 registers 18 and 19, writes 0x6000 to PageMask (5), 7 to Wired (6), 63 << 40 to register 20 and 0xc000 to register 21, rebuilds `gp` and calls `mlsetup` (which returns the stack pointer to use). It stores 1 into the byte at -16305 of the process page in the delay slot of the call to `main`, and, if `main` returns, clears that byte, loads 0xffb3 into Status and 0x10000000 into EPC (CP0 14) and executes `eret`. Established. Inferred: that register 20 is the extended TLB-miss context and 21 an implementation-specific
  register, since only the numbers were read.
- `mem_refcnt_ioctl` (`IP27/unix` at 0xc00000000027a210,
  532 bytes) answers two requests for the page reference-counter state of the master node of a vertex and returns 0 or an error number. It takes the vertex in `a0`, the request in `a1`, the user buffer in `a2` and a count pointer in `a5` (spilled at sp+2624). It reads the node with `master_node_get`. Request 1 fills fields of a 2112-byte block at sp+512 (nothing else is written to the rest of it): the doubleword at node record +56, the node count (the word at `gp` + 7340), the word at node record +64, 8, and the node's nasid shifted left 32 (formed as `((nasid << 18) << 32) >> 18` from the halfword table at 0xc0000000014d4e80), the sizes 4096 and 16384, the node number, a word at +12 of the second record, a byte at +2 of it, 32 and bits 19:0 of the doubleword at +0x38 of the alias on `0x9200000001a00000`; it copies 2112 bytes to the user (`copyout`) and returns 14 on a copy fault, 0 otherwise. Request 2 fills 32 pairs of doublewords at sp+16*slot (the address `(slot << 27) | (nasid << 32)` and the size from `slot_getsize`, node and slot, shifted left 14),
  copies 512 bytes out, stores 32 into the word at `a5` and returns 14 or 0. Any other request returns 22. Established for the control flow and field offsets. Inferred: the names of the fields, since the layout is that of a user structure whose definition was not seen.
- `syssgi_pfshow` (`IP27/unix` at 0xc00000000003e838,
  484 bytes) prints the link state of the local processor's hub or router, the router at the other end and the network interface, with `printf`; it takes no arguments. It prints "PFSHOW: cpu        = %d" with the halfword at -15328 of the process page and reads a word with `vector_read` (0, 0, 0, buffer). When the low nibble of that word is zero it prints "PFSHOW: local hub  = 0x%x" and "(%d)" with 8 when bit 30 is set and 16 otherwise.
  Otherwise it prints "PFSHOW: local rtr  = 0x%x" and a six-number line "(%d, %d, %d, %d, %d, %d)" for bits 30, 33, 36, 39, 42 and 45 of the word, each number 8 when the bit is set and 16 when it is clear, then reads `vector_read` (6, 0, 0, buffer) and prints "PFSHOW: remote rtr = 0x%x" and the same six numbers from that word. Both paths end by reading the network status word at `0x9200000001600000`, printing "PFSHOW: local ni   = 0x%x" and "(%d)" from bit 30 in the same way. Established.
  Inferred: that the 8 and 16 are link widths and that the bits are per-port, from the repeated pattern; no register name appears in the strings.
- `migrate_timeouts` (`IP27/unix` at 0xc000000000046ea8,
  508 bytes) moves every pending timeout of one processor's queue to another processor's queue. It takes the source processor in `a0` and the target in `a1`; when they are equal it returns `a0` at once. It zeroes the doubleword at +264 of `0x9200000001800000 + (nasid << 32)` when the byte at +1312 of the running processor's record is zero and the one at +272 otherwise (the real-time compare register of that slice), then loops. Each pass allocates a spare record with
  `allocate_migrate_timeout`, raises the level (`splhi`) and takes the source queue's lock at record +1496 (`mutex_spinlock_spl`); an empty list at +1512 (head pointer; next pointer at +8 of an entry) ends the loop: it releases the lock (`mutex_spinunlock`), restores the level (`splx`) and returns the result of `free_migrate_timeout`. Otherwise it unlinks the head, copies its 72 bytes to the stack, unlocks, frees the entry (`callout_free`), turns the entry's time into ticks (the difference from the real-time counter
  divided by 0x1312d0) and records it with `add_migrated_timeout`. It re-arms the copy on the target with `clock_prtimeout_nothrd` when bit 1 of the halfword at +70 of the copy is set and with `clock_prtimeout` otherwise, and loops with the level restored. Established for the control flow and offsets. Inferred: that 0x1312d0 converts counter ticks to clock ticks and that +264 and +272 are the two compare registers, from the callees' identifiers and the register table at those offsets.
- `mem_tick` (`IP27/unix` at 0xc00000000027a8bc,
  556 bytes) runs once per clock tick for one processor and drives the periodic page-migration controls of its node while keeping statistics of its own run time. It takes the processor number in `a0` and returns nothing. It finds the processor's record through the table at 0xc0000000014d5020 and the node through `get_cpu_cnode`, and returns at once when the word at record +1896 is zero. It reads the Hub real-time counter (`0x9200000001030100`) and keeps the tick count in the word at +1892; the node's tunable record (the pointer at +8 of the node record) holds two periods, words at +28 and +32. When the old tick count is a multiple of the first period the word at +1900 is copied into +1940, and when it is a multiple of the second the same word is copied into +1952.
  Then, when bits 3:2 of the tunable byte at +0 or bits 1:0 of the byte at +1 are nonzero, it calls `migr_periodic_bounce_control` (node, word +1940) and stores the result in +1940; when bit 5 of the byte at +8 is set it calls `migr_periodic_unpegging_control` (node, word +1952, a value from the stack) and stores the result in +1952. It then reads the counter again and, when it advanced, stores the elapsed ticks as the last value at +1920, as the maximum at +1904 when larger and the minimum at +1912 when smaller, and the mean `(mean * (count - 1) + elapsed) / count` at +1928 (count is the incremented tick count, and the mean is zeroed when the count is zero). A halfword at +1882 equal to 1 is made 2 and the halfword at +1880 is zeroed at the end. Established for the control flow and offsets. Inferred: that +1880 and +1882 form a one-step state, from their only use here.
- `timeout_get_queuehead` (`IP27/unix` at 0xc000000000046740,
  580 bytes) gives a timeout record the next sequence number of its processor and a deadline, and returns that processor's queue structure. It takes the kind in `a0` and the timeout record in `a1`, and returns the processor's record plus 1504. The processor is bits 31:25 of the record's word at +16, looked up in the table at 0xc0000000014d5020 (pointer at +8). The sequence counter is the low 24 bits of the word at processor +1520: the routine adds 1 modulo 2^24, adds 1 again when the result is zero and stores it back. When the word at +1608 equals the new value it walks the list headed at +1512 (next pointer at +8, sequence in the low 24 bits of the word at +16), advances the counter past any entry that uses it and sets +1608 to the nearest sequence above the counter, or to the smallest value seen when none is above.
  The counter goes into the low 24 bits of the record's word at +16. The record's doubleword at +0, a time, then becomes: for kinds 1 and 4 the converted real-time counter (the routine at 0xc0000000000465f0 applied to the doubleword at `0x9200000001030100`) plus the doubleword at `gp` + 2584 times the time; for kinds 0 and 3 the same with the doubleword at `gp` + 2592; other kinds keep the time. The time is capped at 0x7fffffff, -100 becomes 0 and any other time of zero or below becomes 1. Established for the sequence handling and the stores. Inferred: what the kinds are, from the two factors.
- `bte_error_handler` (`IP27/unix` at 0xc00000000003ab14,
  468 bytes, frame 32 bytes) clears the error state of a failed block-transfer engine in the node's I/O interface and returns a small code for the failure. It takes the engine's error record in `a0`: the pointer at +0x8 leads to the engine's state, whose halfword at +0x40 is the node number, whose word at +0x4c is incremented first and whose word at +0x54 (zero or not) picks the engine; the halfword at +0x10 of `a0` is the failure kind. It
  looks the node record up by following the doubleword at absolute address 0xffffffffffffc400 and the pointer it addresses to a table of node records (index the halfword at +0x40, times 8), takes the vertex handle at record +0x5150, and fetches the node information with `hwgraph_info_get_LBL` (label "_node", result stored at 0(sp)). It calls `hubiio_crb_error_handler` with the vertex and the information pointer, then takes the lock at information +0x31c with `mutex_spinlock_spl` (second argument the address 0xc00000000003b3bc, the routine `splerr`). Under the lock it reaches the I/O block of the node through `0x9200000001c00000` plus the halfword at information +10 shifted left 32. It loads +0x1e8 and +0x1f8, then
  stores +0x1e8 with 0x11 ORed in (engine word zero) or 0x101 (nonzero) and stores +0x1f8 with 0x20000 (zero) or 0x40000 (nonzero) ORed in, in that order. It then reloads +0x138, clears bit 28 (mask 0x10000000), sets bit 24 (0x1000000) and stores it. It releases the lock with `mutex_spinunlock` and clears bit 20 (mask 0x100000) of the doubleword that the pointer at +0x0 of the engine's state addresses (load, mask, store). The return value comes from the failure kind: 0 gives 7, 1 gives 2, 2 gives 3, 3 gives 4, 6 gives 5 and 7 gives 6; any other kind calls `cmn_err` with 12, the text "BTE failure (%d) unexpected" and the kind, and returns 6 if that comes back. Established. Inferred: that the word at +0x54 numbers the engine, from the 0x10 and 0x100 shutdown bits and 0x20000 and 0x40000 clear bits it picks with it, matching the `IIO_IMEM` and `IIO_IECLR` entries of the register table, and that +0x138 is `IIO_IIDSR` with bit 24 its enable, as `hubii_eint_init` composes it.
- `timein_body` (`IP27/unix` at 0xc000000000046c20,
  440 bytes, frame 96 bytes) runs every due entry of one timeout queue and arms the processor's real-time compare for the first entry that is not yet due. It takes the queue in `a0`: the lock at +0x8, the list head at +0x18, a state doubleword at +0x58, a word at +0x68, a wait variable at +0x70 and a word at +0xa8 whose upper half (`srl` 16) names the processor to arm. Each pass takes the lock (`mutex_spinlock_spl` with `splprof`, address 0xc00000000003b3a4, also named `spl65`) and reads the head entry. An entry holds its deadline at +0x0, its next pointer at +0x8, a word at +0x10 and a flag halfword at +0x46. With
  an empty list the routine stores 0 to `PI_RT_COMPARE_A` (+0x108 of `0x9200000001800000` plus the node number, from `get_nasid`, shifted left 32) when the byte at +0x520 of the processor's record is zero and to `PI_RT_COMPARE_B` (+0x110) otherwise, then unlocks and returns. For an entry whose deadline is above `PI_RT_COUNT` (the doubleword at 0x9200000001030100, compared unsigned) it calls `set_timer_intr` with the processor, the deadline and 0; a nonzero result (armed) unlocks and returns, and a zero result (the time has passed) falls into the run path. The run path unlinks the head (stores the next pointer at +0x18) and then branches on bit 1 of the flag halfword. With the bit clear it calls `timein_entry_ithrd` with the queue, the entry and the saved level, and takes the lock again at the loop head. With the bit set it stores 1 to +0x58, copies the entry's word at +0x10 to +0x68, unlocks, calls `timein_entry` with the entry and swaps 0 into +0x58 with `test_and_set_int64`; when the old value was 2 it takes the lock, calls `sv_broadcast` on +0x70 and unlocks. Both paths then loop to the lock. There is no other exit, and it returns nothing. Established.
- `hub_device_inquiry` (`IP27/unix` at 0xc00000000003c59c,
  436 bytes, frame 96 bytes) prints the inbound and outbound access state and the shut-down devices of one widget of a node. It takes a vertex in `a0` and the widget number in `a1`. It formats the widget number as decimal text with `sprintf` ("%d"), looks that name up under the vertex with `hwgraph_traverse` (a nonzero result returns at once), takes the vertex's master with `device_master_get` (-1 returns at once) and fetches the "_node" label of the master with `hwgraph_info_get_LBL` (a zero result returns). It then loads three doublewords from the node's I/O block, `0x9200000001c00000` plus the halfword at information +10 shifted left 32, in the order +0x120, +0x118 and +0x110. It prints "Inquiry Info for %v" with `cmn_err` level 6, then "\tDevices shutdown [ ", then, for device 0 to 7, " %d" for each device whose bit number 8 * widget - 64 + device in the +0x120 value is clear, and "]". It prints "\tInbound access ? %s" with "yes" when bit `widget` of the +0x118 value is set and "no" otherwise, and "\tOutbound access ? %s" the same way from +0x110. It writes no register and returns nothing. Established. Inferred: that the three registers are `IIO_IOWA` (+0x110), `IIO_IIWA` (+0x118) and `IIO_IIDEM` (+0x120), from the access words each print line names and the register table.
- `intr_disconnect_level` (`IP27/unix` at 0xc000000000038688,
  428 bytes, frame 64 bytes) disconnects a handler from one Hub interrupt level of a processor and masks the level. It takes the processor number in `a0` and the level in `a1`, passes both by address to the static routine at 0xc000000000038390, which returns the processor's mask word address (processor record +1432 for levels below 64, +1440 with the level lowered by 64 otherwise), the node's interrupt table record (processor record +1448 or +1456) and the group (0 or 1). It takes the table's lock at +0x1e00 (`mutex_spinlock_spl`, level routine at +0x1e08) and proceeds only when bits 1:0 of the flags word at table + level * 0x30 + 0x122c are both set; otherwise it unlocks and returns -1. When connected it stores 0 to the doublewords at table + level * 0x48 + 0x0, +0x8 and +0x10 in that order, clears bit 1 of the flags word (mask -3), clears bit `level` in the mask word, decrements the word at table + 0x1e18 + 4 * slice (slice the byte at +0x520 of the processor's record), and writes the mask word to `PI_INT_MASK0_A` (+0xa8, or `PI_INT_MASK1_A` at +0xb0 for group 1) plus 16 * slice in the node alias `0x9200000001800000`, the node coming from the table `compact_to_nasid_node` at the halfword at +0x422 of the record. It unlocks with `mutex_spinunlock` and returns 0. It is the inverse of `intr_connect_level`, whose flags and stores it undoes. Established.
- `router_acquire_info` (`IP27/unix` at 0xc00000000001b704,
  424 bytes, frame 80 bytes) refreshes the port information of one router record and returns the sum of what the port reader returned. It takes the record in `a0`: a flag byte at +0x191, the lock at +0x194, a port mask byte at +0x8, an LED byte at +0x7, a time stamp at +0x30 and a doubleword at +0x160. It takes the lock (`mutex_spinlock`). When the flag byte is zero it clears the byte at +0x7, stores `PI_RT_COUNT` (the doubleword at 0x9200000001030100) at +0x30, and, if bit 0 of +0x160 is set, calls `router_reg_write` with register 0x18 and the doubleword with bit 0 cleared. For ports 1 to 6 whose bit (port - 1) in the mask byte is set it releases the lock, calls `router_acquire_port_info` with the record, the port and the flag byte, adds the result to the total and takes the lock again. It then ANDs the byte at +0x7 with the mask byte at +0x8 and calls `router_set_leds`. Bit 0 of the doubleword at +0x160 is then set when the words `craylnk_bypass_disable` and `hasmetarouter` are both zero and cleared when either is nonzero. When that bit is set, the flag byte is zero and the total is zero, it calls `router_reg_write` with register 0x18 and the new doubleword. It unlocks and returns the total. Established.
- `hub_widget_reset` (`IP27/unix` at 0xc000000000029660,
  424 bytes, frame 80 bytes) frees the PIO read table entries that belong to one widget on a vertex's master node and then reprograms the node's read buffers. It takes a vertex in `a0` and the widget number in `a1`. `master_node_get` (called with `a0` unchanged) returns the compact node number, which the routine sign-extends from a halfword; -1 returns at once. Otherwise the NASID is the halfword at `compact_to_nasid_node` + 2 * node, the level is raised with `splhi` (kept at 0(sp)) and the routine visits the eight doublewords at +0x308 + 8 * i of the node's I/O block (`0x9200000001c00000` plus NASID << 32), i = 0 to 7, two per loop pass. An entry is taken when its bit 56 is set and its bits 31:24 equal the widget number. A taken entry is zeroed with `sd`, then the value `i | 0x10` is stored to +0x388 and +0x388 is read back; if bit 4 of the read-back is still set the routine calls `assfail` (source line 1378) and goes on to the next entry. After the loop it calls `hub_setup_prb` with the NASID, the widget number, 3 and 2, restores the level with `splx` and returns nothing. Established. Inferred: that +0x308 and +0x388 are `IIO_PRTE_0` and `IIO_IPDR`, from the register table entries that already name this routine, and that bit 4 of +0x388 is the pending flag, from the assertion text.
- `capture_hub_stats` (`IP27/unix` at 0xc00000000004319c,
  420 bytes, frame 32 bytes) samples the link and error counters of one node and adds them to the totals in the node's statistics record. It takes the compact node number in `a0` and the record in `a1`, stores `PI_RT_COUNT` (the doubleword at 0x9200000001030100) at record +0x4ca8 and looks the NASID up in `compact_to_nasid_node`. When bit 29 of the doubleword at +0x4cb8 is set, it reads the doubleword at `0x9200000001e10000` - 0x7f78 (`NI_PORT_ERROR_CLEAR`, +0x608088 of the node alias) for the NASID, which clears it, and adds its bits 7:0 to the doubleword at +0x4cc8, bits 15:8 to +0x4cd0 and bits 23:16 to +0x4cc0. If any of those three bytes is 0xff it increments the word at +0x4cd8 once. When the doubleword it read has any bit of the mask 0x3eff000000 set it calls `hubni_error_handler` with the text "II SN errors" and 1. Whether or not that block ran, it then reads and zeroes the doubleword at +0x130 of the node's I/O block (`0x9200000001c00000` plus NASID << 32), adds bits 15:0 to +0x4ce0 and bits 31:16 to +0x4ce8, and increments the word at +0x4cf0 when either half is 0xffff. The byte at +0x4d00 then steers a report interval: when it is zero and the counter has advanced past the record's +0x4cf8 by more than `hub_print_usecs` it sets the byte to 1; when it is nonzero it calls `check_hub_error_rates` with the record + 0x4c98 and 1, and a nonzero result clears the byte and stores the counter at +0x4cf8. It always ends by storing 200 in the word at +0x4d18 and returns nothing. Established. Inferred: that +0x130 is `IIO_ILLR` and the first read is of the network port error register, from the register table entries that name this routine.
- `klerror_check_recoverable` (`IP27/unix` at 0xc00000000003576c,
  416 bytes, frame 48 bytes) decides whether an exception of one of four kinds at one address is still recoverable, by counting repeats inside a time window. It takes the kind in `a0` and the address in `a1` and returns 0 (recoverable) or -1 (give up). It indexes the table `kl_error_log` with the halfword at absolute address 0xffffffffffffc422 and returns 0 when the entry is null. A second key is the doubleword at +0x2f8 behind the pointer at absolute address 0xffffffffffffc018 (0 when that pointer is null). A kind of 4 or more calls `assfail` (source line 190) and goes on. The record is found at entry + 0x80 * slice + 0x20 * kind + 0x1810 (slice the byte at +0x520 of the processor's record) and has a limit byte at +0, a count byte at +1, two flag bytes at +2 and +3, a window word at +4, a start time at +8 and the two keys at +0x10 and +0x18. When the flag at +2 is set it calls `klerror_global_check` and returns -1 if that is nonzero. The count restarts when the start time is zero, when `PI_RT_COUNT` (0x9200000001030100) minus the start time is not below the window, or when the flag at +3 is set and either key differs: it stores the counter at +8 and the two keys at +0x10 and +0x18, zeroes the count byte and returns 0. Otherwise it stores the count plus one in +1 and returns 0 while the old count is below the limit. At the limit it calls `error_check_part_page` with the address, and when that returns 0 prints "Number of consecutive exceptions (physical address 0x%x) exceeded limit" through `cmn_err_tag` (arguments 2900 and 20); it then returns -1. Established.
- `hubni_error_handler` (`IP27/unix` at 0xc00000000003319c,
  392 bytes, frame 32 bytes) reports a network interface error on the local node and, except for one benign case, stops the machine. It takes a label string in `a0` (kept at 8(sp)) and a flag in `a1` that selects an NI link reset. It reads `NI_PORT_ERROR` (the doubleword at 0x9200000001608008, local alias). When bit 37 of that value is set it also reads `NI_PROTECTION` (0x9200000001600010); with that read-back zero it prints "Detected a link reset due to other partition reset" (`cmn_err`, first argument 21), reads `NI_PORT_ERROR_CLEAR` (0x9200000001608088) to clear the error, and returns without stopping. Every other case runs the fatal path: `splerr`; when the byte at absolute address 0xffffffffffffc523 is zero it stores 0x9e to `0x9200000001220050 + 8 * slice` (slice the byte at +0x520 of the processor's record, found through `pdaindr` and the halfword at 0xffffffffffffc420); `set_node_panic_flag`; `hubni_print_state` with the NASID from `get_nasid`, 0, `ip27log_printf` and 2; `enter_panic_mode`. A nonzero `a1` then prints "Resetting the NI link" with `ip27log_printf` and stores 2 to the doubleword at 0x9200000001600008 (`NI_PORT_RESET`). Next come `router_print_state` (0, 0, `ip27log_printf`, 2), a log line "Fatal Craylink error: NI error detected by %s" with the label, `enter_promlog_mode`, and `hubni_print_state` and `router_print_state` again with 22, `cmn_err` and 4. A zero `a1` ends with `panicspin`; a nonzero one ends with `cmn_err` (level 0) and the text "Fatal Craylink error." Established. Inferred: that 0x1220050 and its neighbour are the two LED registers, from the register table entry for `MD_LED0`.
- `hubii_eint_init` (`IP27/unix` at 0xc000000000032894,
  388 bytes, frame 48 bytes) arms the I/O interface error interrupt of one node. It takes the compact node number in `a0`. The vertex is the word at +0x5150 of the node record, found through the doubleword at absolute address 0xffffffffffffc400, the pointer it addresses and the index 8 * node; -1 calls `assfail` (source line 309) and goes on. It fetches the "_node" label with `hwgraph_info_get_LBL` and reads the doubleword at +0x128 of the node's I/O block (`0x9200000001c00000` plus the halfword at information +10 shifted left 32). With bit 13 of that value clear it stores the value back with bit 10 cleared (mask -1025) and returns. With bit 13 set it calls `intr_heuristic` (vertex, 0, -1, 4, vertex, "HUB IO error interrupt", level at 8(sp)); a result of -1 prints "hubii_eint_init: intr_reserve_level failed, cnode %d" with `cmn_err` (first argument 20) and returns. Otherwise it connects the level with `intr_connect_level` (the processor from the result, the level, 0, `hubii_eint_handler` at 0xc000000000034ed4, the vertex as an unsigned 32-bit value and 0); a negative result calls `assfail` (source line 339) and goes on. It then stores to +0x138 of the same block the word `(level & 0x7f) | 0x1000000`, ANDed with the literal 0xfffffffffffe00ff and ORed with `(nasid & 0x1ff) << 8`, where the NASID is the halfword at `compact_to_nasid_node` + 2 * node. It does not read +0x138 first, so every other bit of the stored word is zero. Established. Inferred: that +0x128 is `IIO_ILCSR` with bit 13 the link-up flag and +0x138 is `IIO_IIDSR`, from the register table.
- `hubii_eint_handler` (`IP27/unix` at 0xc000000000034ed4, 352 bytes, frame 32 bytes) services the I/O interface's error interrupt; its argument is the node vertex. It first calls `check_ni_errors` and, when that reports a network error, `hubni_error_handler` with "II interrupt" and 1. It then fetches the `_node` label, reads `IIO_WSTAT` (+0x8 of the node's I/O block) and, when bit 32 (the crazy bit) is set, picks a reason in this order: bit 9 "Micro Packet Retry Timeout", bit 6 "Crosstalk Tail Timeout", bit 5 "Crosstalk Credit Timeout", else reads `IIO_IMEM` (+0x1e8) and takes bit 0 "Hub Widget 0 has been Shutdown", bit 4 "BTE 0 has been shutdown", bit 8 "BTE 1 has been shutdown", else a fixed fallback string. It then calls `cmn_err` at level 0 (the panic level) with "Hub %d to Xtalk Link failed (II_ECRAZY) Reason: %s". With the bit clear, or if the call returns, it runs `hubiio_crb_error_handler` and `hubiio_prb_error_handler`, stores `0xffffff` to `IIO_IECLR` (+0x1f8), and clears bit 28 (mask `0x10000000`, the sent flag) of `IIO_IIDSR` (+0x138) by read-modify-write. Established, read in full against the IRIX 6.5.7 source of the same routine, which has the same order. Inferred: that clearing the sent flag lets the next error interrupt go out.
- `chktimeout_tick` (`IP27/unix` at 0xc000000000046984,
  384 bytes, frame 64 bytes) finds the earliest expiry among the processors' timeout queues and converts it into a tick count. It takes the kind in `a0` and the timeout word in `a1` (bits 31:25 name the processor), and passes `a1`, `a2` and `a3` on unchanged. The processor's record comes from `pdaindr` indexed by that field. When bit 0 of the word at +0x678 of the record is set it calls `do_chktimeout_tick` on record + 0x5d0; a nonzero result is the earliest expiry and goes to the conversion. Otherwise it loops over processors 0 to `maxcpus` - 1 (word at 0xc0000000014d2aa0), skipping those for which `cpu_enabled` is zero or whose +0x678 bit 0 is clear, and takes the first nonzero `do_chktimeout_tick` result. With no result it returns the unconverted value in `s0`: 0 when the first check ran, otherwise the doubleword at 0(sp), which this routine never stores before its load at 0xc00000000004699c. The conversion subtracts `PI_RT_COUNT` (0x9200000001030100) from the expiry. Kinds 0 and 3 then divide (signed) by the doubleword at 0xc0000000014d2b90 and kinds 1 and 4 by the doubleword at 0xc0000000014d2b88, each with a trap on a zero divisor; other kinds are not divided. A result below 1 becomes 1. Established.
- `kona_tport_reset_adaptor` (`IP27/unix` at 0xc00000000039b314,
  380 bytes, frame 96 bytes) resets one crossbar link and, once the link answers, reprograms a register block. It takes the node number in `a0` and the link in `a1`. The register block is at `0x92000000e0000000` plus `a0` << 32 (pool word 0xc0000000014cc1b8). The part field (bits 27:12 of the word at +4) is read: part 0 gives a mode of 3 for a revision (bits 31:28) below 3 and 4 otherwise, and any other part gives 4. After `us_delay` (1000) it saves the word at +0x10c + 0x40 * (`a1` & 7), stores 0 to +0x134 of the same block, and polls bit 31 of +0x114 with `us_delay` (2) between reads. The limit is as many counter ticks as `us_delay` (1000) took; on timeout it returns -1 with the control word not restored. When bit 31 is set it restores +0x10c, calls `hub_widget_flags_set` with the node, the link and 2, and builds a word from `a1` & 0xf, the mode shifted left 12 (mask 0xf000) and one of 0x2a40200 (bit 31 of the crossbar word at +0x154 clear) or 0x2640200 (set). It stores that word at +0x24, reads it back and stores 0x800000 at +0x6c, both through the pointer held at 0xc0000000014d48d8 (a different block from the one above), and returns 0. Established. Inferred: that +0x10c, +0x114 and +0x134 are a link control, status and reset register, from their offsets matching the Xbow link registers and the sequence matching `xbow_reset_link`.
- `nanotime_syscall` (`IP27/unix` at 0xc000000000047550,
  376 bytes, frame 32 bytes) builds the current time as seconds and nanoseconds from the free-running counter. It takes the result address in `a0` and writes a word of seconds at +0 and a doubleword of nanoseconds at +8. It raises the level with `splprof`, then reads under a retry loop on the words at 0xc0000000014d2b48 and 0xc0000000014d2b4c: the word and the doubleword of the base time record (the pointer at gp - 19488), the base counter at 0xc0000000014d2b50, `PI_RT_COUNT`, and the doublewords `adjtime_RTC`, `adjtime_delta` and `adjtime_nanos`. The elapsed counter ticks are `PI_RT_COUNT` minus the base counter. When the counter is below `adjtime_delta + adjtime_RTC` and `adjtime_delta` is nonzero, the adjustment is scaled to `adjtime_nanos * elapsed / adjtime_delta`; otherwise it is the full `adjtime_nanos`. The nanoseconds are the base value (low 32 bits) plus 800 * elapsed, plus the adjustment, plus `timetrim * elapsed / 1250000`; the loop then subtracts 1,000,000,000 and counts seconds until the value is below that. The seconds are the base word plus the count. When the new seconds exceed the word `time` (0xc0000000014d39e8) it takes the lock at 0xc0000000014d2b3c (`mutex_spinlock_spl`, `splprof`), raises `time` to the seconds if still lower, and unlocks. It restores the level with `splx` and returns nothing. Established.
- `mdir_xlate_addr_mem` (`IP27/unix` at 0xc000000000049974,
  376 bytes, frame 16 bytes) writes the name of the memory module position of a failing data bit into a buffer. It takes the buffer in `a0`, the memory address in `a1` and the bit position in `a2` (negative for an unknown bit; the code groups positions in blocks of 18 below 72), and returns what `sprintf` returns. A module number `t` is formed as bits 33:32 of `MD_MEMORY_CONFIG` (the doubleword at 0x9200000001200018) XORed with bits 31:29 of the address. The word read through 0x9000000010000090 chooses the naming. When it is nonzero the text is "SLOT%lld line %lld" with slot 2 * t + 1 plus 1 for bit positions 36 and up, and line = (0 for bit groups 0 to 17 and 36 to 53, else 36) + (18 when bit 3 of the address is clear, else 0) + the position modulo 18; a negative position gives "SLOT%lld and/or SLOT%lld" with 2 * t + 1 and 2 * t + 2. When it is zero the text is "MM%c%c%c line %lld" with 'X' for t below 4 and 'Y' otherwise, 'L' or 'H' for positions below or above 36, the digit '0' + t, and the line with the same group offset plus 18 when bit 3 of the address is set, else 0, plus the position modulo 18; a negative position gives "MM%cH%c and/or MM%cL%c". Established.
- `du_conpoll` (`IP27/unix` at 0xc00000000017dd5c,
  376 bytes, frame 32 bytes) polls the serial console for a break-in character while the kernel debugger is enabled. It takes no arguments and returns nothing. Nothing happens unless the halfword `kdebug` is nonzero and `console_is_tport` is zero. With `console_device_attached` zero, or no console port (the pointer `the_console_port` null), it calls `console_debug_poll` and returns. Otherwise it needs the pointer at absolute address 0xffffffffffffc020 to be nonzero and `spinlock_islocked` to report clear for `strhead_monp_lock`, `str_intr_lock` and the lock at +16 of the pool object at 0xc0000000015098b0, and the byte at 0xffffffffffffc04f to equal 1. It then takes the port with `sio_lock_port`; zero returns. When the low 32 bits of `PI_RT_COUNT` have advanced past the stored stamp (the word at 0xc0000000014d3574) by more than `timer_freq`, it stores the new stamp, and then reads one byte through the port's method at +72 of its operations table. The read happens when the port's queue pointer (+16) is null or its halfword at +12 minus the one at +14 is 0x100; otherwise it calls the routine at 0xc000000000179c58 and falls to the unlock. A positive count adds to `du_chars_lost` (0xc0000000014d3570), and a received byte equal to 1 unlocks the port with `sio_unlock_port` and calls `debug` with the text "ring". Every other path unlocks with `sio_unlock_port` and returns. Established.
- `llp_pfail_barrier` (`IP27/unix` at 0xc00000000003e1f8,
  368 bytes, frame 16 bytes) is a two-stage rendezvous that waits for a shared counter to reach a multiple of the participant count, for a bounded time, and logs when the time ran out. It takes no arguments and returns nothing. On entry it reads the Hub real-time counter once (the doubleword at 0x9200000001030100, pool word 0xc0000000014cc150), scales it to counter x 800 / 1000 (shifts and adds build x 800, then `ddivu` by 1000) and adds 500000 (0x7a120); the sum is the deadline, in those scaled units, held in `a1` and shared by both stages. Stage one adds 1 to the word at 0xc0000000014d2b24 in an `ll`/`sc` loop (the retry is the branch-likely `beqzl` at 0xc00000000003e234), reloads the word and divides it by the word at 0xc0000000014d3e18 (a signed `div`, with a `teq` that traps with code 7 on a zero divisor). A zero remainder ends the stage. Otherwise it polls: it rereads the counter, scales it the same way, and loops while the scaled value is below the deadline, retesting the remainder before each reread; when the scaled value reaches the deadline it zeroes `a1` (the `move` at 0xc00000000003e2c0) and leaves the stage. Stage two repeats this on the word at 0xc0000000014d2b28 with the same `a1`; a deadline zeroed by stage one makes the compare false at its first reread, so stage two does not wait, though it still adds its 1. The routine never subtracts or resets either counter. At the end a nonzero `a1` returns quietly; a zero `a1` calls `cmn_err` with level 4 and the text "llp_pfail_barrier: expired" and a newline, restores `ra` from 0(sp) in the delay slot of the return jump, and returns. The two branch-likely instructions are the `beqzl` retries at 0xc00000000003e234 and 0xc00000000003e2d4. Established. Inferred: that the counters count processors reaching the barrier and the word at 0xc0000000014d3e18 is their number, because it is used only as the divisor; the purpose of the barrier, from the symbol alone. The wait is 500,000 microseconds, half a second: the counter times 800 over 1000 is microseconds at the established 800 ns tick ([real-time-counter.md](real-time-counter.md#counter-and-rate)).
- `do_intr_block_bit` (`IP27/unix` at 0xc000000000038834,
  364 bytes, frame 96 bytes) blocks or unblocks one interrupt level of one processor by changing one bit of that processor's Hub interrupt mask. It takes the compact processor number in `a0`, the level in `a1` and the action in `a2`; `intr_block_bit` calls it with 1 and `intr_unblock_bit` with 0. It first calls the static routine at 0xc000000000038390 with `a0` and `a1` and four stack addresses. That routine indexes the table at the pool word 0xc0000000014cd348 by 16 x `a0`, takes the pointer at +8 of the entry (the processor record) and, for a level below 64, stores through the four addresses the address record + 1432, the doubleword at record + 1448, 0 and the level; for 64 and above it stores record + 1440, the doubleword at record + 1456, 1 and the level less 64. It returns nothing. The first stored doubleword is the address of an in-memory copy of the mask word; the second is a pointer whose +7680 holds a lock and whose +7688 holds the doubleword passed as the lock's second argument. The routine takes that lock with `mutex_spinlock_spl`, builds 1 shifted left by the reduced level (`dsllv`), and updates the copy: with `a2` nonzero it ANDs the copy with the complement of the bit, with `a2` zero it ORs the bit in, and either way stores the copy back with `sd`. It then writes the copy to a Hub processor-interface mask register at 0x92000000018000a8, 0x92000000018000b0, 0x92000000018000b8 or 0x92000000018000c0 plus the node number shifted left 32, where the node number is the halfword read through the table at the pool word 0xc0000000014cd350 and indexed by the halfword at record + 1058. The byte at record + 1312 chooses the pair: zero uses the registers at 0xa8 (selector 0) and 0xb0 (selector 1) and nonzero those at 0xb8 and 0xc0. Only when `a2` is nonzero does it then read the register back and compare it with the copy (an `xor`, the result stored at 24(sp)), repeating, with no bound, until the two are equal; the compare is unrolled four times in the loop at 0xc000000000038910. Setting a bit performs no read-back. It ends with `mutex_spinunlock` on the same lock and the token that `mutex_spinlock_spl` returned, and returns nothing. Established. Inferred: that a nonzero `a2` blocks the level, because clearing a mask bit masks the interrupt and `intr_block_bit` passes 1; and that the read-back makes the mask change take effect before the routine returns.
- `klsave_spool_registers` (`IP27/unix` at 0xc000000000033c44,
  360 bytes, frame 80 bytes) records two words from the Hub error spool, with a timestamp, in a board record found through the node's configuration list. It takes the first word in `a0`, the second in `a1` and a flags word in `a2`, of which only bit 0 is tested, and returns nothing. It reads the doubleword at 0x9200000001000020 (pool word 0xc0000000014cc1a8), the processor-interface register that `get_slice` also reads, and keeps its low 32 bits, sign-extended, at 8(sp) as the slice index. It calls `get_nasid` and forms 0x9600000000000000 + (nasid << 32) | 0x2000, reads the doubleword at +72 of it, keeps its low 40 bits under that window, and reads the word at +20 of the result. When that word is zero the first board address is zero; otherwise the address is the word plus (nasid << 32), masked to 40 bits and ORed with 0x9600000000000000, with three more `get_nasid` calls at 0xc000000000033cbc, 0xc000000000033cc4 and 0xc000000000033ccc. It calls `find_lboard` with that address and the type 17 and returns when the result is zero, then `find_first_component` with the board and the type 2 and returns when that is zero. The component's word at +48, plus ((board >> 32) & 0xff) << 32, masked and ORed with 0x9600000000000000, is the base. With bit 0 of `a2` clear and a zero base it returns; with the bit set the base is moved up by 392 (and cannot be zero). It then stores, with the slice index times 8 added to the base, `a1` at +64, `a0` at +48 and the doubleword at 0x9200000001030100 (the Hub real-time counter, pool word 0xc0000000014cc150) at +32, in that order. Established. Inferred: that the two words are the Hub error status registers and the three arrays hold the latest error log of each slice, because `hubpi_spool_get_next` passes its two status words and 2 when it calls this routine; and that board type 17 is the node board, from nothing but the constant.
- `save_cache_error` (`IP27/unix` at 0xc00000000002f0e0,
  360 bytes, frame 32 bytes) writes three values passed by the caller and the Hub real-time counter into the record of the calling processor slice, which it finds by walking the node's board list. Its arguments are a word in `a0`, a doubleword in `a1` and a doubleword in `a2`, spilled to 0(sp), 16(sp) and 8(sp). It returns nothing. It calls `get_nasid` once, sign-extends the result as 16 bits and shifts it left 32 (`dsll32` 16, `dsra32` 16, `dsll32` 0), adds 0x9600000000000000, reads the doubleword at +72 of the result with 0x2000 ORed in, keeps its low 40 bits, ORs them under that window and reads the word at +20; a zero word ends the routine. The first board is that word plus the node bits, masked to 40 bits under 0x9600000000000000. The loop tests whether the byte at +5 of a board, masked with 0xf0, equals 16, and if not follows the word at +0 (the next board, added to the board's own bits 39:32 shifted left 32, masked, windowed), ending the routine when the link is zero. On a match it reads the byte at +23 as a component count and returns when that is 0 or less. It then walks the components: component i's pointer is the word at board + 36 + 4 x i with the same node bits added, masked and windowed. A component is chosen when its first byte equals 1 and its byte at +24 equals the doubleword at 0x9200000001000020 (pool word 0xc0000000014cc1a8; the full doubleword is compared with the zero-extended byte). For the first chosen component it takes the pointer in the word at +48 of that component (same masking) and stores, in this order, the doubleword `a2` at +24, the doubleword `a1` at +16, the low word of `a0` at +8, the byte 1 at +56 and the doubleword at 0x9200000001030100 (pool word 0xc0000000014cc150, the Hub real-time counter) at +0; then it returns without examining further components. If no component qualifies it returns without a store. Established. Inferred: that the two selection constants (the byte 16 at +5 and the byte 1 at +0) pick the board and component that hold per-processor error records, and that the three values are cache-error registers, from the symbol alone; the stores are the only evidence of the record layout.

- `hub_setup_prb` (`IP27/unix` at 0xc00000000003c338, 148 bytes; the same code in `IP27boot/kernel.o` at 0x231b8 and `IP35boot/kernel.o` at
  0x22d5c) programs one I/O-interface request-buffer entry (`IIO_IOPRB`, layout in [devices/hub_windows](../hub_windows/registers.md)). Arguments: node in `a0`, widget in `a1`,
  credit in `a2`, mode in `a3`. Established, read in full.
  - Address: the entry for widget 0 is index 0 and widgets 8 to 15 are indexes 1 to 8 (`widget - 7`). The entry is the doubleword at
    `0x9200000001c00000 + (node << 32) + 0x198 + 8 * index`, which is the node-addressed alias `0x9200000001800000` plus the I/O block `0x400000`
    plus the register offset. The constant is a literal in the object's `.lit8` pool, not a relocation or a value set at run time: it is at gp-24536
    in `IP27/unix` (file bytes at 0xc0000000014cc198, gp 0xc0000000014d2170), at gp-32672 in `IP27boot/kernel.o` and at gp-32720 in `IP35boot/kernel.o`, and
    reads `0x9200000001c00000` in all three. The node shift is 32 in the IP27 builds (`dsll32 ...,0`) and 33 in the IP35 build (`dsll32 ...,1`).
    The same registers through the local alias are at `0x9200000001400198 + 8 * index` (local alias `0x9200000001000000` plus `0x400000`); that
    alias is established for the I/O block by the literals `0x9200000001400130` and `0x92000000014001f8` in the same pools, but no request-buffer
    access uses it.
  - Field arithmetic, one read-modify-write: bits 47:43 are set to 1 (cleared by mask `0xffff07ffffffffff`, then bit 43 ORed in); bits 42, 37:24, 21:8 and 7:0 are cleared
    by mask `0xfffffbc000c000ff` and the low byte; bit 42 is then set when the effective mode is not 1; the low byte is the credit argument masked to eight bits.
    Bits 41:40, 39:38, 23:22 and 63:48 keep their old value, so the error bits are not touched.
  - Effective mode: when the kernel variable `force_fire_and_forget` is nonzero, mode 1 becomes 2 unless `ignore_conveyor_override` is also nonzero. In the linked
    IP27 kernel `force_fire_and_forget` is initialised to 1 and `ignore_conveyor_override` to 0 (`.sdata` at 0xc0000000014caf54 and 0xc0000000014caf58), so every
    entry the kernel programs ends with bit 42 set. The two variables are undefined in the held IP35 relocatable objects and no linked IP35 kernel is held, so the IP35 default is unknown.
  - What the bits are: the shipped IP27 PROM's register table (6.156 image, the II_IPRB0 record at 0xd7ae8 with ten field records, listed in the register inventory) names bit 42 `F`, bits 47:43 `OF_CNT`, bits 41:40 `M`,
    bits 37:24 `BNAK_CNT`, bits 21:8 `ANAK_CNT`, bits 7:0 `CREDITS` and bit 48 `ERROR`; the IP35 6.210 PROM table names bit 7:0 `C` and bit 42 `F` too. The public SN0 Hub header names bit 42 `fire_and_forget`
    ("launch the write without a response"). The kernel's own names agree (`force_fire_and_forget`, and `hub_widget_flags_set` below). So bit 42 is the fire-and-forget flag (established as a name in four sources); what the
    Hub does differently with it is under "What bit 42 changes" below. Mode 1 is the conveyor mode by the kernel's variable names (`ignore_conveyor_override`), inferred.
  - Reset: the IP27 PROM table gives every field zero except `CREDITS`, which is 1, for II_IPRB0 and for the group shared by II_IPRB8 to II_IPRBF (their records carry the same ten-field group). So the entries reset to 1 (established as the table's value; the
    IP35 table's `C` reset is 0xf, [bedrock_ii](../bedrock_ii/registers.md)).
  - Credit field: the kernel programs 1 or 3 and never anything else (below). Bits 7:0 are named `CREDITS` by the IP27 PROM. That they limit the PIO requests the I/O interface may have outstanding to the widget is established from the IRIX source (below) and agrees with the
    reset of 1 (the smallest working value before software sets a widget up) and the kernel's use (1 for a crossbar at widget 0, 3 for everything else). No shipped text describes the counting; what it does is under the unknowns at the end of this routine.
  - **Layout and use in the IRIX source (established).**
    The request buffer's layout in the kernel header is: bits 7:0 PIO credits (`xtalkctr`), 21:8 and 37:24 two fourteen-bit NAK counters (`anakctr`,
    `bnakctr`; what they count is in a PIO flow document the source only points to), 41:40 the two-bit mode (0 normal, 1 collect A, 2 service A: refuse B and accept A, 3 service B), 42 fire-and-forget, 47:43 a
    five-bit overflow count (a performance counter), 48 error ("the widget returned a write response with an
    error"). The kernel calls the NAK counters, the mode and the overflow count status fields to be used only when
    cleaning up after an error. The kernel's helper sets bit 42 whenever the requested style is not "conveyor belt" and
    clears it for conveyor belt, and in the same store zeroes the NAK counters, sets the overflow count to 1 and writes the
    credits.
  - **What bit 42 changes.** With it **clear (conveyor belt)** each PIO write waits for a write response from the widget
    and the Hub tracks the in-flight writes (the "conveyor belt" of the kernel's comments); a response carrying an error sets
    the entry's error bit (48), which is how the kernel's error handler finds a failed PIO write. With it **set (fire-and-forget)** the Hub launches the write without
    asking for a response (the header's own words); that no write error can then come back is inferred. The kernel switches to fire-and-forget
    for every entry when any CPU's PROM did not force the PI error status register (see
    [what IRIX expects from the Hub error registers](../../software/kernel/ip27/hub-register-expectations.md)), and it
    leaves the crossbar entry (widget 0) in fire-and-forget at all times because the crossbar returns no response to a
    write to its link-reset register.
  - **What the credit field does.** It is the number of PIO requests the Hub may have outstanding to that widget. The
    kernel sets 1 for a crossbar at widget 0 (the source says it assumes the crossbar handles one) and 3 for a Bridge
    ("Bridges can only handle three requests"), and 3 for every widget 8 to 15.
  - **Bedrock reset.** For the Bedrock the 6.210 table gives `0xf` to credits for entry 0 (widget 0) and for the eight entries at
    `0x4001a0` to `0x4001d8` ([bedrock_ii](../bedrock_ii/registers.md)). The PROM and kernel program every entry at the start of every boot, so the Hub reset
    value matters only until `hubio_init` runs.
  - Unknown: whether the credit count reloads on its own, what the Hub does with a request past it, and how a widget's own link credit relates to it.
    Routes tried: both kernels, both PROM tables, the public header (names and positions only), the crossbar and Bridge specifications. Would be settled by
    a Hub specification, or by a hardware test that issues more PIO writes than the credit to a slow widget and watches the error and NAK counters.
- `hub_set_piomode` (`IP27/unix` at 0xc00000000003c3cc, 240 bytes) takes the node and a mode. It saves the node's outbound widget access mask (`IIO_IOWA`, `+0x110` of the I/O block, doubleword at 272 from the alias),
  writes it zero, and restores it after programming (so no PIO is launched to a widget while its entry changes); on the console node it holds the console buffer lock around that window. Widget 0 gets credit 3 and the given mode when bit 17 of `IIO_IWCR` (`+0x400020`, the direct-connect bit) is set, otherwise
  credit 1 and mode 2. Widgets 8 to 15 get credit 3 and the given mode. Established, read in full. `hubio_init` (0xc00000000003b438) calls it once per node with mode 2 (call at 0xc00000000003b540),
  so on every IP27 system, graphics or not, all nine entries leave start-up with bit 42 set, credit 1 or 3. Nothing in the kernel distinguishes an Onyx2 here.
  The IP35 build of the routine (`IP35boot/kernel.o` at 0x22df0) differs in two ways: widget 0 on a crossbar-connected node also gets the given mode rather than a fixed 2, and its `hubio_init` calls it with mode **1** (call at 0x22034), so bit 42
  stays clear there unless `force_fire_and_forget` is set, whose IP35 default is not held. `io_xswitch_widget_init` calls it with mode 2 at two sites (0xbfcc and 0xc0c4, under conditions not decoded here). Established, read in full.
- `hub_widget_flags_set` (`IP27/unix` at 0xc00000000003c4bc, 76 bytes) takes node, widget and a flags word. Flag bit 0 calls `hub_setup_prb(node, widget, 3, 1)` and otherwise flag bit 1 calls it with `(3, 2)`; it returns 1.
  Established. Callers: `hub_device_flags_set` (from `xbridge_attach`) and `kona_tport_reset_adaptor` (flags 2); `hub_widget_reset` (reached from the InfiniteReality reset through `xwidget_gfx_reset`) calls `hub_setup_prb(node, widget, 3, 2)`, as the IP35 InfiniteReality attach does when the text port is active ([graphics widget attach](../../platforms/ip35/graphics-widget-attach.md)).

## Routines in the IP27 `hubspc.o` build

One entry per routine, read in full from the IRIX 6.5.30 IP27 `hubspc.o` (`IP27/usr/cpu/sysgen/IP27boot/hubspc.o`, a relocatable
object). Addresses are offsets in its `.text`. The object registers two special-file drivers on the node controller vertex and
keeps a list that ties each device node it creates back to its controller. The list head is the doubleword at the start of
`.sbss` and the spinlock `cpuprom_spinlock` is the word at `.sbss` +8. A list record is 16 bytes: +0 holds the device vertex,
+4 the controller vertex and +8 the next record. The `.srdata` literal pool has four doubleword slots: the `.rodata` base,
`compact_to_nasid_node`, `mem_refcnt_attach` and `cpuprom_attach`, in that order. The `.rodata` strings are `_detail_invent`
(+0), `prom` (+16), `hubspc_` (+24) and `promlist` (+32). `.lit8` holds `0x90000000100000a4`, `0x90000000100000a0`,
`0x9200000001a00000` and the mask `0xffc00fffffffffff`. A device vertex carries a small integer set with `device_info_set` and
read back with `device_info_get`: 1 marks the `prom` node `cpuprom_attach` makes; every routine below that dispatches on it
treats 0 as the other driver (`mem_refcnt_*`, from another object) and anything else as an error.

- `prominfo_add` (`IP27/usr/cpu/sysgen/IP27boot/hubspc.o` at 0x0, 100 bytes)
  takes the controller vertex in `a0` and the device vertex in `a1`. It allocates a 16-byte record with `kmem_alloc` (flags 0),
  stores `a0` at +4 and `a1` at +0 (that store sits in the delay slot of the `mutex_spinlock` call on `cpuprom_spinlock`), links
  the old list head at +8 and makes the new record the head, then releases the lock with `mutex_spinunlock` (the head store is in
  its delay slot). New records go on the front. It returns nothing of its own. Established.
- `prominfo_del` (`IP27/usr/cpu/sysgen/IP27boot/hubspc.o` at 0x64, 120 bytes)
  takes a device vertex in `a0`. Under `cpuprom_spinlock` it walks the list from the head comparing the word at +0 of each
  record, and on a match stores that record's +8 into the link that pointed at it (the head or the previous record's +8). It
  makes no call to free the record. With no match it changes nothing. No routine of this object calls it. Established.
- `prominfo_nodeget` (`IP27/usr/cpu/sysgen/IP27boot/hubspc.o` at 0xdc, 112 bytes)
  takes a device vertex in `a0` and returns the word at +4 of the first record whose +0 equals it, or 0 when none does. It
  releases the spinlock before the match's +4 is loaded: the load is in the delay slot of the branch that follows the
  `mutex_spinunlock` call. Established. Inferred: the result is the controller vertex that `cpuprom_attach` paired with the
  device, because `prominfo_add` stores its first argument at +4 and `cpuprom_map` passes the result to `hubdev_prombase_get`.
- `cpuprom_detailed_inventory_info_add` (`IP27/usr/cpu/sysgen/IP27boot/hubspc.o` at 0x14c, 128 bytes)
  takes the device vertex in `a0` and the controller vertex in `a1`. It gets the compact node number with `hubdev_cnodeid_get`
  on `a1` (cut to 16 bits), allocates a 32-byte inventory record with `klhwg_invent_alloc` (class argument 21), stores 1 at +20
  and 1 at +4 (a byte), the word read from `0x90000000100000a4` at +12 and the word read from `0x90000000100000a0` at +16,
  attaches the record to the device vertex under the label `_detail_invent` with `hwgraph_info_add_LBL`, and exports that label
  with `hwgraph_info_export_LBL` (length 32). Established. The two words are the PROM's version (`0xa0`) and revision (`0xa4`) from the flash configuration block (established from the IRIX 6.5.7 PROM source, which lays the block out with those two fields at those offsets; [the stored-state page](../../software/firmware/ip27/prom-module-controller-and-stored-state.md) has the layout and the 6.156 values 6 and 156); the kernel copies them unchanged into an inventory record labelled `_detail_invent`. The two addresses are not Hub registers: with the
  uncached 0x90 top byte they are in the local boot space (the node's boot PROM and other directory-bus devices; Bedrock page, "The
  `window-18` space"), at offsets 0xa0 and 0xa4 (established from the shipped address map).
- `cpuprom_attach` (`IP27/usr/cpu/sysgen/IP27boot/hubspc.o` at 0x1cc, 128 bytes)
  takes the controller vertex in `a0`. It calls `hwgraph_char_device_add` with that vertex, the name `prom`, the prefix `hubspc_`
  and a stack slot that receives the new device vertex, then `device_inventory_add` (that vertex, class 21, 1, three zeros),
  `cpuprom_detailed_inventory_info_add` (device, controller), `device_info_set` (device, 1) and `prominfo_add` (controller,
  device). It always returns 0 and ignores the status of every call; the first `hubdev_cnodeid_get` result is unused. Established.
- `cpuprom_map` (`IP27/usr/cpu/sysgen/IP27boot/hubspc.o` at 0x24c, 204 bytes)
  takes the device vertex in `a0`, a map handle in `a1` and a length in `a3`. It calls `prominfo_nodeget` and returns 5 when
  nothing is found. Otherwise it maps the controller's PROM base with `v_mapphys` (handle `a1`, the base from
  `hubdev_prombase_get`, length the smaller of `a3` and `0x10000000`) and returns a nonzero status unchanged. On success it takes
  the nasid from the halfword table `compact_to_nasid_node` indexed by the compact node number, reads the doubleword at
  `0x9200000001a00000 + (nasid << 32) + 24`, clears bits 53:44 with `0xffc00fffffffffff` and ORs in `257 << 44` when the byte at
  `0xffffffffffffc523` is zero or `121 << 46` when it is not, stores it back and returns 0. Established. It is the same
  sequence as the `IP27/unix` copy described under "Routines of the IP27 kernel" for `cpuprom_map`, which names the doubleword
  `MD_MEMORY_CONFIG`; the third argument is ignored here.
- `cpuprom_unmap` (`IP27/usr/cpu/sysgen/IP27boot/hubspc.o` at 0x318, 8 bytes)
  returns 0 at once and touches no register or memory, so mapping the PROM window leaves nothing to undo. Established.
- `hubspc_init` (`IP27/usr/cpu/sysgen/IP27boot/hubspc.o` at 0x320, 52 bytes)
  registers the two drivers with `hubdev_register`, `mem_refcnt_attach` first and `cpuprom_attach` second, then calls
  `spinlock_init` on `cpuprom_spinlock` with the name `promlist`. Established.
- `hubspc_open` (`IP27/usr/cpu/sysgen/IP27boot/hubspc.o` at 0x354, 116 bytes)
  takes a pointer to the device number in `a0` and three more arguments. It reads the word at that pointer, passes it to
  `device_info_get`, and on 0 returns `mem_refcnt_open` called with the four original arguments. On 1 it calls `cap_able` with
  `1 << 37` and returns 0 when that grants the capability and 1 when it does not (`sltiu` on the result sits in the delay slot of
  the jump back). Any other value returns 19. Established.
- `hubspc_close` (`IP27/usr/cpu/sysgen/IP27boot/hubspc.o` at 0x3c8, 108 bytes)
  takes the device number in `a0`. `device_info_get` of it selects: 0 returns what `mem_refcnt_close` returns for the four
  original arguments, 1 returns 0 without calling anything, any other value returns 19. Established.
- `hubspc_map` (`IP27/usr/cpu/sysgen/IP27boot/hubspc.o` at 0x434, 156 bytes)
  returns 6 without further work when the fourth argument `a3` is 0. Otherwise it calls `device_info_get` on `a0` (twice with the
  same argument; the first result is overwritten), then on 0 returns `mem_refcnt_mmap` called with all five arguments, on 1
  returns `cpuprom_map` called with `a0` to `a3` (the fifth argument is dropped), and on any other value returns 19. Established.
- `hubspc_unmap` (`IP27/usr/cpu/sysgen/IP27boot/hubspc.o` at 0x4d0, 96 bytes)
  takes the device number in `a0` and a second argument. `device_info_get` of `a0` selects: 0 returns `mem_refcnt_unmap` of both
  arguments, 1 returns `cpuprom_unmap` of both (so 0), any other value returns 19. Established.
- `hubspc_ioctl` (`IP27/usr/cpu/sysgen/IP27boot/hubspc.o` at 0x530, 124 bytes)
  takes six arguments with the device number in `a0`. `device_info_get` of it selects: 0 returns `mem_refcnt_ioctl` called with
  all six, 1 returns 0 without examining the request, any other value returns 19. Established. So the `prom` node accepts every
  ioctl request and does nothing for it.

## Reading the node's one-wire identity

Also called: NIC, number in a can, Hub NIC, Microlan, one-wire, DS2505, DS1982, `hub_nic_get`, `MD_MLAN_CTL`, `ADVERT_HUB_NIC`.
Ratings: **established** from the IRIX 6.5.7 PROM and kernel source (written in our own words); not re-read in the 6.156 binary.

- **Register `MD_MLAN_CTL` (`0x2000a8`).** Bit 0 `MLAN_RD_DATA`: the data bit sampled from the wire. Bit 1 `MLAN_DONE`: the pulse has
  finished. Bits 9:2: the sample point and bits 19:10 the pulse length (microsecond counts). Two 7-bit phase fields sit at shifts 20
  (`PHI0`) and 27 (`PHI1`). The public header's reset constant is `(0x31 << 27) | (0x31 << 20)` (`0x18b100000`); the IRIX register table gives `0x18b100002`, with
  the done bit set, and neither is a hardware read ([the register's page](../hub_md/registers-extra.md#register-md_mlan_ctl)). The header's `PHI0` mask repeats
  `PHI1`'s position (`0x7f << 27`) against its shift constant of 20; `PHI0` at 26:20 follows the shift. The PROM's access routine writes the phase bits with the
  pulse and sample values, spins reading until `DONE` is set, sleeps the stated delay, and returns the data bit.
- **What is read.** The PROM runs the one-wire Search ROM on the Hub board's bus, reads each part's 64-bit ROM code (family byte, 48-bit
  serial, CRC-8), and for the manufacturing parts (family `0x0b` DS2505, or `0x09` DS1982) follows the redirection map and reads pages A and
  B into a text record of the form `Part:...;Name:...;Serial:...;Revision:...;Group:..;Capability:..;Variety:..;Laser:<12 hex digits>;`.
  The NIC is the hex number after `Laser:`. The result is accepted only if the record contains `IP27` or `IP31`; otherwise the NIC is all
  ones. Failures are "not present", "failure reading", a CRC failure, a redirection loop and an invalid-parameter result.
- **What compares it.** The local master advertises the 48-bit NIC in `NI_SCRATCH_REG0`. If the NIC is 0 or all ones, the PROM uses the base
  I/O board's NIC, then a random value. Discovery uses it to recognise a Hub reached by two routes (`discover_find_hub_nic`): 0 means a
  headless node, all ones means alive but not yet read. Global and partition master arbitration picks the lowest NIC within the highest
  priority group. Messages print it. Nothing compares it with an expected value, so the firmware checks identity and order only, and
  checks content only through the CRC and the `IP27` or `IP31` substring.
- **Not read.** The Hub-board part's own manufacturing content beyond those fields, and the Origin 300 equivalent (see the Bedrock page).

## Bring-up and software expectations

The sequences are under [Access sequences](#access-sequences-established-unless-marked) (identity, timer, error
initialisation, error clear, router access, junk bus) and the routine readings below. The node-number change and what
protects it are in [config-write-timing.md](config-write-timing.md); the one-wire identity read is
[below](#reading-the-nodes-one-wire-identity). What the kernel and PROM expect, in short (established from
disassembly; established where the IRIX source also states it and the text names it):

- `get_nasid` reads the node number from `0x600000` bits 16:8, `get_hub_chiprev` reads the chip revision from bits 7:4,
  `get_slice` reads `0x20`; `hub_error_init` clears, writes the masks, reads the error stack addresses and connects the PI
  error interrupt; `hub_rtc_init` enables the real-time interrupts and disables profiling.
- The PROM's discovery uses the Hub's one-wire identity to tell a node reached by two routes from two nodes.

## Timing and ordering

A configuration write (node number, cached-alias size, region present, memory configuration) takes effect with no stated
latency or ordering rule in any held document; the PROM serialises a node-number change itself (rendezvous, uncached
mapping, flush, three writes between `sync` instructions, delays) and IRIX writes the others once at `mlreset` with plain
stores. See [config-write-timing.md](config-write-timing.md) and
[runtime-address-decode-changes.md](runtime-address-decode-changes.md). Timer, counter and compare ordering is in
[real-time-counter.md](real-time-counter.md); the interrupt modify and pending ordering is in
[interrupt-delivery.md](interrupt-delivery.md).

## DMA and byte order

- Incoming widget DMA is one fixed identity transform in the Hub (the node number rides in the address as a processor would
  form it); any mapping or byte swap is the widget's (the Bridge's), see
  [Incoming DMA](io-interface.md#incoming-dma-how-a-widgets-memory-address-reaches-node-memory). Established from the IRIX
  6.5.7 Crosstalk address header.
- The block transfer engines are the Hub's own DMA engines: [bte.md](bte.md#dma-interrupts-and-byte-order).
- Byte order: registers are 64 bits wide and accessed whole by every consumer read; no Hub byte-swap mode is known
  (inferred from absence in the register set). Unknown: behaviour of sub-doubleword accesses, which no consumer examined
  issues; would be settled by a Hub specification.

## Revision differences

Established (kernel disassembly; established where the IRIX source states it): the chip revision, a four-bit field of `0x600000`, gates
behaviour. `per_hub_init` compares it with 5 and 6 and writes a workaround register (`0x2000e0`) when it is below 5, or 5
with a tunable set; the block-transfer clear routine picks one transfer mode below revision 5 and another from revision 5 up;
zero-fill transfers are used only from revision 2.3 (a "version 2.3 or better" string, the mapping from the field to a
version being the public header's, inferred); and the kernel appears to stop the block transfer engines of a hub older than
revision 5 when a push from a thread completes (inferred). Which revision introduced which fix is not stated; a Hub revision guide would settle it.

**Revision codes (IRIX source, established).** The field's values are 1 = Hub 1.0, 2 = 2.0, 3 = 2.1, 4 = 2.2, 5 = 2.3 and 6 = 2.4. The 6.5.7 kernel's workaround-flag switch has a case for each of codes 2 to 6 and a default for the rest. **By product (published `hinv` captures, observed on those machines; carrying one to its whole product is inferred):** an Onyx2 deskside with a 195 MHz R10000 and a 97.5 MHz Hub reports 3; an Onyx 200 with a 90 MHz Hub and an Origin 2000 board with a 250 MHz R10000 and a 100 MHz Hub report 5; an SGI 2100 with 350 MHz R12000 processors and a 100 MHz Hub reports 6 (IRIXnet and Nekonomicon forum threads and a Silicon Graphics User Group thread; the Origin 200 captures with 3 and 5 are in [hub_ni](../hub_ni/README.md#byte-order-revisions-errata-and-wiring)). In these captures the code does not follow the Hub clock (5 appears at 90 and 100 MHz); none reports 4. **Widget revision (`IIO_WID` bits 31:28):** the vendor table's reset is 1 (inferred, as above); no held capture or shipped code reads it for a product, and the kernel's inventory revision comes from `NI_STATUS_REV_ID`, so the per-product value is unknown. A read of `0x400000` on each product would settle it.

## Errata and driver workarounds

- `HUB_REV_WAR_CTRL` (`0x2000e0`): written with bits 12:8 set to 1 for hub revisions below 5, or revision 5 with the
  kernel tunable `enable_poq_war` set. The field's meaning is not read (the name suggests an outgoing-queue workaround,
  inferred).
- `hub_ifdr_fix_value`: before rewriting the I/O FIFO depth register the kernel polls two queue-depth registers (`0x2000d0`,
  `0x2000d8`) until bits 23:17 read zero, saving the value on a time-out. Inferred reading: rewriting the depth while
  requests are queued is unsafe.
- The kernel's block-transfer error handler was meant to load the control register but a mistyped pointer scales the offset
  and the load never reaches the register (the same in 6.5.5 and 6.5.7); see [bte.md](bte.md#programming-completion-and-errors).
- The PI write-buffer time-out comes up at one value, the PROM sets another and the kernel writes different ones for
  systems with a metarouter (see [Open](#open)).

- **Reply-level register offset conflict in the IRIX sources.** The IRIX 6.5.7 processor-interface header and the public
  Linux header both place `PI_REPLY_LEVEL` at `0x00_0060` (inside the main block); only the IRIX machine-readable
  register table (the Hub description table) gives it `0x01_0060`. Verified in the IRIX 6.5.7 tree: header `0x000060`, table
  `0x010060`. Take `0x00_0060` (**established**: two sources agree and the table is known to carry transcription slips,
  for example the register at `0x02_0068` is listed there as "PI_UNUSED" with the note "currently in use for soft reset
  support" and reset value 1, while the header calls it `PI_HARDRESET_BIT`). No guest read touches the register, so
  the conflict blocks nothing, but the table's unusual offsets want a second source each. `registers.toml`
  (`pi_reply_level`, `0x60`) already follows the header.

## Board wiring

- The Hub's interrupt pins on the Bridge and carrier boards: [interrupt-delivery.md](interrupt-delivery.md#carrier-bridges-which-levels-and-how-intb-reaches-the-bridge).
- Widget numbers on a direct Hub-to-Bridge link: [io-interface.md](io-interface.md#widget-numbers-on-a-direct-hub-to-bridge-link).
- Junk bus (I2C, LED, UART) and the one-wire bus: [Reading the node's one-wire identity](#reading-the-nodes-one-wire-identity).

## Open

Graded entries; each ends with the route that would settle it. Collected in [questions/README.md](../../questions/README.md).

- **PI write-buffer error bits: which fault sets which (bits 4 to 7, 18, 19).** Established: names, positions, handler class and the
  latched status (above). Inferred: write error = an error response to a write, timeout = no response within the CRB time-out
  (`0x30`, `0x38`, written by `per_hub_init` from kernel variables; the unit is not read). The 6.5.7m source (the SN kernel initialisation code) adds the
  values: a comment says the time-out comes up as `0x64` and the PROM sets it to `0x2000` (it does not name which register of the pair), and for a system with a metarouter the kernel writes `0x30` = `0xd0` and
  `0x38` = `0xd400` (`0xfe` and `0xfffe` in the extra-large option). The 6.5.30 kernel makes the `0xd0`/`0xd400` stores on that test and then stores `0xfe`/`0xc000` over them when the flash word at physical `0x10000090` is nonzero; the IRIX register table resets `0x30` to `0x80`, not `0x64`; the I/O-side time-out register `IIO_ICTP` is set to `0x1000`, which the same comment calls 10 ms
  (`0xfffe` in the extra-large option). The unit of the PI pair stays unknown. Unknown: the transaction that produces
  each, including partial (4-byte) stores and stores to a node that does not exist. Next: read `huberror_process_wrb_error`'s
  callers' tests against `hub_ioerror_handler`, the PROM's error dump routines (0x1fc056e0 region reads the MD latches), and the
  "kf_*" analysis routines in the kernel that print a cause per CRB status.
- **Status clear semantics.** Established: a store of zero to `0x448`/`0x468` follows every read of a valid first error. Unknown:
  whether reading `0x438`/`0x458` clears status 0, and whether status 1 alone is released by the store. Next: the PROM's one
  store to `0x438` is the only held use of the status 0 aliases; a published erratum or a capture.
- **Hub register protection.** Established: the report path, and (IRIX source) that `PI_CPU_PROTECT` is a per-source-node permission mask (error section, item 4). Unknown: what the II protection registers
  (`0x400100`, `0x400108`, not reached) refuse and what a refused store latches. `hub_ioerror_handler` is read in full above and says only where the report goes. Would be settled by a Hub specification or a refused-store capture.
- **Router vector access.** `vector_write_node`, `vector_read_node` and `vector_exch_node` are read in full (Further routines, above) with the return-code texts; the store order, the poll, the reply checks, the register roles and the status fields are established (the roles and fields from the IRIX 6.5.7 header). Return codes -8 and -9 are never produced and -10 comes only from the per-node wrappers (see the return-code paragraph above). Unknown: which router condition produces reply types 4, 5 and 6 (the header and the shipped text name an address, command and protection error); a router specification or a captured router refusal would settle it.
- **PROM images beyond the CPU PROM.** The census tool was run once over the unpacked I/O-board PROM (`io6prom.img`, 6.156, segment of 773,406 bytes at load `0x11c00000`; 1,435 functions, 29 access sites; established, a scan and not a routine-by-routine reading). It reaches only offsets already in the table above: `PI_CPU_NUM`, `PI_CALIAS_SIZE` (store), `PI_RT_LOCAL_CTRL`, the real-time counter at `0x30100` (read and write), the MD performance counters `0x210000` to `0x210038` (stores), `0x220000` and `0x220008` (I2C), `0x220048`, `0x220050` and `0x220080`, and `NI_STATUS_REV_ID` (read). It adds no register and no new access type. The IP35 PROM belongs to the Bedrock page.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register inventory](#register-inventory) |
| reset values | [Reset expectations](#reset-expectations) |
| bring-up sequence | [Bring-up and software expectations](#bring-up-and-software-expectations) |
| interrupts | [Interrupts to the processor](#interrupts-to-the-processor) and [interrupt-delivery.md](interrupt-delivery.md#the-registers) |
| DMA and descriptor formats | [DMA and byte order](#dma-and-byte-order) |
| byte order | [DMA and byte order](#dma-and-byte-order) |
| error behaviour | [Error and interrupt handling](#error-and-interrupt-handling-established-unless-marked) and [Error reporting for a refused or timed-out uncached write](#error-reporting-for-a-refused-or-timed-out-uncached-write-and-read) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Routines of the IP27 kernel that touch the node controller](#routines-of-the-ip27-kernel-that-touch-the-node-controller) |
| pixel formats and arithmetic | Not applicable: the Hub carries memory, I/O and network traffic and never interprets pixels |
| algorithms | [Reading the node's one-wire identity](#reading-the-nodes-one-wire-identity) for the one-wire search and CRC-8 the PROM runs; the Hub has no other algorithmic block at register level |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Used by

- [Kernel routines that read the Hub real-time counter for entropy (IP27 build)](../../software/kernel/ip27/entropy-readers.md)

## Cold read

Last read at 1831d0057cd3 on 2026-12-24: 15 gaps fixed, 12 hardware-only, 19 model approximations listed below.

- The model stores every reset value of its own choosing except two Linux composite constants; the page leaves power-on values unknown outside the vendor table's words.
- `MD_PERF_CNT0` to `MD_PERF_CNT5` store 20 bits and never count, and `MD_PERF_SEL` is not decoded.
- The block-transfer engines run from reset with no `IIO_IMEM` write, and the register reads zero, so no shutdown reason from bits 0, 4 and 8 is ever reported.
- A block transfer completes inside the launching store: zero length completes at once, zero-fill does not read the source, poison copies, and a read of the control register stops nothing.
- Protection, widget access and device error mask registers are stored and never enforced; what a refused request does is unknown.
- The model reads the destination node of an incoming interrupt write from bits 45:38 and refuses a write with bit 46 set, where the page gives 46:38.
- A peer's programmed I/O to the Hub's own widget answers only a 4-byte read at offset 4; the page does not say what other short widget offsets do.
- The widget identification reads `0x1c10106d` (manufacturer `0x036`, bit 0 set), where the vendor table's word is `0x1c101048`.
- `IIO_WCR` resets to widget number 1 with credit 2 and nothing sets it to the `0xa` the page infers for an Origin 200.
- `IIO_ILCSR` resets to `0x3fc03ff200a` with the link up, where the vendor table's word is `0x3fc03ff000a`.
- A big window aimed at an absent widget reads zero and drops writes; the page's bus error is established only for the little window at `0x2400208`.
- A real-time or profiling comparator written equal to the counter fires at once; the page leaves that case unknown.
- 32-bit accesses to registers are composed from halves; the page leaves sub-doubleword behaviour unknown.
- `PI_CALIAS_SIZE` resets to 15, the vendor table's word; no hardware read confirms it.
- Processor error status records only valid, overrun and address, `PI_ERR_INT_PEND` reads zero, nothing is spooled, and a zero store to either status alias is honoured.
- The migration registers (`0x200030`, `0x200038`, `0x200048`) and queue-depth registers (`0x2000d0`, `0x2000d8`) are not decoded: they read zero and log.
- `NI_PORT_RESET` bit 0 restarts the whole machine rather than one node, and bit 7 alone does nothing.
- A refused vector request latches the address-error reply (type 4), an unanswered route latches nothing, and the overrun bit (62) never sets.
- `IIO_IIDSR` stores its bits but nothing sets the sent flag (bit 28), because the model raises no Hub error interrupt.
