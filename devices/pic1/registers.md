<!-- generated from devices/pic1/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 deb3ad7d430e19d14f90d5f3bd4f6c38152bfa1f1158bada87d2efa2765844aa -->

# PIC1 processor interface controller (R3000 Indigo and Personal IRIS 4D/3x)

The memory, bus and graphics-DMA interface chip of the R3000 Indigo board family: it sits between the R3000, the three or four main-memory banks and the GIO32 bus, and replaces the MC of the R4000 Indigo. Offsets are byte offsets from physical 0x1fa00000 and name the word a big-endian CPU addresses; every register is a 32-bit word. Established means the shipped IRIX 5.3 header for the board names the item and its bits, and shipped code (the IRIX 5.3 kernel objects and field diagnostic for the board, or the 4.0.1 Rev C PROM) agrees or the code alone shows it in a whole function; inferred means a reasoned reading or a name that only the public NetBSD driver supplies; unknown means nothing held settles it. Names follow the public NetBSD sgimips driver where it has one, else are written here. Nothing was measured on a board. The prose is in devices/pic1/README.md.

Unit `pic1`, macro prefix `PIC1`.
Default source: IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `cpuctrl` | 0x0 | rw | 32 |  |  | unknown | established | IP12.h CPU_CONFIG and CONFIG_* (names and meanings); PROM 4.0.1C 0xbfc00230-0xbfc002d4, 0xbfc00730-0xbfc00884, 0xbfc0a720-0xbfc0a7f8, 0xbfc05f30, 0xbfc05f80; kernel.o mlreset 0x2624; gr2_init.o Gr2Reset; light_init.o lightInit; light.o lg1_init; IRIX 5.3 field diagnostic 0x800bcd90 |
| `mode` | 0x4 | r | 32 |  |  | unknown | established | IP12.h SYS_MODE and MODE_* (read-only, named RSTCONFIG); PROM 0xbfc15a20 (read, low byte kept); IRIX 5.3 field diagnostic 0x800a5278 (read, low byte kept) |
| `sysid` | 0x8 | r | 32 |  |  | unknown | established | IP12.h SYSID and SID_* (read-only); kernel.o fp_find 0x39c0; PROM 0xbfc0a840 and 0xbfc00f48 (revision), 0xbfc06ea4 (DMA done poll); gr2_init.o _Gr2ProbeChipRev; light_init.o lightInitInfo; gr2_dma.o _Gr2DMAtrigger |
| `memcfg0` | 0x10000 | rw | 32 |  |  | unknown | established | IP12.h MEM_CONF_ADDR0, MCF_*; kernel.o bank helpers 0x240c, 0x2444, 0x2468, szmem 0x257c, addr_to_bank 0x24e8; PROM 0xbfc00730-0xbfc00c54 (probe, place, read), 0xbfc00c7c (top of memory), 0xbfc00bd8 (write one bank) |
| `memcfg1` | 0x10004 | rw | 32 |  |  | unknown | established | IP12.h MEM_CONF_ADDR1; same code as memcfg0 |
| `refresh_timer` | 0x10100 | w | 32 |  |  | unknown | inferred | IP12.h WRITEONLY_REFRESH_TIMER (write-only); NetBSD picreg.h |
| `parity_error` | 0x10200 | r | 32 |  |  | unknown | established | IP12.h PAR_ERR_ADDR and PAR_*; PROM 0xbfc0e9d4 (read, low byte saved) and decode 0xbfc1f6f0-0xbfc1f920 with the %R name table at 0xbfc37b98; kernel.o dobuserre 0x35c4, log_perr 0x349c, wd93dma_flush 0x42e0 |
| `parity_addr_cpu` | 0x10204 | r | 32 |  |  | unknown | inferred | IP12.h CPU_PAR_ADDR (read-only); kernel.o dobuserre 0x35c4 and log_perr 0x349c (shifts the value left by 22 before looking up a bank); PROM 0xbfc0ea3c and 0xbfc1f7b4 (prints the raw word) |
| `parity_addr_dma` | 0x10208 | r | 32 |  |  | unknown | inferred | IP12.h DMA_PAR_ADDR (read-only, 'DMA slave parity error address'); PROM 0xbfc1f7d4-0xbfc1f820 (HPC1 case splits the word), 0xbfc0ea4c; kernel.o dobuserre prints it raw as 'DMA addr', wd93dma_flush 0x42e0 reads it and shifts it left 22 |
| `parity_clear` | 0x10210 | w | 32 |  |  | unknown | established | IP12.h PAR_CL_ADDR (write strobe); kernel.o mlreset 0x2624, dobuserre (byte store), baerror 0x8bd0, badaddr_val 0x8838, hpcplp.o plp_stop_dma; PROM 0xbfc00250, 0xbfc00274, 0xbfc00408, 0xbfc0ea64 |
| `gio_slot0` | 0x20000 | rw | 32 |  |  | unknown | established | IP12.h GIO_SLOT0_ADDR, GIO_CONFIG_SLAVE and GIO_CONFIG_LONG; kernel.o setgioconfig 0x2be8 (raw store of the argument); IRIX 5.3 field diagnostic 0x800ad8c0 (two-bit pattern test); GIO bus specification 1.1 section 2.11.2 |
| `gio_slot1` | 0x20004 | rw | 32 |  |  | unknown | established | IP12.h GIO_SLOT1_ADDR; kernel.o setgioconfig 0x2c0c; diagnostic 0x800ad8c0 |
| `gio_burst` | 0x20008 | rw | 32 |  |  | unknown | established | IP12.h GIO_BURST_ADDR and GDMA_BURST_DEFAULT; PROM 0xbfc00f1c and 0xbfc0a73c (write 1); kernel.o intrnorm 0x776c and the VEC_int path 0x7b88; IRIX 5.3 field diagnostic 0x800ad7f0 (eight-bit pattern test) |
| `gio_delay` | 0x2000c | rw | 32 |  |  | unknown | established | IP12.h GIO_DELAY_ADDR and GDMA_DELAY_DEFAULT; PROM 0xbfc00f24 and 0xbfc0a74c (write 0xf2); kernel.o intrnorm 0x776c and 0x7ba4; IRIX 5.3 field diagnostic 0x800ad7f0 |
| `tw_trig` | 0x70000 | w | 32 |  |  | unknown | inferred | IP12.h TW_TRIG_ADDR ('3-way transfer trigger data'); no held code writes it |
| `tw_status` | 0x80000 | r | 32 |  |  | unknown | inferred | IP12.h TW_STATUS_ADDR (read-only); no held code reads it |
| `tw_start` | 0x80004 | r | 32 |  |  | unknown | inferred | IP12.h TW_START_ADDR (read-only); no held code reads it |
| `tw_mask` | 0x80008 | rw | 32 |  |  | unknown | inferred | IP12.h TW_MASK_ADDR; IRIX 5.3 field diagnostic 0x800ad6e0-0x800ad790 (word pattern test of three registers it calls the graphics DMA channel registers) |
| `tw_subs` | 0x8000c | rw | 32 |  |  | unknown | inferred | IP12.h TW_SUBS_ADDR; diagnostic 0x800ad6e0 |
| `vme_rmw` | 0x90000 | r | 8 |  |  | unknown | established | IP12.h VME_RMW_ADDR (write strobe: causes a read-modify-write cycle with the next read and write); kernel.o orw_rmw/orh_rmw/orb_rmw/andw_rmw/andh_rmw/andb_rmw 0x98c0-0x99c4; IRIX 5.3 field diagnostic (six byte reads) |
| `dabr` | 0xa0000 | rw | 32 |  |  | unknown | established | IP12.h GDMA_DABR_PHYS (descriptor array base register); PROM 0xbfc06e64-0xbfc06ec0; gr2_dma.o _Gr2DMAtrigger 0xa60; light_dma.o Lg1PixelDma; gr1_dma.o Gr1PixelDma; IRIX 5.3 field diagnostic 0x800adc20-0x800ae004 (Pic1 DMA and Pic1 Stride DMA tests) |
| `gdma_bufadr` | 0xa0004 | r | 32 |  |  | unknown | inferred | IP12.h GDMA_BUFADR_PHYS (read-only: 'buffer address register') |
| `gdma_buflen` | 0xa0008 | r | 32 |  |  | unknown | inferred | IP12.h GDMA_BUFLEN_PHYS and the GDMA_* mode, line increment, last and full-page bits (read-only) |
| `gdma_dest` | 0xa000c | r | 32 |  |  | unknown | inferred | IP12.h GDMA_DEST_PHYS ('graphics operand address', read-only) |
| `gdma_stride` | 0xa0010 | r | 32 |  |  | unknown | inferred | IP12.h GDMA_STRIDE_PHYS ('stride/line count', read-only); lg1multistride in the IRIX 5.3 LG1 driver (stride in the upper half-word, line count minus one in the lower) |
| `gdma_nextdesc` | 0xa0014 | r | 32 |  |  | unknown | inferred | IP12.h GDMA_NEXTDESC (read-only) |
| `gdma_start` | 0xa0100 | w | 32 |  |  | unknown | established | IP12.h GDMA_START_PHYS (write strobe); as dabr |

### Register `cpuctrl`

Board control word. Software changes single bits by read-modify-write and follows every store with a dummy read of this register (the PROM, kernel and diagnostics all do), which a model may take as a write-buffer flush. The PROM's first store is the whole word 0x0c00. Meanings are the shipped header's comments, which the code agrees with where it uses a bit; the fields say what only the header or NetBSD supplies. Reset value unknown: the first PROM store is a whole-word write and no read precedes it. A qtest can discriminate: write 0x0c00 then read back, set and clear bit 10, and the bit 15 low-then-high pulse.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `gfx_reset_n` | established |  | IP12.h CPU_CONFIG and CONFIG_* (names and meanings); PROM 4.0.1C 0xbfc00230-0xbfc002d4, 0xbfc00730-0xbfc00884, 0xbfc0a720-0xbfc0a7f8, 0xbfc05f30, 0xbfc05f80; kernel.o mlreset 0x2624; gr2_init.o Gr2Reset; light_init.o lightInit; light.o lg1_init; IRIX 5.3 field diagnostic 0x800bcd90 | Reset the graphics subsystem (header). The code drives it active low: clear, wait 5 to 10 microseconds, set. It drives the schematic's GFX.RST line on sheet 8. |
| 14 | `wdog` | established |  | IP12.h CPU_CONFIG and CONFIG_* (names and meanings); PROM 4.0.1C 0xbfc00230-0xbfc002d4, 0xbfc00730-0xbfc00884, 0xbfc0a720-0xbfc0a7f8, 0xbfc05f30, 0xbfc05f80; kernel.o mlreset 0x2624; gr2_init.o Gr2Reset; light_init.o lightInit; light.o lg1_init; IRIX 5.3 field diagnostic 0x800bcd90 | Enable the watchdog timeout (header). No held shipped software sets it. The public NetBSD driver sets it at attach and services the watchdog by clearing and re-setting it, so a model should treat a clear-then-set as a restart of the timer (public driver, not code held here). What it does on expiry and the period are unknown. |
| 13 | `wpr` | established |  | IP12.h CPU_CONFIG and CONFIG_* (names and meanings); PROM 4.0.1C 0xbfc00230-0xbfc002d4, 0xbfc00730-0xbfc00884, 0xbfc0a720-0xbfc0a7f8, 0xbfc05f30, 0xbfc05f80; kernel.o mlreset 0x2624; gr2_init.o Gr2Reset; light_init.o lightInit; light.o lg1_init; IRIX 5.3 field diagnostic 0x800bcd90 | Write bad parity. The diagnostic's parity test ORs it in, does one byte, half-word or word store, and restores the old value. The next read of that location, with mpr set, must report a parity error in parity_error. |
| 12 | `vmearb` | established |  | IP12.h CPU_CONFIG and CONFIG_* (names and meanings); PROM 4.0.1C 0xbfc00230-0xbfc002d4, 0xbfc00730-0xbfc00884, 0xbfc0a720-0xbfc0a7f8, 0xbfc05f30, 0xbfc05f80; kernel.o mlreset 0x2624; gr2_init.o Gr2Reset; light_init.o lightInit; light.o lg1_init; IRIX 5.3 field diagnostic 0x800bcd90 | Enable the VME arbiter (header). The PROM clears it on the Indigo (board id bit 15 set) and sets it only for a Personal IRIS board of revision 2 whose sysid.rev is 1. |
| 11 | `slave` | established |  | IP12.h CPU_CONFIG and CONFIG_* (names and meanings); PROM 4.0.1C 0xbfc00230-0xbfc002d4, 0xbfc00730-0xbfc00884, 0xbfc0a720-0xbfc0a7f8, 0xbfc05f30, 0xbfc05f80; kernel.o mlreset 0x2624; gr2_init.o Gr2Reset; light_init.o lightInit; light.o lg1_init; IRIX 5.3 field diagnostic 0x800bcd90 | Allow slave accesses to the board (header). The first PROM store (0x0c00) sets it with mpr; the kernel and diagnostics never write it. |
| 10 | `mpr` | established |  | IP12.h CPU_CONFIG and CONFIG_* (names and meanings); PROM 4.0.1C 0xbfc00230-0xbfc002d4, 0xbfc00730-0xbfc00884, 0xbfc0a720-0xbfc0a7f8, 0xbfc05f30, 0xbfc05f80; kernel.o mlreset 0x2624; gr2_init.o Gr2Reset; light_init.o lightInit; light.o lg1_init; IRIX 5.3 field diagnostic 0x800bcd90 | Parity check on memory reads. The PROM clears it while it sizes and tests memory and sets it afterwards; mlreset sets it; the diagnostics set it for parity tests. |
| 9 | `sysreset` | established |  | IP12.h CPU_CONFIG and CONFIG_* (names and meanings); PROM 4.0.1C 0xbfc00230-0xbfc002d4, 0xbfc00730-0xbfc00884, 0xbfc0a720-0xbfc0a7f8, 0xbfc05f30, 0xbfc05f80; kernel.o mlreset 0x2624; gr2_init.o Gr2Reset; light_init.o lightInit; light.o lg1_init; IRIX 5.3 field diagnostic 0x800bcd90 | Drive the VME SYSRESET line, which the header says will reset the CPU. The PROM writes 0x200 to the whole register in an endless loop after a failed first probe. |
| 8 | `gr2_mode` | established |  | IP12.h CPU_CONFIG and CONFIG_* (names and meanings); PROM 4.0.1C 0xbfc00230-0xbfc002d4, 0xbfc00730-0xbfc00884, 0xbfc0a720-0xbfc0a7f8, 0xbfc05f30, 0xbfc05f80; kernel.o mlreset 0x2624; gr2_init.o Gr2Reset; light_init.o lightInit; light.o lg1_init; IRIX 5.3 field diagnostic 0x800bcd90 | GR2 GIO bus mode (header). The PROM sets it when INT2 local 1 status bit 1 (the board's GR1 mode input) reads zero; nothing else sets it. |
| 7 | `fast_refresh_old` | established |  | IP12.h CPU_CONFIG and CONFIG_* (names and meanings); PROM 4.0.1C 0xbfc00230-0xbfc002d4, 0xbfc00730-0xbfc00884, 0xbfc0a720-0xbfc0a7f8, 0xbfc05f30, 0xbfc05f80; kernel.o mlreset 0x2624; gr2_init.o Gr2Reset; light_init.o lightInit; light.o lg1_init; IRIX 5.3 field diagnostic 0x800bcd90 | Bit 7 has two header names: disable VME bus error, and the refresh-rate bit for chips older than the 1.5 revision (revision B or earlier). The PROM sets bit 7 instead of bit 6 when sysid.rev is 1, which supports the refresh reading. |
| 6 | `fast_refresh` | established |  | IP12.h CPU_CONFIG and CONFIG_* (names and meanings); PROM 4.0.1C 0xbfc00230-0xbfc002d4, 0xbfc00730-0xbfc00884, 0xbfc0a720-0xbfc0a7f8, 0xbfc05f30, 0xbfc05f80; kernel.o mlreset 0x2624; gr2_init.o Gr2Reset; light_init.o lightInit; light.o lg1_init; IRIX 5.3 field diagnostic 0x800bcd90 | Fast refresh, for a GIO clock of 33 MHz or more (header). The PROM sets it when sysid.rev is 2; lg1_init sets it for rev 2 or later when fewer than two LG1 boards are present and clears it otherwise. |
| 5 | `gdma_sync` | established |  | IP12.h CPU_CONFIG and CONFIG_* (names and meanings); PROM 4.0.1C 0xbfc00230-0xbfc002d4, 0xbfc00730-0xbfc00884, 0xbfc0a720-0xbfc0a7f8, 0xbfc05f30, 0xbfc05f80; kernel.o mlreset 0x2624; gr2_init.o Gr2Reset; light_init.o lightInit; light.o lg1_init; IRIX 5.3 field diagnostic 0x800bcd90 | Graphics DMA sync enable (header). The PROM sets or clears it from an argument; lg1_init clears it after its set-up; the diagnostic sets and clears it. The effect beyond the name is unknown. |
| 4 | `gdma_intr` | established |  | IP12.h CPU_CONFIG and CONFIG_* (names and meanings); PROM 4.0.1C 0xbfc00230-0xbfc002d4, 0xbfc00730-0xbfc00884, 0xbfc0a720-0xbfc0a7f8, 0xbfc05f30, 0xbfc05f80; kernel.o mlreset 0x2624; gr2_init.o Gr2Reset; light_init.o lightInit; light.o lg1_init; IRIX 5.3 field diagnostic 0x800bcd90 | Graphics DMA complete interrupt enable (header). The diagnostic sets it before a DMA start; the PROM and the IRIX kernel never do, because they poll sysid. |
| 3 | `ibrefill` | established |  | IP12.h CPU_CONFIG and CONFIG_* (names and meanings); PROM 4.0.1C 0xbfc00230-0xbfc002d4, 0xbfc00730-0xbfc00884, 0xbfc0a720-0xbfc0a7f8, 0xbfc05f30, 0xbfc05f80; kernel.o mlreset 0x2624; gr2_init.o Gr2Reset; light_init.o lightInit; light.o lg1_init; IRIX 5.3 field diagnostic 0x800bcd90 | Enable instruction block refill (header). Set together with dbrefill. |
| 2 | `dbrefill` | established |  | IP12.h CPU_CONFIG and CONFIG_* (names and meanings); PROM 4.0.1C 0xbfc00230-0xbfc002d4, 0xbfc00730-0xbfc00884, 0xbfc0a720-0xbfc0a7f8, 0xbfc05f30, 0xbfc05f80; kernel.o mlreset 0x2624; gr2_init.o Gr2Reset; light_init.o lightInit; light.o lg1_init; IRIX 5.3 field diagnostic 0x800bcd90 | Enable data block refill (header). Set by the PROM with bit 1 and bit 3. |
| 1 | `bigendian` | established |  | IP12.h CPU_CONFIG and CONFIG_* (names and meanings); PROM 4.0.1C 0xbfc00230-0xbfc002d4, 0xbfc00730-0xbfc00884, 0xbfc0a720-0xbfc0a7f8, 0xbfc05f30, 0xbfc05f80; kernel.o mlreset 0x2624; gr2_init.o Gr2Reset; light_init.o lightInit; light.o lg1_init; IRIX 5.3 field diagnostic 0x800bcd90 | Endianness. The PROM ORs 0xe (this bit, dbrefill and ibrefill) into the word. |
| 0 | `refresh` | established |  | IP12.h CPU_CONFIG and CONFIG_* (names and meanings); PROM 4.0.1C 0xbfc00230-0xbfc002d4, 0xbfc00730-0xbfc00884, 0xbfc0a720-0xbfc0a7f8, 0xbfc05f30, 0xbfc05f80; kernel.o mlreset 0x2624; gr2_init.o Gr2Reset; light_init.o lightInit; light.o lg1_init; IRIX 5.3 field diagnostic 0x800bcd90 | Refresh enable. The PROM sets it when sysid.rev is non-zero; the diagnostic sets it with gdma_intr around a graphics DMA test. |

### Register `mode`

System mode, which the header calls the reset configuration register and marks read-only: block sizes and cache options of the R3000, presumably strapped at reset. Only the low eight bits are used. No held software writes it; the PROM reads it once to print it and the diagnostic saves it. A qtest can discriminate: a word read returns without a bus error and a write does not change it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `busdrive` | established |  | IP12.h SYS_MODE and MODE_* (read-only, named RSTCONFIG); PROM 0xbfc15a20 (read, low byte kept); IRIX 5.3 field diagnostic 0x800a5278 (read, low byte kept) | Bus drive on. |
| 6 | `storepartial` | established |  | IP12.h SYS_MODE and MODE_* (read-only, named RSTCONFIG); PROM 0xbfc15a20 (read, low byte kept); IRIX 5.3 field diagnostic 0x800a5278 (read, low byte kept) | Store partial enabled. |
| 5 | `nocache` | established |  | IP12.h SYS_MODE and MODE_* (read-only, named RSTCONFIG); PROM 0xbfc15a20 (read, low byte kept); IRIX 5.3 field diagnostic 0x800a5278 (read, low byte kept) | No cache mode. |
| 4 | `istream` | established |  | IP12.h SYS_MODE and MODE_* (read-only, named RSTCONFIG); PROM 0xbfc15a20 (read, low byte kept); IRIX 5.3 field diagnostic 0x800a5278 (read, low byte kept) | Instruction streaming enabled. |
| 3:2 | `ibsiz` | established |  | IP12.h SYS_MODE and MODE_* (read-only, named RSTCONFIG); PROM 0xbfc15a20 (read, low byte kept); IRIX 5.3 field diagnostic 0x800a5278 (read, low byte kept) | Instruction block size. |
| 1:0 | `dbsiz` | established |  | IP12.h SYS_MODE and MODE_* (read-only, named RSTCONFIG); PROM 0xbfc15a20 (read, low byte kept); IRIX 5.3 field diagnostic 0x800a5278 (read, low byte kept) | Data block size. |

### Register `sysid`

Status and chip identity. Bit 0 is the R3010's FPPRES- pin level (set means no FPU); bit 2 flags a graphics DMA error; bit 3 is the graphics DMA done flag; bit 5 is set during a VME read-modify-write; bits 8:6 are the chip revision that the PROM and IRIX copy into their hardware inventory. Other bits are unknown. A qtest can discriminate: a word read returns a stable revision field, and bit 3 rises after a write to gdma_start.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8:6 | `rev` | established |  | IP12.h SYSID and SID_* (read-only); kernel.o fp_find 0x39c0; PROM 0xbfc0a840 and 0xbfc00f48 (revision), 0xbfc06ea4 (DMA done poll); gr2_init.o _Gr2ProbeChipRev; light_init.o lightInitInfo; gr2_dma.o _Gr2DMAtrigger | Chip revision, extracted as (word >> 6) & 7 by the PROM, the GR2 and LG1 drivers and the diagnostic; the header names the three bits. NetBSD prints a letter, 64 plus the field. |
| 5 | `vme_rmw` | inferred |  | IP12.h SYSID and SID_* (read-only); kernel.o fp_find 0x39c0; PROM 0xbfc0a840 and 0xbfc00f48 (revision), 0xbfc06ea4 (DMA done poll); gr2_init.o _Gr2ProbeChipRev; light_init.o lightInitInfo; gr2_dma.o _Gr2DMAtrigger | Asserted during a VME read-modify-write (header, bit 5). NetBSD gives bit 4 for this. No held code reads the bit, so neither position is tested by software; the header is the shipped definition and is taken over the public driver. |
| 3 | `gdma_done` | established |  | IP12.h SYSID and SID_* (read-only); kernel.o fp_find 0x39c0; PROM 0xbfc0a840 and 0xbfc00f48 (revision), 0xbfc06ea4 (DMA done poll); gr2_init.o _Gr2ProbeChipRev; light_init.o lightInitInfo; gr2_dma.o _Gr2DMAtrigger | Asserted at the end of a graphics DMA (header). The PROM, kernel graphics drivers and diagnostics start a DMA and poll this bit for set: the PROM up to 100 times with a delay call between polls, the GR2 driver up to 500001 times one microsecond apart, the LG1 driver up to 50000. Whether it clears itself on the next start or by a write to parity_clear is unknown. |
| 2 | `gdma_err` | established |  | IP12.h SYSID and SID_* (read-only); kernel.o fp_find 0x39c0; PROM 0xbfc0a840 and 0xbfc00f48 (revision), 0xbfc06ea4 (DMA done poll); gr2_init.o _Gr2ProbeChipRev; light_init.o lightInitInfo; gr2_dma.o _Gr2DMAtrigger | Error in graphics DMA (header). No held software reads it; software polls bit 3 only. |
| 0 | `fp_pin` | established |  | IP12.h SYSID and SID_* (read-only); kernel.o fp_find 0x39c0; PROM 0xbfc0a840 and 0xbfc00f48 (revision), 0xbfc06ea4 (DMA done poll); gr2_init.o _Gr2ProbeChipRev; light_init.o lightInitInfo; gr2_dma.o _Gr2DMAtrigger | The R3010 FPPRES- pin level, so set means no FPU. The header comment says 'FP coprocessor present', which the code contradicts: the IRIX 5.3 kernel's fp_find (address 0x39c0 in the kernel object) reads the FPU implementation register only when the bit is clear and records no FPU when it is set, and the field diagnostic (0x800abd20, 0x800b3ee4) enables coprocessor 1 in Status only when the bit is clear. Established from two shipped programs; the active-low pin name on schematic sheet 8 agrees. Not measured on a board. |

### Register `memcfg0`

Configuration of banks 0 and 1. The high half is bank 0 and the low half bank 1 (kernel helper 0x240c: for bank n it reads memcfg0 for n < 2, memcfg1 otherwise, and shifts right 16 when n is even). Each half is a bank descriptor: bits 5:0 the bank's base address in 4 MiB units, bits 11:8 the size minus one in 4 MiB units (the header's size codes 0, 1, 3, 7 and 0xf are 4, 8, 16, 32 and 64 MiB), other bits not used by software (the PROM masks them with 0xf3f). A half equal to 0x3f is the header's 'bad module' word, no memory. The IRIX helpers also treat a bank other than 0 whose base equals bank 0's as empty. Writes are whole-word read-modify-write followed by a dummy read of cpuctrl. A qtest can discriminate: write 0x0f000f10 and read it back, then check that an access at 64 MiB reaches bank 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:24 | `bank0_size` | established |  | IP12.h MEM_CONF_ADDR0, MCF_*; kernel.o bank helpers 0x240c, 0x2444, 0x2468, szmem 0x257c, addr_to_bank 0x24e8; PROM 0xbfc00730-0xbfc00c54 (probe, place, read), 0xbfc00c7c (top of memory), 0xbfc00bd8 (write one bank) | Bank 0 size minus one, 4 MiB units. |
| 21:16 | `bank0_addr` | established |  | IP12.h MEM_CONF_ADDR0, MCF_*; kernel.o bank helpers 0x240c, 0x2444, 0x2468, szmem 0x257c, addr_to_bank 0x24e8; PROM 0xbfc00730-0xbfc00c54 (probe, place, read), 0xbfc00c7c (top of memory), 0xbfc00bd8 (write one bank) | Bank 0 base, 4 MiB units. |
| 11:8 | `bank1_size` | established |  | IP12.h MEM_CONF_ADDR0, MCF_*; kernel.o bank helpers 0x240c, 0x2444, 0x2468, szmem 0x257c, addr_to_bank 0x24e8; PROM 0xbfc00730-0xbfc00c54 (probe, place, read), 0xbfc00c7c (top of memory), 0xbfc00bd8 (write one bank) | Bank 1 size minus one, 4 MiB units. |
| 5:0 | `bank1_addr` | established |  | IP12.h MEM_CONF_ADDR0, MCF_*; kernel.o bank helpers 0x240c, 0x2444, 0x2468, szmem 0x257c, addr_to_bank 0x24e8; PROM 0xbfc00730-0xbfc00c54 (probe, place, read), 0xbfc00c7c (top of memory), 0xbfc00bd8 (write one bank) | Bank 1 base, 4 MiB units. |

### Register `memcfg1`

Configuration of banks 2 (high half) and 3 (low half), same layout as memcfg0. The HP-1 board wires only three banks (schematic sheets 10 to 12; the bank 3 select on sheet 8 has no net drawn), but the PROM and kernel size all four and the IRIX diagnostic prints four.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:24 | `bank2_size` | established |  | IP12.h MEM_CONF_ADDR1; same code as memcfg0 | Bank 2 size minus one, 4 MiB units. |
| 21:16 | `bank2_addr` | established |  | IP12.h MEM_CONF_ADDR1; same code as memcfg0 | Bank 2 base, 4 MiB units. |
| 11:8 | `bank3_size` | established |  | IP12.h MEM_CONF_ADDR1; same code as memcfg0 | Bank 3 size minus one, 4 MiB units. |
| 5:0 | `bank3_addr` | established |  | IP12.h MEM_CONF_ADDR1; same code as memcfg0 | Bank 3 base, 4 MiB units. |

### Register `refresh_timer`

A write-only refresh timer, in the header and NetBSD. No held PROM, kernel or diagnostic writes it, so the value and effect are unknown; software relies on cpuctrl.refresh and the fast-refresh bits instead.

### Register `parity_error`

Latched cause of a memory parity or bus error. Only the low byte is used (the header's mask is 0xff; the PROM stores it with a byte store). Bits 3:0 say which master saw the error and bits 7:4 which byte lane; the address registers below are latched with it. The register stays set until a write to parity_clear. A qtest can discriminate: after a bad-parity write (cpuctrl bit 13) and a read with cpuctrl bit 10 set, a bit in 3:0 and a lane bit rise and parity_addr_cpu is non-zero, and a write to parity_clear drops them.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `byte0` | established |  | IP12.h PAR_ERR_ADDR and PAR_*; PROM 0xbfc0e9d4 (read, low byte saved) and decode 0xbfc1f6f0-0xbfc1f920 with the %R name table at 0xbfc37b98; kernel.o dobuserre 0x35c4, log_perr 0x349c, wd93dma_flush 0x42e0 | Parity error in byte 0; SIMM lane digit 4. |
| 6 | `byte1` | established |  | IP12.h PAR_ERR_ADDR and PAR_*; PROM 0xbfc0e9d4 (read, low byte saved) and decode 0xbfc1f6f0-0xbfc1f920 with the %R name table at 0xbfc37b98; kernel.o dobuserre 0x35c4, log_perr 0x349c, wd93dma_flush 0x42e0 | Parity error in byte 1; SIMM lane digit 3. |
| 5 | `byte2` | established |  | IP12.h PAR_ERR_ADDR and PAR_*; PROM 0xbfc0e9d4 (read, low byte saved) and decode 0xbfc1f6f0-0xbfc1f920 with the %R name table at 0xbfc37b98; kernel.o dobuserre 0x35c4, log_perr 0x349c, wd93dma_flush 0x42e0 | Parity error in byte 2; SIMM lane digit 2. |
| 4 | `byte3` | established |  | IP12.h PAR_ERR_ADDR and PAR_*; PROM 0xbfc0e9d4 (read, low byte saved) and decode 0xbfc1f6f0-0xbfc1f920 with the %R name table at 0xbfc37b98; kernel.o dobuserre 0x35c4, log_perr 0x349c, wd93dma_flush 0x42e0 | Parity error in byte 3 (header). IRIX names the failing SIMM from this bit with the lane digit 1, and the PROM prints 'Check or replace: SIMM %c1'. |
| 3 | `vme` | established |  | IP12.h PAR_ERR_ADDR and PAR_*; PROM 0xbfc0e9d4 (read, low byte saved) and decode 0xbfc1f6f0-0xbfc1f920 with the %R name table at 0xbfc37b98; kernel.o dobuserre 0x35c4, log_perr 0x349c, wd93dma_flush 0x42e0 | VME-generated parity error (a Personal IRIS bit). |
| 2 | `cpu` | established |  | IP12.h PAR_ERR_ADDR and PAR_*; PROM 0xbfc0e9d4 (read, low byte saved) and decode 0xbfc1f6f0-0xbfc1f920 with the %R name table at 0xbfc37b98; kernel.o dobuserre 0x35c4, log_perr 0x349c, wd93dma_flush 0x42e0 | CPU-generated parity error. IRIX reports 'Parity Error' for this bit and 'Bus Error' for the others. |
| 1 | `dma` | established |  | IP12.h PAR_ERR_ADDR and PAR_*; PROM 0xbfc0e9d4 (read, low byte saved) and decode 0xbfc1f6f0-0xbfc1f920 with the %R name table at 0xbfc37b98; kernel.o dobuserre 0x35c4, log_perr 0x349c, wd93dma_flush 0x42e0 | DMA-generated parity error: a master other than the CPU and graphics DMA, in practice the HPC1. The PROM dump prints it as 'HPC1 parity error: address, device'; wd93dma_flush tests it when the chip revision is non-zero. |
| 0 | `gdma` | established |  | IP12.h PAR_ERR_ADDR and PAR_*; PROM 0xbfc0e9d4 (read, low byte saved) and decode 0xbfc1f6f0-0xbfc1f920 with the %R name table at 0xbfc37b98; kernel.o dobuserre 0x35c4, log_perr 0x349c, wd93dma_flush 0x42e0 | Graphics DMA parity error (header; the PROM's name table calls it GDMA). |

### Register `parity_addr_cpu`

Address latched with a CPU error. IRIX treats the word as the physical address of a 4 MiB unit: it shifts it left 22 bits to find the bank, prints the range from that to that plus 0x3fffff, and so prints 'Physical Addresses 0x%x and 0x%x'. The PROM prints the raw word as an address. The two uses disagree about whether the low 22 bits are present; this register is graded inferred for that reason, and the first reading (a 4 MiB unit) is the kernel's.

### Register `parity_addr_dma`

Address latched with a DMA error. For the HPC1 case the PROM prints bits 27:0 as the address and bits 31:28 as the 'device' number. IRIX instead shifts the whole word left 22 bits, as it does for parity_addr_cpu, which drops bits 31:10 and so cannot also be reading a 28-bit address. The two readings conflict; see parity_addr_cpu.

### Register `parity_clear`

Any write clears parity_error and the latched addresses (the header calls the address a write strobe). Both a word store of zero and a byte store of zero are used. The PROM, the kernel's bus-error paths, the badaddr and wbadaddr probes and the diagnostics write zero here before and after an access that may fail, followed by a dummy read of cpuctrl. Whether the same write drops a pending INT5 request is not shown by any code: the kernel's wait-for-interrupt test (0x2794) writes this register first and then polls Cause bit 15 for up to 100 rounds. A qtest can discriminate: the write drops parity_error.

### Register `gio_slot0`

GIO slot 0 arbitration configuration (the register the GIO specification names as Slot 0's, physical 0x1FA20000). The kernel's setgioconfig stores its argument unmodified; the diagnostic writes patterns and reads them back through a mask of 3, so exactly bits 1:0 are implemented. Bit 0 marks a slave-only board and bit 1 a long-burst board (clear means real-time), per the shipped header's flag values; NetBSD and the specification's own setgioconfig text say the same. The specification's figure 2-15 has the opposite sense for bit 1 (1 means real-time) and calls bit 0 unused, which the other three sources contradict. A qtest can discriminate: write 3 and read 3, write 0xfffffffc and read 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `long_burst` | established |  | IP12.h GIO_SLOT0_ADDR, GIO_CONFIG_SLAVE and GIO_CONFIG_LONG; kernel.o setgioconfig 0x2be8 (raw store of the argument); IRIX 5.3 field diagnostic 0x800ad8c0 (two-bit pattern test); GIO bus specification 1.1 section 2.11.2 | Device is a long-burst device; clear is real-time. The specification's figure says the reverse. |
| 0 | `slave_only` | established |  | IP12.h GIO_SLOT0_ADDR, GIO_CONFIG_SLAVE and GIO_CONFIG_LONG; kernel.o setgioconfig 0x2be8 (raw store of the argument); IRIX 5.3 field diagnostic 0x800ad8c0 (two-bit pattern test); GIO bus specification 1.1 section 2.11.2 | Configure the slot as slave only. |

### Register `gio_slot1`

GIO slot 1 arbitration configuration, same two bits as gio_slot0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `long_burst` | established |  | IP12.h GIO_SLOT1_ADDR; kernel.o setgioconfig 0x2c0c; diagnostic 0x800ad8c0 | As gio_slot0. |
| 0 | `slave_only` | established |  | IP12.h GIO_SLOT1_ADDR; kernel.o setgioconfig 0x2c0c; diagnostic 0x800ad8c0 | As gio_slot0. |

### Register `gio_burst`

GIO arbiter burst register: the length of a long-burst bus tenure. The header gives the period as the complement of the register value times 150 ns and quotes 38.4 microseconds for the default of 1. Eight bits are implemented and read back (the diagnostic tests through a mask of 0xff); that is established, the 150 ns unit is inferred (see GIO_PERIOD_STEP_NS). Values written: the PROM writes 1; the IRIX kernel writes the dma_burst variable (initially 0x5f) when it leaves the interrupt path and i_dma_burst on interrupt entry; the diagnostic writes 0xfd. Every write is followed by a dummy read of cpuctrl. A qtest can discriminate: write 0xa5 and read 0xa5.

### Register `gio_delay`

GIO arbiter delay register: the period for which the bus is granted back to real-time devices (the header's 'bus grant period', 2 microseconds for the default 0xf2), in the same 150 ns units as gio_burst (the unit is inferred, see GIO_PERIOD_STEP_NS). Same width and test. Values written: the PROM 0xf2; the IRIX dma_delay variable (initially 0xf0), which mlreset also copies into i_dma_burst; i_dma_delay, which mlreset sets to dma_burst or, on a VME-based board (board id bit 15 clear and board revision 7 or more), to 0xaf.

### Register `tw_trig`

Trigger data for the 'three-way' transfer, a facility the header lists beside the graphics DMA and no held code uses; schematic sheet 8 has the pins CPU.3WAY- and GATED.3WAY-. Left inferred: only the header's names exist.

### Register `tw_status`

Three-way transfer status, read-only. The header defines bit 31 as arm (active high) and bit 29 as start address valid, without saying which register carries them.

### Register `tw_start`

Three-way transfer start address, read-only.

### Register `tw_mask`

Three-way transfer address mask. The diagnostic writes word patterns to it and reads them back in full. Meaning beyond the header's name unknown.

### Register `tw_subs`

Three-way transfer address substitute; tested like tw_mask.

### Register `vme_rmw`

An access here makes the chip turn the next read and write into one locked read-modify-write cycle (the header's wording). The header's legend calls the address a write strobe, but the kernel does a byte read here (lb), with interrupts off, before each locked update of a bus word; the value read is unused. sysid bit 5 shows the cycle in progress. A qtest can only check that a byte read returns without a bus error.

### Register `dabr`

Physical address of the first graphics-DMA descriptor, masked with 0x1fffffff by every caller and stored as a whole word (the diagnostic reads it back in its register test). The write only loads the pointer; the transfer begins at gdma_start. A qtest can discriminate: write and read back.

### Register `gdma_bufadr`

The current descriptor's memory address as loaded by the chip: the first word of a descriptor. Software never reads it; the header lists it read-only.

### Register `gdma_buflen`

The current descriptor's length-and-control word, the second word of a descriptor. Bits 13:12 select the mode (00 host to graphics, 10 graphics to host, 01 accumulate), bit 14 enables line increment, bit 15 marks the last entry, bit 30 means a full 4096-byte page and bit 31 enables stride increment; IRIX puts the byte count of a shorter segment in bits 11:0.

### Register `gdma_dest`

The current descriptor's graphics-side address, the third word of a descriptor.

### Register `gdma_stride`

The current descriptor's stride and line count, the fourth word of a descriptor: the shipped header's descriptor structure puts the stride in the upper half-word and the line count in the lower. The IRIX LG1 builder (lg1multistride at 0x360 in the LG1 DMA object, read in full) stores the difference between its sixth and fifth arguments (the line pitch less the per-line count that goes in word 1, if the arguments are as their use suggests) in the upper half-word and the total divided by the pitch, less one and at least zero, in the lower; the plain builders store zero in both. Those stores are established; the chip's reading of them is not.

### Register `gdma_nextdesc`

The next-descriptor pointer, the fifth word of a descriptor: the physical address of the following entry of the chain.

### Register `gdma_start`

Starting the graphics DMA: a store of zero here (right after dabr) makes the chip fetch the descriptor chain. The value written is zero in the PROM, the IRIX drivers and the diagnostic. Software then polls sysid.gdma_done and clears parity_error by writing parity_clear. A qtest can discriminate: after the write sysid bit 3 sets once the chain ends.

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `ADDR_MASK` | 0x1fffffff | established | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | Mask the PROM, the IRIX drivers and the diagnostic apply to a memory address before it goes into the descriptor base register or a descriptor word: a 29-bit physical address. |
| `BANK_UNIT` | 0x400000 | established | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | Bytes in one unit of a bank's base address field and in one step of its size field (4 MiB). |
| `BASE` | 0x1fa00000 | established | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | Physical base of the register page. Every PROM, kernel and diagnostic access to the offsets below is a kseg1 address 0xbfa0xxxx. |
| `DESC_SIZE` | 0x14 | established | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | Bytes in one graphics-DMA descriptor. |
| `GDMA_ACCUM` | 0x1000 | established | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | Mode 01: accumulation DMA. |
| `GDMA_COUNT_MASK` | 0xfff | established | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | Length word bits 11:0, the byte count of a segment shorter than a page. The IRIX LG1 builder (lg1mkudmada) stores the count there and uses bit 30 instead for a whole page; the header's mode bits start at bit 12, so the field cannot be wider. How the chip treats a count of zero is unknown. |
| `GDMA_FULLPG` | 0x40000000 | established | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | Length word bit 30: the transfer is a whole 4096-byte page. |
| `GDMA_GTOH` | 0x2000 | established | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | Mode 10: graphics to host. Mode 00 is host to graphics. |
| `GDMA_LAST` | 0x8000 | established | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | Marks the last entry of the descriptor array. |
| `GDMA_LINC` | 0x4000 | established | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | Line increment enable. |
| `GDMA_MODE_MASK` | 0x3000 | established | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | Mode bits of the length word. |
| `GDMA_SINC` | 0x80000000 | established | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | Length word bit 31: stride increment enable. |
| `GIO_BURST_DEFAULT` | 0x1 | established | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | The header's default for gio_burst, which it says gives a burst period of 38.4 microseconds. The PROM writes it. |
| `GIO_CONFIG_LONG` | 0x2 | established | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | Slot configuration bit 1: the board is a long-burst device (clear means real-time). |
| `GIO_CONFIG_SLAVE` | 0x1 | established | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | Slot configuration bit 0: the slot's board is a slave only. |
| `GIO_DELAY_DEFAULT` | 0xf2 | established | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | The header's default for gio_delay, which it says gives a bus grant period of 2 microseconds. The PROM writes it. |
| `GIO_PERIOD_STEP_NS` | 0x96 | inferred | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | The header's unit for both bytes: the period is about the complement of the register value times 150 ns. Header comment only: its own default of 1 gives 254 x 150 ns = 38.1 microseconds against the 38.4 it quotes, so it is approximate; no code or schematic checks it. |
| `MEMCFG_INIT0` | 0xf000f10 | established | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | Value the PROM writes to memcfg0 before it probes: bank 0 maps 64 MiB at 0 and bank 1 maps 64 MiB at 64 MiB, so every bank decodes a full window while it is tested. |
| `MEMCFG_INIT1` | 0xf200f30 | established | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | Value the PROM writes to memcfg1 before it probes: bank 2 at 128 MiB and bank 3 at 192 MiB, 64 MiB each. |
| `MEMCFG_NONE` | 0x3f | established | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | Half-word value that marks a bank with no memory: the header's bad-module word, and what the PROM and the kernel helpers treat as absent. |
| `TW_ARM` | 0x80000000 | established | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | The header's bit that arms a three-way transfer (active high). Which of the three-way registers carries it is not stated. |
| `TW_STVALID` | 0x20000000 | established | IRIX 5.3 IP12.h and IP12addrs.h (shipped headers), IP12boot kernel.o and gr1/gr2/lg1 drivers, IRIX 5.3 IP12 field diagnostics, PROM 070-8088-xxx (4.0.1 Rev C); HP-1 CPU board schematic 032-8044-003 sheets 3 and 8 | The header's bit that says the three-way start address is valid. Register not stated. |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `cpuctrl` | 0xc00 | example | mpr=1, slave=1, gfx_reset_n=0, refresh=0 |
| `memcfg0` | 0xf000f10 | vector | bank0_addr=0, bank0_size=15, bank1_addr=16, bank1_size=15 |
| `memcfg1` | 0xf200f30 | vector | bank2_addr=32, bank2_size=15, bank3_addr=48, bank3_size=15 |
