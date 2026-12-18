# MC memory controller (Indigo R4000, Indy, Indigo2)

Mode: **spec-backed**. The memory and bus controller gate array of the R4000 SGI workstations. It joins the R4000 SysAD bus, the
main-memory SIMMs, the GIO bus (and, on machines that have one, EISA), and holds the CPU control, watchdog, refresh, arbitration,
error-reporting, semaphore and graphics-DMA registers. Registers: [registers.md](registers.md). The machine this page is written for
is the Indigo R4000 board ([address map](../../platforms/ip20/address-map.md), [PROM reading](../../platforms/ip20/prom-software.md));
the Indy and Indigo2 carry the same chip, so differences are stated per item.

Also searched as: MC, memory controller, SGI MC chip, IP20 MC, Indy MC, `SYSID`, `CPUCTRL0`, `MEMCFG0`, `MEMCFG1`, `GIO64_ARB`, VDMA, virtual DMA engine, `gio_err_stat`, `cpu_err_stat`.

## Short answers (Indigo, Indy and Indigo2)

- **Interrupt enable (`cpuctrl0` bit 13, `int_en`, Indigo R4000 board).** It gates every interrupt the MC writes to the processor. INT2 collects the
  device interrupts and sends six level signals to the MC, and the MC turns each into an interrupt write on the processor bus; with the bit
  clear none of the six reaches the CPU ("or the R4000 will never get an interrupt", specification section 5). The R4000's own count/compare
  interrupt is internal and is not gated. Both PROM start-up values (`0x3c002010`, `0x3c042010`) include the bit, and `mlreset` changes only the
  parity and command-parity bits, so the kernel leaves it set. **Established** for what the specification says; **software expectation** for the kernel. No kernel source in the public IRIX tree clears the bit (the IP20, IP22, IP26 and IP28 start-up code only ORs in or masks out parity bits), but one stand-alone memory diagnostic (`ide`, the timing test mode of its memory test) stores the register with bit 13 cleared. The Indigo graphics drivers' DMA self-test routines read
  and clear MC and INT2 status; their source is not held. **Conflict, unresolved:** the IRIX 5.3 Entry-board (LG1) kernel driver's board self-test (`lg1.a`, `light_init.o`) clears bit 13 of `cpuctrl0` at raised priority, starts a memory-fill DMA with the DMA interrupt enabled, and then tests the processor's Cause register for INT2's local-0 line; a set Cause bit marks the board as production hardware, a clear one prints "Prototype HP2 hardware" (software expectation, read in full in the newport repository's `platforms/lg1/prototype-hp2-warning.md`; no other held object was found to clear the bit). If production boards pass, the bit does not gate all six lines on that path; that they pass is **inferred**, because the code treats a pass as the normal outcome, and no console capture of an LG1 Indigo booting 5.3 is held. Settled by such a capture without the warning, or by reading the register on an Indigo after the graphics start-up. INT2's own status registers
  keep showing a masked source because they hold the raw level; only the output line to the MC is masked ([INT2](../int2/README.md#status-and-mask-behaviour), **inferred**).
- **Empty GIO slot and the graphics window.** With `abort_en` (`cpuctrl1` bit 4) set, a GIO cycle that gets no answer ends with `time` set in `gio_err_stat` and the
  address in `gio_err_addr`; with it clear the bus hangs. The specification has no exception for the graphics window, and no source says a graphics-window read
  latches nothing. IRIX's bus-error handler treats `time` or `prom` as fatal (a signal for a user process, a panic in the kernel) unless the access was marked as a
  probe, and a probe returns without reading these registers. **Software expectation** for the register behaviour and the handler; the graphics-window exemption is **unknown**
  (it would be settled by a read of an empty graphics window on a board with `abort_en` set).
- **Which Indy or Indigo2 `SYSID`?** `0x13` for the Indy and the R4x00 Indigo2 alike (revision nibble 3 from logs; bit 4 EISA-present set is **inferred**, no log prints the register), `0x15` for the R8000 Indigo2; the
  two boards are told apart by the HPC3 system-ID register, not by `SYSID`. `0x10` (revision 0) has no source for any of them and the IP22 PROM refuses revision 0.
  See [SYSID on the Indy and Indigo2](#sysid-on-the-indy-and-indigo2).
- **Byte order and the wrong-endian view.** A register access at the other endian view's address sets `addr` (bit 10) of `cpu_err_stat` and records the address; the access
  is not performed. Whether it also raises a bus-error exception, what data a faulting read returns, whether a write through the little-endian address from a
  big-endian CPU is accepted, whether `wr_st` reloads `little` from the EEROM and whether the byte-order EEROM bits apply to R4600 and R5000 modules are covered, with
  grades, in [reset and byte order on the Indy and Indigo2](../../platforms/ip22/reset-byte-order.md#short-answers). IRIX's own PROM flip routine writes the EEROM and then sets `wr_st` "so
  the new EEROM bits take effect", the same intent the page records (**software expectation**; the hardware reload is **unknown** until a run on a little-endian EEROM).
  Memory is doubleword-invariant, not word-invariant (byte address xor 7, halfword xor 6, word xor 4; section 7.2 there, **established** at specification level, never observed).
- **What prints "VDMA error", and what is no error.** The kernel's wait routine polls `dma_run` (`0x204c`) until the running bit (6) clears, then needs the `complete`
  bit (3) set. If complete is clear it asks the fault routine to repair; it prints the line with the MC revision and the `dma_run` value when the memory address register reads zero or when the repair cannot be done
  (any of cause bits 1, 2, 4, 5), and it prints again if a repaired transfer stops at the same address. **Software expectation.** Cause bits (header names): 0 page fault (repairable: the handler sets the valid bit
  of a resident page), 1 micro-TLB miss, 2 write to a read-only page, 3 complete (last transfer finished), 4 invalid memory address, 5 invalid page-table-entry address, 6 running (`dma_run` only). `complete` set means
  no error even if an error bit is also set. The GR2 path also polls the board's own status register (base plus `0x6a040`, bit 1), which is separate from these MC bits ([graphics DMA page](../../platforms/ip20/graphics-dma.md)).

Sources, in the repository's evidence order:

1. The public IRIX source tree: the MC header, the Indigo R4000 PROM start-up and memory-configuration code, the Indigo kernel's
   `mlreset`, bank and error code, and the virtual-DMA driver (paths in each section). `software expectation` for what they define.
2. Shipped binaries, which confirm the source against what ran: the Indigo PROM 4.0.5D (listing addresses below) and the IRIX 6.5
   Indigo kernel object (`mlreset`).
3. Public Linux and NetBSD MC headers: used only to confirm.
4. The MC chip specification (R4000 project, revision 1.15; its own change log ends April 1992). Held in the document cache. It
   documents revisions A and B, mentions the Indigo in several register notes, and lists the graphics DMA registers by name and offset
   without describing them (its graphics-DMA section points at a separate programmer's guide that is not held; the
   [graphics DMA engine](#graphics-dma-engine) section gives the pages that cover it).
5. Notes from other projects (an emulator's MC model) are cited only where they agree or disagree.

## Revision on the Indigo R4000

**Unknown which one.** What is known:

- The specification gives `SYSID` revision A as 0 and revision B as 1, and lists the revision B fixes (section 7, page 56). `established`.
- The Indigo kernel treats revision 0 as a special case (no virtual-address translation in the DMA engine; every MC register store
  needs a workaround; older cache-flush path) and warns when the revision is below 3 and large-DRAM SIMMs are installed that it "may
  require the revision C" part. So A is 0, B is 1, and C is at least 3. `software expectation` for the code, `inferred` that C reads exactly 3.
  An emulator's MC model returns 3 and calls it revision C (a note, not evidence).
- Boards in the field carried A, B and C parts. A Usenet report of a 030-8096-004 Rev E board says it "had Rev. C memory controllers"
  and would not boot with 384 MiB under PROM 4.0.5D but would under PROM 4.0.5G
  (`3DF1F502.D82C6820@machtnix.net` for the board, the PROM and the failure, `3EF3585F.DBE9C4C1@machtnix.net` for the fix by a PROM swap and "both had Rev. C memory-controllers"), which is the over-256-MiB defect described in the PROM
  section below. `inferred`: the chip marking is the poster's, not a register read.
- The Indigo PROM 4.0.5D never reads `SYSID`. Software that does: the kernel's `mlreset` (`mc_rev_level = SYSID & 0xf`,
  confirmed in the IRIX 6.5 Indigo kernel object).
- The Indy and Indigo2 kernels refer to revision levels of 5 and above (a later chip with a 16 MiB memory unit). Not an Indigo part.

For an emulator: model revision C (`SYSID` low nibble 3, bit 4 clear because the Indigo has no EISA) and keep revision A's write-flush behaviour out. `inferred`.

## SYSID on the Indy and Indigo2

Layout (specification section 5.4, page 29; IRIX `sys/mc.h`): bits 3:0 chip revision, bit 4 EISA bus present (the board's `eisa_present_n` pin), the rest reserved. `established`.

| Machine | Revision nibble | Bit 4 | Where it comes from |
|---|---|---|---|
| Indigo R4000 (IP20) | 1 on the one log held | 0 per the specification's pin; unread | OpenBSD `imc0: revision 1` on an R4000 Indigo (Miod's port story, part 6). Revisions A to C exist on the board (above). |
| Indy (IP24) | 3 | set, `inferred` (see below) | Linux `MC: SGI memory controller Revision 3` in three Indy logs (two print `system type : SGI Indy`), OpenBSD `imc0: revision 3` on an R5000 Indy. |
| Indigo2 R4x00 (IP22) | 3 | set, `inferred` | Linux log of an R4400 Indigo2 (message `200605091516.24427.djd20@kent.ac.uk`): revision 3, then `EISA: Probing bus`. Linux calls `ip22_eisa_init` only on the Indigo2 board and that function returns early when bit 4 is clear (`arch/mips/sgi-ip22/ip22-eisa.c`, `ip22-int.c`, v5.3). |
| Indigo2 R8000 and R10000 (IP26, IP28) | 5 | R8000: set, `inferred`; R10000: not seen | OpenBSD `imc0: revision 5` on both; Linux 2.4.22 IP28 log `Revision 5`. OpenBSD's `imc.c` attaches `eisa0` on an Indigo2-type board only when the bit is set, and the R8000 log prints `eisa0 at imc0 irq 27` (the R10000 log is cut off before that point). |

So on the evidence held, `SYSID` reads `0x13` on both the Indy and the Indigo2 R4x00 (`0x15` on the R8000 Indigo2), and the low nibble is the same chip revision. Revision 0 is not a
possible Indigo2 value: the IP22 5.3 Rev E PROM stops with "Rev A MC detected. Need rev B or greater" when the nibble is 0 (`0xbfc02378` to
`0xbfc02388`, message at ROM offset `0x52c84`; the IP24 5.3 Rev B10 image has neither the test nor the message), and the IRIX source says a rev A MC is
unsupported on IP22 (the IP22 kernel board code). `software expectation`. A `0x10` value (revision 0 with the EISA bit) therefore has no source; the Indigo2 notes that
give it name none.

The two boards are told apart by the HPC3 system-ID register (`setup_ip22_flags`, the IP22 kernel board code), not by `SYSID`.

Revision meanings: 0 is A and 1 is B (specification, `established`). C reads 3: the kernel's "may require the revision C" warning fires below 3 and the logs show
3 on 1990s Indy and Indigo2 boards, `inferred`. D reads 5: `sys/mc.h` calls the chip on IP26 and IP28 "rev D" (`MEMACC_BIGALIAS`, the 512 MB alias; the
segment-1 comment), the PROM and kernel switch to 16 MiB memory units at 5 and above, and both R8000 and R10000 logs show 5, `inferred` for the name, `software expectation`
for the code. Revisions 2 and 4: `unknown`, no source names them and no log shows them.

What reads the register (static scan for loads of `0xbfa0001c`, so a read through another base register would be missed; IRIX 6.5 base set `IP22boot`
`kernel.o` sha256 `633902b9…`, `vino.o` `f7b71675…`; PROMs listed in [prom-images.md](../../references/prom-images.md)):

- IP22 5.3 Rev E: `0xbfc01a08` to `0xbfc01a20` keeps `SYSID & 0xf` and selects the 4 MiB or 16 MiB memory unit at 5; `0xbfc0b1f0` to `0xbfc0b200` stores `& 0xf` in the library's revision variable; `0xbfc02378` is the rev A stop above. IP24 5.3 Rev B10: `0xbfc01b08` to `0xbfc01b20` and `0xbfc0ab60`. No PROM code tests bit 4. `software expectation`.
- Kernel `mlreset` (`kernel.o` `.text+0x40ac` to `+0x40c0`): `& 0xf` into `mc_rev_level`. Later code warns for 16 Mbit SIMMs below 3 and uses 16 MiB memory units at 5 and above (the IP22 kernel board code). `software expectation`.
- `vino_init` (`vino.o` `.text+0x330` to `+0x360`): returns if `is_fullhouse()`, then reads `SYSID`, ANDs with `0x10` and returns without probing when the result is zero. `software expectation` as code. Since VINO attaches on Indys, bit 4 must read 1 there (`inferred`, from the driver working, not from a register read). NetBSD's `imc.c` reads the bit only on the Indigo2 board and forces it to 0 elsewhere, which fits a bit that is set but meaningless on the Indy.

Open: a direct `SYSID` read on an Indy and an Indigo2 would settle bit 4 (a read-only register; physical test needs the usual proposal), see [Open](#open).

## CPUCTRL0 byte-order and reset bits

Also searched as: CPUCTRL0 `WR_ST`, `WRST`, `LITTLE`, bit 16, bit 18, Indy and Indigo2 warm reset, EEROM re-read, little-endian after restart. Short answers: `LITTLE` is bit 18 and the Linux header's bit 17 is wrong (below); `WR_ST` is not a full cold reset: it starts an R4000 reset sequence without resetting other chips and most of the MC, and refresh keeps running (established, specification section 5.1). That the sequence re-reads the EEROM, including word 0, is **inferred**. Whether `LITTLE` is reloaded and what happens to MEMCFG are **unknown**: the specification names only "most of" the MC, and the stock PROM does not depend on either. What would settle both: on an Indy or Indigo2 with a little-endian EEROM, read CPUCTRL0 bit 18 and MEMCFG after a `WR_ST` that follows an endian flip. The reading that fits the evidence is in [the reset-bit table](../../platforms/ip22/reset-byte-order.md#the-mc-reset-bits); memory is doubleword-invariant ([section 7.2 of the same page](../../platforms/ip22/reset-byte-order.md#72-is-memory-doubleword-invariant-or-word-invariant), established at specification level only).

Bit 10 is the graphics reset (low holds the board in reset). The shipped Indy PROM and Express driver pulse it; the sequences are on [the graphics reset and retrace latch page](../../platforms/ip22/graphics-reset-and-retrace-latch.md#the-mc-graphics-reset-cpuctrl0-bit-10).

Bit 16 `wr_st` (warm restart, starts an R4000 reset sequence), bit 17 reserved, bit 18 `little` (MC little-endian mode), bit 19 `wrst` (R4000 warm reset that does not re-read the EEROM). `software expectation`; the Linux header is wrong. Cross-checks:

- Specification section 5.1, page 27, states all four. IRIX `sys/mc.h` has `CPUCTRL0_WR_ST` `0x10000`, `CPUCTRL0_LITTLE` `0x40000`, `CPUCTRL0_WRST` `0x80000`; NetBSD `imcreg.h` agrees. Linux v5.3 `mc.h` puts `LENDIAN` at `0x20000` (bit 17) and a memory-destroying warm reset at `0x40000` (bit 18).
- The PROM source's start-up value for CPUCTRL0 is `0x3c002010` in a big-endian build and `0x3c042010` in a little-endian one (the IP22 PROM source (start-up code)), which differ by `0x40000`. The flip routine's final store is `0x00010000` (bit 16), at `0xbfc01f18` to `0xbfc01f20` in IP22 5.3 Rev E and `0xbfc0a828` to `0xbfc0a830` in IP24 5.3 Rev B10.
- The kernel never sets or tests `little`: its CPUCTRL0 stores are read-modify-writes of the parity and refresh bits (`mlreset`), and an IRIX diagnostic clears `CPUCTRL0_LITTLE` to select big-endian (the standalone diagnostic source (graphics DMA utilities)).

Does `wr_st` reload `little` from the EEROM? **Unknown, not established.** The specification says only that `little` "is automatically set by the boot time initialization EEROM" and that `wr_st` starts "a R4000 reset sequence without resetting any of the other chips and most of MC". Two readings, both `inferred`:

- Reload. The MC's three leading EEROM bits sit in the same serial stream the R4000 reads, so a restart that re-reads the EEROM for the CPU also clocks those three bits past the MC. The stock flip toggles the MC's bit and the CPU's bit together (word 0, mask `0x8400`) so that the two agree after the restart, and after a flip toward little-endian the little-endian PROM build runs on a little-endian CPU and writes CPUCTRL0 at the little-endian address, which lands as intended only if the MC already decodes little-endian (or a wrong-view write lands anyway, which is unknown).
- Keep. The text ties the reload of the MC's bits to the MC's own reset sequence (step 2 of section 2.9), which `wr_st` is said not to run, and nothing held shows a restart changing the register.

Neither the stock PROM nor the kernel depends on the answer: the PROM's store clears `little` either way and a whole-register write follows every restart. Discriminating observation: read CPUCTRL0 bit 18 (or try a little-endian-view access) after a `wr_st` that follows a flip toward little-endian, on a board with a little-endian EEROM. No such capture is held.

## Access model

- Every register answers at two word addresses four bytes apart. A big-endian CPU uses the higher; a little-endian CPU the lower
  (the chip is wired to SysAD bits 31:0). Using the wrong one sets the address-error bit of `cpu_err_stat` (the specification calls it a memory bus error). `established` (specification section 5, `cpu_err_stat` bit 10) for the status bit; whether the CPU also takes a bus-error exception, or an interrupt as for a write to an unmapped address, is `unknown` (the short answer on byte order says the same). The offsets in [registers.md](registers.md) are the
  big-endian view. The Indigo PROM's byte-order flip routine uses the lower view.
- MC registers sit in the first two 4 KiB pages of the window; the semaphores are 16 further pages (below) so that user processes can
  map one each; the RPSS counter has its own page; the DMA registers have a page.
- **Stores are followed by a read of `cpuctrl0` in the PROM** (`0xbfc01048`, `0xbfc00cfc` and about two dozen other sites): a dummy
  read to flush the write path. The kernel's equivalent for a first-revision chip is `writemcreg`, which runs uncached and does a
  dummy read of the PROM before each MC store "to flush the MUX FIFO". Only revision 0 needs it. `software expectation`.
- A qtest can check: the two-address aliasing, that the wrong-endian address sets `cpu_err_stat.addr`, and that reads of a reserved
  offset in the window raise a bus error (the last is `unknown`: the specification says unused addresses in the physical map bus-error
  but does not say the same of unused MC offsets).

## What the Indigo PROM writes to the MC (4.0.5D)

From the image `070-8116-004` (4.0.5D Rev A, 19 Aug 1992); sha256 `e6e1f1ed…` as in [prom-images.md](../../references/prom-images.md).
Addresses are PROM addresses; every value is read from the listing. The values match the later PROM's public source
(the IP20 PROM source: start-up code and memory-configuration code), which is organised differently in places. Details of the little-endian flip are on the [PROM page](../../platforms/ip20/prom-software.md#the-flip-routine-and-what-runs-little-endian-software expectation-unless-marked).

| Address | Access | What |
|---|---|---|
| `0xbfc00424`, `0xbfc0042c` | `cpu_err_stat` ← 0, `gio_err_stat` ← 0 | Clears leftover error bits; the read of `cpuctrl0` at `0xbfc00438` flushes. |
| `0xbfc0048c` | `cpuctrl0` ← `0x3c002014 \| (hwm << 20)` | Whole-register store. Bits: refresh enable, refresh burst field 4 (eight lines), interrupt enable, `r4k_chk_par_n`, `back2`, bus-rate field 3. Parity reporting, watchdog, `grr` (graphics held in reset), `little` and warm-reset bits all clear. `hwm` is 6, 8, 12 or 20 for a 16-, 32-, 64- or 128-byte cache line, taken from CP0 Config (secondary cache absent: 16 bytes). |
| `0xbfc004a8` | `cpuctrl1` ← `0x1016` | `mc_hwm` 6, `abort_en`, `hpc_fx` set, `hpc_little` clear. The only store to this register in the image. |
| `0xbfc004c8` | `cpu_memacc` ← `0x11453433` | Write/read column 3/3, row 4, precharge 3, refresh timings 5/4/1, `cas_half`. |
| `0xbfc004dc` | `gio_memacc` ← `0x34332` | Write column 2, read column 3, row 3, precharge 4, `cas_half`, `addr_half`. |
| `0xbfc004e8`–`0xbfc00500` | `rpss_ctr` read (`+0x1004`; the refresh counter is `ref_ctr` at `+0x4c`, which the PROM never reads) | Waits for 625 counter ticks (62.5 µs at the reset 100 ns tick) so the SIMMs see at least eight refresh lines before use. The image never writes `rpss_divider` or `ctrld`: it relies on their reset values. `inferred` (reset `0x0104` and `0x0c30`, specification). |
| `0xbfc028b0`–`0xbfc02934` (pon_mc) | `cpuctrl0` bit 4 cleared; `cpu_memacc` walking-one test | Clears refresh enable, writes 1 << 27 down to 1 into `cpu_memacc` reading each back, restores the old value and `cpuctrl0`, then repeats on an HPC1 register. Failure spins at `0xbfc02938`. Bits 28 and up of `cpu_memacc` are not tested. |
| `0xbfc00a0c`, `0xbfc00a10` | `memcfg0`, `memcfg1` ← 0 | Invalidates all four banks. |
| `0xbfc01000` helper | one 16-bit half of `memcfg0/1` | Bank 0 is the high half of `memcfg0`, bank 1 its low half, bank 2 the high half of `memcfg1`, bank 3 its low half. Followed by the `cpuctrl0` read. |
| `0xbfc00a1c`–`0xbfc00ac8`, `0xbfc00d1c`, `0xbfc00f1c`, `0xbfc00f64` | bank probe | See "Memory sizing". |
| `0xbfc00544`–`0xbfc005b4` | `cpuctrl0` low nibble ← 2 | After sizing, drops the refresh burst to four lines unless some valid bank has size code 0 or 1 (256Kx36 or 512Kx36 SIMMs, which need eight). |
| `0xbfc00b28`–`0xbfc00bb8` | DMA block | Memory clear by DMA fill, below. |
| `0xbfc03674`, `0xbfc0f5ec` | `cpuctrl0` bit 10 clear, delay (`0xbfc0a9cc`, argument 5), set | Pulses the graphics reset. |
| `0xbfc07950` | `lb_time` ← `0x34f` (`0xbfc0796c`), `cpu_time` ← `0x2b` (`0xbfc0797c`); then `cpuctrl0` parity bits | Board revision (`0x1fbd0000`, `0xbfc07c38`, bits `0x7000` inverted) 2 or more: clear `r4k_chk_par_n`, set `gpr`, `mpr`, `cpr`, `cmd_par` (`0x10e0`). Below 2: the reverse. Same rule as the kernel's `mlreset`. |
| `0xbfc07ec4` | `cpuctrl0` ← `0x200` | `sin`: reset the whole machine; spins afterwards. |
| `0xbfc01320`, `0xbfc01340` | `eerom` bit-bang, `cpuctrl0` ← `0x10000` | Byte-order flip: rewrites EEPROM word 0, then sets `wr_st`. Through the lower (little-endian) addresses. |
| `0xbfc01960`, `0xbfc01b94`, `0xbfc038c4`, `0xbfc06c88` | error status ← 0 | Clear both status registers; reads of status and address at `0xbfc021e4`–`0xbfc0228c` and `0xbfc06c08`–`0xbfc06c74` feed the PROM's fault report (CpuErrorAddr, GioErrorAddr and so on). |

The PROM **never** reads or writes: `sysid`, `dogc`, `rpss_divider`, `ctrld`, `ref_ctr`, `gio64_arb`, `sys_semaphore`,
`lock_memory`, `eisa_lock`, `semaphore`, `dma_gio_mask`, `dma_gio_sub`, `dma_tlb_*`, `dma_stdma`. This is the set of constant-address
accesses found by scanning every `lui` plus offset pair; an access through a computed base would be missed. `inferred` (a scan, not a proof).

Reset values the PROM depends on before it writes them (all `inferred`, from the PROM address): `rpss_divider` (`0xbfc004e8`),
`ctrld` and `cpuctrl0` refresh enable (the refresh wait above), `gio64_arb` (all HPC and graphics accesses before the kernel writes it;
including the HPC width bit loaded from the EEPROM), and `cpuctrl0` bit 18, loaded from the EEPROM (the PROM's byte-order test
reads CP0, not the MC).

### Memory sizing and the bank registers (`software expectation`)

Sources: the IP20 PROM source (memory configuration) in the public tree and the 4.0.5D listing at `0xbfc00a00`–`0xbfc01110`. The listing and
the source follow the same idea (probe with one bank at a time, grow a trial size by four, then test for two sub-banks); the listing
does it in two stages at `0xa8000000` and `0xac000000` and is the authority for 4.0.5D. Kernel readers of the same
fields: `get_mem_conf`, `bank_addrlo`, `banksz`, `szmem` in the Indigo kernel (the IP20 kernel board code).

- A bank word is 16 bits: base (4 MiB units), size code, valid, two-subbank. Bank size in bytes = `((word & 0x1f00) + 0x100) << 14`
  (4 MiB × (code + 1)); `szmem` sums the four. Valid only if the valid bit is set; a zero word is "no memory".
- **Probe.** For each bank in turn: set that bank's word to `0x3f20` (valid, size code 31 = 128 MiB, base `0x20` = `0x08000000`), all
  other banks cleared. Write four different patterns (`0x11111111` shifted left one bit each) at `0xa8000000`+0, 4, 8, 12, zero at +16 to +28,
  read the four back: each of the four SIMMs supplies one word of a 16-byte line, so a mismatch names a missing or bad SIMM.
  Then clear the first four words, write the four patterns at `0x08000000` plus 4 MiB, then plus 16 MiB, and after each read the first four
  words back: the address wrapped only if all four words read back nonzero (not any one; `0xbfc00e5c`), and the wrap distance (4 MiB, 16 MiB, or none within 64 MiB) is the size of one
  sub-bank. Finally set the two-sub-bank bit (`0x7f20`) and probe `0x0c000000` (64 MiB up) the way the first test did: if all four
  SIMMs answer there, there is a second sub-bank and the bank is twice the distance; otherwise it is the distance.
- The size word is stored as `((units − 1) << 8)`, two-subbank bit (`0x4000`) for 2, 8 and 32 units (8, 32, 128 MiB banks).
  Placement: banks are sorted largest first; the first base is unit 32 (`0x08000000`), each base advances by the bank size, and
  when it reaches unit `0x60` (`0x18000000`) it jumps to unit `0x80` (`0x20000000`). A bank needs a base that is a multiple of its size.
  So the MC's two memory windows are `0x08000000`–`0x17ffffff` and `0x20000000`–`0x2fffffff`; the header says the board holds at most 384 MiB, so the
  second window is at most 128 MiB on the Indigo. The specification also maps the first 512 KiB of memory a second time at physical zero (section 4, page 22, **established**; what that alias shows when no bank covers `0x08000000` is **unknown**, settled by a read at physical zero on a board with that bank empty).
- **The two Indigo PROMs differ here (`software expectation` for both: 4.0.5D and 4.0.5G disassembled in the graphics DMA review below; the 4.0.5G differences are also in the [PROM comparison](../../platforms/ip20/prom-software.md#405g-differences)).**
  After sizing, the PROM clears memory with the MC's DMA engine in fill mode: `dma_ctl` ← 0 (no translation), `dma_cause` ← 0,
  `dma_memadr` ← `0x08000000`, `dma_mode` ← `0x5a` (long burst, incrementing, fill, graphics-to-host), `dma_count` ← `0x10000`, `dma_stride` ←
  `0x10000` (zoom 1, stride 0), `dma_size` ← `(total << 1) | 0x8000` (lines of 32 KiB, `total / 32 KiB` of them), `dma_gio_adrs` ← 0
  (the fill constant; this starts the DMA), poll `dma_run` bit 6, then `dma_cause` ← 0 (`0xbfc00b28`–`0xbfc00bb8`). **4.0.5D does this in one run
  from `0x08000000` for the whole total**, so a total above 256 MiB runs the fill across the hole at `0x18000000` into I/O space. 4.0.5G
  (and the later source) clamp the first run to 256 MiB and start a second at `0x20000000` (`software expectation`: the 4.0.5G image does this at `0xbfc00b70` to `0xbfc00c28`, with the same register sequence otherwise, the second run's size being the remainder in 32 KiB lines). The Usenet failure with 384 MiB reports
  `GioErrorAddr: 18000000` exactly and `EPC: BFC02F60`. That exception address lies in the address test (`0xbfc02f30`, called at `0xbfc00afc` with the total), which
  runs **before** the DMA fill: it stores each address to itself at `0xa8000000` plus 4, 8, 16 and so on below the total, then reads each back (the load at `0xbfc02f60`), and
  with a total above 256 MiB the offset `0x10000000` reaches physical `0x18000000`, which bus-errors. So the first fault in the report is the address test, not the fill; the fill would cross the same hole afterwards. `software expectation` for the address-test
  code (listing) and that its range is the whole total; `inferred` that it is the fault in the report (the exception address fits, nothing was run). The
  same poster reports a 4.0.5G board booting with 384 MiB; a user report, graded `inferred`.
- Valid bit and size are set for the test with base `0x20`, address test over the whole size, then the bank is cleared if the walking-bit
  test fails; the final base comes last (`0xbfc00f64`).

### Sizing memory exactly as the PROM expects (a model checklist)

All `software expectation` from the 4.0.5D listing (`0xbfc00a00`–`0xbfc00f60`, `0xbfc01000`, `0xbfc010a8`) and the later PROM's source. A bank word is the
16-bit value below; bank 0 and 2 are the high half of `memcfg0` and `memcfg1`, bank 1 and 3 the low half, and the PROM stores
a half with a read-modify-write of the whole register (`0xbfc01000`), then reads `cpuctrl0`. Field layout:
bit 14 sub-banks, bit 13 valid, bits 12:8 size code, bits 7:0 base in 4 MiB units.

| Half-word | Decode | Where it appears |
|---|---|---|
| `0x3f20` | valid, one sub-bank, size code 31 (128 MiB window), base `0x20` (`0x08000000`) | first write for each bank: the probe configuration (`0xbfc00a20`). A store to bank 0 shows as `0x3f20xxxx` in `memcfg0`, to bank 1 as `xxxx3f20`. |
| `0x7f20` | the same with the sub-bank bit set | the second-sub-bank probe (`0xbfc00e78`) and, later, the test configuration of a bank sized at 128 MiB with two sub-banks (`size word or 0x2020`, `0xbfc00a70`) |
| `0x5fff` | valid **clear**, sub-bank bit set, size code 31, base `0xff` | the sized-but-not-yet-placed marker for a 128 MiB two-sub-bank bank (`0xbfc00f58` ORs `0xff` into the size word). Base `0xff` keeps the word nonzero so that "sized" differs from "no memory" (zero). |
| `0x7f40`, `0x7f80`, `0x7fa0` | valid, two sub-banks, size code 31, base `0x40` (`0x10000000`), `0x80` (`0x20000000`), `0xa0` (`0x28000000`) | the placed words of banks 1, 2 and 3 when all four banks are 128 MiB two-sub-bank. With bank 0 at `0x7f20`, `memcfg0` reads `0x7f207f40` and `memcfg1` reads `0x7f807fa0`: four banks of 128 MiB, 512 MiB total. `0x60` is skipped (the jump from `0x18000000` to `0x20000000`). |

Other sized words the same code writes before placement (size word `or 0xff`): 4 MiB `0x00ff`, 8 MiB `0x41ff`, 16 MiB `0x03ff`, 32 MiB
`0x47ff`, 64 MiB `0x0fff`, 128 MiB `0x5fff`. After placement the size and sub-bank bits stay and the valid bit and base replace the `0xff`.

Order of accesses for each bank *n* (0 to 3), what the model sees:

1. Both words ← 0 once at the start (`0xbfc00a0c`, `0xbfc00a10`), so every bank is invalid.
2. Half *n* ← `0x3f20`. Then, with only bank *n* valid, in kseg1 (`0xa8000000` is physical `0x08000000`): store `0x11111111`, `0x22222222`, `0x44444444`,
   `0x88888888` at offsets 0, 4, 8, 12; for each word *i*: store zero at offset `16 + 4i`, load offset `4i`, and require it to equal the
   pattern. A word that does not match marks SIMM *i* missing or bad (flags `0x8000`, `0x4000`, `0x2000`, `0x1000`). All four bad means "no bank"; some but not all
   bad is reported and the bank is dropped. **An unpopulated SIMM must therefore return something other than the pattern just written**, even
   though the preceding store put it on the bus; zero is enough.
3. Clear offsets 0 to 12. For distance 4 MiB then 16 MiB: store the four patterns at `0xa8000000 + distance`, load offsets 0 to 12; all four words nonzero means the
   address wrapped (`0xbfc00e5c`); all zero means no wrap, so the distance grows by four; some but not all nonzero is treated like the lane failure of step 2. **A bank smaller than the window must wrap**: a 4 MiB bank (one sub-bank) wraps at 4 MiB, a 16 MiB bank at 16 MiB; with no wrap by 64 MiB the distance is 64 MiB. A model with
   flat 128 MiB RAM never wraps, so it reports distance 64 MiB for every bank.
4. Half *n* ← `0x7f20`; store the patterns at `0xac000000` (physical `0x0c000000`, 64 MiB above), zero at +16 to +28 as before, and require all four back. Present: second
   sub-bank, size = twice the distance, so 64 MiB distance gives 32 units. Absent: half *n* ← `0x3f20` and size = the distance. A flat 128 MiB model therefore
   always sizes every bank as 128 MiB with two sub-banks.
5. Half *n* ← size word `or 0xff` (`0xbfc00f1c`), then ← size word `or 0x2020` and an address test of `size` bytes from `0xa8000000` (`0xbfc02b50`). If it fails, the bank is cleared.
   The final write per bank is size word `or 0xff` again, or zero.

Then placement (`0xbfc00f64`): for size code 31 down to 0 (halving the unit count each pass), for banks 0 to 3 whose size code matches, set valid and the next
base (unit 32, advancing by the bank's unit count, jumping from `0x60` to `0x80`); stop after four banks. Equal sizes keep bank order. The total
at `0xbfc010a8` is the sum of `(size code + 1) * 4 MiB` over valid banks, and that, doubled and with `0x8000` ORed, is the DMA fill's size register.

The PROM does not stop at the Indigo's 384 MiB limit: four 128 MiB banks place and total 512 MiB, and 4.0.5D's single memory-clear run for that
total crosses the hole at `0x18000000` (see the PROM section above).

**The counter the PROM polls at `+0x1004` is the RPSS counter (`rpss_ctr`), not the refresh counter.** The refresh counter is `ref_ctr` at `+0x4c`, which the PROM never reads. The wait
(`0xbfc004e8`–`0xbfc00500`) reads `rpss_ctr` once, then reads it again until the **signed** difference reaches 625; the counter can be any
32-bit value at the start. The tick rate is 100 ns after reset, so the wait is 62.5 µs; a model that returns a value that advances by one or more per read
also finishes. Interrupt wiring that reaches the MC: [INT2](../int2/README.md) and the [interrupt routing table](../../platforms/ip20/interrupts.md).

## Register notes and what a qtest can discriminate

One row per register. Offsets are the big-endian view. "IP12" says whether the R3000 Indigo has this register: see the last section.

| Register | Offset | Reset | Notes | Discriminating test |
|---|---|---|---|---|
| `cpuctrl0` | `0x04` | `0x00100012` (EEPROM bit 18 may differ) | Established (specification section 5). `grr` low means graphics reset asserted; the PROM's first store leaves it low. `sin` resets the machine. | Reset value; store/readback of every defined field including `mux_hwm` and `bus_rate`; `wr_st` restarts the CPU; the PROM-write interrupt follows `prom_wr_en`. |
| `cpuctrl1` | `0x0c` | `0xc` | Established (specification section 5). `hpc_fx` set for HPC1.5. | Reset; fields read back. |
| `dogc` | `0x14` | 0 | Established (specification section 5). 20-bit counter of refresh bursts; any write clears. A wrap with `cpuctrl0.dog` (bit 8) set resets the machine as if power were cycled, the same as `sin` (specification sections 5.1 and 5.3); the spec says to clear it at least every 60 seconds. | Counter advances once per refresh interval; a write clears it. |
| `sysid` | `0x1c` | revision | Established (specification section 5); value on the Indigo `unknown` (see revision above). | Read-only: a write is ignored. |
| `rpss_divider` | `0x2c` | `0x0104` | Established (spec); `inferred` for the Indigo, via the PROM's reliance. The kernel writes `0x0101`. | Reset; counter tick rate follows the two fields. |
| `eerom` | `0x34` | 0 | Established. Bit 0 (PRE) is Linux's name; the IRIX header and specification say reserved (`inferred`). | `sck`/`cs`/`sdata_out` read back; `sdata_in` reads the EEPROM's data pin (what an Indigo's EEPROM holds is unknown, see Open). |
| `ctrld` | `0x44` | `0x0c30` | Established (specification section 5). Preload of the 20 ns refresh counter. | Reset. |
| `ref_ctr` | `0x4c` | n/a | Established (specification section 5). Counts down from `ctrld`. | Two reads differ; a write is ignored (`unknown` whether it bus-errors). |
| `gio64_arb` | `0x84` | `0x400` | Established (specification section 5). The kernel notes reads can return corrupt data on silicon, so it never reads back. On the Indigo every size and pipelining bit is 0 and slot master/real-time bits are set only for installed cards. | Reset; every defined bit stores. |
| `cpu_time`, `lb_time` | `0x8c`, `0x9c` | `0x100`, `0x200` | Established (specification section 5). Same read-corruption note. | Reset; fields store. |
| `memcfg0`, `memcfg1` | `0xc4`, `0xcc` | valid bits 0 | Established (specification section 5). Decode rule above. | Programming a bank makes exactly its window respond; overlap bus-errors; an unmapped address sets `cpu_err_stat.addr`. |
| `cpu_memacc`, `gio_memacc` | `0xd4`, `0xdc` | `0x01454333`, `0x4333` | Established (specification section 5). Timing only. Bits 27 to 0 of the first store (PROM walking test). | Reset; store/readback of the low 28 bits (first) and 18 bits (second). |
| `cpu_err_addr`, `cpu_err_stat` | `0xe4`, `0xec` | 0 | Established (specification section 5). Any write clears the status. | Fault injection: read of an unmapped address sets `addr` and latches the address; a write clears. |
| `gio_err_addr`, `gio_err_stat` | `0xf4`, `0xfc` | 0 | Established (specification section 5). | GIO timeout (needs `abort_en`) sets `time`; a PROM write with `prom_wr_en` clear sets `prom`; a write clears. |
| `sys_semaphore`, `semaphore[16]` | `0x104`, `0x10004` + `n * 0x1000` | 0 | Established (specification section 5). Read returns the bit and sets it to one; write stores bit 0. | Read-set semantics; independent pages. |
| `lock_memory`, `eisa_lock` | `0x10c`, `0x114` | 1 | Established (specification section 5). `eisa_lock` is dead on the Indigo (no EISA). | Reset; store/readback. |
| `dma_gio_mask`, `dma_gio_sub` | `0x154`, `0x15c` | `unknown` | Software expectation: set mask bits take the GIO address bit from the substitution register. Whether it applies to each address the engine generates is `unknown`. | Readback; with mask all ones the transfer lands on the substitution address. |
| `dma_cause` | `0x164` | `unknown` | Software expectation. Plain read/write; hardware sets bits 0 to 5; zero clears and drops the interrupt. | Complete bit after a DMA; interrupt output only with `dma_ctl.irq_enable`. |
| `dma_ctl` | `0x16c` | `unknown` | Software expectation: the bit positions of PTE size, page size, cache line, `irq_enable`, `tlb_translate`, slave limit and TLB limit. `slave_count_down` is `inferred` (its position is source only). Page size 16 KiB, cache line values 0 to 2 and the meaning of both limits are `unknown`. | `tlb_translate` selects physical vs virtual; all fields store. |
| `dma_tlb_hi/lo[4]` | `0x184` + 0x10 × n, `0x18c` + 0x10 × n | `unknown` | Software expectation. | A segment with no valid entry stops with `tlb_miss`. |
| `rpss_ctr` | `0x1004` | 0 | Established (specification section 5). | Rate follows `rpss_divider`. |
| `dma_memadr`, `dma_size`, `dma_stride`, `dma_gio_adr`, `dma_gio_adrs`, `dma_mode`, `dma_stdma`, `dma_run` | `0x2004`, `0x2014`, `0x201c`, `0x2024`, `0x202c`, `0x2034`, `0x2044`, `0x204c` | `unknown` | Software expectation (the zoom field width is inferred). | A fill DMA writes the constant over the range; `dma_run.running` clears when done. |
| `dma_count` | `0x203c` | `unknown` | Inferred: zoom count high, byte count low; reloaded at start. | Saved and restored across a stop. |
| `dma_memadrd`, `dma_memadrds` | `0x200c`, `0x2074` | `unknown` | Role software expectation; which defaults load is inferred. | One write after `dma_gio_adr` runs a default 12-byte transfer (`dma_memadrds`). |

### What the IRIX kernel does to the MC (`mlreset`, `software expectation`)

Source: the IP20 kernel board code; confirmed against the IRIX 6.5 Indigo kernel object (`mlreset`, same constants). In order: clear both
error status registers; write `rpss_divider` = `0x0101`; clear the SysAD parity bit (`disable_sysad_parity`); if board revision is 2 or more, OR
`gpr|mpr|cpr|cmd_par` into `cpuctrl0`, otherwise clear them; read `sysid` low nibble into the revision variable; set `cpuctrl1.mc_hwm` to 13
(keeping the other bits); write `gio64_arb` from a software copy that starts as `one_gio` alone (slot bits are added later by
`setgioconfig`); initialise the DMA engine (`dma_ctl` constant, mask and substitution zero, cause zero, all four TLB entries zero); read
`memcfg0/1` into software copies. The kernel never reads back the arbitration and time registers, because on silicon a read can return garbage.

### Graphics DMA engine

The MC holds one DMA master, used only for graphics: it moves a rectangle of bytes between main memory and one GIO address, the
graphics board's DMA port. It is a different thing from the GIO DMA slave the HPC and the option cards use to reach memory (specification
section 2.4) and from the HPC's own descriptor DMA. Registers: [registers.md](registers.md), `dma_*`. How the Express (GR2) board
drives it: [platforms/ip20/graphics-dma.md](../../platforms/ip20/graphics-dma.md).

**Sources and where to read them.** The specification (revision 1.15, `erikarn-sgi_indy_mc.pdf`, 61 pages, printed page numbers) has no
register description of the engine. It says, in order: section 1.1 (it starts on page 2; the engine paragraph is on page 3) (what the engine is: the CPU sets up a descriptor and starts
it, a status bit and an optional interrupt report completion, the memory address may be virtual, translated through a TLB in the MC and
the UNIX page tables); section 2.1 on pages 6 to 7 (the engine is always a long-burst arbiter client, and the grant order CPU, DMA,
CPU, graphics slot); section 2.3 on pages 11 to 12 and section 3.5 on page 21 (the engine replaces the "three-way transfer"); the register
list on pages 24 and 25 (names and offsets only, `DMA_GIO_MASK` to `DMA_MEMADRDS`); section 6.4 on page 39 (`gio_dmasync_n`, the graphics
board's sync input) and section 6.5 on page 40 (`int_dma_done`, the interrupt output); section 7.0 item 9 on page 56 (a revision A hang when the
engine's page-table lookup was granted and preempted in the same cycle) and the change log on page 58 (the engine section "still needs
work"; "little bit added to the DMA descriptors"). Section 1.4 on page 5 names the Virtual DMA Programmer's Guide as the real description;
it is not held. The facts below come from the public IRIX tree: the MC and VDMA headers, the kernel VDMA driver, the Indigo PROM
memory-clear source, and the IDE graphics VDMA diagnostics for the LG1 and Express boards (setup, mask, stride, zoom, default-register,
one-register, stop/restart, context-switch and virtual-address tests, which are the only text that exercises every register). Checked
against shipped binaries (see the provenance tags below). NetBSD `imcreg.h` has no DMA register at all. Linux
`mc.h` names the registers (`gio_dma_trans`, `gio_dma_sbits`, `dma_intr_cause`, `dma_ctrl`, `dtlb_*`, `maddronly`, `maddrpdeflts`,
`dmasz`, `ssize`, `gmaddronly`, `dmaddnpgo`, `dmamode`, `dmaccount`, `dmastart`, `dmarunning`, `maddrdefstart`) with no bit
definitions; it is no evidence for fields. The IRIX 6.5 Indigo kernel VDMA object is held (`vdma.o` inside the IP20 `io.a`; see the review below), and so are both Indigo PROMs and two builds of the `ide` diagnostic image, so the driver facts below are checked against binaries where the tags say so. Facts tagged `[source]` rest on the public source, graded software expectation by the evidence order.

**Programming sequence (software expectation, kernel `MCdma`).** Clear `dma_cause`; set `dma_ctl` `tlb_translate` (and `irq_enable` when the caller wants an
interrupt); write `dma_memadr`, `dma_mode`, `dma_size`, `dma_stride`; write `dma_gio_adrs`, which starts the transfer. The kernel
then polls `dma_run` bit 6 or waits for the interrupt. `dma_memadrd` and `dma_memadrds` are shortcut forms that also load defaults.

**Walking memory (software expectation unless marked).**
- A transfer is `height` lines of `width` bytes. After each line the memory address moves by `stride` bytes counted from the end of the
  line to the start of the next (negative to go bottom to top). Each line is sent `zoom` times (the field is the kernel descriptor's y zoom, 1023 at most, in bits 25:16 of `dma_stride`; the one diagnostic that uses it programs the graphics board for `zoom` rows from a single memory line, so the line is repeated: software expectation. That the memory address rewinds to
  the start of the line for each repeat, and that stride is applied once per line, not per repeat, is inferred: no held diagnostic combines a zoom above 1 with more than one line. A test that settles it: two lines of distinct bytes, zoom 2, a nonzero stride, and a record of the bytes the slave receives). A transfer longer than 64 KiB is split by
  software into 32 KiB lines.
- The memory side has byte granularity: any start address and any byte width (the fill diagnostic proves a two-byte fill across a word
  boundary writes only those two bytes). The graphics side is whole words; the engine aligns memory data to the slave (inferred from the
  skip-byte diagnostic, which starts at an offset inside a word, and from the GIO 64 byte-count cycle's "starting byte" field).
- `dma_mode.increment` clear walks memory downward from the start address (the LG1 and Express decrement diagnostics point at the last byte of their buffer, with increment clear, and compare the data they read back with the source, which fits a byte-granular downward walk in both directions; the Express one says it tests word-aligned decrementing only. Software expectation; what order the slave sees is not checked).
  With `dma_ctl.slave_count_down` set the engine also tells the slave to count down (GIO 64 specification, chapter 4, byte-count cycle, "DMA
  count direction": the slave decrements instead of increments after each data cycle); inferred that this is what `slave_count_down` means.
- The GIO side is a normal GIO transaction: slave address, byte count, then data (GIO 32 specification section 2.5, GIO 64
  chapter 4). A slave that implements a port, like the Express board's, ignores the incrementing address. The programmed GIO address
  is passed through `dma_gio_mask` and `dma_gio_sub` first: bits set in the mask come from the substitution register. Whether the
  replacement is applied to the first address only or to every address generated is unknown. The GIO address the engine will use next is
  readable in `dma_gio_adr` after a stop (the context-switch diagnostic saves it and restarts with it).
- Fill mode (`dma_mode.fill`, inferred from driver use): no GIO access. The 32-bit constant in `dma_gio_adrs` is written to memory at the walked addresses; each
  byte takes the byte lane of its own memory address (a two-byte fill beginning on the last byte of a word writes that lane of the
  constant and then the first lane of the next word's byte). This is the memory clear of the 4.0.5D Indigo PROM
  ([sizing section](#memory-sizing-and-the-bank-registers-software-expectation); 4.0.5G has the same fill with the clamp and a second run).
- Snoop and burst (inferred from driver use): `dma_mode.snoop` (needs `cpuctrl0.snoop_en`) makes the engine snoop the CPU cache with short bursts; `long_burst` makes
  long bursts and the software flushes its cache instead. Neither is a data-path difference visible to a model that has no cache
  coherence problem.
- `dma_mode.sync` holds the transfer until the graphics board asserts `gio_dmasync_n` (specification page 39; the bit-to-pin link is inferred from driver use). A model without a sync
  source should treat the line as always asserted (inferred; the Express diagnostic parks its sync source in the inactive state with
  the sync bit still set, so the board can also hold the engine off).

**Virtual addressing (software expectation unless marked).** With `dma_ctl.tlb_translate` set, `dma_memadr` is a virtual address. The engine has four TLB
pairs (`dma_tlb_hi`, `dma_tlb_lo`); each maps one segment: the address range one page of page-table entries covers (span = page size²
divided by entry size, 4 MiB for 4 KiB pages and 4-byte entries; four entries, so 16 MiB at most). The high word is the segment's
virtual base, the low word the physical address of that page of entries divided by 64 (bits 25:6) plus valid at bit 1. For each page
the engine reads the page-table entry from main memory (through the GIO memory path, not the CPU cache: software must flush the table
lines first), checks it, and uses the page frame number in the entry (R4000 EntryLo layout: frame number at bit 6; valid at bit 1, dirty at
bit 2; the whole 4-byte layout is in the next paragraph). The 16 KiB page case is not exercised by any held binary (unknown). The Diagnostics 5.2 `ide` image and the 4.0.5G PROM program 8-byte entries (`dma_ctl.pte_width` set) with a 2 MiB segment mask, so the segment formula holds for both entry sizes [binary]; but their table builder writes the same word twice at a four-byte pitch, so the 8-byte entry layout itself is still unknown. Causes, all in `dma_cause`, stopping the transfer: no valid segment match (`tlb_miss`), entry valid bit clear
(`pte_invalid`), dirty bit clear (`pte_not_dirty`), translated address with no memory behind it (`phys_not_memory`), page-table address with no memory behind
it (`table_not_memory`). The kernel always fills a spare entry for the segment after the last one when it uses fewer than four entries (high word = last segment plus 4 MiB, low word = 2) [binary]; the reason, that the engine looks up the following segment even for a negative stride without reading it, is `[source]` only. `dma_ctl` carries the entry size, the page size and the cache line size so the engine can decode the table;
translation needs MC revision 1 or later (revision 0 translates nothing and the kernel then runs the older descriptor path).

**The 4-byte page-table entry (software expectation for the layout, inferred for what the engine ignores).** The engine reads the process's own page-table
entries, the same words the CPU's TLB refill uses, so the entry is the R4000 EntryLo word with the kernel's software bits above it. Layout for the Indigo
(bit 31 down): 31 software "page dirty with respect to the entry" (`PG_D`), 30 software valid (`PG_SV`), 29:27 software reference count (`PG_NDREF`, three
bits in the 5.3 header; the 6.5 header splits them into a two-bit count and a lock bit), 26 software end-of-page workaround bit (`PG_EOP`, no use found), **25:6 page frame number
(20 bits, so physical address bits 31:12 of a 4 KiB page; the mask is `0x03ffffc0`)**, 5:3 cache attribute, 2 modified (the "dirty" the engine checks), 1
valid, 0 global. Sources: the published IRIX 5.3 header `usr/include/sys/immu.h` (disc `eoe1.sw`; `PG_ADDR`, `PG_D`, `PG_SV`, `PG_NDREF`, `PG_EOP`, `PG_M`,
`PG_VR`, `PG_G` and the IP20 `pte_t` field list), and the same layout in the 6.5.7 tree (`[source]` `sys/immu.h`, 20-bit `PFNDWIDTH`). The kernel
fault handler agrees (`[binary]` 6.5 `IP20boot/io.a` `vdma.o` `vdma_fault` `0x100000e4`, which reads the entry: bit 30 must be set or the fault is refused, bit 2
must be set for a graphics-to-host transfer, then it sets bit 1 and stores the word back; and its table-address arithmetic, the low word with the valid bit cleared shifted
left by 6, is the same bits 25:6). Worked example, an entry reported from a model run of the 5.3 Express guest (not re-observed here), `0xf823aa5e`: software bits 31:27 all set
(dirty, software valid, reference count 7), end-of-page bit clear, frame `0x8ea9` (physical `0x08ea9000`), cache attribute 3, modified, valid, not global. **A
model must take the frame from bits 25:6 only and must look at nothing in bits 31:26.** That the hardware ignores them is inferred, not read from a
document: the specification has no description of the engine's table format (page 11 refers to a separate Virtual DMA document that is not held), but the kernel
hands the engine the live process page tables, whose entries carry these software bits on every resident page, so an engine that read the address from more than
bits 25:6 would misaddress every transfer. Only valid (bit 1) and, for graphics to host, modified (bit 2) are tested; the cache attribute and global bits are
not known to matter. A qtest can store the entry above and one with the same frame and bits 31:26 clear and require the same physical address for the transfer.

**Completion, stop and resume (software expectation).** When the last byte moves the engine sets `complete` in `dma_cause`, clears `running`
and, if `irq_enable` is set, asserts `int_dma_done`. The error causes set their bit, clear `running` and (with `irq_enable`) interrupt. The MC output
reaches INT2 as local-interrupt 0 bit 4 ([routing table](../../platforms/ip20/interrupts.md)); software drops it by writing zero to `dma_cause`.
`dma_run` bits 5:0 repeat the cause bits; `complete` together with an error cause is a known quirk (software trusts `complete`). To
resume after fixing a fault, software writes zero to `dma_cause` and 1 to `dma_stdma`; the engine continues from the state left in
`dma_memadr`, `dma_size`, `dma_count` and `dma_gio_adr` (or software rewrites `dma_gio_adrs`). Writing 0 to `dma_stdma` stops a
running transfer; `running` clears when the engine has drained; the kernel does this after a wait of 500000 one-microsecond polls (about half a second, restarted after each repaired fault) [binary]. The
context-switch diagnostic stops a transfer, saves the registers `dma_memadr`, `dma_size`, `dma_stride`, `dma_count`, `dma_gio_adr`,
`dma_mode`, `dma_gio_mask`, `dma_gio_sub`, `dma_cause`, `dma_ctl`, runs another transfer, writes them back and restarts with
`dma_gio_adrs`.

**Driver flow and done-bit contract (software expectation for the code; the bit meanings inferred).** Object: `io.a` member `vdma.o`
(archive sha256 `e1a7b001aa6ecb5c5c3017686bef57c331a2746c94d6b989a919587ad412ed51`). Its `.comment` says MIPSpro 7.2.1, n32 ABI; it comes from the IRIX 6.5 base media
(`usr/cpu/sysgen/IP20boot`).

- `MCdma(desc, mode)` (`vdma.o` 0x500) calls `VdmaInit` if its init flag is clear (test at 0x514 to 0x518), clears `dma_cause`
  (store at 0x52c), then stores the descriptor in this order: word 0 to `0x2004` (0x56c); word 16 (mode) to `0x2034` (0x57c);
  halfword 4 (width) in the low half and halfword 6 (lines) in the high half to `0x2014` (0x59c); halfword 8 (stride) and halfword 10
  (zoom) to `0x201c` (0x5b8); word 12 (GIO address) to `0x202c` (0x5cc), last. The store to `0x202c` starts the transfer. When
  halfword 6 is 1, halfword 8 is stored as zero (0x558 to 0x620).
- `dma_ctl` (`0x16c`): mode 0 and mode 0x55 set bit 0x100 and clear bit 0x10; any other mode ORs in 0x110. Mode 0 returns the
  result of `vdma_wait(0)`, mode 0x55 that of `vdma_wait(1)`, and any other mode returns 0 without waiting.
- Done bit (`vdma_wait`, 0x2c0, polling `0x204c`): busy is 0x40, done is 0x08. In mode 0 the loop polls while busy, sleeping one
  microsecond per poll, for at most 500000 polls. Once busy clears it reads the status: done set returns 0. Done clear goes to the
  fault path. If `0x2004` reads zero, or `vdma_fault` returns nonzero, it prints the error with `mc_rev_level` and the status and
  returns -2. If `vdma_fault` returns 0 (repaired), it clears `dma_cause`, writes 1 to `0x2044` and polls again. A busy timeout writes
  0 to `0x2044` (mode 0 also prints), waits for busy to clear and returns -1.
- `vdma_fault(status)` (0xe4): returns 0 when done (0x08) is set. Returns -1 when any of 0x36 (bits 1, 2, 4, 5) is set. Otherwise it
  searches the four TLB pairs (high words at `0x184` + 16n, low words at `0x18c` + 16n): a pair matches when its high word equals
  `0x2004` masked with `0xffc00000` and bit 1 of its low word is set. No match returns -1. On a match it computes the table address from
  the low word with bit 1 (valid) cleared, shifted left 6 (0x1b8 to 0x1cc), and compares it with `kvtophys` of the kernel's table
  pointer; a mismatch returns -1. It then reads the
  table entry: bit 30 clear returns -1; `0x2034` bit 1 set with entry bit 2 clear returns -1; entry bit 1 already set returns -1.
  Otherwise it sets entry bit 1, stores the entry (through KSEG0 and KSEG1, or through the cached alias and `cache_operation` for the
  higher table indexes) and returns 0. It makes no call to `vdma_set_tlb`; the driver programs the TLB before `MCdma` (`Gr2MCPixDma`,
  `gr2_dma.o` 0xdb0).
- Bit meanings (inferred): `dma_mode` bit 1 is graphics-to-host, because the driver's two modes 0x54 and 0x56 differ only in
  that bit and the fault path tests it against entry bit 2. The cause bit positions are named in the public VDMA header: 0 page fault, 1 micro-TLB miss, 2 write to a read-only page (the header calls it "clean"), 3 complete, 4 invalid memory address, 5 invalid page-table-entry address, 6 running (`dma_run` only); `complete` is what `vdma_wait` treats as done (software expectation).

**Defaults registers (inferred).** `dma_memadrd` writes the memory address and loads defaults (the diagnostic's own comment says snooping
turns on); from how the diagnostics use it the defaults are one line of 12 bytes, zoom 1, stride 0, increment, host to graphics.
`dma_memadrds` is the same followed by the start; the diagnostic writes `dma_gio_adr` first (no start), then `dma_memadrds`.

**Revision-0 descriptor path (software expectation for the code, `vdma.o` `fakePICdma` 0xe38 to 0xf7c; builder `gr2_dma.o` `_Gr2mkudmada` 0x20 to 0x194).**
Each entry is 20 bytes: word 0 the memory address, word 1 flags and width, word 2 the GIO address (stored to `dma_gio_adrs` at 0xf28), halfword
at +12 the stride and halfword at +14 the zoom. The count argument passed to `write4vdma` is `(zoom field + 1) << 16 | width` (0xed0 to 0xef4). In word 1:
- bits 11:0 are the width when bit 30 is clear (`andi 0xfff` at 0xf68). Bit 30 (`0x40000000`) means a whole 4096-byte line and the width is then 4096
  (the builder ORs it in at `gr2_dma.o` 0x98 to 0xac and stores the entry at 0x130 to 0x138 for an entry of exactly one page; the reader tests it at 0xeb8 to 0xecc).
- bit 29 (`0x20000000`) ends the list: the loop stops after an entry with it set (0xf3c to 0xf48). The builder sets it on the last entry (0x148 to 0x154).
- bit 28 (`0x10000000`) sets mode bit 1 (`0x2`) and clear removes it (0xedc to 0xef0, 0xf6c to 0xf70). Apart from bits 11:0 (when bit 30 is clear) and these flags, nothing else is read: not bits 15, 13 or 12.

This is not the IP12 length-word layout beyond bits 11:0 and bit 30. The last-entry bit is `0x20000000`, not the `0x8000` the IP12 page gives,
and the direction bit is bit 28, not a mode field at bits 13:12. The mode-bit meaning (graphics-to-host) stays inferred. `write4vdma`, which
writes the four registers from the entry, is defined outside `vdma.o`; its register map is not checked here.

**The IP12 flag names are not IP20 MC flags (software expectation for the objects).** The accumulate (`0x1000`), line-increment (`0x4000`) and
stride-increment (`0x80000000`) bits in the IP12 length word are described in [devices/pic1](../pic1/registers.md). No IP20 object uses them
as those flags. The IP20 builder does set bit 30 (`0x40000000`): `_Gr2mkudmada` ORs it in at `gr2_dma.o` 0x98 to 0xac, and `_Gr2singlestride`
ORs `0x40000000` at `gr2_dma.o` 0x1f4. Other `0x40000000` and `0x80000000` hits are address and page-table arithmetic: bit 30 on a page-table
word in `vdma_fault` (`vdma.o` 0x1f0 to 0x214), 0x704 to 0x710, and 0xcac to 0xcb0. That list is not complete. The nearby immediates are a
cache-operation argument (`gr2_dma.o` 0x11ac to 0x11b0, value `0x21000`), page-range and kseg address arithmetic in `vdma.o` (0x23c to 0x248),
and a bit-31 toggle on a field of an LG1 driver structure (`light_dma.o` 0xb8c to 0xba0), which is not an MC register. The value `0x40000000`
is bit 30 above, not `0x4000`. So the MC accumulate and line-increment behaviour is unknown on IP20.

**Zero count (software expectation for the code, effect unknown).** Neither `MCdma` (0x500) nor `fakePICdma` tests a zero width or line count. A zero width
without bit 30 is written to `dma_count` as stored. `MCdma` zeroes the stride when the line count is 1 (0x558 to 0x620). In `_Gr2mkudmada`, a zero
count branches at 0xa0 to 0x184, which loads `s5` from stack slot 0(sp) (`lw s5,0(sp)` at 0x184), a slot the function never stores; it then
jumps to 0x148 and ORs `0x20000000` into word 1 at `4(s5)` (0x148 to 0x154). In the IP12 `gr2.a` copy (the caller analysis was not repeated on the IP20 copy) `_Gr2mkudmada` has two callers, both in `Gr2PixelDma`, and both pass the count straight from that function's first argument with no zero test; whether a zero reaches the branch therefore depends on `Gr2PixelDma`'s own callers, which are in the graphics driver outside the archives held (inferred). What the engine does with a zero count is unknown.

**Acknowledge and wait (software expectation for the code).** `MCIntClr` (`vdma.o` 0x664 to 0x690) writes zero to `dma_cause` in its delay slot and calls
`setlclvector(4, 0, 0)`; the argument is the kernel's local-interrupt vector number 4, which the IP20 and IP22 board headers name as the memory controller's DMA-complete source (software expectation, IRIX 6.5.7; local vector numbers 0 to 7 are local 0 bits and 8 up are local 1). Passing a null handler removes it. `MCdma` also writes zero to `dma_cause` before it starts (0x52c). Neither waits on
the interrupt. In mode 0, `vdma_wait` polls `dma_run` (0x204c) for busy (0x40) with a 500000-poll limit (0x2f4 to 0x304). In mode 1 (`MCdma` mode 0x55,
`vdma_wait(1)`), it polls `dma_memadr` (0x2004) and waits for it to stop moving, with `us_delay(1)` and `us_delay(2)` between reads (reads at
0x374, 0x38c, 0x3a8 and 0x3cc). It also reads `dma_run` (0x204c): the done bit 0x08 at 0x318 to 0x31c and the busy bit 0x40 at 0x3b4 to 0x3bc.
The interrupt enable (`dma_ctl` bit 4) is cleared for modes 0 and 0x55 (0x5f8 to 0x60c, which also sets bit 8 with `ori 0x100` at 0x608) and
set for other modes (`ORs 0x110`, bits 4 and 8, at 0x538 to 0x548), so the interrupt is armed only for other modes.
That vector 4 is local 0 bit 4 follows the header's numbering; which physical INT2 input the MC drives is inferred from the routing table, not read from a binary.

**GIO timeout (unknown).** The spec's `abort_en` control bit enables GIO bus timeouts, and `gio_err_addr` and `gio_err_stat` record them
([registers.md](registers.md)). `dma_cause` has no timeout bit. `vdma_fault` returns -1 when cause bits 1, 2, 4 or 5 are set, and otherwise
searches the TLB pairs and runs the table checks, so a timeout with no cause bit and no done bit reaches the table checks only if a TLB pair
matches. Whether the engine keeps the bytes already moved, or where it stops in `dma_memadr` and `dma_gio_adr`, is unknown. The experiment
that settles it: a graphics-to-host transfer to a GIO address with no slave and `abort_en` set, then read `dma_cause`, `dma_run`, `gio_err_stat`,
`dma_memadr` and `dma_gio_adr`, and compare the memory written against the source.

**Reset values.** `unknown` for every register: the PROM and kernel write the registers they use before starting, so no held code
relies on a power-on value. A model can start every `dma_*` register at zero.

**What a qtest can discriminate.** In each register's `doc` in the register definitions: store/readback for the parameter registers; a fill
of N lines of W bytes with stride S writes N × W bytes and leaves the gaps; zero written to `dma_cause` clears causes and drops the
interrupt output; a physical transfer to a window with no memory sets `phys_not_memory` (virtual: needs a page table in the test); a stop (zero to
`dma_stdma`) halts a fill without `complete` and a one finishes it; `dma_run.running` visible while a fill runs.

**Open items** are in [Open](#open): the meaning of the slave limit, TLB limit and cache line
fields; which registers the defaults registers load; whether the GIO substitution applies per address; whether `pte_not_dirty` is checked
for both directions; the exact register values after a stop; the meaning of unspecified bits.

#### Evidence check: graphics DMA registers and engine

Independent review of `df81bb3e` and `5334beae` (and the wording fix `b701af68`) on chips main. The reviewer did not open the public IRIX
source tree, so every fact below tagged `[source]` was **not** re-read and keeps its author's reading. Binaries read: the 6.5 IP20 kernel
VDMA object (`vdma.o` inside `IP20boot/io.a`), `gr2_dma.o` in `IP20boot/gr2.a`, the 6.5 `ide.IP20` (sha256 `5ede622e...`) and the
Diagnostics 5.2 `ide.IP20` (`744fdebc...df14`), the 4.0.5D PROM (`e6e1f1ed...`) and 4.0.5G PROM (`ae35c097...`), all disassembled with
capstone (not Ghidra); the specification (revision 1.15) pages cited.

**Provenance tags.** `[binary]` = read in a shipped object or image; `[source]` = public IRIX tree only (the Indigo QEMU pages must not cite
it); `[public]` = published MC specification. Each DMA register's `from` line now carries them. Summary by fact:

| Fact | Tag |
|---|---|
| All DMA register offsets used by software (`+0x154`, `+0x15c`, `+0x164`, `+0x16c`, TLB pairs `+0x184` to `+0x1bc`, `+0x2004`, `+0x2014`, `+0x201c`, `+0x2024`, `+0x202c`, `+0x2034`, `+0x203c`, `+0x2044`, `+0x204c`); all offsets also in the specification list, in its big-endian (odd word) form | binary + public |
| `dma_memadrd` and `dma_memadrds` offsets and role | public (offset) + source (role); no held binary writes either |
| Programming order (cause, ctl, memadr, mode, size, stride, gio_adrs) and kernel poll of bit 6 | binary |
| `dma_cause` / `dma_run` bits 0 to 5 and `running` bit 6; `complete` wins over error bits; only bit 0 is repaired | binary (kernel `vdma_fault`, diagnostic messages) |
| Interrupt on error causes; sticky storage semantics; context-switch save and restore; reset values unknown | source |
| `dma_ctl` bits 0, 1, 3:2 (value 3 only), 4, 8, `slave_limit` and `tlb_limit` positions | binary (constants and the diagnostics' own decoding text) |
| `dma_ctl` bit 1 set (16 KiB), cache line values 0 to 2, `slave_count_down`, the five-bit and ten-bit widths of `slave_limit` and `tlb_limit`, meaning of the limits | source or unknown |
| TLB pair layout, high word = address with the low 22 bits clear (4 MiB), low word = table address divided by 64 plus bit 1 valid, spare entry | binary |
| PTE: frame number at bit 6, valid bit 1, dirty bit 2 | binary |
| Why the spare entry is needed; mask and substitution semantics; defaults registers; `dma_count` fields; zoom width; fill byte lanes; stop and `complete`; sync input; `pte_not_dirty` on a memory read | source |
| `dma_size` (width low half, lines high half), 32 KiB lines above 65535 bytes, `dma_stride` (signed stride low, zoom high), stride forced to zero for one line | binary |
| `dma_mode` values `0x54`, `0x56`, `0x5a` | binary; bit names and the sync input are source |
| `dma_stdma` 1 resumes or starts after `dma_gio_adr`, 0 stops (kernel timeout) | binary |
| PROM memory clear, both PROMs | binary |

| Claim | Outcome |
|---|---|
| Specification pages 3, 5 (section 1.4), 6 to 7 (2.1: engine always long burst; grant order CPU, DMA, CPU, graphics), 11 to 12 (2.3), 21 (3.5), 24 to 25 (register list), 39 (6.4 `gio_dmasync_n`), 40 (6.5 `int_dma_done`), 56 (7.0 item 9), 58 (change log) | **Confirmed** against the PDF. Two fixes: section 1.1 starts on page 2 (the engine paragraph is on page 3); the page 25 line for `DMA_MEMADRDS` reads "GIO64 address, set default and start DMA", which disagrees with the register's name and the diagnostic's use as a memory address, so `dma_memadrds` stays `inferred` and the conflict is recorded. The specification lists every DMA register except `DMA_RUN` as read-write, as the page says. |
| Offsets of the engine registers | **Confirmed**: every offset above appears in the kernel object, a PROM or `ide`. |
| Kernel constant `0x2000410c` decodes to "translation off" | **Wrong.** Bit 8 (`tlb_translate`) is set in it. The kernel then sets bit 8 for each virtual transfer and clears bits 8 and 4 for the physical and revision-0 paths. Fixed. |
| `dma_ctl` field positions | **Confirmed** by the shipped `ide` and 4.0.5G PROM text: `0x2000400d` decodes to limits of 512 and 4, translation off, interrupt off, a 32-word cache line, 4 KiB pages and 8-byte entries; 6.5 `ide` writes `0x2000400c` (4-byte entries). |
| 8-byte entries not exercised by any held test | **Wrong.** The Diagnostics 5.2 `ide` and 4.0.5G PROM set `pte_width` and mask the segment with `0xffe00000` (2 MiB), 6.5 `ide` masks with `0xffc00000`: the segment formula (page² divided by entry size) holds for both. The 5.2 table builder writes one value to two words at a four-byte pitch, so the 8-byte entry *layout* stays unknown. |
| Kernel fills a spare TLB entry "when the stride is negative" | **Wrong as stated.** `vdma_set_tlb` always fills the spare when fewer than four segments are used (high = last segment + 4 MiB, low = 2) and clears the other high words. The reason is source only. |
| Kernel wait "about half a second per 4 KiB page" | **Wrong.** `vdma_wait` polls bit 6 up to 500000 times with a one microsecond delay, restarting after each repaired fault; the 4.0.5G PROM and both `ide` builds use the same count. |
| "The Indigo PROM never touches `dma_gio_mask`/`dma_gio_sub`" | **Wrong for 4.0.5G**, whose DMA test setup writes zero to both; 4.0.5D does not. |
| PROM memory clear (ctl 0, cause 0, memadr `0x08000000`, mode `0x5a`, count and stride `0x10000`, size `(bytes << 1) \| 0x8000`, start by writing 0, poll bit 6) | **Confirmed** in both PROMs (`0xbfc00b24` to `0xbfc00bb8` in 4.0.5D, `0xbfc00b24` to `0xbfc00c2c` in 4.0.5G). 4.0.5G clamps the first run to 256 MiB and runs the rest from `0x20000000`; 4.0.5D does one run. The ranges here are the whole clearing routine including the control and cause stores; the sizing section's `0xbfc00b28`–`0xbfc00bb8` and `0xbfc00b70`–`0xbfc00c28` are the fill and its clamp inside it (inferred from the two readings; the PROM image is not in this checkout's `root/`, so the ranges were not re-disassembled). |
| Kernel stride forced to zero for one line; lines of 32768 bytes above 65535 | **Confirmed** (`MCdma`, `vdma_kv`). |
| Fault repair: write 0 to `dma_cause`, 1 to `dma_stdma`; `complete` hides error bits; dirty bit demanded only for graphics-to-host | **Confirmed** (`vdma_wait`, `vdma_fault`). The handler sets the valid bit on a present page; it does not set dirty. |
| `pte_not_dirty` is raised on a host-to-graphics transfer through a valid, not-dirty entry | **Inferred.** The meaning rests on the shipped diagnostic text for the bit, "write-protected page", which fits a write to memory. The host-to-graphics trigger is only the source's claim and is unverified. |
| `dma_gio_adr` write does not start; `dma_stdma` 1 starts | **Confirmed** (the `ide` helper and the 4.0.5G PROM do exactly this). |
| `dma_count` written only by the PROM; kernel never writes it | **Confirmed**; its field meaning stays source-only and `inferred`. |
| Mode `0x5a` fill, `0x54`/`0x56` host-board; snoop and long burst not set together | **Confirmed** for the values in held code; the `ide` helper ORs caller bits into `0x54`, so a caller could set both. |

**Not covered by any held binary (source only, unchanged):** mask and substitution semantics, `slave_count_down`, cache line values 0 to 2, 16 KiB pages,
the defaults registers, `dma_count` fields, stop semantics for `complete`, fill byte lanes, the sync input, interrupt on error causes.
`MCdma` also accepts a second argument of `0x55` (virtual transfer, interrupt off, progress-watching wait instead of the fixed poll); no
other source says what it is for.

## Reset sequence, refresh, interrupt delivery and parity (specification)

From the MC chip specification (revision 1.15), sections 2.7 to 2.10, pages 14 and 15. **Established** at specification level for revisions A and B; no Indigo measurement.

- **Cold reset order (section 2.9).** Reset to the MC deasserts and every MC reset output is asserted; the MC reads three bits from the serial EEROM; `cpu_vccok` goes to the R4000, which reads its 256 configuration bits; the MC waits 100 ms for the R4000 PLL, deasserts `cpu_cold_rst_n`, waits 20 ms for a stable clock, deasserts its own PLL reset and waits about 20 ms for lock, then releases the MC and GIO resets and finally `cpu_reset_n`. The three leading EEROM bits belong to the MC: endian mode, the HPC GIO64 interface width (32 or 64 bits) and one reserved bit. The endian bit is duplicated later in the EEROM for the processor, so software changes both and forces a cold reset to apply it.
- **Refresh (section 2.7).** Refresh runs in programmable bursts using CAS-before-RAS; four rows every 62 us suit the 1Mx36 and larger SIMMs, eight rows suit the 256Kx36 and 512Kx36 ones. The refresh counter counts down from the `ctrld` preload and reloads, sending a refresh request to the GIO64 arbiter on each wrap; the watchdog counts those wraps, so its timeout moves with the preload.
- **Interrupt delivery (section 2.8).** INT2's six lines go to the MC, not the CPU; the MC writes the interrupt state to the R4000 over SysAD when a line changes, which is how all six levels work on both R4000 package types.
- **Parity (section 2.10).** The MUX chips check parity on the SysAD and GIO64 buses and report byte-parity errors to the MC, which latches the memory address. Parity on the GIO64 bus is optional, so the MC records an error only while a device that sends parity owns the bus; parity read from memory is always checked because the MUX regenerated it on the write.
- **Arbitration and ordering (section 2.6).** CPU requests (memory, GIO64 and MC register reads and writes, plus interrupt writes) go through one in-order FIFO. The 16 user semaphores sit one per 4 KiB page; a read returns the bit and sets it, a write stores bit 0. The RPSS counter ticks every 100 ns at the reset divider.

## How shipped drivers use the error registers

Linux (tree at commit `db2ddb87143519e20a95aa36c60b36107b736a58`) handles IP22, IP24 and IP28 with one header; NetBSD (commit `07004b2a9dac23a1cdd33b76dc45b65be56c6f1f`) handles IP20 and IP22 only. Everything in this section is **software expectation**: it shows what a driver does, not what the chip must do. The register fields themselves are on the specification-backed rows of [`cpu_err_addr`, `cpu_err_stat`, `gio_err_addr` and `gio_err_stat`](registers.md).

- **Slot layout.** Linux declares the block as 32-bit words with one padding word before each register, so the four error registers sit in slots `0xe0`, `0xe8`, `0xf0` and `0xf8` and each 32-bit value is the word at slot plus 4 (`0xe4`, `0xec`, `0xf4`, `0xfc`). NetBSD names the same four offsets and also uses 32-bit accesses. Neither driver reads the padding word or makes a doubleword access. **Software expectation** for the offsets and the word width; whether the padding word reads as zero, and what a doubleword access to a register returns, is **unknown** (settled by a doubleword read of `0xe0` on a board).
- **Which bits mean "an error".** Both Linux handlers decide that an error is latched by testing `cpu_err_stat` against `0x3f00` (bits 13:8, that is `rd` to `bad_data`) and `gio_err_stat` against `0xff00` (bits 15:8, that is `rd_par` to `pio_wr_par`). The byte-lane field in bits 7:0 never decides it. **Software expectation.**
- **Interrupt and bus-error pin.** A source comment in Linux says the MC raises its interrupt for any bus or parity error, whether the CPU was reading or writing, and also asserts the processor's bus-error pin when the error happened during a read. A failed CPU write therefore reaches the CPU only as the MC interrupt, and that interrupt is asynchronous to the store, so the interrupted program counter is not the store. The comment says "if" for the read case; the write conclusion and the asynchrony are **inferred** (the specification, section 4 page 22, agrees that unused physical addresses bus-error on reads and interrupt on writes, which is **established** for that one case).
- **Where the interrupt arrives.** On Cause IP6 (bit 14) with ExcCode 0. Linux's IP28 handler requires both for its non-fatal path and calls a bus-error exception that arrives without the interrupt "unusual". **Software expectation.**
- **Where software reads the "MC bus error" flag.** On Indigo2 (Linux's fullhouse boards) from the extended-I/O status register at `0x1fbd9900`, bit `0x20` (see [`platforms/ip22/gio-graphics-slots.md`](../../platforms/ip22/gio-graphics-slots.md), where the neighbouring HPC3 and EISA bits are listed); on Indy from the interrupt controller's error status, shifted left by 4 to land on the same bit. **Software expectation.**
- **Clearing.** Both drivers save all four registers, then write zero to the two status registers. Linux's comment calls this saving the registers and "clearing the interrupt". That the status write is what drops the interrupt line is **inferred** from the comment; the specification says only that the status registers clear on any write. NetBSD's bus-error reset also writes zero to both status words after printing all four.
- **Parity enables in driver practice.** NetBSD's attach code sets the GIO (`gpr`, `0x20`) and memory (`mpr`, `0x40`) parity-report bits and leaves the CPU-bus bit (`cpr`, `0x80`) clear; its comment says turning CPU-bus checking on "seems to cause spurious bus errors". The SysCmd bit (`cmd_par`, `0x1000`) is also a separate enable. This differs from the Indigo PROM, which sets `gpr`, `mpr`, `cpr` and `cmd_par` together on board revision 2 and later (see [what the PROM writes](#what-the-indigo-prom-writes-to-the-mc-405d)). The spurious errors are NetBSD's own report and are not reproduced anywhere on this page; whether they come from the early-R4000 SysCmd parity fault the specification notes, or from something else, is **unknown**.
- **GIO timeout enable.** Linux names `SGIMC_CCTRL1_EGIOTIMEO` (`0x10` in `cpuctrl1`); it is the `abort_en` field. Nothing new beyond the name.

### Indigo2 IMPACT10000 (IP28): filtering speculative accesses

The R10000 issues speculative loads and stores, and one that reaches an address the MC rejects raises the same interrupt and latches the same registers as a real error. Linux's IP28 handler decides after the fact whether an MC error was such a leftover, and treats it as non-fatal only when all of these hold: the exception code is 0 with Cause IP6 set; neither an HPC3 nor an EISA bus error is flagged in the extended-I/O status; `cpu_err_stat` shows exactly `addr` (`0x0400`, nothing else set) and `gio_err_stat` shows at most `time` (`0x0400`); and the error address matches neither an active HPC3 DMA descriptor pointer (`ndptr`, `cbp`) nor a virtual-DMA address. Anything else is fatal. **Software expectation.** That the hardware reports every discarded speculative access, rather than suppressing some, is **inferred** from the handler needing the filter. The same facts for the R4000 boards rest on the shorter IP22 handler and are not known to hold unchanged on IP28 (**unknown**).

### Open on the error registers

- Whether the MC interrupt is a level held until the status write, or a pulse. Settled by reading the interrupt state before and after the status write on a board.
- Whether an uncached read of an address nothing decodes returns data on the bus before the bus-error pin asserts, and what the value is. Whether the pin asserts for every CPU read error, and whether `int_en` gates it, are also unknown: read an unmapped address with `int_en` clear, then set, and see whether the CPU takes a bus-error exception or only the interrupt (the specification gives bus error on reads and an interrupt on writes, section 4 page 22, for unused physical addresses only).
- Whether `cpu_err_addr` and `gio_err_addr` hold the first or the last error when several occur before software clears them. The specification calls them the address of the last error; an overwrite on a second error is therefore expected, but no source states what a second error does to a latched address (**unknown**).

## Errata and workarounds

Revision B fixes (specification section 7, pages 56 and 57: the list of changes made in revision B, so each row is a revision A defect; **established** at specification level). Items that change what software or a model sees:

| Revision A defect | What it did |
|---|---|
| Read of an address the MC does not map during a dirty cache-line write-back | hung the machine |
| GIO memory read preempted in the read-stall state with read column set to 2 | hung the machine |
| MC register write preceded by a read with a write forthcoming | the MUX FIFO could be popped while empty and the machine hung; the kernel's `writemcreg` dummy-read workaround is for this ([access model](#access-model)) |
| Virtual DMA waiting for the GIO bus for a page-table lookup that got a grant and a preempt in the same cycle | hung and never dropped its bus request |
| CPU memory error address after a read parity error followed by a write | latched the write address |
| R4000 block write that is not part of a dirty cache miss (the cache instruction produces one) with `0x1faxxxxx` on `SysAD[31:0]` | hung the machine: the MC treated it as an MC register access and no command ever completed (item 13) |
| SYSID revision field | revision A reads 0, revision B reads 1 |

Other workarounds in shipped software, all on this page: the kernel's revision-0 paths ([revision](#revision-on-the-indigo-r4000)), parity enables only from board revision 2 because older boards write bad parity during virtual DMA through a faulty MUX ([Indigo against Indy and Indigo2](#indigo-against-indy-and-indigo2)), the 4.0.5D memory clear over the hole at `0x18000000` ([sizing](#memory-sizing-and-the-bank-registers-software-expectation)), and the kernel never reading back `gio64_arb` and the time registers because silicon can return garbage ([register notes](#register-notes-and-what-a-qtest-can-discriminate)). Whether revision C changed anything beyond SYSID is **unknown**: no revision C specification is held.

## Indigo against Indy and Indigo2

The Indigo2's per-slot `gio64_arb` bits for graphics boards, the IMPACT probe's additions and the slot map are on [the Indigo2 GIO graphics slots page](../../platforms/ip22/gio-graphics-slots.md).

The Indy and Indigo2 PROM's order of MC writes from reset to usable RAM, the bank-sizing algorithm for the rev 3 chip and a worked example are on [the Indy memory bring-up page](../../platforms/ip22/prom-memory-bringup.md).

The same chip family, but the board around it differs. Software expectation unless marked; sources are the public Indigo and Indigo2 PROM
start-up sources (the IP20 PROM source (start-up code), the IP22 PROM source (start-up code)) and kernels (the IP20 and IP22 kernel board code), and the
specification notes.

| Item | Indigo R4000 | Indy / Indigo2 |
|---|---|---|
| I/O controller | HPC1.5 (`gio64_arb.hpc_size_64` = 0, `cpuctrl1.hpc_fx` set, `hpc_little` = CPU endian: "set to 0 for HPC1") | HPC3 (width bit 1, `hpc_fx` clear). The spec calls them "HPC1.5 and HPC3" explicitly. |
| Interrupt controller | INT2, registers inside the HPC1 window; the MC takes its six lines (spec 2.8) | Other INT2 variants at other addresses (NetBSD `int.c`: separate IP22 and IP24 bases). The same six-line contract; not an MC difference. |
| GIO width | Slots and graphics 32-bit; `exp0_size_64`, `exp1_size_64`, `grx_size_64`, `*_piped` all 0 (spec notes "for Indigo this should be 0"; NetBSD refuses pipelining on this board) | Written from the HPC3 board's flags: `hpc_size_64`, `hpc_exp_size_64`, `one_gio`, `exp0_piped` for Fullhouse, with `exp1_piped` and `eisa_mst` from board revision 2, `exp1_mst`/`exp1_rt` below it; Indy: `hpc_size_64`, `one_gio`, `eisa_size_64`, `eisa_mst` |
| `gio64_arb` | The PROM leaves the reset value (`0x400`); the kernel's initial software copy is `one_gio` alone and drivers add slot bits through `setgioconfig` | The PROM and kernel write a board-revision-dependent value with the HPC 64-bit bits |
| `gio_memacc` | `0x34332` | `0x34322` (read column 2, as the specification recommends) |
| `cpuctrl1` | `0x1016` (`hpc_fx`) | `0x16` |
| EISA | None: `sysid.eisa` 0, `eisa_lock` unused, `eisa_mst` 0 | Indigo2 board only; `sysid.eisa` reads set on the Indigo2 (inferred) and, by the VINO driver's test, on the Indy (inferred). See [SYSID](#sysid-on-the-indy-and-indigo2) |
| Parity enables | Set only when board revision ≥ 2 (older boards write bad parity during virtual DMA through a faulty MUX); the PROM and the kernel do the same | All reporting enabled, with `r4k_chk_par_n` set (IRIX kernel, software expectation). NetBSD, which also covers IP22, leaves `cpr` clear (see the parity bullet above); which of the two a given guest uses is its driver's choice |
| `rpss_divider` | Reset `0x0104` kept by the PROM 4.0.5D; kernel writes `0x0101` | The PROM writes `0x0104`; kernel `0x0101` |
| Memory | Two windows, 384 MiB maximum, three groups of SIMM sockets wired of the chip's four banks (the 128 MiB bank maximum applies; [board page](../../platforms/ip20/README.md#memory)) | Same layout; the Indigo2 kernel also handles a revision 5 or later chip whose base and size units are four times larger (not an Indigo part) |
| Revisions | A, B, C | Indy and Indigo2 R4x00: 3 (C) in every log held; Indigo2 R8000 and R10000: 5 (D). Revision A is refused by the IP22 PROM and kernel. See [SYSID](#sysid-on-the-indy-and-indigo2) |

## IP12 (R3000 Indigo)

The R3000 Indigo has no MC. The board schematic for the R3000 Indigo CPU board (`032-8044-003`, 36 sheets; table of contents on sheet 2, sheet 8) lists a Processor Interface Controller (`PIC1`) with the CPU, tag,
GIO, VME and memory-bank lines (`BANK0` to `BANK2`, three banks), then memory drivers and three main-memory sheets; no MC appears (the table of contents lists a "DBC" on sheet 6, which is a "not stuffed" cache parity
debugger, not a memory controller). `established` that the board has no MC chip (published schematic, sheets 2, 6 and 8). The MC specification's change log removed R3000 support in February 1992 ("Removed R3K
support"), which agrees. The `0x1fa00000` page of that board is the `PIC1`, whose register map, bank encoding and sizing sequence are on [the PIC1 page](../pic1/README.md) (the shipped IRIX 5.3 header for the
board names it `PIC1` and places its registers there). Nothing on this page applies to it: for every register in [registers.md](registers.md), **IP12 does not use it**.

## Open

Everything below is **unknown** after the held sources; each says what would settle it. Hardware reads are a last resort and need the repository owner's approval.

- **Which MC revision each Indigo carries.** The PROM never reads `sysid`; the kernel does. One OpenBSD log of an R4000 Indigo shows revision 1; Usenet reports describe C parts. Settled by a boot capture that prints the revision, or a read of `sysid` on a real board.
- **Reset values of `cpuctrl0` bit 18 and `gio64_arb` bit 0.** Both load from the serial EEPROM at reset (specification section 2.9, page 14, for the three leading bits); what an Indigo's EEPROM holds is not in the PROM image. Settled by a read of the EEPROM contents.
- **Whether revision C changed any reset value.** The specification covers revisions A and B. Settled by a revision C specification or a read of a never-written register on a revision C board.
- **Graphics DMA block, remaining items.** Layout is settled ([graphics DMA engine](#graphics-dma-engine)); open are the meaning of the `dma_ctl` slave limit, TLB limit and cache-line fields (positions and written values are software expectation); which registers `dma_memadrd` and `dma_memadrds` load defaults into (one 12-byte line, zoom 1, stride 0, increment, host to graphics, snoop on is inferred from diagnostics); the exact `dma_count` fields (zoom count high, byte count low is inferred); whether the `dma_gio_mask` and `dma_gio_sub` replacement applies to every generated GIO address or only the start; whether a host-to-graphics transfer requires the dirty bit; the layout of an 8-byte page-table entry and of 16 KiB pages; the zoom field width (ten bits inferred); read values of `dma_stdma`, `dma_gio_adrs` and the defaults registers; reset values (no held code relies on one). Settled by the Virtual DMA Programmer's Guide the specification names (not held), or a read of never-written registers on a board.
- **What a write to a read-only offset does** (`cpu_err_addr`, `gio_err_addr`, `ref_ctr`, `sysid`, `rpss_ctr`) and what a read of an unused MC offset returns. The specification says the error status registers clear on any write and that unused regions of the physical map bus-error on reads and raise a bus-error interrupt on writes (section 4, page 22), but says nothing for unused offsets inside the MC page. Settled by an MC register read of an unused offset on a board, or the programmer's guide.
- **Whether `sysid`, `cpuctrl1` and others have unlisted bits.** Reserved bits are listed but their readback is not stated. Settled by a read of the registers on a board.
- **NT's use of 6 MiB of low memory.** The specification gives the low alias as 512 KiB, mirroring `0x08000000` to `0x0807ffff` (section 4, page 22, **established**); why Windows NT uses 6 MiB is unexplained. Settled by a trace of the NT loader's accesses on a model or board; no NT loader image is held here, so no binary read can answer it today.
- **What an access to the EISA ranges returns on the Indigo**, and whether the second and third HPC windows (`0x1fb00000`, `0x1f980000`, `0x1f900000`) answer on a stock board. Settled by a read on an empty-slot Indigo.
- **Whether a `wr_st` restart reloads `cpuctrl0.little` from the EEPROM** ([byte-order page](#cpuctrl0-byte-order-and-reset-bits)). Settled by a capture of CPUCTRL0 after a flip toward little-endian, or a register-level MC description.
- **`sysid` bit 4 on the Indy and Indigo2**, and revisions 2 and 4 ([SYSID](#sysid-on-the-indy-and-indigo2)). Settled by a read of the read-only register on an Indy and an Indigo2 (physical test, proposal required) or a boot capture that prints it.
- **Whether the graphics window is exempt from the GIO timeout** (short answers above). Settled by a read of an empty graphics window with `abort_en` set.

## Evidence check: registers, address map and sizing

Independent evidence review of commits `d6723f08` (registers and page), `f2d9873e` (address map and questions) and `b6b9bf88` (sizing checklist) on chips main.
Sources read: the MC specification (revision 1.15) pages 22 and 24 to 38; the IP20 PROM `070-8116-004` (4.0.5D) disassembled at the addresses below; NetBSD `sgimips/dev/imcreg.h`
(`07004b2a`), Linux `arch/mips/include/asm/sgi/mc.h` (v5.3 tree); the two Usenet posts by message-id; the R3000 Indigo schematic (`032-8044-003`). The 4.0.5G image and the IRIX 6.5 Indigo kernel object were not read in this review; the graphics DMA review above read both (the PROM image is held in the Library cache and the kernel's VDMA routines are `vdma.o` inside the IP20 `io.a`).

| Claim | Outcome |
|---|---|
| `cpuctrl0` bits: 16 warm restart, 17 reserved, 18 little-endian select, 19 R4000 warm reset | **Confirmed.** Specification section 5.1, pages 26 and 27; NetBSD `imcreg.h` agrees. Linux `mc.h` is wrong for 17 and 18 (it names `0x20000` little-endian and `0x40000` warm reset). The IP22 pages already used bit 16 only; the IP20 PROM page, the byte-order survey and the MC register note were corrected in the fix commit. Same bit layout holds for the Indy and Indigo2 MC (NetBSD's driver serves IP22 and IP24; the specification covers revisions A and B). |
| Bank word: 7:0 base (4 MiB units), 12:8 size code, 13 valid, 14 sub-bank; halves of `memcfg0/1` | **Confirmed**: specification section 5.12 (page 33) and the listing (`0xbfc01000`, `0xbfc010a8`). |
| Probe words `0x3f20`, `0x7f20`, `0x5fff`; readbacks `0x7f207f40`, `0x7f807fa0` | **Confirmed** by `0xbfc00a24`, `0xbfc00e78`, `0xbfc00f1c`, `0xbfc00f58`, `0xbfc00f64` to `0xbfc00ff0`; a flat model that never wraps sizes every bank 128 MiB with two sub-banks. Wrap rule corrected in detail: a wrap is all four words nonzero, not any (`0xbfc00e5c`). |
| `+0x1004` is the RPSS counter; 625-tick signed wait | **Confirmed**: `0xbfc004e8` to `0xbfc00500` (read, `addiu 0x271`, `subu`, `slt`, branch); specification section 5.21, reset divider `0x0104` is one tick per 100 ns. The PROM page called it the refresh counter in three places (fixed). |
| 4.0.5D memory-clear defect above 256 MiB | **Grade changed.** The code facts hold (fill from `0x08000000` for the whole total, `0xbfc00b28` to `0xbfc00bb8`). The failure in the Usenet report is the address test at `0xbfc02f30` (`EPC: BFC02F60`, `GioErrorAddr: 18000000`), which runs before the fill and crosses the hole first. Both posts exist, are public, and give the board, PROM `070-8116-004`, "Rev. C" controller and the 4.0.5G fix; the chip marking and the fix are user reports. 4.0.5G fix: the graphics DMA review above read the image and confirms the clamp and second run at `0xbfc00b70`–`0xbfc00c28` (software expectation). That the fix cures the 384 MiB failure rests on the poster (inferred). |
| IP12 does not use the MC | **Confirmed and upgraded** to established for the chip: the schematic has no MC, it has a `PIC1` and three memory banks. The `PIC1` is the R3000 Indigo's memory interface; its registers are on [the PIC1 page](../pic1/README.md). |
| Offsets and grades sampled against the specification | Every offset in `registers.toml` match the specification's table (page 24, big-endian addresses) including the semaphore pages, TLB pairs and `rpss_ctr`; reset values for `cpuctrl0` (`0x00100012`), `ctrld`, `rpss_divider`, `cpu_time`, `lb_time`, `lock_memory`, `cpu_memacc` (`0x01454333`) and `gio_memacc` (`0x4333`) match the reset columns. No other discrepancy found. Not checked: the kernel `mlreset` constants. |

Exposure note: a Library search for the Linux header names also returned snippets of the vendor IRIX header; the bit meanings above were settled on the specification and NetBSD alone. Later cross-checks of CPUCTRL0 and SYSID cite the vendor header as a software expectation; the specification and NetBSD stay the basis for the bit meanings.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register notes](#register-notes-and-what-a-qtest-can-discriminate); full list in [registers.md](registers.md) |
| reset values | [Register notes](#register-notes-and-what-a-qtest-can-discriminate) (Reset column); unknown ones are listed under [Open](#open) |
| bring-up sequence | [What the Indigo PROM writes to the MC](#what-the-indigo-prom-writes-to-the-mc-405d) and [reset sequence](#reset-sequence-refresh-interrupt-delivery-and-parity-specification) |
| interrupts | [Short answers](#short-answers-indigo-indy-and-indigo2) (`int_en`, VDMA done), [interrupt delivery](#reset-sequence-refresh-interrupt-delivery-and-parity-specification) and [how shipped drivers use the error registers](#how-shipped-drivers-use-the-error-registers) (Cause IP6, level or pulse open) |
| DMA and descriptor formats | [Graphics DMA engine](#graphics-dma-engine) |
| byte order | [CPUCTRL0 byte-order and reset bits](#cpuctrl0-byte-order-and-reset-bits) and [access model](#access-model) |
| error behaviour | [Short answers](#short-answers-indigo-indy-and-indigo2) (empty GIO slot, `VDMA error`), [parity](#reset-sequence-refresh-interrupt-delivery-and-parity-specification) and [how shipped drivers use the error registers](#how-shipped-drivers-use-the-error-registers) (error masks, clearing, the IP28 speculative-access filter) |
| timing and ordering | [Access model](#access-model) (store flush) and [reset sequence](#reset-sequence-refresh-interrupt-delivery-and-parity-specification) (refresh, FIFO order) |
| revision differences | [Revision on the Indigo R4000](#revision-on-the-indigo-r4000) and [Indigo against Indy and Indigo2](#indigo-against-indy-and-indigo2) |
| software expectations | [What the IRIX kernel does to the MC](#what-the-irix-kernel-does-to-the-mc-mlreset-software-expectation) and [the PROM's writes](#what-the-indigo-prom-writes-to-the-mc-405d) |
| pixel formats and arithmetic | Not applicable: the graphics DMA engine moves bytes (stride and zoom repeat bytes) and never interprets pixels, so there is no format, blend, dither or rounding; the byte rules are in [Graphics DMA engine](#graphics-dma-engine) |
| algorithms | [Memory sizing and the bank registers](#memory-sizing-and-the-bank-registers-software-expectation) (bank decode and the PROM's sizing algorithm) |
| errata and driver workarounds | [Errata and workarounds](#errata-and-workarounds) |
| board wiring | [Indigo against Indy and Indigo2](#indigo-against-indy-and-indigo2) (per-board values) and the [interrupt routing table](../../platforms/ip20/interrupts.md) |

Checklist: complete
