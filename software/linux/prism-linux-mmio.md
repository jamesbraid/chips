# Linux on the Prism: the registers the kernel reads and writes itself, in boot order

Which SHub 1, SHub 2, TIO, TIOCA and TIOCP registers the three kernels that matter for a Prism access directly (not through a SAL call), in the order they first do so, with the value each must return and what the kernel does on a wrong one. The SAL side (calls `0x55`, `0x56`, `0x57`, `0x5f`, `0x4a`, `0x51`, `0x60`, config cycles) is in [Prism Linux, section 4](prism-linux.md#4-what-linux-needs-of-the-machine-for-a-prism-with-tioca-and-tiocp); the TIOCP rows are extended from [the TIOCP storage contract](../../devices/tiocp/storage-contract.md) and the counter from [the TIO counter page](../../devices/tio/rtc.md). Nothing was run and no hardware was read.

**Grades.** Every Linux statement here is a *software expectation*: what that source needs or tolerates, never a silicon fact. The kernel configs and symbol tables read from shipped files are *established* for what they show (a config line, a symbol), and rated as such where used. *Inferred* and *unknown* as in [AGENTS.md](../../AGENTS.md).

## First reads in short

What the Linux SN2 kernels (2.6.5 ProPack 4, 2.6.18, the Prism ISO kernel) read first from each chip on a Prism, as software expectations from the tables below: **SHub 1** (Prism is SHub 1; SHub 2 rows are for the Altix 4700 and use the SHub 2 offsets of the same registers): the real-time clock `SH_RTC`, then `SH1_SHUB_ID` once per memory node (revision under 3 turns on workarounds), then the LED port stores. **TIO**: no register walk; the TIO node-id word `0x9006_0e80` is read only when the PROM supplied a flush list (revision bits 31:28 equal to 1 skip the flush read). **TIOCP** and **PIC** bridges: `+0x20` control read-modify-write (bit 21, page size), then `+0x50` tflush for a TIOCP. **TIOCA**: `control1` (`+0x08`) read-modify-write first, then `control2` (`+0x10`), the alias status words, `int_mask` (`+0x78`), the aperture and the table pointer, in the order of rows C1 to C8. Everything else comes from SAL answers. **Byte order:** the PIC and TIO accessors (`readq`, `readl`, `__sn_readq_relaxed`, `pcireg_*`) are plain volatile loads and stores of the register's own width, with no software byte swap, so a little-endian model returns each register as a native 64-bit or 32-bit value (established, `arch/ia64/include/asm/sn/io.h` and `pcibr_reg.c` in linux-sn2); swapping of DMA data is a bridge bit (Device bit 19, `ATE_SWAP_ON`), not a software step.

## 1. Sources: what was read and what was not

| Kernel | Source read | Tag or build | Notes |
|---|---|---|---|
| **A. SLES 9 SP3 / ProPack 4 `2.6.5-7.244-sn2`** and **ProPack 4 SP4 `2.6.5-7.308-rtgfx`** (the Prism-era kernel: `CONFIG_AGP_SGI_TIOCA=m`, see [Prism page](../../platforms/sn2/prism.md#software-sgi-shipped)) | The vendors' own patched trees, taken from the `kernel-source` package of SLES 9 SP3 (`kernel-source-2.6.5-7.244.ia64.rpm`, in `SLES-9-SP-3-ia64-GM-CD1.iso`, ISO sha256 `bb6d5e31...0fe`, package sha256 `317deacf...767`) and the `kernel-rtgfx-source` package of ProPack 4 SP4 (`kernel-rtgfx-source-2.6.5-7.308.ia64.rpm` in `propack-4SP4-cd3-extn.iso`, ISO sha256 `837cdfbf...a36`, package sha256 `2bf4bd99...e9f`). Read: `arch/ia64/sn/{kernel,pci}`, `include/asm-ia64/sn`, `drivers/char/{mmtimer,snsc}*.c`, `arch/ia64/pci`, and for rtgfx `drivers/char/agp/sgi-agp.c`. Config and symbols: `config-2.6.5-7.244-sn2` and `System.map-2.6.5-7.244-sn2` from `kernel-sn2-2.6.5-7.244.ia64.rpm` (package sha256 `5c084180...429`), and the rtgfx `.config` from the source package. | `2.6.5-7.244`, `2.6.5-7.308` | The text index over the held sources has no SUSE or ProPack kernel source (only documents and the mainline, history and `linux-sn2` roots), so these came from the held ISOs. Not read: the SUSE `kernel/timer.c`, `arch/ia64/kernel` and `drivers/serial` (generic code); the separate `km-*` module packages (`xpmem`, `fglrx`). |
| **B. Linux v2.6.18** (the mainline release RHEL 5 is based on) | The Linux history tree at `v2.6.18`: the same paths plus `drivers/serial/sn_console.c`, `kernel/timer.c`, `arch/ia64/kernel/setup.c` | `v2.6.18` | Not RHEL's own tree: that was not available, and a vendor backport can differ. |
| **C. The Prism ISO kernel** `7.3.0-epic1-SN2-GPU-eb5ca12536d3-ia64` | `nsafran1217/linux-sn2` at `eb5ca12536d3` (local clone, read with `git show` and `git archive`; nothing was cloned or checked out for this page) | `eb5ca12536d3` | The same paths under `arch/ia64/include/asm/sn`; `drivers/char/mmtimer.c`, the XPC/XP driver, `sgi_hotplug` and `plx_bridge_fixup.c` are gone from this tree. The ISO's `.config` is not shipped. |
| Mainline **v2.6.5** | History tree `v2.6.5`: `arch/ia64/sn/{kernel,io}`, `include/asm-ia64/sn` | `v2.6.5` | A different design (hardware graph, hub II and Bridge driven directly), no TIO, TIOCA or TIOCP. Section 7. |

The SUSE tree is not the mainline v2.6.5 code. It carries the platform code that later mainline v2.6.14 to v2.6.18 has (`sn_pci_provider[]`, `pcibr_provider`, `tioca_provider`, `tioce_provider`, `pcibr_reg.c`, `tiocx.c`), which [the early-boot page](sn2-early-boot.md) found from the binary; here it is read as source. Line numbers below are in the extracted files: `A` is 7.244 unless written `7.308`.

Config facts (established, shipped files): both SUSE kernels have `CONFIG_IA64_SGI_SN2=y` (not generic), 16 KiB pages, `NR_CPUS=512`, `CONFIG_SGI_TIOCX=y` (built in), `CONFIG_MMTIMER=m`, `CONFIG_IA64_SGI_SN_XPC=m`, `CONFIG_HOTPLUG_PCI_SGI=m`, `CONFIG_SGI_SNSC=y`; rtgfx adds `CONFIG_AGP_SGI_TIOCA=m`. The 7.244 `System.map` has `tioca_init_provider`, `tioca_bus_fixup`, `tioce_init_provider`, `pcibr_init_provider`, `ice_error_init`, `hub_error_init`, `bte_copy`, `sn2_global_tlb_purge`, `tiocx_init` (built-in), so the SLES 9 kernel does bind a TIOCA bus. With 16 KiB pages the TIOCP and PIC control bit 21 is set (T1).

## 2. Address forms

The kernel builds every SHub register address from two numbers the SAL gives it (`GET_SN_INFO`, `0x1e`): the NASID shift `N` (38 in the kernel's fallback, which is also what the PROM uses for the TIO counter) and the AS shift `N - 2`. Address map: [SN2 node physical address map](../../platforms/sn2/address-map.md). In the kernel's virtual form the high bits are `0xc000_0000_0000_0000` (region 6, uncached); `pio_phys_*` and `GLOBAL_MMR_PHYS_ADDR` use physical mode with bit 63 set (`0x8000_0000_0000_0000`).

| Form (source macro) | SHub 1 | SHub 2 |
|---|---|---|
| local MMR (`LOCAL_MMR_ADDR(off)`) | `0xc000_0000_0000_0000 \| 0x80_0000_0000 \| off` | `0xc000_.. \| 0x2_0000_0000 \| off` |
| global MMR (`GLOBAL_MMR_ADDR(n, off)`) | `0xc000_.. \| 0x8_0000_0000 \| n << N \| off` | `0xc000_.. \| 0x3_0000_0000 \| n << N \| off` |
| global, physical (`GLOBAL_MMR_PHYS_ADDR`) | same with `0x8000_..` | same with `0x8000_..` |
| TIO register (`TIO_IOSPACE_ADDR(n, off)`, odd `n`) | the global form | `0xc000_.. \| n << N \| off \| 1 << (N - 2)` |
| `REMOTE_HUB_{L,S}(n, off)`, even `n` | offsets with bit 32 set: the global form; II offsets (`0x0040_0000` up): small window 1, `NODE_SWIN_BASE(n,1) + 0x80_0000 + off` | the global form |

So at `N = 38` on SHub 1 the RTC is at `0xc000_0081_101c_0000` (local), the SHUB_ID of node `n` at `0xc000_0009_1006_0580 \| n << 38`, and the TIO node-id register of TIO `n` at `0xc000_0008_9006_0e80 \| n << 38` (software expectation, from `addrs.h`; the same TIO offset family as the PROM's `0x8000_0008_901c_0000`, [TIO counter](../../devices/tio/rtc.md)).

## 3. The registers, with the value each must return

R-numbers are used by the per-kernel tables in section 4. "Wrong" says what the source does with a value that is not the one listed.

| R | Register (SHub 1 offset; SHub 2 offset) | Access | Value needed | If wrong |
|---|---|---|---|---|
| R1 | `SH_RTC` (`0x1_101c_0000`; `0x2_101c_0000`), local node's own | R8, many times | 55-bit counter (`SH_RTC_MASK` `0x007f_ffff_ffff_ffff`), never going backwards on a read by any CPU, ticking at the rate `SAL_FREQ_BASE` type 2 reports ([counter page](../../devices/tio/rtc.md) for the PROM side). The source keeps a 33.33 MHz fallback when SAL fails or reports under 100000 Hz | A stuck counter stalls the wall clock; in B and C `ia64_sn_udelay` then never returns (any `udelay`). A wrong rate gives a wrong clock only. No panic or warning |
| R2 | `SH1_SHUB_ID` (`0x1_1006_0580`; none), once per memory node, even NASID, global form; and local form only in the old-PROM fallback of `ia64_sn_get_sn_info` | R8 | Revision bits 31:28 of 3 or more. In the fallback also bits 52:48 give the region size | Revision 0 to 2 turns on the SHub 1.1 workarounds: row R4 every timer tick on every CPU, and the IPI path takes the global PTC lock and waits on R7 |
| R3 | `SH_REAL_JUNK_BUS_LED0` plus `slice << 16` (`0x7_fed0_0000`; `0xf000_0000`) | W2 (a 16-bit store), local | Accept and ignore; no read-back | none |
| R4 | `SH1_PI_CAM_CONTROL` (`0x1_2005_0300`; none), global form | W8 of `0x8000_0000_0000_0010` | Accept (only when R2 gave revision 0 to 2) | none |
| R5 | `SH_IPI_INT` (`0x1_1000_0380`; `0x1000_0380`), global physical form of the target node, via `pio_phys_write_mmr` | W8 | Accept, then raise vector `IDX` (bits 59:52) with delivery mode `TYPE` (bits 2:0: 0 INT, 2 PMI, 4 NMI, 5 INIT) on the CPU whose SAPIC id is in `PID` (bits 19:4). `BASE` (bits 21+) is `0xfee` and `SEND` is bit 63 | An IPI that is not delivered hangs SMP bring-up (the AP wakeup is the first) or any later cross-call. No panic |
| R6 | `SH_EVENT_OCCURRED` (`0x1_1001_0000`; `0x1001_0000`) read; `SH_EVENT_OCCURRED_ALIAS` (`+0x8`) write, local | R8, W8 | Pending bits (UART 20, IPI 28, II 29 and 30; SHub 2 also 33 and 34) read 0 when idle. A write to the alias of a set bit clears it (write-one-to-clear, inferred from the kernel's use as "clear pending") | A bit that stays set after the alias write: in A and B the UART vector's `sn_end_irq` sends the CPU an IPI to itself again (a self-IPI storm); the other bits are ignored. C has no `end` hook |
| R7 | `SH1_PIO_WRITE_STATUS_0` (`0x1_2007_0200`, slice 0) and `_1` (`0x1_2007_0280`, slice 2); SHub 2 `0x2007_0200`, `0x2007_0300`, `0x2007_0280`, `0x2007_0380` for slices 0 to 3. Local form in A, global form of the CPU's own node in B and C. Alias at `+0x8` | R8; in deadlock recovery only, W8 of `7` to the alias (SHub 1) or R8 of the alias (SHub 2) | Idle value: SHub 1 bits 61:56 (the write count) all ones, `0x3f00_0000_0000_0000` (the kernel stores the mask itself as the idle value, "PV 871084"); SHub 2 count 0. Bit 1 (write deadlock) clear | **A plain zero on SHub 1 hangs the kernel**: `__sn_mmiowb`, `wait_piowc` and `sn_migrate` loop until the count field equals the idle value, with no timeout |
| R8 | `SH1_PTC_0` (`0x1_101a_0000`) and `SH1_PTC_1` (`+0x80`); SHub 2 `SH2_PTC` (`0x1_7000_0000 + (rid << 4)`), global physical form of every node in the mm's CPU mask | W8 pairs (SHub 1: PTC_0 then PTC_1, back to back, `psr.ic` off) | SHub 1 PTC_0: bit 0 `A`=1, the page size (log2) from bit 2, the region id (`mm context << 3 \| region number`) from bit 8, bit 63 `START`. PTC_1: virtual address of the page, bit 63 `START`. SHub 2: bit 0 `A`=1, page size from bit 2, address in bits 60:12, bit 63; the region id is in the register address (`SH2_PTC + rid << 4`). Purge that address range from every CPU's TLB on that node, and only then let R7's count return to idle | The kernel waits on R7 after each batch. A purge that is not done leaves stale translations (memory corruption in the guest); a count that never idles hangs. A set deadlock bit sends the kernel into `sn2_ptc_deadlock_recovery` (rewrites the pair after clearing R7 through its alias) |
| R9 | `TIO_NODE_ID` (TIO offset `0x9006_0e80`), TIO form | R8, low 4 bytes used | Bits 31:28 are the TIO revision; see [storage contract B6](../../devices/tiocp/storage-contract.md); only read when the PROM gave a flush list | Revision 1: the kernel skips the flush read; anything else: it reads `cp_wr_req_buf` (T6) |
| R10 | TIOCP and PIC bridge registers | | | see section 5, rows T1 to T6 |
| R11 | TIOCA registers | | | see section 5, rows C1 to C11 |
| R12 | The PIC flush protocol (PIC only, even NASID, flush list present): a write of 0 to the PROM's flush word in memory, a 4-byte write of 1 to the device's force-interrupt register (`sfdl_force_int_addr`, the bridge's `p_force_pin`), then poll the flush word until it reads `0x10f` | W8 (memory), W4, R8 loop | The PIC must answer the forced interrupt by writing `0x10f` to the flush word | An endless poll |
| R13 | TIOCX: `TIO_ICE_FRZ_CFG` (TIO offset `0xb000_8100`), `TIO_ICE_PMI_TX_CFG` (`0xb000_b100`), credit status (`0xb000_be18`), the CX widget id (small window 3, `+0`) | R8/W8 | Only reached if the L1's I/O board answer (SAL `SN_SAL_SYSCTL_OP` `0x02000030`, op 1) is `0x5e`, `0x2b` or `0x0800`; see section 6 | Reads must be stored values; the credit read must be `0xf` for a "bitstream loaded" device |
| R14 | `SH_EVENT_OCCURRED`, `SH_RTC1/2/3_INT_CONFIG` (`0x1_1000_1480` and two more), `_INT_ENABLE` (`0x1_1000_1500` ...), `SH_INT_CMPB/C/D` (`0x1_101b_0080`, `0x100`, `0x180`) | W8 | Plain storage plus the event bit and interrupt; user-triggered (`mmtimer`, A and B only) | A user timer never fires |
| R15 | BTE: SHub 1 `IIO_IBLS0` (`0x0041_0000`, via the II small window; `+8` source, `+0x10` destination, `+0x18` control, `+0x20` notify) and `IIO_IBLS1` (`0x0042_0000`); SHub 2 `SH2_BT_ENG_CSR_0..3` (`0x3004_0000`, `0x3005_0000`, `0x3006_0000`, `0x3007_0000`, source `+0x80`, destination `+0x100`, notify `+0x180`) | R8 status, W8 | Status bit 20 (busy) and bit 16 (error) clear before a copy. The kernel sets the memory notify word to all ones except bit 21 (`BTE_WORD_BUSY`), starts the engine, and the engine must overwrite that word with the final status when done (bit 16 set means failure) | A busy engine is skipped; an error or a notify word that never changes runs `bte_error_handler` after 40 s and retries. Only the XPC, XPNET and `mspec` zero-fill callers reach it (section 6) |
| R16 | II error registers: `IIO_ICRB_{A..E}(n)`, `IIO_ICDR` (`0x0040_0390`), `IIO_ICMR` (`0x0040_03a8`), `IIO_IMEM` (`0x0040_01e8`), `IIO_IECLR` (`0x0040_01f8`), `IIO_IBCR` (`0x0040_0200`) | R8/W8 | Only on a hub error interrupt (vector `SGI_II_ERROR`), after SAL `SN_SAL_HUB_ERROR_INTERRUPT` | Never on a healthy boot |

## 4. Per-kernel first-access tables, in kernel order

Each row is one first access on a Prism (SHub 1, a TIO with a TIOCA and TIOCP buses, one compute node). "Direct" below means not through a SAL call. The SAL calls between rows are in the pages named in the introduction. Row references are to section 3 (R) and section 5 (T for TIOCP/PIC rows, C for TIOCA rows).

### A. SUSE 2.6.5-7.244-sn2 and 2.6.5-7.308-rtgfx

| # | When | Access | Function (`arch/ia64/sn/...`, line) | Note |
|---|---|---|---|---|
| 1 | `cpu_init`, `acpi_*`, early console | none | `sn_cpu_init` pass 1, SAL only | no direct access before `sn_setup` |
| 2 | `sn_setup` -> `sn_cpu_init` pass 2 | R2, once per memory node | `sn_check_for_wars` (`kernel/setup.c:228`, called at `:610`) | revision under 3 enables R4 and the IPI lock |
| 3 | `sn_setup` -> `sn_timer_init` | R1, first read | `sn_timer_init` (`kernel/sn2/timer.c`); the interpolator registration reads the counter (generic code, read at v2.6.18, not re-read in the SUSE tree: inferred) | the 7.244 tree has no `sn_udelay` and no printk clock |
| 4 | first idle | R3 | `snidle` (`kernel/idle.c:18`, `:26`) | 16-bit stores at `LED0 + slice << 16` |
| 5 | first timer ticks | R3 every `HZ / 2` ticks; R4 each tick if row 2 found revision 0 to 2; T5 (PIC only) every 100 ticks | `sn_timer_interrupt` (`kernel/sn2/timer_interrupt.c:49`, `:57`, `:60`); `sn_lb_int_war_check` (`kernel/irq.c:410`) | the PIC read only runs once `sn_ioif_inited` is set and some irq is registered; TIOCP and TIOCA buses return before the read (`kernel/irq.c:355`) |
| 6 | SMP bring-up | R5, first for the AP wakeup | `sn_send_IPI_phys` (`kernel/sn2/sn2_smp.c:387`, write `:404`) | SHub 1.1: also the global lock and a read of R7 (`:406`) |
| 7 | `subsys_initcall(sn_pci_init)` | none (provider tables, SAL walk, `request_irq` of the error vectors `0x31`, `0x33`, `0x35`, `0x36`) | `sn_pci_init` (`kernel/io_init.c:471`, `sn_fixup_ionodes` at `:500`), `ice_error_init`/`hub_error_init` (`:191`, `:193`) | |
| 8 | per TIOCP or PIC bus | T1 | `pcibr_bus_fixup` (`pci/pcibr/pcibr_provider.c`) | RMW of control bit 21; bit 21 set with 16 KiB pages |
| 9 | per TIOCA bus | C1 to C8 | `tioca_bus_fixup` -> `tioca_gart_init` (`pci/tioca_provider.c:179` to `:201`) | refused below SAL revision `0x0406` on SHub 1 |
| 10 | `subsys_initcall(tiocx_init)` | SAL `0x02000030` op 1; R13 only if the answer matches | `tiocx_init` (`kernel/tiocx.c:482`; MMIO at `:513`, `:514`) | section 6 |
| 11 | first driver `mmiowb()` or I/O-port write (e.g. a NIC or HBA), and every process migration in B and C only | R7 | `__sn_mmiowb` (`kernel/iomv.c:67`) | SUSE has no `sn_migrate` |
| 12 | first non-relaxed read of a device BAR (with a flush list) | R9 then T6, or R12 | `sn_dma_flush` (`pci/pcibr/pcibr_dma.c:300`) | |
| 13 | each device interrupt | R6; T4 after the handler | `sn_ack_irq` (`kernel/irq.c:77`); `sn_end_irq` (`:90`), `force_interrupt` (`:108`) | `sn_force_interrupt_flag` defaults to 1 |
| 14 | first global TLB flush with two or more CPUs in the mm | none on 7.244 (the local node uses `ptc.ga`); **R8 on 7.308** | `sn2_global_tlb_purge` (`kernel/sn2/sn2_smp.c`, `:308` 7.244, `:259` 7.308) | 7.308 defines `local_node_uses_ptc_ga` as 0 (`:80`): the one-node SHub 1 case uses the registers |
| 15 | module loads | `mmtimer` (R14 only on a user timer), `xpc` (R15, `SH1_IPI_ACCESS`, `SH1_MD_DQLP/DQRP_MMR_DIR_PRIVEC0`), `fetchop` (R15 only if the EFI map has UC-only ranges), `sgi-agp` (C9 to C11, 7.308) | | `CONFIG_MMTIMER=m`, `CONFIG_IA64_SGI_SN_XPC=m`, `CONFIG_FETCHOP=m` |
| 16 | `agp_sgi_init` then the radeon/fglrx bind | C9 to C11 | `tioca_fastwrite_enable` (`pci/tioca_provider.c:262`), `tioca_tlbflush`, `tioca_dma_d48` (`:349`) | 7.308 only |

### B. Linux v2.6.18

Same as A except:

| # | Difference | Where |
|---|---|---|
| 2' | R1 is read first, at the top of `sn_setup` (`sn2_rtc_initial = rtc_time()`, `kernel/setup.c:388`), and by every printk timestamp afterwards (`ia64_sn2_printk_clock`, `:366`) | before row 2 |
| 3' | `sn_udelay`: R1 polled for every `udelay` (`kernel/sn2/timer.c:40`) | |
| 6' | `sn_send_IPI_phys` at `kernel/sn2/sn2_smp.c:338` (write `:355`) | |
| 7' | `hub_error_init`/`ice_error_init` at `kernel/io_init.c:246`, `:248` | |
| 8' | `pcibr_bus_fixup` also asks SAL for the nearest node (no register); the bridge base is the PROM's with the region bits OR-ed in | |
| 11' | R7 is also read by `sn_migrate` (`kernel/sn2/sn2_smp.c:105`) when a task moves between CPUs: the **old** CPU's register is read | needs SMP |
| 13' | `sn_ack_irq` at `kernel/irq.c:79`, `sn_end_irq` at `:92` | |
| 14' | `local_node_uses_ptc_ga` is 1 on SHub 1 (`sn2_smp.c:63`): no R8 on a one-node Prism; SHub 2 uses R8 for the local node too | |

### C. The Prism ISO kernel (`eb5ca12536d3`)

| # | When | Access | Function (line) | Difference from B |
|---|---|---|---|---|
| 1 | `setup_arch`: early console, then OS features, then `cpu_init`, then `sn_setup` | none until row 2 | `sn_set_io_os_features` (`setup.c:203`), `sn_cpu_init` pass 1 | SAL only |
| 2 | `sn_setup` first line | R1 | `sn2_rtc_initial = rtc_time()` (`setup.c:393`); `rtc_time()` is a plain 8-byte load at `LOCAL_MMR_ADDR(SH_RTC)` | as B |
| 3 | `sn_cpu_init` pass 2 | R2 per memory node | `sn_check_for_wars` (`setup.c:227`, called at `:708`) | as B |
| 4 | `sn_timer_init` | `clocksource_register_hz`: R1 read at clocksource selection and then by every timekeeping and vDSO read (generic code, inferred) | `sn_timer_init` (`kernel/sn2/timer.c`, `readq(RTC_COUNTER_ADDR)`); `ia64_fsys_mmio` set to the same address | `readq`, rating 450; `ia64_sn_udelay` polls R1 |
| 5 | idle, timer, IPI | as A rows 4 to 6 | `timer_interrupt.c:44`, `:52`, `:55`; `sn2_smp.c:380`, write `:397` | |
| 6 | ACPI root bus creation (not a loop over buses; with a PROM that lacks ACPI I/O the direct walk runs the same providers) | T1, C1 to C8 | `sn_pci_fixup_bus` -> `sn_acpi_bus_fixup` -> `sn_common_bus_fixup` (`kernel/io_common.c:275`, `:312`) | the base is `ioremap(REGION_OFFSET(bs_base), size)` (`pcibr_provider.c:136`, `tioca_provider.c:609`): the range must not be WB in the EFI memory map or the kernel maps it cached |
| 7 | first driver `mmiowb()` or port write; process migration | R7 | `__sn_mmiowb` (`iomv.c:73`), `sn_migrate` (`sn2_smp.c:112`) | as B |
| 8 | device interrupt | R6 only | `sn_ack_irq` (`irq.c:102`) | **no `end` hook: no T4 write after each interrupt and no UART self-IPI**; T4 only on retarget and PIC lost-interrupt checks (`irq.c:399`, `:420`) |
| 9 | global TLB flush | none on SHub 1 one node | `sn2_global_tlb_purge`, `local_node_uses_ptc_ga(1)` is 1 (`sn2_smp.c:68`) | as B |
| 10 | `subsys_initcall(tiocx_init)` | SAL `0x02000030`; R13 on a match | `tiocx_init` (`tiocx.c:489`, MMIO `:523`, `:524`) | as B |
| 11 | later | `sgi-agp` (C9 to C11); `mspec` zero-fill BTE (R15) on a user mapping; no `mmtimer`, no XPC | | |

## 5. The bridge rows (TIOCP, PIC) and the TIOCA rows

**T rows** extend [the storage contract](../../devices/tiocp/storage-contract.md) (rows B1 to B9 there). The register traffic is the same in A (both builds), B and C: `pcibr_reg.c` differs only in types (diffed against B; no register-relevant change), `pcibr_provider.c` in C adds the `ioremap`. The accessors are `pcireg_*`, which choose the PIC or TIOCP union member by bridge type.

| Row | Register | Access | Value needed | Notes |
|---|---|---|---|---|
| T1 | `+0x20` (control), once per bus | R8 then W8 (`__sn_setq_relaxed` / `__sn_clrq_relaxed`) | any; the write is the read OR or AND-NOT `0x20_0000` | storage contract B1 |
| T2 | TIOCP `+0x10000 + 8i` (internal ATE RAM), then `+0x50` (tflush) read | W8 then R8 | tflush reads 0 or the kernel panics | B7 |
| T3 | `+0x108` (int enable) and `+0x130 + 8s` (int addr), on retarget only: clear enable bit, rewrite the address, set the bit | R8/W8 (RMW) | plain storage | B8 |
| T4 | `+0x1c0 + 8s` (force pin) | W8 of 1 (TIOCP `cp_force_pin`; PIC uses `p_force_pin`, reached through the provider's `force_interrupt` in `pcibr_reg.c`; TIOCA has none) | must not leave the line asserted | A and B after every device interrupt; C on retarget and from the periodic lost-interrupt check `sn_check_intr`, not per interrupt |
| T5 | `+0x100` (int status) | R8 | bits 7:0 pending; read only for **PIC** buses, by the SHub 1 timer-tick check (not TIOCP, not SHub 2) | row 5 of A |
| T6 | `+0x240 + 8s` (write request buffer, the flush read) | R8 | any | B6 |

**C rows** (TIOCA, offsets from `tioca.h`, the same in A (both builds), B and C: `tioca_provider.c` and `tioca.h` differ in 7.308 against B only in integer types and zeroing, in C only in `ioremap`, `kmemdup`, the bitmap helpers and the error-interrupt affinity). Order is the order in `tioca_gart_init` (A `:179` to `:201`, B `:178` to `:200`); the line numbers differ by one. This repeats [the Prism page](../../platforms/sn2/prism.md#bring-up-order-established-as-the-code-order) with the access type each uses.

| Row | Register | Access | Written value | Reads must return |
|---|---|---|---|---|
| C1 | `ca_control1` `+0x08` | R8 then W8 | set bit 42 (`CA_AGPDMA_OP_ENB_COMBDELAY`) | the stored value |
| C2 | `ca_control2` `+0x10` | R8 then W8, three times | clear bits 33:32, set value 2 there, then clear bits 35:34 | the stored value |
| C3 | `ca_int_status_alias` `+0x58` | W8 | bit 4 | n/a |
| C4 | `ca_mult_error_alias` `+0x68` | W8 | bit 4 | n/a |
| C5 | `ca_int_mask` `+0x78` | R8 then W8 | clear bit 4 | the stored value |
| C6 | `ca_gart_aperature` `+0x28` | W8 | aperture word (`0x8020_0007` with 16 KiB pages, `0x8020_0005` with 4 KiB; Prism page) | n/a |
| C7 | `ca_gart_ptr_table` `+0x200` | W8 | GART base (coretalk address) with bit 0 set | n/a |
| C8 | GART table in memory | 1 MiB of zero, written by the CPU | | the table is read by the TIOCA |
| C9 | `ca_control1` bit 6 | R8 then W8 | set (fast write enable; `tioca_fastwrite_enable`, only if every VGA device on the bus advertises FW) | the stored value |
| C10 | `ca_control2` (`tioca_tlbflush`, on each AGP GART update) | R8/W8 sequence | the table is coherent, so only when the PROM's bus record has `ca_rev` 1 (`PV910244`): clear the memory parameter (bits 33:32), set bit 36 (`CA_GART_FLUSH_TLB`), set the parameter back to 2, then read `ca_control2` back | the stored value; the read must complete (the kernel waits for no bit) |
| C11 | `ca_agp_dma_addr_extn` `+0xe8` | R8 | (read by `tioca_dma_d48` for a 48-bit DMA mask) | compared with the node bits of the DMA address; a mismatch makes the mapping fail and the caller use the GART |

All TIOCA rows are plain storage to the kernel; no read value is tested except C11 (`tioca_dma_d48`, `tioca_provider.c:348` to `:355` in B) and the kernel's use of `ca_rev` and `ca_closest_nasid`, which come from the PROM's bus record, not from a register.

**TIOCE** (not on a Prism; the kernel binds a type 5 bus with it, `CE` part `0xce00`): `tioce_kern_init` reads PCI config `+0x19` of device 2 (raw config, not a SAL call), RMWs `ce_ure_page_map` (`+0xb070`) to 256 KiB pages, writes 0 to every `ce_ure_ate40` (4096 entries from `+0x30000`) and `ce_ure_ate3240` (2048 entries from `+0x38000`). Rev A parts also read `+0xc0`, `+0x28`, `+0x158` before and `+0xb050` after every MMR access: that wrapper is in 7.308, B and C; the 7.244 tree uses plain `__sn_*q_relaxed` and `writeq` for the same registers.

## 6. What else the kernels can reach

- **`tiocx_init`** (built in, row 10 of A and C): for each TIO NASID it calls the SAL `0x02000030` with operation 1 (the I/O board type from the L1), and only for brick types `0x5e` (`SA`), `0x2b` (`ATHENA`) or a board type `0x0800` (`DAYTONA`) does it touch the TIO: write `1 << 3` then 0 to `TIO_ICE_PMI_TX_CFG` with 2 ms waits, then read `TIO_ICE_FRZ_CFG`, clear bit 61 and write it back if it was set. The kernel's tables also name an `L1_BRICKTYPE_OPUS_TIO` (`0x66`), which is not in that list ([TIO page](../../devices/tio/README.md): the same three codes). If a Prism's TIO reports `0x66` or anything else, nothing is written; what the Prism PROM answers for its TIO is not known (see the end of this page). The credit read and the widget id read at small window 3 happen only on a write to the device's sysfs `cxdev_control`.
- **BTE** (`bte_copy`, R15): `bte_init_node` only computes pointers. Callers: XPC and XPNET (modules, A and B); `fetchop.ko` in A (`CONFIG_FETCHOP=m` in both SUSE configs; `drivers/char/fetchop.c`, rtgfx `:605` to `:620`), whose `mspec_init` BTE-zero-fills every range `efi_memmap_walk_uc` returns and **panics if the copy fails**; and `mspec` zero-fill on a user mapping in C (`drivers/char/mspec.c:123`). `efi_memmap_walk_uc` returns only ranges whose kernel attribute is exactly UC (v2.6.18 `walk`, `arch/ia64/kernel/efi.c`), and the PROM's conventional memory is attribute 9 (write-back and uncached bits, [EFI memory map](../firmware/snprom/efi-boot.md#efi-memory-map-on-a-lone-node)), so on this reading `fetchop.ko` finds nothing to zero (inferred; the SUSE `efi.c` and the Prism PROM's own map were not read for this). None of it runs at boot.
- **mmtimer** and **XP/XPC** (A and B, modules): `mmtimer_init` makes no register access; the first access is the first user timer. `xp_init` makes none; `xpc_init` reads `SH1_IPI_ACCESS` and the MD private-vector registers on SHub 1. Not in C.
- **Console**: `sn_console.c` uses SAL (`ia64_sn_console_*`); the UART interrupt (`SGI_UART_VECTOR`) is the SHub `SH_EVENT_OCCURRED` bit 20 (row R6). **SNSC** (`snsc.c`) and the PCI hotplug driver are SAL only.
- **`sn_hwperf`**, **`prominfo`**, **`sn_proc_fs`**: SAL only.
- **Error paths**: `hub_eint_handler` calls SAL `0x02000060` and, for an even NASID, reads and writes the II error registers (R16); on SHub 2 it runs the BTE handler. `bte_error_handler` is the only other reader of `IIO_ICMR`, `IIO_IMEM`, `IIO_IECLR`, `IIO_IBCR`.
- **No widget-id read at boot in A, B or C.** The widget identities of the TIO's windows come from SAL `0x55` into `hubdev_info.hdi_xwidget_info`; the only load of a widget id register is in `tiocx_reload` (above).

## 7. Mainline v2.6.5 (not a Prism kernel)

Mainline `v2.6.5` has no TIO, TIOCA or TIOCP code (`TIO_` matches only `CLOCK_RATIO_` names) and builds the I/O graph itself. For completeness, its direct accesses on an SHub 1 machine include: `sn_setup` takes the master node's junk-bus UART address `SH_JUNK_BUS_UART0` for its own serial console (the 8250 driver then drives the UART directly; not enumerated) and `sn_check_for_wars` reads `SH_SHUB_ID` (the same R2) (`arch/ia64/sn/kernel/setup.c:192`, `:214`); `sn_cpu_init` stores the LED, PIO write status (`SH_PIO_WRITE_STATUS_0/1`, slice under 2 uses `_0`), `SH_MEMORY_WRITE_STATUS_0/1` and CAM addresses (`:438`, `:480` to `:487`); `early_probe_for_widget` reads `IIO_LLP_CSR` and, if the link is up, the widget id at small window 0 (`io/sn2/ml_iograph.c:240` to `:266`); `hub_set_piomode` reads `IIO_OUTWIDGET_ACCESS` (writing 0, then restoring it) and `IIO_WCR` (`io/io.c:640` to `:668`); `io_xswitch_widget_init` reads each widget's id with `XWIDGET_ID_READ` (`ml_iograph.c:416`); `io_init_node` reads the base widget's id and, for a Bridge, its `control` register (`:571` to `:588`); `sn_irq` reads `SH_EVENT_OCCURRED` of the node's global window (`kernel/irq.c:81`); R5 and R8 use the same registers with older names (`SH_IPI_INT`, `SH_PTC_0/1`, `kernel/sn2/sn2_smp.c:123` to `:227`) and `bte.c` writes the BTE registers on every copy. The Bridge and PIC attach code (`io/sn2/pcibr`, `io/sn2/pic.c`) reads and writes the Bridge registers directly in a long, unenumerated sequence. It cannot see a TIO bus and is not what the Prism's PROM expects, so it is not enumerated.

## 8. Differences between the kernels, in one place

| Point | A (7.244) | A (7.308 rtgfx) | B (v2.6.18) | C (ISO) |
|---|---|---|---|---|
| First RTC read | time interpolator registration | same | top of `sn_setup`, every printk timestamp | same as B, then clocksource selection |
| `udelay` reads R1 | no | no | yes | yes |
| R7 address form | local | local | global of own node | global of own node |
| R7 read on task migration | no | no | yes | yes |
| Local-node TLB purge on SHub 1 | `ptc.ga` instruction | **registers R8** | `ptc.ga` | `ptc.ga` |
| After each device interrupt | T4 force write, UART self-IPI check | same | same | none |
| TIOCP/TIOCA base | PROM base, region bits OR-ed | same | same | `ioremap` |
| TIOCA register traffic | C1 to C8, C11 | plus AGP driver C9, C10 | plus AGP driver | plus AGP driver |
| mmtimer, XPC | modules | modules | modules | absent |
| BTE caller | XPC, XPNET, `fetchop` | same | XPC, XPNET | `mspec` zero-fill |
| I/O discovery | direct SAL walk | same | same | ACPI path |

## 9. Implementer checklist

For a Prism (SHub 1, TIO with TIOCA and TIOCP) model, in the order a boot meets them. Software expectation throughout.

1. **R1.** One 55-bit counter per SHub, advancing at the `SAL_FREQ_BASE` type 2 rate, reading the same on every CPU of the node. Needed from the first line of `sn_setup`.
2. **R2.** Make `SH1_SHUB_ID` bits 31:28 at least 3. Otherwise the kernel turns on the SHub 1.1 workarounds (R4 on every tick, the IPI lock).
3. **R7.** Make `SH1_PIO_WRITE_STATUS_0` and `_1` read `0x3f00_0000_0000_0000` when idle (count field all ones: `__sn_mmiowb` spins with no timeout until the masked field equals the mask on SHub 1, or 0 on SHub 2), deadlock bit clear, and return to that after every PTC pair and any posted write. A zero-valued storage register hangs the first `mmiowb`. Provide the alias at `+8` (writes of 7 clear status bits). SHub 2: count 0.
4. **R3.** Accept 16-bit writes at `0x7_fed0_0000 + slice << 16`.
5. **R5.** `SH_IPI_INT` at `0x1_1000_0380` of the target node: deliver vector `bits 59:52` with delivery mode `bits 2:0` to the CPU whose id is in `bits 19:4`; `SEND` is bit 63; the first user is the AP wakeup.
6. **R6.** `SH_EVENT_OCCURRED` reads 0 unless an event is pending; the alias at `+8` clears the written bits. The L1 UART interrupt is bit 20; do not leave it set (B and A loop on it).
7. **R8 (rtgfx 7.308 only, and any SHub 2 model).** `SH1_PTC_0` and `SH1_PTC_1` of the CPU's own node, back to back: purge the range from every CPU's TLB on that node, then idle R7. For the other kernels on SHub 1 the node's own purge is the `ptc.ga` instruction.
8. **T1.** The bridge `+0x20` read-modify-write must read back what was stored; bit 21 is set with 16 KiB pages.
9. **C1 to C8.** Plain storage for the TIOCA offsets in section 5; `+0xe8` read by the 48-bit DMA path.
10. **R9 and T6.** Only when the PROM supplies a device flush list (`GET_PROM_FEATURE_SET` set 0 bit 1): the TIO node-id register at TIO `0x9006_0e80` with revision bits 31:28 and a readable `+0x240 + 8s` per slot; revision 1 skips the read.
11. **TIO ioboard answer.** Make the L1 or SAL operation `0x02000030` op 1 report a board type that is not `0x5e`, `0x2b` or `0x0800` for the Prism's TIO, so `tiocx_init` writes nothing. If it matches, `TIO_ICE_PMI_TX_CFG` (`0xb000_b100`) must accept 8-byte writes and `TIO_ICE_FRZ_CFG` (`0xb000_8100`) must read back what was stored.
12. **C only.** The TIOCA and TIOCP bus bases must not appear in the EFI memory map as write-back; the kernel maps them with `ioremap`.
13. **Not needed on a boot to a login:** R14, R15 (unless `fetchop.ko` is loaded and the EFI map has UC-only ranges), R16, R13 (see 11), the PIC rows (R12, T5) if no PIC bus is present.

## Still unknown, and what would settle it

- **The I/O board answer for a Prism's TIO** (`SN_SAL_SYSCTL_OP`, operation 1) and so whether `tiocx_init` writes `TIO_ICE_*`. Route: the PROM's handler for that call (the sysctl board reader, chips `platforms/sn2/altix-350-base-io.md` covers a 350) or a Prism boot log with the kernel's "Found TIO" line.
- **Whether any Prism has a PIC bus** (R12, T5). Route: a Prism `/proc/sgi_sn` or klconfig capture (chips pages say the rackmount is inferred, the deskside unknown).
- **Reset values and bit meaning** of every register above: this page gives what the kernel needs, not what the silicon holds. Route: a published SHub 1 or TIO register specification, or an owner-approved hardware read.
- **The write-one-to-clear semantics of the alias registers** (R6, R7) beyond the kernel's use. Route: the same.
- **Whether the SHub 1 PTC pair needs a particular completion order against R7**, and what a purge of an unmapped address costs. Route: the same.
- **Generic code the SUSE kernels were not read for** (`kernel/timer.c`, `arch/ia64/kernel/time.c`, `drivers/serial/sn_console.c`): the first-RTC-read claim for A is taken from v2.6.18. Route: extract those files from the same source package.
- **Whether the Prism PROM's EFI map has an uncached-only range** (what `fetchop.ko` would zero with the BTE, A only). Route: the Prism PROM's map in `platforms/sn2/prism.md`-style capture, or the EFI `GetMemoryMap` of a boot log.
- **The ISO kernel's configuration** (whether `mspec`, `SGI_TIOCX`, the vDSO RTC read are built): no config shipped. Route: the T2 build scripts or the author's release asset.
- **RHEL 5's own kernel** (B is mainline). Route: the RHEL 5 `kernel-2.6.18-*.src.rpm`, if it can be held.
