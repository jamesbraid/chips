<!-- generated from devices/mc/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 20e2e2fdbac63f6e6c1f2c0dae8a6bb6327e00023b7cf5d793a4c79253760b89 -->

# SGI MC memory controller of the R4000 Indigo, Indy and Indigo2: CPU control, GIO arbitration, memory configuration, error reporting and the graphics DMA engine

The MC gate array sits between the R4000, main memory and the GIO bus. This unit is every register software touches. Offsets are from the start of the MC window (physical 1fa00000) and are the big-endian view: the chip answers each register at two addresses four bytes apart, the higher one for a big-endian CPU and the lower one for a little-endian CPU (the lower is these offsets minus 4; the semaphore pages and the DMA block follow the same rule). All registers are 32-bit words on the CPU bus; the shipped header marks some as byte or halfword registers, which says how many bits are meaningful, not a different access width. Grades: established means the shipped code, a shipped header or the MC chip specification states it; inferred means a reasoned reading, with the reasoning in devices/mc/README.md. The specification covers MC revisions A and B (Fast Forward machines, Indigo notes included); the Indigo board carries revisions A to C, so a reset value taken from the specification is graded for the specification's revision and is not a read of an Indigo.

Unit `mc`, macro prefix `MC`.
Default source: MC Chip Specification (R4000 project), revision 1.15.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| mc | byte | Byte offsets from the start of the MC window, big-endian view. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `cpuctrl0` | 0x4 | rw | 32 |  | mc | 0x100012 (inferred; MC Chip Specification, section 5.1 (reset column: refresh enabled, four-line bursts, MUX high-water mark 1, all else 0). Bit 18 and the HPC bit of the arbitration register are loaded from the serial EEPROM at reset, so the value is inferred, not a constant.) | established | MC Chip Specification, section 5.1; shipped code |
| `cpuctrl1` | 0xc | rw | 32 |  | mc | 0xc (established; MC Chip Specification, section 5.2 (reset column)) | established | MC Chip Specification, section 5.2; shipped code |
| `dogc` | 0x14 | rw | 32 |  | mc | 0x0 (established; MC Chip Specification, section 5.3 (reset column)) | established | MC Chip Specification, section 5.3; shipped code |
| `sysid` | 0x1c | r | 32 |  | mc | unknown | established | MC Chip Specification, section 5.4; shipped code |
| `rpss_divider` | 0x2c | rw | 32 |  | mc | 0x104 (inferred; MC Chip Specification, section 5.5 (reset column) and the Indigo PROM 4.0.5D, which times a refresh wait with the RPSS counter and never writes this register) | established | MC Chip Specification, section 5.5; shipped code |
| `eerom` | 0x34 | rw | 32 |  | mc | 0x0 (established; MC Chip Specification, section 5.6 (reset column)) | established | MC Chip Specification, section 5.6; shipped code |
| `ctrld` | 0x44 | rw | 32 |  | mc | 0xc30 (established; MC Chip Specification, section 5.7 (reset column)) | established | MC Chip Specification, section 5.7; shipped code |
| `ref_ctr` | 0x4c | r | 32 |  | mc | unknown | established | MC Chip Specification, section 5.8; shipped code |
| `gio64_arb` | 0x84 | rw | 32 |  | mc | 0x400 (inferred; MC Chip Specification, section 5.9 (reset column: only the one-GIO bit is 1). Bit 0 is loaded from the serial EEPROM at reset and the column leaves it blank.) | established | MC Chip Specification, section 5.9; shipped code |
| `cpu_time` | 0x8c | rw | 32 |  | mc | 0x100 (established; MC Chip Specification, section 5.10 (reset column)) | established | MC Chip Specification, section 5.10; shipped code |
| `lb_time` | 0x9c | rw | 32 |  | mc | 0x200 (established; MC Chip Specification, section 5.11 (reset column)) | established | MC Chip Specification, section 5.11; shipped code |
| `memcfg0` | 0xc4 | rw | 32 |  | mc | unknown | established | MC Chip Specification, section 5.12; shipped code |
| `memcfg1` | 0xcc | rw | 32 |  | mc | unknown | established | MC Chip Specification, section 5.12; shipped code |
| `cpu_memacc` | 0xd4 | rw | 32 |  | mc | 0x1454333 (established; MC Chip Specification, section 5.13 (reset column)) | established | MC Chip Specification, section 5.13; shipped code |
| `gio_memacc` | 0xdc | rw | 32 |  | mc | 0x4333 (established; MC Chip Specification, section 5.13 (reset column)) | established | MC Chip Specification, section 5.13; shipped code |
| `cpu_err_addr` | 0xe4 | r | 32 |  | mc | 0x0 (established; MC Chip Specification, section 5.14 (reset column)) | established | MC Chip Specification, section 5.14; shipped code |
| `cpu_err_stat` | 0xec | rw | 32 |  | mc | 0x0 (established; MC Chip Specification, section 5.15 (reset column)) | established | MC Chip Specification, section 5.15; shipped code |
| `gio_err_addr` | 0xf4 | r | 32 |  | mc | 0x0 (established; MC Chip Specification, section 5.16 (reset column)) | established | MC Chip Specification, section 5.16; shipped code |
| `gio_err_stat` | 0xfc | rw | 32 |  | mc | 0x0 (established; MC Chip Specification, section 5.17 (reset column)) | established | MC Chip Specification, section 5.17; shipped code |
| `sys_semaphore` | 0x104 | rw | 32 |  | mc | 0x0 (established; MC Chip Specification, section 5.18 (reset column)) | established | MC Chip Specification, sections 2.6.1 and 5.18; shipped code |
| `lock_memory` | 0x10c | rw | 32 |  | mc | 0x1 (established; MC Chip Specification, section 5.19 (reset column)) | established | MC Chip Specification, section 5.19; shipped code |
| `eisa_lock` | 0x114 | rw | 32 |  | mc | 0x1 (established; MC Chip Specification, section 5.20 (reset column)) | established | MC Chip Specification, section 5.20; shipped code |
| `dma_gio_mask` | 0x154 | rw | 32 |  | mc | unknown | established | [binary] zero written at +0x154 by the 6.5 IP20 kernel VDMA object (io.a, vdma.o, VdmaInit), the 4.0.5G PROM DMA test and the Diagnostics 5.2 and 6.5 ide.IP20 DMA setup (offset and the zero use only); [source] shipped code (name) and the IDE graphics VDMA mask diagnostic (role and substitution semantics); [public] MC Chip Specification page 24 (name, offset 0x150/4) |
| `dma_gio_sub` | 0x15c | rw | 32 |  | mc | unknown | established | [binary] zero written at +0x15c by the same kernel, PROM and ide.IP20 setups (offset and zero use only); [source] shipped code (name) and the IDE graphics VDMA mask diagnostic (role); [public] MC Chip Specification page 24 (offset 0x158/c) |
| `dma_cause` | 0x164 | rw | 32 |  | mc | unknown | established | [binary] 6.5 kernel vdma.o (zero written before each transfer and in MCIntClr; bit 3 tested first, bits 1, 2, 4 and 5 fatal, bit 0 repaired), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA diagnostic (one message per cause bit, bit cleared by writing back the value read with the bit removed); [source] shipped code (interrupt on error causes, context-switch save and restore); [public] MC Chip Specification page 3 and page 40 (int_dma_done pin) |
| `dma_ctl` | 0x16c | rw | 32 |  | mc | unknown | established | [binary] 6.5 kernel vdma.o (VdmaInit constant 0x2000410c; bits 4 and 8 set and cleared per transfer), 4.0.5D and 4.0.5G PROM memory clear (zero), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA setup (0x2000400d with its own decoding text), 6.5 ide.IP20 (0x2000400c); [source] shipped code (field names, widths, the 16 KiB page value, cache line values 0 to 2, slave_count_down) |
| `dma_tlb_hi` | 0x184 | rw | 32 | 4 | mc | unknown | established | [binary] 6.5 kernel vdma.o (vdma_set_tlb, vdma_fault, VdmaInit), Diagnostics 5.2 and 6.5 ide.IP20 TLB helper (masks 0xffe00000 and 0xffc00000); [source] shipped code (reason for the spare entry); [public] MC Chip Specification page 24 |
| `dma_tlb_lo` | 0x18c | rw | 32 | 4 | mc | unknown | established | [binary] 6.5 kernel vdma.o (vdma_set_tlb, vdma_fault: low word is the table address divided by 64 with bit 1 set), Diagnostics 5.2 and 6.5 ide.IP20 TLB helper; [public] MC Chip Specification page 24 |
| `rpss_ctr` | 0x1004 | r | 32 |  | mc | 0x0 (established; MC Chip Specification, section 5.21 (reset column)) | established | MC Chip Specification, sections 2.6.2 and 5.21; shipped code |
| `dma_memadr` | 0x2004 | rw | 32 |  | mc | unknown | established | [binary] 6.5 kernel vdma.o (MCdma, vdma_kv, vdma_fault reads it to find the faulting segment), 4.0.5D and 4.0.5G PROM memory clear, Diagnostics 5.2 ide.IP20 DMA helper; [source] shipped code (stop and restart, decrementing start); [public] MC Chip Specification page 24 |
| `dma_memadrd` | 0x200c | w | 32 |  | mc | unknown | inferred | [source] shipped code (name and note) and the IDE graphics VDMA diagnostics (default-register, virtual-address and one-register tests); [public] MC Chip Specification page 24 (name and offset only). No held binary writes it |
| `dma_size` | 0x2014 | rw | 32 |  | mc | unknown | established | [binary] 6.5 kernel vdma.o (MCdma packs width in bits 15:0 and height in bits 31:16; vdma_kv splits above 65535 bytes into 32768-byte lines), 4.0.5D and 4.0.5G PROM memory clear (0x8000 wide lines); [source] IDE graphics VDMA diagnostics (byte granularity) |
| `dma_stride` | 0x201c | rw | 32 |  | mc | unknown | established | [binary] 6.5 kernel vdma.o (MCdma packs stride in bits 15:0 and zoom in bits 31:16, forces stride 0 for one line), 6.5 gr2_dma.o (negative stride), PROM memory clear (0x10000); [source] shipped code (vdma_args; zoom limit 1023) and the IDE graphics VDMA stride and zoom diagnostics |
| `dma_gio_adr` | 0x2024 | rw | 32 |  | mc | unknown | established | [binary] Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA helper (written, then dma_stdma set to 1 to start); [source] shipped code (one-register, context-switch: value read back after a stop); [public] MC Chip Specification page 24 (DMA GIO64 address, do not start) |
| `dma_gio_adrs` | 0x202c | w | 32 |  | mc | unknown | established | [binary] 6.5 kernel vdma.o (written last in MCdma and vdma_kv), 4.0.5D and 4.0.5G PROM memory clear (zero constant starts the fill), Diagnostics 5.2 ide.IP20 DMA helper; [source] shipped code (restart after a repair) |
| `dma_mode` | 0x2034 | rw | 32 |  | mc | unknown | established | [binary] values 0x54 and 0x56 in the 6.5 kernel vdma.o (vdma_kv) and 6.5 gr2_dma.o, 0x5a in both PROM memory clears, 0x54 ORed with caller bits in the Diagnostics 5.2 ide.IP20 helper; [source] shipped code (bit names, the sync input, snoop, fill byte lanes) |
| `dma_count` | 0x203c | rw | 32 |  | mc | unknown | inferred | [binary] 4.0.5D and 4.0.5G PROM memory clear writes 0x10000; the 6.5 kernel vdma.o and the ide.IP20 helper never write it; [source] shipped code (name) and the IDE graphics context-switch diagnostic (save and restore); [public] MC Chip Specification page 24 (DMA zoom count and byte count) |
| `dma_stdma` | 0x2044 | rw | 32 |  | mc | unknown | established | [binary] 6.5 kernel vdma.o (vdma_wait writes 1 after a repaired fault and 0 on timeout), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA helper (1 after dma_gio_adr starts a transfer); [source] IDE graphics VDMA stop/restart and context-switch diagnostics (stop semantics) |
| `dma_run` | 0x204c | r | 32 |  | mc | unknown | established | [binary] 6.5 kernel vdma.o (vdma_wait: bit 6 running, bit 3 complete, bits 5:0 causes), 4.0.5D and 4.0.5G PROM memory clear (polls bit 6), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA diagnostic; [source] shipped code |
| `dma_memadrds` | 0x2074 | w | 32 |  | mc | unknown | inferred | [source] shipped code (name and note) and the IDE graphics VDMA one-register diagnostic; [public] MC Chip Specification page 25 (name and offset only; its one-line description says GIO64 address, which disagrees with the name and the diagnostic). No held binary writes it |
| `semaphore` | 0x10004 | rw | 32 | 16 | mc | 0x0 (established; MC Chip Specification, section 5.18 (reset column)) | established | MC Chip Specification, sections 2.6.1 and 5.18; shipped code |

### Register `cpuctrl0`

CPU control 0: refresh, parity reporting, watchdog enable, system and graphics reset, interrupt enable, PROM-write bus error, warm resets, the little-endian toggle, the MUX FIFO high-water mark and the bus-error data stall. The Indigo PROM reads this register back after every store to any MC register, as a write-buffer flush, and the kernel's first-revision workaround is a dummy PROM read before each MC store. A qtest can check the reset value, that the stall field and the high-water field read back what was written, and that writing the warm-restart bit restarts the CPU without clearing memory.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `bus_rate` | established |  | MC Chip Specification, section 5.1; shipped code | Stall cycles between bus-error data returned to the CPU; should equal the CPU memory read column field. |
| 27 | `back2` | established |  | MC Chip Specification, section 5.1; shipped code | Allow back-to-back GIO writes with no dead tristate cycle between the MC and the MUX chip. |
| 26 | `r4k_chk_par_n` | established |  | MC Chip Specification, section 5.1; shipped code | Set: tell the R4000 not to check parity on memory read data. Clear: it checks. |
| 25 | `bad_par` | established |  | MC Chip Specification, section 5.1; shipped code | Write bad parity on CPU stores to memory, for a parity diagnostic. |
| 24:20 | `mux_hwm` | established |  | MC Chip Specification, section 5.1; shipped code | High-water mark of the MUX chip CPU write FIFO; the lowest bit is ignored. Software stores 32 minus the mark: the value is the cache line size in bytes divided by 8, plus 4 (6, 8, 12 or 20 for 4-, 8-, 16- or 32-word lines). |
| 19 | `wrst` | established |  | MC Chip Specification, section 5.1; shipped code | Warm reset of the R4000 that does not re-read the serial EEPROM. |
| 18 | `little` | established |  | MC Chip Specification, section 5.1; shipped code | Configure the MC for a little-endian CPU. The boot-time EEPROM sets it; if it disagrees with the CPU the machine does not work. The Linux header calls bit 17 the little-endian bit and bit 18 a memory-destroying warm reset; the specification (section 5.1), NetBSD and the shipped header (which the shipped code uses) say bit 17 is reserved and bit 18 is little-endian. |
| 16 | `wr_st` | established |  | MC Chip Specification, section 5.1; shipped code | Warm restart: starts an R4000 reset sequence without resetting other chips or most of the MC. Refresh continues. The Indigo PROM stores this bit alone to apply a new endian setting after rewriting the serial EEPROM. Whether the restart reloads the little bit from the EEPROM is unknown (devices/mc/README.md, CPUCTRL0 byte-order bits). |
| 15 | `prom_wr_en` | established |  | MC Chip Specification, section 5.1; shipped code | Clear: a CPU write to the boot PROM raises a bus-error interrupt. Set: writes are silently ignored. It does not block the write. |
| 14 | `snoop_en` | established |  | MC Chip Specification, section 5.1; shipped code | Enable snoop logic for graphics DMA. |
| 13 | `int_en` | established |  | MC Chip Specification, section 5.1; shipped code | Enable the interrupt writes the MC makes to the CPU. The specification says that without it the CPU never sees an interrupt; the 5.3 LG1 driver clears it around a DMA-interrupt self-test, a conflict recorded in devices/mc/README.md (short answers). |
| 12 | `cmd_par` | established |  | MC Chip Specification, section 5.1; shipped code | Report parity errors on the SysCmd bus. The specification notes early R4000 revisions do not drive correct SysCmd parity. |
| 11 | `en_lock` | established |  | MC Chip Specification, section 5.1; shipped code | Let EISA lock memory away from the CPU; the specification says to leave it 0. Meaningless on the Indigo, which has no EISA. |
| 10 | `grr` | established |  | MC Chip Specification, section 5.1; shipped code | Graphics reset, active low: clear asserts the graphics reset, set releases it. It resets to clear. |
| 9 | `sin` | established |  | MC Chip Specification, section 5.1; shipped code | System initialization: setting it resets the whole machine as if power were cycled. |
| 8 | `dog` | established |  | MC Chip Specification, section 5.1; shipped code | Watchdog enable. The watchdog resets the machine when its counter wraps. |
| 7 | `cpr` | established |  | MC Chip Specification, section 5.1; shipped code | Report parity errors on CPU bus transactions. |
| 6 | `mpr` | established |  | MC Chip Specification, section 5.1; shipped code | Report parity errors on main memory. |
| 5 | `gpr` | established |  | MC Chip Specification, section 5.1; shipped code | Report parity errors on GIO transactions. |
| 4 | `rfe` | established |  | MC Chip Specification, section 5.1; shipped code | Refresh enable. |
| 3:0 | `refs` | established |  | MC Chip Specification, section 5.1; shipped code | Refresh burst length divided by two lines: 1 is two lines, 2 is four, 4 is eight, 15 is thirty. Four lines for 1M-and-larger SIMMs; eight for 256Kx36 and 512Kx36. |

### Register `cpuctrl1`

CPU control 1: the CPU address/command FIFO high-water mark, GIO bus timeout enable and the fixed-endianness selects for the HPC and the two GIO slots. The HPC fixed bit must be set for an HPC1.5, which every Indigo uses, and clear for an HPC3. A qtest can check the reset value and that bits outside the defined ones read back as written or as zero (the source does not say which).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 17 | `exp1_little` | established |  | MC Chip Specification, section 5.2; shipped code | Slot 1 DMA is little-endian when fixed. |
| 16 | `exp1_fx` | established |  | MC Chip Specification, section 5.2; shipped code | Slot 1 DMA endianness is fixed to the slot 1 little-endian bit. |
| 15 | `exp0_little` | established |  | MC Chip Specification, section 5.2; shipped code | Slot 0 DMA is little-endian when fixed. |
| 14 | `exp0_fx` | established |  | MC Chip Specification, section 5.2; shipped code | Slot 0 DMA endianness is fixed to the slot 0 little-endian bit. |
| 13 | `hpc_little` | established |  | MC Chip Specification, section 5.2; shipped code | HPC DMA is little-endian when the fixed bit is set. Set to the CPU's byte order for an HPC1.5. |
| 12 | `hpc_fx` | established |  | MC Chip Specification, section 5.2; shipped code | HPC DMA endianness is fixed to the HPC little-endian bit. Set for HPC1.5, clear for HPC3. |
| 4 | `abort_en` | established |  | MC Chip Specification, section 5.2; shipped code | Enable GIO bus timeouts. Without it a bad GIO address hangs the system. |
| 3:0 | `mc_hwm` | established |  | MC Chip Specification, section 5.2; shipped code | High-water mark of the MC CPU address/command FIFO: 17 minus the entries wanted; never below 6. |

### Register `dogc`

Watchdog timer. A read returns the 20-bit counter, which counts refresh bursts and so wraps in about 67 seconds at a 64 microsecond refresh interval (2^20 bursts; 65 seconds at 62 microseconds); any write clears it. When CPUCTRL0 bit 8 enables the watchdog, a wrap resets the machine as if power were cycled. The shipped code names the read and the write DOGC and DOGR.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `count` | established |  | MC Chip Specification, section 5.3; shipped code | Watchdog counter. |

### Register `sysid`

MC revision and EISA-present bit. The specification gives revision A as 0 and revision B as 1; shipped code treats revisions 0 and 1 specially and refers to a 'revision C' part for large DRAM, which is inferred to read 3.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `eisa` | established |  | MC Chip Specification, section 5.4; shipped code | EISA bus present, from the board's eisa_present pin. Always 0 on the Indigo. Read as set on the Indigo2 (inferred from Linux's and OpenBSD's EISA attach) and required set on the Indy by the shipped 6.5 VINO driver (inferred); see devices/mc/README.md. |
| 3:0 | `chip_rev` | established |  | MC Chip Specification, section 5.4; shipped code | Revision of the MC chip: 0 is A, 1 is B. Logs show 3 (C, inferred) on the Indy and the R4x00 Indigo2, 5 (D, inferred) on the R8000 and R10000 Indigo2, 1 on an Indigo; 2 and 4 are unknown. The Indigo2 PROM stops on 0. |

### Register `rpss_divider`

Divider and increment for the RPSS counter. The counter adds the increment each time the CPU clock has been divided by the divider plus one. At a 50 MHz CPU clock the reset value (divide by five, add one) counts every 100 nanoseconds; for a 33 MHz clock the specification says divide by ten and add three. The shipped kernels write a different value (divide by two, add one).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:8 | `inc` | established |  | MC Chip Specification, section 5.5; shipped code | Amount added to the RPSS counter on each divided tick. |
| 7:0 | `div` | established |  | MC Chip Specification, section 5.5; shipped code | Clock divider minus one. |

### Register `eerom`

Bit-banged serial interface to the 93C56-class EEPROM that holds the R4000 mode stream. The first three EEPROM bits are read by the MC itself at reset: byte order, HPC bus width and a reserved bit. Software rewrites the EEPROM through this register and then restarts the CPU to change byte order. The data-in bit cannot be written. A qtest can check that data-in follows the modelled EEPROM and that chip-select and clock read back.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `sdata_in` | established |  | MC Chip Specification, section 5.6; shipped code | Data from the EEPROM; read only. |
| 3 | `sdata_out` | established |  | MC Chip Specification, section 5.6; shipped code | Data to the EEPROM. |
| 2 | `sck` | established |  | MC Chip Specification, section 5.6; shipped code | EEPROM serial clock. |
| 1 | `cs` | established |  | MC Chip Specification, section 5.6; shipped code | EEPROM chip select, active high. |
| 0 | `pre` | inferred |  | Linux asm/sgi/mc.h names it as the EEPROM PRE pin; the specification and shipped code | PRE pin of the EEPROM. |

### Register `ctrld`

Refresh counter preload. The counter counts down at the CPU clock and, on reaching zero, reloads from this register and requests a refresh burst. It should hold the number of CPU clocks in 62.5 microseconds.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `ref` | established |  | MC Chip Specification, section 5.7; shipped code | Preload value. |

### Register `ref_ctr`

Current value of the refresh counter.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `refc` | established |  | MC Chip Specification, section 5.8; shipped code | Refresh counter. |

### Register `gio64_arb`

GIO arbitration parameters: per-device bus width, real-time or long-burst class, bus-master ability and pipelining. Real-time devices are served in fixed priority; long-burst devices round-robin with the CPU between each. The shipped kernel comments that reads of this register and of the two time registers can return corrupted values, so it writes from a software copy and never reads back. A qtest can check the reset value and that every defined bit stores.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `exp1_piped` | established |  | MC Chip Specification, section 5.9; shipped code | Slot 1 is a pipelined device. |
| 14 | `exp0_piped` | established |  | MC Chip Specification, section 5.9; shipped code | Slot 0 is a pipelined device: 0 for Indigo, 1 for Fullhouse. |
| 13 | `exp1_mst` | established |  | MC Chip Specification, section 5.9; shipped code | Slot 1 can be a bus master. |
| 12 | `exp0_mst` | established |  | MC Chip Specification, section 5.9; shipped code | Slot 0 can be a bus master; set only when a master is installed. |
| 11 | `grx_mst` | established |  | MC Chip Specification, section 5.9; shipped code | Graphics can be a bus master; the specification says 0 for every device that exists. |
| 10 | `one_gio` | established |  | MC Chip Specification, section 5.9; shipped code | One pipelined GIO bus exists. Should be set. |
| 9 | `eisa_mst` | established |  | MC Chip Specification, section 5.9; shipped code | EISA can be a GIO master: 0 for Indigo, 1 for Fullhouse. |
| 8 | `exp1_rt` | established |  | MC Chip Specification, section 5.9; shipped code | Slot 1 is real-time. |
| 7 | `exp0_rt` | established |  | MC Chip Specification, section 5.9; shipped code | Slot 0 is real-time. |
| 6 | `grx_rt` | established |  | MC Chip Specification, section 5.9; shipped code | Graphics is a real-time device (1) or long-burst (0). |
| 5 | `hpc_exp_size_64` | established |  | MC Chip Specification, section 5.9; shipped code | Second HPC (the window below the primary HPC) transfers are 64 bits wide. |
| 4 | `eisa_size_64` | established |  | MC Chip Specification, section 5.9; shipped code | EISA transfers are 64 bits wide; the specification says set 0. |
| 3 | `exp1_size_64` | established |  | MC Chip Specification, section 5.9; shipped code | GIO slot 1 transfers are 64 bits wide. 0 for Indigo. |
| 2 | `exp0_size_64` | established |  | MC Chip Specification, section 5.9; shipped code | GIO slot 0 transfers are 64 bits wide. 0 for Indigo. |
| 1 | `grx_size_64` | established |  | MC Chip Specification, section 5.9; shipped code | Graphics transfers are 64 bits wide. The specification says starter and Express graphics are 32-bit and Newport is 32-bit in an Indigo and 64-bit elsewhere. |
| 0 | `hpc_size_64` | established |  | MC Chip Specification, section 5.9; shipped code | HPC transfers are 64 bits wide. 0 for HPC1 and HPC1.5, 1 for HPC3. Loaded from the serial EEPROM at reset because the MC needs it for the boot PROM fetches. |

### Register `cpu_time`

Length of the CPU's arbitration slot in GIO clocks. The CPU holds the bus for the whole period even if idle. The shipped code writes 43 (about 1.3 microseconds at 33 MHz).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `time` | established |  | MC Chip Specification, section 5.10; shipped code | GIO clocks in the CPU time period. |

### Register `lb_time`

Length of the long-burst devices' arbitration slot in GIO clocks. Unlike the CPU's, a long-burst slot ends when the device stops using the bus. The shipped code writes 847 (about 25 microseconds at 33 MHz).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `time` | established |  | MC Chip Specification, section 5.11; shipped code | GIO clocks in the long-burst time period. |

### Register `memcfg0`

Memory configuration for banks 0 (high half) and 1 (low half). Each bank is four 36-bit SIMMs of one size. The base is compared with physical address bits 29 to 22, so it is in 4 MiB units and must be a multiple of the bank size; larger banks go at lower bases. A zero half means no usable bank. The specification gives only the valid bits a reset value of 0. If two valid banks overlap, accesses raise a bus error and do not complete.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30 | `bnk0` | established |  | MC Chip Specification, section 5.12; shipped code | Bank 0 SIMMs have two sub-banks. |
| 29 | `vld0` | established |  | MC Chip Specification, section 5.12; shipped code | Bank 0 is valid. |
| 28:24 | `msize0` | established |  | MC Chip Specification, section 5.12; shipped code | Bank 0 SIMM size code. |
| 23:16 | `base0` | established |  | MC Chip Specification, section 5.12; shipped code | Base address of bank 0, in 4 MiB units. |
| 14 | `bnk1` | established |  | MC Chip Specification, section 5.12; shipped code | Bank 1 SIMMs have two sub-banks; set for the 512Kx36, 2Mx36 and 8Mx36 sizes. |
| 13 | `vld1` | established |  | MC Chip Specification, section 5.12; shipped code | Bank 1 is valid. |
| 12:8 | `msize1` | established |  | MC Chip Specification, section 5.12; shipped code | Bank 1 SIMM size code: 0 is 256Kx36 (4 MiB bank), 1 is 512Kx36, 3 is 1Mx36, 7 is 2Mx36, 15 is 4Mx36, 31 is 8Mx36 (128 MiB bank). |
| 7:0 | `base1` | established |  | MC Chip Specification, section 5.12; shipped code | Base address of bank 1, in 4 MiB units. |

### Register `memcfg1`

Memory configuration for banks 2 (high half) and 3 (low half); the layout is that of the first configuration register.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30 | `bnk2` | established |  | MC Chip Specification, section 5.12; shipped code | Bank 2 SIMMs have two sub-banks. |
| 29 | `vld2` | established |  | MC Chip Specification, section 5.12; shipped code | Bank 2 is valid. |
| 28:24 | `msize2` | established |  | MC Chip Specification, section 5.12; shipped code | Bank 2 SIMM size code. |
| 23:16 | `base2` | established |  | MC Chip Specification, section 5.12; shipped code | Base address of bank 2, in 4 MiB units. |
| 14 | `bnk3` | established |  | MC Chip Specification, section 5.12; shipped code | Bank 3 SIMMs have two sub-banks. |
| 13 | `vld3` | established |  | MC Chip Specification, section 5.12; shipped code | Bank 3 is valid. |
| 12:8 | `msize3` | established |  | MC Chip Specification, section 5.12; shipped code | Bank 3 SIMM size code. |
| 7:0 | `base3` | established |  | MC Chip Specification, section 5.12; shipped code | Base address of bank 3, in 4 MiB units. |

### Register `cpu_memacc`

DRAM timing used for CPU accesses, in CPU clocks. The Indigo PROM writes 0x11453433 and tests the register by walking a one bit through the low 28 bits, then restoring the old value. A qtest can check the reset value and that bits 27 to 0 store.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29 | `alias_512m` | established |  | shipped code (revision D); Linux asm/sgi/mc.h | Place the low-memory alias at 512 MiB. Revision D parts only, never the Indigo. |
| 28 | `cas_half` | established |  | MC Chip Specification, section 5.13; shipped code | Hold CAS high for only half a cycle in page-mode reads; needed for three-cycle page-mode reads. |
| 27:24 | `cbr` | established |  | MC Chip Specification, section 5.13; shipped code | Refresh: cycles CAS is low before RAS drops. |
| 23:20 | `rasl` | established |  | MC Chip Specification, section 5.13; shipped code | Refresh: cycles RAS is high before CAS drops between lines. |
| 19:16 | `rcasl` | established |  | MC Chip Specification, section 5.13; shipped code | Refresh: cycles RAS is low before CAS is raised. |
| 15:12 | `rash` | established |  | MC Chip Specification, section 5.13; shipped code | Cycles RAS must stay high for precharge. |
| 11:8 | `row` | established |  | MC Chip Specification, section 5.13; shipped code | Row address cycles minus one; the specification says set 4. |
| 7:4 | `rd_col` | established |  | MC Chip Specification, section 5.13; shipped code | Cycles the column address is held between page-mode reads. |
| 3:0 | `wr_col` | established |  | MC Chip Specification, section 5.13; shipped code | Cycles the column address is held between page-mode writes. |

### Register `gio_memacc`

DRAM timing used for GIO accesses, in GIO clocks. The specification recommends write and read column 2, row 3 and precharge 2; the Indigo PROM writes read column 3, the Indy and Indigo2 PROMs read column 2.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29 | `alias_512m` | established |  | shipped code (revision D); Linux asm/sgi/mc.h | As in the CPU register. Revision D only. |
| 17 | `addr_half` | established |  | MC Chip Specification, section 5.13; shipped code | Change the column address on the falling clock edge. |
| 16 | `cas_half` | established |  | MC Chip Specification, section 5.13; shipped code | Hold CAS high for half a cycle in page-mode reads. |
| 15:12 | `rash` | established |  | MC Chip Specification, section 5.13; shipped code | Cycles RAS must stay high. |
| 11:8 | `row` | established |  | MC Chip Specification, section 5.13; shipped code | Row address cycles. |
| 7:4 | `rd_col` | established |  | MC Chip Specification, section 5.13; shipped code | Cycles the column address is held between page-mode reads. |
| 3:0 | `wr_col` | established |  | MC Chip Specification, section 5.13; shipped code | Cycles the column address is held between page-mode writes. |

### Register `cpu_err_addr`

Address of the last CPU parity or bus error; valid only while an error bit is set in the CPU error status. For a parity error the low three bits are meaningless and the status byte field gives the failing byte lane. The specification's revision B fix list says revision A could latch the wrong address when a write follows a read that failed parity.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `addr` | established |  | MC Chip Specification, section 5.14; shipped code | Error address. |

### Register `cpu_err_stat`

CPU error status. Any write clears it (the PROM and the kernel write zero). The bits are sticky. A qtest can check that a write of any value clears every bit and that a CPU read of an unmapped address sets the address-error bit.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13 | `bad_data` | established |  | MC Chip Specification, section 5.15; shipped code | The CPU sent a bad-data identifier. |
| 12 | `syscmd_par` | established |  | MC Chip Specification, section 5.15; shipped code | SysCmd parity error; the byte field is invalid. |
| 11 | `sysad_par` | established |  | MC Chip Specification, section 5.15; shipped code | SysAD address or MC write data parity error; only the low four byte bits are valid. |
| 10 | `addr` | established |  | MC Chip Specification, section 5.15; shipped code | Memory bus error: the address maps to no valid bank, or an MC register was accessed at the address wrong for the current byte order. |
| 9 | `par` | established |  | MC Chip Specification, section 5.15; shipped code | CPU parity error. |
| 8 | `rd` | established |  | MC Chip Specification, section 5.15; shipped code | With the parity bit: the error was on a memory read (clear: a memory write). |
| 7:0 | `byte` | established |  | MC Chip Specification, section 5.15; shipped code | Byte lanes in error, bit 0 the lowest lane; several may be set. |

### Register `gio_err_addr`

Address of the last GIO parity or bus error, valid while a GIO error bit is set. Low two bits are meaningless for 32-bit devices, low three for 64-bit.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `addr` | established |  | MC Chip Specification, section 5.16; shipped code | Error address. |

### Register `gio_err_stat`

GIO error status. Any write clears it. The bits are sticky.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `pio_wr_par` | established |  | MC Chip Specification, section 5.17; shipped code | Data parity error on a programmed-I/O write. |
| 14 | `pio_rd_par` | established |  | MC Chip Specification, section 5.17; shipped code | Data parity error on a programmed-I/O read. |
| 13 | `bc` | established |  | MC Chip Specification, section 5.17; shipped code | Parity error on a GIO slave byte-count cycle. |
| 12 | `addr` | established |  | MC Chip Specification, section 5.17; shipped code | Parity error on a GIO slave address cycle; needs the GIO parity enable. |
| 11 | `prom` | established |  | MC Chip Specification, section 5.17; shipped code | CPU wrote the boot PROM while the PROM-write enable in CPU control 0 was clear. |
| 10 | `time` | established |  | MC Chip Specification, section 5.17; shipped code | GIO transaction timed out; needs the timeout enable in CPU control 1. |
| 9 | `wr_par` | established |  | MC Chip Specification, section 5.17; shipped code | GIO memory write parity error. |
| 8 | `rd_par` | established |  | MC Chip Specification, section 5.17; shipped code | GIO memory read parity error. |
| 7:0 | `byte` | established |  | MC Chip Specification, section 5.17; shipped code | Byte lanes in error. |

### Register `sys_semaphore`

System semaphore, in the privileged register page. A read returns the bit and sets it to one; a write stores bit 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `sem` | established |  | MC Chip Specification, sections 2.6.1 and 5.18; shipped code | Semaphore bit. |

### Register `lock_memory`

Writing 0 locks every device except the CPU out of main memory, for a locked CPU sequence; 1 releases.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `lock_n` | established |  | MC Chip Specification, section 5.19; shipped code | 0 locked, 1 unlocked. |

### Register `eisa_lock`

Writing 0 asserts the EISA lock output. The Indigo has no EISA bus, so the register has no effect there (inferred from the absent bus).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `lock` | established |  | MC Chip Specification, section 5.20; shipped code | 0 locked, 1 unlocked. |

### Register `dma_gio_mask`

GIO address mask of the graphics DMA. Each bit set here takes that bit of the address the engine drives onto the GIO bus from the substitution register instead of from the programmed GIO address: the diagnostic programs a GIO address with the mask bits cleared and the substitution register holding the same bits, and the DMA reaches the same slave. Software that does not use the feature writes zero to both registers (kernel start-up and the diagnostic setup do; the 4.0.5G PROM zeroes them in its DMA test setup and the 4.0.5D PROM never touches them), which leaves the address as programmed. Whether the replacement applies to every address the engine generates while a line advances, or only to the programmed start address, is not shown by any held source. The reset value is unknown. A qtest can check that the register stores all 32 bits and that a transfer with mask 0 and substitution 0 reaches the programmed GIO address unchanged.

### Register `dma_gio_sub`

GIO address substitution bits: the values the mask register's set bits take in the GIO address of a graphics DMA. The diagnostic loads it with the physical address of its target register ANDed with the mask. The reset value is unknown. A qtest can check readback and, with a mask of 0xffffffff, that a transfer programmed with GIO address 0 lands on the substitution address.

### Register `dma_cause`

Sticky cause bits of the graphics DMA engine. The engine sets a bit when a transfer stops for that reason; the low six bits of dma_run show the same bits. The register is ordinary read and write storage: software clears all causes and drops the DMA-done interrupt by writing zero (kernel, Indigo PROM), the diagnostic clears one bit by writing back the value it read with that bit cleared, and the context-switch diagnostic saves the register and writes it back. With dma_ctl.irq_enable set, the engine raises its interrupt output (int_dma_done, INT2 local-0 bit 4) when it stops on any of these causes, errors included: the diagnostic receives an interrupt for each of its five error cases and for completion. A stop with an error cause can also show the complete bit, in which case the kernel believes complete and ignores the error bits. The reset value is unknown. A qtest can check that a write of zero clears every cause and deasserts the interrupt output, that a write of a value stores it, and that a finished DMA sets bit 3.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5 | `table_not_memory` | established |  | [binary] 6.5 kernel vdma.o (zero written before each transfer and in MCIntClr; bit 3 tested first, bits 1, 2, 4 and 5 fatal, bit 0 repaired), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA diagnostic (one message per cause bit, bit cleared by writing back the value read with the bit removed); [source] shipped code (interrupt on error causes, context-switch save and restore); [public] MC Chip Specification page 3 and page 40 (int_dma_done pin) | The address of the page table named by a DMA TLB entry is not backed by memory (the diagnostic uses a table a little past 512 KiB). |
| 4 | `phys_not_memory` | established |  | [binary] 6.5 kernel vdma.o (zero written before each transfer and in MCIntClr; bit 3 tested first, bits 1, 2, 4 and 5 fatal, bit 0 repaired), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA diagnostic (one message per cause bit, bit cleared by writing back the value read with the bit removed); [source] shipped code (interrupt on error causes, context-switch save and restore); [public] MC Chip Specification page 3 and page 40 (int_dma_done pin) | The translated physical address is not backed by memory (the diagnostic points a page-table entry 0x80 pages beyond its buffer). |
| 3 | `complete` | established |  | [binary] 6.5 kernel vdma.o (zero written before each transfer and in MCIntClr; bit 3 tested first, bits 1, 2, 4 and 5 fatal, bit 0 repaired), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA diagnostic (one message per cause bit, bit cleared by writing back the value read with the bit removed); [source] shipped code (interrupt on error causes, context-switch save and restore); [public] MC Chip Specification page 3 and page 40 (int_dma_done pin) | The transfer finished. A stop through dma_stdma does not set it. |
| 2 | `pte_not_dirty` | inferred |  | [binary] 6.5 kernel vdma.o (zero written before each transfer and in MCIntClr; bit 3 tested first, bits 1, 2, 4 and 5 fatal, bit 0 repaired), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA diagnostic (one message per cause bit, bit cleared by writing back the value read with the bit removed); [source] shipped code (interrupt on error causes, context-switch save and restore); [public] MC Chip Specification page 3 and page 40 (int_dma_done pin) | Inferred from the shipped diagnostic's message for this bit, "Attempt to access a write-protected page" [binary]: the page-table entry lacks the dirty bit. The host-to-graphics trigger is the source's claim and is unverified. Whether the engine checks dirty for every direction is not settled (the kernel's fault handler demands it only for graphics-to-host transfers). |
| 1 | `tlb_miss` | established |  | [binary] 6.5 kernel vdma.o (zero written before each transfer and in MCIntClr; bit 3 tested first, bits 1, 2, 4 and 5 fatal, bit 0 repaired), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA diagnostic (one message per cause bit, bit cleared by writing back the value read with the bit removed); [source] shipped code (interrupt on error causes, context-switch save and restore); [public] MC Chip Specification page 3 and page 40 (int_dma_done pin) | No valid DMA TLB entry covers the segment of the address. A matching high word whose low word has the valid bit clear counts as a miss. |
| 0 | `pte_invalid` | established |  | [binary] 6.5 kernel vdma.o (zero written before each transfer and in MCIntClr; bit 3 tested first, bits 1, 2, 4 and 5 fatal, bit 0 repaired), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA diagnostic (one message per cause bit, bit cleared by writing back the value read with the bit removed); [source] shipped code (interrupt on error causes, context-switch save and restore); [public] MC Chip Specification page 3 and page 40 (int_dma_done pin) | The page-table entry for the page had its valid bit clear. |

### Register `dma_ctl`

Graphics DMA control. Field positions are the diagnostic's own definitions; the kernel start-up writes 0x2000410c for 4 KiB pages and 4-byte page-table entries ([binary]; 0x2000410e for 16 KiB pages is [source] only), which decodes to a time limit of 512, a slave limit of 4, cache line 32 words, 4-byte entries, 4 KiB pages, interrupt off and translation ON (bit 8 is set in that constant). Each transfer then sets or clears the bits [binary]: the virtual path sets bit 8 and sets bit 4 only for a caller that wants the interrupt; the kernel physical path and the revision-0 descriptor path clear bits 8 and 4. The 4.0.5G PROM DMA test and the Diagnostics 5.2 standalone diagnostic image (ide) write 0x2000400d (8-byte entries, translation off, interrupt off) and their decoding text reports two limits of 512 and 4, translation off, interrupt off, a 32-word cache line, 4 KiB pages and 8-byte entries; the 6.5 ide writes 0x2000400c (4-byte entries). That text confirms the positions of pte_width, page_16k (0 = 4 KiB), cache_line_words (3 = 32 words), irq_enable, tlb_translate, slave_limit and tlb_limit [binary]. Both Indigo PROMs write zero before their memory-clear fill [binary] (translation off, 4-byte entries, 4 KiB pages, cache line 4 words and both limits 0 by the field layout). What the two limit fields and the cache-line field do inside the engine is not stated by any held source (the names say a TLB-side limit and a slave-side limit; the cache-line size presumably sets the coherency granularity for snooped transfers). The reset value is unknown. A qtest can check that all defined fields store, that clearing tlb_translate makes the memory address physical, and that irq_enable gates the interrupt output.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29:20 | `tlb_limit` | unknown |  | [binary] 6.5 kernel vdma.o (VdmaInit constant 0x2000410c; bits 4 and 8 set and cleared per transfer), 4.0.5D and 4.0.5G PROM memory clear (zero), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA setup (0x2000400d with its own decoding text), 6.5 ide.IP20 (0x2000400c); [source] shipped code (field names, widths, the 16 KiB page value, cache line values 0 to 2, slave_count_down) | TLB limit, bits 29:20. The position is from the shipped decoding text, and the software value is 512. The meaning is unknown. |
| 16:12 | `slave_limit` | unknown |  | [binary] 6.5 kernel vdma.o (VdmaInit constant 0x2000410c; bits 4 and 8 set and cleared per transfer), 4.0.5D and 4.0.5G PROM memory clear (zero), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA setup (0x2000400d with its own decoding text), 6.5 ide.IP20 (0x2000400c); [source] shipped code (field names, widths, the 16 KiB page value, cache line values 0 to 2, slave_count_down) | Slave limit, bits 16:12. The position is from the shipped decoding text, and the software value is 4. The meaning is unknown. |
| 9 | `slave_count_down` | inferred |  | [binary] 6.5 kernel vdma.o (VdmaInit constant 0x2000410c; bits 4 and 8 set and cleared per transfer), 4.0.5D and 4.0.5G PROM memory clear (zero), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA setup (0x2000400d with its own decoding text), 6.5 ide.IP20 (0x2000400c); [source] shipped code (field names, widths, the 16 KiB page value, cache line values 0 to 2, slave_count_down) | Inferred that this tells the GIO slave to count addresses down, from the DMA count-direction bit of the GIO 64 byte-count cycle (specification chapter 4). The bit position is in source only; no held binary reads it. With it clear and the increment bit clear, only the memory side goes backwards. |
| 8 | `tlb_translate` | established |  | [binary] 6.5 kernel vdma.o (VdmaInit constant 0x2000410c; bits 4 and 8 set and cleared per transfer), 4.0.5D and 4.0.5G PROM memory clear (zero), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA setup (0x2000400d with its own decoding text), 6.5 ide.IP20 (0x2000400c); [source] shipped code (field names, widths, the 16 KiB page value, cache line values 0 to 2, slave_count_down) | Translate the DMA memory address as virtual through the DMA TLB; clear means physical. |
| 4 | `irq_enable` | established |  | [binary] 6.5 kernel vdma.o (VdmaInit constant 0x2000410c; bits 4 and 8 set and cleared per transfer), 4.0.5D and 4.0.5G PROM memory clear (zero), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA setup (0x2000400d with its own decoding text), 6.5 ide.IP20 (0x2000400c); [source] shipped code (field names, widths, the 16 KiB page value, cache line values 0 to 2, slave_count_down) | Enable the DMA interrupt output. |
| 3:2 | `cache_line_words` | unknown | words_4=0, words_8=1, words_16=2, words_32=3 | [binary] 6.5 kernel vdma.o (VdmaInit constant 0x2000410c; bits 4 and 8 set and cleared per transfer), 4.0.5D and 4.0.5G PROM memory clear (zero), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA setup (0x2000400d with its own decoding text), 6.5 ide.IP20 (0x2000400c); [source] shipped code (field names, widths, the 16 KiB page value, cache line values 0 to 2, slave_count_down) | Cache line size in words, bits 3:2. The position is from the shipped decoding text, which prints 32 words for 3; the other values are in source only. The effect inside the engine is not stated. |
| 1 | `page_16k` | unknown | four_kib=0, sixteen_kib=1 | [binary] 6.5 kernel vdma.o (VdmaInit constant 0x2000410c; bits 4 and 8 set and cleared per transfer), 4.0.5D and 4.0.5G PROM memory clear (zero), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA setup (0x2000400d with its own decoding text), 6.5 ide.IP20 (0x2000400c); [source] shipped code (field names, widths, the 16 KiB page value, cache line values 0 to 2, slave_count_down) | Page size, bit 1. The position is from the shipped decoding text, which reports 4 KiB for a clear bit; the 16 KiB value is in source only. With the entry size it sets the span of one DMA TLB segment: page size times page size divided by entry size (4 MiB for 4 KiB pages and 4-byte entries). |
| 0 | `pte_width` | established |  | [binary] 6.5 kernel vdma.o (VdmaInit constant 0x2000410c; bits 4 and 8 set and cleared per transfer), 4.0.5D and 4.0.5G PROM memory clear (zero), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA setup (0x2000400d with its own decoding text), 6.5 ide.IP20 (0x2000400c); [source] shipped code (field names, widths, the 16 KiB page value, cache line values 0 to 2, slave_count_down) | Size of a page-table entry in the tables the engine walks: 0 is 4 bytes, 1 is 8 bytes. |

### Register `dma_tlb_hi`

DMA TLB entry high word, four entries (the pairs sit 0x10 apart, high word first). Holds the virtual address of one segment, the span that one page of page-table entries maps (4 MiB for 4 KiB pages with 4-byte entries), with the low bits clear. An entry matches when its high word equals the segment of the DMA address and its low word is valid. Software clears unused entries by writing zero and fills a spare entry for the segment after the last one: the 6.5 kernel does this on every virtual transfer that uses fewer than four entries, not only for negative strides ([binary]: high word = last segment plus 4 MiB, low word = 2, valid with table address 0), and clears the high words of the remaining entries. The reason (the engine looks up the following segment even when it never reads from it) is [source] only. With 8-byte entries the segment is 2 MiB (the Diagnostics 5.2 standalone diagnostic image (ide) masks the address with 0xffe00000, the 6.5 ide with 0xffc00000 for 4-byte entries) [binary]. The reset value is unknown. A qtest can check that each of the four pairs stores independently and that a DMA whose segment matches no pair stops with the TLB-miss cause.

Array of 4 registers, stride 16.

### Register `dma_tlb_lo`

DMA TLB entry low word, four entries. Names the page of page-table entries that covers the segment in the matching high word, in the same layout as a R4000 EntryLo register: the physical address of the table divided by 64 in bits 25 to 6 (so the table is 4 KiB aligned) and a valid bit at bit 1. The engine reads the page-table entry for each page it touches from main memory at that table address plus the page index times the entry size, so the entries must have reached memory (the kernel flushes its cache before starting). The reset value is unknown.

Array of 4 registers, stride 16.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25:6 | `pt_addr` | established |  | [binary] 6.5 kernel vdma.o (vdma_set_tlb, vdma_fault: low word is the table address divided by 64 with bit 1 set), Diagnostics 5.2 and 6.5 ide.IP20 TLB helper; [public] MC Chip Specification page 24 | Frame number (physical address divided by 4096) of the page-table page; with the low six bits clear the register value is the physical address divided by 64 [binary: vdma_set_tlb, ide TLB helper]. |
| 1 | `valid` | established |  | [binary] 6.5 kernel vdma.o (vdma_set_tlb, vdma_fault: low word is the table address divided by 64 with bit 1 set), Diagnostics 5.2 and 6.5 ide.IP20 TLB helper; [public] MC Chip Specification page 24 | Entry valid. |

### Register `rpss_ctr`

RPSS counter: 32 bits, read only, rolls over without an interrupt. It advances by the divider register's increment every divider-plus-one CPU clocks; at reset that is one every 100 nanoseconds at 50 MHz. The page is mappable by user processes. A qtest can check that two reads differ and that a write is ignored.

### Register `dma_memadr`

DMA memory address in bytes, virtual or physical according to dma_ctl.tlb_translate. Any byte alignment is accepted for the start. It advances as the DMA runs: after a stop or fault it holds an address in the page that stopped the engine (the kernel uses it to find the faulting page) and the engine resumes from it, so a context switch can save and restore it. With the mode increment bit clear the diagnostic starts at the last byte of the buffer and the address counts down. The reset value is unknown. A qtest can check readback, and that after a physical-mode DMA it has moved by the bytes transferred (inferred for the exact value).

### Register `dma_memadrd`

Writes dma_memadr and loads default values into the other parameters. Established: the write sets the memory address, and one comment in the diagnostic says the write turns snooping on in the mode register. Inferred from the diagnostic's use: a default transfer of one line of 12 bytes (the diagnostic writes dma_size only when it wants another length), zoom 1 and stride 0, host-to-graphics with the increment bit set (the diagnostic ORs in the graphics-to-host bit afterwards to read back, and ORs in the sync bit). The header lists the register write-only; the specification lists it read-write. Which registers the defaults cover (the GIO address and the working count are not known to be among them) is unknown. A qtest can check that after a write the memory address reads back, that mode reads back with snoop set and graphics-to-host clear, and that dma_size reads back one line of 12 bytes.

### Register `dma_size`

DMA line width in bytes and line count. The width is in bytes with no alignment requirement (the diagnostic fills two bytes that straddle a word boundary and reads back exactly those two bytes changed); a width above 65535 does not fit, so the kernel splits a long linear transfer into lines of 32768 bytes plus a remainder. The count is the number of lines; a height of one with a stride of zero is the linear case. After a stop the register is saved and restored as part of the engine state. The reset value is unknown. A qtest can check readback and that a fill of N lines of W bytes writes exactly N * W bytes when the stride is zero.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `height` | established |  | [binary] 6.5 kernel vdma.o (MCdma packs width in bits 15:0 and height in bits 31:16; vdma_kv splits above 65535 bytes into 32768-byte lines), 4.0.5D and 4.0.5G PROM memory clear (0x8000 wide lines); [source] IDE graphics VDMA diagnostics (byte granularity) | Number of lines. |
| 15:0 | `width` | established |  | [binary] 6.5 kernel vdma.o (MCdma packs width in bits 15:0 and height in bits 31:16; vdma_kv splits above 65535 bytes into 32768-byte lines), 4.0.5D and 4.0.5G PROM memory clear (0x8000 wide lines); [source] IDE graphics VDMA diagnostics (byte granularity) | Line width in bytes. |

### Register `dma_stride`

Memory-side line stride and vertical zoom. The stride is the signed byte distance from the end of one line to the start of the next (positive for lines separated by padding, negative to walk the image bottom to top: the diagnostic starts at the last line and uses minus the sum of line width and frame width). The zoom is how many times each line is sent before the engine moves on; the header says at most 1023. The diagnostic sends one line with zoom N and gets N identical lines on the graphics side. Whether the stride is applied between zoom repeats (inferred: no, the line is re-read from its start) is not shown. The kernel forces the stride to zero when the transfer has one line, to avoid an occasional TLB-miss error. The reset value is unknown. A qtest can check readback of both halves and that a one-line zoom-N transfer sends N copies.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25:16 | `zoom` | inferred |  | [binary] 6.5 kernel vdma.o (MCdma packs stride in bits 15:0 and zoom in bits 31:16, forces stride 0 for one line), 6.5 gr2_dma.o (negative stride), PROM memory clear (0x10000); [source] shipped code (vdma_args; zoom limit 1023) and the IDE graphics VDMA stride and zoom diagnostics | Line repeat count; the header's maximum of 1023 gives ten bits. Bits 31:26 are not described. |
| 15:0 | `stride` | established |  | [binary] 6.5 kernel vdma.o (MCdma packs stride in bits 15:0 and zoom in bits 31:16, forces stride 0 for one line), 6.5 gr2_dma.o (negative stride), PROM memory clear (0x10000); [source] shipped code (vdma_args; zoom limit 1023) and the IDE graphics VDMA stride and zoom diagnostics | Stride in bytes, two's complement. |

### Register `dma_gio_adr`

GIO slave address of the DMA, or the constant to store in fill mode. Writing it does not start the DMA. The context-switch diagnostic reads it after stopping a transfer and restarts through dma_gio_adrs with the value it read, so the register holds the address the engine would use next (inferred: it advances for a slave that takes incrementing addresses). The graphics board's command port takes every beat at the same address; the engine's GIO transactions carry the start address and a byte count and the slave counts addresses itself. The reset value is unknown. A qtest can check that a write does not start a transfer and that dma_run.running stays 0.

### Register `dma_gio_adrs`

Writes the GIO address (or fill constant) and starts the DMA with the parameters now in the other registers. The kernel and diagnostics write it last. It also restarts a stopped transfer after a software fix (the diagnostic rewrites it after repairing a TLB entry or a page-table entry). The header lists it write-only; the specification lists it read-write, and no held code reads it. The reset value is unknown. A qtest can check that a write sets dma_run.running (or completes at once for a small physical transfer) and that the transfer uses the registers' contents at the time of the write.

### Register `dma_mode`

DMA mode. The Indigo PROM's memory clear writes 0x5a (long burst, increment, fill, graphics-to-host). The shipped 6.5 GR2 kernel driver writes 0x54 for host-to-graphics pixel transfers (long burst, increment, sync) and 0x56 for graphics-to-host. The snoop and long-burst bits are never set together in any held code. Bit 0 and bits 31:7 are not described. The reset value is unknown. A qtest can check readback and that fill mode writes the constant in dma_gio_adrs over the range.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `long_burst` | inferred |  | [binary] the 0x54, 0x56 and 0x5a mode values in the kernel and PROM code include this bit; [source] the software cache flush the driver uses instead of snooping. Driver use only. | Long-burst transfers; used when software flushes the cache instead of snooping. |
| 5 | `snoop` | inferred |  | [source] IDE graphics VDMA diagnostic comment (the defaults turn snooping on through this bit) and shipped code; needs cpuctrl0.snoop_en [public]. | Snoop the CPU cache during the transfer (short bursts); needs cpuctrl0.snoop_en. |
| 4 | `increment` | inferred |  | [source] IDE graphics VDMA diagnostic (with the bit clear the buffer is walked down from its last byte); bit name from shipped code | Memory address increments (clear: decrements, 16-bit aligned steps in the diagnostic). |
| 3 | `fill` | inferred |  | [binary] 4.0.5D and 4.0.5G PROM memory clear (mode 0x5a with a zero constant); the byte-lane rule is from the IDE graphics VDMA fill diagnostic [source]. Inferred from driver use: no held source describes this bit alone. | Write a constant (the value in dma_gio_adrs) to memory instead of reading the GIO side. The constant is a 32-bit word whose byte lanes follow the memory address: a two-byte fill that starts at the last byte of a word writes that byte's lane of the constant and the first byte lane of the next word's. |
| 2 | `sync` | inferred |  | [source] IDE graphics VDMA diagnostic (the bit is always set for the Express board, and the board's sync source decides when the transfer starts). The pin is in the MC Chip Specification, page 39 [public]; the bit-to-pin link is driver use, not a document. | Delay the transfer until the graphics board asserts its DMA synchronisation input (the MC's gio_dmasync_n pin, specification page 39); the Express board uses it to start on vertical retrace. |
| 1 | `gfx_to_host` | inferred |  | [binary] the 6.5 kernel vdma.o (vdma_kv) and the 6.5 gr2_dma.o use modes 0x54 and 0x56, which differ only in this bit; vdma_fault tests it before entry bit 2. Inferred from that driver use: the MC Chip Specification has no DMA mode register (section 2.3, page 11). | Transfer from graphics to host memory (clear: host to graphics). |

### Register `dma_count`

Working counters of the running transfer: the remaining zoom count and the remaining byte count of the current line. Established: the register reads and writes, the diagnostic saves and restores it with the other state across a stop, and the Indigo PROM writes 1 in bits 31:16 before a fill, commenting that this is the zoom factor of one. Inferred: the high half is the zoom count and the low half the bytes left in the line; the kernel never writes the register and starts transfers correctly ([binary]: the 6.5 kernel VDMA object has no write to this register), so the start write must reload it from dma_size and dma_stride (the PROM write is then redundant). The reset value is unknown. A qtest can check readback and that it is reloaded when a transfer starts.

### Register `dma_stdma`

Start or resume the transfer. A write of 1 resumes a stopped transfer from the saved state (kernel after a page-fault fix; a diagnostic uses it to start after programming dma_gio_adr), a write of 0 stops a running transfer (kernel after a timeout, diagnostics for a stop and restart test); dma_run.running then clears after the engine drains, and the complete cause is not set unless the transfer had already finished. The header marks it readable; the value read is not described. The reset value is unknown. A qtest can check that a write of 0 stops a long fill with dma_run.complete clear and that a write of 1 finishes it with the correct final contents.

### Register `dma_run`

DMA status: the cause bits plus a running bit. The PROM polls the running bit to wait for its memory clear; the kernel polls bit 6 up to 500000 times with a one microsecond delay each, about half a second, and restarts the count after each repaired fault ([binary] vdma_wait; the 4.0.5G PROM and ide diagnostics use the same count). A write is ignored. The reset value is unknown. A qtest can check that bit 6 reads 1 while a long fill runs and 0 afterwards, and that bits 5:0 equal dma_cause.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `running` | established |  | [binary] 6.5 kernel vdma.o (vdma_wait: bit 6 running, bit 3 complete, bits 5:0 causes), 4.0.5D and 4.0.5G PROM memory clear (polls bit 6), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA diagnostic; [source] shipped code | A DMA is in progress. |
| 5 | `table_not_memory` | established |  | [binary] 6.5 kernel vdma.o (vdma_wait: bit 6 running, bit 3 complete, bits 5:0 causes), 4.0.5D and 4.0.5G PROM memory clear (polls bit 6), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA diagnostic; [source] shipped code | As in the cause register. |
| 4 | `phys_not_memory` | established |  | [binary] 6.5 kernel vdma.o (vdma_wait: bit 6 running, bit 3 complete, bits 5:0 causes), 4.0.5D and 4.0.5G PROM memory clear (polls bit 6), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA diagnostic; [source] shipped code | As in the cause register. |
| 3 | `complete` | established |  | [binary] 6.5 kernel vdma.o (vdma_wait: bit 6 running, bit 3 complete, bits 5:0 causes), 4.0.5D and 4.0.5G PROM memory clear (polls bit 6), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA diagnostic; [source] shipped code | As in the cause register. |
| 2 | `pte_not_dirty` | inferred |  | [binary] 6.5 kernel vdma.o (vdma_wait: bit 6 running, bit 3 complete, bits 5:0 causes), 4.0.5D and 4.0.5G PROM memory clear (polls bit 6), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA diagnostic; [source] shipped code | As in the cause register. |
| 1 | `tlb_miss` | established |  | [binary] 6.5 kernel vdma.o (vdma_wait: bit 6 running, bit 3 complete, bits 5:0 causes), 4.0.5D and 4.0.5G PROM memory clear (polls bit 6), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA diagnostic; [source] shipped code | As in the cause register. |
| 0 | `pte_invalid` | established |  | [binary] 6.5 kernel vdma.o (vdma_wait: bit 6 running, bit 3 complete, bits 5:0 causes), 4.0.5D and 4.0.5G PROM memory clear (polls bit 6), Diagnostics 5.2 ide.IP20 and 4.0.5G PROM DMA diagnostic; [source] shipped code | As in the cause register. |

### Register `dma_memadrds`

Writes dma_memadr, loads the same defaults as dma_memadrd and starts the transfer: with dma_gio_adr already written, the one write runs a default transfer (the diagnostic sends three words to a slave with only this register and dma_gio_adr). The header lists it write-only. Which parameters the defaults cover is unknown, as for dma_memadrd. A qtest can check that one write after dma_gio_adr runs a default 12-byte transfer to completion.

### Register `semaphore`

Sixteen user semaphores, each in its own 4 KiB page so a page can be mapped into a user process. A read returns the bit and sets it to one; a write stores bit 0.

Array of 16 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `sem` | established |  | MC Chip Specification, sections 2.6.1 and 5.18; shipped code | Semaphore bit. |
