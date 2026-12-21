# Indy (IP24) PROM 5.3 Rev B10: memory-controller bring-up from reset to usable RAM

Question answered: in what order does the Indy boot PROM write the MC and what does it do to find, size, place and clear main memory, so that a different PROM (a little-endian one) can reproduce a cold boot. On the success path the PROM uses no RAM and no stack until the last step; everything before it runs from registers and the MC.

Sources and grades. Images: IP24 `SGI Version 5.3 Rev B10 R4X00/R5000 IP24 Feb 12, 1996` (part 070-9101-011, sha256 `333a0b2e39bb828a28a758b6f633ae7290030129dc747297a1be68dc317b86ae`) and IP22 `5.3 Rev E Jan 29, 1996 (BE)` (part 070-1367-012, sha256 `7b3eb33889bcc40c3dadc7093c06d3e221b6e2a5073acc556f62932b08b6cd8a`), both listed in [prom-images.md](../prom-images.md), read as flat MIPS images loaded at `0xbfc00000` (file offset = address minus `0xbfc00000`). Every routine on the cold path from the reset vector to the jump to the main routine was read in full in the listing, delay slots included; a scan of every constant-address access to the MC window (`0x1fa00000`, any segment alias) found each MC access on this path; later accesses in the main routine, the exception handlers and the diagnostics are not listed except where noted. The IP22 routines were compared with the IP24 ones instruction by instruction after removing absolute addresses. Register meanings come from the MC specification (revision 1.15, cited by page) and [the MC page](../../../devices/mc/README.md); the register fields are in [registers.md](../../../devices/mc/registers.md). **Established**: the code does it, read in the listing. **Inferred**: a reasoned reading of purpose. **Unknown**: not settled. Nothing was run.

Related pages: the Indigo's version of this sequence is on [the MC page](../../../devices/mc/README.md#memory-sizing-and-the-bank-registers-software-expectation); the O2's is [prom-memory.md](../ip32/prom-memory.md); what runs before and after is in [prom-software.md](prom-software.md), the byte-order flip in [../../../platforms/ip22/reset-byte-order.md](../../../platforms/ip22/reset-byte-order.md), the graphics reset in [../../../platforms/ip22/graphics-reset-and-retrace-latch.md](../../../platforms/ip22/graphics-reset-and-retrace-latch.md).

## Short version

1. Test `Config.BE`; if the CPU came up little-endian, flip the serial EEROM and restart (the stock PROM is big-endian only).
2. Clear both MC error-status registers, then write `CPUCTRL0`, `CPUCTRL1`, `GIO64_ARB`, `CPU_MEMACC`, `GIO_MEMACC` and `RPSS_DIVIDER`, in that order, and wait 625 RPSS ticks (62.5 us). `CTRLD`, the refresh preload, is left at its reset value.
3. Set up HPC3 and INT2 and the console UART, run the `CPU_MEMACC` walking-one test with refresh off.
4. Zero `MEMCFG0` and `MEMCFG1`, map 128 MiB at `0x20000000` uncached with four TLB entries, then for each of four banks: point the bank at that window, check four data lanes, find the address-wrap distance, test for a second sub-bank, write the size, run a data test, clear the bank on failure.
5. Place the surviving banks largest first from `0x08000000`, run an address test over the low window, clear all RAM with the MC's DMA engine in fill mode, zero the cache tags.
6. Drop the refresh burst from eight lines to four unless a 4 MiB or 8 MiB bank exists (16 or 32 MiB with the revision 5 unit), then use RAM for the first time.

## What is not MC

Four routines run between the `RPSS` wait and the memory step and touch only HPC3 and INT2 registers (windows `0x1fb80000` to `0x1fbeffff`), no MC register: `0xbfc00a3c`, `0xbfc00bd0`, `0xbfc00dcc`, `0xbfc00d58` (IP22: `0xbfc00964`, `0xbfc00b2c`, `0xbfc00d4c`, `0xbfc00cb4`). They are called from `0xbfc00524` to `0xbfc00540`. `0xbfc039e0` (IP22 `0xbfc03e00`) writes 20 bytes to the console UART at `0x1fbd9833`, with a 100-iteration spin loop before each. `0xbfc03eb0` runs HPC3 and peripheral read-back tests and prints only on failure. Whether any of them is a precondition for RAM is unknown; none writes an MC register.

## The sequence

Addresses are IP24 5.3 Rev B10 image addresses; the IP22 5.3 Rev E address is in the last column where the instruction exists there. "MC offset" is the register's offset from `0x1fa00000` in the big-endian view the PROM uses; a little-endian CPU uses the offset minus 4 (specification pages 24 and 25: every register answers at two word addresses, odd for big-endian). Every row is **established** for what the PROM does; the second rating is for the register meaning (S = MC specification page, I = inferred).

| # | PROM address | MC offset | Register | Value or computation | Condition | Meaning | IP22 Rev E |
|---|---|---|---|---|---|---|---|
| 0 | `0xbfc00000` to `0xbfc003f4` | | CP0 | Status `0x30410000`, Cause, PageMask, WatchLo, WatchHi zero, Config `2` (K0 uncached), read Config back, test bit 15 (`BE`) | always | CPU only | same |
| 1 | `0xbfc003f4` | `0x04` (via lower view `0x00`) | EEROM, `CPUCTRL0` | `jal 0xbfc0a810`: read EEROM word 0, XOR `0x8400`, write it, store `0x00010000` (`wr_st`) to `0x1fa00000`; does not return | only when `Config.BE` is clear | byte-order flip, [../../../platforms/ip22/reset-byte-order.md](../../../platforms/ip22/reset-byte-order.md) | `0xbfc01f00` |
| 2 | `0xbfc00400` | `0xec` | `CPU_ERROR_STAT` | `0` | always | any write clears (S p.35) | same |
| 3 | `0xbfc00408` | `0xfc` | `GIO_ERROR_STAT` | `0` | always | any write clears (S p.36) | same |
| 4 | `0xbfc00410` | | HPC3 window | load from `0x1fbb0000`, result discarded | always | role unknown | same |
| 5 | `0xbfc0041c` | `0x04` | `CPUCTRL0` | read, result discarded | always | write flush (I) | same |
| 6 | `0xbfc0047c` | `0x04` | `CPUCTRL0` | `0x3c002014 \| (hwm << 20)`, `hwm` below | always; whole-register store | `bus_rate` 3, `back2`, `r4k_chk_par_n`, `int_en`, `rfe`, `refs` 4 (eight lines); every parity-report bit, `dog`, `grr`, `little`, `wr_st`, `wrst` clear (S p.26-27) | same |
| 7 | `0xbfc00488` | `0x04` | `CPUCTRL0` | read | always | flush (I) | same |
| 8 | `0xbfc00498` | `0x0c` | `CPUCTRL1` | `0x16` | always | `abort_en`, `mc_hwm` 6; every endian-select bit (`hpc_fx`, `hpc_little`, `exp0_fx`, `exp1_fx`) clear (S p.28) | same |
| 9 | `0xbfc004a4` | `0x04` | `CPUCTRL0` | read | always | flush (I) | same |
| 10 | `0xbfc004b8` | `0x84` | `GIO64_ARB` | word at image offset `0x6dd18` = `0x00000401` | always; no board test | `one_gio` and `hpc_size_64` (HPC3); no slot is master, real-time or pipelined (S p.30-31) | `0xbfc004e4`: reads the system ID word at `0x1fbd9858`, board revision (bits 4:1) 0 selects `0x00006521` (image offset `0x69780`), 1 or more `0x0000c621` (`0x69784`) |
| 11 | `0xbfc004c4` | `0x04` | `CPUCTRL0` | read | always | flush (I) | same |
| 12 | `0xbfc004d8` | `0xd4` | `CPU_MEMACC` | `0x11453433` | always; no flush read follows | `cas_half`, `cbr` 1, `rasl` 4, `rcasl` 5, `rash` 3, `row` 4, `rd_col` 3, `wr_col` 3 (S p.34) | `0xbfc00504` |
| 13 | `0xbfc004ec` | `0xdc` | `GIO_MEMACC` | `0x00034322` | always; no flush read follows | `addr_half`, `cas_half`, `rash` 4, `row` 3, `rd_col` 2, `wr_col` 2 (S p.34; the specification recommends `rash` 2) | `0xbfc00518` |
| 14 | `0xbfc004fc` | `0x2c` | `RPSS_DIVIDER` | `0x0104` | always; no flush read follows | divide by 5, add 1: a 100 ns tick at a 50 MHz SysAD clock (S p.13, p.29) | `0xbfc00528` |
| 15 | `0xbfc00508` to `0xbfc0051c` | `0x1004` | `RPSS_CTR` | read once; read again until the signed difference is at least 625 | always | 62.5 us at a 100 ns tick; one refresh interval at the reset `CTRLD` of `0xc30` (S p.30), so at least one eight-line burst has run before the first probe (I) | `0xbfc00534` to `0xbfc00548` |
| 16 | `0xbfc00524` to `0xbfc00540`, `0xbfc00548` | | HPC3, INT2, UART | see "What is not MC" | | | `0xbfc00550` to `0xbfc00578` |
| 17 | `0xbfc00550` (`0xbfc03de0`) | `0x04`, `0xd4` | `CPUCTRL0`, `CPU_MEMACC` | save `CPUCTRL0`, clear `rfe` (`0xbfc03df8`); save `CPU_MEMACC`; store and read back a single bit from bit 27 down to bit 0 (`0xbfc03e0c` to `0xbfc03e20`); restore `CPU_MEMACC` (`0xbfc03e28`), then `CPUCTRL0` (`0xbfc03e30`) | always; a mismatch loops forever at `0xbfc03e88` | refresh is off while the timing register holds test values (I); then the same walk on `0x1fb94004` and `0x1fb94000` (HPC3) | `0xbfc0057c` (`0xbfc04200`) |
| 18 | `0xbfc01084` | | CP0 | Status \|= `0x20000000` (CU1) | always | enables the FPU, whose registers hold the sizing state below (I) | `0xbfc00f64` |
| 19 | `0xbfc01088`, `0xbfc01b10` | `0x1c` | `SYSID` | read, keep bits 3:0 into `$f0`; if below 5 set `$f1` = `0x400000`, `$f2` = `0x08000000`, `$f3` = 22, `$f4` = `0x3f80`; else `$f1` = `0x1000000`, `$f2` = `0x20000000`, `$f3` = 24, `$f4` = `0x3f20` | always | revision A to C (0 to 3) use 4 MiB units, revision 5 and later 16 MiB units (the specification does not cover revision 5) | `0xbfc01a10` |
| 20 | `0xbfc01098` | `0xc4` | `MEMCFG0` | `0` | always | every bank invalid (S p.33) | `0xbfc00f78` |
| 21 | `0xbfc010a0` | `0xcc` | `MEMCFG1` | `0` | always (delay slot of the TLB setup call) | as above | `0xbfc00f80` |
| 22 | `0xbfc01a00` to `0xbfc01a50` | | CP0 TLB | PageMask `0x01ffe000` (16 MiB pages); for i below `$f2 >> 25` (4 entries, or 16 if `$f2` is `0x20000000`): entry i, EntryHi = `0x20000000 + i * 0x02000000`, EntryLo0 = (EntryHi >> 6) \| `0x17`, EntryLo1 = EntryLo0 + `0x40000` | always | identity-maps 128 MiB (or 512 MiB) from physical `0x20000000`, uncached, because kseg1 reaches only the low 512 MiB (I) | `0xbfc01900` |
| 23 | `0xbfc010ac` to `0xbfc01174` | `0xc4`, `0xcc` | `MEMCFG0/1` | per-bank loop, next section | banks 0 to 3 | | `0xbfc00f8c` to `0xbfc01054` |
| 24 | `0xbfc0117c` (`0xbfc018a8`) | `0xc4`, `0xcc` | `MEMCFG0/1` | placement, next section | always | | `0xbfc0105c` (`0xbfc017a8`) |
| 25 | `0xbfc01188` to `0xbfc011c0` | | | if SYSID revision is 5 or more and the low-window total (`$f6`) is zero: print "Need at least one bank of memory that is less than or equal to 128M" and halt | revision 5 or more | | `0xbfc01068` |
| 26 | `0xbfc011c8` to `0xbfc01218` | | | if the placed total is zero: print each bank's lane flags, "No usable memory found. Make sure you have a full bank (4 SIMMs)." and halt (blink loop `0xbfc015e8`) | total zero | | `0xbfc010a8` |
| 27 | `0xbfc0121c`, `0xbfc046f0` | | RAM | address test of the low window at `0xa8000000`, size `$f6` limited to 256 MiB | always; failure prints "Memory diagnostic (address test) *FAILED*" and halts | | `0xbfc010fc`, `0xbfc04be0` |
| 28 | `0xbfc0124c` | `0x16c` | `DMA_CTL` | `0` | always | no translation, interrupts off | `0xbfc0112c` |
| 29 | `0xbfc01258` | `0x164` | `DMA_CAUSE` | `0` | always | clears sticky causes | `0xbfc01138` |
| 30 | `0xbfc01268` | `0x2004` | `DMA_MEMADR` | `0x08000000` | always | start of the low window | `0xbfc01148` |
| 31 | `0xbfc01278` | `0x2034` | `DMA_MODE` | `0x5a` | always | long burst, increment, fill, graphics-to-host ([MC page](../../../devices/mc/README.md#graphics-dma-engine)) | `0xbfc01158` |
| 32 | `0xbfc0128c` | `0x201c` | `DMA_STRIDE` | `0x00010000` | always | zoom 1, stride 0 | `0xbfc0116c` |
| 33 | `0xbfc012a0` | `0x2014` | `DMA_SIZE` | `(low_bytes << 1) \| 0x8000` | always | lines of 32768 bytes, `low_bytes / 32768` of them | `0xbfc01180` |
| 34 | `0xbfc012ac` | `0x202c` | `DMA_GIO_ADRS` | `0` | always | the fill constant; the write starts the DMA | `0xbfc0118c` |
| 35 | `0xbfc012b8` to `0xbfc012d8` | `0x204c` | `DMA_RUN` | read once: bit 6 clear means "VDMA Clear failed to start"; then read until bit 6 clears; any of bits `0x37` set means "VDMA Clear aborted" | always | no timeout on the poll | `0xbfc01198` to `0xbfc011b8` |
| 36 | `0xbfc012f4` | `0x164` | `DMA_CAUSE` | `0` | always | | `0xbfc011d4` |
| 37 | `0xbfc012e4` to `0xbfc01360` | `0x2004`, `0x2014`, `0x202c`, `0x164` | DMA | if the high-window total (`$f5`) is non-zero: `DMA_MEMADR` `0x20000000`, `DMA_SIZE` `(high_bytes << 1) \| 0x8000`, `DMA_GIO_ADRS` `0`, poll `DMA_RUN` as above (here a zero register means "failed to start"), `DMA_CAUSE` `0` | `$f5` non-zero | mode and stride keep the first run's values | `0xbfc011c4` to `0xbfc01240` |
| 38 | `0xbfc01364` to `0xbfc01398` | | caches | TagLo and TagHi zero; Index Store Tag on the data, instruction and secondary caches at `0x88020000`, then on the secondary cache alone at each doubled address up to `0x88400000` | always; first `cache` instruction on the cold path | the DMA wrote RAM behind the caches (I) | `0xbfc01244` |
| 39 | `0xbfc00568` to `0xbfc005d8` | `0xc4`, `0xcc`, `0x04` | `MEMCFG*`, `CPUCTRL0` | read all four bank halves; if none has (word & `0x2200`) = `0x2000` (valid, size code 0 or 1), `CPUCTRL0` = (`CPUCTRL0` & `~0xf`) \| 2 | after the memory routine returns | `refs` 2: four-line bursts suffice for 1Mx36 and larger SIMMs, 256Kx36 and 512Kx36 need eight (S p.14) | `0xbfc0059c` to `0xbfc00604` |
| 40 | `0xbfc005dc` (`0xbfc009d4`) | | RAM | first RAM use: `0xfeeddead` stored at `0xa87c7ad0`, stack pointer set near `0xa87ffff0` | always | | `0xbfc008fc` |
| 41 | `0xbfc005e4` | | | `j 0xbfc02000`, the main routine | always | | `0xbfc021a0` |

`hwm`. `CPUCTRL0` bits 24:20 (`mux_hwm`) are the cache line size in bytes divided by 8, plus 4 (`0xbfc00428` to `0xbfc00478`). The line size is `1 << (SB + 4)` with `SB` = Config bits 23:22 when Config bit 17 (`SC`) is clear, so 16, 32, 64 or 128 bytes; when `SC` is set (no secondary cache) it is 32 if either of Config bits 5:4 is set, else 16. `hwm` is 6, 8, 12 or 20, so `CPUCTRL0` is `0x3c602014` for a 16-byte line, `0x3c802014` for 32 bytes, `0x3cc02014` for 64 bytes and `0x3d402014` for 128 bytes (an R4400SC). The same code is in the IP22 image.

Flushes. Rows 5, 7, 9 and 11 are the only flush reads of `CPUCTRL0` before the memory step; after the stores to `CPU_MEMACC`, `GIO_MEMACC` and `RPSS_DIVIDER` the PROM reads none. Every write to a bank half is followed by a `CPUCTRL0` read (`0xbfc019c8`).

## Delays and waits

- **RPSS wait** (row 15). The only timer read before RAM exists. The loop has no timeout. The tick is 100 ns only at the SysAD clock the divider assumes (S p.13); the PROM writes `0x0104` whatever the CPU clock, so at other clocks the wait is shorter or longer (inferred from the divider formula).
- **UART set-up** (`0xbfc039e0`): 20 byte writes, each preceded by a spin of 100 loop iterations (`li 100; addi -1; bnez`). No calibration.
- **DMA poll** (rows 35 and 37): no counter, no delay.
- **Failure halts** (`0xbfc015e8`): print a message, then toggle a register at `0x1fbd9870` forever with a spin of `0x30d40` iterations. After a failed DMA clear the PROM instead jumps back to `0xbfc01090` and runs the whole bank probe again (both error prints end with the register dump and `b 0xbfc01090` at `0xbfc014e8`).
- **The microsecond delay routine** (`0xbfc10ab8`, argument in microseconds) exists only after RAM is usable: it keeps a loop-count calibration in RAM (`0xa87416d0` when called from uncached code, `0xa87416d4` from cached code), fills it on first use through `0xbfc10a40`, and spins `(microseconds * 1000) / calibration` iterations. No timer register is read in the spin. `0xbfc10a40` takes its figure from `0xbfc0c5b8` or `0xbfc31490` depending on a system-ID test at `0xbfc0b028`; neither was traced to its end. No delay routine is called on the path to usable RAM.

## The bank-sizing algorithm

The state is kept in registers, because no RAM can be trusted yet: floating-point registers `$f0` to `$f6` and the `HI` register. Status bit CU1 is set for this (row 18).

| Register | Holds |
|---|---|
| `$f0` | `SYSID` bits 3:0, the MC revision |
| `$f1` | first wrap distance tried: 4 MiB (revision below 5), 16 MiB (5 and later) |
| `$f2` | the bank window span: 128 MiB or 512 MiB; also the number of TLB entries |
| `$f3` | shift from bytes to units: 22 (4 MiB) or 24 (16 MiB) |
| `$f4` | probe half-word: valid, size code 31, sub-bank clear, base so that the bank sits at physical `0x20000000` (`0x3f80`, or `0x3f20` with 16 MiB units) |
| `$f5`, `$f6` | after placement: bytes of memory at or above `0x20000000`, and bytes below it |
| `HI` | lane-failure flags, one nibble per bank, bit 3 of the nibble for SIMM 0 |

A bank half-word is 16 bits: bit 14 two sub-banks, bit 13 valid, bits 12:8 size code, bits 7:0 base in units (S p.33). Bank 0 is the high half of `MEMCFG0`, bank 1 its low half, bank 2 the high half of `MEMCFG1`, bank 3 its low half; the write routine (`0xbfc01984`) read-modify-writes the whole register and then reads `CPUCTRL0`.

For each bank in order 0 to 3 (`0xbfc010ac` to `0xbfc01174`):

1. **Point the bank at the probe window.** Write `$f4` to the bank's half. Every other bank is invalid (zero) except those already sized, which sit in their intermediate form (below) with the valid bit clear, so only this bank decodes.
2. **Lane test** (`0xbfc01640`). In the uncached window at `0x20000000`, store `0x11111111`, `0x22222222`, `0x44444444`, `0x88888888` at offsets 0, 4, 8, 12. Read offset 0 back and compare, store zero at offset 16, read offset 4, store zero at 20, and so on. A mismatch sets flag `0x8000`, `0x4000`, `0x2000` or `0x1000` for SIMM 0 to 3. Any flag set: stop, return flags and size 0. The zero stores leave a known value on the data bus so that an empty SIMM lane does not return the previous pattern (inferred). All four flags (`0xf000`) means an empty bank and is not reported.
3. **Wrap distance.** Clear offsets 0 to 12. Start with distance `$f1`. Store the four patterns at `0x20000000 + distance` (offsets 0 to 12 of that address), read offsets 0 to 12 of the base: all four words nonzero means the address wrapped, so one sub-bank is `distance` bytes; all zero means no wrap, multiply the distance by 4 and repeat. The loop ends when the distance reaches `$f2 / 2` (64 MiB, or 256 MiB), which is taken as the size without being tested. So the distances tried are 4 MiB and 16 MiB, with 64 MiB assumed (16 MiB and 64 MiB, 256 MiB assumed, with 16 MiB units). Some but not all words nonzero (`HI` flagged, size still returned in units) is a lane failure that does not stop sizing.
4. **Second sub-bank.** Write `$f4 | 0x4000` to the bank. Store the four patterns at `0x20000000 + $f2 / 2` (64 MiB or 256 MiB above the base), zero at +16 to +28 as in step 2, read back. All four present: two sub-banks, size is twice the distance (`distance >> (shift - 1)` units), and the half stays `$f4 | 0x4000`. Otherwise the half goes back to `$f4` and the size is `distance >> shift` units.
5. **Size word** (`0xbfc01860`). With `u` units: `((u - 1) << 8)`, with bit 14 set when `u & 0x2a` is non-zero (2, 8 or 32 units: 512Kx36, 2Mx36, 8Mx36 SIMMs), OR `0xff`; stored with the valid bit clear. Intermediate words are `0x00ff` (1 unit), `0x41ff` (2), `0x03ff` (4), `0x47ff` (8), `0x0fff` (16), `0x5fff` (32). Base `0xff` keeps the word nonzero so that "sized, not placed" differs from "empty".
6. **Data test** (`0xbfc04350`). Write the half as valid, size and sub-bank from step 5, base from `$f4` (`($f4 & 0x20ff) | size word`), then call the test with base `0x20000000` and the bank size. It zeroes the first and the middle (size / 2) four words, checks all eight read back zero, then, one word at a time (middle group first, last word of each group first), writes a single set bit, walking it through all 32 positions, checking after each that the other seven words are unchanged and the word holds the bit; the whole run is repeated with background `0xffffffff` and a single clear bit. A failure prints "memory diagnostics (data test) *FAILED*" with the SIMM numbers and drops the bank.
7. **Final word.** Store the size word again (`0xbfc01160`), or zero if the bank was dropped or empty. A bank is marked empty by an all-zero half-word.

After the loop, placement (`0xbfc018a8`): for unit counts 32, 16, 8, 4, 2, 1 in turn, for banks 0 to 3 in order, take each bank whose size code equals count - 1. Set its valid bit (`0x2000`), clear the `0xff` and OR in the next base. The next base starts at unit `0x08000000 >> shift` (physical `0x08000000`) and advances by the bank's unit count; when it reaches `0x18000000` it jumps to `0x20000000`. With MC revision 5 or later, a bank of 16 or more units (256 MiB and up) goes to the high window instead, which advances separately from `0x20000000`. Stop after four banks. So banks are packed largest first, equal sizes in bank order, and each base is a multiple of its size. The low window is `0x08000000` to `0x17ffffff` (256 MiB), the high window starts at `0x20000000`, matching the physical map (S p.22). The totals routine (`0xbfc01a5c`) then sums `(size code + 1)` units over valid banks and stores the high-window and low-window byte counts in `$f5` and `$f6`.

Lane flags in `HI` are printed only when the placed total is zero (row 26); with any usable bank a partial failure is silent unless it came from the data test.

The IP22 5.3 Rev E code is the same algorithm. A normalised comparison of `0xbfc01070` to `0xbfc01b78` (IP24) with `0xbfc00f50` to `0xbfc01a60` (IP22) differs in message-string pointers, in the SIMM numbers printed in the failure messages (numbered in a different order), and in the halt loop's pattern.

## Worked example

Indy, MC revision 3, R4400SC (128-byte secondary line, so `hwm` is 20). Bank 0 holds four 1Mx36 SIMMs (16 MiB, one sub-bank), bank 1 four 2Mx36 SIMMs (32 MiB, two sub-banks), banks 2 and 3 are empty. Revision 3 is below 5, so `$f1` is 4 MiB, `$f2` 128 MiB, `$f3` 22, `$f4` `0x3f80`.

| Step | `MEMCFG0` after | What happens |
|---|---|---|
| reset | `0x00000000` | `CPUCTRL0` = `0x3d402014`; waits 625 ticks; `MEMCFG0/1` zeroed |
| bank 0 probe | `0x3f800000` | lane test passes; no wrap at 4 MiB, wrap at 16 MiB (the SIMMs decode 24 address bits), so distance 16 MiB |
| bank 0 sub-bank | `0x7f800000` then `0x3f800000` | the patterns at `0x24000000` do not come back, one sub-bank, size = 16 MiB >> 22 = 4 units |
| bank 0 size | `0x03ff0000`, then test `0x23800000` | size word `0x0300 \| 0xff`; test half `0x2080 \| 0x0300`; the data test passes; the final write is `0x03ff0000` |
| bank 1 probe | `0x03ff3f80` | lane test passes; wrap at 16 MiB |
| bank 1 sub-bank | `0x03ff7f80` | the patterns at `0x24000000` come back: two sub-banks, 16 MiB >> 21 = 8 units |
| bank 1 size | `0x03ff47ff`, test `0x03ff6780` | size word `0x4700 \| 0xff`; data test over 32 MiB passes; final `0x03ff47ff` |
| banks 2 and 3 | unchanged; `MEMCFG1` zero | all four lanes fail, flags `0xf000`, half zeroed |
| placement | `0x23286720` | unit count 8 first: bank 1 gets valid and base `0x20` (`0x08000000`), next base `0x28`; unit count 4: bank 0 gets base `0x28` (`0x0a000000`); `MEMCFG1` is zero |

Bank 1 covers `0x08000000` to `0x09ffffff` and bank 0 `0x0a000000` to `0x0affffff`: 48 MiB total, `$f6` = `0x03000000`, `$f5` = 0. Neither bank has size code 0 or 1, so `CPUCTRL0` becomes `0x3d402012`. The address test stores each address at itself, at offsets 4, 8, 16, ... up to `0x02000000` from `0xa8000000` (the last power of two below 48 MiB), and reads them back. The DMA clear writes `DMA_SIZE` = `0x06008000` (1536 lines of 32768 bytes) from `0x08000000`, with `DMA_STRIDE` `0x10000`, `DMA_MODE` `0x5a`, and no second run.

## After RAM is usable

These MC writes come later, in the main routine, and are listed for completeness; none is needed to reach usable RAM.

| PROM address | MC offset | Register | Value | Condition |
|---|---|---|---|---|
| `0xbfc0abe0` | `0x84` | `GIO64_ARB` | software copy at `0xa8740db0`, set by `0xbfc0c54c`: `0x00000401` on a board whose system ID bit 0 is clear (Indy); on a Full House board `0x00006521` if board revision is below 2, else `0x0000c621` | main routine |
| `0xbfc0abec` | `0x9c` | `LB_TIME` | `0x34f` (847) | after the line above |
| `0xbfc0abfc` | `0x8c` | `CPU_TIME` | `0x2b` (43) | after the line above |
| `0xbfc0acd8`, `0xbfc0ad10` | `0x04` | `CPUCTRL0` | PRId implementation `0x20`, `0x21` or `0x23` (R4600, R4700, R5000): OR `0x04000060` (`r4k_chk_par_n` already set, `mpr`, `gpr`), and also `0x1080` (`cpr`, `cmd_par`) if the environment variable `R4600_PARITY` exists; any other CPU: OR `0x040010e0` (all four reports) | main routine, `0xbfc0ab00` |
| `0xbfc313f4` | `0x44` | `CTRLD` | `((count_MHz / ratio) * 125)`, see below | CPU-clock measurement routine `0xbfc311e0`; the only store to `CTRLD` in the image |

The `CTRLD` value: the routine counts CP0 Count over one tick of the real-time clock's seconds register, picks the nearest of 22 table entries (8 MHz to 500 MHz, image offset `0x7c210`), divides by 1,000,000, divides by the CPU-to-bus ratio taken from Config bits 30:28 (table `2, 3, 4, 6, 8` for R4000 and R4400, `2, 3, 4, 5, 6, 7, 8` for R4600, R4700 and R5000), and multiplies by 125. Count runs at half the pipeline clock, so the table entries are Count rates; the result is then 62.5 us of SysAD cycles, as the specification asks (S p.30). Established for the arithmetic, inferred for that reading. A 150 MHz R4400 gives `75 / 3 * 125` = 3125. The routine is reachable from the main routine by static calls (through `0xbfc0f0b0`), but which call reaches it first on a normal boot was not traced. Until it runs, the refresh preload is the reset value `0xc30` (3120 cycles, 62.4 us at 50 MHz).

## Differences

**Rev B10 and Rev E are two boards' builds, not two revisions of one program**: Rev B10 is the Indy (IP24) 5.3 image of Feb 12 1996, Rev E is the Indigo2 (IP22) 5.3 image of Jan 29 1996. The IP24 5.0 Rev B6 and IP22 5.1 Rev B images were not read for this page.

On the path above, the two images differ in:

- **`GIO64_ARB` at reset** (row 10). IP24 writes `0x401` unconditionally. IP22 reads the system ID word `0x1fbd9858` and writes `0x6521` for board revision 0 (`one_gio`, `exp0_piped`, `exp1_mst`, `exp1_rt`, `hpc_exp_size_64`, `hpc_size_64`) or `0xc621` for later boards (`one_gio`, `exp0_piped`, `exp1_piped`, `eisa_mst`, `hpc_exp_size_64`, `hpc_size_64`): the Full House slot configuration.
- **Revision A MC refusal**. IP22 stops with "Rev A MC detected. Need rev B or greater" when `SYSID` bits 3:0 are 0 (`0xbfc02378`, in the main routine, after RAM); the IP24 image has no such test (see [the MC page](../../../devices/mc/README.md#sysid-on-the-indy-and-indigo2)).
- **Addresses**. The flip routine, the helper routines and everything after the `GIO64_ARB` write move (last column of the table); the memory routine is `0xbfc00f50` in IP22 and `0xbfc01070` in IP24.
- **Printed names** of banks and SIMMs, and the halt loop's blink pattern and the UART base it reads (`0xbfc015e8`).

Everything else on the path to usable RAM is instruction-for-instruction the same after removing addresses: the `CPUCTRL0` and `CPUCTRL1` values, both memory-timing words, the `RPSS` wait, the `CPU_MEMACC` test, the SYSID branch at 5, the TLB map, the probe, placement, DMA clear and refresh adjustment. Both images contain the revision 5 branch (16 MiB units, high window above 256 MiB banks); an Indy MC reads revision 3 in every log held ([MC page](../../../devices/mc/README.md#sysid-on-the-indy-and-indigo2)), so only the revision-below-5 path runs on the machine this PROM is for.

## For a little-endian PROM

Established from the stock code and the specification, not from a little-endian PROM: every MC access above uses the odd word address, so a little-endian CPU uses offset minus 4 (`CPUCTRL0` at `0x1fa00000`, `MEMCFG0` at `0x1fa000c0`, `RPSS_CTR` at `0x1fa01000`, `DMA_RUN` at `0x1fa02048`). The probe patterns are word stores and loads and need no change. The stock `CPUCTRL0` value keeps `little` (bit 18) clear. What `CPUCTRL0` a little-endian PROM must write, and whether `CPUCTRL1` needs any endian bits, is on [the MC page](../../../devices/mc/README.md#cpuctrl0-byte-order-and-reset-bits) and [../../../platforms/ip22/reset-byte-order.md](../../../platforms/ip22/reset-byte-order.md); this PROM never exercises it (the flip makes the CPU big-endian before any MC write other than the flip's own).

## Unknown

- The role of the load from `0x1fbb0000` (row 4), and whether any HPC3 or INT2 set-up before the memory step is required for RAM to work.
- What an empty bank returns in the lane test. The PROM depends on it not matching the pattern; no capture shows it, and whether a bus error is possible is not settled. The exception vectors on the path (`0xbfc00180` and the cache-error vector) were not read for this.
- Whether the 625-tick wait, the refresh burst of eight lines, or the `CPU_MEMACC` test's refresh-off window is needed by real DRAM; the PROM does it, and the reasons above are inferred.
- Whether the PROM needs any minimum memory. The first RAM use writes at physical `0x087c7ad0` and sets the stack near `0x087ffff0` (rows 40, `0xbfc009d4`); no check ties this to the size of the first bank, so a first bank under 8 MiB is untested by the code.
- When `CTRLD` is first written on a normal boot, and how the delay routine's calibration figure is obtained on an Indy (`0xbfc31490` was not traced).
- Whether the PROM image ever copies itself to RAM: no such copy appears in the path read (`0xbfc00000` to `0xbfc02130`); the cache and later stages are not mapped here.
- What clears the TLB entries and PageMask written in row 22 and CU1 set in row 18. The block at `0xbfc013a0` that would clear CU1 and reset PageMask has no reference and never runs (the memory routine returns at `0xbfc013b8`); later code was not checked.
- `DMA_COUNT` (`0x203c`) is never written by this PROM, unlike the Indigo's 4.0.5D (see [the MC page](../../../devices/mc/README.md#memory-sizing-and-the-bank-registers-software-expectation)); whether the engine's reset state suffices is unknown.
- The first DMA's "failed to start" test reads bit 6 once, so a fill that finishes before that read would be reported as a failure (code observation; timing not measured).
- The MC revision 5 branch has never been seen run on an Indy.
